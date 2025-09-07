#pragma once

#include "arena.h"
#include "regex.h"
#include "str.h"
#include <stdint.h>

typedef struct symbol_t {
    int type;
    char* pattern;
    regex_t re;
} Symbol;

typedef struct token_t {
    Symbol* symbol;
    Str* content;
    uint32_t offset;
} Token;

typedef struct tokenizer_t {
    Symbol** symbols;
    uint32_t symbols_len;
    uint32_t symbols_max_len;

    Token** tokens;
    uint32_t tokens_len;
    uint32_t tokens_max_len;

} Tokenizer;

Tokenizer* tokenizer_init(Arena* arena);

void tokenizer_add_symbol(Arena* arena, Tokenizer* tokenizer, const int type, const char* pattern);

void tokenizer_print_symbols(Tokenizer* tokenizer);

void tokenizer_tokenize(Arena* arena, Tokenizer* tokenizer, const char* const stream);
