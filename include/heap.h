#ifndef HEAP_H
#define HEAP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t ts_ms;
    uint32_t id;
    uint8_t severity;
} AlertItem;

typedef struct {
    AlertItem *data;
    size_t size;
    size_t capacity;
} AlertHeap;

bool alert_heap_init(AlertHeap *h, AlertItem *backing, size_t capacity);
bool alert_heap_push(AlertHeap *h, AlertItem item);
bool alert_heap_pop(AlertHeap *h, AlertItem *out);

#endif
