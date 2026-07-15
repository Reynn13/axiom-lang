
#ifndef LEXER_H
#define LEXER_H

#include "../interners/interner.h"
#include "../utils/result.h"
#include "../tokens/tokenlist.h"

typedef struct {
    const char *src;
    size_t idx;
    uint_fast16_t col, line;
} Lexer;

// make_result(LexerResult, Token, Diagnostic)

#define lexer_new(name, src)\
Lexer name;\
lexer_init(&name, src);

#define lex(src, arena) \
lexer_new(l, src)\
\
tokenlist_new(tl)\
\
interner_pdefined(i, arena, 8)\
\
lexer_lex(&l, &i, &tl); \
\
tokenlist_print(&tl); \

#define lex_destroy()\
interner_free(&i); \
tokenlist_free(&tl); 

#define lex_scoped(src, arena)\
{\
    lex(src, arena)\
}
extern void lexer_init(Lexer *l, const char *src); 
extern void lexer_lex(Lexer *l, Interner *i, TokenList* tl);

#endif // !LEXER_H