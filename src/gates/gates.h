#ifndef INCLUDE_GATES_GATES_H_
#define INCLUDE_GATES_GATES_H_

#include <whatever_array.h>

typedef struct {
    const char *name;
    float x, y;
} Gate;

typedef struct gates_array_impl {
    Gate *items;
    size_t count;
    size_t capacity;
} GatesArray;

#define static_cast(type, data)                                                                                   \
    ({                                                                                                            \
        type temp = (data);                                                                                       \
        temp;                                                                                                     \
    })
void Gates_append(GatesArray *gates_ref, Gate item);
void Gates_init(GatesArray *gates_ref, size_t count);
void Gates_free(GatesArray *gates_ref);
void Gates_reserve(GatesArray *gates_ref, size_t count);

#ifdef GATESARRAY_IMPL
void Gates_append(GatesArray *gates_ref, Gate item) { whatever_array_append(gates_ref, item); }
void Gates_init(GatesArray *gates_ref, size_t count) { whatever_array_init(gates_ref, count); }
void Gates_free(GatesArray *gates_ref) { whatever_array_free(static_cast(GatesArray *, (gates_ref))); }
void Gates_reserve(GatesArray *gates_ref, size_t count) { whatever_array_reserve(gates_ref, count); }
#endif

#endif // INCLUDE_GATES_GATES_H_
