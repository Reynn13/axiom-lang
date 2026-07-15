
#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

typedef struct ArenaChunk {
    struct ArenaChunk *next;
    size_t len;
    size_t cap;
    char data[];
} ArenaChunk;

typedef struct {
    ArenaChunk *head;
    size_t chunk_size;
} Arena;

extern void arena_init(Arena *a, size_t chunk_size);
extern void *arena_alloc(Arena *a, size_t len);
extern char *arena_strdup(Arena *a, const char *s, size_t len);
extern void arena_free(Arena *a);

#endif // !ARENA_H