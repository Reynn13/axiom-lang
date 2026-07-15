
#include "stmt.h"
#include <stdio.h>

void stmt_var_init(Stmt *s, Token ident, Expr *value) {
    *s = (Stmt) {
        STMT_VAR,
        .variable = {
            ident,
            value
        }
    };
}

void stmt_print(const Stmt *s) {
    if (!s)
        return;

    switch (s->kind) {
        case STMT_VAR:
            printf("Stmt(Var):\n");
            printf("  - Ident: ");
            token_print(&s->variable.ident);
            printf("\n");
            printf("  - Value:\n");
            expr_print(s->variable.value, "    "); //? 4 spaces
            break;
    }
}