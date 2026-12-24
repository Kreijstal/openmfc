// Known colours with names, a reader of metafile records, and bitmaps to compare.
#pragma once
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxglobals.h>
#include <afxdrawmanager.h>
#include <afxmenuimages.h>
#include <afxtaskspane.h>
#include <cstdio>
#include <map>
#include <string>
#include <functional>
#include <vector>
inline std::map<COLORREF, std::string>& Names() { static std::map<COLORREF, std::string> n; return n; }
inline std::string N(COLORREF c) { auto i = Names().find(c); if (i != Names().end()) return i->second; char b[20]; sprintf(b, "#%08lx", c); return b; }
#define GCOLORS(X) X(clrBtnFace) X(clrBtnShadow) X(clrBtnHilite) X(clrBtnText) X(clrWindowFrame) X(clrBtnDkShadow) X(clrBtnLight) X(clrGrayedText) X(clrHilite) X(clrTextHilite) \
 X(clrHotLinkNormalText) X(clrHotLinkHoveredText) X(clrHotLinkVisitedText) X(clrBarWindow) X(clrBarFace) X(clrBarShadow) X(clrBarHilite) X(clrBarDkShadow) X(clrBarLight) X(clrBarText) \
 X(clrWindow) X(clrWindowText) X(clrCaptionText) X(clrMenuText) X(clrActiveCaption) X(clrInactiveCaption) X(clrInactiveCaptionText) X(clrActiveCaptionGradient) X(clrInactiveCaptionGradient) X(clrActiveBorder) X(clrInactiveBorder)
