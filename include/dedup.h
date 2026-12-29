#ifndef DEDUP_H
#define DEDUP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t key;
    uint64_t last_seen_ms;
    bool occupied;
} DedupSlot;

typedef struct {
    DedupSlot *slots;
    size_t capacity; /* must be a power of two */
    size_t count;
    uint64_t window_ms;
    uint64_t suppressed_count;
} DedupTable;

bool dedup_init(DedupTable *t, DedupSlot *backing, size_t capacity, uint64_t window_ms);
/* Returns true if duplicate within window_ms (suppressed), false if new/expired & recorded. */
bool dedup_check_and_record(DedupTable *t, uint64_t key, uint64_t ts_ms);

#endif
