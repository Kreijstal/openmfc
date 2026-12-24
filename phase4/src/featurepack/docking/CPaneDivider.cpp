// CPaneDivider: the bar between two panes, or between the panes at one edge of
// a frame and its client area. The divider at the edge owns the manager of the
// panes; the dividers between them refer to the same manager.

#define OPENMFC_APPCORE_IMPL

#include "detail/PaneContainers.h"
#include "detail/PaneContainerLayout.h"
#include "detail/MfccoreSupport.h"
#include "detail/Pane16MsgmapSupport.h"
#include "detail/VirtualCall.h"
#include "featurepack/tabs/TabLayout.h"

#include <memory>
#include <new>
#include <utility>

extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd*);
extern "C" void MS_ABI impl__OnNcDestroy_CWnd__IEAAXXZ(CWnd*);
extern "C" int MS_ABI impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z(
    CWnd*, DWORD exStyle, const wchar_t* className, const wchar_t* windowName, DWORD style, const RECT& rect,
    CWnd* parent, UINT id, void* parameter);
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    UINT style, HCURSOR cursor, HBRUSH background, HICON icon);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* window);
extern "C" const unsigned char impl__wndBottom_CWnd__2V1_B[];
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* name, const wchar_t* type);

extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane*, UINT type, int cx, int cy);
extern "C" void MS_ABI impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(CBasePane*, CArchive& archive);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager*, CBasePane* pane, int destroy, int adjustLayout, int autoHide, CBasePane* replacement);
extern "C" std::int32_t impl__m_bHandleMinSize_CPane__2HA; 

extern "C" void MS_ABI impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(CDockablePane*, HWND divider);
extern "C" void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane*);

extern "C" void* MS_ABI impl__GetRecentPaneContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(void*, int forDivider);
extern "C" void* MS_ABI impl__GetRecentTabContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(void*, int forDivider);
extern "C" void MS_ABI impl__StoreDockInfo_CRecentDockSiteInfo__UEAAXPEAVCPaneContainer__PEAVCDockablePane___Z(
    void*, void* container, void* tabbedPane);

extern "C" void* MS_ABI impl__CreateObject_CPaneContainerManager__SAPEAVCObject__XZ();
extern "C" void* MS_ABI impl__FindTabbedPane_CPaneContainerManager__QEAAPEAVCDockablePane__I_Z(void*, UINT id);
extern "C" int MS_ABI impl__GetTotalRefCount_CPaneContainerManager__QEBAHXZ(const void*);
extern "C" void MS_ABI impl__AddPanesToList_CPaneContainerManager__QEAAXPEAVCObList__0_Z(void*, void* panes, void* dividers);
extern "C" void MS_ABI impl__ReleaseEmptyPaneContainers_CPaneContainerManager__QEAAXXZ(void*);

extern "C" void MS_ABI impl__Init_CPaneDivider__QEAAXHPEAVCWnd___Z(void*, int isDefault, CWnd* parent);
extern "C" int MS_ABI impl__CreateEx_CPaneDivider__UEAAHKKAEBUtagRECT__PEAVCWnd__IPEAUCCreateContext___Z(
    void*, unsigned long exStyle, unsigned long style, const RECT& rect, CWnd* parent, unsigned int id, CCreateContext* context);
extern "C" void* impl__m_pContainerManagerRTC_CPaneDivider__2PEAUCRuntimeClass__EA;

extern "C" void MS_ABI impl__CalcExpectedDockedRect_CGlobalUtils__QEAAXAEAVCPaneContainerManager__PEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
    void*, void* manager, CWnd* window, long long mouse, CRect* result, int* drawTab, void** target);

namespace {
constexpr DWORD horizontalStyle = 1, verticalStyle = 2;   // CPaneDivider::SS_STYLE
constexpr int horizontalStretchCursor = 30980, verticalStretchCursor = 30981;   // AFX_IDC_HSPLITBAR, AFX_IDC_VSPLITBAR
constexpr UINT placeFlags = SWP_NOZORDER | SWP_NOACTIVATE;
constexpr auto dockUnknown = static_cast<AFX_DOCK_METHOD>(0);

CPaneDivider& Divider(void* object) { return *static_cast<CPaneDivider*>(object); }
const CPaneDivider& Divider(const void* object) { return *static_cast<const CPaneDivider*>(object); }
CDockablePane* Pane(void* object) { return static_cast<CDockablePane*>(object); }
CPaneContainerManager* ManagerOf(const CPaneDivider& divider) {
    return static_cast<CPaneContainerManager*>(divider.m_dividerData.pContainerManager);
}

// Functions of the program may destroy the divider.
bool IsAlive(const CPaneDivider* divider, HWND window) { return CWnd::FromHandlePermanent(window) == divider; }

HDWP& Positions(void** hdwp) {
    static_assert(sizeof(HDWP) == sizeof(void*));
    thread_local HDWP none;
    if (!hdwp) none = nullptr;
    return hdwp ? *reinterpret_cast<HDWP*>(hdwp) : none;
}

RECT Plain(const CRect& rect) { return *static_cast<const RECT*>(rect); }

CRect ScreenRect(const CWnd& window) {
    CRect rect(0, 0, 0, 0);
    ::GetWindowRect(window.m_hWnd, rect);
    return rect;
}

CRect ToParent(const CPaneDivider& divider, CRect rect) {
    ::MapWindowPoints(nullptr, ::GetParent(divider.m_hWnd), reinterpret_cast<POINT*>(&rect), 2);
    return rect;
}

LPCWSTR DividerWindowClass() {
    return impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(CS_DBLCLKS, ::LoadCursorW(nullptr, IDC_ARROW),
        reinterpret_cast<HBRUSH>(static_cast<INT_PTR>(COLOR_BTNFACE + 1)), nullptr);
}

void LoadStretchCursors() {
    const auto load = [](HCURSOR& cursor, int id, LPCWSTR standard) {
        if (cursor) return;
        const LPCWSTR name = MAKEINTRESOURCEW(id);
        cursor = ::LoadCursorW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_GROUP_CURSOR), name);
        if (!cursor) cursor = ::LoadCursorW(nullptr, standard);
    };
    auto& data = openmfc::detail::tabs::Global();
    load(data.hcurStretch, horizontalStretchCursor, IDC_SIZEWE);
    load(data.hcurStretchVert, verticalStretchCursor, IDC_SIZENS);
}

