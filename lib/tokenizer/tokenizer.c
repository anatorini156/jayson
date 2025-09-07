#include "tokenizer.h"
#include "arena.h"
#include "regex.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ERROR(fmt, ...) \
    fprintf(stderr, "[Tokenizer] Panic! " fmt "\n", ##__VA_ARGS__);

enum MATCH_RESULT {
    TOKENIZER_ERROR = 0,
    TOKEN_MATCHED = 1,
    NO_MATCH = 2,
};

Tokenizer* tokenizer_init(Arena* arena) {
    Tokenizer* tokenizer = arena_alloc(arena, Tokenizer);

    tokenizer->symbols = arena_alloc_arr(arena, Symbol*, 10);
    tokenizer->tokens = arena_alloc_arr(arena, Token*, 10);

    tokenizer->symbols_len = 0;
    tokenizer->tokens_len = 0;

    tokenizer->symbols_max_len = 10;
    tokenizer->tokens_max_len = 10;

    return tokenizer;
}

static Symbol* _tokenizer_alloc_symbol(Tokenizer* tokenizer, Arena* arena) {
    Symbol* ret = 0;

    if (tokenizer->symbols_len == tokenizer->symbols_max_len) {
        Symbol** tmp = tokenizer->symbols;
        tokenizer->symbols =
            arena_alloc_arr(arena, Symbol*, tokenizer->symbols_len * 2);
        memcpy(tokenizer->symbols, tmp, tokenizer->symbols_max_len);
        tokenizer->symbols_max_len *= 2;
    }

    ret = arena_alloc(arena, Symbol);
    tokenizer->symbols[tokenizer->symbols_len] = ret;
    tokenizer->symbols_len++;

    return ret;
}

void tokenizer_add_symbol(Arena* arena,
                          Tokenizer* tokenizer,
                          const int type,
                          const char* const pattern) {
    Symbol* symbol = _tokenizer_alloc_symbol(tokenizer, arena);
    symbol->type = type;

    uint32_t expr_size = strlen(pattern);
    symbol->pattern = arena_alloc_arr(arena, char, expr_size + 1);
    memcpy(symbol->pattern, pattern, expr_size);
    symbol->pattern[expr_size] = '\0';
}

void tokenizer_print_symbols(Tokenizer* tokenizer) {
    for (uint32_t i = 0; i < tokenizer->symbols_len; i++) {
        printf("%d : %s\n",
               tokenizer->symbols[i]->type,
               tokenizer->symbols[i]->pattern);
    }
}

static uint8_t _tokenizer_compile_symbols(Tokenizer* tokenizer) {
    int status;
    Symbol* s;

    for (uint32_t symbol = 0; symbol < tokenizer->symbols_len; symbol++) {
        s = tokenizer->symbols[symbol];
        if (regcomp(&s->re, s->pattern, REG_EXTENDED | REG_NOSUB) != 0) {
            ERROR("Invalid regex pattern: %s", s->pattern);
            return 0;
        }
    }
    return 1;
}

static void _tokenizer_free_compiled_symbols(Tokenizer* tokenizer) {
    for (uint32_t symbol = 0; symbol < tokenizer->symbols_len; symbol++) {
        regfree(&tokenizer->symbols[symbol]->re);
    }
}

static Token* _tokenizer_alloc_token(Tokenizer* tokenizer, Arena* arena) {
    Token* ret = 0;

    if (tokenizer->tokens_len == tokenizer->tokens_max_len) {
        Token** tmp = tokenizer->tokens;
        tokenizer->tokens =
            arena_alloc_arr(arena, Token*, tokenizer->tokens_len * 2);
        memcpy(tokenizer->tokens, tmp, tokenizer->tokens_max_len);
        tokenizer->tokens_max_len *= 2;
    }

    ret = arena_alloc(arena, Token);
    tokenizer->tokens[tokenizer->tokens_len] = ret;
    tokenizer->tokens_len++;

    return ret;
}

static void _tokenizer_add_token(Tokenizer* tokenizer, Arena* arena, Symbol* symbol, char* sequence) {
    Token* token = _tokenizer_alloc_token(tokenizer, arena);
    uint32_t sequence_len = strlen(sequence);
    token->symbol = symbol;
    token->content = arena_alloc_arr(arena, char, sequence_len + 1);
    memcpy(token->content, sequence, sequence_len);
    token->content[sequence_len] = '\0';
}

static enum MATCH_RESULT
tokenizer_match(Tokenizer* tokenizer, Arena* persistent, Arena* scratch, char* sequence) {
    regex_t re;
    regmatch_t* matches = arena_alloc(scratch, regmatch_t);
    Symbol* symbol;

    for (uint32_t i = 0; i < tokenizer->symbols_len; i++) {
        symbol = tokenizer->symbols[i];
        if (regexec(&symbol->re, sequence, 1, matches, 0) != REG_NOMATCH) {
            _tokenizer_add_token(tokenizer, persistent, symbol, sequence);
            printf("Token matched: %s\n", sequence);
            return TOKEN_MATCHED;
        }
    }

    return NO_MATCH;
}

void tokenizer_tokenize(Arena* arena,
                        Tokenizer* tokenizer,
                        const char* const stream) {
    uint32_t offset = 0;
    uint32_t input_size = strlen(stream);
    Arena* scratch_arena = arena_init();

    if (!_tokenizer_compile_symbols(tokenizer)) {
        ERROR("Invalid symbol. See above log for details");
    }

    char* buff = arena_alloc_arr(scratch_arena, char, 32);
    uint32_t buff_pos = 0;
    uint32_t buff_size = 32;

    while (offset < input_size) {
        buff[buff_pos++] = stream[offset++];
        buff[buff_pos++] = '\0';
        switch (tokenizer_match(tokenizer, arena, scratch_arena, buff)) {
            case TOKEN_MATCHED:
                buff_pos = 0;
                buff[buff_pos] = '\0';
                break;
            case NO_MATCH:
                break;
            case TOKENIZER_ERROR:
                exit(1);
                break;
        }
    }
    _tokenizer_free_compiled_symbols(tokenizer);

    arena_deinit(&scratch_arena);
}
