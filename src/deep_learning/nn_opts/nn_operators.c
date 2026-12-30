/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-08-22 10:01:59
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-30 22:27:03
 * @FilePath: /boring-code/src/deep_learning/nn_library/nn_utility.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include <stdio.h>
#include <math.h>
#include "deep_learning/compute_graph2/cg_allocator.h"
#include "deep_learning/compute_graph2/cg_node.h"
#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_tensor_shape.h"
#include "deep_learning/compute_graph2/cg_list.h"
#include "deep_learning/compute_graph2/cg_tensor.h"
#include "nn_operand.h"
#include "nn_operator_linear.h"
#include "nn_operator_relu.h"
#include "nn_operator_softmax.h"
#include "nn_operator_mse.h"
#include "nn_operator_crossentropy.h"
#include "nn_operator_sqrsum.h"
#include "nn_operator_sum.h"
#include "nn_operator_embedding.h"
#include "nn_operator_positional_encoding.h"
#include "nn_operator_multi_head_self_attention.h"
#include "nn_operator_layernorm.h"
#include "nn_operator_add.h"
#include "nn_operator_multiplys.h"
#include "nn_operator_dot.h"
#include "nn_operator_dott.h"
#include "nn_operator_contact.h"
#include "nn_operators.h"

static char cg_node_naming[64];
static char cg_node_type[64];

static inline char* __gen_node_id(int cg_node_count, const char* prefix)
{
    snprintf(cg_node_naming, 64, "%s@%d", prefix, cg_node_count);
    return cg_node_naming;
}

char* nn_operand_is(cg_node_t* node, const char* type)
{
    return strstr(CG_NODE_ID(node), type) != NULL;
}

// 线性运算
int nn_linear(cg_allocator_t* alloc, cg_list_t* build_stack, int in_dimens, int out_dimens, cg_list_t* nodes_list)
{
    int node_count = cg_list_size(nodes_list);

    nn_operand_t* _Input = cg_list_pop(build_stack);

    if (_Input && nn_operand_is(_Input, "x")) {
        // every thing is OK keep going
        if (SHAPE_DIMENS(_Input->x->shape, 0) == in_dimens) {

            // z = Wx+b
            nn_operand_t *W = nn_operand_create(alloc, __gen_node_id(++(node_count), "W"), out_dimens, in_dimens);
            nn_operand_t *b = nn_operand_create(alloc, __gen_node_id(++(node_count), "b"), out_dimens, 1);
            nn_operand_t *z = nn_operand_create(alloc, __gen_node_id(++(node_count), "x"), out_dimens, 1);
            linear_opt_t *linear_opt = linear_opt_create(__gen_node_id(++(node_count), "linear_opt"), _Input, W, b);

            // 做物理连接。
            cg_graph_link(_Input, linear_opt);
            cg_graph_link(W, linear_opt);
            cg_graph_link(b, linear_opt);
            cg_graph_link(linear_opt, z);

            cg_list_push(build_stack, W);
            cg_list_push(build_stack, z);

            cg_list_push(nodes_list, W);
            cg_list_push(nodes_list, b);
            cg_list_push(nodes_list, z);
            cg_list_push(nodes_list, linear_opt);
            return 0;
        } else {
            CG_DEBUG("Error <%d@%s>: in_dimens(%d) does not match _Input rows(%d)\n", __LINE__, __FILE__, in_dimens,SHAPE_DIMENS(_Input->x->shape, 0));
        }

    } else if (!_Input) {
        CG_DEBUG("Error <%d@%s>: _Input is null\n", __LINE__, __FILE__);
    } else if (!nn_operand_is(_Input, "x")) {
        CG_DEBUG("Error <%d@%s>: pop up node is a \'%s\', not a \'x\'\n", __LINE__, __FILE__, node_typeof(_Input));
    }
    return -1;
}

