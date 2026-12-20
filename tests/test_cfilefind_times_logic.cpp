// Exercise the public SDK layout and both time overloads on a real file.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxinet.h>
#include <cstdio>

static int g_failures = 0;
static void check(bool cond, const char* what) {
    std::printf("%s: %s\n", cond ? "PASS" : "FAIL", what);
    if (!cond) ++g_failures;
}

// Reference conversion (independent of the impl).
static long long ref_convert(const FILETIME& ft) {
    ULARGE_INTEGER u; u.LowPart = ft.dwLowDateTime; u.HighPart = ft.dwHighDateTime;
    return (long long)(u.QuadPart / 10000000ULL) - 11644473600LL;
}

int main() {
    wchar_t dir[MAX_PATH], path[MAX_PATH];
    GetTempPathW(MAX_PATH, dir);
    GetTempFileNameW(dir, L"cff", 0, path);

    // Write a few bytes so the file has real timestamps.
    HANDLE h = CreateFileW(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    check(h != INVALID_HANDLE_VALUE, "temp file created");
    DWORD w = 0; WriteFile(h, "data", 4, &w, nullptr); CloseHandle(h);

    WIN32_FIND_DATAW fd;
    HANDLE hf = FindFirstFileW(path, &fd);
    check(hf != INVALID_HANDLE_VALUE, "FindFirstFileW found the temp file");

    CFileFind ff;
    static_assert(sizeof(ff) == 56 && sizeof(CGopherFileFind) == 72 && sizeof(CFtpFileFind) == 72);
    check(ff.FindFile(path) != FALSE, "exact path opens a search");
    check(!ff.FindNextFile(), "single match has no successor");
    check(ff.GetFileName() == fd.cFileName, "last record remains available");
    check(ff.GetFilePath().CompareNoCase(path) == 0, "full path");
    CString title(fd.cFileName);
    title.Truncate(title.ReverseFind(L'.'));
    check(ff.GetFileTitle() == title, "title excludes the extension");
    check(ff.GetLength() == 4, "length of the current file");
    check(!ff.IsDots() && !ff.IsDirectory(), "file attributes");
    FILETIME ft = {};
    check(ff.GetLastWriteTime(&ft) && !CompareFileTime(&ft, &fd.ftLastWriteTime),
          "raw time agrees with FindFirstFile");
    CTime t;
    check(ff.GetLastWriteTime(t), "GetLastWriteTime returns TRUE for an active find");
    check(t.GetTime() == ref_convert(fd.ftLastWriteTime), "write time matches reference conversion");
    check(t.GetTime() > 1000000000LL, "write time is a plausible post-2001 epoch value");
    check(ff.GetCreationTime(t) && t.GetTime() == ref_convert(fd.ftCreationTime),
          "creation time matches reference conversion");
    check(ff.GetLastAccessTime(t) && t.GetTime() == ref_convert(fd.ftLastAccessTime),
          "access time matches reference conversion");

    ff.Close();
    t = CTime(static_cast<__time64_t>(12345));
    check(!ff.GetLastWriteTime(t), "inactive find returns FALSE");
    check(t.GetTime() == 12345, "inactive find leaves the out value untouched");
    check(ff.FindFile(path) && !ff.FindNextFile() && ff.GetLength() == 4, "reuse after close");
    ff.Close();
    ff.Close();

    FindClose(hf);
    DeleteFileW(path);

    std::printf("RESULT: %s (%d failures)\n", g_failures == 0 ? "ALL PASS" : "FAILED", g_failures);
    return g_failures == 0 ? 0 : 1;
}
