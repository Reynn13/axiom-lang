
#ifndef EXPR_H
#define EXPR_H
#include "../../interners/interner.h"
#include "../../tokens/token.h"
#include <stdint.h>

typedef enum {
    EXPR_BINARY,
    EXPR_LIT
} ExprKind;

typedef enum {
    LIT_INTEGER,
    LIT_IDENTIFIER
} LitKind;

typedef enum {
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV
} OpKind;

typedef struct Expr Expr;

struct Expr {
    ExprKind kind;

    union {
        struct {
            Expr* left;
            Expr* right;
            OpKind op;
        } binary;

        struct {
            Token t;
            LitKind kind;
        } lit;
    };
};

extern void expr_bin_init(Expr* e, Expr* left, Expr* right, OpKind op);
extern void expr_lit_init(Expr* e, Token t, LitKind lk);

extern void expr_print(const Expr* e, const char* indent);

#endif // !EXPR_H