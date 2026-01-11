#include <stdlib.h>

#include "async_base.h"
#include "async_event.h"

struct async_event *
async_event_create(struct async_base_s *base,
	void (*operation)(struct async_event *),
	void (*complete)(struct async_event *),
	void (*cleanup)(struct async_event *),
	void *arg)
{
	struct async_event *ae;

	ae = calloc(1, sizeof (*ae));
	ae->arg = arg;
	ae->operation_handler = operation;
	ae->complete_handler = complete;
	ae->free_handler = cleanup;
	ae->result = ASYNC_EVENT_RES_OK;

	ae->owner = base;

	d_list_init(&ae->list_node);

	return ae;
}

void
async_event_destroy(struct async_event *ae)
{
	if (!ae)
		return;

	async_event_cancel(ae);
	if (ae->free_handler) {
		ae->free_handler(ae);
	}

	free(ae);
}

int
async_event_submit(struct async_event *ae)
{
	return async_base_submit_event(ae->owner, ae);
}

void
async_event_cancel(struct async_event *ae)
{
	ae->canceled = 1;
}

int
async_event_result(struct async_event *ae)
{
	return ae->result;
}

void *
async_event_arg(struct async_event *ae)
{
	return ae->arg;
}

