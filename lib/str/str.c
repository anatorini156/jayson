#include "str.h"
#include "arena.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Str* str_from_charptr(Arena* arena, const char* const from) {
    Str* rval = arena_alloc(arena, Str);
    uint32_t buffer_len = strlen(from);
    rval->buffer = arena_alloc_arr(arena, char, buffer_len + 1);
    memcpy(rval->buffer, from, sizeof(char) * buffer_len);
    rval->buffer[buffer_len] = '\0';
    rval->len = buffer_len;
    return rval;
}
Str* str_substr(Arena* arena, Str* str, uint32_t start, uint32_t len) {
    Str* rval = arena_alloc(arena, Str);
    rval->len = len;

    if (len == 0) {
        rval->len = str->len - start;
    }

    rval->buffer = arena_alloc_arr(arena, char, rval->len + 1);
    memcpy(rval->buffer, str->buffer + start, sizeof(char) * rval->len);
    rval->buffer[rval->len] = '\0';
    return rval;
}

Str* str_copy(Arena* arena, Str* str) {
    Str* rval = arena_alloc(arena, Str);
    rval->len = str->len;
    rval->buffer = arena_alloc_arr(arena, char, rval->len + 1);
    memcpy(rval->buffer, str->buffer, sizeof(char) * rval->len);
    rval->buffer[rval->len] = '\0';
    return rval;
}

void str_skip(Str* str, uint32_t len) {
    if (len > str->len) {
        exit(0);
    }
    str->buffer += len;
    str->len -= len;
}

void str_print(const Str* const str) {
    printf("%s", str->buffer);
}
