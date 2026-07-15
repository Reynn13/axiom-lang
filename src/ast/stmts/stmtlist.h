
#ifndef STMT_LIST_H
#define STMT_LIST_H

#include "stmt.h"

typedef struct {
    Stmt* data;
    size_t len, cap;
} StmtList;

#define stmtlist_new(name)\
StmtList name;\
stmtlist_init(&name);

extern void stmtlist_init(StmtList* sl);
extern void stmtlist_free(StmtList* sl);

extern void stmtlist_push(StmtList* sl, Stmt s);
extern int stmtlist_get(const StmtList* sl, size_t idx, Stmt* s);

extern void stmtlist_print(const StmtList* sl);

#endif // !STMT_LIST_H