// relu 激活
int nn_relu(cg_allocator_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list)
{
    int node_count = cg_list_size(nodes_list);
    nn_operand_t* _Input = cg_list_pop(build_stack);

    if (_Input && nn_operand_is(_Input, "x")) {
        // ok create the relu
        // z 的大小与 _Input 一样大。
        nn_operand_t* z  = nn_operand_create(
            alloc, 
            __gen_node_id(++(node_count), "x"), 
            SHAPE_DIMENS(_Input->x->shape, 0), 
            SHAPE_DIMENS(_Input->x->shape, 1)
        );

        relu_opt_t* relu = relu_opt_create(__gen_node_id(++(node_count), "relu_opt"), _Input);
        
        cg_graph_link(_Input, relu);
        cg_graph_link(relu, z);

        cg_list_push(build_stack, z);

        cg_list_push(nodes_list, z);
        cg_list_push(nodes_list, relu);

        return 0;

    } else if (_Input) {
        // error _Input is not a "X"
        CG_DEBUG("Error: <%d@%s>: _Input(%s) is not a \'x\'\n", __LINE__, __FILE__, CG_NODE_ID(_Input));
    } else {
        // error _Input is NULL
        CG_DEBUG("Error: <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    }
    return -1;
}

// softmax
int nn_softmax(cg_allocator_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list)
{
    int node_count = cg_list_size(nodes_list);
    nn_operand_t* _Input = cg_list_pop(build_stack);
    if (_Input && nn_operand_is(_Input, "x")) {
        nn_operand_t* z = nn_operand_create(
            alloc, 
            __gen_node_id(++(node_count), "out"), 
            SHAPE_DIMENS(_Input->x->shape, 0),
            SHAPE_DIMENS(_Input->x->shape, 1)
        );
        softmax_opt_t* softmax = softmax_opt_create(__gen_node_id(++(node_count), "softmax_opt"), _Input);
        cg_graph_link(_Input, softmax);
        cg_graph_link(softmax, z);
        
        cg_list_push(build_stack, z);

        cg_list_push(nodes_list, z);
        cg_list_push(nodes_list, softmax);

        return 0;

    } else if (_Input) {
        CG_DEBUG("Error: <%d@%s>: _Input(%s) is not a \'x\'\n", __LINE__, __FILE__, CG_NODE_ID(_Input));
    } else {
        CG_DEBUG("Error: <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    }
    return -1;
}

// most square error
int nn_mse(cg_allocator_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list)
{
    int node_count = cg_list_size(nodes_list);
    nn_operand_t* _Input = cg_list_pop(build_stack);
    if (_Input && nn_operand_is(_Input, "x")) {


        nn_operand_t* labls  = nn_operand_create(alloc, __gen_node_id(++(node_count), "labels"), SHAPE_DIMENS(_Input->x->shape, 0), 1);
        nn_operand_t* _Loss  = nn_operand_create(alloc, __gen_node_id(++(node_count), "loss"), 1, 1);
        mse_opt_t*    mse    = mse_opt_create(__gen_node_id(++(node_count), "mse_opt"), _Input, labls);

        cg_graph_link(_Input, mse);
        cg_graph_link(labls, mse);
        cg_graph_link(mse, _Loss);
        
        cg_list_push(build_stack, _Loss);

        cg_list_push(nodes_list, labls);
        cg_list_push(nodes_list, _Loss);
        cg_list_push(nodes_list, mse);
        
        return 0;

    } else if (_Input) {
        CG_DEBUG("Error: <%d@%s>: _Input(%s) is not a \'x\'\n", __LINE__, __FILE__, CG_NODE_ID(_Input));
    } else{
        CG_DEBUG("Error: <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    }
    return -1;
}

// corss entropy
int nn_crossentropy(cg_allocator_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list)
{
    int node_count = cg_list_size(nodes_list);
    nn_operand_t* _Input = cg_list_pop(build_stack);
    if (_Input && nn_operand_is(_Input, "x")) {

        nn_operand_t* labls  = nn_operand_create(alloc, __gen_node_id(++(node_count), "labels"), SHAPE_DIMENS(_Input->x->shape, 0), 1);
        nn_operand_t* _Loss  = nn_operand_create(alloc, __gen_node_id(++(node_count), "loss"), 1, 1);
        crossentropy_opt_t* crx = crossentropy_opt_create(__gen_node_id(++(node_count), "corssentropy_opt"), _Input, labls);

        cg_graph_link(_Input, crx);
        cg_graph_link(labls, crx);
        cg_graph_link(crx, _Loss);
        
        cg_list_push(build_stack, _Loss);

        cg_list_push(nodes_list, labls);
        cg_list_push(nodes_list, _Loss);
        cg_list_push(nodes_list, crx);
        
        return 0;

    } else if (_Input) {
        CG_DEBUG("Error: <%d@%s>: _Input(%s) is not a \'x\'\n", __LINE__, __FILE__, CG_NODE_ID(_Input));
    } else{
        CG_DEBUG("Error: <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    }
    return -1;
}



int nn_regular(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list, float lamada) 
{
    // TODO 1: check all item in build stack is OK
    int node_count = cg_list_size(nodes_list);
    int all_is_W  = 1;
    int have_loss = 0;

    // check it first
    cg_list_node_t* first = CG_LIST_TOP(build_stack);
    while (first != CG_LIST_HEAD(build_stack)) {
        if (nn_operand_is(first->ref, "loss")) {
            have_loss = 1;
        } else if (!nn_operand_is(first->ref, "W")) {
            all_is_W = 0;
            break;
        }
        first = first->prev;
    }

    if (!have_loss) {
        CG_DEBUG("ERROR <%d@%s>: does not have loss\n", __LINE__, __FILE__);
        return -1;
    }
    if (!all_is_W) {
        CG_DEBUG("ERROR <%d@%s>: not all cg_node is W\n", __LINE__, __FILE__);
        return -1;
    }

    if (all_is_W && have_loss) {
        nn_operand_t* _Input = NULL;
        nn_operand_t* _Loss  = nn_operand_create(alloc, __gen_node_id(++(node_count), "loss"), 1, 1);
        sum_opt_t* sum_opt   = sum_opt_create(__gen_node_id(++(node_count), "sum_opt"));

        cg_graph_link(sum_opt, _Loss);

        cg_list_push(nodes_list, _Loss);
        cg_list_push(nodes_list, sum_opt);

        while ( _Input = cg_list_pop(build_stack) ) {
            
            if (nn_operand_is(_Input, "W")) {
                // TODO: create a WW2
                nn_operand_t* z      = nn_operand_create(alloc, __gen_node_id(++(node_count), "ww2"), 1, 1);
                sqrsum_opt_t* sqrsum = sqrsum_opt_create(__gen_node_id(++(node_count), "sqrsum_opt"), _Input, lamada);
                
                cg_graph_link(_Input, sqrsum);
                cg_graph_link(sqrsum, z);
                sum_opt_add_variant(sum_opt, z);
                cg_graph_link(z, sum_opt);

                cg_list_push(nodes_list, z);
                cg_list_push(nodes_list, sqrsum);
            } else {
                // is a loss
                sum_opt_add_variant(sum_opt, _Input);
                cg_graph_link(_Input, sum_opt);
            }
        }
        cg_list_push(build_stack, _Loss);
        return 0;
    }
    return -1;
}

int nn_embdeeing(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list)
{
    
    int node_count = cg_list_size(nodes_list);
    nn_operand_t* _Input = cg_list_pop(build_stack);

    if (_Input && nn_operand_is(_Input, "x")) {

        nn_operand_t* z \                
            = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), 1, 1);
        embedding_opt_t* embedding_opt \
            = embedding_opt_create(__gen_node_id(++node_count, "embedding_opt"), _Input);
        
        cg_graph_link(_Input, embedding_opt);
        cg_graph_link(embedding_opt, z);

        cg_list_push(build_stack, z);

        // for recycle
        cg_list_push(nodes_list, z);
        cg_list_push(nodes_list, embedding_opt);

        return 0;

    } else if (_Input == NULL) {
        CG_DEBUG("Error <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    } else {
        CG_DEBUG("Error <%d@%s>: _Input is not x\n", __LINE__, __FILE__);
    }
    return -1;
}

int nn_positional_encoding(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list)
{
    int node_count = cg_list_size(nodes_list);
    nn_operand_t* _Input = cg_list_pop(build_stack);

    if (_Input && nn_operand_is(_Input, "x")) {

        nn_operand_t* z \
            = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), 1, 1);
            
        positional_encoding_opt_t* positional_encoding_opt \
            = position_encoding_opt_create (__gen_node_id(++node_count, "positional_encoding_opt"), _Input);

        // link graph
        cg_graph_link(_Input, positional_encoding_opt);
        cg_graph_link(positional_encoding_opt, z);

        // Q
        cg_list_push(build_stack, z);
        // K
        cg_list_push(build_stack, z);
        // V    
        cg_list_push(build_stack, z);
        // for Layer Norm
        cg_list_push(build_stack, z);

        cg_list_push(nodes_list, z);
        cg_list_push(nodes_list, positional_encoding_opt);
        return 0;

    } else if (!_Input) {
        CG_DEBUG("Error <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    } else {
        CG_DEBUG("Error <%d@%s>: _Input is not x\n", __LINE__, __FILE__);
    }
    return -1;
}

int nn_multi_head_self_attention(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list, int feature_dims, int head)
{
    // 整体说明：
    // x's dimens = n(batch_size)x64, head 8, W's dimens is 64x64, Wq(i)'s dimens is 64x8

    // Q1 = X dot Wq1 = n(batch_size)x8
    // K1 = X dot Wk1 = n(batch_size)x8
    // V1 = W dot Wv1 = n(batch_size)x8
    // z1 = softmax((Q1 (nx8) dot K1^T (8Xn))/squr(8)) | nxn
    // z2
    // ....
    // z8 = softmax((Q8 (nx8) dot K8^T (8xn))/squr(8))  | nxn

    // attention 1 = z1(nxn) dot V1 (nx8) | nx8
    // attention 2 = z2(nxn) dot v2 (nx8) | nx8
    // .
    // .
    // .
    // attention 8 = z8(nxn) dot v8 (nx8) | nx8
    // multi_head = contact(attention1, attention2, .... attention8) | nx64
    // z_out = multi_head (nx64) dot W^0(64 x 64) | nx64, 这里 W^0 (64x64) 是为了将这8个头合并出来的矩阵，重新映射，到一个新的矩阵。
    // 有点融合这 8 个矩阵的意思。

    nn_operand_t* _Input = cg_list_pop(build_stack);
    if (_Input && nn_operand_is("x")) {

        int node_count  = cg_list_size(nodes_list);
        int batch_size  = nn_operand_xrows(_Input);
        int head_dimens = feature_dims / head;
        
        for (int i=0; i<head; ++i) {

            // create Wq(i), Wk(i), Wv(i),
            nn_operand_t* Wq = nn_operand_create(alloc, __gen_node_id(++node_count, "Wq"), batch_size, head_dimens);
            nn_operand_t* Wk = nn_operand_create(alloc, __gen_node_id(++node_count, "Wk"), batch_size, head_dimens);
            nn_operand_t* Wv = nn_operand_create(alloc, __gen_node_id(++node_count, "Wv"), batch_size, head_dimens);

            dot_opt_t* dot_opt_q = dot_opt_create(__gen_node_id(++node_count, "dot_opt"), _Input, Wq);
            dot_opt_t* dot_opt_k = dot_opt_create(__gen_node_id(++node_count, "dot_opt"), _Input, Wk);
            dot_opt_t* dot_opt_v = dot_opt_create(__gen_node_id(++node_count, "dot_opt"), _Input, Wv);

            nn_operand_t* Q = nn_operand_create(alloc, __gen_node_id(++node_count, "Q"), batch_size, head_dimens);
            nn_operand_t* K = nn_operand_create(alloc, __gen_node_id(++node_count, "K"), batch_size, head_dimens);
            nn_operand_t* V = nn_operand_create(alloc, __gen_node_id(++node_count, "V"), batch_size, head_dimens);


            cg_graph_link(_Input, dot_opt_q);
            cg_graph_link(Wq, dot_opt_q);
            cg_graph_link(dot_opt_q, Q);

            cg_graph_link(_Input, dot_opt_k);
            cg_graph_link(Wk, dot_opt_k);
            cg_graph_link(dot_opt_k, K);

            cg_graph_link(_Input, dot_opt_v);
            cg_graph_link(Wv, dot_opt_v);
            cg_graph_link(dot_opt_v, V);

            dott_opt_t* dott_opt = dott_opt_create(__gen_node_id(++node_count, "dott_opt"), Q, K);
            nn_operand_t* z1 = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), batch_size, batch_size);
            
            cg_graph_link(Q, dott_opt);
            cg_graph_link(K, dott_opt);
            cg_graph_link(dott_opt, z1);
            
            multiplys_opt_t* multiplys_opt = multiplys_opt_create(__gen_node_id(++node_count, "multiplys_opt"), z1, sqrt(head_dimens));
            nn_operand_t* z2 = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), batch_size, batch_size);

            cg_graph_link(z1, multiplys_opt);
            cg_graph_link(multiplys_opt, z2);

            softmax_opt_t* softmax_opt = softmax_opt_create(__gen_node_id(++node_count, "softmax_opt"), z2);
            nn_operand_t* z3 = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), batch_size, batch_size);

            cg_graph_link(z2, softmax_opt);
            cg_graph_link(softmax_opt, z3);
            
            dot_opt_t* dot_opt = dot_opt_create(__gen_node_id(++node_count, "dot_opt"), z3, V);
            nn_operand_t* z4   = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), batch_size, head_dimens);

            cg_graph_link(z3, dot_opt);
            cg_graph_link(V, dot_opt);
            cg_graph_link(dot_opt, z4);

            cg_list_push(build_stack, z4);

            cg_list_push(nodes_list, Wq);
            cg_list_push(nodes_list, Wk);
            cg_list_push(nodes_list, Wv);

            cg_list_push(nodes_list, dot_opt_q);
            cg_list_push(nodes_list, dot_opt_k);
            cg_list_push(nodes_list, dot_opt_v);

            cg_list_push(nodes_list, Q);
            cg_list_push(nodes_list, K);
            cg_list_push(nodes_list, V);

            cg_list_push(nodes_list, dott_opt);
            cg_list_push(nodes_list, z1);
            cg_list_push(nodes_list, multiplys_opt);
            cg_list_push(nodes_list, z2);
            cg_list_push(nodes_list, softmax_opt);
            cg_list_push(nodes_list, z3);
            cg_list_push(nodes_list, dot_opt);
            cg_list_push(nodes_list, z4);
        }

        // contact head here
        contact_opt_t* contact_opt = contact_opt_create(__gen_node_id(++node_count, "contact_opt"));
        for (int i=0; i<head; ++i) {
            nn_operand_t* z = (nn_operand_t*) cg_list_pop(build_stack);
            contact_opt_add_operand(contact_opt, z);
            cg_graph_link(z, contact_opt);
        }
        nn_operand_t* z5 = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), batch_size, feature_dims);
        cg_graph_link(contact_opt, z5);

        nn_operand_t* W0 = nn_operand_create(alloc, __gen_node_id(++node_count, "w"), feature_dims, feature_dims);
        dot_opt_t* dot_opt1 = dot_opt_create(__gen_node_id(++node_count, "dot_opt"), z5, W0);

        cg_graph_link(z5, dot_opt1);
        cg_graph_link(W0, dot_opt1);
        
        nn_operand_t* z6 = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), feature_dims, feature_dims);
        cg_graph_link(dot_opt1, z6);

        cg_list_push(build_stack, z6);

        cg_list_push(nodes_list, contact_opt);
        cg_list_push(nodes_list, z5);
        cg_list_push(nodes_list, W0);
        cg_list_push(nodes_list, dot_opt1);
        cg_list_push(nodes_list, z6);
        return 0;
    } else if (!_Input) {
        CG_DEBUG("Error <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    } else {
        CG_DEBUG("Error <%d@%s>: _Input is not x\n", __LINE__, __FILE__);
    }
    return 0;
}

