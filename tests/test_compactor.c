 #include "dedup.h"
#include "heap.h"
#include "ring.h"
#include <assert.h>
#include <stdio.h>

static void test_ring_wrap_and_drop(void) {
    LogRecord pool[2];
    RingBuffer rb;
    assert(ring_init(&rb, pool, 2));

    LogRecord r1 = {.ts_ms = 10, .source_id = 1, .severity = 1};
    LogRecord r2 = {.ts_ms = 20, .source_id = 1, .severity = 2};
    LogRecord r3 = {.ts_ms = 30, .source_id = 1, .severity = 3};

    assert(ring_push(&rb, &r1, true));
    assert(ring_push(&rb, &r2, true));
    assert(ring_push(&rb, &r3, true)); /* overwrites r1 */
    assert(rb.dropped_count == 1);

    LogRecord out;
    assert(ring_pop(&rb, &out) && out.ts_ms == 20);
    assert(ring_pop(&rb, &out) && out.ts_ms == 30);
    assert(!ring_pop(&rb, &out));
}

static void test_ring_no_overwrite_and_bounds(void) {
    LogRecord pool[2];
    RingBuffer rb;
    assert(!ring_init(NULL, pool, 2));
    assert(!ring_init(&rb, NULL, 2));
    assert(!ring_init(&rb, pool, 0));
    assert(ring_init(&rb, pool, 2));

    LogRecord r1 = {.ts_ms = 1, .source_id = 1, .severity = 1};
    LogRecord r2 = {.ts_ms = 2, .source_id = 1, .severity = 2};
    LogRecord r3 = {.ts_ms = 3, .source_id = 1, .severity = 3};
    LogRecord out;

    assert(!ring_pop(&rb, &out));
    assert(ring_push(&rb, &r1, false));
    assert(ring_push(&rb, &r2, false));
    assert(!ring_push(&rb, &r3, false));
    assert(rb.dropped_count == 1);
}

static void test_alert_heap_order(void) {
    AlertItem backing[4];
    AlertHeap h;
    assert(alert_heap_init(&h, backing, 4));

    assert(alert_heap_push(&h, (AlertItem){.ts_ms = 50, .id = 1, .severity = 2}));
    assert(alert_heap_push(&h, (AlertItem){.ts_ms = 10, .id = 2, .severity = 5}));
    assert(alert_heap_push(&h, (AlertItem){.ts_ms = 20, .id = 3, .severity = 5}));
    assert(alert_heap_push(&h, (AlertItem){.ts_ms = 5,  .id = 4, .severity = 1}));
    assert(!alert_heap_push(&h, (AlertItem){.ts_ms = 6, .id = 5, .severity = 1}));

    AlertItem out;
    assert(alert_heap_pop(&h, &out) && out.id == 2); /* sev 5, ts 10 */
    assert(alert_heap_pop(&h, &out) && out.id == 3); /* sev 5, ts 20 */
    assert(alert_heap_pop(&h, &out) && out.id == 1); /* sev 2 */
    assert(alert_heap_pop(&h, &out) && out.id == 4); /* sev 1 */
    assert(!alert_heap_pop(&h, &out));
}

static void test_dedup_window(void) {
    DedupSlot slots[8];
    DedupTable dt;
    assert(dedup_init(&dt, slots, 8, 1000));

    assert(!dedup_check_and_record(&dt, 42, 100));
    assert(dedup_check_and_record(&dt, 42, 500));   /* suppressed */
    assert(!dedup_check_and_record(&dt, 42, 1500)); /* expired, allowed */
    assert(dt.suppressed_count == 1);
}

int main(void) {
    test_ring_wrap_and_drop();
    test_ring_no_overwrite_and_bounds();
    test_alert_heap_order();
    test_dedup_window();
    printf("All tests passed.\n");
    return 0;
}
