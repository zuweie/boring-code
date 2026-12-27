/*
 * @Author: zuweie jojoe.wei@gmail.com
 * @Date: 2026-09-13 12:37:58
 * @LastEditors: zuweie jojoe.wei@gmail.com
 * @LastEditTime: 2026-12-27 10:19:41
 * @FilePath: /boring-code/src/deep_learning/transformer/tf.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "deep_learning/compute_graph2/cg_list.h"
#include "tf.h"

int tf_init(tf_t* model, int feature_dimens)
{
    cg_allocator_init(&model->alloc);
    model->node_list   = cg_list_create();
    model->build_stack = cg_list_create();
    model->feature_dimens = feature_dimens;
    return 0;
}

int tf_reset(tf_t* model)
{
    cg_list_recycle(model->node_list);
    cg_list_recycle(model->build_stack):
    cg_allocator_reset(&model->alloc);
    return 0;
}

int tf_multi_head_self_sattention(tf_t* model)
{

}

int tf_positional_encoding(tf_t* model)
{

}



int tf_encoder(tf_t* model)
{
    
}

int tf_decoder(tf_t* model)
{

}
