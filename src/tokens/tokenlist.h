
#ifndef TOKENLIST_H
#define TOKENLIST_H

#include "token.h"

typedef struct {
    Token* data;
    size_t len, cap;
} TokenList;

#define tokenlist_new(name)\
TokenList name;\
tokenlist_init(&name);

extern void tokenlist_init(TokenList* tl);
extern void tokenlist_free(TokenList* tl);

extern void tokenlist_push(TokenList* tl, Token t);
extern int tokenlist_get(const TokenList* tl, size_t idx, Token* t);

extern void tokenlist_print(const TokenList* tl);

#endif // !TOKENLIST_H