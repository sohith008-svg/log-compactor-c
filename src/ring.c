#include "ring.h"

bool ring_init(RingBuffer *rb, LogRecord *backing, size_t capacity) {
    if (!rb || !backing || capacity == 0) return false;
    rb->entries = backing;
    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
    rb->dropped_count = 0;
    return true;
}

bool ring_push(RingBuffer *rb, const LogRecord *rec, bool overwrite_on_full) {
    if (!rb || !rec) return false;

    if (rb->count == rb->capacity) {
        rb->dropped_count++;
        if (!overwrite_on_full) return false;
        rb->tail = (rb->tail + 1) % rb->capacity;
        rb->count--;
    }

    rb->entries[rb->head] = *rec;
    rb->head = (rb->head + 1) % rb->capacity;
    rb->count++;
    return true;
}

bool ring_pop(RingBuffer *rb, LogRecord *out) {
    if (!rb || !out || rb->count == 0) return false;
    *out = rb->entries[rb->tail];
    rb->tail = (rb->tail + 1) % rb->capacity;
    rb->count--;
    return true;
}
