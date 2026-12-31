/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-12-26 21:18:48
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 15:52:54
 * @FilePath: /boring-code/src/deep_learning/nn_opts/nn_operator_add.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_CONTACT_H__
#define __NN_OPT_CONTACT_H__
#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_operator.h"
#include "deep_learning/compute_graph2/cg_list.h"
#include "deep_learning/compute_graph2/cg_debug.h"

typedef struct nn_var nn_var_t;

typedef struct contact_opt
{
    cg_operator_t operator;
    cg_list_t* vars;

} contact_opt_t;

static inline int __contact_opt_reset(cg_operator_t* thiz) 
{
    contact_opt_t* opt = (contact_opt_t*)thiz;
    cg_list_recycle(opt->vars, NULL);
    return 0;
}

static inline int __contact_opt_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    CG_DEBUG("calculate @%s", CG_NODE_ID(thiz));
    return 0;
}

static inline init __contact_opt_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    CG_DEBUG("diff @%s: \n", CG_NODE_ID(opt));
    return 0;
}

static inline int contact_opt_add_var(cg_operator_t* thiz,  nn_var_t* var)
{
    contact_opt_t* opt = (contact_opt_t*) thiz;
    cg_list_push(opt->vars, var);
    cg_graph_link(var, opt)
    return 0;
}

static inline contact_opt_t* contact_opt_create (const char* id)
{
    contact_opt_t* opt = (contact_opt_t*) malloc (sizeof (contact_opt_t));
    cg_operator_init(opt, id, __contact_opt_calc, __contact_opt_diff, __contact_opt_reset);
    opt->vars = cg_list_create();
    return opt;
} 

#endif