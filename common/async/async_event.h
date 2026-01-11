#ifndef __ASYNC_EVENT_H__
#define __ASYNC_EVENT_H__

#include "list.h"

enum {
	ASYNC_EVENT_RES_OK,
	ASYNC_EVENT_RES_ABORT,
	ASYNC_EVENT_RES_ERROR
};

struct async_base_s;

struct async_event {
	int result;

	volatile int canceled;

	void *arg;
	void (*operation_handler)(struct async_event *);
	void (*complete_handler)(struct async_event *);
	void (*free_handler)(struct async_event *);

	struct async_base_s *owner;

	struct d_list_s list_node;
};

struct async_event * async_event_create(struct async_base_s *ac,
	void (*operation)(struct async_event *), void (*complete)(struct async_event *),
	void (*cleanup)(struct async_event *), void *arg);
void async_event_destroy(struct async_event *ae);
int async_event_submit(struct async_event *ae);
void async_event_cancel(struct async_event *ae);
int async_event_result(struct async_event *ae);
void * async_event_arg(struct async_event *ae);

#endif // __ASYNC_EVENT_H__
