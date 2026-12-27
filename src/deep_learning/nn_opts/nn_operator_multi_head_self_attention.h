/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-09-17 22:15:14
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-27 10:07:04
 * @FilePath: /boring-code/src/deep_learning/nn_library/nn_operator_multi_head_attention.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __NN_OPERATOR_MULTI_HEAD_SELF_ATTENTION_H__
#define __NN_OPERATOR_NULTI_HEAD_SELF_ATTENTION_H__

#include "deep_learning/compute_graph2/cg_debug.h"
#include "deep_learning/compute_graph2/cg_operator.h"
#include "deep_learning/compute_graph2/cg_list.h"
typedef struct nn_operand nn_operand_t;

typedef struct multi_head_self_attention_opt {

    cg_operand_t operator;
    cg_list_t* WQs;
    cg_list_t* WKs;
    cg_list_t* WVs;
    int head_number;
    int per_head_dimen;

} multi_head_self_attention_opt_t;

static inline int __multi_head_self_attention_reset(cg_operator_t* thiz) 
{
    multi_head_self_attention_opt_t* operator = (multi_head_self_attention_opt_t*) thiz;
    cg_list_recycle(thiz->WQs);
    cg_list_recycle(thiz->Wks);
    cg_list_recycle(thiz->WVs);
    return 0;
}
static inline int __multi_head_self_attention_cal (cg_operator_t* thiz, cg_operand_t* out) 
{
    multi_head_self_attention_opt_t* operator = (multi_head_self_attention_opt_t*) thiz;
    CG_DEBUG("calculate multi head attention @ %s\n", CG_NODE_ID(thiz)); 
    CG_DEBUG("calculate softmax( Q dot K^T) dot V\n");
    return 0;
}

static inline int __multi_head_self_attention_diff (cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gards) 
{
    CG_DEBUG("diff multi head attention @ %s\n", CG_NODE_ID(thiz));
    return 0;
}

static inline multi_head_self_attention_opt_t* multi_head_self_attention_create(const char* id, nn_operand_t* variant, int head_number)
{
    multi_head_self_attention_opt_t* operator = (multi_head_self_attention_opt_t*) malloc (sizeof(multi_head_self_attention_opt_t));

    cg_operator_init(operator, id, __multi_head_self_attention_cal, __multi_head_self_attention_diff, __multi_head_self_attention_reset);

    operator->x           = variant;
    operator->head_number = head_number;

    operator->WQs = cg_list_create();
    operator->WKs = cg_list_create();
    operator->WVs = cg_list_create();

    return operator;
}

static inline int multi_head_self_attention_add_head(cg_operator_t* thiz, nn_operand_t* WQ, nn_operand_t* WK, nn_operand_t* WV) 
{
    multi_head_self_attention_opt_t* operator = (multi_head_self_attention_opt_t*) thiz;

    cg_list_push(operator->WQs, WQ);
    cg_list_push(operator->WKs, WK);
    cg_list_push(operator->WVs, WV);
    
    return 0;
}


#endif