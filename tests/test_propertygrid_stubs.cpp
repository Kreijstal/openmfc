// Exercise the public x64 exports and real child-window notifications.
// Compile with clang-cl or MSVC and run beside the production openmfc.dll.
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <oleauto.h>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <string>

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


namespace {
HMODULE dll;
UINT changed;
int changes;
void* lastChange;
void* gridToRemoveFrom;
bool removed;

#define CHECK_(expr) do { if (!(expr)) { std::printf("FAIL line %d: %s (last error %lu)\n", \
    __LINE__, #expr, ::GetLastError()); return 1; } } while (0)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)

template<class F> F load(const char* symbol) {
    auto entry = ::GetProcAddress(dll, symbol);
    if (!entry) {
        std::printf("Missing export %s\n", symbol);
        std::exit(2);
    }
    return reinterpret_cast<F>(entry);
}

LRESULT CALLBACK ownerProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (msg == changed && w == 42) {
        ++changes;
        lastChange = reinterpret_cast<void*>(l);
        if (gridToRemoveFrom) {
            auto del = load<BOOL(*)(void*, void**, BOOL, BOOL)>(
                "?DeleteProperty@CMFCPropertyGridCtrl@@QEAAHAEAPEAVCMFCPropertyGridProperty@@HH@Z");
            void* prop = lastChange;
            removed = del(gridToRemoveFrom, &prop, TRUE, TRUE) && !prop;
            gridToRemoveFrom = nullptr;
        }
        return 0;
    }
    return ::DefWindowProcW(hwnd, msg, w, l);
}

BOOL CALLBACK findGridTooltip(HWND window, LPARAM output) {
    wchar_t cls[64]{};
    ::GetClassNameW(window, cls, 64);
    if (std::wcscmp(cls, TOOLTIPS_CLASSW) != 0 || !::SendMessageW(window, TTM_GETTOOLCOUNT, 0, 0)) return TRUE;
    *reinterpret_cast<HWND*>(output) = window;
    return FALSE;
}

// CString has one pointer-sized data member in the x64 ABI.
struct GridName {
    void* data;
    explicit GridName(const wchar_t* text) {
        load<void*(*)(void*, const wchar_t*)>(
            "??0?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@QEAA@PEB_W@Z")(this, text);
    }
    ~GridName() {
        load<void(*)(void*)>(
            "??1?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@QEAA@XZ")(this);
    }
};

// The grid takes ownership of all inserted properties.
void* property(VARIANT value, const wchar_t* name) {
    auto alloc = load<void*(*)(size_t)>("??2@YAPEAX_K@Z");
    auto ctor = load<void*(*)(void*, void*, VARIANT*, const wchar_t*, DWORD_PTR,
                               const wchar_t*, const wchar_t*, const wchar_t*)>(
        "??0CMFCPropertyGridProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBVCOleVariant@@PEB_W_K222@Z");
    GridName str(name);
    return ctor(alloc(0x160), &str, &value, nullptr, 0, nullptr, nullptr, nullptr);
}

