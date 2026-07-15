
#ifndef STMT_H
#define STMT_H
#include "../exprs/expr.h"

typedef enum {
    STMT_VAR
} StmtKind;

typedef struct {
    StmtKind kind;
    union {
        struct {
            Token ident;
            Expr* value;
        } variable;
    };
} Stmt;

extern void stmt_var_init(Stmt* s, Token ident, Expr* value);

extern void stmt_print(const Stmt* s);

#endif // !STMT_H