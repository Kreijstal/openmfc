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

static LONG WINAPI Report(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode == 0x406d1388 || e->ExceptionRecord->ExceptionCode == 0x40010006) return EXCEPTION_CONTINUE_SEARCH;
    printf("@exception %lx at %p address %p\n", e->ExceptionRecord->ExceptionCode, e->ExceptionRecord->ExceptionAddress, (void*)e->ExceptionRecord->ExceptionInformation[1]);
    void* frames[40]; const int n = CaptureStackBackTrace(0, 40, frames, nullptr);
    for (int i = 0; i < n; ++i) { HMODULE m = nullptr; wchar_t name[MAX_PATH]{}; GetModuleHandleExW(6, (LPCWSTR)frames[i], &m); GetModuleFileNameW(m, name, MAX_PATH); printf("@  %ls+%llx\n", wcsrchr(name, 92) ? wcsrchr(name, 92) + 1 : name, (unsigned long long)((BYTE*)frames[i] - (BYTE*)m)); }
    return EXCEPTION_CONTINUE_SEARCH;
}
static int reporting = (setvbuf(stdout, nullptr, _IONBF, 0), AddVectoredExceptionHandler(1, Report), 1);
namespace {
HMODULE dll;
UINT changed;
int changes;
void* lastChange;
void* gridToRemoveFrom;
bool removed;

#define CHECK(expr) do { if (!(expr)) { std::printf("FAIL line %d: %s (last error %lu)\n", \
    __LINE__, #expr, ::GetLastError()); return 1; } } while (0)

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
    printf("@95 ");
    CHECK(dll);
    HINSTANCE exe = ::GetModuleHandleW(nullptr);
    printf("@97 ");
    CHECK(load<BOOL(*)(HINSTANCE, HINSTANCE, LPWSTR, int)>("?AfxWinInit@@YAHPEAUHINSTANCE__@@0PEA_WH@Z")(
        exe, nullptr, ::GetCommandLineW(), SW_SHOWNORMAL));
    changed = *load<UINT*>("?AFX_WM_PROPERTY_CHANGED@@3IA");
    WNDCLASSW cls{};
    cls.hInstance = exe;
    cls.lpszClassName = L"OpenMfcGridTest";
    cls.lpfnWndProc = ownerProc;
    printf("@104 ");
    CHECK(::RegisterClassW(&cls));
    HWND host = ::CreateWindowW(cls.lpszClassName, L"", WS_POPUP | WS_VISIBLE,
                                0, 0, 400, 200, nullptr, nullptr, exe, nullptr);
    printf("@107 ");
    CHECK(host);
    auto parent = load<void*(*)(HWND)>("?FromHandle@CWnd@@SAPEAV1@PEAUHWND__@@@Z")(host);
    printf("@109 ");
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
    printf("@122 ");
    CHECK(!bar(grid, SB_VERT));
    RECT client{0, 0, 350, 152};
    printf("@124 ");
    CHECK(create(grid, WS_CHILD | WS_VISIBLE, &client, parent, 42));
    HWND hwnd = ::GetDlgItem(host, 42);
    HWND hdr = ::GetDlgItem(hwnd, 1), scroll = ::GetDlgItem(hwnd, 2);
    printf("@127 ");
    CHECK(hwnd && hdr && scroll && bar(grid, SB_VERT) && !bar(grid, SB_HORZ));
    header(grid, TRUE, L"Name", L"Setting");
    HDITEMW col{};
    wchar_t text[64]{};
    col.mask = HDI_TEXT;
    col.pszText = text;
    col.cchTextMax = 64;
    printf("@134 ");
    CHECK(::SendMessageW(hdr, HDM_GETITEMW, 1, reinterpret_cast<LPARAM>(&col)));
    printf("@135 ");
    CHECK(!std::wcscmp(text, L"Setting"));
    header(grid, FALSE, L"", L"");
    printf("@137 ");
    CHECK(!::IsWindowVisible(hdr));
    VARIANT number{};
    number.vt = VT_I4;
    number.lVal = 11;
    void* count = property(number, L"Count");
    printf("@142 ");
    CHECK(add(grid, count, TRUE, TRUE) == 0);
    HWND tooltip = nullptr;
    printf("@144 ");
    ::EnumThreadWindows(::GetCurrentThreadId(), findGridTooltip, reinterpret_cast<LPARAM>(&tooltip));
    printf("@145 ");
    CHECK(tooltip && ::SendMessageW(tooltip, TTM_GETTOOLCOUNT, 0, 0) == 3);
    header(grid, TRUE, L"Name", L"Value");
    header(grid, FALSE, L"", L"");
    printf("@148 ");
    CHECK(::SendMessageW(tooltip, TTM_GETTOOLCOUNT, 0, 0) == 3);
    int area = -1;
    printf("@150 ");
    CHECK(hit(grid, {20, 6}, &area, FALSE) == count && area == 1);
    printf("@151 ");
    CHECK(hit(grid, {212, 6}, &area, FALSE) == count && area == 2);
    auto spin = load<void(*)(void*, BOOL, int, int)>("?EnableSpinControl@CMFCPropertyGridProperty@@QEAAXHHH@Z");
    spin(count, TRUE, -4, 99);
    auto colors = load<void(*)(void*, COLORREF, COLORREF, COLORREF, COLORREF, COLORREF, COLORREF, COLORREF)>(
        "?SetCustomColors@CMFCPropertyGridCtrl@@QEAAXKKKKKKK@Z");
    const COLORREF background = RGB(24, 56, 103), foreground = RGB(112, 223, 31);
    colors(grid, background, foreground, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE);
    printf("@158 ");
    CHECK(edit(grid, count, nullptr));
    HWND editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    HWND upDown = ::FindWindowExW(hwnd, nullptr, UPDOWN_CLASSW, nullptr);
    printf("@161 ");
    CHECK(editor && upDown && reinterpret_cast<HWND>(::SendMessageW(upDown, UDM_GETBUDDY, 0, 0)) == editor);
    HDC dc = ::GetDC(editor);
    HBRUSH brush = reinterpret_cast<HBRUSH>(::SendMessageW(hwnd, WM_CTLCOLOREDIT,
        reinterpret_cast<WPARAM>(dc), reinterpret_cast<LPARAM>(editor)));
    LOGBRUSH infoBrush{};
    printf("@166 ");
    CHECK(::GetObjectW(brush, sizeof(infoBrush), &infoBrush) && infoBrush.lbColor == background);
    printf("@167 ");
    CHECK(::GetTextColor(dc) == foreground && ::GetBkColor(dc) == background);
    printf("@168 ");
    ::ReleaseDC(editor, dc);
    colors(grid, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE);
    printf("@170 ");
    ::SetWindowTextW(editor, L"34");
    printf("@171 ");
    ::SendMessageW(hwnd, WM_USER + 101, 0, 0);
    printf("@172 ");
    CHECK(valueOf(grid, 1) == L"34" && changes == 1 && lastChange == count);
    printf("@173 ");
    ::SetWindowTextW(editor, L"52");
    printf("@174 ");
    CHECK(end(grid, FALSE));
    printf("@175 ");
    CHECK(!::IsWindow(editor) && !::IsWindow(upDown) && valueOf(grid, 1) == L"34");
    printf("@176 ");
    ::SendMessageW(hwnd, WM_LBUTTONDOWN, 0, MAKELPARAM(210, 8));
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    printf("@178 ");
    CHECK(editor);
    printf("@179 ");
    ::SetWindowTextW(editor, L"41");
    printf("@180 ");
    ::SendMessageW(editor, WM_KEYDOWN, VK_RETURN, 0);
    printf("@181 ");
    CHECK(!::IsWindow(editor) && valueOf(grid, 1) == L"41" && changes == 2);

