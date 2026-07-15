
#include "parser.h"
#include <stdio.h>

const char* expected = "";
TokenKind mismatch;

void parser_init(Parser *p, Arena* a, const TokenList *tl) {
    if (!tl || !tl)
        return;
    *p = (Parser) {
        a,
        tl,
        0
    };
}

#define PEEK_NO_EOF(t, msg)\
if (tokenlist_get(p->tl, p->idx, &t) != 0) {\
    expected = msg;\
    goto EOF_found;\
} 

#define CONSUME_NO_EOF(t, msg)\
if (tokenlist_get(p->tl, p->idx, &t) != 0) {\
    expected = msg;\
    goto EOF_found;\
} else {\
    p->idx += 1;\
}
#define MATCH(t, expected_tk, eof_msg)\
CONSUME_NO_EOF(t, eof_msg)\
if (t.tk != expected_tk) {\
    expected = eof_msg;\
    mismatch = t.tk;\
    goto MISMATCH_found;\
}

#define LITERAL_CASE(tk, e, t, lk)\
case tk:\
    expr_lit_init(e, t, lk);\
    break;

Expr* parser_parse_expr(Parser *p, int min_prec) { 
    Token t; 
    CONSUME_NO_EOF(t, "a value") 

    Expr* lt = arena_alloc(p->arena, sizeof(Expr));

    switch (t.tk) { 
        LITERAL_CASE(TK_IDENT, lt, t, LIT_IDENTIFIER) 
        LITERAL_CASE(TK_INTEGER, lt, t, LIT_INTEGER) 
        
        default: 
            printf("Invalid value: "); 
            tokenkind_print(t.tk); 
            printf("\n"); 
            return NULL; 
    }

    while (p->idx < p->tl->len) { 
        PEEK_NO_EOF(t, "an op or semicolon") 
        int precedence; 
        OpKind opkind; 
        switch (t.tk) { 
            case TK_OP_PLUS: 
                precedence = 1; 
                opkind = OP_ADD; 
                break; 
        
            case TK_OP_MINUS: 
                precedence = 1; 
                opkind = OP_SUB; 
                break; 
                
            case TK_OP_STAR: 
                precedence = 2;
                opkind = OP_MUL; 
                break; 
                
            case TK_OP_SLASH: 
                precedence = 2; 
                opkind = OP_DIV; 
                break; 
                
            case TK_OP_SEMICOLON:
                return lt; 
                
            default: 
                printf("Invalid arithmetic op: "); 
                tokenkind_print(t.tk); 
                printf("\n"); 
                return NULL; 
        } 
        if (precedence < min_prec) 
            return lt; 

        p->idx += 1;

        Expr* rt; 
        if ((rt = parser_parse_expr(p, precedence + 1)) == NULL) 
            return NULL; 
        
        Expr* bin = arena_alloc(p->arena, sizeof(Expr));
        expr_bin_init(bin, lt, rt, opkind); 
        lt = bin;
    } 
    EOF_found: 
        printf("Expected %s, found EOF instead\n", expected); 
        return NULL;
    MISMATCH_found: 
        printf("Expected %s, found ", expected); 
        tokenkind_print(mismatch); 
        printf(" instead\n"); 
        return NULL; 
    return lt; 
}

void parser_parse(Parser *p, StmtList* sl) {
    if (!p || !sl)
        return;

    while (p->idx < p->tl->len) {
        Token t;
        if (tokenlist_get(p->tl, p->idx, &t) != 0) 
            return;

        switch (t.tk) {
            case TK_KEY_VDECL:
                p->idx += 1;
                Token ident;

                MATCH(ident, TK_IDENT, "an identifier")
                MATCH(t, TK_OP_EQ, "an equal op")

                Expr* value = parser_parse_expr(p, 0);

                MATCH(t, TK_OP_SEMICOLON, "a semicolon")
                Stmt s;
                stmt_var_init(&s, ident, value);
                stmtlist_push(sl, s);
                break;

            default:
                printf("Invalid start of statement: ");
                tokenkind_print(t.tk);
                printf("\n");
                return;
        }
    }
    return;
    EOF_found:
        printf("Expected %s, found EOF instead\n", expected);
        return;
    MISMATCH_found:
        printf("Expected %s, found ", expected);
        tokenkind_print(mismatch);
        printf(" instead\n");
        return;
}