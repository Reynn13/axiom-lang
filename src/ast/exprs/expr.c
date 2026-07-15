
#include "expr.h"
#include <stdio.h>
#include <string.h>

void expr_bin_init(Expr *e, Expr *left, Expr *right, OpKind op) {
    *e = (Expr) {
        EXPR_BINARY,
        .binary = {
            left,
            right,
            op
        }
    };
}

void expr_lit_init(Expr *e, Token t, LitKind lk) {
    *e = (Expr) {
        EXPR_LIT,
        .lit = {
            t,
            lk
        }
    };
}

#define PRINT_CASE(lit)\
case lit:\
    printf(#lit);\
    break;

void expr_print(const Expr *e, const char *indent) {
    if (!e)
        return;
    switch (e->kind) {
        case EXPR_LIT:
            printf("%sLiteral(", indent);
            switch (e->lit.kind) {
                PRINT_CASE(LIT_INTEGER)
                PRINT_CASE(LIT_IDENTIFIER)
            }
            printf(") - ");
            token_print(&e->lit.t);
            break;
        case EXPR_BINARY:
            printf("%sBinary(", indent);
            switch (e->binary.op) {
                PRINT_CASE(OP_ADD)
                PRINT_CASE(OP_SUB)
                PRINT_CASE(OP_MUL)
                PRINT_CASE(OP_DIV)
            }
            printf("):\n");
            char new_indent[100];
            strcpy(new_indent, indent);
            strcat(new_indent, "  "); //? Add 2 spaces more

            printf("%sLeft:\n", new_indent);
            expr_print(e->binary.left, new_indent);
            printf("\n");
            printf("%sRight:\n", new_indent);
            expr_print(e->binary.right, new_indent);

            break;
    }
}