#include "arena.h"
#include "str.h"
#include "tokenizer.h"
#include <regex.h>
#include <stdint.h>
#include <stdio.h>

void test_tokenier() {
    enum TOKEN_TYPES {
        L_CURLY = 0,
        R_CURLY = 1,
        L_BRACKET = 2,
        R_BRACKET = 3,
        COMA = 4,
        COLON = 5,
        LITERAL = 6,
        STR_LITERAL = 7,
    };
    Arena* arena = arena_init();
    Tokenizer* basic_tokenizer = tokenizer_init(arena);

    tokenizer_add_symbol(arena, basic_tokenizer, L_CURLY, "^\\{");
    tokenizer_add_symbol(arena, basic_tokenizer, R_CURLY, "^\\}");
    tokenizer_add_symbol(arena, basic_tokenizer, L_BRACKET, "^\\[");
    tokenizer_add_symbol(arena, basic_tokenizer, R_BRACKET, "^\\]");
    tokenizer_add_symbol(arena, basic_tokenizer, COMA, "^,");
    tokenizer_add_symbol(arena, basic_tokenizer, COLON, "^:");
    tokenizer_add_symbol(arena, basic_tokenizer, LITERAL, "^[a-zA-Z0-9.]+");
    tokenizer_add_symbol(arena, basic_tokenizer, STR_LITERAL, "^['\"][a-zA-Z0-9.]+['\"]");

    tokenizer_print_symbols(basic_tokenizer);
    tokenizer_tokenize(arena, basic_tokenizer, "[1,24,3,{\"a\":true}]");

    printf("Tokens found: %d\n", basic_tokenizer->tokens_len);
    Token* t;
    for (uint32_t i = 0; i < basic_tokenizer->tokens_len; i++) {
        t = basic_tokenizer->tokens[i];
        printf("%d : %s\n", t->symbol->type, t->content->buffer);
    }
}

void test_str() {
    Arena* arena = arena_init();
    Str* hello = str_from_charptr(arena, "Hello\n");
    str_print(hello);
    str_skip(hello, 3);
    str_print(hello);
}

int main(int argc, char* argv[]) {
    test_tokenier();
    // test_str();

    return 0;
}
