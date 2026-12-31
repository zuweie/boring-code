/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-03-15 18:34:49
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 16:51:42
 * @FilePath: /boring-code/src/deep_learning/nn_library/nn_operator_mse.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%A
 */
#ifndef __NN_OPT_MSE_H__
#define __NN_OPT_MSE_H__
#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_operator.h"

typedef struct nn_var nn_var_t;

typedef struct mse_opt {

    cg_operator_t operator;
    nn_var_t* x;
    nn_var_t* labels;

} mse_opt_t;

static inline int __mse_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    mse_opt_t* operator   = (mse_opt_t*) thiz;
    nn_var_t* x       = operator->x;
    nn_var_t* labels  = operator->labels;

    CG_DEBUG("calculate @ %s\n", CG_NODE_ID(operator));
    CG_DEBUG("%s = (%s - %s)^2 \n", CG_NODE_ID(out), CG_NODE_ID(x), CG_NODE_ID(labels));
    return 0;
}

static inline int __mse_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    mse_opt_t* operator = (mse_opt_t*) thiz;
    nn_var_t* x      = operator->x;
    nn_var_t* labels = operator->labels;
    
    CG_DEBUG("differentiate @ %s\n", CG_NODE_ID(operator));
    if (variant == x) {
        CG_DEBUG("delta %s = (%s - %s) X env_gradient(%s)\n", CG_NODE_ID(x), CG_NODE_ID(x), CG_NODE_ID(labels), CG_NODE_ID(in_gard));
    } else if (variant == labels) {
        CG_DEBUG("delta %s is no need\n", CG_NODE_ID(labels));
    } else {
        CG_DEBUG("ERROR! %s is not belong %s\n", CG_NODE_ID(variant), CG_NODE_ID(operator));
    }
    return 0;
}

static inline mse_opt_t* mse_opt_create(const char* id, nn_var_t* variant, nn_var_t* labels) {

    mse_opt_t* opt = (mse_opt_t*) malloc (sizeof(mse_opt_t));
    cg_operator_init(opt, id, __mse_calc, __mse_diff, NULL);

    opt->x      = variant;
    opt->labels = labels;

    cg_graph_link(variant, opt);
    cg_graph_link(labels, opt)
    return opt;
}

#endif