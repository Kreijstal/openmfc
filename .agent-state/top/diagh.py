# diagh.py TEST.cpp : adds a crash reporter and a line trace to a test (session branch only)
import sys,re
H='''
#include <cstdio>
#include <cstring>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code != 0xc0000005 && code != 0xe06d7363 && code != 0xc0000374 && code != 0xc0000409 && code != 0xc00000fd) return 0;
    void* frames[40]; const int count = ::RtlCaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG exception %lx at %p kind %llx address %llx\\n", code, info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\\\'); std::printf("DIAG   %s+%llx\\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { std::setvbuf(stdout, nullptr, _IONBF, 0); ::AddVectoredExceptionHandler(1, Report); } }; static Install install;
}
'''
p=sys.argv[1]; L=open(p).read().split('\n'); k=max(i for i,l in enumerate(L[:60]) if l.startswith('#include')); L.insert(k+1,H); t='\n'.join(L)
m=re.search(r'#define CHECK\((\w+)\)(.*?[^\\])\n',t,re.S)
if m: t=t[:m.start()]+f'#define CHECK_({m[1]}){m[2]}\n#define CHECK(...) do {{ std::printf("DIAG line %d\\n", __LINE__); CHECK_((__VA_ARGS__)); }} while (0)\n'+t[m.end():]
open(p,'w').write(t)
