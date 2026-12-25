#include <afxwin.h>
#include <cstdio>
static LONG CALLBACK CrashLog(EXCEPTION_POINTERS* e) { DWORD c = e->ExceptionRecord->ExceptionCode; if (c == 0xC0000005 || c == 0xC0000409 || c == 0xC0000374) { std::printf("CRASH %lx at %p\n", c, e->ExceptionRecord->ExceptionAddress); } return EXCEPTION_CONTINUE_SEARCH; }
static void* crashLog = ::AddVectoredExceptionHandler(1, CrashLog);
