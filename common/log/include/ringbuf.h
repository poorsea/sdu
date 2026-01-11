#ifndef __RINGBUF_H__
#define __RINGBUF_H__


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef void* ringbuf_hd;

struct buf_data_s {
    unsigned short total_len;      //长度+ sizeof(buf_data_t)
    unsigned short flag;
    unsigned short send_len;
    unsigned short ext;
    unsigned char  data[];         //数据
};

struct ring_buf_info_s {
    int pool_size;         //内存大小
    int over_write;
};

typedef int (* send_data_cb)(struct buf_data_s* obj, void* ctx);
typedef int (* get_data_cb)(struct buf_data_s* obj, void* ctx);

#define RET_DATA_NORMAL         0X00
#define RET_DATA_OVER_WRITE     0X01
#define RET_DATA_NOT_READY      0X02
#define RET_NO_FREE_BUF         0X03

ringbuf_hd control_log_create_ringbuf(struct ring_buf_info_s* ring_info);
void control_log_destroy_ringbuf(ringbuf_hd hd);
//void reset_ringbuf(ringbuf_hd hd);
int control_log_send_data_to_ring_buf(ringbuf_hd hd, char* buf, int len);
//int send_data_to_ring_buf2(ringbuf_hd hd, send_data_cb cb, void* ctx, int total_len);
int control_log_get_ring_buf_data(ringbuf_hd hd, get_data_cb cb, void* ctx);



#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */


#endif /* End of #ifndef __SHARE_BUF_H__ */
