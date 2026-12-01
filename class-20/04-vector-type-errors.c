#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    void *data;
    size_t size;
    size_t capacity;
    size_t element_size;
} Vector;

static Vector vector_create(size_t element_size) {
    assert(element_size > 0);
    return (Vector){.element_size = element_size};
}

static void vector_grow(Vector *v) {
    size_t max = SIZE_MAX / v->element_size;
    if (v->capacity == max) {
        abort();
    }
    size_t next = v->capacity == 0 ? 1 :
                  v->capacity > max / 2 ? max : 2 * v->capacity;
    void *data = realloc(v->data, next * v->element_size);
    if (data == NULL) {
        abort();
    }
    v->data = data;
    v->capacity = next;
}

// Contract: value points to an external object of the correct type.
// In particular, it does not point into v->data (realloc may move it).
static void vector_push_back(Vector *v, const void *value) {
    if (v->size == v->capacity) {
        vector_grow(v);
    }
    unsigned char *dest = (unsigned char *)v->data + v->size * v->element_size;
    memcpy(dest, value, v->element_size);
    ++v->size;
}

static void *vector_get(Vector *v, size_t index) {
    assert(index < v->size);
    return (unsigned char *)v->data + index * v->element_size;
}

static void vector_destroy(Vector *v) {
    free(v->data);
    *v = (Vector){0};
}

static int vector_push_checked(Vector *v, const void *value, size_t size) {
    if (size != v->element_size) {
        return 0;
    }
    vector_push_back(v, value);
    return 1;
}

int main(int argc, char **argv) {
    Vector ints = vector_create(sizeof(int));
    int x = 42;
    vector_push_back(&ints, &x);
    if (argc > 1 && strcmp(argv[1], "--bad-size") == 0) {
        // INTENTIONAL UB on platforms where sizeof(int) > 1.
        char c = 'A';
        vector_push_back(&ints, &c);
    } else if (argc > 1 && strcmp(argv[1], "--bad-type") == 0) {
        // INTENTIONAL UB: wrong type and potentially out-of-bounds read.
        double *p = vector_get(&ints, 0);
        printf("%f\n", *p);
    } else {
        char c = 'A';
        printf("char accepted: %d\n", vector_push_checked(&ints, &c, sizeof(c)));
        unsigned int u = 7;
        printf("unsigned accepted by size check: %d\n",
               vector_push_checked(&ints, &u, sizeof(u)));
        // Do not access the incompatible entry as an int.
        printf("first int: %d\n", *(int *)vector_get(&ints, 0));
    }
    vector_destroy(&ints);
}
