#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <event2/util.h>
#include <event2/event.h>

#ifdef LINUX_TEST
#include "sdu_log.h"
#else
#include "log/common.h"
#endif // LINUX_TEST
#include "util.h"
#include "list.h"

#include "async_base.h"
#include "async_event.h"

static void
async_base_active_event_process_handler(int unused, short events, void *arg)
{
    struct async_base_s *ac = (struct async_base_s *)arg;
    struct async_event *ae;
    struct d_list_s list;
    struct d_list_s *ptr, *next;
    int n;
    char tmp[256];

    do {
        n = read(ac->notify_fd[0], tmp, sizeof(tmp));
    } while (n > 0);

    ac->notified = 0;

    d_list_init(&list);

    pthread_mutex_lock(&ac->done_queue.mutex);
    d_list_splice_init(&list, &ac->done_queue.event_list);
    pthread_mutex_unlock(&ac->done_queue.mutex);

    d_list_for_each_safe(&list, ptr, next) {
        ae = container_of(ptr, struct async_event, list_node);
        d_list_del(&ae->list_node);

        if (!ae->canceled && ae->complete_handler) {
            ae->complete_handler(ae);
        }
    }

    event_add(ac->notify_event, NULL);
}

static void *
async_base_thread(void *arg)
{
    struct async_base_s *ac = (struct async_base_s *)arg;
    struct async_event *ae;

    DBG("thread[%u] is started", (unsigned int)pthread_self());

    for (;;) {
        pthread_mutex_lock(&ac->wait_queue.mutex);
        while (d_list_empty(&ac->wait_queue.event_list)) {
            pthread_cond_wait(&ac->wait_queue.not_empty_cond, &ac->wait_queue.mutex);
        }
        ae = container_of(ac->wait_queue.event_list.prev, struct async_event, list_node);
        if (ae == ac->quit_event) {
            pthread_cond_signal(&ac->wait_queue.not_empty_cond); /* Wake up other thread */
            pthread_mutex_unlock(&ac->wait_queue.mutex);
            break;
        }
        d_list_del(&ae->list_node);
        pthread_mutex_unlock(&ac->wait_queue.mutex);

        if (!ae->canceled && ae->operation_handler) {
            ae->operation_handler(ae);
        }

        pthread_mutex_lock(&ac->done_queue.mutex);
        d_list_add_tail(&ac->done_queue.event_list, &ae->list_node);
        pthread_mutex_unlock(&ac->done_queue.mutex);

        if (!ac->notified) {
            ac->notified = 1;
            write(ac->notify_fd[1], "!", 1);
        }
    }

    DBG("thread[%u] is stopped", (unsigned int)pthread_self());

    return NULL;
}

struct async_base_s *
async_base_create(struct event_base *base, int thread_cnt)
{
    struct async_base_s *ac;
    int ret;

    ac = (struct async_base_s *)calloc(1, sizeof(*ac));
    ac->base = base;
    ac->main_thread_id = pthread_self();
    ret = pipe(ac->notify_fd);
    if (ret != 0) {
        DBG_error("create notify fd failed !!!");
        return NULL;
    }

    evutil_make_socket_nonblocking(ac->notify_fd[0]);
    ac->notify_event = event_new(ac->base, ac->notify_fd[0], EV_READ,
        async_base_active_event_process_handler, ac);

    pthread_mutex_init(&ac->wait_queue.mutex, NULL);
    pthread_cond_init(&ac->wait_queue.not_empty_cond, NULL);
    d_list_init(&ac->wait_queue.event_list);

    pthread_mutex_init(&ac->done_queue.mutex, NULL);
    d_list_init(&ac->done_queue.event_list);

    ac->thread_cnt = thread_cnt;

    return ac;
}

void
async_base_destroy(struct async_base_s *ac)
{
    int i;

    if (ac != NULL) {
        if (ac->threads != NULL) {
            async_base_submit_event(ac, ac->quit_event);
            for (i = 0; i < ac->thread_cnt; i++) {
                pthread_join(ac->threads[i], NULL);
            }
            free(ac->threads);
            async_event_destroy(ac->quit_event);
        }

        pthread_mutex_destroy(&ac->wait_queue.mutex);
        pthread_cond_destroy(&ac->wait_queue.not_empty_cond);
        pthread_mutex_destroy(&ac->done_queue.mutex);

        free(ac);
    }
}

int
async_base_start(struct async_base_s *ac)
{
    int i;

    ac->threads = (pthread_t *)calloc(ac->thread_cnt, sizeof(pthread_t));
    for (i = 0; i < ac->thread_cnt; i++) {
        if (pthread_create(&ac->threads[i], NULL, async_base_thread, ac) != 0) {
            DBG_error("create pthread fail");
            return -1;
        }
    }

    ac->quit_event = async_event_create(ac, NULL, NULL, NULL, NULL);
    if (ac->quit_event == NULL) {
        DBG_error("create quit event fail");
        return -1;
    }

    return event_add(ac->notify_event, NULL);
}

int
async_base_submit_event(struct async_base_s *ac, struct async_event *ae)
{
    int wakeup = 0;

    if (!pthread_equal(ac->main_thread_id, pthread_self())) {
        DBG_error("Submit event in an async base owner by another thread!!!");
        return -1;
    }

    pthread_mutex_lock(&ac->wait_queue.mutex);

    if (d_list_empty(&ac->wait_queue.event_list)) {
        wakeup = 1;
    }

    d_list_add(&ac->wait_queue.event_list, &ae->list_node);

    if (wakeup) {
        pthread_cond_signal(&ac->wait_queue.not_empty_cond);
    }

    pthread_mutex_unlock(&ac->wait_queue.mutex);

    return 0;
}
