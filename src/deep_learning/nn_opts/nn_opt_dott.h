/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-12-30 19:31:12
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 16:00:30
 * @FilePath: /boring-code/src/deep_learning/nn_opts/nn_operator_dotT.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_DOTT_H__
#define __NN_OPT_DOTT_H__

#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_operator.h"
#include "deep_learning/compute_graph2/cg_debug.h"

typedef struct nn_var nn_var_t;

typedef struct dott_opt
{
    cg_operator_t operator;
    nn_var_t* x1;
    nn_var_t* x2;

} dott_opt_t;

static inline int __dott_opt_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    dott_opt_t* opt = (dott_opt_t*) thiz;
    CG_DEBUG("calculate@%s: %s = %s dot %s\n", CG_NODE_ID(thiz), CG_NODE_ID(out), CG_NODE_ID(opt->x1), CG_NODE_ID(opt->x2));
    return 0;
}

static inline int __dott_opt_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    dott_opt_t* opt = (dott_opt_t*) thiz;
    CG_DEBUG("diff@%s: "\n, CG_NODE_ID(opt))
    return 0;
}
static inline dott_opt_t* dott_opt_create(const char* id, nn_var_t* x1, nn_var_t* x2)
{
    dott_opt_t* opt = (dott_opt_t*) malloc (sizeof(dott_opt_t));
    cg_operator_init(opt, id, __dott_opt_calc, __dott_opt_diff, NULL);
    opt->x1 = x1;
    opt->x2 = x2;
    
    cg_graph_link(x1, opt);
    cg_graph_link(x2, opt);
    
    return opt;
}


#endif