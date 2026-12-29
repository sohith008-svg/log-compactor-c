#include "compactor.h"

void compact_drain_alerts(RingBuffer *rb,
                          DedupTable *dt,
                          AlertHeap *heap,
                          uint8_t min_severity,
                          CompactorStats *stats) {
    if (!rb || !dt || !heap) return;

    LogRecord rec;
    while (ring_pop(rb, &rec)) {
        if (stats) stats->drained++;

        if (dedup_check_and_record(dt, rec.dedup_key, rec.ts_ms)) {
            if (stats) stats->deduped++;
            continue;
        }

        if (rec.severity >= min_severity) {
            AlertItem item = {
                .ts_ms = rec.ts_ms,
                .id = rec.source_id,
                .severity = rec.severity
            };
            if (alert_heap_push(heap, item)) {
                if (stats) stats->alerted++;
            } else if (stats) {
                stats->heap_full++;
            }
        }
    }
}
