#include "arenas/arena.h"
#include "lexers/lexer.h"
#include "parsers/parser.h"

int main(void)
{
    Arena arena;
    arena_init(&arena, 4096);
    parse("$age = 13 * 2 + 2;", &arena)

    parse_destroy()
    lex_destroy()
    arena_free(&arena);

    return 0;
}