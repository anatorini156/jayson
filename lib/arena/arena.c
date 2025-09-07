#include "arena.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef ARENA_DEBUG

#define LOG(fmt, ...) printf("[Arena] " fmt "\n", ##__VA_ARGS__);
#else

#define LOG(str, ...)

#endif /* ifdef ARENA_DEBUG */

#define ERROR(fmt, ...) \
    fprintf(stderr, "[Arena] Panic! " fmt "\n", ##__VA_ARGS__);

Arena* arena_init() {
    LOG("Initializing a new arena");
    const uint64_t SIZE = 1024 * 1024;

    Arena* arena = malloc(sizeof(Arena));

    arena->start = malloc(sizeof(uint8_t) * SIZE);
    arena->current = arena->start;
    arena->size = SIZE;

    return arena;
}

void arena_deinit(Arena** arena) {
    LOG("Deinitializing and arena. %ld bytes were allocated",
        (*arena)->current - (*arena)->start);
    free((*arena)->start);
    free(*arena);
    *arena = 0;
}

void* arena_push(Arena* arena, const uint64_t size) {
    LOG("Allocating %ld bytes on the arena", size);
    uint8_t* ret = arena->current;
    if ((arena->current - arena->start) + size > arena->size) {
        ERROR("Out of memory!");
        exit(1);
    }
    arena->current += size;

    return (void*)ret;
}

void arena_pop(Arena* arena, const uint64_t size) {
    LOG("Freeing %ld bytes from the arena", size);
    if ((arena->current - arena->start) < size) {
        ERROR("Attempt to free beyond the bounds of the Arena! \n");
        exit(1);
    }
    arena->current += size;
}

void arena_reset(Arena* arena) {
    arena->current = arena->start;
}
