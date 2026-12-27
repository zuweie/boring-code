/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-12-26 21:21:55
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-27 10:07:27
 * @FilePath: /boring-code/src/deep_learning/nn_opts/nn_operator_multiplys.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%
 */
#ifndef __NN_OPERATOR_MULTIPLYS_H__
#define __NN_OPERATOR_MULTIPLYS_H__
typedef struct nn_operand nn_operand_t;

typedef struct multiplys_opt
{
    cg_operator_t operator;
    nn_operand_t* x1;
    float;        x2;

} multiplys_opt_t;

#endif