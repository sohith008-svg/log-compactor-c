#ifndef COMPACTOR_H
#define COMPACTOR_H

#include "dedup.h"
#include "heap.h"
#include "ring.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    size_t drained;
    size_t deduped;
    size_t alerted;
    size_t heap_full;
} CompactorStats;

void compact_drain_alerts(RingBuffer *rb,
                          DedupTable *dt,
                          AlertHeap *heap,
                          uint8_t min_severity,
                          CompactorStats *stats);

#endif
