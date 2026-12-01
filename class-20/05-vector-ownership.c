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

typedef struct { char *data; size_t length; } String;

static String string_create(const char *text) {
    size_t n = strlen(text);
    char *data = malloc(n + 1);
    if (data == NULL) {
        abort();
    }
    memcpy(data, text, n + 1);
    return (String){data, n};
}

static void string_destroy(String *s) {
    free(s->data);
    *s = (String){0};
}

int main(int argc, char **argv) {
    Vector strings = vector_create(sizeof(String));
    String s = string_create("Hello");
    vector_push_back(&strings, &s);
    String *copy = vector_get(&strings, 0);
    printf("same allocation: %d\n", s.data == copy->data);
    s.data[0] = 'Y';
    printf("source: %s, stored: %s\n", s.data, copy->data);
    string_destroy(&s);
    if (argc > 1 && strcmp(argv[1], "--use-after-free") == 0) {
        // INTENTIONAL UB: demonstrate with AddressSanitizer only.
        printf("%s\n", copy->data);
    }
    // The shallow copy is now dangling. Do not dereference or free it.
    vector_destroy(&strings);
}
