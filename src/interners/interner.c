#include "interner.h"
#include <stdlib.h>
#include <string.h>

static u64 hash_str(const char *s) {
    u64 h = 1469598103934665603ULL;
    while (*s) {
        h ^= (u64)(unsigned char)(*s++);
        h *= 1099511628211ULL;
    }
    return h;
}

static void map_init(HashMap *m, size_t cap) {
    m->entries = calloc(cap, sizeof(Entry));
    m->cap = cap;
    m->len = 0;
}

static StringId map_get(HashMap *m, const char *key, u64 hash) {
    size_t mask = m->cap - 1;
    size_t i = hash & mask;
    size_t dist = 0;

    while (1) {
        Entry *e = &m->entries[i];

        if (!e->key) return (StringId)-1;
        if (e->dist < dist) return (StringId)-1;

        if (e->hash == hash && strcmp(e->key, key) == 0)
            return e->value;

        i = (i + 1) & mask;
        dist++;
    }
}

static void map_insert(HashMap *m, const char *key, u64 hash, StringId value);

static int map_resize(HashMap *m, size_t new_cap) {
    Entry *old_entries = m->entries;
    size_t old_cap = m->cap;

    Entry *new_entries = calloc(new_cap, sizeof(Entry));
    if (!new_entries)
        return -1;

    m->entries = new_entries;
    m->cap = new_cap;
    m->len = 0;

    for (size_t i = 0; i < old_cap; i++) {
        if (old_entries[i].key) {
            map_insert(
                m,
                old_entries[i].key,
                old_entries[i].hash,
                old_entries[i].value
            );
        }
    }

    free(old_entries);
    return 0;
}

static void map_insert(HashMap *m, const char *key, u64 hash, StringId value) {
    if ((m->len + 1) * 10 >= m->cap * 8)
        map_resize(m, m->cap * 2);

    size_t mask = m->cap - 1;
    size_t i = hash & mask;

    Entry e = { key, hash, value, 0 };

    while (1) {

        if (!m->entries[i].key) {
            m->entries[i] = e;
            m->len++;
            return;
        }

        if (m->entries[i].dist < e.dist) {
            Entry tmp = m->entries[i];
            m->entries[i] = e;
            e = tmp;
        }

        i = (i + 1) & mask;
        e.dist++;
    }
}

void interner_init(Interner *i, Arena* a, size_t cap) {
    map_init(&i->map, cap);

    i->vec = malloc(sizeof(char*) * cap);
    i->cap = cap;
    i->len = 0;
    i->arena = a;
}

void interner_predefined(Interner *i, Arena* a, size_t cap) {
    interner_init(i, a, cap);
    interner_intern(i, "", 0); // ? EOF
    interner_intern(i, "$", 1); // ? VDECL
}

StringId interner_intern(Interner *i, const char *s, size_t len) {
    char *owned = arena_strdup(i->arena, s, len);
    u64 h = hash_str(owned);

    StringId found = map_get(&i->map, owned, h);
    if (found != (StringId)-1)
        return found;

    StringId id = i->len++;
    i->vec[id] = owned;

    map_insert(&i->map, owned, h, id);

    return id;
}

const char *interner_resolve(Interner *i, StringId id) {
    return i->vec[id];
}

void interner_free(Interner *i) {
    free(i->map.entries);
    free(i->vec);
}