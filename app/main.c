#include "arena.h"
#include "tokenizer.h"
#include <regex.h>
#include <stdint.h>
#include <stdio.h>

int main(int argc, char* argv[]) {

    enum TOKEN_TYPES {
        L_CURLY = 0,
        R_CURLY = 1,
        L_BRACKET = 2,
        R_BRACKET = 3,
        COMA = 4,
        COLON = 5,
        LITERAL = 6,
    };
    Arena* arena = arena_init();
    Tokenizer* basic_tokenizer = tokenizer_init(arena);

    tokenizer_add_symbol(arena, basic_tokenizer, L_CURLY, "\\{");
    tokenizer_add_symbol(arena, basic_tokenizer, R_CURLY, "\\}");
    tokenizer_add_symbol(arena, basic_tokenizer, COMA, ",");
    tokenizer_add_symbol(arena, basic_tokenizer, COLON, ":");
    tokenizer_add_symbol(arena, basic_tokenizer, LITERAL, "[a-zA-Z0-9.]+");

    tokenizer_print_symbols(basic_tokenizer);
    tokenizer_tokenize(arena, basic_tokenizer, "{123}");

    printf("Tokens found:\n");
    Token* t;
    for (uint32_t i = 0; i < basic_tokenizer->tokens_len; i++) {
        t = basic_tokenizer->tokens[i];
        printf("%d : %s\n", t->symbol->type, t->content);
    }

    return 0;
}
