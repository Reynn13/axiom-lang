
#ifndef TOKEN_H
#define TOKEN_H

#include "../interners/interner.h"
#include <stdint.h>

typedef enum {
    TK_IDENT,
    TK_INTEGER,
    
    TK_KEY_VDECL,

    TK_OP_EQ,
    TK_OP_SEMICOLON,
    TK_OP_PLUS,
    TK_OP_MINUS,
    TK_OP_STAR,
    TK_OP_SLASH,
} TokenKind;

typedef struct {
    StringId sid;
    TokenKind tk;
    size_t s_idx, e_idx;
    uint_fast16_t s_col, e_col, s_line, e_line;
} Token;

extern void token_init(
    Token* t, 
    StringId sid, TokenKind tk,

    //? SPAN
    size_t s_idx, size_t e_idx, 

    uint_fast16_t s_col, uint_fast16_t e_col, 
    uint_fast16_t s_line, uint_fast16_t e_line
);

extern void tokenkind_print(TokenKind tk);
extern void token_print(const Token* t);


#endif // !TOKEN_H