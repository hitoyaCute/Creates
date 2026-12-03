// vim: ft=c
#ifndef INCLUDE_ARRAYS_WHATEVER_SPARSE_H_
#define INCLUDE_ARRAYS_WHATEVER_SPARSE_H_

// simple implementation of sparse data type
// usage
// typedef struct whatever_sparse_impl {
//     // len = lenght, cap = cap
//     int *data;
//     // len = cap = index_cap
//     int *linear;
//     // len = cap = index_cap
//     int *sparse;
//     size_t lenght;
//     // capacity of data only
//     size_t cap;
//     // capacity of sparse and linear, always >= cap
//     size_t index_cap;
// } whatever_sparse;
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/////////////////////////////////////////////////////////////////////////////
/// initialize the sparse data
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_init(sparse_ref, size)                                                                    \
    do {                                                                                                          \
        /* allocate the linear data*/                                                                             \
        (sparse_ref)->data = malloc(sizeof *(sparse_ref)->data * (size));                                         \
        (sparse_ref)->linear = malloc(sizeof *(sparse_ref)->linear * (size));                                     \
        /* allocate the sparse data or whatever you call it */                                                    \
        (sparse_ref)->sparse = malloc(sizeof *(sparse_ref)->sparse * (size));                                     \
        if ((sparse_ref)->data == 0 || (sparse_ref)->linear == 0 || (sparse_ref)->sparse == 0) {                  \
            fprintf(stderr, "whatever_sparse.h:%d - unable to allocate memory for initialization\n", __LINE__);   \
            exit(1);                                                                                              \
        }                                                                                                         \
        /* set sizes */                                                                                           \
        (sparse_ref)->cap = (size);                                                                               \
        (sparse_ref)->lenght = 0;                                                                                 \
        (sparse_ref)->index_cap = (size);                                                                         \
        /* initialize sparse and linear */                                                                        \
        for (size_t i = 0; i < (size); ++i) {                                                                     \
            (sparse_ref)->sparse[i] = (sparse_ref)->linear[i] = i;                                                \
        }                                                                                                         \
    } while (0)

/////////////////////////////////////////////////////////////////////////////
/// free the underlying memory created by sparse
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_free(sparse_ref)                                                                          \
    do {                                                                                                          \
        free((sparse_ref)->data);                                                                                 \
        free((sparse_ref)->sparse);                                                                               \
        free((sparse_ref)->linear);                                                                               \
        (sparse_ref)->data = 0;                                                                                   \
        (sparse_ref)->sparse = 0;                                                                                 \
        (sparse_ref)->linear = 0;                                                                                 \
        (sparse_ref)->cap = (sparse_ref)->lenght = (sparse_ref)->index_cap = 0;                                   \
    } while (0)

// should be hidden, but uhh yeah

// make sure sparse and linear can hold at least `min_index_cap` entries
// they always grow together, because the values stored in one are used as
// indexes of the other
#define whatever_sparse__reserve_index(sparse_ref, min_index_cap)                                                 \
    do {                                                                                                          \
        size_t wanted_index_cap = (size_t)(min_index_cap);                                                        \
        /* check if need some allocation */                                                                       \
        if (wanted_index_cap > (sparse_ref)->index_cap) {                                                         \
            size_t new_index_cap = (sparse_ref)->index_cap;                                                       \
            while (new_index_cap < wanted_index_cap)                                                              \
                new_index_cap *= 2;                                                                               \
            void *new_sparse = realloc((sparse_ref)->sparse, sizeof *(sparse_ref)->sparse * new_index_cap);       \
            void *new_linear = realloc((sparse_ref)->linear, sizeof *(sparse_ref)->linear * new_index_cap);       \
            /* check if allocation succeed */                                                                     \
            if (new_sparse == 0 || new_linear == 0) {                                                             \
                fprintf(stderr, "whatever_sparse.h:%d - unable to allocate more memory for sparse indexes\n",     \
                        __LINE__);                                                                                \
                exit(1);                                                                                          \
            }                                                                                                     \
            /* place the new address to the data */                                                               \
            (sparse_ref)->sparse = new_sparse;                                                                    \
            (sparse_ref)->linear = new_linear;                                                                    \
            /* populate the new part of sparse and linear */                                                      \
            for (size_t i = (sparse_ref)->index_cap; i < new_index_cap; ++i)                                      \
                (sparse_ref)->sparse[i] = (sparse_ref)->linear[i] = i;                                            \
            (sparse_ref)->index_cap = new_index_cap;                                                              \
        }                                                                                                         \
    } while (0)

