param([switch]$Clean)

if ($Clean) {
    if (Test-Path build) { Remove-Item build -Recurse -Force }
    exit 0
}

New-Item -ItemType Directory -Force build | Out-Null
gcc -std=c17 -O2 -Wall -Wextra -Werror -pedantic -Iinclude `
    src/ring.c src/heap.c src/dedup.c tests/test_compactor.c `
    -o build/test_compactor.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
.\build\test_compactor.exe
