#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*CopyFunction)(void *dest, const void *src);
typedef void (*DestroyFunction)(void *object);

typedef struct {
    void *data;
    size_t size;
    size_t capacity;
    size_t element_size;
    CopyFunction copy;
    DestroyFunction destroy;
} Vector;

static Vector vector_create(size_t element_size, CopyFunction copy, DestroyFunction destroy) {
    assert(element_size > 0);
    return (Vector){.element_size = element_size, .copy = copy, .destroy = destroy};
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
    if (v->copy != NULL) {
        v->copy(dest, value);
    } else {
        memcpy(dest, value, v->element_size);
    }
    ++v->size;
}

static void *vector_get(Vector *v, size_t index) {
    assert(index < v->size);
    return (unsigned char *)v->data + index * v->element_size;
}

static void vector_destroy(Vector *v) {
    if (v->destroy != NULL) {
        for (size_t i = 0; i < v->size; ++i) {
            v->destroy(vector_get(v, i));
        }
    }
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

static void string_copy(void *dest, const void *src) {
    const String *s = src;
    String copy = string_create(s->data);
    memcpy(dest, &copy, sizeof(copy));
}

static void string_destroy(void *object) {
    String *s = object;
    free(s->data);
    *s = (String){0};
}

int main(void) {
    Vector strings = vector_create(sizeof(String), string_copy, string_destroy);
    String s = string_create("Hello");
    vector_push_back(&strings, &s);
    vector_push_back(&strings, &s);
    s.data[0] = 'Y';
    string_destroy(&s);
    String *first = vector_get(&strings, 0);
    String *second = vector_get(&strings, 1);
    assert(first->data != second->data);
    printf("%s %s\n", first->data, second->data);
    vector_destroy(&strings);
}