#define whatever_sparse__append_data(sparse_ref, item)                                                            \
    do {                                                                                                          \
        /* check in need some allocation */                                                                       \
        if ((sparse_ref)->cap <= (sparse_ref)->lenght) {                                                          \
            /* allocate for the data only */                                                                      \
            size_t new_cap = (sparse_ref)->cap * 2; /* 2 should be fine ig.. */                                   \
            void *new_data = realloc((sparse_ref)->data, sizeof *(sparse_ref)->data * new_cap);                   \
            /* check if allocation succeed */                                                                     \
            if (new_data == 0) {                                                                                  \
                fprintf(stderr, "whatever_sparse.h:%d - unable to allocate more memory for sparse data\n",        \
                        __LINE__);                                                                                \
                exit(1);                                                                                          \
            }                                                                                                     \
            /* place the new address to the data */                                                               \
            (sparse_ref)->data = new_data;                                                                        \
            (sparse_ref)->cap = new_cap;                                                                          \
        }                                                                                                         \
        /* every position of data must have a slot on linear, so index_cap >= cap */                              \
        whatever_sparse__reserve_index((sparse_ref), (sparse_ref)->cap);                                          \
        (sparse_ref)->data[(sparse_ref)->lenght++] = (item);                                                      \
    } while (0)

// make sure sparse[index] exist, then evaluate to it
#define whatever_sparse__sparse_subscrip(sparse_ref, index)                                                       \
    ({                                                                                                            \
        whatever_sparse__reserve_index((sparse_ref), (size_t)(index) + 1);                                        \
        (sparse_ref)->sparse[index];                                                                              \
    })

/////////////////////////////////////////////////////////////////////////////
/// insert method, automaticaly find free space
///
/// return index on where you can find that element
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_insert(sparse_ref, item)                                                                  \
    ({                                                                                                            \
        /* append the data */                                                                                     \
        whatever_sparse__append_data((sparse_ref), (item));                                                       \
        (sparse_ref)->linear[(sparse_ref)->lenght - 1];                                                           \
    })

/////////////////////////////////////////////////////////////////////////////
/// fetch method
///
/// returns reference to the element
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_fetch(sparse_ref, index)                                                                  \
    /* if larger and equal, means [a,b,c,x,x]                                                                     \
     *       fetch 3 >= len 3            ^                                                                        \
     *  invalid data, return zero                                                                                 \
     *  an index outside of sparse was never set, return zero too                                                 \
     *  */                                                                                                        \
    (((size_t)(index) >= (sparse_ref)->index_cap || (size_t)(sparse_ref)->sparse[index] >= (sparse_ref)->lenght)  \
         ? ((void *)0)                                                                                            \
         : ((sparse_ref)->data + (sparse_ref)->sparse[index]))

/////////////////////////////////////////////////////////////////////////////
/// set methos, perform arbitrary set
///
/// set a value to existing slot or create one at that slot
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_set(sparse_ref, index, item)                                                              \
    do {                                                                                                          \
        size_t target_index = (size_t)(index);                                                                    \
        /* check if index is alive*/                                                                              \
        if (whatever_sparse__sparse_subscrip(sparse_ref, target_index) >= (sparse_ref)->lenght) {                 \
            /* slot being filled */                                                                               \
            size_t item_pos = (sparse_ref)->lenght;                                                               \
            /* append the item */                                                                                 \
            whatever_sparse__append_data(sparse_ref, item);                                                       \
            size_t other = (sparse_ref)->linear[item_pos];                                                        \
            size_t old_pos = (sparse_ref)->sparse[target_index];                                                  \
            (sparse_ref)->sparse[target_index] = item_pos;                                                        \
            (sparse_ref)->sparse[other] = old_pos;                                                                \
            (sparse_ref)->linear[item_pos] = target_index;                                                        \
            (sparse_ref)->linear[old_pos] = other;                                                                \
        } else {                                                                                                  \
            (sparse_ref)->data[(sparse_ref)->sparse[target_index]] = (item);                                      \
        }                                                                                                         \
    } while (0)

/////////////////////////////////////////////////////////////////////////////
/// pop method, performs arbitrary removal of an element
///
/// usage `if (T* at = whatever_sparse_pop(&sparse, index))`
///
/// returns true if poped properly
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_pop(sparse_ref, index, out_ref)                                                           \
    ({                                                                                                            \
        char res;                                                                                                 \
        /* hoping this doesnt bite me later */                                                                    \
        if ((sparse_ref)->lenght == 0 || (size_t)(sparse_ref)->sparse[index] >= (size_t)(sparse_ref)->lenght)     \
            res = 0;                                                                                              \
        else {                                                                                                    \
            /* move the poped data to the output address */                                                       \
            *(out_ref) = (sparse_ref)->data[(sparse_ref)->sparse[index]];                                         \
            /* move the last data on the dense data to the address of the target */                               \
            size_t at_idx = (sparse_ref)->sparse[index];                                                          \
            size_t at_id = (sparse_ref)->linear[at_idx];                                                          \
            /* pop the last element which is now our target */                                                    \
            (sparse_ref)->lenght--;                                                                               \
            /* info of the last data */                                                                           \
            size_t last_idx = (sparse_ref)->lenght;                                                               \
            size_t last_id = (sparse_ref)->linear[last_idx];                                                      \
            (sparse_ref)->data[at_idx] = (sparse_ref)->data[(sparse_ref)->lenght];                                \
            /* swap the idx of last data and target */                                                            \
            (sparse_ref)->sparse[at_id] = last_idx;                                                               \
            (sparse_ref)->sparse[last_id] = at_idx;                                                               \
            /* swap the id of last data and target */                                                             \
            (sparse_ref)->linear[at_idx] = last_id;                                                               \
            (sparse_ref)->linear[last_idx] = at_id;                                                               \
            res = 1;                                                                                              \
        }                                                                                                         \
        res;                                                                                                      \
    })
