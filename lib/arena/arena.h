#pragma once
#include <stdint.h>
#include <sys/types.h>

// #define ARENA_DEBUG
#define arena_alloc(arena, type) arena_push(arena, sizeof(type))
#define arena_alloc_arr(arena, type, count) arena_push(arena, count * sizeof(type))

#define arena_free(arena, type) arena_pop(arena, sizeof(type))
#define arena_free_arr(arena, type, count) arena_pop(arena, count * sizeof(type))

typedef struct arena_t {
    uint8_t* start;
    uint8_t* current;
    uint64_t size;
} Arena;

Arena* arena_init();

void arena_deinit(Arena** arena);

void* arena_push(Arena* arena, const uint64_t size);

void arena_pop(Arena* arena, const uint64_t size);

void arena_reset(Arena* arena);
