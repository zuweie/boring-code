/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-12-26 21:18:57
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 16:51:02
 * @FilePath: /boring-code/src/deep_learning/nn_opts/nn_operator_adds.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_ADDS_H__
#define __NN_OPT_ADDS_H__
#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_operator.h"

typedef struct nn_var nn_var_t;

typedef struct adds_opt
{
    cg_operator_t operator;
    nn_var_t* x1;
    float     x2;

} adds_opt_t;

static inline int __add_opt_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    adds_opt_t* opt = (adds_opt_t*) thiz;
    CG_DEBUG("calculate @%s: %s = %s + %f \n", CG_NODE_ID(opt), CG_NODE_ID(out), CG_NODE_ID(opt->x1), opt->x2);
    return 0;
}

static inline init __add_opt_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    CG_DEBUG("diff @%s: \n", CG_NODE_ID(thiz));
    return 0;
}

static inline adds_opt_t* add_opt_create (const char* id, nn_var_t* x1, float x2)
{
    adds_opt_t* opt = (adds_opt_t*) malloc (sizeof (adds_opt_t));
    cg_operator_init(opt, id, __add_opt_calc, __add_opt_diff, NULL);
    opt->x1 = x1;
    opt->x2 = x2;
    cg_graph_link(x1, opt);
    return opt;
} 
#endif