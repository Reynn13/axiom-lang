
#ifndef PARSER_H
#define PARSER_H
#include "../tokens/tokenlist.h"
#include "../ast/exprs/expr.h"
#include "../ast/stmts/stmtlist.h"


typedef struct {
    Arena* arena;
    const TokenList* tl;
    size_t idx;
} Parser;

#define parser_new(name, a, tl)\
Parser name;\
parser_init(&name, a, tl);

#define parse(src, arena)\
lex(src, arena)\
\
stmtlist_new(sl)\
\
parser_new(p, arena, &tl)\
parser_parse(&p, &sl);\
\
stmtlist_print(&sl);

#define parse_destroy()\
stmtlist_free(&sl);

extern void parser_init(Parser* p, Arena* a, const TokenList* tl);
extern void parser_parse(Parser* p, StmtList* sl);

extern Expr* parser_parse_expr(Parser* p, int min_prec);

#endif // !PARSER_H