#pragma once
#include "fx.h"
#include "hook.h"
#include <shobjidl.h>
#include <map>
// Logs the calls of the taskbar interface, with names for the windows.
inline std::map<HWND, std::string> names;
inline const char* N(HWND h) { if (!h) return "null"; auto i = names.find(h); if (i != names.end()) return i->second.c_str(); return ::IsWindow(h) ? "?" : "dead"; }
inline bool quiet = false;
#define TL(...) do { if (!quiet) { P("  TB "); P(__VA_ARGS__); } } while (0)
struct TaskList : ITaskbarList4 {
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** p) override { *p = this; return S_OK; }
    ULONG STDMETHODCALLTYPE AddRef() override { return 2; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE HrInit() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE AddTab(HWND h) override { TL("AddTab %s\n", N(h)); return S_OK; }
    HRESULT STDMETHODCALLTYPE DeleteTab(HWND h) override { TL("DeleteTab %s\n", N(h)); return S_OK; }
    HRESULT STDMETHODCALLTYPE ActivateTab(HWND h) override { TL("ActivateTab %s\n", N(h)); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetActiveAlt(HWND h) override { TL("ActiveAlt %s\n", N(h)); return S_OK; }
    HRESULT STDMETHODCALLTYPE MarkFullscreenWindow(HWND h, BOOL b) override { TL("Full %s %d\n", N(h), b); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetProgressValue(HWND, ULONGLONG, ULONGLONG) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetProgressState(HWND, TBPFLAG) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE RegisterTab(HWND t, HWND m) override {
        if (!names.count(t)) names[t] = "tab" + std::to_string(++count);
        wchar_t c[64]{}, x[64]{}; ::GetClassNameW(t, c, 63); ::GetWindowTextW(t, x, 63); CRect r; ::GetWindowRect(t, r);
        TL("RegisterTab %s of %s style %08lx ex %08lx owner %s text '%ls' rect %ld,%ld %dx%d vis %d perm %d\n", N(t), N(m), ::GetWindowLongW(t, GWL_STYLE), ::GetWindowLongW(t, GWL_EXSTYLE), N(::GetWindow(t, GW_OWNER)), x, r.left, r.top, r.Width(), r.Height(), ::IsWindowVisible(t), CWnd::FromHandlePermanent(t) != nullptr); return S_OK; }
    HRESULT STDMETHODCALLTYPE UnregisterTab(HWND t) override { TL("UnregisterTab %s\n", N(t)); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetTabOrder(HWND t, HWND b) override { TL("SetTabOrder %s before %s\n", N(t), N(b)); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetTabActive(HWND t, HWND m, DWORD r) override { TL("SetTabActive %s of %s %lu\n", N(t), N(m), r); return S_OK; }
    HRESULT STDMETHODCALLTYPE ThumbBarAddButtons(HWND, UINT, LPTHUMBBUTTON) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE ThumbBarUpdateButtons(HWND, UINT, LPTHUMBBUTTON) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE ThumbBarSetImageList(HWND, HIMAGELIST) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetOverlayIcon(HWND h, HICON, LPCWSTR) override { TL("Overlay %s\n", N(h)); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetThumbnailTooltip(HWND h, LPCWSTR s) override { TL("Tooltip %s '%ls'\n", N(h), s ? s : L"(null)"); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetThumbnailClip(HWND h, RECT* r) override { if (r) TL("Clip %s %ld,%ld %ldx%ld\n", N(h), r->left, r->top, r->right - r->left, r->bottom - r->top); else TL("Clip %s null\n", N(h)); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetTabProperties(HWND h, STPFLAG f) override { TL("Properties %s %x\n", N(h), f); return S_OK; }
    static inline int count = 0;
};
inline TaskList taskList;
inline HRESULT WINAPI DwmInv(HWND h) { TL("DWM invalidate %s\n", N(h)); return S_OK; }
inline HRESULT WINAPI DwmAttr(HWND h, DWORD a, const void* v, DWORD c) { if (names.count(h)) TL("DWM attribute %s %lu %lu=%d\n", N(h), a, c, *(int*)v); return S_OK; }
inline void LogTaskbar() {
    Hook(L"dwmapi.dll", "DwmInvalidateIconicBitmaps", (void*)DwmInv); Hook(L"dwmapi.dll", "DwmSetWindowAttribute", (void*)DwmAttr);
    theApp.EnableTaskbarInteraction();
    ITaskbarList3* real = theApp.GetITaskbarList3(); P("taskbar %d enabled %d\n", real != nullptr, theApp.IsTaskbarInteractionEnabled());
    if (real) *(void**)real = *(void**)&taskList;    // the methods only use the global names
}
