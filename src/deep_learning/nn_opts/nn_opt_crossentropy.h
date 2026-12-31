/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-03-15 20:37:57
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 16:51:20
 * @FilePath: /boring-code/src/deep_learning/nn_operators/crossentropy_opt.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_CROSSENTROPY_H__
#define __NN_OPT_CROSSENTROPY_H__

#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_operator.h"

typedef struct nn_var nn_var_t;

typedef struct crossentropy_opt {

    cg_operator_t operator;
    nn_var_t* x;
    nn_var_t* labels;

} crossentropy_opt_t;

static inline int __crx_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    crossentropy_opt_t* operator   = (crossentropy_opt_t*) thiz;
    nn_var_t* x       = operator->x;
    nn_var_t* labels  = operator->labels;

    CG_DEBUG("calculate @ %s\n", CG_NODE_ID(operator));
    CG_DEBUG("%s = - softmax(%s) * log(%s) \n", CG_NODE_ID(out), CG_NODE_ID(x), CG_NODE_ID(labels));
    return 0;
}

static inline int __crx_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    crossentropy_opt_t* operator = (crossentropy_opt_t*) thiz;
    nn_var_t* x      = operator->x;
    nn_var_t* labels = operator->labels;
    
    CG_DEBUG("differentiate @ %s\n", CG_NODE_ID(operator));
    if (variant == x) {
        CG_DEBUG("delta %s = (%s - %s) X env_gradient(%s)\n", CG_NODE_ID(x), CG_NODE_ID(x), CG_NODE_ID(labels), CG_NODE_ID(in_gard));
    } else if (variant == labels) {
        CG_DEBUG("delta %s is useless\n", CG_NODE_ID(labels));
    } else {
        CG_DEBUG("ERROR! %s is not belong %s\n", CG_NODE_ID(variant), CG_NODE_ID(operator));
    }
    return 0;
}

static inline crossentropy_opt_t* crossentropy_opt_create( const char* id, nn_var_t* variant, nn_var_t* labels) {

    crossentropy_opt_t* opt = (crossentropy_opt_t*) malloc (sizeof(crossentropy_opt_t));
    cg_operator_init(operator, id, __crx_calc, __crx_diff, NULL);

    opt->x       = variant;
    opt->labels  = labels;

    cg_graph_link(variant, opt);
    cg_graph_link(labels, opt);

    return opt;
}

#endif