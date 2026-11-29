#ifndef INCLUDE_GATES_GATES_H_
#define INCLUDE_GATES_GATES_H_

#include <whatever_array.h>

typedef struct {
    const char *name;
    float x, y;
} Gate;

typedef struct gates_array_impl {
    Gate *items;
    int count;
    int capacity;
} GatesArray;

#define static_cast(type, data)                                                                                   \
    ({                                                                                                            \
        type temp = data;                                                                                         \
        temp;                                                                                                     \
    })

#define Gates_append( gates_ref, item)  whatever_array_append( static_cast(GatesArray *, gates_ref), (Gate)item)
#define Gates_init(   gates_ref, count) whatever_array_init(   static_cast(GatesArray *, gates_ref), (int)count)
#define Gates_free(   gates_ref)        whatever_array_free(   static_cast(GatesArray *, gates_ref))
#define Gates_reserve(gates_ref, count) whatever_array_reserve(static_cast(GatesArray *, gates_ref), (int)count)

#endif // INCLUDE_GATES_GATES_H_
