/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-12-26 21:18:48
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 15:37:11
 * @FilePath: /boring-code/src/deep_learning/nn_opts/nn_operator_add.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_ADD_H__
#define __NN_OPT_ADD_H__
#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_operator.h"
#include "deep_learning/compute_graph2/cg_debug.h"

typedef struct nn_operand nn_operand_t;

typedef struct add_opt
{
    cg_operator_t operator;
    nn_operand_t* x1;
    nn_operand_t* x2;

} add_opt_t;

static inline int __add_opt_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    add_opt_t* opt = (add_opt_t*) thiz;
    CG_DEBUG("calculate @%s: %s = %s + %s \n", CG_NODE_ID(opt), CG_NODE_ID(out), CG_NODE_ID(opt->x1), CG_NODE_ID(opt->x2));
    return 0;
}

static inline init __add_opt_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    add_opt_t* opt = (add_opt_t*) thiz;
    CG_DEBUG("diff @%s: \n", CG_NODE_ID(opt));
    return 0;
}

static inline add_opt_t* add_opt_create (const char* id, nn_operand_t* x1, nn_operand_t* x2)
{
    add_opt_t* opt = (add_opt_t*) malloc (sizeof (add_opt_t));
    cg_operator_init(opt, id, __add_opt_calc, __add_opt_diff, NULL);
    opt->x1 = x1;
    opt->x2 = x2;
    cg_graph_link(x1, opt);
    cg_graph_link(x2, opt);
    return opt;
} 

#endif