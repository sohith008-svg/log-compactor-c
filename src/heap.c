#include "heap.h"

static bool higher_priority(AlertItem a, AlertItem b) {
    if (a.severity != b.severity) return a.severity > b.severity;
    return a.ts_ms < b.ts_ms; /* older event wins ties */
}

static void swap_items(AlertItem *a, AlertItem *b) {
    AlertItem tmp = *a;
    *a = *b;
    *b = tmp;
}

bool alert_heap_init(AlertHeap *h, AlertItem *backing, size_t capacity) {
    if (!h || !backing || capacity == 0) return false;
    h->data = backing;
    h->size = 0;
    h->capacity = capacity;
    return true;
}

bool alert_heap_push(AlertHeap *h, AlertItem item) {
    if (!h || h->size >= h->capacity) return false;
    size_t i = h->size++;
    h->data[i] = item;

    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (!higher_priority(h->data[i], h->data[parent])) break;
        swap_items(&h->data[i], &h->data[parent]);
        i = parent;
    }
    return true;
}

bool alert_heap_pop(AlertHeap *h, AlertItem *out) {
    if (!h || !out || h->size == 0) return false;
    *out = h->data[0];
    h->size--;

    if (h->size > 0) {
        h->data[0] = h->data[h->size];
        size_t i = 0;
        for (;;) {
            size_t left = 2 * i + 1;
            size_t right = left + 1;
            size_t best = i;

            if (left < h->size && higher_priority(h->data[left], h->data[best])) best = left;
            if (right < h->size && higher_priority(h->data[right], h->data[best])) best = right;
            if (best == i) break;

            swap_items(&h->data[i], &h->data[best]);
            i = best;
        }
    }
    return true;
}
