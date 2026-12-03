// vim: ft=c
#ifndef INCLUDE_GATES_GATES_H_
#define INCLUDE_GATES_GATES_H_

#include <stdlib.h>
#include <whatever_sparse.h>

typedef struct {
    const char *name;
    float x, y;
} Gate;
Gate NULLGATE;

typedef struct gates_array_impl {
    // len = lenght, cap = cap
    Gate *data;
    // len = cap = index_cap
    int *linear;
    // len = cap = index_cap
    int *sparse;
    size_t lenght;
    // capacity of data only
    size_t cap;
    // capacity of sparse and linear, always >= cap
    size_t index_cap;
} GatesArray;

void Gates_append(GatesArray *gates_ref, Gate item);
void Gates_init(GatesArray *gates_ref, size_t count);
void Gates_free(GatesArray *gates_ref);
void Gates_reserve(GatesArray *gates_ref, size_t count);
Gate Gates_remove(GatesArray *gates_ref, size_t index);
char Gate_is_null(Gate gate);

#ifdef GATESARRAY_IMPL
Gate NULLGATE = {0, 0, 0};
#define static_cast(type, data)                                                                                   \
    ({                                                                                                            \
        type temp = (data);                                                                                       \
        temp;                                                                                                     \
    })

void Gates_append(GatesArray *gates_ref, Gate item) { whatever_sparse_insert(gates_ref, item); }
void Gates_init(GatesArray *gates_ref, size_t count) { whatever_sparse_init(gates_ref, count); }
void Gates_free(GatesArray *gates_ref) { whatever_sparse_free(gates_ref); }
void Gates_reserve(GatesArray *gates_ref, size_t count) { whatever_sparse_reserve(gates_ref, count); }
Gate Gates_remove(GatesArray *gates_ref, size_t index) {
    Gate out;
    if (whatever_sparse_pop(gates_ref, index, &out)) {
        return out;
    } else {
        return NULLGATE;
    }
}
char Gate_is_null(Gate gate) { return (gate.name == 0 && gate.x == 0.f && gate.y == 0.f); }
#endif

#endif // INCLUDE_GATES_GATES_H_
