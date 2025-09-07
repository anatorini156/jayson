#pragma once
#include "arena.h"
#include <stdint.h>

typedef struct str_t {
    char* buffer;
    uint32_t len;
} Str;

typedef struct str_slice_t {
    Str* strs;
    uint32_t size;
} StrSlice;

Str* str_from_charptr(Arena* arena, const char* const from);
Str* str_substr(Arena* arena, Str* str, uint32_t start, uint32_t len);
Str* str_join(Arena* arena, ...);
Str* str_copy(Arena* arena, Str* str);
void str_skip(Str* str, uint32_t len);
void str_print(const Str* const str);

StrSlice* str_split(Arena* arena, Str* str, const char* const delimiter);
