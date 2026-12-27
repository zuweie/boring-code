/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-12-26 21:18:57
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-27 21:59:56
 * @FilePath: /boring-code/src/deep_learning/nn_opts/nn_operator_adds.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPERATOR_ADDS_H__
#define __NN_OPERATOR_ADDS_H__
#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_operator.h"

typedef struct nn_operand nn_operand_t;

typedef struct adds_opt
{
    cg_operator_t operator;
    nn_operand_t* x1;
    float         x2;

} adds_opt_t;

#endif