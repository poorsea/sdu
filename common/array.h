#ifndef INCLUDE_ARRAY_H
#define INCLUDE_ARRAY_H

#include <stddef.h>

#include "util.h"

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

#define ARRAY_TYPE(name, type) \
    struct name { \
        type *objects; \
        int used; \
        int size; \
    }

extern size_t __array_mem_append_size(void **p_objects, size_t old_size, size_t new_size);

extern void * __array_push_n(void *array, int obj_sz, int n);
extern void * __array_pop_n(void *array, int obj_sz, int n);

#define array_init(array, init_size) do { \
    (array)->objects = NULL; \
    (array)->used = 0; \
    (array)->size = __array_mem_append_size((void **)(void *)&(array)->objects, \
            0, MAX(init_size, 1) * sizeof((array)->objects[0])) / sizeof((array)->objects[0]); \
} while(0)

#define array_free(array) do { \
    free((array)->objects); \
    (array)->objects = NULL; \
    (array)->used = 0; \
    (array)->size = 0; \
} while(0)

#define array_push_n(array, n) __array_push_n((void *)array, sizeof((array)->objects[0]), n)

#define array_pop_n(array, n) __array_pop_n((void *)array, sizeof((array)->objects[0]), n)

#define array_push(array) array_push_n(array, 1)

#define array_pop(array) array_pop_n(array, 1)

#define array_pop_all(array) array_pop_n(array, (array)->used)

ARRAY_TYPE(char_array_s, char);
ARRAY_TYPE(int_array_s, int);
ARRAY_TYPE(u_int_array_s, unsigned int);
ARRAY_TYPE(long_long_array_s, long long);
ARRAY_TYPE(u_long_long_array_s, unsigned long long);
ARRAY_TYPE(string_array_s, char *);
ARRAY_TYPE(c_string_array_s, const char *);
ARRAY_TYPE(pointer_array_s, void*);
ARRAY_TYPE(in_addr_array_s, struct in_addr);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif //INCLUDE_ARRAY_H
