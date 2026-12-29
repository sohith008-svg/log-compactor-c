#include "dedup.h"

static bool is_pow2(size_t n) {
    return n > 0 && (n & (n - 1)) == 0;
}

static size_t hash_u64(uint64_t x, size_t mask) {
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return (size_t)(x & mask);
}

bool dedup_init(DedupTable *t, DedupSlot *backing, size_t capacity, uint64_t window_ms) {
    if (!t || !backing || !is_pow2(capacity)) return false;
    t->slots = backing;
    t->capacity = capacity;
    t->count = 0;
    t->window_ms = window_ms;
    t->suppressed_count = 0;
    for (size_t i = 0; i < capacity; i++) {
        t->slots[i].occupied = false;
        t->slots[i].key = 0;
        t->slots[i].last_seen_ms = 0;
    }
    return true;
}

bool dedup_check_and_record(DedupTable *t, uint64_t key, uint64_t ts_ms) {
    if (!t || t->capacity == 0) return false;
    size_t mask = t->capacity - 1;
    size_t idx = hash_u64(key, mask);
    size_t first_expired = t->capacity;

    for (size_t step = 0; step < t->capacity; step++) {
        size_t pos = (idx + step) & mask;
        DedupSlot *s = &t->slots[pos];

        if (!s->occupied) {
            size_t target = (first_expired != t->capacity) ? first_expired : pos;
            DedupSlot *dst = &t->slots[target];
            if (!dst->occupied) t->count++;
            dst->key = key;
            dst->last_seen_ms = ts_ms;
            dst->occupied = true;
            return false;
        }

        if (s->key == key) {
            if (ts_ms >= s->last_seen_ms && (ts_ms - s->last_seen_ms) <= t->window_ms) {
                t->suppressed_count++;
                return true;
            }
            s->last_seen_ms = ts_ms;
            return false;
        }

        if (first_expired == t->capacity && ts_ms >= s->last_seen_ms &&
            (ts_ms - s->last_seen_ms) > t->window_ms) {
            first_expired = pos;
        }
    }

    if (first_expired != t->capacity) {
        DedupSlot *dst = &t->slots[first_expired];
        dst->key = key;
        dst->last_seen_ms = ts_ms;
        dst->occupied = true;
        return false;
    }

    return false;
}
