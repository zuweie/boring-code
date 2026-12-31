/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-03-15 15:56:08
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 16:17:35
 * @FilePath: /boring-code/src/deep_learning/nn_operator/relu_opt.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_RELU_H__
#define __NN_OPT_RELU_H__

#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_operator.h"

typedef struct nn_var nn_var_t;

typedef struct relu_opt
{
    cg_operator_t operator;
    nn_var_t* x;

} relu_opt_t;

static inline int __relu_calc(cg_operator_t* thiz, cg_operand_t* out) 
{
    relu_opt_t* operator       = (cg_operator_t*) thiz;

    CG_DEBUG("calculate @ %s: \n", CG_NODE_ID(operator));
    CG_DEBUG("%s = relu(%s) \n",   CG_NODE_ID(out), CG_NODE_ID(operator->x));
    return 0;
}

static inline int __relu_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    relu_opt_t* operator = (cg_operator_t*) thiz;

    CG_DEBUG("differentiate @ %s: \n", CG_NODE_ID(operator));
    if (variant == operator->x) {
        CG_DEBUG("delta %s = delta relu (%s) ⊙ env_gradient(%s)\n", CG_NODE_ID(operator->x), CG_NODE_ID(operator->x), CG_NODE_ID(in_gard));
    } else {
        CG_DEBUG("ERROR! %s is not belong %s \n", CG_NODE_ID(variant), CG_NODE_ID(operator));
        return -1;
    }
    return 0;
}

static inline relu_opt_t* relu_opt_create(const char* id, nn_var_t* variant)
{
    relu_opt_t* opt = (relu_opt_t*) malloc (sizeof(relu_opt_t));
    cg_operator_init(opt, id, __relu_calc, __relu_diff, NULL);
    opt->x          = variant;
    cg_graph_link(variant, opt);
    return opt;
}


#endif