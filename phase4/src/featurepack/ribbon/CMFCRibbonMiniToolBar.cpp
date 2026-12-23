// Floating ribbon commands. The popup owns an embedded panel menu bar, whose
// compact buttons are independent copies of the original ribbon commands.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonCategoryLayout.h"
#include "detail/RibbonPanelPopup.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;
extern "C" void* impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonMiniToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__OnCreate_CMFCPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z(void*, CREATESTRUCTW*);
extern "C" void MS_ABI impl__OnTimer_CMFCPopupMenu__IEAAX_K_Z(void*, UINT_PTR);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
    const CMFCRibbonBar*, UINT, int, int);
extern "C" void MS_ABI impl__AddButtons_CMFCRibbonPanelMenuBar__IEAAXPEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
    void*, CMFCRibbonBar*, const void*, int);
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(const void*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonPanel*);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(CMFCRibbonButton*);
extern "C" void MS_ABI impl__OnTimer_CMFCRibbonMiniToolBar__IEAAX_K_Z(void*, UINT_PTR);
extern "C" int MS_ABI impl__UpdateTransparency_CMFCRibbonMiniToolBar__IEAAHXZ(void*);

namespace {
constexpr UINT_PTR fadeTimer = 0xec06;
constexpr wchar_t windowClass[] = L"OpenMFC.RibbonMiniToolBar";
auto& current = impl__m_pCurrent_CMFCRibbonMiniToolBar__1PEAV1_EA;

struct MiniToolBar final : rs::PanelPopup {
    BOOL contextMenu = FALSE;
    BYTE alpha = 0;
    BOOL hovered = FALSE;
    BOOL dropped = FALSE;

    MiniToolBar() : PanelPopup(impl___0CMFCRibbonPanelMenuBar__IEAA_XZ) {
        if (auto* previous = static_cast<MiniToolBar*>(current)) {
            current = nullptr;
            if (HWND hwnd = previous->GetSafeHwnd()) ::PostMessageW(hwnd, WM_CLOSE, 0, 0);
        }
        // CMFCRibbonPanelMenuBar::m_bIsFloaty
        const BOOL active = TRUE;
        std::memcpy(bar + 0x1438, &active, sizeof(active));
        openmfc::detail::tables::InstallOnReturn(this, openmfc::detail::tables::of::CMFCRibbonMiniToolBar);
    }
    ~MiniToolBar() override {
        if (auto hwnd = GetSafeHwnd()) ::DestroyWindow(hwnd);
        if (current == this) current = nullptr;
    }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonMiniToolBar__SAPEAUCRuntimeClass__XZ();
    }
    CSize Layout(CDC& dc) {
        auto* panel = Panel();
        std::vector<CSize> sizes;
        int height = 0;
        for (int i = 0; i < panel->GetCount(); ++i) {
            auto* item = panel->GetElement(i);
            const auto size = rs::MeasureElement(item, &dc);
            height = std::max(height, static_cast<int>(size.cy));
            sizes.push_back(size);
        }
        int x = 3;
        for (int i = 0; i < panel->GetCount(); ++i) {
            auto* item = panel->GetElement(i);
            rs::PlaceElement(item, &dc, RECT{x, 3, x + sizes[i].cx, 3 + height});
            x += sizes[i].cx;
        }
        return CSize(x + 3, height + 6);
    }
    bool Show(int x, int y, bool withMenu);
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
};
static_assert(offsetof(MiniToolBar, contextMenu) == 0x2f60);
static_assert(offsetof(MiniToolBar, alpha) == 0x2f64);
static_assert(offsetof(MiniToolBar, hovered) == 0x2f68);
static_assert(offsetof(MiniToolBar, dropped) == 0x2f6c);
static_assert(sizeof(MiniToolBar) == 0x2f70);

