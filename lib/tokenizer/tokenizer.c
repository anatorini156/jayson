#include "tokenizer.h"
#include "arena.h"
#include "regex.h"
#include "str.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ERROR(fmt, ...) \
    fprintf(stderr, "[Tokenizer] Panic! " fmt "\n", ##__VA_ARGS__);

enum MATCH_RESULT {
    TOKEN_MATCHED = 1,
    NO_MATCH = 2,
};

typedef enum tokenizer_state_t {
    TOKENIZER_SEARCHING = 0,
    TOKENIZER_END_OF_INPUT = 1,
    TOKENIZER_INVALID_INPUT = 2,
    TOKENIZER_ERROR = 3,
} TOKENIZER_STATE;

Tokenizer* tokenizer_init(Arena* arena) {
    Tokenizer* tokenizer = arena_alloc(arena, Tokenizer);

    tokenizer->symbols_max_len = 100;
    tokenizer->tokens_max_len = 5;

    tokenizer->symbols_len = 0;
    tokenizer->tokens_len = 0;

    tokenizer->symbols = arena_alloc_arr(arena, Symbol*, tokenizer->symbols_max_len);
    tokenizer->tokens = arena_alloc_arr(arena, Token*, tokenizer->tokens_max_len);

    return tokenizer;
}

static Symbol* _tokenizer_alloc_symbol(Tokenizer* tokenizer, Arena* arena) {
    Symbol* ret = 0;

    if (tokenizer->symbols_len == tokenizer->symbols_max_len) {
        Symbol** tmp = tokenizer->symbols;
        tokenizer->symbols =
            arena_alloc_arr(arena, Symbol*, tokenizer->symbols_len * 2);
        memcpy(tokenizer->symbols, tmp, sizeof(Symbol*) * tokenizer->symbols_max_len);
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
    memcpy(symbol->pattern, pattern, sizeof(char) * expr_size);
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
        if (regcomp(&s->re, s->pattern, REG_EXTENDED) != 0) {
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
    printf("Allocating new token %d...\n", tokenizer->tokens_len);
    Token* ret = 0;

    if (tokenizer->tokens_len == tokenizer->tokens_max_len) {
        printf("Reallocating...");
        Token** tmp = tokenizer->tokens;
        tokenizer->tokens = arena_alloc_arr(arena, Token*, tokenizer->tokens_len * 2);
        // for (int i = 0; i < tokenizer->tokens_len; i++) {
        //     tokenizer->tokens[i] = tmp[i];
        // }
        memcpy(tokenizer->tokens, tmp, sizeof(Token*) * tokenizer->tokens_max_len);
        tokenizer->tokens_max_len *= 2;
    }

    ret = arena_alloc(arena, Token);
    tokenizer->tokens[tokenizer->tokens_len] = ret;
    tokenizer->tokens_len++;

    return ret;
}

static Token* _tokenizer_add_token(Tokenizer* tokenizer, Arena* arena, Symbol* symbol, Str* sequence, regmatch_t* match) {
    Token* token = _tokenizer_alloc_token(tokenizer, arena);

    token->content = str_substr(arena, sequence, match->rm_so, match->rm_eo - match->rm_so);
    token->offset = match->rm_so;
    token->symbol = symbol;

    return token;
}

static enum MATCH_RESULT
tokenizer_match(Tokenizer* tokenizer, Arena* persistent, Arena* scratch, Str* sequence, Token** token) {
    regex_t re;
    regmatch_t* match = arena_alloc(scratch, regmatch_t);
    Symbol* symbol;

    for (uint32_t i = 0; i < tokenizer->symbols_len; i++) {
        symbol = tokenizer->symbols[i];
        if (regexec(&symbol->re, sequence->buffer, 1, match, 0) != REG_NOMATCH) {
            *token = _tokenizer_add_token(tokenizer, persistent, symbol, sequence, match);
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

    Str* str = str_from_charptr(scratch_arena, stream);
    Token* token = 0;

    if (!_tokenizer_compile_symbols(tokenizer)) {
        ERROR("Invalid symbol. See above log for details");
    }

    TOKENIZER_STATE state = TOKENIZER_SEARCHING;
    while (state == TOKENIZER_SEARCHING) {
        switch (tokenizer_match(tokenizer, arena, scratch_arena, str, &token)) {
            case TOKEN_MATCHED:
                str_skip(str, token->content->len);
                if (str->len == 0) {
                    state = TOKENIZER_END_OF_INPUT;
                }
                break;
            case NO_MATCH:
                state = TOKENIZER_INVALID_INPUT;
                break;
        }
    }
    _tokenizer_free_compiled_symbols(tokenizer);

    arena_deinit(&scratch_arena);
}
