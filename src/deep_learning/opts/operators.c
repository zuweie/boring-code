/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-08-22 10:01:59
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2027-01-01 17:43:20
 * @FilePath: /boring-code/src/deep_learning/library/utility.c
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

#include "var.h"
#include "opt_linear.h"
#include "opt_relu.h"
#include "opt_softmax.h"
#include "opt_mse.h"
#include "opt_crossentropy.h"
#include "opt_sqrsum.h"
#include "opt_sum.h"
#include "opt_embedding.h"
#include "opt_positional_encoding.h"
#include "opt_multi_head_self_attention.h"
#include "opt_layernorm.h"
#include "opt_add.h"
#include "opt_multiplys.h"
#include "opt_dot.h"
#include "opt_dott.h"
#include "opt_contact.h"
#include "operators.h"

static char cg_node_naming[64];
static char cg_node_type[64];
static unsigned long cg_node_count = 0l;

static inline char* node_id(const char* prefix)
{
    snprintf(cg_node_naming, 64, "%s@%d", prefix, ++cg_node_count);
    return cg_node_naming;
}

static inline char* node_is(cg_node_t* node, const char* type)
{
    return strstr(CG_NODE_ID(node), type) != NULL;
}

// 线性运算
int linear(cg_allocator_t* alloc, cg_list_t* build_stack, int out_dimens)
{

    var_t* _Input = cg_list_pop(build_stack);

    if (_Input && node_is(_Input, "x")) {
        // every thing is OK keep going
        int in_dimens = SHAPE_DIMENS(_Input->x->shape, 0);
                    // z = Wx+b
        var_t *W = var_create_by_dimens(alloc, node_id("W"), out_dimens, in_dimens, NULL);
        var_t *b = var_create_by_dimens(alloc, node_id("b"), out_dimens, 1);
        linear_opt_t *linear_opt = linear_opt_create(node_id("linear_opt"), _Input, W, b);
        var_t *z = var_create(alloc, node_id("x"), linear_opt);

        cg_list_push(build_stack, W);
        cg_list_push(build_stack, z);
        
        return 0;

    } else if (!_Input) {
        CG_DEBUG("Error <%d@%s>: _Input is null\n", __LINE__, __FILE__);
    } else if (!node_is(_Input, "x")) {
        CG_DEBUG("Error <%d@%s>: pop up node is a \'%s\', not a \'x\'\n", __LINE__, __FILE__, node_typeof(_Input));
    }
    return -1;
}