/*

del at(4)

Sparse: 0 1 2 3 4 5 6 7 8 9 a b c d e f
                ^   ^
                | last_idx
              at_idx
Dence:  0 1 2 3 4 5 6 7 8 9 a b c d e f
                ^   ^
                | last_id
              at_id
Data:   F I A D K D Q
                ^   ^
                | laxt_data
             at_data

    4
last_id  = Dense[last_idx]
    Q
last_dat = Data[last_idx]

   4          4
at_idx   = Sparse[at]
   4
at_id    = Dense[at_idx]
at_data  = Data[at_idx]


- move the last data to the target
Sparse: 0 1 2 3 4 5 6 7 8 9 a b c d e f
                ^   ^
                | last_idx
              at_idx
Dence:  0 1 2 3 4 5 6 7 8 9 a b c d e f
                ^   ^
                | last_id
              at_id
Data:   F I A D>Q<D Q
                ^   ^
                | laxt_data
             at_data

- decrease the lenght
Sparse: 0 1 2 3 4 5 6 7 8 9 a b c d e f
Dence:  0 1 2 3 4 5 6 7 8 9 a b c d e f
Data:   F I A D Q D -
                ^   ^

- swap the idx of the last to the target
Sparse: 0 1 2 3>6<5>4<7 8 9 a b c d e f
Dence:  0 1 2 3 6 5 4 7 8 9 a b c d e f
Data:   F I A D Q D -
                ^   ^
*/
#define whatever_sparse_reserve(sparse_ref, count)                                                                \
    do {                                                                                                          \
        /* check in need some allocation */                                                                       \
        if ((sparse_ref)->cap <= (count)) {                                                                       \
            /* allocate for the data only */                                                                      \
            size_t new_cap = (sparse_ref)->cap;                                                                   \
            /* 2 should be fine ig.. */                                                                           \
            while (new_cap <= (count))                                                                            \
                new_cap *= 2;                                                                                     \
            void *new_data = realloc((sparse_ref)->data, sizeof *(sparse_ref)->data * new_cap);                   \
            /* check if allocation succeed */                                                                     \
            if (new_data == 0) {                                                                                  \
                fprintf(stderr, "whatever_sparse.h:%d - unable to allocate more memory for sparse data\n",        \
                        __LINE__);                                                                                \
                exit(1);                                                                                          \
            }                                                                                                     \
            /* place the new address to the data */                                                               \
            (sparse_ref)->data = new_data;                                                                        \
            (sparse_ref)->cap = new_cap;                                                                          \
        }                                                                                                         \
    } while (0)

#ifdef rundd
typedef struct whatever_sparse_impl {
    // len = lenght, cap = cap
    int *data;
    // len = cap = index_cap
    int *linear;
    // len = cap = index_cap
    int *sparse;
    size_t lenght;
    // capacity of data only
    size_t cap;
    // capacity of sparse and linear, always >= cap
    size_t index_cap;
} whatever_sparse;

static void print_sparse_int(const whatever_sparse *sparse) {
    printf("i:      | ");
    for (size_t i = 0; i < sparse->index_cap; ++i)
        printf("%.02X | ", (int)i);

    printf("\n        -");
    for (size_t i = 0; i < sparse->index_cap; ++i)
        printf("-----");

    printf("\nsparse: | ");
    for (size_t i = 0; i < sparse->index_cap; ++i)
        printf("%.02X | ", (int)sparse->sparse[i]);

    printf("\nlinear: | ");
    for (size_t i = 0; i < sparse->index_cap; ++i)
        printf("%.02X | ", (int)sparse->linear[i]);

    printf("\ndata:   | ");
    for (size_t i = 0; i < sparse->lenght; ++i)
        printf("%.02X | ", (int)sparse->data[i]);
    printf("\n");
}

static void test_INCLUDE_ARRAYS_WHATEVER_SPARSE_H_() {
    whatever_sparse sparse = {0};
    // what why
    whatever_sparse_init(&sparse, 1);
    whatever_sparse_insert(&sparse, 0xf0);
    int idx = whatever_sparse_insert(&sparse, 0x0f);
    int *a = whatever_sparse_fetch(&sparse, idx);
    printf("0x%x\n", a == 0 ? 0 : *a);
    // arbitrary set, set from any index
    whatever_sparse_set(&sparse, 10, 0x67);
    int data;

    print_sparse_int(&sparse);
    whatever_sparse_pop(&sparse, 1, &data);

    print_sparse_int(&sparse);
    whatever_sparse_free(&sparse);
}

int main() {
    test_INCLUDE_ARRAYS_WHATEVER_SPARSE_H_();
    return 0;
}
#endif

#endif // INCLUDE_ARRAYS_WHATEVER_SPARSE_H_
