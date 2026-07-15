
#include "token.h"
#include <stdio.h>

void token_init(
    Token *t,
    StringId sid, TokenKind tk,
    
    size_t s_idx, size_t e_idx, 

    uint_fast16_t s_col, uint_fast16_t e_col, 
    uint_fast16_t s_line, uint_fast16_t e_line
) {
    *t = (Token) {
        sid,
        tk,
        s_idx,
        e_idx,
        s_col,
        e_col,
        s_line,
        e_line
    };
}

#define PRINT_CASE(tk)\
case tk:\
    printf(#tk);\
    break;

void tokenkind_print(TokenKind tk) {
    switch (tk) {
        PRINT_CASE(TK_IDENT)
        PRINT_CASE(TK_INTEGER)
        PRINT_CASE(TK_KEY_VDECL)
        PRINT_CASE(TK_OP_EQ)
        PRINT_CASE(TK_OP_SEMICOLON)
        PRINT_CASE(TK_OP_PLUS)
        PRINT_CASE(TK_OP_MINUS)
        PRINT_CASE(TK_OP_STAR)
        PRINT_CASE(TK_OP_SLASH)

        default:
            printf("DEFAULT");
            break;
    }
}

void token_print(const Token *t) {
    if (!t)
        return;

    printf(
    "Token(%zu) - Kind(",
        (size_t)t->sid
    );
    tokenkind_print(t->tk);
    printf(
    ") - Location { idx: %zu-%zu, col: %u-%u, ln: %u-%u }\n",
        t->s_idx,
        t->e_idx,
        (unsigned)t->s_col,
        (unsigned)t->e_col,
        (unsigned)t->s_line,
        (unsigned)t->e_line
    );

}