// relu 激活
int relu(cg_allocator_t* alloc, cg_list_t* build_stack)
{
    var_t* _Input = cg_list_pop(build_stack);

    if (_Input && node_is(_Input, "x")) {

        relu_opt_t* relu = relu_opt_create(node_id("relu_opt"), _Input);
        // ok create the relu
        // z 的大小与 _Input 一样大。
        var_t* z  = var_create(alloc, node_id("x"), relu);
        cg_list_push(build_stack, z);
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
int softmax(cg_allocator_t* alloc, cg_list_t* build_stack)
{
    var_t* _Input = cg_list_pop(build_stack);
    if (_Input && node_is(_Input, "x")) {

        softmax_opt_t* softmax = softmax_opt_create(node_id("softmax_opt"), _Input);
        var_t* z = var_create(alloc, node_id("out"), softmax);
        cg_list_push(build_stack, z);

        return 0;

    } else if (_Input) {
        CG_DEBUG("Error: <%d@%s>: _Input(%s) is not a \'x\'\n", __LINE__, __FILE__, CG_NODE_ID(_Input));
    } else {
        CG_DEBUG("Error: <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    }
    return -1;
}

// most square error
int mse(cg_allocator_t* alloc, cg_list_t* build_stack)
{
    var_t* _Input = cg_list_pop(build_stack);
    if (_Input && node_is(_Input, "x")) {


        var_t* labls  = var(alloc, node_id("labels"), NULL);
        mse_opt_t* mse   = mse_opt_create(node_id("mse_opt"), _Input, labls);
        var_t* _Loss  = var_create(alloc, node_id("loss"), mse);
        cg_list_push(build_stack, _Loss);

        return 0;

    } else if (_Input) {
        CG_DEBUG("Error: <%d@%s>: _Input(%s) is not a \'x\'\n", __LINE__, __FILE__, CG_NODE_ID(_Input));
    } else{
        CG_DEBUG("Error: <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    }
    return -1;
}

// corss entropy
int crossentropy(cg_allocator_t* alloc, cg_list_t* build_stack)
{
    var_t* _Input = cg_list_pop(build_stack);
    if (_Input && node_is(_Input, "x")) {

        var_t* labls  = var_create(alloc, node_id("labels"), NULL);
        crossentropy_opt_t* crx = crossentropy_opt_create(node_id("corssentropy_opt"), _Input, labls);
        var_t* _Loss  = var_create(alloc, node_id("loss"), crx);
        
        cg_list_push(build_stack, _Loss);
        
        return 0;

    } else if (_Input) {
        CG_DEBUG("Error: <%d@%s>: _Input(%s) is not a \'x\'\n", __LINE__, __FILE__, CG_NODE_ID(_Input));
    } else{
        CG_DEBUG("Error: <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    }
    return -1;
}



int regular(cg_allocate_t* alloc, cg_list_t* build_stack, float lamada) 
{
    // TODO 1: check all item in build stack is OK
    int all_is_W  = 1;
    int have_loss = 0;

    // check it first
    cg_list_node_t* first = CG_LIST_TOP(build_stack);
    while (first != CG_LIST_HEAD(build_stack)) {
        if (node_is(first->ref, "loss")) {
            have_loss = 1;
        } else if (!node_is(first->ref, "W")) {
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
        var_t* _Input     = NULL;
        sum_opt_t* sum_opt   = sum_opt_create(node_id("sum_opt"));
        var_t* _Loss      = var_create(alloc, node_id("loss"), sum_opt);

        while ( _Input = cg_list_pop(build_stack) ) {
            
            if (node_is(_Input, "W")) {
                // TODO: create a WW2
                sqrsum_opt_t* sqrsum_opt = sqrsum_opt_create(node_id("sqrsum_opt"), _Input, lamada);
                var_t* z              = var_create(alloc, node_id("ww2"), sqrsum_opt);

                sum_opt_add_variant(sum_opt, z);
            } else {
                // is a loss
                sum_opt_add_var(sum_opt, _Input);
            }
        }
        cg_list_push(build_stack, _Loss);
        return 0;
    }
    return -1;
}

int embdeeing(cg_allocate_t* alloc, cg_list_t* build_stack)
{
    var_t* _Input = cg_list_pop(build_stack);

    if (_Input && node_is(_Input, "x")) {


        embedding_opt_t* embedding_opt \
            = embedding_opt_create(node_id("embedding_opt"), _Input);

        var_t* z \                
            = var_create(alloc, node_id("x"), embedding_opt);

        cg_list_push(build_stack, z);

        return 0;

    } else if (_Input == NULL) {
        CG_DEBUG("Error <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    } else {
        CG_DEBUG("Error <%d@%s>: _Input is not x\n", __LINE__, __FILE__);
    }
    return -1;
}

int positional_encoding(cg_allocate_t* alloc, cg_list_t* build_stack)
{
    var_t* _Input = cg_list_pop(build_stack);

    if (_Input && node_is(_Input, "x")) {


        positional_encoding_opt_t* positional_encoding_opt \
            = position_encoding_opt_create (node_id("positional_encoding_opt"), _Input);

        var_t* z \
            = var_create(alloc, node_id("x"), positional_encoding_opt);

        return 0;

    } else if (!_Input) {
        CG_DEBUG("Error <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    } else {
        CG_DEBUG("Error <%d@%s>: _Input is not x\n", __LINE__, __FILE__);
    }
    return -1;
}

int multi_head_self_attention(cg_allocate_t* alloc, cg_list_t* build_stack, int feature_dims, int head)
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

    var_t* _Input = cg_list_pop(build_stack);
    if (_Input && node_is("x")) {

        int batch_size  = operand_xrows(_Input);
        int head_dimens = feature_dims / head;
        
        for (int i=0; i<head; ++i) {

            // create Wq(i), Wk(i), Wv(i),
            var_t* Wq = var_create(alloc, node_id("Wq"), NULL);
            var_t* Wk = var_create(alloc, node_id("Wk"), NULL);
            var_t* Wv = var_create(alloc, node_id("Wv"), NULL);

            dot_opt_t* dot_opt_q = dot_opt_create(node_id("dot_opt"), _Input, Wq);
            dot_opt_t* dot_opt_k = dot_opt_create(node_id("dot_opt"), _Input, Wk);
            dot_opt_t* dot_opt_v = dot_opt_create(node_id("dot_opt"), _Input, Wv);

            var_t* Q = var_create(alloc, node_id("Q"), dot_opt_q);
            var_t* K = var_create(alloc, node_id("K"), dot_opt_k);
            var_t* V = var_create(alloc, node_id("V"), dot_opt_v);

            dott_opt_t* dott_opt = dott_opt_create(node_id("dott_opt"), Q, K);
            var_t* z1 = var_create(alloc, node_id("x"), dott_opt);

            multiplys_opt_t* multiplys_opt = multiplys_opt_create(node_id("multiplys_opt"), z1, sqrt(head_dimens));
            var_t* z2 = var_create(alloc, node_id("x"), multiplys_opt);


            softmax_opt_t* softmax_opt = softmax_opt_create(node_id("softmax_opt"), z2);
            var_t* z3 = var_create(alloc, node_id("x"), softmax_opt);
            
            dot_opt_t* dot_opt = dot_opt_create(node_id("dot_opt"), z3, V);
            var_t* z4   = var_create(alloc, node_id("x"), dot_opt);

            cg_list_push(build_stack, z4);
        }

        // contact head here
        contact_opt_t* contact_opt = contact_opt_create(node_id("contact_opt"));
        for (int i=0; i<head; ++i) {
            var_t* z = (var_t*) cg_list_pop(build_stack);
            contact_opt_add_var(contact_opt, z);
        }

        var_t* z5 = var_create(alloc, node_id("x"), contact_opt);
        var_t* W0 = var_create(alloc, node_id("w"), NULL);
        dot_opt_t* dot_opt1 = dot_opt_create(node_id("dot_opt"), z5, W0);
        var_t* z6 = var_create(alloc, node_id("x"), dot_opt1);
        cg_list_push(build_stack, z6);

        return 0;
    } else if (!_Input) {
        CG_DEBUG("Error <%d@%s>: _Input is NULL\n", __LINE__, __FILE__);
    } else {
        CG_DEBUG("Error <%d@%s>: _Input is not x\n", __LINE__, __FILE__);
    }
    return 0;
}

int add_norm(cg_allocate_t* alloc, cg_list_t* build_stack)
{
    var_t* x1 = cg_list_pop(build_stack);
    var_t* x2 = cg_list_pop(build_stack);

    if (!x1 || !x2 
        || (!node_is(x1, "x") && !node_is(x1, "x_norm")) 
        || (!node_is(x2, "x") && !node_is(x2, "x_norm"))
        || (node_is(x1, "x") && !node_is(x2, "x_norm"))
        || (openand_is(x2, "x") && !node_is(x1, "x_norm"))
    ) {
        if (!x1) 
            CG_DEBUG("Error <%d@%s>: x1 is NULL\n", __LINE__, __FILE__);

        if (!x2)
            CG_DEBUG("Error <%d@%s>: x2 is NULL\n", __LINE__, __FILE__);
        
        if (x1 && x2) 
            CG_DEBUG("Error <%d@%s>: x1(%s) or x2(%s) is wrong type\n", __LINE__, __FILE__, CG_NODE_ID(x1), CG_NODE_ID(x2));
        
        return -1;
    }
    
    layer_norm_opt_t* opt = layre_norm_opt_create(\
        node_id("layer_norm"), \
        node_is(x1, "x")? x1: x2, \
        node_is(x2, "x_norm")? x2: x1\
    );

    var_t* z = var_create(alloc, node_id("x"), opt);

    cg_list_push(build_stack, z);

    return 0;
}

int feed_forward(cg_alloc_t* alloc, cg_list_t* build_stack) 
{
    var_t* _Input = cg_list_pop(build_stack);
    if (_Input && node_is(_Input, "x")) {


        var_t* W = var_create(alloc, node_id("w"), NULL);
        var_t* b = var_create(alloc, node_id("b"), NULL);
        linear_opt_t* linear_opt = linear_opt_create(alloc, _Input, W, b);
        
        var_t* z = var_create(alloc, node_id("x"), linear_opt);
        
        relu_opt_t* relu_opt = relu_opt_create(node_id("relu_opt"), z);
        z = var_create(alloc, node_id("x"), relu_opt);

        W = var_create(alloc, node_id("w"), NULL);
        b = var_create(alloc, node_id("b"), NULL);
        
        linear_opt_t* linear_opt = linear_opt_create(alloc, z, W, b);
        z = var_create(alloc, node_id("x"), linear_opt);
        cg_list_push(build_stack, z);

        return 0;
    } else if (!_Input) {

        CG_DEBUG("Error <%d@%s>: _Input is null\n", __LINE__, __FILE__);

    } else {
        
        CG_DEBUG("Error <%d@%s>: _Input is not a x"\n, __LINE__, __FILE__);

    }

    return -1;
}