    VARIANT flag{};
    flag.vt = VT_BOOL;
    flag.boolVal = VARIANT_FALSE;
    void* boolean = property(flag, L"Enabled");
    printf("@187 ");
    CHECK(add(grid, boolean, TRUE, TRUE) == 1);
    load<void(*)(void*, const wchar_t*, const wchar_t*)>("?SetBoolLabels@CMFCPropertyGridCtrl@@QEAAXPEB_W0@Z")(grid, L"Yes", L"No");
    auto options = load<int(*)(void*)>("?GetOptionCount@CMFCPropertyGridProperty@@QEBAHXZ");
    auto hasButton = load<BOOL(*)(void*)>("?HasButton@CMFCPropertyGridProperty@@MEBAHXZ");
    load<void(*)(void*)>("?SetFlags@CMFCPropertyGridProperty@@IEAAXXZ")(boolean);
    printf("@192 ");
    CHECK(hasButton(boolean) && !hasButton(count));
    printf("@193 ");
    CHECK(edit(grid, boolean, nullptr) && options(boolean) == 2);
    HWND combo = ::FindWindowExW(hwnd, nullptr, L"ComboBox", nullptr);
    printf("@195 ");
    CHECK(combo && ::SendMessageW(combo, CB_GETCOUNT, 0, 0) == 2);
    printf("@196 ");
    ::SendMessageW(combo, CB_SETCURSEL, 0, 0);
    printf("@197 ");
    ::SendMessageW(hwnd, WM_COMMAND, MAKEWPARAM(3, CBN_SELENDOK), reinterpret_cast<LPARAM>(combo));
    printf("@198 ");
    CHECK(valueOf(grid, 2) == L"Yes" && lastChange == boolean);
    printf("@199 ");
    CHECK(end(grid, TRUE) && !::IsWindow(combo) && options(boolean) == 0);
    printf("@200 ");
    CHECK(valueOf(grid, 2) == L"Yes");
    printf("@201 ");
    CHECK(edit(grid, boolean, nullptr));
    combo = ::FindWindowExW(hwnd, nullptr, L"ComboBox", nullptr);
    printf("@203 ");
    ::SetFocus(combo);
    printf("@204 ");
    CHECK(combo && ::GetFocus() == combo);
    printf("@205 ");
    ::SetFocus(host);
    printf("@206 ");
    CHECK(!::IsWindow(combo) && options(boolean) == 0);

