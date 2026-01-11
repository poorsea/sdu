/******************************************************************
 * File Name    : ringbuf.c
 * Description  : ring buffer pool implementation
 * Author       : tangpengcheng <tangpengchengA15136@sdutech.net>
 * Date         : 2016-06-12
 ******************************************************************/
#include <sys/types.h>
#include <sys/ipc.h>
#include <assert.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <pthread.h>

#include "ringbuf.h"
//#include "common.h"
#include "log.h"

#define ALIGN_SIZE (4)
#define DATA_ALIGN(len, size) (((len) + (size -1))&~((size) -1))
#define OBJ_INTERVAL(size, curno, oldno, wpos, opos) ((((curno) - (oldno))*(size)) + (wpos) - (opos))
#define ARY_NUM(array) (sizeof(array) / sizeof(array[0]))


struct ring_buf_pool_s {
    unsigned int buf_size;
    unsigned int w_pos;
    unsigned int w_no;

    unsigned int r_pos;
    unsigned int r_no;

    unsigned int ret_buf;
    unsigned int over_write;

    char buf[];
};

ringbuf_hd control_log_create_ringbuf(struct ring_buf_info_s* ring_info)
{
    assert(ring_info);
    int size = DATA_ALIGN(ring_info->pool_size, ALIGN_SIZE);
    if (size != ring_info->pool_size) {
        //DBG("data align, pool_size: %d -> actul size : %d\n", ring_info->pool_size, size);
    }
    struct ring_buf_pool_s* pbuf = (struct ring_buf_pool_s*)calloc(1, size + sizeof(struct ring_buf_pool_s));
    if (NULL == pbuf) {
        //DBG("calloc error\n");
        return NULL;
    }
    pbuf->buf_size = size;
    pbuf->ret_buf = size;
    pbuf->over_write = ring_info->over_write;
    return (ringbuf_hd)pbuf;
}

/*
static void reset_ringbuf(ringbuf_hd hd)
{
    assert(hd);
    struct ring_buf_pool_s* ringbuf = (struct ring_buf_pool_s*)hd;
    ringbuf->w_pos = 0;
    ringbuf->w_no = 0;
    ringbuf->r_pos = 0;
    ringbuf->r_no = 0;
    ringbuf->ret_buf = ringbuf->buf_size;
}
*/

void control_log_destroy_ringbuf(ringbuf_hd hd)
{
    assert(hd);
    free(hd);
}

static int send_data_to_ring_buf2(ringbuf_hd hd, send_data_cb cb, void* ctx, int len)
{
    assert(hd);
    int ret = RET_DATA_NORMAL;
    struct ring_buf_pool_s* ringbuf = (struct ring_buf_pool_s*)hd;
    unsigned int align_len = DATA_ALIGN(len + sizeof(struct buf_data_s), ALIGN_SIZE);
    if (align_len > ringbuf->buf_size) {
        return -1;
    }
    int endpos = 0;
    if ((endpos = align_len + ringbuf->w_pos) > ringbuf->buf_size) {
        ringbuf->w_no ++;
        ringbuf->ret_buf = ringbuf->w_pos;
        ringbuf->w_pos = 0;
        endpos = align_len;
    }
    struct buf_data_s* obj = NULL;
    while(OBJ_INTERVAL(ringbuf->buf_size, ringbuf->w_no, ringbuf->r_no, endpos, ringbuf->r_pos) > ringbuf->buf_size) {
        int pos = ringbuf->r_pos;
        obj = (struct buf_data_s*)(ringbuf->buf + ringbuf->r_pos);
        if (1 == obj->flag) {
            if (ringbuf->over_write == 0) {
                return RET_NO_FREE_BUF;
            }
            ret = RET_DATA_OVER_WRITE;
        }
        pos += DATA_ALIGN(obj->total_len, ALIGN_SIZE);
        //LOG_DEBUG("pos: %d, len: %d\n", pos, obj->len);
        if (pos >= ringbuf->ret_buf) {
            ringbuf->r_no ++;
            ringbuf->r_pos = 0;
        } else {
            ringbuf->r_pos = pos;
        }
    }
    obj = (struct buf_data_s*)(ringbuf->buf + ringbuf->w_pos);
    obj->flag = 1;
    obj->send_len = 0;
    obj->total_len = len + sizeof(struct buf_data_s);
    cb(obj, ctx);
    ringbuf->w_pos += DATA_ALIGN(obj->total_len, ALIGN_SIZE);
    if (ringbuf->w_pos > ringbuf->ret_buf)
        ringbuf->ret_buf = ringbuf->buf_size;
    return ret;
}

static int send_data_func(struct buf_data_s* obj, void* ctx)
{
    obj->flag = 1;
    obj->send_len = 0;
    memcpy(obj->data, ctx, obj->total_len - sizeof(struct buf_data_s));
    return 0;
}

int control_log_send_data_to_ring_buf(ringbuf_hd hd, char* buf, int len)
{
    assert(hd);
    return send_data_to_ring_buf2(hd, send_data_func, buf, len);
}

int control_log_get_ring_buf_data(ringbuf_hd hd, get_data_cb cb, void* ctx)
{
    assert(hd);
    struct ring_buf_pool_s* ringbuf = (struct ring_buf_pool_s*)hd;
    int ret = RET_DATA_NORMAL;
    if (ringbuf->r_no < ringbuf->w_no && ringbuf->r_pos >= ringbuf->ret_buf) {
        ringbuf->r_no ++;
        ringbuf->r_pos = 0;
    }
    if (OBJ_INTERVAL(ringbuf->buf_size, ringbuf->w_no, ringbuf->r_no, ringbuf->w_pos, ringbuf->r_pos) <= 0) {
        //LOG_DEBUG("data is no ready.......\n");
        return RET_DATA_NOT_READY;
    }
    struct buf_data_s* obj = (struct buf_data_s*)(ringbuf->buf + ringbuf->r_pos);
    int len = cb(obj, ctx);
    if (len + obj->send_len == obj->total_len - sizeof(struct buf_data_s)) {
        ringbuf->r_pos += DATA_ALIGN(obj->total_len, ALIGN_SIZE);
        obj->flag = 0;
    } else if (len < 0) {
        obj->send_len = 0;
    }else {
        obj->send_len += len;
    }
    return ret;
}

