/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-09-06 11:54:12
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2027-01-01 00:31:17
 * @FilePath: /boring-code/src/deep_learning/library/operator_sqrsum.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __OPT_SQRSUM_H__
#define __OPT_SQRSUM_H__

#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_operator.h"

typedef struct var var_t;

typedef struct  sqrsum_opt
{
    cg_operator_t operator;
    float lamada;
    var_t* x;

} sqrsum_opt_t;

static inline int __sqrsum_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    operand_t* x = ((sqrsum_opt_t*) thiz)->x;
    CG_DEBUG("calculate @ %s: \n %s = \\lamada * sqr( %s * %s) \n", CG_NODE_ID(thiz), CG_NODE_ID(out), CG_NODE_ID(x), CG_NODE_ID(x));
    return 0;
}

static inline __sqrsum_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    operand_t* x = ((sqrsum_opt_t*) thiz)->x;
    CG_DEBUG("differentiate @ %s :\n delta %s = (lamada * 2 * %s) X in_gard(%s)\n", CG_NODE_ID(thiz), CG_NODE_ID(x), CG_NODE_ID(x), CG_NODE_ID(in_gard));
    return 0;
}

static inline sqrsum_opt_t* sqrsum_opt_create(const char* id, var_t* variant, float lamada) 
{
    sqrsum_opt_t* opt = (sqrsum_opt_t*) malloc (sizeof(sqrsum_opt_t));
    cg_operator_init(opt, id, __sqrsum_calc, __sqrsum_diff, NULL);
    opt->x            = variant;
    opt->lamada       = lamada;
    
    cg_graph_link(variant, opt);

    return opt;
}

#endif
