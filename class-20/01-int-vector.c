#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} IntVector;

static void int_vector_push_back(IntVector *v, int value) {
    if (v->size == v->capacity) {
        size_t max = SIZE_MAX / sizeof(*v->data);
        if (v->capacity == max) {
            abort();
        }
        size_t next = v->capacity == 0 ? 1 :
                      v->capacity > max / 2 ? max : 2 * v->capacity;
        int *data = realloc(v->data, next * sizeof(*data));
        if (data == NULL) {
            abort();
        }
        v->data = data;
        v->capacity = next;
    }
    v->data[v->size++] = value;
}

static int int_vector_get(const IntVector *v, size_t index) {
    assert(index < v->size);
    return v->data[index];
}

static void int_vector_destroy(IntVector *v) {
    free(v->data);
    *v = (IntVector){0};
}

int main(void) {
    IntVector v = {0};
    int_vector_push_back(&v, 10);
    int_vector_push_back(&v, 20);
    int_vector_push_back(&v, 30);
    printf("%d\n", int_vector_get(&v, 1));
    int_vector_destroy(&v);
}
