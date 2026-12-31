/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-03-15 13:06:19
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 16:08:42
 * @FilePath: /boring-code/src/deep_learning/nn_operator/linear_opt.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_LINEAR_H__
#define __NN_OPT_LINEAR_H__

#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_list.h"
#include "deep_learning/compute_graph2/cg_tensor.h"
#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_operator.h"

typedef struct nn_var nn_var_t;

typedef struct linear_opt {

    cg_operator_t operator;
    nn_var_t* x;
    nn_var_t* W;
    nn_var_t* b;

} linear_opt_t;


static inline int __linear_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    cg_operand_t* out_operand = (cg_operand_t*) out;
    linear_opt_t* operator    = (linear_opt_t*) thiz;

    nn_var_t* x        = operator->x;
    nn_var_t* W        = operator->W;
    nn_var_t* b        = operator->b;

    CG_DEBUG("calculate @ %s operator:\n", CG_NODE_ID(operator));
    CG_DEBUG(" %s = %s X %s + %s\n", CG_NODE_ID(out_operand), CG_NODE_ID(W), CG_NODE_ID(x), CG_NODE_ID(b));
    return 0;
}

static inline int __linear_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    linear_opt_t* operator = (linear_opt_t*) thiz;
    nn_var_t* x        = operator->x;
    nn_var_t* W        = operator->W;
    nn_var_t* b        = operator->b;
    
    CG_DEBUG("differentinate @ %s operator\n", CG_NODE_ID(operator));
    
    if (variant == x) {
        
        CG_DEBUG("delta %s = (%s)^T X env_gradient(%s)\n", CG_NODE_ID(x), CG_NODE_ID(W), CG_NODE_ID(in_gard));

    } else if (variant == W) {

        CG_DEBUG("delta %s = (%s)^T X env_gradient(%s)\n", CG_NODE_ID(W), CG_NODE_ID(x), CG_NODE_ID(in_gard));

    } else if (variant == b) {

        CG_DEBUG("delta %s = 1 X env_gradient(%s)\n", CG_NODE_ID(b), CG_NODE_ID(in_gard));

    } else {

        CG_DEBUG("Error! object to been different is no belong %s\n", CG_NODE_ID(operator));

    }
    return 0;
}

static inline linear_opt_t* linear_opt_create(const char* id, nn_var_t* x, nn_var_t* W, nn_var_t* b) 
{
    linear_opt_t* opt = (linear_opt_t*) malloc (sizeof(linear_opt_t));
    cg_operator_init(opt, id, __linear_calc, __linear_diff, NULL);

    opt->x = x;
    opt->W = W;
    opt->b = b;
    
    cg_graph_link(x, opt);
    cg_graph_link(W, opt);
    cg_graph_link(b, opt):

    return opt;
}

#endif