LRESULT CALLBACK MiniToolBar::WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    auto* self = reinterpret_cast<MiniToolBar*>(::GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        self = static_cast<MiniToolBar*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        ::SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        self->Attach(hwnd);
    }
    if (!self) return ::DefWindowProcW(hwnd, msg, wp, lp);
    auto* panel = self->Panel();
    switch (msg) {
    case WM_TIMER:
        impl__OnTimer_CMFCRibbonMiniToolBar__IEAAX_K_Z(self, wp);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        CDC dc;
        dc.m_hDC = ::BeginPaint(hwnd, &paint);
        RECT client{};
        ::GetClientRect(hwnd, &client);
        ::FillRect(dc.m_hDC, &client, ::GetSysColorBrush(COLOR_MENU));
        ::FrameRect(dc.m_hDC, &client, ::GetSysColorBrush(COLOR_3DSHADOW));
        for (int i = 0; i < panel->GetCount(); ++i) rs::DrawElement(panel->GetElement(i), &dc);
        dc.m_hDC = nullptr;
        ::EndPaint(hwnd, &paint);
        return 0;
    }
    case WM_MOUSEMOVE:
    case WM_MOUSELEAVE:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP: {
        POINT pt{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
        if (msg == WM_MOUSEMOVE) {
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
            ::TrackMouseEvent(&track);
        }
        if (msg == WM_LBUTTONDOWN) ::SetCapture(hwnd);
        if (msg == WM_LBUTTONUP && ::GetCapture() == hwnd) ::ReleaseCapture();
        for (int i = 0; i < panel->GetCount(); ++i) {
            auto* item = panel->GetElement(i);
            if (!item) continue;
            auto& state = rs::State(item);
            const bool hit = msg != WM_MOUSELEAVE && !state.bIsDisabled && ::PtInRect(&state.rect, pt);
            state.bIsHighlighted = hit;
            if (msg == WM_LBUTTONDOWN) state.bIsPressed = hit;
            if (msg != WM_LBUTTONUP || !state.bIsPressed) continue;
            state.bIsPressed = FALSE;
            if (!hit) break;
            if (!rs::Items(item).empty() && rs::IsKindOf(item, "CMFCRibbonButton")) {
                openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ)(static_cast<CMFCRibbonButton*>(item));
            } else {
                impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(item, TRUE);
                ::PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            break;
        }
        ::InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    }
    case WM_NCDESTROY:
        if (current == self) current = nullptr;
        ::SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        self->Detach();
        break;
    }
    return ::DefWindowProcW(hwnd, msg, wp, lp);
}

bool MiniToolBar::Show(int x, int y, bool withMenu) {
    auto* ribbon = impl__GetTopLevelRibbonBar_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBar__XZ(bar);
    HWND owner = ribbon ? ribbon->GetSafeHwnd() : nullptr;
    if (!owner || !::IsWindow(owner) || !Panel() || !Panel()->GetCount()) return false;
    WNDCLASSW cls{};
    cls.hInstance = ::GetModuleHandleW(nullptr);
    cls.lpfnWndProc = WindowProc;
    cls.lpszClassName = windowClass;
    cls.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
    if (!::RegisterClassW(&cls) && ::GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;
    if (auto window = GetSafeHwnd()) ::DestroyWindow(window);
    CDC dc;
    dc.m_hDC = ::GetDC(owner);
    const auto size = Layout(dc);
    ::ReleaseDC(owner, dc.m_hDC);
    dc.m_hDC = nullptr;
    contextMenu = withMenu;
    hovered = dropped = FALSE;
    alpha = 255;
    y -= size.cy + (withMenu ? 15 : ::GetSystemMetrics(SM_CYCURSOR) / 2);
    const DWORD style = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | (withMenu ? 0 : WS_EX_LAYERED);
    auto hwnd = ::CreateWindowExW(style, windowClass, L"", WS_POPUP, x, y, size.cx, size.cy,
                                  owner, nullptr, cls.hInstance, this);
    if (!hwnd) return false;
    current = this;
    if (!withMenu) {
        impl__UpdateTransparency_CMFCRibbonMiniToolBar__IEAAHXZ(this);
        ::SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
        ::SetTimer(hwnd, fadeTimer, 100, nullptr);
    }
    ::ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    return true;
}
} // namespace

// Symbol: ??0CMFCRibbonMiniToolBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonMiniToolBar__QEAA_XZ(void* memory) {
    const openmfc::detail::tables::InstallOnReturn installTable(memory, openmfc::detail::tables::of::CMFCRibbonMiniToolBar);
    return new (memory) MiniToolBar();
}

// Symbol: ??1CMFCRibbonMiniToolBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonMiniToolBar__UEAA_XZ(MiniToolBar* self) {
    if (self) self->MiniToolBar::~MiniToolBar();
}

// Symbol: ?CreateObject@CMFCRibbonMiniToolBar@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonMiniToolBar__SAPEAVCObject__XZ() {
    return new (std::nothrow) MiniToolBar();
}

// Symbol: ?OnCreate@CMFCRibbonMiniToolBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCRibbonMiniToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    MiniToolBar* self, CREATESTRUCTW* create) {
    if (!self || !create) return -1;
    auto hwnd = self->GetSafeHwnd();
    if (!self->contextMenu && (::GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL)) {
        const int border = 0;
        std::memcpy(reinterpret_cast<BYTE*>(self) + 0x1810, &border, sizeof(border));
    }
    if (impl__OnCreate_CMFCPopupMenu__IEAAHPEAUtagCREATESTRUCTW___Z(self, create) == -1) return -1;
    if (!self->contextMenu) ::SetTimer(hwnd, fadeTimer, 100, nullptr);
    return 0;
}

