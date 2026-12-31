/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-07-25 23:25:10
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-31 15:36:06
 * @FilePath: /boring-code/src/deep_learning/nn_library/nn_operand.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_VAR_H__
#define __NN_VAR_H__
#include <stdlib.h>
#include "deep_learning/compute_graph2/cg_graph.h"
#include "deep_learning/compute_graph2/cg_tensor.h"
#include "deep_learning/compute_graph2/cg_operand.h"

typedef struct nn nn_t;
typedef struct cg_vertex cg_vertex_t;

typedef struct nn_var {

    cg_operand_t _base;
    cg_tensor_t* x;
    cg_tensor_t* Gx;

} nn_var_t;

static inline int __reset(cg_operand_t* thiz) {
    cg_tensor_recycle(((nn_var_t*)thiz)->x);
    cg_tensor_recycle(((nn_var_t*)thiz)->Gx);
    return 0;
}

static inline nn_var_t* nn_var_create(cg_allocator_t* alloc, const char* id, cg_operator_t* producer)
{
    nn_var_t* var = (nn_var_t*) malloc (sizeof(nn_var_t));
    cg_operand_init(var, id, __reset);
    var->Gx = cg_tensor_create(alloc, 2, 1, 1);
    var->x  = cg_tensor_create(alloc, 2, 1, 1);
    if (producer) {
        cg_graph_link(producer, var);
    }
    return var;
}

static inline nn_var_t* nn_var_create_by_dimens(cg_allocator_t* alloc, char* id, int rows, int cols, cg_operator_t* producer)
{
    nn_var_t* var = (nn_var_t*) malloc (sizeof(nn_var_t));
    cg_operand_init(operand, id, __reset);
    var->x  = cg_tensor_create(alloc, 2, rows, cols);
    var->Gx = cg_tensor_create(alloc, 2, rows, cols);
    if (producer) {
        cg_graph_link(producer, var);
    }
    return var;
}

#endif