// The bar that follows the mouse during a drag.
class TrackingBar : public CWnd {
public:
    static TrackingBar* Show(const CRect& bounds, CWnd* owner) {
        std::unique_ptr<TrackingBar> bar(new TrackingBar);
        constexpr DWORD syncActive = 0x100;   // MFS_SYNCACTIVE
        if (!impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z(bar.get(), WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                DividerWindowClass(), nullptr, WS_POPUP | syncActive, Plain(bounds), owner, 0, nullptr)) return nullptr;
        ::ShowWindow(bar->m_hWnd, SW_SHOWNOACTIVATE);
        return bar.release();
    }

protected:
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_ERASEBKGND) return TRUE;
        if (message != WM_PAINT) return CWnd::WindowProc(message, wParam, lParam);
        PAINTSTRUCT paint;
        const HDC dc = ::BeginPaint(m_hWnd, &paint);
        CRect client;
        ::GetClientRect(m_hWnd, client);
        ::FillRect(dc, client, ::GetSysColorBrush(COLOR_BTNSHADOW));
        ::EndPaint(m_hWnd, &paint);
        return 0;
    }
};

void DestroyTrackingBar(CPaneDivider& divider) {
    CWnd* bar = std::exchange(divider.m_dividerData.pWndTrack, nullptr);
    if (!bar) return;
    if (bar->m_hWnd) ::DestroyWindow(bar->m_hWnd);
    delete bar;
}

// Keeps the size of the bar and puts it between the bounds.
CRect TrackedRect(const CPaneDivider& divider, CPoint mouse) {
    CRect bar = ScreenRect(divider);
    const CRect bounds(divider.m_dividerData.rectDragBounds);
    const CSize size = bar.Size();
    if (divider.IsHorizontal()) {
        LONG top = (std::max<LONG>)(mouse.y - size.cy / 2, bounds.top);
        top = (std::min<LONG>)(top, bounds.bottom - size.cy);
        bar.OffsetRect(0, top - bar.top);
    } else {
        LONG left = (std::max<LONG>)(mouse.x - size.cx / 2, bounds.left);
        left = (std::min<LONG>)(left, bounds.right - size.cx);
        bar.OffsetRect(left - bar.left, 0);
    }
    return bar;
}

// Draws into a bitmap first, against flicker. The visual manager gets a complete
// CDC, because one of the program may call its virtual functions.
class PaintBuffer {
public:
    PaintBuffer(CDC& target, const CRect& bounds) : target_(target), bounds_(bounds) {
        if (!memory_.Attach(::CreateCompatibleDC(target.m_hDC))) return;
        bitmap_ = ::CreateCompatibleBitmap(target.m_hDC, bounds.Width(), bounds.Height());
        if (bitmap_) previous_ = ::SelectObject(memory_.m_hDC, bitmap_);
    }
    ~PaintBuffer() {
        if (previous_) {
            ::BitBlt(target_.m_hDC, bounds_.left, bounds_.top, bounds_.Width(), bounds_.Height(), memory_.m_hDC, 0, 0, SRCCOPY);
            ::SelectObject(memory_.m_hDC, previous_);
        }
        if (bitmap_) ::DeleteObject(bitmap_);
    }
    PaintBuffer(const PaintBuffer&) = delete;
    PaintBuffer& operator=(const PaintBuffer&) = delete;
    CDC* DC() { return previous_ ? &memory_ : &target_; }

private:
    CDC& target_;
    CRect bounds_;
    CDC memory_;
    HBITMAP bitmap_ = nullptr;
    HGDIOBJ previous_ = nullptr;
};

CPaneContainerManager* NewContainerManager() {
    auto* type = static_cast<CRuntimeClass*>(impl__m_pContainerManagerRTC_CPaneDivider__2PEAUCRuntimeClass__EA);
    auto* manager = static_cast<CPaneContainerManager*>(
        type ? type->CreateObject() : impl__CreateObject_CPaneContainerManager__SAPEAVCObject__XZ());
    if (!manager) AfxThrowMemoryException();
    return manager;
}

// The docking manager of the frame gives this divider a place at an edge.
bool IsAtFrameEdge(const CPaneDivider& divider) {
    int low, high;
    return divider.m_hWnd && openmfc::detail::mfccore::FrameEdgeDividerOffsets(divider, 0, 0, low, high);
}

bool IsUnused(const CPaneContainerManager& manager) {
    return manager.m_lstControlBars.IsEmpty() && !impl__GetTotalRefCount_CPaneContainerManager__QEBAHXZ(&manager);
}

// No pane is left, and none remembers this place. The divider is destroyed here.
void ReleaseUnused(CPaneDivider& divider) {
    const BOOL autoHide = divider.m_dividerData.bAutoHideMode;
    if (!autoHide && !IsAtFrameEdge(divider)) return;
    CGlobalUtils utils;
    if (auto* manager = utils.GetDockingManager(CWnd::FromHandle(::GetParent(divider.m_hWnd))))
        impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
            manager, &divider, TRUE, FALSE, autoHide, nullptr);
}

// Classes of the program have SetPaneAlignment inline, so the library learns
// the side of the frame from the style.
void ShareAlignment(CPaneDivider& divider) {
    divider.CBasePane::SetPaneAlignment(divider.m_dwStyle & CBRS_ALIGN_ANY);
}

