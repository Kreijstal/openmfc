// Exercise the production arithmetic and the way events are dispatched with real x64 MSVC calls.
#include "detail/Numeric128.h"
#include <windows.h>
#include <oleauto.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <csetjmp>
#include <cwchar>
namespace {
int failures;
void check(bool value,const char* text) {
    if(!value) {++failures;std::printf("FAIL: %s\n",text);}
}
struct Context {int calls=0;};
Context* expected;
constexpr std::uint64_t a=0x123456789abcdef0ULL,c=0xaaaabbbbccccddddULL,e=0x7777888899990000ULL;
constexpr std::uint64_t answer=0xfedcba9876543210ULL;
std::uint64_t mixed(void* object,std::uint64_t first,double second,std::uint64_t third,double fourth,std::uint64_t fifth) {
    check(object==expected,"the handler receives its object first");
    check(first==a && second==1.25 && third==c && fourth==-6.5 && fifth==e,
          "integer, floating and stack arguments arrive");
    if(object!=expected)return 0;
    ++expected->calls;
    return answer;
}
// The event sinks call a handler by its address and pass the object as the first argument.
void dispatch() {
    Context context;expected=&context;
    VARTYPE types[]={VT_UI8,VT_UI8,VT_R8,VT_UI8,VT_R8,VT_UI8};
    VARIANTARG arguments[6]{};VARIANTARG* pointers[6];
    for(unsigned i=0;i<6;++i) {arguments[i].vt=types[i];pointers[i]=&arguments[i];}
    arguments[0].ullVal=reinterpret_cast<std::uintptr_t>(&context);
    arguments[1].ullVal=a;arguments[2].dblVal=1.25;arguments[3].ullVal=c;
    arguments[4].dblVal=-6.5;arguments[5].ullVal=e;
    VARIANT result{};
    const HRESULT hr=::DispCallFunc(nullptr,reinterpret_cast<ULONG_PTR>(&mixed),CC_STDCALL,VT_UI8,6,types,pointers,&result);
    check(hr==S_OK && result.vt==VT_UI8 && result.ullVal==answer && context.calls==1,
          "DispCallFunc reaches a function by its address and returns its result");
    ::VariantClear(&result);
}
void crt() {
    // The DLL uses the actual CRT. Its removed MinGW shim returned zero from
    // setjmp and trapped in longjmp, so exercise the real nonlocal return.
    std::jmp_buf target;
    const int value=setjmp(target);
    if(value==0)std::longjmp(target,7);
    check(value==7,"the native CRT supplies working setjmp/longjmp");
    char bytes[]="ABCDE";std::memmove(bytes+1,bytes,4);
    check(!std::memcmp(bytes,"AABCD",5) && std::strchr(bytes,'C')==bytes+3,
          "native CRT memory and string routines preserve their standard behavior");
    const wchar_t* wide=L"abac";
    check(std::wcschr(wide,L'a')==wide && std::wcsrchr(wide,L'a')==wide+2,
          "wide CRT searches use the native const overloads");
}
int numeric() {
    char text[2048];
    while(std::fgets(text,sizeof(text),stdin)) {
        openmfc::detail::Numeric128 coefficient;
        for(auto* p=text;*p && *p!='\r' && *p!='\n';++p) {
            if(*p<'0' || *p>'9')return 2;
            coefficient.AppendDigit(static_cast<unsigned>(*p-'0'));
        }
        unsigned char storage[18];std::memset(storage,0xa5,sizeof(storage));
        coefficient.Store(storage+1);
        check(storage[0]==0xa5 && storage[17]==0xa5,"coefficient stores tolerate unaligned DB_NUMERIC fields and preserve guards");
        for(int i=16;i>0;--i)std::printf("%02x",unsigned(storage[i]));
        openmfc::detail::Numeric128 restored(storage+1);
        char decimal[40];unsigned length=0;
        do {decimal[length++]=static_cast<char>('0'+restored.RemoveDigit());}while(!restored.IsZero());
        std::putchar(' ');while(length)std::putchar(decimal[--length]);std::putchar('\n');
    }
    return failures ? 1:0;
}
}
int main(int argc,char** argv) {
    if(argc==2 && !std::strcmp(argv[1],"--numeric"))return numeric();
    dispatch();crt();std::printf("Native runtime helpers: %d failures\n",failures);
    return failures ? 1:0;
}