int nn_add_norm(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list)
{
    int node_count = cg_list_size(nodes_list);

    nn_operand_t* x1 = cg_list_pop(build_stack);
    nn_operand_t* x2 = cg_list_pop(build_stack);

    if (!x1 || !x2 
        || (!nn_operand_is(x1, "x") && !nn_operand_is(x1, "x_norm")) 
        || (!nn_operand_is(x2, "x") && !nn_operand_is(x2, "x_norm"))
        || (nn_operand_is(x1, "x") && !nn_operand_is(x2, "x_norm"))
        || (nn_openand_is(x2, "x") && !nn_operand_is(x1, "x_norm"))
    ) {
        if (!x1) 
            CG_DEBUG("Error <%d@%s>: x1 is NULL\n", __LINE__, __FILE__);

        if (!x2)
            CG_DEBUG("Error <%d@%s>: x2 is NULL\n", __LINE__, __FILE__);
        
        if (x1 && x2) 
            CG_DEBUG("Error <%d@%s>: x1(%s) or x2(%s) is wrong type\n", __LINE__, __FILE__, CG_NODE_ID(x1), CG_NODE_ID(x2));
        
        return -1;
    }

    nn_opreand_t* z = nn_operand_create(alloc, __gen_node_id(++node_count, "x"), 1, 1);

    layer_norm_opt_t* operator = layre_norm_opt_create(\
        __gen_node_id(++node_count, "layer_norm"), \
        nn_operand_is(x1, "x")? x1: x2, \
        nn_operand_is(x2, "x_norm")? x2: x1\
    );
    
    cg_graph_link(operator, z);
    cg_graph_link(x1, operator);
    cg_graph_link(x2, operator);
    
    cg_list_push(nodes_list, z);
    cg_list_push(nodes_list, operator);
    cg_list_push(nodes_list, x1);
    cg_list_push(nodes_list, x2);

    cg_list_push(build_stack, z);

    return 0;
}