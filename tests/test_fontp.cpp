#include <afxwin.h>
#include <afxctl.h>
#include <cstdio>

#include <cstdio>
#include <cstring>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code != 0xc0000005 && code != 0xe06d7363 && code != 0xc0000374 && code != 0xc0000409 && code != 0xc00000fd) return 0;
    void* frames[40]; const int count = ::RtlCaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG exception %lx at %p kind %llx address %llx\n", code, info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { std::setvbuf(stdout, nullptr, _IONBF, 0); ::AddVectoredExceptionHandler(1, Report); } }; static Install install;
}

#define CHECK_(x) (void)0
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)
namespace { CWinApp app; }
static void Show(const char*n,IFont*f){ BSTR s=0; CY c{}; BOOL b=9,i=9; SHORT w=0,cs=0; HRESULT h=f->get_Name(&s); HRESULT hi=f->get_Italic(&i); f->get_Size(&c); f->get_Bold(&b); f->get_Weight(&w); f->get_Charset(&cs); std::printf("%s: %08lx '%ls' size %lld bold %d weight %d italic %d (%08lx) charset %d\n",n,h,s?s:L"",(long long)c.int64,b,w,i,hi,cs); }
int main(){ std::setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(::GetModuleHandle(nullptr),nullptr,::GetCommandLine(),0); AfxOleInit(); ::OleInitialize(nullptr);
 for(int it=0;it<2;++it)for(int kind=0;kind<3;++kind){ FONTDESC d={sizeof(d),const_cast<LPOLESTR>(L"Arial")}; d.cySize.int64=100000; d.sWeight=kind?FW_NORMAL:FW_BOLD; d.sCharset=kind==2?DEFAULT_CHARSET:0; d.fItalic=it; std::printf("kind %d italic %d\n",kind,it); IFont*f=nullptr; ::OleCreateFontIndirect(&d,IID_IFont,(void**)&f); Show(" created",f);
  IPersistStream*p=nullptr; f->QueryInterface(IID_IPersistStream,(void**)&p); IStream*s=nullptr; ::CreateStreamOnHGlobal(nullptr,TRUE,&s); std::printf(" save %08lx",p->Save(s,TRUE)); ULARGE_INTEGER n; LARGE_INTEGER z{}; s->Seek(z,STREAM_SEEK_CUR,&n); std::printf(" bytes %d:",(int)n.QuadPart); s->Seek(z,0,nullptr); BYTE b[64]; ULONG g=0; s->Read(b,64,&g); for(ULONG k=0;k<g;++k)std::printf(" %02x",b[k]); std::puts(""); s->Seek(z,0,nullptr);
  FONTDESC e={sizeof(e),const_cast<LPOLESTR>(L"Helv")}; e.cySize.int64=120000; e.sWeight=400; IFont*l=nullptr; ::OleCreateFontIndirect(&e,IID_IFont,(void**)&l); IPersistStream*q=nullptr; l->QueryInterface(IID_IPersistStream,(void**)&q); std::printf(" load %08lx\n",q->Load(s)); Show(" loaded",l); }
 std::puts("font probe passed"); ::TerminateProcess(::GetCurrentProcess(),0); }
