#ifndef INCLUDE_LIST_H
#define INCLUDE_LIST_H

#include <stddef.h>

#ifdef WIN32
#define inline __inline
#endif

#ifdef WIN32
#define container_of(ptr, type, member) ((type *)( (char *)ptr - offsetof(type,member) ))
#else
#define container_of(ptr, type, member) ({          \
    const typeof( ((type *)0)->member ) *__mptr = (const typeof( ((type *)0)->member ) *)(ptr); \
    (type *)( (char *)__mptr - offsetof(type,member) );})
#endif

#ifdef __cplusplus
extern "C"
{
#endif

/* s_list */

struct s_list_s {
    struct s_list_s *next;
};

#define S_LIST_HEAD_INIT { NULL }

static inline void s_list_init(struct s_list_s *list)
{
    list->next = NULL;
}

static inline void s_list_push(struct s_list_s *list, struct s_list_s *node)
{
    node->next = list->next;
    list->next = node;
}

static inline struct s_list_s* s_list_pop(struct s_list_s *list)
{
    struct s_list_s *node;
    node = list->next;
    if (node) {
        list->next = node->next;
    }
    return node;
}

static inline int s_list_empty(const struct s_list_s *list)
{
    return list->next == NULL;
}

#define s_list_for_each(list, node) \
    for ((node) = (list)->next; (node) != NULL; (node) = (node)->next)

#define s_list_for_each_entry(list, entry, member) \
    for ( (entry) = container_of((list)->next, typeof(*(entry)), member); \
    (entry) != container_of(NULL, typeof(*(entry)), member); \
    (entry) = container_of((entry)->member.next, typeof((*entry)), member) )

/* q_list */
/* This is a bit slow. Use s_list or d_list instead if possible */

struct q_list_head_s {
    struct q_list_node_s *first, *last;
};

struct q_list_node_s {
    struct q_list_node_s *next;
};

#define Q_LIST_HEAD_INIT { NULL, NULL }

static inline void q_list_init(struct q_list_head_s *list)
{
    list->first = NULL;
    list->last = NULL;
}

static inline void q_list_enqueue(struct q_list_head_s *list, struct q_list_node_s *node)
{
    node->next = NULL;
    if (list->first == NULL) {
        list->first = node;
    } else {
        list->last->next = node;
    }
    list->last = node;
}

static inline struct q_list_node_s* q_list_dequeue(struct q_list_head_s *list)
{
    struct q_list_node_s *node;
    node = list->first;
    if (node != NULL) {
        list->first = node->next;
        if (list->first == NULL) {
            list->last = NULL;
        }
    }
    return node;
}

static inline int q_list_empty(const struct q_list_head_s *list)
{
    return list->first == NULL;
}

#define q_list_for_each(list, node) \
    for ((node) = (list)->first; (node) != NULL; (node) = (node)->next)

#define q_list_for_each_entry(list, entry, member) \
    for ( (entry) = container_of((list)->first, typeof(*(entry)), member); \
        (entry) != container_of(NULL, typeof(*(entry)), member); \
        (entry) = container_of((entry)->member.next, typeof(*(entry)), member) )

/* d_list */

struct d_list_s {
    struct d_list_s *prev, *next;
};

#define D_LIST_HEAD_INIT(name) { &(name), &(name) }

static inline void d_list_init(struct d_list_s *list)
{
    list->prev = list->next = list;
}

static inline void d_list_add(struct d_list_s *list, struct d_list_s *node)
{
    node->prev = list;
    node->next = list->next;
    list->next->prev = node;
    list->next = node;
}

static inline void d_list_add_tail(struct d_list_s *list, struct d_list_s *node)
{
    node->prev = list->prev;
    node->next = list;
    list->prev->next = node;
    list->prev = node;
}

static inline void d_list_del(struct d_list_s *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

static inline int d_list_empty(const struct d_list_s *list)
{
    return list->next == list;
}

static inline void __d_list_splice(struct d_list_s *list, struct d_list_s *head)
{
    head->next->prev = list->prev;
    head->prev->next = list;
    list->prev->next = head->next;
    list->prev = head->prev;
}

static inline void d_list_splice(struct d_list_s *list, struct d_list_s *head)
{
    if (!d_list_empty(head)) {
        __d_list_splice(list, head);
    }
}

static inline void d_list_splice_init(struct d_list_s *list, struct d_list_s *head)
{
    if (!d_list_empty(head)) {
        __d_list_splice(list, head);
        d_list_init(head);
    }
}

#define d_list_for_each(list, node) \
    for ((node) = (list)->next; (node) != (list); (node) = (node)->next)

#define d_list_for_each_reverse(list, node) \
    for ((node) = (list)->prev; (node) != (list); (node) = (node)->prev)

#define d_list_for_each_safe(list, node, tmp_node) \
    for ( (node) = (list)->next, (tmp_node) = (node)->next; \
        (node) != (list); \
        (node) = (tmp_node), (tmp_node) = (node)->next )

#define d_list_for_each_entry(list, entry, member) \
    for ( (entry) = container_of((list)->next, typeof(*(entry)), member); \
        (entry) != container_of(list, typeof(*(entry)), member); \
        (entry) = container_of((entry)->member.next, typeof(*(entry)), member) )

#define d_list_for_each_entry_reverse(list, entry, member) \
    for ( (entry) = container_of((list)->prev, typeof(*(entry)), member); \
        (entry) != container_of(list, typeof(*(entry)), member); \
        (entry) = container_of((entry)->member.prev, typeof(*(entry)), member) )

#define d_list_for_each_entry_safe(list, entry, tmp_node, member) \
    for ( (tmp_node) = (list)->next, \
            (entry) = container_of((tmp_node), typeof(*(entry)), member), \
            (tmp_node) = (tmp_node)->next; \
        (entry) != container_of(list, typeof(*(entry)), member); \
        (entry) = container_of((tmp_node), typeof(*(entry)), member), \
            (tmp_node) = (tmp_node)->next )

/* h_list */
/* This is good for hash table list. */

struct h_list_head_s {
    struct h_list_node_s *first;
};

struct h_list_node_s {
    struct h_list_node_s **pprev, *next;
};

#define H_LIST_HEAD_INIT { NULL }

static inline void h_list_init(struct h_list_head_s *list)
{
    list->first = NULL;
}

static inline void h_list_add(struct h_list_head_s *list, struct h_list_node_s *node)
{
    node->pprev = &list->first;
    node->next = list->first;
    if (list->first) {
        list->first->pprev = &node->next;
    }
    list->first = node;
}

static inline void h_list_del(struct h_list_node_s *node)
{
    if (node->next) {
        node->next->pprev = node->pprev;
    }
    *(node->pprev) = node->next;
}

static inline int h_list_empty(const struct h_list_head_s *list)
{
    return list->first == NULL;
}

#define h_list_for_each(list, node) \
    for ((node) = (list)->first; (node) != NULL; (node) = (node)->next)

#define h_list_for_each_safe(list, node, tmp_node) \
    for ( (node) = (list)->first; \
        (node) != NULL && ({(tmp_node) = (node)->next; 1;}); \
        (node) = (tmp_node) )

#define h_list_for_each_entry(list, entry, member) \
    for ( (entry) = container_of((list)->first, typeof(*(entry)), member); \
        (entry) != container_of(NULL, typeof(*(entry)), member); \
        (entry) = container_of((entry)->member.next, typeof(*(entry)), member) )

#define h_list_for_each_entry_safe(list, entry, tmp_node, member) \
    for ( (entry) = container_of((list)->first, typeof(*(entry)), member); \
        (entry) != container_of(NULL, typeof(*(entry)), member) && ({(tmp_node) = (entry)->member.next; 1;}); \
        (entry) = container_of((tmp_node), typeof(*(entry)), member) )

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // INCLUDE_LIST_H
