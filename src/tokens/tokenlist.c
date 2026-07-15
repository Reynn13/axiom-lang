
#include "tokenlist.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_CAP 8

void tokenlist_init(TokenList *tl) {
    *tl = (TokenList) {
        .data = malloc(DEFAULT_CAP * sizeof(Token)),
        .cap = DEFAULT_CAP,
        .len = 0
    };
}
void tokenlist_free(TokenList *tl) {
    if (!tl || !tl->data)
        return;

    free(tl->data);
}

static int tokenlist_resize(TokenList* tl) {
    const size_t new_cap = tl->cap * 2;
    Token* new_data = realloc(tl->data, new_cap * sizeof(Token));
    if (!new_data)
        return 1;
    tl->data = new_data;
    return 0;
}

void tokenlist_push(TokenList *tl, Token t) {
    if (!tl || !tl->data)
        return;

    if (tl->len >= tl->cap && tokenlist_resize(tl)) 
        return;

    tl->data[tl->len++] = t;
}
int tokenlist_get(const TokenList *tl, size_t idx, Token* t) {
    if (!tl || !tl->data) 
        return 1;
    if (idx >= tl->len) 
        return 1;

    *t = tl->data[idx];
    return 0;
}

void tokenlist_print(const TokenList *tl) {
    if (!tl || !tl->data)
        return;

    printf("[\n");
    for (size_t i = 0; i < tl->len; i++) {
        printf("  ");
        token_print(&tl->data[i]);
    }
    printf("]\n");
}