// Symbol: ?OnTimer@CMFCRibbonMiniToolBar@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCRibbonMiniToolBar__IEAAX_K_Z(void* object, UINT_PTR id) {
    auto* self = static_cast<MiniToolBar*>(object);
    if (!self) return;
    impl__OnTimer_CMFCPopupMenu__IEAAX_K_Z(self, id);
    if (id != fadeTimer) return;
    const auto hwnd = self->GetSafeHwnd();
    if (self->contextMenu) {
        ::KillTimer(hwnd, id);
    } else if (impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(self->Panel())) {
        self->dropped = TRUE;
    } else if (impl__UpdateTransparency_CMFCRibbonMiniToolBar__IEAAHXZ(self)) {
        ::SetLayeredWindowAttributes(hwnd, 0, self->alpha, LWA_ALPHA);
    }
}

// Symbol: ?SetCommands@CMFCRibbonMiniToolBar@@QEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@@Z
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonMiniToolBar__QEAAXPEAVCMFCRibbonBar__AEBV__CList_II___Z(
    MiniToolBar* self, CMFCRibbonBar* ribbon, const CUIntList& ids) {
    if (!self || !ribbon) return;
    RibbonElementArray items;
    auto pos = ids.GetHeadPosition();
    while (pos.pNode) {
        const auto id = ids.GetNext(pos);
        if (!id) continue;
        if (auto* element = impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
                ribbon, id, FALSE, FALSE))
            items.Add(element);
    }
    impl__AddButtons_CMFCRibbonPanelMenuBar__IEAAXPEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
        self->bar, ribbon, &items, TRUE);
}

// Symbol: ?Show@CMFCRibbonMiniToolBar@@QEAAHHH@Z
extern "C" int MS_ABI impl__Show_CMFCRibbonMiniToolBar__QEAAHHH_Z(MiniToolBar* self, int x, int y) {
    return self && self->Show(x, y, false);
}

// Symbol: ?ShowWithContextMenu@CMFCRibbonMiniToolBar@@QEAAHHHIPEAVCWnd@@@Z
extern "C" int MS_ABI impl__ShowWithContextMenu_CMFCRibbonMiniToolBar__QEAAHHHIPEAVCWnd___Z(
    MiniToolBar* self, int x, int y, UINT resource, CWnd* owner) {
    if (!self || !owner) return FALSE;
    auto* manager = CWinAppEx::m_pContextMenuManager;
    if (!manager || !manager->GetMenuById(resource)) return FALSE;
    const bool keyboard = x == -1 || y == -1;
    if (!keyboard && !self->Show(x, y, true)) return FALSE;
    if (manager->ShowPopupMenu(resource, x, y, owner, TRUE, FALSE)) return TRUE;
    if (!keyboard) ::DestroyWindow(self->GetSafeHwnd());
    return FALSE;
}

// Symbol: ?UpdateTransparency@CMFCRibbonMiniToolBar@@IEAAHXZ
extern "C" int MS_ABI impl__UpdateTransparency_CMFCRibbonMiniToolBar__IEAAHXZ(void* object) {
    auto* self = static_cast<MiniToolBar*>(object);
    HWND hwnd = self ? self->GetSafeHwnd() : nullptr;
    RECT rect{};
    POINT pt{};
    if (!hwnd || !::GetWindowRect(hwnd, &rect) || !::GetCursorPos(&pt)) return FALSE;
    BYTE alpha = 255;
    if (::PtInRect(&rect, pt)) {
        self->hovered = TRUE;
        self->dropped = FALSE;
    } else if (!self->dropped &&
               !impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(self->Panel())) {
        const LONG distance = std::max({rect.left - pt.x, pt.x - rect.right,
                                        rect.top - pt.y, pt.y - rect.bottom});
        // Once the pointer has entered the toolbar, allow a wider margin
        // before closing it. The user can move away and then return.
        if (distance > (self->hovered ? 176 : 44)) {
            ::PostMessageW(hwnd, WM_CLOSE, 0, 0);
            return FALSE;
        }
        const int radius = self->hovered ? 66 : 22;
        alpha = static_cast<BYTE>(std::max<LONG>(0, radius - distance) * 255 / radius);
    }
    if (self->alpha == alpha) return FALSE;
    self->alpha = alpha;
    return TRUE;
}
