// vim: ft=c
/* how to use:

first make your array type with these members

struct ARRAY {
    void* items;
    size_t count;
    size_t capacity;

};


*/

#ifndef INCLUDE_ARRAYS_WHATEVER_ARRAY_H_
#define INCLUDE_ARRAYS_WHATEVER_ARRAY_H_

#define WHATEVER_ARRAY_INIT_CAP 16

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

// to make sure compiler would not be angry when this lib is used on c++
#ifdef __cplusplus
#define WA_DECLTYPE(T) (decltype(T))
#else
#define WA_DECLTYPE(T)
#endif

#define whatever_array_init(wa_ref, size)                                                                         \
    do {                                                                                                          \
        (wa_ref)->capacity = (wa_ref)->count = size;                                                              \
        (wa_ref)->count = 0;                                                                                      \
        (wa_ref)->items = WA_DECLTYPE((wa_ref)->items) malloc(sizeof(*(wa_ref)->items) * size);                   \
        if ((wa_ref)->items == NULL) {                                                                            \
            fprintf(stderr, "whatever_array_init: failed to init\n");                                             \
            exit(-1);                                                                                             \
        }                                                                                                         \
    } while (0)
#define whatever_array_free(wa_ref)                                                                               \
    do {                                                                                                          \
        free((wa_ref)->items);                                                                                    \
        (wa_ref)->items = 0;                                                                                      \
        (wa_ref)->count = (wa_ref)->capacity = 0;                                                                 \
    } while (0)

#define whatever_array_reserve(wa_ref, target)                                                                    \
    do {                                                                                                          \
        const size_t cap = (target);                                                                              \
        if (cap > (wa_ref)->capacity) {                                                                           \
            /* if uninitialized */                                                                                \
            if ((wa_ref)->capacity == 0) {                                                                        \
                (wa_ref)->capacity = WHATEVER_ARRAY_INIT_CAP;                                                     \
            }                                                                                                     \
            /* sucessive doubling of initial cap */                                                               \
            while (cap > (wa_ref)->capacity) {                                                                    \
                (wa_ref)->capacity *= 2;                                                                          \
            }                                                                                                     \
            (wa_ref)->items = WA_DECLTYPE((wa_ref)->items)                                                        \
                realloc((wa_ref)->items, sizeof(*(wa_ref)->items) * (wa_ref)->capacity);                          \
            assert((wa_ref)->items != 0 && "memory error, got more RAM?");                                        \
        }                                                                                                         \
    } while (0)

#define whatever_array_append(wa_ref, item)                                                                       \
    do {                                                                                                          \
        /* im lazy for checks and manual allocation here*/                                                        \
        whatever_array_reserve((wa_ref), (wa_ref)->count + 1);                                                    \
        (wa_ref)->items[(wa_ref)->count++] = (item);                                                              \
    } while (0)

#endif // INCLUDE_ARRAYS_WHATEVER_ARRAY_H_