// A pane that changes its default divider takes itself out of the old one, and
// the caller still uses that divider.
bool IsDefaultDividerOf(const CPaneDivider& divider, const CDockablePane* pane) {
    return impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(pane) == &divider;
}

LONG PanesThickness(const CPaneDivider& divider, const CPaneContainerManager& manager) {
    CRect rect(0, 0, 0, 0);
    if (manager.m_pRootContainer) manager.m_pRootContainer->GetWindowRect(rect, FALSE);
    return divider.IsHorizontal() ? rect.Height() : rect.Width();
}

// The docking manager would restore the size of its last layout otherwise.
void KeepThickness(CPaneDivider& divider, LONG before, LONG after) {
    if (before == after) return;
    const DWORD side = divider.GetPaneAlignment();
    const int direction = side == CBRS_ALIGN_RIGHT || side == CBRS_ALIGN_BOTTOM ? -1 : 1;
    openmfc::detail::mfccore::MoveFrameEdgeDivider(divider, before, 1, (after - before) * direction);
}

// The strip of the divider at the inner side of the rectangle. The panes get the rest.
CRect TakeDividerStrip(CRect& panes, DWORD alignment, int width) {
    CRect strip = panes;
    switch (alignment & CBRS_ALIGN_ANY) {
    case CBRS_ALIGN_LEFT: strip.left = panes.right -= width; break;
    case CBRS_ALIGN_RIGHT: strip.right = panes.left += width; break;
    case CBRS_ALIGN_TOP: strip.top = panes.bottom -= width; break;
    case CBRS_ALIGN_BOTTOM: strip.bottom = panes.top += width; break;
    }
    return strip;
}
}

IMPLEMENT_DYNCREATE(CPaneDivider, CBasePane)

CPaneDivider::CPaneDivider() : CPaneDivider(FALSE, nullptr) {}

CPaneDivider::CPaneDivider(BOOL defaultDivider, CWnd* parent) {
    m_dividerData.destroyWithWindow = true;
    impl__Init_CPaneDivider__QEAAXHPEAVCWnd___Z(this, defaultDivider, parent);
}

CPaneDivider::~CPaneDivider() {
    m_dividerData.destroyWithWindow = false;
    if (m_hWnd) CWnd::DestroyWindow();
    DestroyTrackingBar(*this);
    auto* manager = std::exchange(m_dividerData.pContainerManager, nullptr);
    if (m_dividerData.bDefaultDivider) delete static_cast<CPaneContainerManager*>(manager);
}

void CPaneDivider::PostNcDestroy() { CBasePane::PostNcDestroy(); }

const AFX_MSGMAP* AFXAPI CPaneDivider::GetThisMessageMap() {
    return &openmfc::detail::pane16msgmap::classCPaneDivider_msgmap;
}

const AFX_MSGMAP* CPaneDivider::GetMessageMap() const {
    return GetThisMessageMap();
}

// Symbol: ??0CPaneDivider@@QEAA@HPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CPaneDivider__QEAA_HPEAVCWnd___Z(void* storage, int defaultDivider, CWnd* parent) {
    return storage ? ::new (storage) CPaneDivider(defaultDivider, parent) : nullptr;
}
// Symbol: ??0CPaneDivider@@QEAA@XZ
extern "C" void* MS_ABI impl___0CPaneDivider__QEAA_XZ(void* storage) {
    return storage ? ::new (storage) CPaneDivider() : nullptr;
}
// Symbol: ??1CPaneDivider@@UEAA@XZ
extern "C" void* MS_ABI impl___1CPaneDivider__UEAA_XZ(void* divider) {
    if (divider) static_cast<CPaneDivider*>(divider)->CPaneDivider::~CPaneDivider();
    return divider;
}
// Symbol: ?AddPane@CPaneDivider@@UEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__AddPane_CPaneDivider__UEAAXPEAVCDockablePane___Z(void* pThis, void* pPane) {
    auto& divider = Divider(pThis);
    auto* pane = Pane(pPane);
    if (!pane || !ManagerOf(divider)) return;
    ShareAlignment(divider);
    openmfc::detail::AttachDividerPane(&divider, pane);
    if (divider.m_hWnd) impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(pane, divider.m_hWnd);
    divider.CheckVisibility();
}

// Symbol: ?RemovePane@CPaneDivider@@UEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__RemovePane_CPaneDivider__UEAAXPEAVCDockablePane___Z(void* pThis, void* pPane) {
    auto& divider = Divider(pThis);
    auto* manager = ManagerOf(divider);
    if (!manager) return;
    auto* pane = Pane(pPane);
    if (manager->RemovePaneFromPaneContainer(pane) && IsUnused(*manager) && IsDefaultDividerOf(divider, pane)) ReleaseUnused(divider);
    else divider.CheckVisibility();
}

