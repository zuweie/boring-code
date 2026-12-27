/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-12-26 21:18:48
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-27 22:00:51
 * @FilePath: /boring-code/src/deep_learning/nn_opts/nn_operator_add.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPERATOR_ADD_H__
#define __NN_OPERATOR_ADD_H__
#include "deep_learning/compute_graph2/cg_operator.h"
#include "deep_learning/compute_graph2/cg_debug.h"

typedef struct nn_operand nn_operand_t;

typedef struct add_opt
{
    cg_operator_t operator;
    nn_operand_t* x1;
    nn_operand_t* x2;

} add_opt_t;

static inline __add_opt_calc()
{

}

static inline __add_opt_diff()
{
    
}

static inline add_opt_t* add_opt_create ()
{
    
}



#endif