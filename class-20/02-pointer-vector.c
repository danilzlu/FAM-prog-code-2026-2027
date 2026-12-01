#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    void **data;
    size_t size;
    size_t capacity;
} PointerVector;

static void pointer_vector_push_back(PointerVector *v, void *value) {
    if (v->size == v->capacity) {
        size_t max = SIZE_MAX / sizeof(*v->data);
        if (v->capacity == max) {
            abort();
        }
        size_t next = v->capacity == 0 ? 1 :
                      v->capacity > max / 2 ? max : 2 * v->capacity;
        void **data = realloc(v->data, next * sizeof(*data));
        if (data == NULL) {
            abort();
        }
        v->data = data;
        v->capacity = next;
    }
    v->data[v->size++] = value;
}

static void *pointer_vector_get(const PointerVector *v, size_t index) {
    assert(index < v->size);
    return v->data[index];
}

static void pointer_vector_destroy(PointerVector *v) {
    // Non-owning: never frees the objects pointed to by the entries.
    free(v->data);
    *v = (PointerVector){0};
}

int main(void) {
    PointerVector v = {0};
    int x = 10;
    double y = 3.14;
    pointer_vector_push_back(&v, &x);
    pointer_vector_push_back(&v, &y);
    x = 20;
    printf("%d %.2f\n", *(int *)pointer_vector_get(&v, 0),
           *(double *)pointer_vector_get(&v, 1));
    pointer_vector_destroy(&v);
}