    VARIANT string{};
    string.vt = VT_BSTR;
    string.bstrVal = ::SysAllocString(L"before");
    void* path = property(string, L"Path");
    printf("@212 ");
    ::VariantClear(&string);
    printf("@213 ");
    CHECK(add(grid, path, TRUE, TRUE) == 2 && valueOf(grid, 3) == L"before");
    printf("@214 ");
    CHECK(edit(grid, path, nullptr));
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    printf("@216 ");
    CHECK(editor);
    printf("@217 ");
    ::SetWindowTextW(editor, L"changed");
    printf("@218 ");
    ::SetFocus(host);
    printf("@219 ");
    CHECK(!::IsWindow(editor) && valueOf(grid, 3) == L"changed");

    auto colorCtor = load<void*(*)(void*, void*, const COLORREF*, void*, const wchar_t*, DWORD_PTR)>(
        "??0CMFCPropertyGridColorProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBKPEAVCPalette@@PEB_W_K@Z");
    GridName name(L"Tint");
    COLORREF rgb = RGB(0x12, 0x34, 0x56);
    void* color = colorCtor(load<void*(*)(size_t)>("??2@YAPEAX_K@Z")(0x1b8), &name, &rgb, nullptr, nullptr, 0);
    printf("@226 ");
    CHECK(add(grid, color, TRUE, TRUE) == 3 && hasButton(color));
    printf("@227 ");
    CHECK(edit(grid, color, nullptr) && valueOf(grid, 4) == L"123456");
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    printf("@229 ");
    CHECK(editor && ::GetWindowTextW(editor, text, 64) == 6 && !std::wcscmp(text, L"123456"));
    printf("@230 ");
    CHECK(!::SendMessageW(editor, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L"nothex")));
    printf("@231 ");
    CHECK(::GetWindowTextW(editor, text, 64) == 6 && !std::wcscmp(text, L"123456"));
    printf("@232 ");
    ::SetWindowTextW(editor, L"ffa022");
    printf("@233 ");
    CHECK(end(grid, TRUE) && valueOf(grid, 4) == L"ffa022" && lastChange == color);
    printf("@234 ");
    CHECK(edit(grid, color, nullptr));
    auto openPalette = load<void(*)(void*, POINT)>("?OnClickButton@CMFCPropertyGridColorProperty@@UEAAXVCPoint@@@Z");
    openPalette(color, {-1, -1});
    HWND palette = ::GetFocus();
    printf("@238 ");
    CHECK(palette && palette != host && (::GetWindowLongPtrW(palette, GWL_STYLE) & WS_POPUP));
    printf("@239 ");
    ::SendMessageW(palette, WM_KEYDOWN, VK_ESCAPE, 0);
    printf("@240 ");
    CHECK(!::IsWindow(palette) && end(grid, FALSE));
    load<void(*)(void*, const wchar_t*, COLORREF, BOOL)>(
        "?EnableAutomaticButton@CMFCPropertyGridColorProperty@@QEAAXPEB_WKH@Z")(color, L"Automatic", RGB(8, 9, 10), TRUE);
    printf("@243 ");
    CHECK(edit(grid, color, nullptr));
    openPalette(color, {-1, -1});
    palette = ::GetFocus();
    printf("@246 ");
    CHECK(palette && palette != host && (::GetWindowLongPtrW(palette, GWL_STYLE) & WS_POPUP));
    printf("@247 ");
    ::SendMessageW(palette, WM_KEYDOWN, VK_HOME, 0);
    printf("@248 ");
    ::SendMessageW(palette, WM_KEYDOWN, VK_RETURN, 0);
    printf("@249 ");
    CHECK(!::IsWindow(palette) && valueOf(grid, 4) == L"Automatic" && end(grid, TRUE));
    printf("@250 ");
    CHECK(edit(grid, color, nullptr) && end(grid, TRUE));
    printf("@251 ");
    CHECK(valueOf(grid, 4) == L"Automatic");

    void* last = nullptr;
    for (int i = 0; i < 12; ++i) {
        last = property(number, L"Extra");
        CHECK(add(grid, last, TRUE, TRUE) == i + 4);
    }
    printf("@258 ");
    ::SendMessageW(hwnd, WM_VSCROLL, SB_LINEDOWN, reinterpret_cast<LPARAM>(scroll));
    printf("@259 ");
    CHECK(::GetScrollPos(scroll, SB_CTL) == 1);
    printf("@260 ");
    CHECK(hit(grid, {20, 6}, &area, FALSE) == boolean);
    printf("@261 ");
    ::SendMessageW(hwnd, WM_VSCROLL, SB_BOTTOM, reinterpret_cast<LPARAM>(scroll));
    SCROLLINFO info{sizeof(info), SIF_ALL};
    printf("@263 ");
    CHECK(::GetScrollInfo(scroll, SB_CTL, &info) && info.nPage > 0 && info.nMax == 16);
    printf("@264 ");
    CHECK(info.nPos == info.nMax - static_cast<int>(info.nPage) + 1);
    printf("@265 ");
    CHECK(edit(grid, count, nullptr) && ::GetScrollPos(scroll, SB_CTL) == 0);
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    printf("@267 ");
    CHECK(editor && edit(grid, last, nullptr));
    printf("@268 ");
    CHECK(!::IsWindow(editor) && ::GetScrollPos(scroll, SB_CTL) == info.nPos);
    printf("@269 ");
    CHECK(end(grid, FALSE));

    GridName groupName(L"Section");
    auto groupCtor = load<void*(*)(void*, void*, DWORD_PTR, BOOL)>(
        "??0CMFCPropertyGridProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@_KH@Z");
    auto group = groupCtor(load<void*(*)(size_t)>("??2@YAPEAX_K@Z")(0x160), &groupName, 0, FALSE);
    auto child = property(number, L"Nested");
    auto sub = load<BOOL(*)(void*, void*)>("?AddSubItem@CMFCPropertyGridProperty@@QEAAHPEAV1@@Z");
    auto total = load<int(*)(void*, BOOL)>("?GetTotalItems@CMFCPropertyGridCtrl@@IEBAHH@Z");
    auto expand = load<void(*)(void*, BOOL)>("?Expand@CMFCPropertyGridProperty@@QEAAXH@Z");
    printf("@279 ");
    CHECK(sub(group, child) && add(grid, group, TRUE, TRUE) == 16 && total(grid, FALSE) == 18);
    printf("@280 ");
    CHECK(!edit(grid, group, nullptr) && edit(grid, child, nullptr));
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    printf("@282 ");
    CHECK(editor);
    expand(group, FALSE);
    printf("@284 ");
    CHECK(!::IsWindow(editor) && total(grid, FALSE) == 17 && total(grid, TRUE) == 18);
    printf("@285 ");
    CHECK(edit(grid, child, nullptr) && total(grid, FALSE) == 18);
    // AFX_WM_PROPERTY_CHANGED is synchronous. The owner may remove the
    // selected property before the original EndEditItem call returns.
    editor = ::FindWindowExW(hwnd, nullptr, L"Edit", nullptr);
    printf("@289 ");
    CHECK(editor && ::SetWindowTextW(editor, L"71"));
    gridToRemoveFrom = grid;
    printf("@291 ");
    CHECK(end(grid, TRUE) && removed && !::IsWindow(editor) && total(grid, TRUE) == 17);
    printf("@292 ");
    CHECK(edit(grid, count, nullptr));
    load<void(*)(void*)>("??1CMFCPropertyGridCtrl@@UEAA@XZ")(grid);
    printf("@294 ");
    CHECK(!::IsWindow(hwnd) && !::IsWindow(hdr) && !::IsWindow(scroll) && !::IsWindow(tooltip));
    printf("@295 ");
    ::DestroyWindow(host);
    std::puts("Property grid editing, colors, header and scrolling passed");
    return 0;
}
