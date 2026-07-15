
#include "lexer.h"
#include <ctype.h>
#include <stdint.h>

#define lex_helper(l, f)\
while (f(l->src[l->idx])) {\
    l->idx += 1;\
    l->col += 1;\
}

#define ADVANCE()\
l->idx += 1;\
l->col += 1;

#define NORMAL_CASE(ch, t)\
case ch:\
    ADVANCE()\
    tk = t;\
    break;

void lexer_init(Lexer *l, const char *src) {
    *l = (Lexer) { 
        src, 
        .idx = 0,
        .col = 1,
        .line = 1,
    };
}

void lexer_lex(Lexer *l, Interner *i, TokenList* tl) {
    if (!l || !i || !tl)
        return;

    lex_loop:
    while (l->src[l->idx] != '\0') {
        const char c = l->src[l->idx];
        const size_t s_idx = l->idx;
        const uint_fast16_t s_col = l->col;
        const uint_fast16_t s_line = l->line;

        TokenKind tk;
        switch (c) {
            case '\n':
                l->line += 1;
            case '\r':
            case ' ':
                l->idx += 1;
                l->col += 1;
                goto lex_loop;

            NORMAL_CASE('$', TK_KEY_VDECL)
            NORMAL_CASE('=', TK_OP_EQ)
            NORMAL_CASE(';', TK_OP_SEMICOLON)
            NORMAL_CASE('+', TK_OP_PLUS)
            NORMAL_CASE('-', TK_OP_MINUS)
            NORMAL_CASE('*', TK_OP_STAR)
            NORMAL_CASE('/', TK_OP_SLASH)
            
            default:
                if (isdigit(c)) {
                    lex_helper(l, isdigit)
                    tk = TK_INTEGER;
                }
                else if (isalpha(c)) {
                    lex_helper(l, isalnum)
                    tk = TK_IDENT;
                }
                else {
                    //! TODO: Change this into LexerError
                    l->idx += 1; //? Skip for now
                    l->col += 1;
                    goto lex_loop;
                }

                break;   
        }

        StringId sid = interner_intern(i, l->src + s_idx, l->idx - s_idx);
        Token t;
        token_init(&t, sid, tk, s_idx, l->idx, s_col, l->col, s_line, l->line);
         tokenlist_push(tl, t);
    }
}
