
#include "stmtlist.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_CAP 8

void stmtlist_init(StmtList *sl) {
    *sl = (StmtList) {
        .data = malloc(DEFAULT_CAP * sizeof(Stmt)),
        .cap = DEFAULT_CAP,
        .len = 0
    };
}
void stmtlist_free(StmtList *sl) {
    if (!sl || !sl->data)
        return;

    free(sl->data);
}

static int stmtlist_resize(StmtList* sl) {
    const size_t new_cap = sl->cap * 2;
    Stmt* new_data = realloc(sl->data, new_cap);
    if (!new_data)
        return 1;
    sl->data = new_data;
    return 0;
}

void stmtlist_push(StmtList *sl, Stmt t) {
    if (!sl || !sl->data)
        return;

    if (sl->len >= sl->cap && !stmtlist_resize(sl)) 
        return;

    sl->data[sl->len++] = t;
}
int stmtlist_get(const StmtList *sl, size_t idx, Stmt* t) {
    if (!sl || !sl->data) 
        return 1;
    if (idx >= sl->len) 
        return 1;

    t = &sl->data[idx];
    return 0;
}

void stmtlist_print(const StmtList *sl) {
    if (!sl || !sl->data)
        return;

    printf("[\n");
    for (size_t i = 0; i < sl->len; i++) {
        printf("  ");
        stmt_print(&sl->data[i]);
    }
    printf("]\n");
}