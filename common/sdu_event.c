
#include <event2/event.h>

#include "async/async_base.h"

#ifdef LINUX_TEST
#include "sdu_log.h"
#else
#include "log/common.h"
#endif // LINUX_TEST

#include "sdu_event.h"

static struct event_base *s_event_base = NULL;
static struct async_base_s *s_async_base = NULL;

int
sdu_event_base_init() {
    if (s_event_base == NULL) {
        s_event_base = event_base_new();
        if (s_event_base == NULL) {
            DBG_error("new event base fail");
            return -1;
        }

        s_async_base = async_base_create(s_event_base, 4);
        if (s_async_base == NULL) {
            DBG_error("new async base fail");
            event_base_free(s_event_base);
            return -1;
        }

        if (async_base_start(s_async_base) != 0) {
            DBG_error("start async base fail");
            return -1;
        }

        return 0;
    }

    DBG_error("sdu event base init already");

    return -1;
}

void
sdu_event_base_cleanup() {
    if (s_event_base != NULL) {

        if (s_async_base != NULL) {
            async_base_destroy(s_async_base);
        }

        event_base_free(s_event_base);
        s_event_base = NULL;
    }
}

struct event_base *
sdu_event_base_get() {
    return s_event_base;
}

struct async_base_s *
sdu_async_base_get() {
    return s_async_base;
}

void
sdu_event_base_dispatch() {
    event_base_dispatch(s_event_base);
}

void
sdu_event_base_exit() {
    if (s_event_base != NULL) {
        event_base_loopexit(s_event_base, NULL);
    }
}