// Symbol: ?CheckVisibility@CPaneDivider@@UEAAHXZ
extern "C" int MS_ABI impl__CheckVisibility_CPaneDivider__UEAAHXZ(void* pThis) {
    auto& divider = Divider(pThis);
    auto* manager = ManagerOf(divider);
    if (!manager || !divider.m_dividerData.bDefaultDivider || divider.m_dividerData.bAutoHideMode) return FALSE;
    const BOOL visible = manager->IsRootPaneContainerVisible();
    ::ShowWindow(divider.m_hWnd, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
    return visible;
}
// Symbol: ?FindPaneContainer@CPaneDivider@@QEAAPEAVCPaneContainer@@PEAVCDockablePane@@AEAH@Z
extern "C" void* MS_ABI impl__FindPaneContainer_CPaneDivider__QEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z(
    void* pThis, void* pPane, int* pIndex) {
    BOOL unused;
    BOOL& left = pIndex ? *pIndex : unused;
    left = FALSE;
    auto* manager = ManagerOf(Divider(pThis));
    return manager ? manager->FindPaneContainer(Pane(pPane), left) : nullptr;
}
// Symbol: ?GetFirstPane@CPaneDivider@@QEBAPEBVCBasePane@@XZ
extern "C" void* MS_ABI impl__GetFirstPane_CPaneDivider__QEBAPEBVCBasePane__XZ(void* pThis) {
    const auto* manager = ManagerOf(Divider(pThis));
    return manager ? manager->GetFirstPane() : nullptr;
}
// Symbol: ?GetPaneDividers@CPaneDivider@@QEAAXAEAVCObList@@@Z
extern "C" void MS_ABI impl__GetPaneDividers_CPaneDivider__QEAAXAEAVCObList___Z(void* pThis, CObList* pList) {
    if (auto* manager = ManagerOf(Divider(pThis)))
        impl__AddPanesToList_CPaneContainerManager__QEAAXPEAVCObList__0_Z(manager, nullptr, pList);
}
// Symbol: ?GetPanes@CPaneDivider@@QEAAXAEAVCObList@@@Z
extern "C" void MS_ABI impl__GetPanes_CPaneDivider__QEAAXAEAVCObList___Z(void* pThis, CObList* pList) {
    if (auto* manager = ManagerOf(Divider(pThis)))
        impl__AddPanesToList_CPaneContainerManager__QEAAXPEAVCObList__0_Z(manager, pList, nullptr);
}
// Symbol: ?GetRootContainerRect@CPaneDivider@@QEAA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetRootContainerRect_CPaneDivider__QEAA_AVCRect__XZ(CPaneDivider* divider, CRect* pRet) {
    auto* result = ::new (pRet) CRect(0, 0, 0, 0);
    if (auto* manager = ManagerOf(*divider)) manager->GetWindowRect(*result);
    return result;
}
// Symbol: ?CalcFixedLayout@CPaneDivider@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CPaneDivider__UEAA_AVCSize__HH_Z(
    CPaneDivider* divider, CSize* result, BOOL stretch, BOOL horizontal) {
    return result ? ::new (result) CSize(divider ? divider->CPaneDivider::CalcFixedLayout(stretch, horizontal) : CSize(0, 0))
                  : nullptr;
}
void CPaneDivider::AddPane(CDockablePane* pPane) {
    impl__AddPane_CPaneDivider__UEAAXPEAVCDockablePane___Z(this, pPane);
}
void CPaneDivider::RemovePane(CDockablePane* pPane) {
    impl__RemovePane_CPaneDivider__UEAAXPEAVCDockablePane___Z(this, pPane);
}
BOOL CPaneDivider::CheckVisibility() {
    return impl__CheckVisibility_CPaneDivider__UEAAHXZ(this);
}
CPaneContainer* CPaneDivider::FindPaneContainer(CDockablePane* pBar, int& nIndex) {
    return reinterpret_cast<CPaneContainer*>(
        impl__FindPaneContainer_CPaneDivider__QEAAPEAVCPaneContainer__PEAVCDockablePane__AEAH_Z(this, pBar, &nIndex));
}
const CBasePane* CPaneDivider::GetFirstPane() const {
    return reinterpret_cast<const CBasePane*>(
        impl__GetFirstPane_CPaneDivider__QEBAPEBVCBasePane__XZ(const_cast<CPaneDivider*>(this)));
}
void CPaneDivider::GetPaneDividers(CObList& lst) {
    impl__GetPaneDividers_CPaneDivider__QEAAXAEAVCObList___Z(this, &lst);
}
void CPaneDivider::GetPanes(CObList& lst) {
    impl__GetPanes_CPaneDivider__QEAAXAEAVCObList___Z(this, &lst);
}
CRect CPaneDivider::GetRootContainerRect() {
    CRect rect;
    impl__GetRootContainerRect_CPaneDivider__QEAA_AVCRect__XZ(this, &rect);
    return rect;
}
CSize CPaneDivider::CalcFixedLayout(BOOL, BOOL) {
    CSize size = ScreenRect(*this).Size();
    if (const auto* manager = ManagerOf(*this)) {
        CRect panes(0, 0, 0, 0);
        manager->GetWindowRect(panes);
        size += panes.Size();
    }
    return size;
}


// Symbol: ?Init@CPaneDivider@@QEAAXHPEAVCWnd@@@Z
extern "C" void MS_ABI impl__Init_CPaneDivider__QEAAXHPEAVCWnd___Z(void* pThis, int bDefaultDivider, CWnd* pParent) {
    auto& data = Divider(pThis).m_dividerData;
    CPaneDivider::DividerData initial;
    initial.destroyWithWindow = data.destroyWithWindow;
    initial.bDefaultDivider = bDefaultDivider;
    initial.pParentWndForSerialize = pParent;
    initial.ptHotTotal = data.ptHotTotal;
    initial.ptHotDrag = data.ptHotDrag;
    data = initial;
}

// Symbol: ?AddPaneContainer@CPaneDivider@@UEAAHAEAVCPaneContainerManager@@H@Z
extern "C" int MS_ABI impl__AddPaneContainer_CPaneDivider__UEAAHAEAVCPaneContainerManager__H_Z(
    void* pThis, void* pBarContainerManager, int bOuterEdge) {
    auto& divider = Divider(pThis);
    auto* manager = ManagerOf(divider);
    if (!manager || !pBarContainerManager) return FALSE;
    const BOOL added = manager->AddPaneContainerManager(*static_cast<CPaneContainerManager*>(pBarContainerManager), bOuterEdge);
    divider.CheckVisibility();
    return added;
}

// Symbol: ?AddPaneContainer@CPaneDivider@@UEAAHPEAVCDockablePane@@AEAVCPaneContainerManager@@K@Z
extern "C" int MS_ABI impl__AddPaneContainer_CPaneDivider__UEAAHPEAVCDockablePane__AEAVCPaneContainerManager__K_Z(
    void* pThis, void* pTargetBar, void* pBarContainerManager, unsigned long dwAlignment) {
    auto& divider = Divider(pThis);
    auto* manager = ManagerOf(divider);
    if (!manager || !pTargetBar || !pBarContainerManager) return FALSE;
    const BOOL added = manager->AddPaneContainerManager(Pane(pTargetBar), dwAlignment,
        *static_cast<CPaneContainerManager*>(pBarContainerManager), TRUE);
    divider.CheckVisibility();
    return added;
}

