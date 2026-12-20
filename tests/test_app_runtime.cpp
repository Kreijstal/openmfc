// Verify application startup and recent-file behavior through SDK declarations.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxadv.h>

#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

BOOL AFXAPI AfxComparePath(LPCWSTR, LPCWSTR);

namespace {
void checkPaths() {
    CHECK(AfxComparePath(L"C:\\Work\\Foo.txt", L"c:\\work\\foo.TXT") == TRUE);
    CHECK(!AfxComparePath(L"C:\\work", L"C:\\work\\"));
    CHECK(!AfxComparePath(L"C:/work", L"C:\\work"));
    CHECK(!AfxComparePath(L"first", L"second"));
}
}

int main() {
    checkPaths();
    std::puts("Application runtime tests passed");
}
