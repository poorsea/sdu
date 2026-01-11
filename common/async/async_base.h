#ifndef __ASYNC_BASE_H__
#define __ASYNC_BASE_H__

#include "pthread.h"
#include "list.h"

struct async_event;

struct async_base_s {
    struct {
        pthread_mutex_t	mutex;
        pthread_cond_t  not_empty_cond;
        struct d_list_s event_list;
    } wait_queue;

    struct {
        pthread_mutex_t mutex;
        struct d_list_s event_list;
    } done_queue;

    pthread_t         	*threads;
    int                 thread_cnt;
    struct async_event	*quit_event;
    pthread_t       	main_thread_id;
    int               	notify_fd[2];
    volatile int       	notified;
    struct event      	*notify_event;
    struct event_base 	*base;
};

struct async_base_s * async_base_create(struct event_base *base, int thread_cnt);
void async_base_destroy(struct async_base_s * ac);
int async_base_start(struct async_base_s *ac);
int async_base_submit_event(struct async_base_s *ac, struct async_event *ae);

#endif // __ASYNC_BASE_H__
