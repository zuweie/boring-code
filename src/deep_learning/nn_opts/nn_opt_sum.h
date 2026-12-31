/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-09-06 14:01:12
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 16:52:01
 * @FilePath: /boring-code/src/deep_learning/nn_library/nn_operator_sum.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_SUM_H__
#define __NN_OPT_SUM_H__

#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_list.h"
#include "deep_learning/compute_graph2/cg_operator.h"

typedef struct nn_var nn_var_t;

typedef struct sum_opt
{
    cg_operator_t operator;
    cg_list_t* xs;
    
} sum_opt_t;

static inline int __sum_reset(cg_operator_t* thiz) 
{
    return cg_list_recycle( ((sum_opt_t*)thiz)->xs, NULL );
}

static inline int __sum_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    sum_opt_t* thiz_opt  = thiz;
    nn_operand_t* x      = NULL;
    CG_DEBUG("calculate @ %s:\n %s = ", CG_NODE_ID(thiz), CG_NODE_ID(out));
    cg_list_node_t* first = CG_LIST_TOP(thiz_opt->xs);
    while(first != CG_LIST_HEAD(thiz_opt->xs)) {
        
        x = first->ref;
        if (first->prev != CG_LIST_HEAD(thiz_opt->xs)) {
            CG_DEBUG( "%s + ", CG_NODE_ID(x));
        } else {
            CG_DEBUG("%s \n", CG_NODE_ID(x) );
        }
        first = first->prev;
    }
    return 0;
}

static inline int __sum_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    CG_DEBUG("differentiate @ %s: delta %s = 1 X in_gard(%s) \n", CG_NODE_ID(thiz), CG_NODE_ID(variant), CG_NODE_ID(in_gard));
    return 0;
}

static inline int sum_opt_add_var(sum_opt_t* opt, nn_var_t* variant) 
{
    cg_graph_link(variant, opt);
    return cg_list_push(opt->xs, variant);
}

static inline sum_opt_t* sum_opt_create(const char* id) 
{
    sum_opt_t* opt = (sum_opt_t*) malloc (sizeof(sum_opt_t));
    cg_operator_init(sum_opt, id, __sum_calc, __sum_diff, __sum_reset);
    opt->xs        = cg_list_create();
    return opt;
}
#endif