#ifndef __SDU_EVENT_H__
#define __SDU_EVENT_H__

#define GlobalEventBase                     sdu_event_base_get()
#define GlobalAsyncBase                     sdu_async_base_get()

int sdu_event_base_init();
void sdu_event_base_cleanup();

struct event_base *sdu_event_base_get();
struct async_base_s *sdu_async_base_get();

void sdu_event_base_dispatch();
void sdu_event_base_exit();

#endif // __SDU_EVENT_H__
