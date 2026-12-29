#ifndef RING_H
#define RING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t ts_ms;
    uint64_t dedup_key;
    uint32_t source_id;
    uint8_t severity;
    uint16_t len;
    char msg[128];
} LogRecord;

typedef struct {
    LogRecord *entries;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
    uint64_t dropped_count;
} RingBuffer;

bool ring_init(RingBuffer *rb, LogRecord *backing, size_t capacity);
bool ring_push(RingBuffer *rb, const LogRecord *rec, bool overwrite_on_full);
bool ring_pop(RingBuffer *rb, LogRecord *out);

#endif