std::wstring valueOf(void* grid, int index) {
    auto get = load<HRESULT(*)(void*, VARIANT, BSTR*)>("?get_accValue@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z");
    VARIANT child{};
    child.vt = VT_I4;
    child.lVal = index;
    BSTR text = nullptr;
    if (get(grid, child, &text) != S_OK || !text) return {};
    std::wstring result(text);
    ::SysFreeString(text);
    return result;
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    dll = ::LoadLibraryW(L"openmfc.dll");
    CHECK(dll);
    HINSTANCE exe = ::GetModuleHandleW(nullptr);
    CHECK(load<BOOL(*)(HINSTANCE, HINSTANCE, LPWSTR, int)>("?AfxWinInit@@YAHPEAUHINSTANCE__@@0PEA_WH@Z")(
        exe, nullptr, ::GetCommandLineW(), SW_SHOWNORMAL));
    changed = *load<UINT*>("?AFX_WM_PROPERTY_CHANGED@@3IA");
    WNDCLASSW cls{};
    cls.hInstance = exe;
    cls.lpszClassName = L"OpenMfcGridTest";
    cls.lpfnWndProc = ownerProc;
    CHECK(::RegisterClassW(&cls));
    HWND host = ::CreateWindowW(cls.lpszClassName, L"", WS_POPUP | WS_VISIBLE,
                                0, 0, 400, 200, nullptr, nullptr, exe, nullptr);
    CHECK(host);
    auto parent = load<void*(*)(HWND)>("?FromHandle@CWnd@@SAPEAV1@PEAUHWND__@@@Z")(host);
    CHECK(parent);
    alignas(16) unsigned char storage[0x6b8]{};
    auto grid = load<void*(*)(void*)>("??0CMFCPropertyGridCtrl@@QEAA@XZ")(storage);
    auto create = load<BOOL(*)(void*, DWORD, const RECT*, void*, UINT)>(
        "?Create@CMFCPropertyGridCtrl@@UEAAHKAEBUtagRECT@@PEAVCWnd@@I@Z");
    auto add = load<int(*)(void*, void*, int, int)>("?AddProperty@CMFCPropertyGridCtrl@@QEAAHPEAVCMFCPropertyGridProperty@@HH@Z");
    auto edit = load<BOOL(*)(void*, void*, POINT*)>("?EditItem@CMFCPropertyGridCtrl@@UEAAHPEAVCMFCPropertyGridProperty@@PEAUtagPOINT@@@Z");
    auto end = load<BOOL(*)(void*, BOOL)>("?EndEditItem@CMFCPropertyGridCtrl@@UEAAHH@Z");
    auto bar = load<void*(*)(void*, int)>("?GetScrollBarCtrl@CMFCPropertyGridCtrl@@UEBAPEAVCScrollBar@@H@Z");
    auto header = load<void(*)(void*, BOOL, const wchar_t*, const wchar_t*)>(
        "?EnableHeaderCtrl@CMFCPropertyGridCtrl@@QEAAXHPEB_W0@Z");
    auto hit = load<void*(*)(void*, POINT, int*, BOOL)>(
        "?HitTest@CMFCPropertyGridCtrl@@QEBAPEAVCMFCPropertyGridProperty@@VCPoint@@PEAW4ClickArea@2@H@Z");
    CHECK(!bar(grid, SB_VERT));
    RECT client{0, 0, 350, 152};
    CHECK(create(grid, WS_CHILD | WS_VISIBLE, &client, parent, 42));
    HWND hwnd = ::GetDlgItem(host, 42);
    HWND hdr = ::GetDlgItem(hwnd, 1), scroll = ::GetDlgItem(hwnd, 2);
    CHECK(hwnd && hdr && scroll && bar(grid, SB_VERT) && !bar(grid, SB_HORZ));
    header(grid, TRUE, L"Name", L"Setting");
    HDITEMW col{};
    wchar_t text[64]{};
    col.mask = HDI_TEXT;
    col.pszText = text;
    col.cchTextMax = 64;
    CHECK(::SendMessageW(hdr, HDM_GETITEMW, 1, reinterpret_cast<LPARAM>(&col)));
    CHECK(!std::wcscmp(text, L"Setting"));
    header(grid, FALSE, L"", L"");
    CHECK(!::IsWindowVisible(hdr));
    VARIANT number{};
    number.vt = VT_I4;
    number.lVal = 11;
    void* count = property(number, L"Count");
    CHECK(add(grid, count, TRUE, TRUE) == 0);
    HWND tooltip = nullptr;
    ::EnumThreadWindows(::GetCurrentThreadId(), findGridTooltip, reinterpret_cast<LPARAM>(&tooltip));
    CHECK(tooltip && ::SendMessageW(tooltip, TTM_GETTOOLCOUNT, 0, 0) == 2);
    header(grid, TRUE, L"Name", L"Value");
    header(grid, FALSE, L"", L"");
    CHECK(::SendMessageW(tooltip, TTM_GETTOOLCOUNT, 0, 0) == 2);
    int area = -1;
    CHECK(hit(grid, {20, 6}, &area, FALSE) == count && area == 1);
    CHECK(hit(grid, {212, 6}, &area, FALSE) == count && area == 2);
    auto spin = load<void(*)(void*, BOOL, int, int)>("?EnableSpinControl@CMFCPropertyGridProperty@@QEAAXHHH@Z");
    spin(count, TRUE, -4, 99);
    auto colors = load<void(*)(void*, COLORREF, COLORREF, COLORREF, COLORREF, COLORREF, COLORREF, COLORREF)>(
        "?SetCustomColors@CMFCPropertyGridCtrl@@QEAAXKKKKKKK@Z");
    const COLORREF background = RGB(24, 56, 103), foreground = RGB(112, 223, 31);
    colors(grid, background, foreground, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE);
    CHECK(edit(grid, count, nullptr));
    HWND editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    HWND upDown = ::FindWindowExW(hwnd, nullptr, UPDOWN_CLASSW, nullptr);
    CHECK(editor && upDown && reinterpret_cast<HWND>(::SendMessageW(upDown, UDM_GETBUDDY, 0, 0)) == editor);
    HDC dc = ::GetDC(editor);
    HBRUSH brush = reinterpret_cast<HBRUSH>(::SendMessageW(hwnd, WM_CTLCOLOREDIT,
        reinterpret_cast<WPARAM>(dc), reinterpret_cast<LPARAM>(editor)));
    LOGBRUSH infoBrush{};
    CHECK(::GetObjectW(brush, sizeof(infoBrush), &infoBrush) && infoBrush.lbColor == background);
    CHECK(::GetTextColor(dc) == foreground && ::GetBkColor(dc) == background);
    ::ReleaseDC(editor, dc);
    colors(grid, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE);
    ::SetWindowTextW(editor, L"34");
    ::SendMessageW(hwnd, WM_USER + 101, 0, 0);
    CHECK(valueOf(grid, 1) == L"34" && changes == 1 && lastChange == count);
    ::SetWindowTextW(editor, L"52");
    CHECK(end(grid, FALSE));
    CHECK(!::IsWindow(editor) && !::IsWindow(upDown) && valueOf(grid, 1) == L"34");
    ::SendMessageW(hwnd, WM_LBUTTONDOWN, 0, MAKELPARAM(210, 8));
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    CHECK(editor);
    ::SetWindowTextW(editor, L"41");
    ::SendMessageW(editor, WM_KEYDOWN, VK_RETURN, 0);
    CHECK(::IsWindow(editor) && end(grid, TRUE) && !::IsWindow(editor) && valueOf(grid, 1) == L"41" && changes == 2);

    VARIANT flag{};
    flag.vt = VT_BOOL;
    flag.boolVal = VARIANT_FALSE;
    void* boolean = property(flag, L"Enabled");
    CHECK(add(grid, boolean, TRUE, TRUE) == 1);
    load<void(*)(void*, const wchar_t*, const wchar_t*)>("?SetBoolLabels@CMFCPropertyGridCtrl@@QEAAXPEB_W0@Z")(grid, L"Yes", L"No");
    auto options = load<int(*)(void*)>("?GetOptionCount@CMFCPropertyGridProperty@@QEBAHXZ");
    auto hasButton = load<BOOL(*)(void*)>("?HasButton@CMFCPropertyGridProperty@@MEBAHXZ");
    load<void(*)(void*)>("?SetFlags@CMFCPropertyGridProperty@@IEAAXXZ")(boolean);
    CHECK(hasButton(boolean) && !hasButton(count));
    CHECK(edit(grid, boolean, nullptr) && options(boolean) == 2);
    HWND combo = ::FindWindowExW(hwnd, nullptr, L"ComboBox", nullptr);
    CHECK(combo && ::SendMessageW(combo, CB_GETCOUNT, 0, 0) == 2);
    ::SendMessageW(combo, CB_SETCURSEL, 0, 0);
    ::SendMessageW(hwnd, WM_COMMAND, MAKEWPARAM(3, CBN_SELENDOK), reinterpret_cast<LPARAM>(combo));
    CHECK(valueOf(grid, 2) == L"Yes" && lastChange == boolean);
    CHECK(end(grid, TRUE) && !::IsWindow(combo) && options(boolean) == 0);
    CHECK(valueOf(grid, 2) == L"Yes");
    CHECK(edit(grid, boolean, nullptr));
    combo = ::FindWindowExW(hwnd, nullptr, L"ComboBox", nullptr);
    ::SetFocus(combo);
    CHECK(combo && ::GetFocus() == combo);
    ::SetFocus(host);
    CHECK(!::IsWindow(combo) && options(boolean) == 0);

    VARIANT string{};
    string.vt = VT_BSTR;
    string.bstrVal = ::SysAllocString(L"before");
    void* path = property(string, L"Path");
    ::VariantClear(&string);
    CHECK(add(grid, path, TRUE, TRUE) == 2);
    CHECK(edit(grid, path, nullptr));
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    CHECK(editor);
    ::SetWindowTextW(editor, L"changed");
    ::SetFocus(host);
    CHECK(!::IsWindow(editor) && valueOf(grid, 3) == L"changed");

    auto colorCtor = load<void*(*)(void*, void*, const COLORREF*, void*, const wchar_t*, DWORD_PTR)>(
        "??0CMFCPropertyGridColorProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBKPEAVCPalette@@PEB_W_K@Z");
    GridName name(L"Tint");
    COLORREF rgb = RGB(0x12, 0x34, 0x56);
    void* color = colorCtor(load<void*(*)(size_t)>("??2@YAPEAX_K@Z")(0x1b8), &name, &rgb, nullptr, nullptr, 0);
    CHECK(add(grid, color, TRUE, TRUE) == 3 && hasButton(color));
    CHECK(edit(grid, color, nullptr) && valueOf(grid, 4) == L"123456");
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    CHECK(editor && ::GetWindowTextW(editor, text, 64) == 6 && !std::wcscmp(text, L"123456"));
    CHECK(!::SendMessageW(editor, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"nothex")));
    CHECK(::GetWindowTextW(editor, text, 64) == 6 && !std::wcscmp(text, L"123456"));
    ::SetWindowTextW(editor, L"ffa022");
    CHECK(end(grid, TRUE) && valueOf(grid, 4) == L"ffa022" && lastChange == color);
    CHECK(edit(grid, color, nullptr));
    auto openPalette = load<void(*)(void*, POINT)>("?OnClickButton@CMFCPropertyGridColorProperty@@UEAAXVCPoint@@@Z");
    openPalette(color, {-1, -1});
    HWND palette = ::GetFocus();
    CHECK(palette && palette != host && (::GetWindowLongPtrW(palette, GWL_STYLE) & WS_POPUP));
    ::SendMessageW(palette, WM_KEYDOWN, VK_ESCAPE, 0);
    CHECK(!::IsWindow(palette) && end(grid, FALSE));
    load<void(*)(void*, const wchar_t*, COLORREF, BOOL)>(
        "?EnableAutomaticButton@CMFCPropertyGridColorProperty@@QEAAXPEB_WKH@Z")(color, L"Automatic", RGB(8, 9, 10), TRUE);
    CHECK(edit(grid, color, nullptr));
    openPalette(color, {-1, -1});
    palette = ::GetFocus();
    CHECK(palette && palette != host && (::GetWindowLongPtrW(palette, GWL_STYLE) & WS_POPUP));
    ::SendMessageW(palette, WM_KEYDOWN, VK_HOME, 0);
    ::SendMessageW(palette, WM_KEYDOWN, VK_RETURN, 0);
    CHECK(!::IsWindow(palette) && valueOf(grid, 4) == L"Automatic" && end(grid, TRUE));
    CHECK(edit(grid, color, nullptr) && end(grid, TRUE));
    CHECK(valueOf(grid, 4) == L"Automatic");

    void* last = nullptr;
    for (int i = 0; i < 12; ++i) {
        last = property(number, L"Extra");
        CHECK(add(grid, last, TRUE, TRUE) == i + 4);
    }
    ::SendMessageW(hwnd, WM_VSCROLL, SB_LINEDOWN, reinterpret_cast<LPARAM>(scroll));
    CHECK(::GetScrollPos(scroll, SB_CTL) == 1);
    CHECK(hit(grid, {20, 6}, &area, FALSE) == boolean);
    ::SendMessageW(hwnd, WM_VSCROLL, SB_BOTTOM, reinterpret_cast<LPARAM>(scroll));
    SCROLLINFO info{sizeof(info), SIF_ALL};
    CHECK(::GetScrollInfo(scroll, SB_CTL, &info) && info.nPage > 0 && info.nMax == 16);
    CHECK(info.nPos == info.nMax - static_cast<int>(info.nPage) + 1);
    CHECK(edit(grid, count, nullptr) && ::GetScrollPos(scroll, SB_CTL) == info.nPos);
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    CHECK(editor && edit(grid, last, nullptr));
    CHECK(!::IsWindow(editor) && ::GetScrollPos(scroll, SB_CTL) == info.nPos);
    CHECK(end(grid, FALSE));

    GridName groupName(L"Section");
    auto groupCtor = load<void*(*)(void*, void*, DWORD_PTR, BOOL)>(
        "??0CMFCPropertyGridProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@_KH@Z");
    auto group = groupCtor(load<void*(*)(size_t)>("??2@YAPEAX_K@Z")(0x160), &groupName, 0, FALSE);
    auto child = property(number, L"Nested");
    auto sub = load<BOOL(*)(void*, void*)>("?AddSubItem@CMFCPropertyGridProperty@@QEAAHPEAV1@@Z");
    auto total = load<int(*)(void*, BOOL)>("?GetTotalItems@CMFCPropertyGridCtrl@@IEBAHH@Z");
    auto expand = load<void(*)(void*, BOOL)>("?Expand@CMFCPropertyGridProperty@@QEAAXH@Z");
    CHECK(sub(group, child) && add(grid, group, TRUE, TRUE) == 16 && total(grid, FALSE) == 18);
    CHECK(!edit(grid, group, nullptr) && edit(grid, child, nullptr));
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    CHECK(editor);
    expand(group, FALSE);
    CHECK(::IsWindow(editor) && total(grid, FALSE) == 17 && total(grid, TRUE) == 17);
    CHECK(edit(grid, child, nullptr) && total(grid, FALSE) == 17);
    // AFX_WM_PROPERTY_CHANGED is synchronous. The owner may remove the
    // selected property before the original EndEditItem call returns.
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    CHECK(editor && ::SetWindowTextW(editor, L"71"));
    gridToRemoveFrom = grid;
    CHECK(end(grid, TRUE) && removed && !::IsWindow(editor) && total(grid, TRUE) == 17);
    CHECK(edit(grid, count, nullptr));
    load<void(*)(void*)>("??1CMFCPropertyGridCtrl@@UEAA@XZ")(grid);
    CHECK(!::IsWindow(hwnd) && !::IsWindow(hdr) && !::IsWindow(scroll) && !::IsWindow(tooltip));
    ::DestroyWindow(host);
    std::puts("Property grid editing, colors, header and scrolling passed");
    return 0;
}
