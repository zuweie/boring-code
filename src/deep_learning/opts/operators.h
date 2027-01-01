/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-08-22 10:01:50
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2027-01-01 22:33:19
 * @FilePath: /boring-code/src/deep_learning/library/utility.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __OPERATORS_H__
#define __OPERATORS_H__

typedef struct cg_allocator cg_allocator_t;
typedef struct cg_list cg_list_t;
typedef struct cg_node cg_node_t;
typedef struct var var_t;


int node_is(cg_node_t* node, const char* type);
// 线性运算
int linear(cg_allocator_t* alloc, cg_list_t* build_stack, int out_dimens);
// relu 激活
int relu(cg_allocator_t* alloc, cg_list_t* build_stack);
// softmax
int softmax(cg_allocator_t* alloc, cg_list_t* build_stack);
// most square error
int mse(cg_allocator_t* alloc, cg_list_t* build_stack);
// corss entropy
int crossentropy(cg_allocator_t* alloc, cg_list_t* build_stack);
// regular
int regular(cg_allocator_t* alloc, cg_list_t* build_stack, float lamada);
// embedding
int embdeeing(cg_allocator_t* alloc, cg_list_t* build_stack);
// positional encodeing
int positional_encoding(cg_allocator_t* alloc, cg_list_t* build_stack);
// multi head attention
int multi_head_self_attention(cg_allocator_t* alloc, cg_list_t* build_stack,  int feature_dims, int head);
// add & norm
int add_norm(cg_allocator_t* alloc, cg_list_t* build_stack);
// feed forward
int feed_forward(cg_allocator_t* alloc, cg_list_t* build_stack);

#endif