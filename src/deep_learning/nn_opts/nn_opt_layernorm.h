/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-11-22 20:10:42
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 16:10:31
 * @FilePath: /boring-code/src/deep_learning/nn_library/nn_layernorm.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPT_LAYERNORM_H__
#define __NN_OPT_LAYERNORM_H__

#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_operator.h"
#include "deep_learning/compute_graph2/cg_debug.h"

typedef struct nn_var nn_var_t;

typedef struct layer_norm_opt {

    cg_operator_t operator;
    nn_var_t* x;
    nn_var_t* norm;

} layer_norm_opt_t;


static inline int __layer_norm_cal(cg_operator_t* thiz, cg_operand_t* out)
{
    CG_DEBUG("calculate: layer_norm_cal\n");
    return 0;
} 

static inline int __layer_norm_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    CG_DEBUG("calculate: layer_norm_diff\n");
    return 0;
}

static inline layer_norm_opt_t* layre_norm_opt_create(const char* id, nn_var_t* x, nn_var_t* norm)
{
    layer_norm_opt_t* opt = (layer_norm_opt_t*) malloc (sizeof(layer_norm_opt_t));
    cg_operator_init(opt, id, __layer_norm_cal, __layer_norm_diff, NULL);
    opt->x    = x;
    opt->norm = norm;
    cg_graph_link(x, opt);
    cg_graph_link(norm, opt);
    return opt;
}
#endif