// Symbol: ?AddRecentPane@CPaneDivider@@UEAAPEAVCDockablePane@@PEAV2@@Z
extern "C" void* MS_ABI impl__AddRecentPane_CPaneDivider__UEAAPEAVCDockablePane__PEAV2__Z(void* pThis, void* pBar) {
    auto& divider = Divider(pThis);
    auto* manager = ManagerOf(divider);
    auto* pane = Pane(pBar);
    if (!manager || !pane) return nullptr;
    void* place = impl__GetRecentPaneContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(&pane->m_recentDockInfo, TRUE);
    if (!place) place = impl__GetRecentTabContainer_CRecentDockSiteInfo__QEAAPEAVCPaneContainer__H_Z(&pane->m_recentDockInfo, TRUE);
    if (!place) return nullptr;
    auto* added = manager->AddPaneToRecentPaneContainer(pane, static_cast<CPaneContainer*>(place));
    divider.CheckVisibility();
    return added;
}

// Symbol: ?CalcExpectedDockedRect@CPaneDivider@@UEAAXPEAVCWnd@@VCPoint@@AEAVCRect@@AEAHPEAPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__CalcExpectedDockedRect_CPaneDivider__UEAAXPEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
    void* pThis, CWnd* pWndToDock, long long ptMouse, CRect* pRectResult, int* pbDrawTab, void** ppTargetBar) {
    auto* manager = ManagerOf(Divider(pThis));
    if (!manager) return;
    CGlobalUtils utils;
    impl__CalcExpectedDockedRect_CGlobalUtils__QEAAXAEAVCPaneContainerManager__PEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
        &utils, manager, pWndToDock, ptMouse, pRectResult, pbDrawTab, ppTargetBar);
}

// Symbol: ?Create@CPaneDivider@@UEAAHKAEBUtagRECT@@PEAVCWnd@@IPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CPaneDivider__UEAAHKAEBUtagRECT__PEAVCWnd__IPEAUCCreateContext___Z(
    void* pThis, unsigned long dwStyle, const RECT& rect, CWnd* pParentWnd, unsigned int nID, CCreateContext* pContext) {
    return impl__CreateEx_CPaneDivider__UEAAHKKAEBUtagRECT__PEAVCWnd__IPEAUCCreateContext___Z(
        pThis, 0, dwStyle, rect, pParentWnd, nID, pContext);
}

// Symbol: ?CreateEx@CPaneDivider@@UEAAHKKAEBUtagRECT@@PEAVCWnd@@IPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__CreateEx_CPaneDivider__UEAAHKKAEBUtagRECT__PEAVCWnd__IPEAUCCreateContext___Z(
    void* pThis, unsigned long dwStyleEx, unsigned long dwStyle, const RECT& rect, CWnd* pParentWnd,
    unsigned int nID, CCreateContext* pContext) {
    auto& divider = Divider(pThis);
    auto& data = divider.m_dividerData;
    data.nID = nID;
    data.dwDividerStyle = dwStyle;
    if (dwStyle & verticalStyle) data.nWidth = rect.right - rect.left;
    else if (dwStyle & horizontalStyle) data.nWidth = rect.bottom - rect.top;
    if (data.bDefaultDivider && !data.pContainerManager) {
        auto* manager = NewContainerManager();
        data.pContainerManager = manager;
        if (!manager->Create(pParentWnd, &divider, nullptr)) return FALSE;
    }
    if (!impl__CreateEx_CWnd__UEAAHKPEB_W0KAEBUtagRECT__PEAV1_IPEAX_Z(&divider, dwStyleEx, DividerWindowClass(), nullptr,
            dwStyle | WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, rect, pParentWnd, nID, pContext)) return FALSE;
    // AdjustDockingLayout needs the frame.
    divider.m_pDockSite = reinterpret_cast<CDockSite*>(impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(&divider));
    return TRUE;
}

// Symbol: ?DoesAllowDynInsertBefore@CPaneDivider@@UEBAHXZ
extern "C" int MS_ABI impl__DoesAllowDynInsertBefore_CPaneDivider__UEBAHXZ(const void* pThis) {
    const auto* manager = ManagerOf(Divider(pThis));
    return !manager || manager->DoesAllowDynInsertBefore();
}

// Symbol: ?DoesContainFloatingPane@CPaneDivider@@UEAAHXZ
extern "C" int MS_ABI impl__DoesContainFloatingPane_CPaneDivider__UEAAHXZ(void* pThis) {
    auto* manager = ManagerOf(Divider(pThis));
    return manager && manager->DoesContainFloatingPane();
}

// Symbol: ?FindTabbedPane@CPaneDivider@@QEAAPEAVCDockablePane@@I@Z
extern "C" void* MS_ABI impl__FindTabbedPane_CPaneDivider__QEAAPEAVCDockablePane__I_Z(void* pThis, unsigned int nID) {
    auto* manager = ManagerOf(Divider(pThis));
    return manager ? impl__FindTabbedPane_CPaneContainerManager__QEAAPEAVCDockablePane__I_Z(manager, nID) : nullptr;
}

// Symbol: ?InsertPane@CPaneDivider@@UEAAHPEAVCDockablePane@@0KPEBUtagRECT@@@Z
extern "C" int MS_ABI impl__InsertPane_CPaneDivider__UEAAHPEAVCDockablePane__0KPEBUtagRECT___Z(
    void* pThis, void* pBarToInsert, void* pTargetBar, unsigned long dwAlignment, const RECT* lpRect) {
    auto& divider = Divider(pThis);
    auto* manager = ManagerOf(divider);
    if (!manager) return FALSE;
    const BOOL inserted = manager->InsertPane(Pane(pBarToInsert), Pane(pTargetBar), dwAlignment, lpRect, dockUnknown);
    divider.CheckVisibility();
    return inserted;
}

