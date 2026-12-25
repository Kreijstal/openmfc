#include <afxwin.h>
#include <afxext.h>
#include <cstdio>
#include <vector>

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

CWinApp theApp;
struct Out { int x[8]{}, n = 0; };
static int CALLBACK Collect(HDC, HANDLETABLE*, const ENHMETARECORD* r, int, LPARAM t) { auto& o = *(Out*)t; if (o.n < 8) { if (r->iType == EMR_EXTTEXTOUTW) o.x[o.n++] = ((const EMREXTTEXTOUTW*)r)->emrtext.ptlReference.x; else if (r->iType == 108) o.x[o.n++] = (int)r->dParm[0]; } return 1; }
static Out Tab(HDC d, const wchar_t* s, int x, int c, int* st, int o, CSize& z) { CMetaFileDC dc; dc.CreateEnhanced(nullptr,nullptr,nullptr,nullptr); dc.SetAttribDC(d); z = dc.TabbedTextOut(x, 2, s, lstrlenW(s), c, st, o); HENHMETAFILE f = dc.CloseEnhanced(); Out out; EnumEnhMetaFile(nullptr, f, Collect, &out, nullptr); DeleteEnhMetaFile(f); return out; }
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0); if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, L"", 0)) return 1;
    HDC d = CreateCompatibleDC(nullptr); HBITMAP bm = CreateBitmap(300,200,1,1,nullptr); SelectObject(d, bm);
    HGDIOBJ sys = GetCurrentObject(d, OBJ_FONT);
    struct { const wchar_t* n; int h, w; int it; } fonts[] = {{nullptr,0,400,0},{L"Arial",-13,400,0},{L"Arial",-40,400,1},{L"Courier New",-16,400,0},{L"Tahoma",-11,700,0},{L"MS Sans Serif",-11,400,1},{L"Times New Roman",-27,400,0}};
    for (auto& f : fonts) {
        HFONT h = f.n ? CreateFontW(f.h,0,0,0,f.w,f.it,0,0,0,0,0,0,0,f.n) : nullptr; SelectObject(d, h ? (HGDIOBJ)h : sys);
        TEXTMETRICW m{}; GetTextMetricsW(d, &m); SIZE a{}, b{}, x{}; GetTextExtentPoint32W(d, L"a", 1, &a); GetTextExtentPoint32W(d, L"b", 1, &b); GetTextExtentPoint32W(d, L"x", 1, &x); SIZE al{}; GetTextExtentPoint32W(d, L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ", 52, &al);
        DWORD t1 = GetTabbedTextExtentW(d, L"\t", 1, 0, nullptr), t2 = GetTabbedTextExtentW(d, L"a\tb", 3, 0, nullptr);
        printf("font %ls %d ave %d max %d over %d alpha %d a %d b %d x %d tab %d atb %d\n", f.n ? f.n : L"system", f.h, m.tmAveCharWidth, m.tmMaxCharWidth, m.tmOverhang, al.cx, a.cx, b.cx, x.cx, LOWORD(t1), LOWORD(t2));
        int st[] = {300,200,900}; struct { const wchar_t* s; int x, c, o; } c[] = {{L"a\tb\tc",7,0,0},{L"a\tb\tc",0,0,0},{L"a\tb\tc",7,2,0},{L"\t\tb\t",3,0,20},{L"wwwwwwwwwwwwwwwwwwwwwwwwwwww\tb",0,0,0},{L"a\tb\tc",7,3,0}};
        for (auto& k : c) { CSize z; Out o = Tab(d, k.s, k.x, k.c, k.c ? st : nullptr, k.o, z); printf("  x %d n %d org %d:", k.x, k.c, k.o); for (int i = 0; i < o.n; ++i) printf(" %d", o.x[i]); printf(" size %d %d\n", z.cx, z.cy); }
        SelectObject(d, sys); if (h) DeleteObject(h);
    }
    { CMetaFileDC dc; dc.Create(); CRect box(7,7,7,7); int r = dc.GetClipBox(box); printf("no attrib: clip %d box %d %d %d %d pt %d", r, box.left, box.top, box.right, box.bottom, dc.PtVisible(1,1)); printf(" rect %d\n", dc.RectVisible(box)); RECT z{7,7,7,7}; HDC mf = dc.m_hDC; r = ::GetClipBox(mf, &z); printf("  api clip %d %d %d pt %d rect %d\n", r, z.left, z.right, ::PtVisible(mf,1,1), ::RectVisible(mf,&z)); DeleteMetaFile(dc.Close()); }
    { HDC o = CreateCompatibleDC(nullptr); HBITMAP b2 = CreateBitmap(300,200,1,1,nullptr); SelectObject(o, b2); CDC dc; dc.m_hDC = o; dc.m_hAttribDC = d; CRgn g; g.CreateRectRgn(5,5,90,90); CRect box, bx; int r = dc.SelectClipRgn(&g); ::GetClipBox(d, box); ::GetClipBox(o, bx); printf("two: select %d attr %d %d out %d %d\n", r, box.left, box.right, bx.left, bx.right); r = dc.IntersectClipRect(0,0,50,50); ::GetClipBox(d, box); ::GetClipBox(o, bx); printf("  intersect %d attr %d %d out %d %d\n", r, box.left, box.right, bx.left, bx.right); r = dc.OffsetClipRgn(3,4); ::GetClipBox(d, box); ::GetClipBox(o, bx); printf("  offset %d attr %d %d out %d %d\n", r, box.left, box.right, bx.left, bx.right); dc.m_hDC = dc.m_hAttribDC = nullptr; }
    { LOGPALETTE lp{0x300,1}; HPALETTE p = CreatePalette(&lp); HBRUSH b = CreateSolidBrush(5); HDC m = CreateMetaFileW(nullptr); HDC c = CreateCompatibleDC(nullptr); BYTE buf[100]; printf("alive type %d %d %d %d get %d %d\n", GetObjectType(p), GetObjectType(b), GetObjectType(m), GetObjectType(c), GetObjectW(p, 100, buf), GetObjectW(b, 100, buf)); DeleteObject(p); DeleteObject(b); DeleteMetaFile(CloseMetaFile(m)); DeleteDC(c); printf("dead type %d %d %d %d get %d %d dc %d %d delete %d %d\n", GetObjectType(p), GetObjectType(b), GetObjectType(m), GetObjectType(c), GetObjectW(p, 100, buf), GetObjectW(b, 100, buf), GetDeviceCaps(m, TECHNOLOGY), GetDeviceCaps(c, TECHNOLOGY), DeleteObject(p), DeleteObject(b)); }
    return 0;
}
