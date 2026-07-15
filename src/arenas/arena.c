#include "arena.h"
#include <stdlib.h>
#include <string.h>

static ArenaChunk *new_chunk(size_t cap) {
    ArenaChunk *c = malloc(sizeof(ArenaChunk) + cap);
    c->next = NULL;
    c->len = 0;
    c->cap = cap;
    return c;
}

void arena_init(Arena *a, size_t chunk_size) {
    a->head = new_chunk(chunk_size);
    a->chunk_size = chunk_size;
}

void *arena_alloc(Arena *a, size_t size) {

    // Align pointer size (8 byte in 64-bit arch)
    size = (size + sizeof(void*) - 1) & ~(sizeof(void*) - 1);

    ArenaChunk *chunk = a->head;

    if (chunk == NULL || chunk->len + size > chunk->cap) {
        size_t cap = a->chunk_size;

        if (cap < size)
            cap = size;

        chunk = malloc(sizeof(ArenaChunk) + cap);

        if (!chunk)
            return NULL;

        chunk->next = a->head;
        chunk->len = 0;
        chunk->cap = cap;

        a->head = chunk;
    }

    void *ptr = chunk->data + chunk->len;
    chunk->len += size;

    return ptr; 
}

char *arena_strdup(Arena *a, const char *s, size_t len) {
    char *dst = arena_alloc(a, len + 1);

    if (!dst)
        return NULL;

    memcpy(dst, s, len);
    dst[len] = '\0';

    return dst;
}

void arena_free(Arena *a) {
    ArenaChunk *c = a->head;
    while (c) {
        ArenaChunk *n = c->next;
        free(c);
        c = n;
    }
    a->head = NULL;
}