// Symbol: ?Move@CPaneDivider@@UEAAXAEAVCPoint@@H@Z
extern "C" void MS_ABI impl__Move_CPaneDivider__UEAAXAEAVCPoint__H_Z(void* pThis, POINT* pptOffset, int bAdjustLayout) {
    // The layout follows in every case, like in Microsoft's DLL.
    auto& divider = Divider(pThis);
    const HWND window = divider.m_hWnd;
    if (!window) return;
    const CPoint offset(divider.IsHorizontal() ? 0 : pptOffset->x, divider.IsHorizontal() ? pptOffset->y : 0);
    const CRect bounds = ToParent(divider, ScreenRect(divider));
    if (auto* manager = ManagerOf(divider)) {
        const LONG before = PanesThickness(divider, *manager);
        HDWP positions = ::BeginDeferWindowPos(manager->m_lstControlBars.GetCount() + manager->m_lstSliders.GetCount() + 1);
        manager->OnPaneDividerMove(&divider, 0, offset.x + offset.y, positions);
        if (positions) ::EndDeferWindowPos(positions);
        if (!IsAlive(&divider, window)) return;
        if (divider.m_dividerData.bDefaultDivider) KeepThickness(divider, before, PanesThickness(divider, *manager));
    }
    divider.AdjustDockingLayout(nullptr);
    if (IsAlive(&divider, window))
        divider.SetWindowPos(nullptr, bounds.left + offset.x, bounds.top + offset.y, bounds.Width(), bounds.Height(), placeFlags, nullptr);
}

// Symbol: ?NotifyAboutRelease@CPaneDivider@@UEAAXXZ
extern "C" void MS_ABI impl__NotifyAboutRelease_CPaneDivider__UEAAXXZ(void* pThis) {
    auto& divider = Divider(pThis);
    const auto* manager = ManagerOf(divider);
    if (manager && IsUnused(*manager)) ReleaseUnused(divider);
}

// Symbol: ?OnCancelMode@CPaneDivider@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CPaneDivider__IEAAXXZ(void* pThis) {
    const HWND window = Divider(pThis).m_hWnd;
    Divider(pThis).StopTracking(FALSE);
    if (IsAlive(&Divider(pThis), window)) impl__Default_CWnd__IEAA_JXZ(&Divider(pThis));
}

// Symbol: ?OnCreate@CPaneDivider@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CPaneDivider__IEAAHPEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW* lpCreateStruct) {
    if (impl__Default_CWnd__IEAA_JXZ(&Divider(pThis)) == -1) return -1;
    LoadStretchCursors();
    return 0;
}

// Symbol: ?OnDestroy@CPaneDivider@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CPaneDivider__IEAAXXZ(void* pThis) {
    auto& divider = Divider(pThis);
    openmfc::detail::mfccore::ForgetFrameEdgeDivider(divider);
    DestroyTrackingBar(divider);
    divider.m_dividerData.bCaptured = false;
    impl__OnDestroy_CWnd__IEAAXXZ(&divider);
}

// Symbol: ?OnEraseBkgnd@CPaneDivider@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CPaneDivider__IEAAHPEAVCDC___Z(void* pThis, CDC* pDC) {
    return TRUE;
}

// Symbol: ?OnLButtonDown@CPaneDivider@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CPaneDivider__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    auto& divider = Divider(pThis);
    auto& data = divider.m_dividerData;
    if (data.bCaptured) return;
    data.nMinOffset = data.nMaxOffset = 0;
    if (auto* manager = ManagerOf(divider)) {
        manager->GetMinMaxOffset(&divider, data.nMinOffset, data.nMaxOffset, data.nStep);
        manager->SetResizeMode(TRUE);
    }
    const CRect bar = ScreenRect(divider);
    CRect bounds = bar;
    if (divider.IsHorizontal()) {
        bounds.top += data.nMinOffset;
        bounds.bottom += data.nMaxOffset;
    } else {
        bounds.left += data.nMinOffset;
        bounds.right += data.nMaxOffset;
    }
    data.rectLastDragRect = Plain(bar);
    data.rectDragBounds = Plain(bounds);
    data.bCaptured = true;
    data.pWndTrack = TrackingBar::Show(bar, CWnd::FromHandle(::GetParent(divider.m_hWnd)));
    ::SetCapture(divider.m_hWnd);
}

// Symbol: ?OnLButtonUp@CPaneDivider@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CPaneDivider__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    Divider(pThis).StopTracking(TRUE);
}

// Symbol: ?OnMouseMove@CPaneDivider@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CPaneDivider__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    auto& divider = Divider(pThis);
    auto& data = divider.m_dividerData;
    POINT mouse{};
    if (!data.bCaptured || !::GetCursorPos(&mouse)) return;
    data.rectLastDragRect = Plain(TrackedRect(divider, CPoint(mouse)));
    if (data.pWndTrack)
        ::SetWindowPos(data.pWndTrack->m_hWnd, nullptr, data.rectLastDragRect.left, data.rectLastDragRect.top, 0, 0,
            placeFlags | SWP_NOSIZE);
}

// Symbol: ?OnNcDestroy@CPaneDivider@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CPaneDivider__IEAAXXZ(void* divider) {
    // Most classes delete themselves in PostNcDestroy. Dividers do it here, so
    // a class of the program does not have to.
    auto& self = Divider(divider);
    if (auto* manager = ManagerOf(self)) {
        manager->RemovePaneDivider(&self);
        if (self.m_dividerData.bDefaultDivider) {
            delete manager;
            self.m_dividerData.pContainerManager = nullptr;
        }
    }
    const bool deleteObject = self.m_dividerData.destroyWithWindow;
    impl__OnNcDestroy_CWnd__IEAAXXZ(&self);
    if (deleteObject) delete &self;
}

