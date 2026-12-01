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

typedef struct { double x, y; } Point;

int main(void) {
    Vector ints = vector_create(sizeof(int));
    Vector points = vector_create(sizeof(Point));
    int x = 10;
    Point p = {1.5, 2.5};
    vector_push_back(&ints, &x);
    x = 20;
    vector_push_back(&ints, &x);
    vector_push_back(&points, &p);
    Point *q = vector_get(&points, 0);
    printf("%d %d\n", *(int *)vector_get(&ints, 0), *(int *)vector_get(&ints, 1));
    printf("%.1f %.1f\n", q->x, q->y);
    vector_destroy(&ints);
    vector_destroy(&points);
}
