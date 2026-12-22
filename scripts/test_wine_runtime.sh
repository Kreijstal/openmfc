#!/usr/bin/env bash
# Load openmfc.dll under Wine, find its exports and catch one of its exceptions.
set -eu

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="${BUILD:-$ROOT/build-phase4}"

WINE="$(command -v wine64 || command -v wine || true)"
if [[ -z "$WINE" ]]; then
    echo "Wine is required (sudo apt-get install wine wine64)" >&2
    exit 1
fi
if [[ ! -f "$BUILD/openmfc.dll" ]]; then
    echo "$BUILD/openmfc.dll not found; build it with phase4/scripts/build_msvc.py" >&2
    exit 1
fi

TEST_DIR="$(mktemp -d)"
trap 'rm -rf "$TEST_DIR"' EXIT
cp "$BUILD/openmfc.dll" "$TEST_DIR/"
cd "$TEST_DIR"

cat > test_load.c <<'EOF'
#include <windows.h>
#include <stdio.h>

// The code of every exception that the Microsoft C++ runtime throws.
static LONG CALLBACK caught(EXCEPTION_POINTERS* info) {
    if (info->ExceptionRecord->ExceptionCode != 0xe06d7363) return EXCEPTION_CONTINUE_SEARCH;
    puts("AfxThrowMemoryException throws a C++ exception");
    fflush(stdout);
    ExitProcess(0);
}

int main(void) {
    static const char* const names[] = {
        "?AfxGetDllVersion@@YAKXZ", "?AfxThrowMemoryException@@YAXXZ",
        "?AfxThrowResourceException@@YAXXZ", "?AfxThrowNotSupportedException@@YAXXZ"};
    HMODULE library = LoadLibraryA("openmfc.dll");
    if (!library) {
        printf("openmfc.dll cannot be loaded: error %lu\n", GetLastError());
        return 1;
    }
    for (int i = 0; i < 4; ++i) {
        if (!GetProcAddress(library, names[i])) {
            printf("Missing export: %s\n", names[i]);
            return 1;
        }
    }
    puts("openmfc.dll is loaded and has the checked exports");
    AddVectoredExceptionHandler(1, caught);
    ((void (*)(void))GetProcAddress(library, names[1]))();
    puts("AfxThrowMemoryException returned");
    return 1;
}
EOF
x86_64-w64-mingw32-gcc -O2 -Wall -o test_load.exe test_load.c
WINEDEBUG="${WINEDEBUG:--all}" "$WINE" ./test_load.exe
echo "Wine runtime test passed"