// Symbol: ?OnPaint@CPaneDivider@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CPaneDivider__IEAAXXZ(void* pThis) {
    auto& divider = Divider(pThis);
    CPaintDC target(&divider);
    CRect client;
    ::GetClientRect(divider.m_hWnd, client);
    PaintBuffer buffer(target, client);
    CMFCVisualManager::GetInstance()->OnDrawPaneDivider(buffer.DC(), &divider, client, divider.m_dividerData.bAutoHideMode);
}

// Symbol: ?OnSetCursor@CPaneDivider@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CPaneDivider__IEAAHPEAVCWnd__II_Z(void* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message) {
    const DWORD style = Divider(pThis).m_dividerData.dwDividerStyle;
    if (nHitTest != HTCLIENT || !(style & (horizontalStyle | verticalStyle)))
        return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(&Divider(pThis)));
    const auto& data = openmfc::detail::tabs::Global();
    ::SetCursor(style & horizontalStyle ? data.hcurStretchVert : data.hcurStretch);
    return TRUE;
}

// Symbol: ?OnShowPane@CPaneDivider@@UEAAXPEAVCDockablePane@@H@Z
extern "C" void MS_ABI impl__OnShowPane_CPaneDivider__UEAAXPEAVCDockablePane__H_Z(void* pThis, void* pBar, int bShow) {
    auto& divider = Divider(pThis);
    auto* manager = ManagerOf(divider);
    if (!manager || divider.m_dividerData.bAutoHideMode) return;
    auto* pane = Pane(pBar);
    const BOOL visible = manager->OnShowPane(pane, bShow);
    ::ShowWindow(divider.m_hWnd, bShow || visible ? SW_SHOWNOACTIVATE : SW_HIDE);
    if (bShow) return;
    // The neighbours take the space of the hidden pane.
    BOOL left = FALSE;
    if (auto* container = manager->FindPaneContainer(pane, left)) container->OnShowPane(pane, FALSE);
}

// Symbol: ?OnSize@CPaneDivider@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CPaneDivider__IEAAXIHH_Z(void* pThis, unsigned int nType, int cx, int cy) {
    impl__OnSize_CBasePane__IEAAXIHH_Z(&Divider(pThis), nType, cx, cy);
}

// Symbol: ?ReleaseEmptyPaneContainers@CPaneDivider@@QEAAXXZ
extern "C" void MS_ABI impl__ReleaseEmptyPaneContainers_CPaneDivider__QEAAXXZ(void* pThis) {
    if (auto* manager = ManagerOf(Divider(pThis))) impl__ReleaseEmptyPaneContainers_CPaneContainerManager__QEAAXXZ(manager);
}

// Symbol: ?ReplacePane@CPaneDivider@@UEAAHPEAVCDockablePane@@0@Z
extern "C" int MS_ABI impl__ReplacePane_CPaneDivider__UEAAHPEAVCDockablePane__0_Z(void* pThis, void* pBarToReplace, void* pBarToReplaceWith) {
    auto& divider = Divider(pThis);
    auto* manager = ManagerOf(divider);
    auto* replacement = Pane(pBarToReplaceWith);
    if (!manager || !replacement) return FALSE;
    const BOOL replaced = manager->ReplacePane(Pane(pBarToReplace), replacement);
    impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(replacement, divider.m_hWnd);
    divider.CheckVisibility();
    return replaced;
}

// Symbol: ?RepositionPanes@CPaneDivider@@UEAAXAEAVCRect@@AEAPEAX@Z
extern "C" void MS_ABI impl__RepositionPanes_CPaneDivider__UEAAXAEAVCRect__AEAPEAX_Z(void* pThis, RECT* pRectNew, void** phdwp) {
    auto& divider = Divider(pThis);
    HDWP& positions = Positions(phdwp);
    CRect panes = ToParent(divider, CRect(*pRectNew));
    *pRectNew = Plain(panes);
    const CRect bar = TakeDividerStrip(panes, divider.GetCurrentAlignment(), divider.m_dividerData.nWidth);
    if (positions) positions = ::DeferWindowPos(positions, divider.m_hWnd, nullptr, bar.left, bar.top, bar.Width(), bar.Height(), placeFlags);
    else ::SetWindowPos(divider.m_hWnd, nullptr, bar.left, bar.top, bar.Width(), bar.Height(), placeFlags);
    if (auto* manager = ManagerOf(divider)) {
        manager->ResizePaneContainers(panes, positions);
        CSize minimum(0, 0);
        manager->GetMinSize(minimum);
        if (impl__m_bHandleMinSize_CPane__2HA && (panes.Width() < minimum.cx || panes.Height() < minimum.cy)) {
            // The panes overlap now and have to cover the dividers between them.
            CObList dividers;
            divider.GetPaneDividers(dividers);
            for (auto position = dividers.GetHeadPosition(); position != CObList::POSITION(nullptr);)
                static_cast<CPaneDivider*>(dividers.GetNext(position))->SetWindowPos(
                    reinterpret_cast<const CWnd*>(impl__wndBottom_CWnd__2V1_B), -1, -1, -1, -1,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE, nullptr);
        }
    }
}

