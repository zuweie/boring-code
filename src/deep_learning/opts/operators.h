/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-08-22 10:01:50
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2027-01-01 00:32:37
 * @FilePath: /boring-code/src/deep_learning/library/utility.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __OPERATORS_H__
#define __OPERATORS_H__

typedef struct cg_allocate cg_allocate_t;
typedef struct cg_list cg_list_t;
typedef struct cg_node cg_node_t;
typedef struct var var_t;


// 线性运算
int linear(cg_allocator_t* alloc, cg_list_t* build_stack, int in_dimens, int out_dimens, cg_list_t* node_list);
// relu 激活
int relu(cg_allocator_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list);
// softmax
int softmax(cg_allocator_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list);
// most square error
int mse(cg_allocator_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list);
// corss entropy
int crossentropy(cg_allocator_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list);
// regular
int regular(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list, float lamada);
// embedding
int embdeeing(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list);
// positional encodeing
int positional_encoding(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list);
// multi head attention
int multi_head_self_attention(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list, int feature_dims, int head, int per_dimens);
// add & norm
int add_norm(cg_allocate_t* alloc, cg_list_t* build_stack, cg_list_t* nodes_list);
// feed forward
int feed_forward(cg_alloc_t* alloc, cg_list_t* build_stack);

#endif