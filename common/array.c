#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

#include "array.h"

struct __generic_array_s {
    char *ptr;
    int used;
    int size;
};

size_t __array_mem_append_size(void **p_objects, size_t old_size, size_t new_size)
{
    size_t size;

    assert(new_size > old_size);

    if (old_size == 0) {
        size = new_size;
    } else {
        size = old_size;
        while (size < new_size) {
            size <<= 1;
        }
    }

    *p_objects = realloc(*p_objects, size);
    assert(*p_objects != NULL);

    return size;
}

void * __array_push_n(void *arr, int obj_sz, int n)
{
    struct __generic_array_s *ga;
    void *res;

    assert(n > 0);

    ga = (struct __generic_array_s *)arr;

    if (ga->used + n > ga->size) {
        ga->size = __array_mem_append_size((void **)(void *)&ga->ptr,
            ga->size * obj_sz /* old size */,
            (ga->used + n) * obj_sz /* new size */) / obj_sz;
    }

    res = (void *)&ga->ptr[ga->used * obj_sz];

    ga->used += n;

    return res;
}

void * __array_pop_n(void *arr, int obj_sz, int n)
{
    struct __generic_array_s *ga;

    ga = (struct __generic_array_s *)arr;

    assert(ga->used >= n);

    ga->used -= n;

    return (void *)&ga->ptr[ga->used * obj_sz];
}
