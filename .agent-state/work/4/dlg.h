#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxdisp.h>
#include <afxdtctl.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <vector>
#include <string>
#include <functional>
#include <random>
struct App : CWinApp {
    bool quiet = false; int boxes = 0; int answer = IDOK; std::wstring last; UINT lastType = 0, lastHelp = 0;
    int DoMessageBox(LPCTSTR t, UINT type, UINT help) override {
        ++boxes; last = t ? t : L"(null)"; lastType = type; lastHelp = help;
        if (!quiet) printf("  [box '%ls' type %x help %x]\n", t ? t : L"(null)", type, help);
        return answer;
    }
};
extern App theApp;
struct Tpl {                                  // builds DLGTEMPLATE or DLGTEMPLATEEX in memory
    std::vector<WORD> d; bool ex; size_t count;
    void w(WORD v) { d.push_back(v); }
    void dw(DWORD v) { w(LOWORD(v)); w(HIWORD(v)); }
    void s(const wchar_t* t) { for (; *t; ++t) w(*t); w(0); }
    void align() { while (d.size() & 1) w(0); }
    Tpl(DWORD style, int x, int y, int cx, int cy, const wchar_t* title = L"T", const wchar_t* font = nullptr, WORD pt = 0, bool e = false, DWORD exs = 0) : ex(e) {
        if (ex) { w(1); w(0xffff); dw(0); dw(exs); dw(style); count = d.size(); w(0); w(x); w(y); w(cx); w(cy); w(0); w(0); s(title); if (font) { w(pt); w(400); w(0); s(font); } }
        else { dw(style); dw(exs); count = d.size(); w(0); w(x); w(y); w(cx); w(cy); w(0); w(0); s(title); if (font) { w(pt); s(font); } }
    }
    Tpl& item(const wchar_t* cls, const wchar_t* text, DWORD style, int id, int x, int y, int cx, int cy) {
        align(); style |= WS_CHILD | WS_VISIBLE;
        if (ex) { dw(0); dw(0); dw(style); w(x); w(y); w(cx); w(cy); dw(id); s(cls); s(text); w(0); }
        else { dw(style); dw(0); w(x); w(y); w(cx); w(cy); w(id); s(cls); s(text); w(0); }
        ++d[count]; return *this;
    }
    const DLGTEMPLATE* get() const { return reinterpret_cast<const DLGTEMPLATE*>(d.data()); }
    HGLOBAL global() const { HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, d.size() * 2); memcpy(GlobalLock(h), d.data(), d.size() * 2); GlobalUnlock(h); return h; }
};
template<class F> bool Guard(const char* what, F&& f) {
    __try { f(); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { printf("CRASH %s %lx\n", what, GetExceptionCode()); return false; }
}
inline void Start() { setvbuf(stdout, nullptr, _IONBF, 0); AfxWinInit(::GetModuleHandle(nullptr), nullptr, const_cast<LPTSTR>(L""), SW_SHOW); }
inline void Stop() { ::TerminateProcess(::GetCurrentProcess(), 0); }
inline void Pump(int ms = 50) { DWORD end = GetTickCount() + ms; do { MSG m; while (PeekMessage(&m, 0, 0, 0, PM_NOREMOVE)) { if (!AfxGetThread()->PumpMessage()) return; } Sleep(1); } while (GetTickCount() < end); }
