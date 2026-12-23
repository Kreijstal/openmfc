#include <windows.h>
#include <cstdio>
// prints the module offsets of the stack of access violations
static LONG CALLBACK Report(EXCEPTION_POINTERS* e) { DWORD c = e->ExceptionRecord->ExceptionCode; if (c != 0xc0000005 && c != 0xc00000fd && c != 0xc0000374) return 0; void* f[30]; int n = RtlCaptureStackBackTrace(0, 30, f, 0); printf("CRASH %lx address %llx\n", c, (unsigned long long)e->ExceptionRecord->ExceptionInformation[1]); for (int i = 0; i < n; ++i) { HMODULE m = 0; char s[260] = ""; GetModuleHandleExA(6, (LPCSTR)f[i], &m); GetModuleFileNameA(m, s, 260); const char* b = strrchr(s, '\\'); printf("  %s+%llx\n", b ? b + 1 : s, (unsigned long long)((char*)f[i] - (char*)m)); } fflush(stdout); return 0; }
struct In { In() { AddVectoredExceptionHandler(1, Report); } } static in_;
