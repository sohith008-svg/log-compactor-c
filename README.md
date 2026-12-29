# log-compactor-c

Fixed-memory, zero-`malloc` (hot-path) log-compaction and alert-scheduling pipeline in C17.

## Architecture
- `include/ring.h`, `src/ring.c`: Caller-backed `RingBuffer` with optional overwrite-on-full and drop accounting.
- `include/dedup.h`, `src/dedup.c`: Power-of-two open-addressing `DedupTable` with time-window suppression and linear probing.
- `include/heap.h`, `src/heap.c`: Fixed-capacity `AlertHeap` ordering alerts by severity and timestamp.
- `include/compactor.h`, `src/compactor.c`: Pipeline coordinator (`compact_drain_alerts`) draining `RingBuffer` through `DedupTable` into `AlertHeap` with `CompactorStats`.
- `tests/test_compactor.c`: Unit and integration tests covering bounds, wrap/drop, deduplication windows, and compaction stats.

## Build and Test
Windows (PowerShell, GCC C17):

```powershell
.\build.ps1
.\build.ps1 -Clean
```

Strict compiler flags used by `build.ps1` and `Makefile`:

```text
-std=c17 -O2 -Wall -Wextra -Werror -pedantic -Iinclude
```

`Makefile` is included for environments with `make` or `mingw32-make`.