// Symbol: ?Serialize@CPaneDivider@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CPaneDivider__UEAAXAEAVCArchive___Z(void* pThis, CArchive& ar) {
    auto& divider = Divider(pThis);
    auto& data = divider.m_dividerData;
    impl__Serialize_CBasePane__UEAAXAEAVCArchive___Z(&divider, ar);
    if (ar.IsStoring()) {
        if (!divider.m_hWnd) AfxThrowInvalidArgException();
        const CRect bounds = ToParent(divider, ScreenRect(divider));
        ar << static_cast<int>(data.nID) << data.nStep;
        ar << static_cast<int>(bounds.left) << static_cast<int>(bounds.top);
        ar << static_cast<int>(bounds.right) << static_cast<int>(bounds.bottom);
        ar << static_cast<int>(::IsWindowVisible(divider.m_hWnd) != FALSE);
        ar << data.dwDividerStyle << data.nWidth << static_cast<int>(data.bDefaultDivider) << data.nMinOffset << data.nMaxOffset;
    } else {
        int id = 0, left = 0, top = 0, right = 0, bottom = 0, visible = 0, isDefault = 0;
        DWORD style = 0;
        ar >> id >> data.nStep >> left >> top >> right >> bottom >> visible;
        ar >> style >> data.nWidth >> isDefault >> data.nMinOffset >> data.nMaxOffset;
        data.bDefaultDivider = isDefault;
        ShareAlignment(divider);
        style = visible ? style | WS_VISIBLE : style & ~static_cast<DWORD>(WS_VISIBLE);
        divider.CreateEx(0, style, RECT{left, top, right, bottom}, data.pParentWndForSerialize, static_cast<UINT>(id), nullptr);
    }
    if (!data.bDefaultDivider) return;
    auto* manager = ManagerOf(divider);
    if (!manager) AfxThrowArchiveException(CArchiveException::generic, nullptr);
    manager->Serialize(ar);
}

void openmfc::detail::LoadSplitPaneDivider(CPaneDivider& divider, CArchive& archive, CWnd& parent, UINT) {
    // The archive repeats the ID in the data of the divider.
    impl__Init_CPaneDivider__QEAAXHPEAVCWnd___Z(&divider, FALSE, &parent);
    divider.Serialize(archive);
}

// Symbol: ?ShowWindow@CPaneDivider@@QEAAXH@Z
extern "C" void MS_ABI impl__ShowWindow_CPaneDivider__QEAAXH_Z(void* pThis, int nCmdShow) {
    if (Divider(pThis).m_hWnd) ::ShowWindow(Divider(pThis).m_hWnd, nCmdShow);
}

// Symbol: ?StopTracking@CPaneDivider@@MEAAXH@Z
extern "C" void MS_ABI impl__StopTracking_CPaneDivider__MEAAXH_Z(void* pThis, int bMoveSlider) {
    auto& divider = Divider(pThis);
    auto& data = divider.m_dividerData;
    if (!data.bCaptured) return;
    const HWND window = divider.m_hWnd;
    DestroyTrackingBar(divider);
    if (bMoveSlider) {
        const CRect bar = ScreenRect(divider);
        CPoint offset(data.rectLastDragRect.left - bar.left, data.rectLastDragRect.top - bar.top);
        divider.Move(offset, TRUE);
        if (!IsAlive(&divider, window)) return;
    }
    if (auto* manager = ManagerOf(divider)) manager->SetResizeMode(FALSE);
    data.bCaptured = false;
    data.rectLastDragRect = {};
    if (::GetCapture() == window) ::ReleaseCapture();
}

// Symbol: ?StoreRecentDockSiteInfo@CPaneDivider@@QEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CPaneDivider__QEAAXPEAVCDockablePane___Z(void* pThis, void* pBar) {
    if (auto* manager = ManagerOf(Divider(pThis))) manager->StoreRecentDockSiteInfo(Pane(pBar));
}

// Symbol: ?StoreRecentTabRelatedInfo@CPaneDivider@@QEAAXPEAVCDockablePane@@0@Z
extern "C" void MS_ABI impl__StoreRecentTabRelatedInfo_CPaneDivider__QEAAXPEAVCDockablePane__0_Z(void* pThis, void* pDockingBar, void* pTabbedBar) {
    auto* manager = ManagerOf(Divider(pThis));
    BOOL left = FALSE;
    if (auto* container = manager ? manager->FindPaneContainer(Pane(pTabbedBar), left) : nullptr)
        openmfc::detail::Virtual<5>(impl__StoreDockInfo_CRecentDockSiteInfo__UEAAXPEAVCPaneContainer__PEAVCDockablePane___Z)(
            static_cast<void*>(&Pane(pDockingBar)->m_recentDockInfo), container, pTabbedBar);
}

LRESULT CPaneDivider::OnCaptureChanged(WPARAM, LPARAM) {
    // A drag goes on without the capture until the button is released over the divider.
    return impl__Default_CWnd__IEAA_JXZ(this);
}

void CPaneDivider::OnCancelMode() {
    impl__OnCancelMode_CPaneDivider__IEAAXXZ(this);
}
int CPaneDivider::OnCreate(CREATESTRUCTW* create) {
    return impl__OnCreate_CPaneDivider__IEAAHPEAUtagCREATESTRUCTW___Z(this, create);
}
void CPaneDivider::OnDestroy() {
    impl__OnDestroy_CPaneDivider__IEAAXXZ(this);
}
BOOL CPaneDivider::OnEraseBkgnd(CDC* dc) {
    return impl__OnEraseBkgnd_CPaneDivider__IEAAHPEAVCDC___Z(this, dc);
}
void CPaneDivider::OnLButtonDown(UINT flags, CPoint) {
    impl__OnLButtonDown_CPaneDivider__IEAAXIVCPoint___Z(this, flags, 0);
}
void CPaneDivider::OnLButtonUp(UINT flags, CPoint) {
    impl__OnLButtonUp_CPaneDivider__IEAAXIVCPoint___Z(this, flags, 0);
}
void CPaneDivider::OnMouseMove(UINT flags, CPoint) {
    impl__OnMouseMove_CPaneDivider__IEAAXIVCPoint___Z(this, flags, 0);
}
void CPaneDivider::OnPaint() {
    impl__OnPaint_CPaneDivider__IEAAXXZ(this);
}
BOOL CPaneDivider::OnSetCursor(CWnd* window, UINT hitTest, UINT message) {
    return impl__OnSetCursor_CPaneDivider__IEAAHPEAVCWnd__II_Z(this, window, hitTest, message);
}
