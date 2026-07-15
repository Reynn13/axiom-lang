
#ifndef INTERNER_H
#define INTERNER_H

#include <stddef.h>
#include <stdint.h>
#include "../arenas/arena.h"

typedef size_t StringId;
typedef uint64_t u64;

typedef struct {
    const char *key;
    u64 hash;
    StringId value;
    size_t dist;
} Entry;

typedef struct {
    Entry *entries;
    size_t len, cap;
} HashMap;

typedef struct {
    HashMap map;

    const char **vec;
    size_t len;
    size_t cap;
    
    Arena* arena;
} Interner; 

#define interner_new(name, arena, cap, size)\
Interner name;\
interner_init(&name, arena, cap, size);\


#define interner_pdefined(name, arena, cap)\
Interner name;\
interner_predefined(&name, arena, cap);

extern void interner_init(Interner *i, Arena* a, size_t cap);
extern void interner_predefined(Interner *i, Arena* a, size_t cap);
extern StringId interner_intern(Interner *i, const char *s, size_t len);
extern const char *interner_resolve(Interner *i, StringId id);
extern void interner_free(Interner *i);

#endif // !INTERNER_H