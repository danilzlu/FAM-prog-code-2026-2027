#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *prev, *next, *hash_next;
} Node;

typedef struct {
    Node *front, *back;
    Node **buckets;
    size_t bucket_count, capacity, size;
} Cache;

static size_t hash_key(int key, size_t count) {
    uint32_t x = (uint32_t)key;
    x ^= x >> 16;
    x *= UINT32_C(0x7feb352d);
    x ^= x >> 15;
    x *= UINT32_C(0x846ca68b);
    x ^= x >> 16;
    return (size_t)x % count;
}

static Cache cache_create(size_t capacity) {
    if (capacity > (SIZE_MAX / sizeof(Node *) - 1) / 2) {
        abort();
    }
    size_t count = 2 * capacity + 1;
    Node **buckets = malloc(count * sizeof(*buckets));
    if (buckets == NULL) {
        abort();
    }
    for (size_t i = 0; i < count; ++i) {
        buckets[i] = NULL;
    }
    return (Cache){.buckets = buckets, .bucket_count = count, .capacity = capacity};
}

static Node *cache_find(Cache *c, int key) {
    size_t h = hash_key(key, c->bucket_count);
    for (Node *p = c->buckets[h]; p != NULL; p = p->hash_next) {
        if (p->key == key) {
            return p;
        }
    }
    return NULL;
}

static void hash_insert(Cache *c, Node *p) {
    size_t h = hash_key(p->key, c->bucket_count);
    p->hash_next = c->buckets[h];
    c->buckets[h] = p;
}

static void hash_erase(Cache *c, Node *p) {
    size_t h = hash_key(p->key, c->bucket_count);
    Node **link = &c->buckets[h];
    while (*link != p) {
        link = &(*link)->hash_next;
    }
    *link = p->hash_next;
}

static void list_detach(Cache *c, Node *p) {
    if (p->prev != NULL) {
        p->prev->next = p->next;
    } else {
        c->front = p->next;
    }
    if (p->next != NULL) {
        p->next->prev = p->prev;
    } else {
        c->back = p->prev;
    }
}

static void list_push_front(Cache *c, Node *p) {
    p->prev = NULL;
    p->next = c->front;
    if (c->front != NULL) {
        c->front->prev = p;
    } else {
        c->back = p;
    }
    c->front = p;
}

static int cache_access(Cache *c, int key) {
    if (c->capacity == 0) {
        return 0;
    }
    Node *p = cache_find(c, key);
    if (p != NULL) {
        list_detach(c, p);
        list_push_front(c, p);
        return 1;
    }
    if (c->size == c->capacity) {
        p = c->back;
        hash_erase(c, p);
        list_detach(c, p);
        // Reuse the evicted node.
    } else {
        p = malloc(sizeof(*p));
        if (p == NULL) {
            abort();
        }
        ++c->size;
    }
    p->key = key;
    list_push_front(c, p);
    hash_insert(c, p);
    return 0;
}

static void cache_destroy(Cache *c) {
    Node *p = c->front;
    while (p != NULL) {
        Node *next = p->next;
        free(p);
        p = next;
    }
    free(c->buckets);
    *c = (Cache){0};
}

int main(void) {
    size_t capacity, n;
    if (scanf("%zu%zu", &capacity, &n) != 2) {
        return 1;
    }
    Cache cache = cache_create(capacity);
    size_t hits = 0;
    for (size_t i = 0; i < n; ++i) {
        int key;
        if (scanf("%d", &key) != 1) {
            cache_destroy(&cache);
            return 1;
        }
        hits += (size_t)cache_access(&cache, key);
    }
    printf("%zu\n", hits);
    cache_destroy(&cache);
}