#define GBRUSH(X) X(brBtnFace) X(brHilite) X(brLight) X(brBlack) X(brActiveCaption) X(brInactiveCaption) X(brWindow) X(brBarFace)
#define GPEN(X) X(penHilite) X(penBarFace) X(penBarShadow)
inline void PrepareImages();
inline void KnownColors() {
    AFX_GLOBAL_DATA& g = *GetGlobalData(); int i = 0;
    int idx[31]; COLORREF v[31];
    static const char* sn[31] = {"scroll","desktop","activecaption","inactivecaption","menu","window","windowframe","menutext","windowtext","captiontext","activeborder","inactiveborder","appworkspace","highlight","highlighttext","btnface","btnshadow","graytext","btntext","inactivecaptiontext","btnhighlight","3ddkshadow","3dlight","infotext","infobk","s25","hotlight","gradientactive","gradientinactive","menuhilight","menubar"};
    for (int k = 0; k < 31; ++k) { idx[k] = k; v[k] = RGB(100 + k * 5, 210 - k * 3, 90 + k * 4); Names()[v[k]] = std::string("SYS_") + sn[k]; }
    SetSysColors(31, idx, v); MSG m; while (PeekMessage(&m, 0, 0, 0, PM_REMOVE)) DispatchMessage(&m);
#define X(n) g.n = RGB(200 - i * 5, 60 + i * 6, 130 + i * 3); Names()[g.n] = #n; ++i;
    GCOLORS(X)
#undef X
#define X(n) { COLORREF c = RGB(20 + i * 5, 30 + i * 4, 255 - i * 5); g.n.DeleteObject(); g.n.CreateSolidBrush(c); Names()[c] = #n; ++i; }
    GBRUSH(X)
#undef X
#define X(n) { COLORREF c = RGB(20 + i * 5, 30 + i * 4, 255 - i * 5); g.n.DeleteObject(); g.n.CreatePen(PS_SOLID, 1, c); Names()[c] = #n; ++i; }
    GPEN(X)
#undef X
    DeleteObject(g.hbrBtnHilite); DeleteObject(g.hbrBtnShadow); DeleteObject(g.hbrWindow);
    g.hbrBtnHilite = CreateSolidBrush(RGB(1, 2, 3)); g.hbrBtnShadow = CreateSolidBrush(RGB(4, 5, 6)); g.hbrWindow = CreateSolidBrush(RGB(7, 8, 9));
    Names()[RGB(1,2,3)] = "hbrBtnHilite"; Names()[RGB(4,5,6)] = "hbrBtnShadow"; Names()[RGB(7,8,9)] = "hbrWindow";
    Names()[0] = "black"; Names()[0xffffff] = "white"; Names()[0xffffffff] = "-1"; PrepareImages();
}
inline std::map<unsigned, int>& ImageStates() { static std::map<unsigned, int> m; return m; }
struct RecState { std::map<DWORD, std::string> objects; std::string out; };
static int CALLBACK RecOne(HDC, HANDLETABLE*, const ENHMETARECORD* r, int, LPARAM p) {
    RecState& s = *(RecState*)p; char b[600]; b[0] = 0;
    switch (r->iType) {
    case EMR_HEADER: case EMR_EOF: case EMR_DELETEOBJECT: return 1;
    case EMR_CREATEPEN: { auto q = (EMRCREATEPEN*)r; sprintf(b, "pen(%s%s%s)", N(q->lopn.lopnColor).c_str(), q->lopn.lopnWidth.x > 1 ? " wide" : "", q->lopn.lopnStyle ? " styled" : ""); s.objects[q->ihPen] = b; return 1; }
    case EMR_CREATEBRUSHINDIRECT: { auto q = (EMRCREATEBRUSHINDIRECT*)r; sprintf(b, "brush(%s%s)", N(q->lb.lbColor).c_str(), q->lb.lbStyle ? " styled" : ""); s.objects[q->ihBrush] = b; return 1; }
    case EMR_CREATEMONOBRUSH: s.objects[((EMRCREATEMONOBRUSH*)r)->ihBrush] = "monobrush"; return 1;
    case EMR_CREATEDIBPATTERNBRUSHPT: s.objects[((EMRCREATEMONOBRUSH*)r)->ihBrush] = "dibbrush"; return 1;
    case EMR_EXTCREATEFONTINDIRECTW: { auto q = (EMREXTCREATEFONTINDIRECTW*)r; auto& l = q->elfw.elfLogFont; sprintf(b, "font(%ld %ld%s%s %ls)", l.lfHeight, l.lfWeight, l.lfUnderline ? " u" : "", l.lfEscapement ? " vert" : "", l.lfFaceName); s.objects[q->ihFont] = b; return 1; }
    case EMR_SELECTOBJECT: { DWORD h = ((EMRSELECTOBJECT*)r)->ihObject; sprintf(b, "select %s", (h & 0x80000000) ? ("stock" + std::to_string(h & 0x7fffffff)).c_str() : s.objects[h].c_str()); break; }
    case EMR_MOVETOEX: case EMR_LINETO: { auto q = (EMRLINETO*)r; sprintf(b, "%s %ld,%ld", r->iType == EMR_LINETO ? "line" : "move", q->ptl.x, q->ptl.y); break; }
    case EMR_SETPIXELV: { auto q = (EMRSETPIXELV*)r; sprintf(b, "pixel %ld,%ld %s", q->ptlPixel.x, q->ptlPixel.y, N(q->crColor).c_str()); break; }
    case EMR_SETTEXTCOLOR: case EMR_SETBKCOLOR: sprintf(b, "%s %s", r->iType == EMR_SETBKCOLOR ? "bk" : "text", N(((EMRSETTEXTCOLOR*)r)->crColor).c_str()); break;
    case EMR_SETBKMODE: sprintf(b, "bkmode %ld", r->dParm[0]); break;
    case EMR_RECTANGLE: case EMR_ELLIPSE: { auto q = (EMRRECTANGLE*)r; sprintf(b, "%s %ld,%ld,%ld,%ld", r->iType == EMR_RECTANGLE ? "rectangle" : "ellipse", q->rclBox.left, q->rclBox.top, q->rclBox.right, q->rclBox.bottom); break; }
    case EMR_ROUNDRECT: { auto q = (EMRROUNDRECT*)r; sprintf(b, "roundrect %ld,%ld,%ld,%ld by %ld,%ld", q->rclBox.left, q->rclBox.top, q->rclBox.right, q->rclBox.bottom, q->szlCorner.cx, q->szlCorner.cy); break; }
    case EMR_POLYLINE16: case EMR_POLYGON16: { auto q = (EMRPOLYLINE16*)r; std::string t = r->iType == EMR_POLYLINE16 ? "polyline" : "polygon"; for (DWORD i = 0; i < q->cpts; ++i) t += " " + std::to_string(q->apts[i].x) + "," + std::to_string(q->apts[i].y); s.out += "  " + t + "\n"; return 1; }
    case EMR_BITBLT: { auto q = (EMRBITBLT*)r; if (q->cbBmiSrc) sprintf(b, "bitblt %ld,%ld %ldx%ld rop %lx src", q->xDest, q->yDest, q->cxDest, q->cyDest, q->dwRop); else sprintf(b, "patblt %ld,%ld,%ld,%ld%s", q->xDest, q->yDest, q->xDest + q->cxDest, q->yDest + q->cyDest, q->dwRop == PATCOPY ? "" : (" rop " + std::to_string(q->dwRop)).c_str()); break; }
    case EMR_EXTTEXTOUTW: { auto q = (EMREXTTEXTOUTW*)r; std::string t; const wchar_t* w = (const wchar_t*)((const char*)r + q->emrtext.offString); for (DWORD i = 0; i < q->emrtext.nChars; ++i) t += (char)w[i]; if (!q->emrtext.nChars && (q->emrtext.fOptions & ETO_OPAQUE)) sprintf(b, "solid %ld,%ld,%ld,%ld", q->emrtext.rcl.left, q->emrtext.rcl.top, q->emrtext.rcl.right, q->emrtext.rcl.bottom); else sprintf(b, "textout %ld,%ld '%s' options %lx clip %ld,%ld,%ld,%ld", q->emrtext.ptlReference.x, q->emrtext.ptlReference.y, t.c_str(), q->emrtext.fOptions, q->emrtext.rcl.left, q->emrtext.rcl.top, q->emrtext.rcl.right, q->emrtext.rcl.bottom); break; }
    case 116: { auto q = (EMRTRANSPARENTBLT*)r; unsigned h = 0; const DWORD* bits = (const DWORD*)((const char*)r + q->offBitsSrc); for (DWORD i = 0; i < q->cbBitsSrc / 4; ++i) h = h * 31 + (bits[i] & 0xffffff);
        auto& st = ImageStates(); int state = -1; if (st.count(h)) state = st[h]; if (state < 0) sprintf(b, "transblt %ld,%ld %ldx%ld from %ld,%ld bits %08x", q->xDest, q->yDest, q->cxDest, q->cyDest, q->xSrc, q->ySrc, h); else sprintf(b, "image %d state %d at %ld,%ld", state / 10, state % 10, q->xDest, q->yDest); break; }
    case 114: { auto q = (EMRALPHABLEND*)r; unsigned h = 0; const DWORD* bits = (const DWORD*)((const char*)r + q->offBitsSrc); DWORD nn = q->cbBitsSrc / 4; for (DWORD i = 0; i < nn; ++i) h = h * 31 + bits[i]; auto bi = (const BITMAPINFOHEADER*)((const char*)r + q->offBmiSrc); int w = bi->biWidth; auto px = [&](int x, int y) { DWORD i = y * w + x; if (i >= nn) return std::string("?"); DWORD v = bits[i]; return N(RGB(GetBValue(v), GetGValue(v), GetRValue(v))) + (v >> 24 == 255 ? "" : "/" + std::to_string(v >> 24)); };
        std::string t = "alphablend " + std::to_string(q->xDest) + "," + std::to_string(q->yDest) + " " + std::to_string(q->cxDest) + "x" + std::to_string(q->cyDest) + " center " + px(w / 2, q->cyDest / 2) + " edge " + px(w / 2, 0) + " " + px(w / 2, 1); sprintf(b, " bits %08x", h); s.out += "  " + t + b + "\n"; return 1; }
    case EMR_GDICOMMENT: { auto q = (EMRGDICOMMENT*)r; if (q->cbData < 200 && !memcmp(q->Data, "image", 5)) sprintf(b, "%.*s", (int)q->cbData, (char*)q->Data); else return 1; break; }
    case 95: s.objects[r->dParm[0]] = "focuspen"; return 1;
    case EMR_SETROP2: sprintf(b, "rop2 %ld", r->dParm[0]); break;
    case EMR_SETTEXTALIGN: sprintf(b, "align %ld", r->dParm[0]); break;
    case EMR_INTERSECTCLIPRECT: sprintf(b, "clip %ld,%ld,%ld,%ld", r->dParm[0], r->dParm[1], r->dParm[2], r->dParm[3]); break;
    case EMR_EXTSELECTCLIPRGN: { auto q = (EMREXTSELECTCLIPRGN*)r; if (!q->cbRgnData) sprintf(b, "cliprgn none mode %ld", q->iMode); else { auto d = (RGNDATA*)q->RgnData; sprintf(b, "cliprgn mode %ld rects %ld box %ld,%ld,%ld,%ld", q->iMode, d->rdh.nCount, d->rdh.rcBound.left, d->rdh.rcBound.top, d->rdh.rcBound.right, d->rdh.rcBound.bottom); } break; }
    case EMR_FILLRGN: { auto q = (EMRFILLRGN*)r; auto d = (RGNDATA*)q->RgnData; unsigned h = 0; for (DWORD i = 0; i < d->rdh.nCount * 4; ++i) h = h * 31 + ((DWORD*)d->Buffer)[i]; sprintf(b, "fillrgn %s box %ld,%ld,%ld,%ld rects %ld %x", s.objects[q->ihBrush].c_str(), d->rdh.rcBound.left, d->rdh.rcBound.top, d->rdh.rcBound.right, d->rdh.rcBound.bottom, d->rdh.nCount, h); break; }
    case EMR_SAVEDC: sprintf(b, "savedc"); break;
    case EMR_RESTOREDC: sprintf(b, "restoredc %ld", (long)r->dParm[0]); break;
    default: { sprintf(b, "record%lu:", r->iType); std::string t = b; for (DWORD i = 0; i < (r->nSize - 8) / 4 && i < 10; ++i) t += " " + std::to_string((long)r->dParm[i]); s.out += "  " + t + "\n"; return 1; }
    }
    s.out += std::string("  ") + b + "\n"; return 1;
}
// OpenMFC has no menu bitmaps: its own Draw is replaced by one that notes the call in the metafile.
inline void NoteImage(CDC* d, int id, int x, int y, int state) { char b[99]; int n = sprintf(b, "image %d state %d at %d,%d", id, state, x, y); GdiComment(d->m_hDC, n, (const BYTE*)b); }
inline int Half(int v) { return v < 0 ? -((1 - v) / 2) : (v + 1) / 2; }
inline void __stdcall HookDrawRect(CDC* d, int id, const CRect& r, int state, const CSize& z) { int cx = z.cx ? z.cx : 9, cy = z.cy ? z.cy : 9; NoteImage(d, id, r.left + Half(r.right - r.left - cx), r.top + Half(r.bottom - r.top - cy), state); }
inline void __stdcall HookDrawPoint(CDC* d, int id, const CPoint& p, int state, const CSize&) { NoteImage(d, id, p.x, p.y, state); }
inline CSize __stdcall HookSize() { return CSize(9, 9); }
inline void Patch(HMODULE m, const char* name, void* to) { BYTE* p = (BYTE*)GetProcAddress(m, name); if (!p) { printf("no %s\n", name); return; } DWORD old; VirtualProtect(p, 12, PAGE_EXECUTE_READWRITE, &old); p[0] = 0x48; p[1] = 0xb8; memcpy(p + 2, &to, 8); p[10] = 0xff; p[11] = 0xe0; }
inline void PrepareImages() {
    if (HMODULE m = GetModuleHandleA("openmfc.dll")) {
        Patch(m, "?Draw@CMenuImages@@SAXPEAVCDC@@W4IMAGES_IDS@1@AEBVCRect@@W4IMAGE_STATE@1@AEBVCSize@@@Z", (void*)HookDrawRect);
        Patch(m, "?Draw@CMenuImages@@SAXPEAVCDC@@W4IMAGES_IDS@1@AEBVCPoint@@W4IMAGE_STATE@1@AEBVCSize@@@Z", (void*)HookDrawPoint);
        Patch(m, "?Size@CMenuImages@@SA?AVCSize@@XZ", (void*)HookSize);
        return;
    }
    // Microsoft's DLL recolours the pictures by the button text colour when it loads them.
    AFX_GLOBAL_DATA& g = *GetGlobalData(); const COLORREF text = g.clrBtnText; g.clrBtnText = 0; CMenuImages::CleanUp();
    for (int s = 0; s < 6; ++s) CMenuImages::SetColor((CMenuImages::IMAGE_STATE)s, RGB(10 + s * 40, 3, 5));
    CDC d; d.CreateCompatibleDC(0); for (int s = 0; s < 6; ++s) CMenuImages::Draw(&d, CMenuImages::IdClose, CPoint(0, 0), (CMenuImages::IMAGE_STATE)s);
    g.clrBtnText = text;
}
#include "slots.h"
// Notes every virtual call that goes through the table of the manager.
inline std::string& CallLog() { static std::string s; return s; }
inline void LogSlot(int slot) { CallLog() += std::string(" ") + kSlots[slot]; }
inline void Watch(CMFCVisualManager* m) {
    struct Q : CMFCVisualManager { using CMFCVisualManager::m_pVisManager; }; Q::m_pVisManager = m;
    const int n = _countof(kSlots); void** old = *(void***)m; void** table = new void*[n + 61]; memcpy(table, old - 1, 8 * (n + 61)); ++table;
    BYTE* c = (BYTE*)VirtualAlloc(0, n * 64, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
    for (int i = 0; i < n; ++i, c += 64) { BYTE* p = c; auto put = [&](std::initializer_list<int> v) { for (int b : v) *p++ = (BYTE)b; }; auto ptr = [&](void* v) { memcpy(p, &v, 8); p += 8; };
        put({0x51, 0x52, 0x41, 0x50, 0x41, 0x51, 0x48, 0x83, 0xec, 0x28, 0xb9, i, 0, 0, 0, 0x48, 0xb8}); ptr((void*)LogSlot); put({0xff, 0xd0, 0x48, 0x83, 0xc4, 0x28, 0x41, 0x59, 0x41, 0x58, 0x5a, 0x59, 0x48, 0xb8}); ptr(old[i]); put({0xff, 0xe0}); table[i] = c; }
    *(void***)m = table;
}
using DrawFn = std::function<void(CDC*)>;
__declspec(noinline) inline void Call(const DrawFn& f, CDC* d) { f(d); }
__declspec(noinline) inline bool Safe(const DrawFn& f, CDC* d) { __try { Call(f, d); return true; } __except (1) { return false; } }
inline std::string Records(const DrawFn& f) {
    CDC d; HDC h = CreateEnhMetaFile(0, 0, 0, 0); d.Attach(h); HGDIOBJ of = SelectObject(h, GetGlobalData()->fontRegular.m_hObject); bool ok = Safe(f, &d); if (of) SelectObject(h, of); HENHMETAFILE m = CloseEnhMetaFile(d.Detach()); RecState s; EnumEnhMetaFile(0, m, (ENHMFENUMPROC)RecOne, &s, 0); DeleteEnhMetaFile(m); if (!ok) s.out += "  CRASH\n"; return s.out;
}
inline void LearnImages() {
    PrepareImages(); if (GetModuleHandleA("openmfc.dll")) return;
    for (int id = 0; id < 36; ++id) for (int st = 0; st < 6; ++st) { std::string r = Records([&](CDC* d) { CMenuImages::Draw(d, (CMenuImages::IMAGES_IDS)id, CPoint(0, 0), (CMenuImages::IMAGE_STATE)st); }); size_t i = r.find("bits "); if (i != r.npos) { unsigned h = strtoul(r.c_str() + i + 5, 0, 16); if (ImageStates().count(h)) printf("same image %d %d %d\n", id, st, ImageStates()[h]); else ImageStates()[h] = id * 10 + st; } }
}
struct Canvas {
    CDC dc; CBitmap bmp; DWORD* bits; CBitmap* old; int cx, cy;
    Canvas(int w = 90, int h = 70) : cx(w), cy(h) { BITMAPINFO bi = {}; bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth = w; bi.bmiHeader.biHeight = -h; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; dc.CreateCompatibleDC(0); bmp.Attach(CreateDIBSection(0, &bi, 0, (void**)&bits, 0, 0)); old = dc.SelectObject(&bmp); for (int i = 0; i < w * h; ++i) bits[i] = 0x405060 + (i % w) * 0x10001 + (i / w) * 0x100; }
    ~Canvas() { dc.SelectObject(old); }
    unsigned Hash() { GdiFlush(); unsigned h = 17; for (int i = 0; i < cx * cy; ++i) h = h * 16777619u ^ (bits[i] & 0xffffff); return h; }
};
inline unsigned Pixels(const DrawFn& f) { Canvas p; HGDIOBJ of = SelectObject(p.dc.m_hDC, GetGlobalData()->fontRegular.m_hObject); Safe(f, &p.dc); if (of) SelectObject(p.dc.m_hDC, of); return p.Hash(); }
inline void Show(const char* name, const DrawFn& f) { printf("%s ", name); CallLog().clear(); std::string r = Records(f); if (!CallLog().empty()) r = "  calls" + CallLog() + "\n" + r; printf("[%08x]\n%s", r.find("image ") == r.npos ? Pixels(f) : 0, r.c_str()); }
inline unsigned HashText(const std::string& s) { unsigned h = 5; for (char c : s) h = h * 33 + (unsigned char)c; return h; }
struct M : CMFCVisualManager { M() : CMFCVisualManager(TRUE) {} 
 using CMFCVisualManager::m_bMenuFlatLook; using CMFCVisualManager::m_bShadowHighlightedImage; using CMFCVisualManager::m_bEmbossDisabledImage; using CMFCVisualManager::m_bFadeInactiveImage; using CMFCVisualManager::m_bEnableToolbarButtonFill;
 using CMFCVisualManager::m_bActiveCaptions; using CMFCVisualManager::m_bAlwaysFillTab; using CMFCVisualManager::m_b3DTabWideBorder; using CMFCVisualManager::m_clrMenuShadowBase; using CMFCVisualManager::m_pVisManager; using CMFCVisualManager::m_pRTIDefault; using CMFCVisualManager::CreateVisualManager; };
struct Fr : CFrameWndEx {};
struct TheApp : CWinAppEx { using CWinAppEx::SetRegistryKey; };
extern TheApp app;
#define START setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); AfxOleInit(); app.SetRegistryKey(L"OpenMFC look probe"); LearnImages();
#define RC(r) (int)(r).left,(int)(r).top,(int)(r).right,(int)(r).bottom
#define DONE TerminateProcess(GetCurrentProcess(), 0); return 0;
#define S(n, call) Show(n, [&](CDC* d){ call; })
#define B(i,n) ((i)>>(n)&1)
#define FMT(...) (sprintf(n, __VA_ARGS__), n)
