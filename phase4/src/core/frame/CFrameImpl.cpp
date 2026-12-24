// CFrameImpl: what CFrameWndEx, CMDIFrameWndEx, CMDIChildWndEx and the OLE frames
// have in common. Each of these windows contains one FrameImpl.

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CFullScreenImplSupport.h"
#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/CMFCCustomizeMenuButtonSupport.h"
#include "detail/ClassTables.h"
#include "detail/FeaturePackDockSite.h"
#include "detail/FrameImplSupport.h"
#include "detail/MenuTearOffSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/SettingsStore.h"
#include "detail/VirtualCall.h"

#include <algorithm>
#include <cstring>
#include <memory>
#include <mutex>
#include <new>
#include <vector>

// Exports of other files.
extern "C" CSize* MS_ABI impl__GetSystemBorders_CGlobalUtils__QEAA_AVCSize__PEAVCWnd___Z(CGlobalUtils* pThis, CSize* ret, CWnd* wnd);
extern "C" unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[16];
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" int MS_ABI impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void*);
extern "C" void MS_ABI impl__ResetCheckCompositionFlag_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t*, unsigned int, unsigned int);
extern "C" CObject* MS_ABI impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(CRuntimeClass* pThis);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);

extern "C" void* MS_ABI impl___0CFullScreenImpl__QEAA_PEAVCFrameImpl___Z(void*, void*);
extern "C" void MS_ABI impl__RestoreState_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(void*, void*);
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CFullScreenImpl__QEAAXPEAUtagMINMAXINFO___Z(void*, MINMAXINFO*);

extern "C" void MS_ABI impl__BuildPanesMenu_CDockingManager__QEAAXAEAVCMenu__H_Z(CDockingManager*, CMenu*, int);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager*, CBasePane*, int, int, int, CBasePane*);

extern "C" void* MS_ABI impl___0CMFCCaptionButtonEx__QEAA_I_Z(void* pThis, unsigned int nHit);
extern "C" void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
extern "C" int MS_ABI impl__GetCmdImage_CCommandManager__QEBAHIH_Z(const void*, UINT, BOOL);

extern "C" const CObList* MS_ABI impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ();
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" int MS_ABI impl__LoadLargeIconsState_CMFCToolBar__SAHPEB_W_Z(const wchar_t* lpszProfileName);
extern "C" void MS_ABI impl__RedrawUnderlines_CMFCToolBar__SAXXZ();
extern "C" void MS_ABI impl__SetDefaultMenuResId_CMFCMenuBar__QEAAXI_Z(CMFCMenuBar*, UINT);

extern "C" CMFCPopupMenu* MS_ABI impl__GetSafeActivePopupMenu_CMFCPopupMenu__SAPEAV1_XZ();
extern "C" void* MS_ABI impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(const void* pThis);
extern "C" void* MS_ABI impl__FindMenuWithConnectedFloaty_CMFCPopupMenu__KAPEAV1_XZ();
extern "C" int MS_ABI impl__CheckArea_CMFCPopupMenu__QEBA_AW4MENUAREA_TYPE_1_AEBVCPoint___Z(const void*, const CPoint&);
extern "C" void MS_ABI impl__RemoveAllItems_CMFCPopupMenu__QEAAXXZ(void*);
extern "C" std::int32_t impl__m_bForceMenuFocus_CMFCPopupMenu__1HA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCDropDownListBox__SAPEAUCRuntimeClass__XZ();

extern "C" void MS_ABI impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int bSetFocus);
extern "C" int MS_ABI impl__OnSysKeyDown_CMFCRibbonBar__QEAAHPEAVCFrameWnd___K_J_Z(CMFCRibbonBar*, CFrameWnd*, unsigned long long, long long);
extern "C" int MS_ABI impl__OnSysKeyUp_CMFCRibbonBar__QEAAHPEAVCFrameWnd___K_J_Z(CMFCRibbonBar*, CFrameWnd*, unsigned long long, long long);

extern "C" CSettingsStore* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void*, int, int);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();

// Exports of this file that are used before their definition.
extern "C" CList<CFrameWnd*, CFrameWnd*> impl__m_lstFrames_CFrameImpl__1V__CList_PEAVCFrameWnd__PEAV1___A;
extern "C" void MS_ABI impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(
    void* pThis, void* pMenuPopup, unsigned int uiToolbarID);

namespace tearoff = openmfc::detail;
using openmfc::detail::Virtual;

namespace openmfc::detail::frameimpl {

// Hit codes of the caption buttons (afxcaptionbutton.h).
constexpr UINT hitClose = HTOBJECT;
constexpr UINT hitMaximize = HTHELP + 5;
constexpr UINT hitMinimize = HTHELP + 6;

// The data members are those of the public CFrameImpl.
class FrameImpl {
public:
    explicit FrameImpl(CFrameWnd* frame);
    virtual ~FrameImpl();
    FrameImpl(const FrameImpl&) = delete;
    FrameImpl& operator=(const FrameImpl&) = delete;

    HWND Window() const { return m_pFrame ? m_pFrame->m_hWnd : nullptr; }
    bool OwnsCaption() const;
    // The ribbon takes the place of the caption while it is visible, or while nothing is yet.
    bool RibbonIsCaption() const;
    bool RibbonIsVisible() const { return m_pRibbonBar && (m_pRibbonBar->GetStyle() & WS_VISIBLE); }

    // Caption drawn by the visual manager
    CSize Borders() const;
    CRect CaptionRect() const;
    CMFCCaptionButton* Button(UINT hit) const;
    void CreateButtons();
    void PlaceButtons();
    void UpdateCaption();
    void RedrawButton(CMFCCaptionButton* button);
    void TrackButtons(POINT screen);
    void StopTracking();
    void PressButton();
    void ReleaseButton();
    UINT HitTest(POINT screen) const;
    void ApplyRegion(CSize size);
    void ChangeVisualManager();
    void Repaint() const;

    // User-defined toolbars
    CMFCToolBar* CreateToolBarObject(UINT id) const;
    static void SetUpUserToolBar(CMFCToolBar& bar);
    CMFCToolBar* CreateUserToolBar(const wchar_t* name);
    bool DeleteUserToolBar(CMFCToolBar* bar);
    CMFCToolBar* UserToolBar(int index) const;
    bool HasUserToolBars() const { return m_uiUserToolbarFirst != UINT(-1) && m_uiUserToolbarLast != UINT(-1); }

    void SetMenuBar(CMFCMenuBar* bar);
    void StoreWindowPlacement() const;

    UINT m_uiUserToolbarFirst = UINT(-1);
    UINT m_uiUserToolbarLast = UINT(-1);
    UINT m_nIDDefaultResource = 0;
    UINT m_nHotSysButton = 0;
    UINT m_nHitSysButton = 0;
    UINT m_uiControlbarsMenuEntryID = 0;
    BOOL m_bCaptured = FALSE;
    BOOL m_bIsWindowRgn = FALSE;
    BOOL m_bHasBorder = FALSE;
    BOOL m_bIsMDIChildFrame = FALSE;
    BOOL m_bIsOleInPlaceActive = FALSE;
    BOOL m_bHadCaption = TRUE;
    BOOL m_bLoadDockState = TRUE;
    BOOL m_bViewMenuShowsToolbarsOnly = FALSE;
    BOOL m_bWindowPosChanging = FALSE;
    HMENU m_hDefaultMenu = nullptr;
    CRect m_rectRedraw{0, 0, 0, 0};
    CObList m_listUserDefinedToolbars;
    CObList m_listTearOffToolbars;
    CObList m_lstCaptionSysButtons;
    CString m_strControlBarRegEntry;
    CMFCMenuBar* m_pMenuBar = nullptr;
    CFrameWnd* m_pFrame;
    CDockingManager* m_pDockManager = nullptr;
    S_Cfullscreenimpl m_FullScreenMgr{};
    CRuntimeClass* m_pCustomUserToolBarRTC = RUNTIME_CLASS(CMFCToolBar);
    CMFCRibbonBar* m_pRibbonBar = nullptr;
    CWnd* m_pRibbonStatusBar = nullptr;
};
static_assert(offsetof(FrameImpl, m_uiControlbarsMenuEntryID) == 0x1c);
static_assert(offsetof(FrameImpl, m_hDefaultMenu) == 0x48);
static_assert(offsetof(FrameImpl, m_listUserDefinedToolbars) == 0x60);
static_assert(offsetof(FrameImpl, m_pMenuBar) == 0x110);
static_assert(offsetof(FrameImpl, m_pFrame) == 0x118);
static_assert(offsetof(FrameImpl, m_FullScreenMgr) == 0x128);
static_assert(offsetof(FrameImpl, m_pRibbonBar) == 0x180);
static_assert(sizeof(FrameImpl) == 0x190);

FrameImpl& Impl(void* impl) { return *static_cast<FrameImpl*>(impl); }
const FrameImpl& Impl(const void* impl) { return *static_cast<const FrameImpl*>(impl); }

// Every live FrameImpl, to find the one of a frame or a menu bar.
std::mutex framesMutex;
std::vector<FrameImpl*>& Instances() {
    static std::vector<FrameImpl*> instances;
    return instances;
}

template<class Test>
FrameImpl* FindInstance(Test test) {
    std::lock_guard<std::mutex> lock(framesMutex);
    for (auto* impl : Instances())
        if (test(*impl)) return impl;
    return nullptr;
}

FrameImpl* FindImpl(const CFrameWnd* frame) {
    return FindInstance([frame](const FrameImpl& impl) { return impl.m_pFrame == frame; });
}

// A copy, because the elements can disappear while they are used.
template<class Element>
std::vector<Element*> Elements(const CObList& list) {
    std::vector<Element*> elements;
    for (auto position = list.GetHeadPosition(); position.pNode;)
        elements.push_back(static_cast<Element*>(list.GetNext(position)));
    return elements;
}

POINT PointFrom(long long packed) {
    return POINT{static_cast<LONG>(packed), static_cast<LONG>(packed >> 32)};
}

CString TextOf(const CWnd& window) {
    CString text;
    const int length = ::GetWindowTextLengthW(window.m_hWnd);
    ::GetWindowTextW(window.m_hWnd, text.GetBuffer(length + 1), length + 1);
    text.ReleaseBuffer();
    return text;
}

// Members of AFX_GLOBAL_DATA (afxglobals.h).
constexpr size_t underlineShortcuts = 636;
constexpr size_t shellAutohideBars = 676;

int& GlobalData(size_t offset) {
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (!*reinterpret_cast<int*>(data)) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        *reinterpret_cast<int*>(data) = TRUE;
    }
    return *reinterpret_cast<int*>(data + offset);
}

CWinAppEx* App() {
    auto* app = AfxGetApp();
    return app && app->IsKindOf(RUNTIME_CLASS(CWinAppEx)) ? static_cast<CWinAppEx*>(app) : nullptr;
}

template<class Class>
Class* PermanentWindow(HWND window) {
    auto* object = window ? static_cast<CWnd*>(CWnd::FromHandlePermanent(window)) : nullptr;
    return object && object->IsKindOf(RUNTIME_CLASS(Class)) ? static_cast<Class*>(object) : nullptr;
}

FrameImpl::FrameImpl(CFrameWnd* frame) : m_pFrame(frame) {
    m_bIsMDIChildFrame = frame->IsKindOf(RUNTIME_CLASS(CMDIChildWnd));
    impl___0CFullScreenImpl__QEAA_PEAVCFrameImpl___Z(&m_FullScreenMgr, this);
    std::lock_guard<std::mutex> lock(framesMutex);
    Instances().push_back(this);
}

FrameImpl::~FrameImpl() {
    for (auto* bar : Elements<CMFCToolBar>(m_listUserDefinedToolbars)) delete bar;
    const auto torn = Elements<CBasePane>(m_listTearOffToolbars);
    m_listTearOffToolbars.RemoveAll();
    for (auto* bar : torn) delete bar;
    for (auto* button : Elements<CMFCCaptionButton>(m_lstCaptionSysButtons)) delete button;
    impl___1CFullScreenImpl__UEAA_XZ(&m_FullScreenMgr);
    std::lock_guard<std::mutex> lock(framesMutex);
    auto& instances = Instances();
    instances.erase(std::remove(instances.begin(), instances.end(), this), instances.end());
}

bool FrameImpl::OwnsCaption() const {
    return !m_bIsOleInPlaceActive && CMFCVisualManager::GetInstance()->IsOwnerDrawCaption();
}

bool FrameImpl::RibbonIsCaption() const {
    return m_pRibbonBar && m_pRibbonBar->m_bReplaceFrameCaption &&
        (::IsWindowVisible(m_pRibbonBar->m_hWnd) || !::IsWindowVisible(Window()));
}

// ---- caption ---------------------------------------------------------------

CSize FrameImpl::Borders() const {
    CSize size;
    impl__GetSystemBorders_CGlobalUtils__QEAA_AVCSize__PEAVCWnd___Z(
        reinterpret_cast<CGlobalUtils*>(impl__afxGlobalUtils__3VCGlobalUtils__A), &size, m_pFrame);
    return size;
}

// Caption, buttons and hit tests have their origin at the outer corner of the frame, moved by
// the client edge if there is one. The caption lies outside of the client area.
CRect FrameImpl::CaptionRect() const {
    const HWND window = Window();
    RECT frame{};
    ::GetWindowRect(window, &frame);
    ::MapWindowPoints(nullptr, window, reinterpret_cast<POINT*>(&frame), 2);
    const int height = ::GetSystemMetrics(SM_CYCAPTION);
    if (::IsIconic(window)) {
        const int border = ::GetSystemMetrics(SM_CYSIZEFRAME);
        return CRect(frame.left, frame.top + border, frame.right - border, frame.top + height);
    }
    if (!::IsZoomed(window)) {
        const CSize borders = Borders();
        frame.left += 2 * borders.cx;
        frame.top += 2 * borders.cy;
    }
    frame.top += height;
    return CRect(frame.left, frame.top, frame.right, frame.top + height);
}

UINT FrameImpl::HitTest(POINT point) const {
    if (!OwnsCaption() || RibbonIsCaption()) return HTNOWHERE;
    const HWND window = Window();
    ::ScreenToClient(window, &point);
    const CSize borders = Borders();
    point.x += borders.cx;
    point.y += borders.cy;
    if (!::IsIconic(window)) point.y += ::GetSystemMetrics(SM_CYCAPTION);

    for (auto* button : Elements<CMFCCaptionButton>(m_lstCaptionSysButtons))
        if (::PtInRect(button->GetRect(), point)) return button->m_nHit;
    CRect caption = CaptionRect();
    if (!::PtInRect(caption, point)) return HTNOWHERE;
    const int icon = ::GetSystemMetrics(SM_CYCAPTION) + 2 * borders.cx;
    return point.x < caption.left + icon ? HTSYSMENU : HTCAPTION;
}

CMFCCaptionButton* FrameImpl::Button(UINT hit) const {
    for (auto* button : Elements<CMFCCaptionButton>(m_lstCaptionSysButtons))
        if (button->m_nHit == hit) return button;
    return nullptr;
}

// From right to left. They are created only once.
void FrameImpl::CreateButtons() {
    const DWORD style = m_pFrame->GetStyle();
    if (!m_lstCaptionSysButtons.IsEmpty() || !(style & WS_SYSMENU)) return;
    const auto add = [this](UINT hit) {
        constexpr size_t size = sizeof(CMFCCaptionButton) + sizeof(CRect);
        m_lstCaptionSysButtons.AddTail(static_cast<CObject*>(
            impl___0CMFCCaptionButtonEx__QEAA_I_Z(::operator new(size), hit)));
    };
    add(hitClose);
    if (style & WS_MAXIMIZEBOX) add(hitMaximize);
    if (style & WS_MINIMIZEBOX) add(hitMinimize);
}

struct CaptionButtonEx : CMFCCaptionButton {
    CRect bounds;
};
static_assert(offsetof(CaptionButtonEx, bounds) == 0x38);

void FrameImpl::PlaceButtons() {
    const CRect caption = CaptionRect();
    const CSize wanted = CMFCVisualManager::GetInstance()->GetNcBtnSize(FALSE);
    const int height = (std::min)(static_cast<int>(wanted.cy), caption.Height() - 2);
    const int top = caption.top + (std::max)(0, (caption.Height() - height) / 2);
    int right = caption.right;
    for (auto* button : Elements<CaptionButtonEx>(m_lstCaptionSysButtons)) {
        button->bounds = CRect(right - wanted.cx, top, right, top + height);
        right -= wanted.cx;
    }
}

void FrameImpl::Repaint() const {
    ::RedrawWindow(Window(), nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOCHILDREN);
}

void FrameImpl::UpdateCaption() {
    if (!OwnsCaption()) return;
    CreateButtons();
    PlaceButtons();
    Repaint();
}

void FrameImpl::RedrawButton(CMFCCaptionButton* button) {
    if (!button) return;
    m_rectRedraw = button->GetRect();
    ::SendMessageW(Window(), WM_NCPAINT, 0, 0);
    m_rectRedraw.SetRectEmpty();
}

void FrameImpl::TrackButtons(POINT screen) {
    const UINT hit = HitTest(screen);
    auto* button = Button(hit);
    const UINT previous = m_nHotSysButton;
    const UINT hot = button && button->m_bEnabled ? hit : 0;
    if (hot == previous) return;

    m_nHotSysButton = hot;
    if (button) {
        button->m_bFocused = hot != 0;
        RedrawButton(button);
    }
    if (hot && !::GetCapture()) ::SetCapture(Window());
    if (auto* old = Button(previous)) {
        old->m_bFocused = FALSE;
        RedrawButton(old);
    }
    if (!hot && !m_nHitSysButton) ::ReleaseCapture();
}

void FrameImpl::StopTracking() {
    if (!m_nHitSysButton && !m_nHotSysButton) return;
    ::ReleaseCapture();
    if (m_nHitSysButton) {
        auto* button = Button(m_nHitSysButton);
        m_nHitSysButton = 0;
        if (button) {
            button->m_bPushed = FALSE;
            RedrawButton(button);
        }
    }
    if (m_nHotSysButton) {
        auto* button = Button(m_nHotSysButton);
        m_nHotSysButton = 0;
        if (button) {
            button->m_bFocused = FALSE;
            RedrawButton(button);
        }
    }
}

void FrameImpl::PressButton() {
    auto* button = m_nHotSysButton ? Button(m_nHotSysButton) : nullptr;
    if (!button) return;
    m_nHitSysButton = m_nHotSysButton;
    button->m_bPushed = TRUE;
    RedrawButton(button);
}

void FrameImpl::ReleaseButton() {
    if (!m_nHitSysButton) return;
    const HWND window = Window();
    WPARAM command = 0;
    if (m_nHitSysButton == m_nHotSysButton) {
        switch (m_nHitSysButton) {
        case hitClose: command = SC_CLOSE; break;
        case hitMaximize: command = ::IsZoomed(window) ? SC_RESTORE : SC_MAXIMIZE; break;
        case hitMinimize: command = ::IsIconic(window) ? SC_RESTORE : SC_MINIMIZE; break;
        }
    }
    StopTracking();
    if (command) ::PostMessageW(window, WM_SYSCOMMAND, command, 0);
}

void FrameImpl::ApplyRegion(CSize size) {
    m_bIsWindowRgn = CMFCVisualManager::GetInstance()->OnSetWindowRegion(m_pFrame, size);
}

void FrameImpl::ChangeVisualManager() {
    const HWND window = Window();
    if (RibbonIsCaption()) {
        m_pRibbonBar->RecalcLayout();
        return;
    }
    RECT bounds{};
    ::GetWindowRect(window, &bounds);
    const CSize size(bounds.right - bounds.left, bounds.bottom - bounds.top);
    const bool border = m_bHasBorder && !m_bIsMDIChildFrame;
    if (OwnsCaption()) {
        const BOOL changing = m_bWindowPosChanging;
        m_bWindowPosChanging = TRUE;    // the region is set once, below
        if (border) CWnd::ModifyStyle(window, WS_BORDER, 0, SWP_FRAMECHANGED);
        m_bWindowPosChanging = changing;
        ApplyRegion(size);
        UpdateCaption();
        return;
    }
    if (border) CWnd::ModifyStyle(window, 0, WS_BORDER, SWP_FRAMECHANGED);
    if (m_bIsWindowRgn) {
        m_bIsWindowRgn = FALSE;
        ::SetWindowRgn(window, nullptr, TRUE);
    }
    // The change of the size makes everything in the frame move to its new place.
    constexpr UINT flags = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED;
    ::SetWindowPos(window, nullptr, 0, 0, size.cx + 1, size.cy + 1, flags);
    ::SetWindowPos(window, nullptr, 0, 0, size.cx, size.cy, flags);
}

// ---- user-defined toolbars -------------------------------------------------

CMFCToolBar* FrameImpl::CreateToolBarObject(UINT id) const {
    auto* object = impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(m_pCustomUserToolBarRTC);
    if (!object) return nullptr;
    if (!object->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) {
        delete object;
        return nullptr;
    }
    auto* bar = static_cast<CMFCToolBar*>(object);
    if (bar->Create(m_pFrame, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_HIDE_INPLACE, id)) return bar;
    delete bar;
    return nullptr;
}

void FrameImpl::SetUpUserToolBar(CMFCToolBar& bar) {
    bar.SetPaneStyle(bar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);
    bar.EnableDocking(CBRS_ALIGN_ANY);
}

UINT FreeControlBarID(UINT first, UINT last, const CObList& bars) {
    if (first == UINT(-1) || last == UINT(-1)) return 0;
    const auto used = Elements<CWnd>(bars);
    for (UINT id = first; id <= last; ++id) {
        const auto usesID = [id](const CWnd* bar) { return bar && UINT(bar->GetDlgCtrlID()) == id; };
        if (std::none_of(used.begin(), used.end(), usesID)) return id;
        if (id == UINT(-1)) break;
    }
    return 0;
}

CMFCToolBar* FrameImpl::CreateUserToolBar(const wchar_t* name) {
    if (!name) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return nullptr;
    }
    const UINT id = FreeControlBarID(m_uiUserToolbarFirst, m_uiUserToolbarLast, m_listUserDefinedToolbars);
    if (!id) {
        constexpr UINT tooManyToolbars = 16243;
        CString format, message;
        format.LoadStringW(tooManyToolbars);
        message.Format(format, m_uiUserToolbarLast - m_uiUserToolbarFirst + 1);
        impl__AfxMessageBox__YAHPEB_WII_Z(message, MB_OK | MB_ICONINFORMATION, 0);
        return nullptr;
    }
    auto* bar = CreateToolBarObject(id);
    if (!bar) return nullptr;
    bar->SetWindowTextW(name);
    SetUpUserToolBar(*bar);
    m_listUserDefinedToolbars.AddTail(bar);
    const CPoint center(::GetSystemMetrics(SM_CXFULLSCREEN) / 2, ::GetSystemMetrics(SM_CYFULLSCREEN) / 2);
    bar->FloatPane(CRect(center.x, center.y, center.x, center.y), AFX_DOCK_METHOD(0), true);
    m_pFrame->RecalcLayout(TRUE);
    return bar;
}

bool FrameImpl::DeleteUserToolBar(CMFCToolBar* bar) {
    const auto position = bar ? m_listUserDefinedToolbars.Find(bar) : CObList::POSITION(nullptr);
    if (!position.pNode) return false;
    bar->RemoveStateFromRegistry(m_strControlBarRegEntry, -1, UINT(-1));
    m_listUserDefinedToolbars.RemoveAt(position);

    if (auto* site = bar->GetParentDockSite()) site->RemovePane(bar, AFX_DOCK_METHOD(0));
    else if (auto* mini = bar->GetParentMiniFrame(TRUE)) mini->RemovePane(bar, FALSE, FALSE);
    if (m_pDockManager)
        impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
            m_pDockManager, bar, FALSE, FALSE, FALSE, nullptr);
    bar->DestroyWindow();
    delete bar;
    m_pFrame->RecalcLayout(TRUE);
    return true;
}

CMFCToolBar* FrameImpl::UserToolBar(int index) const {
    const auto bars = Elements<CMFCToolBar>(m_listUserDefinedToolbars);
    return index >= 0 && size_t(index) < bars.size() ? bars[index] : nullptr;
}

// ---- menu bar and window placement -----------------------------------------

void FrameImpl::SetMenuBar(CMFCMenuBar* bar) {
    if (!bar || m_pMenuBar) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    m_pMenuBar = bar;
    impl__SetDefaultMenuResId_CMFCMenuBar__QEAAXI_Z(bar, m_nIDDefaultResource);
    m_hDefaultMenu = ::GetMenu(Window());
    if (m_hDefaultMenu) m_pFrame->SetMenu(nullptr);
    bar->OnDefaultMenuLoaded(m_hDefaultMenu);
    bar->CreateFromMenu(m_hDefaultMenu, TRUE, FALSE);
}

void FrameImpl::StoreWindowPlacement() const {
    WINDOWPLACEMENT placement{sizeof(placement)};
    auto* app = App();
    if (!app || !::GetWindowPlacement(Window(), &placement)) return;
    if (placement.showCmd == SW_SHOWMINIMIZED) placement.showCmd = SW_SHOWNORMAL;
    // The normal position is relative to the work area.
    RECT work{};
    ::SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    CRect bounds(placement.rcNormalPosition);
    ::OffsetRect(bounds, work.left, work.top);
    app->StoreWindowPlacement(bounds, placement.flags, placement.showCmd);
}

// ---- popup menus -----------------------------------------------------------

CMFCPopupMenu* ActivePopup() {
    return impl__GetSafeActivePopupMenu_CMFCPopupMenu__SAPEAV1_XZ();
}

CMFCPopupMenu* ParentPopup(const CMFCPopupMenu* popup) {
    return static_cast<CMFCPopupMenu*>(impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(popup));
}

CMFCPopupMenu* RootPopup(CMFCPopupMenu* popup) {
    while (auto* parent = ParentPopup(popup)) popup = parent;
    return popup;
}

// The toolbar or menu bar that opened the menu.
CMFCToolBar* ParentToolBar(CMFCPopupMenu* popup) {
    auto* button = RootPopup(popup)->m_pParentBtn;
    auto* window = button ? button->m_pWndParent : nullptr;
    return window && window->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ? static_cast<CMFCToolBar*>(window) : nullptr;
}

enum class Area { Outside, Shadow, Inside };

Area AreaAt(const CMFCPopupMenu* popup, const POINT& screen) {
    // MENUAREA_TYPE of the public CMFCPopupMenu.
    switch (impl__CheckArea_CMFCPopupMenu__QEBA_AW4MENUAREA_TYPE_1_AEBVCPoint___Z(popup, CPoint(screen.x, screen.y))) {
    case 1: case 2: return Area::Shadow;
    case 4: return Area::Outside;
    default: return Area::Inside;
    }
}

// Whether the point belongs to an open menu, or to the mini toolbar that is shown next to it.
bool MenusContain(CMFCPopupMenu* popup, const POINT& screen) {
    for (auto* menu = popup; menu; menu = ParentPopup(menu)) {
        if (AreaAt(menu, screen) != Area::Outside) return true;
        RECT floaty{};
        if (menu->m_hwndConnectedFloaty && ::GetWindowRect(menu->m_hwndConnectedFloaty, &floaty) &&
            ::PtInRect(&floaty, screen)) return true;
    }
    if (!popup->IsRibbonMiniToolBar()) return false;
    const auto* menu = static_cast<CMFCPopupMenu*>(impl__FindMenuWithConnectedFloaty_CMFCPopupMenu__KAPEAV1_XZ());
    return menu && AreaAt(menu, screen) != Area::Outside;
}

bool OpenedFrom(const CMFCPopupMenu& popup, const POINT& screen) {
    CWnd* window = nullptr;
    CRect bounds(0, 0, 0, 0);
    if (auto* button = popup.m_pParentBtn) {
        window = button->m_pWndParent;
        bounds = button->m_rect;
    } else if (auto* element = popup.m_pParentRibbonElement) {
        window = element->GetParentWnd();
        bounds = element->rect;
    }
    if (!window || !::IsWindow(window->m_hWnd)) return false;
    ::MapWindowPoints(window->m_hWnd, nullptr, reinterpret_cast<POINT*>(static_cast<RECT*>(bounds)), 2);
    return ::PtInRect(bounds, screen) != FALSE;
}

void Close(const CMFCPopupMenu* popup) {
    ::SendMessageW(popup->m_hWnd, WM_CLOSE, 0, 0);
}

// Keys typed into a control on a toolbar belong to the control.
bool ToolBarControlHasFocus() {
    const HWND focus = ::GetFocus();
    for (HWND parent = focus ? ::GetParent(focus) : nullptr; parent; parent = ::GetParent(parent))
        if (PermanentWindow<CMFCToolBar>(parent)) return true;
    return false;
}

bool KeyPressed(UINT key, BOOL* accelerators) {
    if (accelerators) *accelerators = TRUE;
    auto* popup = ActivePopup();
    if (!popup) {
        if (accelerators && ToolBarControlHasFocus()) *accelerators = FALSE;
        return false;
    }
    if (popup->IsRibbonMiniToolBar()) {
        Close(popup);
        return false;
    }
    // The control that shows a drop-down list wants the key as well.
    const bool list = popup->IsKindOf(impl__GetThisClass_CMFCDropDownListBox__SAPEAUCRuntimeClass__XZ()) != FALSE;
    ::SendMessageW(popup->m_hWnd, WM_KEYDOWN, key, 0);
    return !list;
}

bool MouseClicked(const FrameImpl* impl, POINT screen) {
    auto* popup = ActivePopup();
    if (!popup || impl__m_bCustomizeMode_CMFCToolBar__1HA) return false;
    if (AreaAt(popup, screen) == Area::Shadow) {
        Close(popup);
        return true;
    }
    if (MenusContain(popup, screen)) return false;
    if (OpenedFrom(*popup, screen)) {
        Close(popup);
        return true;
    }
    popup->DefaultMouseClickOnClose();
    auto* bar = ParentToolBar(popup);
    if (!bar && impl && impl->m_pMenuBar && ::GetFocus() == impl->m_pMenuBar->m_hWnd) bar = impl->m_pMenuBar;
    const HWND barWindow = bar ? bar->m_hWnd : nullptr;
    Close(RootPopup(popup));
    if (barWindow && PermanentWindow<CMFCToolBar>(barWindow) == bar) bar->Deactivate();
    return false;
}

bool MouseMoved(POINT screen) {
    auto* popup = ActivePopup();
    if (!popup || impl__m_bCustomizeMode_CMFCToolBar__1HA || MenusContain(popup, screen)) return false;
    if (auto* bar = ParentToolBar(popup)) {
        POINT point = screen;
        ::ScreenToClient(bar->m_hWnd, &point);
        if (bar->HitTest(CPoint(point.x, point.y)) >= 0) return false;
    }
    return true;
}

bool WheelTurned(WPARAM wParam, LPARAM lParam) {
    auto* popup = ActivePopup();
    if (!popup) return false;
    if (popup->IsRibbonMiniToolBar()) Close(popup);
    else if (popup->IsScrollUpAvailable() || popup->IsScrollDnAvailable())
        ::SendMessageW(popup->m_hWnd, WM_MOUSEWHEEL, wParam, lParam);
    return true;
}
}

using namespace openmfc::detail::frameimpl;

// ---- quick customization of a toolbar --------------------------------------

using namespace openmfc::detail::cmfccustomizemenubutton;

namespace {
constexpr UINT separatorStyle = TBSTYLE_SEP;    // TBBS_SEPARATOR
constexpr UINT customizeItemID = UINT(-20);    // AFX_CUSTOMIZE_INTERNAL_ID
constexpr UINT resetItemIndex = 17016;         // ID_AFXBARRES_TOOLBAR_RESET_PROMT
constexpr UINT resetToolbarText = 16300;       // IDS_AFXBARRES_RESET_TOOLBAR
constexpr UINT newMenuText = 16014;            // IDS_AFXBARRES_NEW_MENU

// The menu of a customize button has a submenu, "Add or Remove Buttons", with a pane for each
// toolbar. The only command of a pane that is still closed has the ID of the toolbar as its text.
CMFCToolBar* CustomizedToolBar(const CMFCPopupMenu* popup) {
    const auto* item = popup ? popup->m_pParentBtn : nullptr;
    const auto* middle = item && !item->m_listCommands.IsEmpty() ? ParentPopup(popup) : nullptr;
    const auto* root = middle ? ParentPopup(middle) : nullptr;
    auto* button = root ? openmfc::detail::cmfccustomizebutton::AsCustomizeButton(root->m_pParentBtn) : nullptr;
    auto* bar = button ? button->m_pToolbar : nullptr;
    auto* brother = bar ? bar->m_pBrotherToolBar : nullptr;
    if (!brother) return bar;
    const auto* command = static_cast<const CMFCToolBarButton*>(item->m_listCommands.GetHead());
    return command && ::wcstoul(command->m_strText, nullptr, 10) == static_cast<unsigned long>(brother->GetDlgCtrlID())
        ? brother : bar;
}

BOOL ShowInPlacePane(CFrameWnd* frame, CMFCPopupMenu* popup, UINT toolbarID) {
    impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(
        FindImpl(frame), popup, toolbarID);
    return TRUE;
}

BOOL ShowCustomizePane(CFrameWnd* frame, CMFCPopupMenu* popup, UINT toolbarID) {
    if (!frame) return FALSE;
    if (frame->IsKindOf(RUNTIME_CLASS(CFrameWndEx)))
        return static_cast<CFrameWndEx*>(frame)->OnShowCustomizePane(popup, toolbarID);
    if (frame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
        return static_cast<CMDIFrameWndEx*>(frame)->OnShowCustomizePane(popup, toolbarID);
    if (frame->IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
        frame->IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ()))
        return Virtual<126>(ShowInPlacePane)(frame, popup, toolbarID);
    return FALSE;
}

bool IsSeparator(const CMFCToolBarButton& button) { return (button.m_nStyle & separatorStyle) != 0; }

void InsertButtonItem(CMFCPopupMenu& popup, const CMFCToolBarButton& button, UINT index) {
    CZMenuButton item(button.m_nID ? button.m_nID : customizeItemID, nullptr, button.GetImage(),
                      button.m_strText, button.m_bUserButton);
    item.SetItemIndex(index, TRUE, FALSE);
    popup.InsertItem(item);
}
}

void openmfc::detail::cmfccustomizemenubutton::PopulateQuickCustomizePane(
    CMFCPopupMenu& popup, CMFCToolBar& toolbar, void* frameImpl) {
    impl__m_pWndToolBar_CMFCCustomizeMenuButton__1PEAVCMFCToolBar__EA = &toolbar;
    impl__RemoveAllItems_CMFCPopupMenu__QEAAXXZ(&popup);
    PresentCommands().Clear();
    for (int i = 0; i < toolbar.GetCount(); ++i) {
        const auto* button = toolbar.GetButton(i);
        if (!button || button == toolbar.m_pCustomizeBtn || IsSeparator(*button)) continue;
        PresentCommands().Add(static_cast<int>(button->m_nID), TRUE);
        InsertButtonItem(popup, *button, i);
    }
    auto* frame = frameImpl ? Impl(frameImpl).m_pFrame
                            : impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(&toolbar);
    ShowCustomizePane(frame, &popup, toolbar.m_uiOriginalResID);

    CString text;
    text.LoadStringW(resetToolbarText);
    CZMenuButton reset(customizeItemID, nullptr, -1, text, FALSE);
    reset.SetItemIndex(resetItemIndex, TRUE, FALSE);
    popup.InsertSeparator();
    popup.InsertItem(reset);
}

// ---- torn-off menus --------------------------------------------------------

namespace {
// Section of a pane, and value with the bars that this library tears off itself.
// Such a bar is more than a toolbar with buttons, so it has a format of its own.
constexpr wchar_t tearOffSection[] = L"ControlBars-TearOff";
constexpr wchar_t tornMenusValue[] = L"Menus";
constexpr UINT tornMenusVersion = 1;
constexpr UINT maxTornMenus = 1000;

struct StoreHolder {
    explicit StoreHolder(BOOL readOnly)
        : store(impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(this, FALSE, readOnly)) {}
    ~StoreHolder() { delete owned; }
    StoreHolder(const StoreHolder&) = delete;
    StoreHolder& operator=(const StoreHolder&) = delete;
    CSettingsStore* operator->() const { return store; }

    // The members of the public CSettingsStoreSP.
    CObject* owned = nullptr;
    DWORD_PTR userData = 0;
    CSettingsStore* store;
};

void SavePane(CBasePane& pane, const CString& section, int index) {
    pane.SaveState(section, index, UINT(-1));
    CString path;
    path.Format(L"%s-%d", section.GetString(), index);
    StoreHolder store(FALSE);
    if (!store->CreateKey(path)) return;
    store->Write(L"ID", static_cast<int>(pane.GetDlgCtrlID()));
    store->Write(L"Name", TextOf(pane).GetString());
    store->Write(L"State", static_cast<CObject&>(pane));
}

void RemovePanesFrom(const CString& section, int index) {
    for (;; ++index) {
        CString path;
        path.Format(L"%s-%d", section.GetString(), index);
        StoreHolder store(FALSE);
        if (!store->Open(path)) return;
        store->Close();
        if (!store->DeleteKey(path)) return;
    }
}

void SaveTornMenus(const std::vector<tearoff::TearOffToolbarProfile>& menus, const CString& section) {
    StoreHolder store(FALSE);
    if (!store->CreateKey(section)) return;
    if (menus.empty()) {
        store->DeleteValue(tornMenusValue);
        return;
    }
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        archive << tornMenusVersion << static_cast<UINT>(menus.size());
        for (const auto& menu : menus) tearoff::WriteTearOffToolbar(archive, menu);
        archive.Close();
    }
    std::vector<BYTE> bytes(static_cast<size_t>(file.GetLength()));
    file.Seek(0, CFile::begin);
    file.Read(bytes.data(), static_cast<UINT>(bytes.size()));
    store->Write(tornMenusValue, bytes.data(), static_cast<UINT>(bytes.size()));
}

std::vector<tearoff::TearOffToolbarProfile> LoadTornMenus(const CString& section) {
    std::vector<tearoff::TearOffToolbarProfile> menus;
    StoreHolder store(TRUE);
    BYTE* data = nullptr;
    UINT size = 0;
    if (!store->Open(section) || !store->Read(tornMenusValue, &data, &size) || !data) return menus;
    std::unique_ptr<BYTE[]> bytes(data);
    try {
        CMemFile file(bytes.get(), size);
        CArchive archive(&file, CArchive::load);
        UINT version = 0, count = 0;
        archive >> version >> count;
        if (version != tornMenusVersion || count > maxTornMenus) return menus;
        while (count--) {
            tearoff::TearOffToolbarProfile menu;
            if (!tearoff::ReadTearOffToolbar(archive, menu)) break;
            menus.push_back(std::move(menu));
        }
    } catch (CException* damaged) {
        damaged->Delete();
    }
    return menus;
}

CString TearOffPath() {
    auto* app = App();
    CString path = app ? app->GetRegSectionPath() : CString();
    path += tearOffSection;
    return path;
}

void CloseTornMenus(FrameImpl& impl) {
    for (auto* bar : Elements<CBasePane>(impl.m_listTearOffToolbars)) {
        const auto position = impl.m_listTearOffToolbars.Find(bar);
        if (!position.pNode) continue;    // gone together with another one
        impl.m_listTearOffToolbars.RemoveAt(position);
        const bool deletesItself = bar->m_hWnd && tearoff::IsManagedTearOffToolbar(*bar);
        bar->UndockPane(TRUE);
        bar->DestroyWindow();
        if (!deletesItself) delete bar;
    }
}
}

void* openmfc::detail::FindTearOffFrameImpl(const CFrameWnd* frame) {
    return frame ? FindImpl(frame) : nullptr;
}

void openmfc::detail::TrackTearOffToolbar(CFrameWnd& frame, CBasePane& pane, bool add) {
    auto* impl = FindImpl(&frame);
    if (!impl) return;
    auto& bars = impl->m_listTearOffToolbars;
    const auto position = bars.Find(&pane);
    if (add && !position.pNode) bars.AddTail(&pane);
    if (!add && position.pNode) bars.RemoveAt(position);
}

// ---- access for other files ------------------------------------------------

namespace openmfc::detail::frame {
CFrameWnd* GetOwner(const void* impl) { return impl ? Impl(impl).m_pFrame : nullptr; }
CMFCRibbonBar* GetRibbon(const void* impl) { return impl ? Impl(impl).m_pRibbonBar : nullptr; }
CMFCMenuBar* GetMenuBar(const void* impl) { return impl ? Impl(impl).m_pMenuBar : nullptr; }
UINT GetPaneMenuID(const void* impl) { return impl ? Impl(impl).m_uiControlbarsMenuEntryID : 0; }

bool HasVisibleMenuBar(const void* impl) {
    const auto* bar = GetMenuBar(impl);
    return bar && (bar->GetStyle() & WS_VISIBLE);
}

bool HasOwnerDrawnCaption(const void* impl) { return impl && Impl(impl).OwnsCaption(); }
bool IsFullScreen(const void* impl) { return impl && Impl(impl).m_FullScreenMgr.m_bFullScreen; }

void SetBorder(void* impl, BOOL border) {
    if (impl) Impl(impl).m_bHasBorder = border;
}

void ApplyFullScreenBounds(void* impl, MINMAXINFO* bounds) {
    if (impl) impl__OnGetMinMaxInfo_CFullScreenImpl__QEAAXPEAUtagMINMAXINFO___Z(&Impl(impl).m_FullScreenMgr, bounds);
}

void AttachMenuBar(CWnd* parent, CMFCMenuBar* bar) {
    if (auto* impl = FindInstance([parent](const FrameImpl& each) { return each.m_pFrame == parent; }))
        if (impl->m_pMenuBar != bar) impl->SetMenuBar(bar);    // Create and CreateEx both report the bar
}

void DetachMenuBar(CMFCMenuBar* bar) {
    if (auto* impl = FindInstance([bar](const FrameImpl& each) { return each.m_pMenuBar == bar; }))
        impl->m_pMenuBar = nullptr;
}

void ReplaceDefaultMenu(CMFCMenuBar* bar, HMENU menu) {
    if (auto* impl = FindInstance([bar](const FrameImpl& each) { return each.m_pMenuBar == bar; }))
        impl->m_hDefaultMenu = menu;
}

BOOL SetMenu(void* impl, HMENU menu, bool removeFrameMenu) {
    auto* bar = GetMenuBar(impl);
    if (!bar) return FALSE;
    if (removeFrameMenu) Impl(impl).m_pFrame->SetMenu(nullptr);
    bar->CreateFromMenu(menu ? menu : Impl(impl).m_hDefaultMenu, FALSE, FALSE);
    return TRUE;
}
}

extern "C" void MS_ABI openmfc_CFrameImpl_SetDockManager(void* pFrameImpl, CDockingManager* pDockManager) {
    if (pFrameImpl) Impl(pFrameImpl).m_pDockManager = pDockManager;
}
extern "C" void MS_ABI openmfc_CFrameImpl_SetRibbonBar(void* pFrameImpl, CMFCRibbonBar* pRibbonBar) {
    if (pFrameImpl) Impl(pFrameImpl).m_pRibbonBar = pRibbonBar;
}
extern "C" void MS_ABI openmfc_CFrameImpl_SetRibbonStatusBar(void* pFrameImpl, CWnd* pRibbonStatusBar) {
    if (pFrameImpl) Impl(pFrameImpl).m_pRibbonStatusBar = pRibbonStatusBar;
}
extern "C" void MS_ABI openmfc_CFrameImpl_SetDefaultResourceID(void* pFrameImpl, UINT nIDDefaultResource) {
    if (pFrameImpl) Impl(pFrameImpl).m_nIDDefaultResource = nIDDefaultResource;
}
extern "C" void MS_ABI openmfc_CFrameImpl_SetOleInPlaceActive(void* pFrameImpl, BOOL bActive, BOOL bHadCaption) {
    if (!pFrameImpl) return;
    Impl(pFrameImpl).m_bIsOleInPlaceActive = bActive;
    Impl(pFrameImpl).m_bHadCaption = bHadCaption;
}
extern "C" void MS_ABI openmfc_CFrameImpl_SetLoadDockState(void* pFrameImpl, BOOL bLoadDockState) {
    if (pFrameImpl) Impl(pFrameImpl).m_bLoadDockState = bLoadDockState;
}
extern "C" size_t MS_ABI openmfc_CFrameImpl_CopyFrameList(CFrameWnd** pOut, size_t nCapacity) {
    std::lock_guard<std::mutex> lock(framesMutex);
    const auto& frames = impl__m_lstFrames_CFrameImpl__1V__CList_PEAVCFrameWnd__PEAV1___A;
    size_t count = 0;
    for (auto position = frames.GetHeadPosition(); position.pNode; ++count) {
        auto* frame = frames.GetNext(position);
        if (pOut && count < nCapacity) pOut[count] = frame;
    }
    return count;
}

// ---- keys and mouse messages of a frame ------------------------------------

namespace {
bool IsClick(UINT message) {
    switch (message) {
    case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_MBUTTONDOWN: case WM_MBUTTONUP:
    case WM_NCLBUTTONDOWN: case WM_NCLBUTTONUP: case WM_NCRBUTTONDOWN: case WM_NCRBUTTONUP: case WM_NCMBUTTONDOWN:
        return true;
    }
    return false;
}

POINT ScreenPoint(const MSG& message) {
    POINT point{static_cast<short>(LOWORD(message.lParam)), static_cast<short>(HIWORD(message.lParam))};
    if (message.message >= WM_MOUSEFIRST && message.message <= WM_MOUSELAST) ::ClientToScreen(message.hwnd, &point);
    return point;
}

void ShowKeyboardCues() {
    int& underline = GlobalData(underlineShortcuts);
    if (underline) return;
    underline = TRUE;
    impl__RedrawUnderlines_CMFCToolBar__SAXXZ();
}

// Alt or F10 moves the focus to the menu bar and back.
bool IsMenuKey(WPARAM key) {
    return key == VK_MENU || (key == VK_F10 && ::GetKeyState(VK_SHIFT) >= 0);
}

bool SystemKeyDown(FrameImpl& impl, const MSG& message) {
    auto* popup = ActivePopup();
    if (!popup && impl.m_pRibbonBar && impl__OnSysKeyDown_CMFCRibbonBar__QEAAHPEAVCFrameWnd___K_J_Z(
            impl.m_pRibbonBar, impl.m_pFrame, message.wParam, message.lParam)) return true;
    ShowKeyboardCues();
    if (!popup || message.wParam != VK_MENU) return KeyPressed(static_cast<UINT>(message.wParam), nullptr);
    Close(popup);
    return true;
}

bool SystemKeyUp(FrameImpl& impl, const MSG& message) {
    if (impl.m_pRibbonBar && impl__OnSysKeyUp_CMFCRibbonBar__QEAAHPEAVCFrameWnd___K_J_Z(
            impl.m_pRibbonBar, impl.m_pFrame, message.wParam, message.lParam)) return true;
    auto* bar = impl.m_pMenuBar;
    if (!bar || !IsMenuKey(message.wParam)) return ActivePopup() != nullptr;
    if (::GetFocus() == bar->m_hWnd) {
        bar->Deactivate();    // normally returns the focus to its previous owner
        if (::GetFocus() == bar->m_hWnd) ::SetFocus(impl.Window());
    } else {
        ::SetFocus(bar->m_hWnd);
    }
    return true;
}
}

bool openmfc::detail::frame::HandleFrameInput(void* impl, const MSG& message) {
    if (!impl) return false;
    if (IsClick(message.message)) return MouseClicked(&Impl(impl), ScreenPoint(message));
    switch (message.message) {
    case WM_SYSKEYDOWN: return SystemKeyDown(Impl(impl), message);
    case WM_SYSKEYUP: return SystemKeyUp(Impl(impl), message);
    case WM_KEYDOWN: return KeyPressed(static_cast<UINT>(message.wParam), nullptr);
    case WM_MOUSEMOVE: return MouseMoved(ScreenPoint(message));
    case WM_MOUSEWHEEL: return WheelTurned(message.wParam, message.lParam);
    }
    return false;
}

// ---- exports ---------------------------------------------------------------

// Symbol: ?m_lstFrames@CFrameImpl@@1V?$CList@PEAVCFrameWnd@@PEAV1@@@A
extern "C" CList<CFrameWnd*, CFrameWnd*> impl__m_lstFrames_CFrameImpl__1V__CList_PEAVCFrameWnd__PEAV1___A{};

// Symbol: ??0CFrameImpl@@QEAA@PEAVCFrameWnd@@@Z
extern "C" void* MS_ABI impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(void* pThis, CFrameWnd* pFrame) {
    if (!pFrame) impl__AfxThrowInvalidArgException__YAXXZ();
    if (!pThis || !pFrame) return pThis;
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CFrameImpl);
    return ::new (pThis) FrameImpl(pFrame);
}
// Symbol: ??1CFrameImpl@@UEAA@XZ
extern "C" void MS_ABI impl___1CFrameImpl__UEAA_XZ(void* pThis) {
    if (pThis) Impl(pThis).FrameImpl::~FrameImpl();
}

// Symbol: ?AddFrame@CFrameImpl@@SAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(CFrameWnd* pFrame) {
    std::lock_guard<std::mutex> lock(framesMutex);
    auto& frames = impl__m_lstFrames_CFrameImpl__1V__CList_PEAVCFrameWnd__PEAV1___A;
    if (!frames.Find(pFrame).pNode) frames.AddTail(pFrame);
}
// Symbol: ?RemoveFrame@CFrameImpl@@SAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(CFrameWnd* pFrame) {
    std::lock_guard<std::mutex> lock(framesMutex);
    auto& frames = impl__m_lstFrames_CFrameImpl__1V__CList_PEAVCFrameWnd__PEAV1___A;
    const auto position = frames.Find(pFrame);
    if (position.pNode) frames.RemoveAt(position);
}

// Loading and closing

// Symbol: ?OnLoadFrame@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__OnLoadFrame_CFrameImpl__IEAAXXZ(void* pThis) {
    if (auto* app = App()) app->LoadState(nullptr, pThis);
}
// Symbol: ?OnCloseFrame@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCloseFrame_CFrameImpl__IEAAXXZ(void* pThis) {
    auto& impl = Impl(pThis);
    if (impl.m_FullScreenMgr.m_bFullScreen)
        impl__RestoreState_CFullScreenImpl__QEAAXPEAVCFrameWnd___Z(&impl.m_FullScreenMgr, impl.m_pFrame);
    if (auto* app = App()) app->OnClosingMainFrame(pThis);
    impl.StoreWindowPlacement();
}
// Symbol: ?StoreWindowPlacement@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__StoreWindowPlacement_CFrameImpl__IEAAXXZ(void* pThis) {
    Impl(pThis).StoreWindowPlacement();
}
// Symbol: ?RestorePosition@CFrameImpl@@IEAAXAEAUtagCREATESTRUCTW@@@Z
extern "C" void MS_ABI impl__RestorePosition_CFrameImpl__IEAAXAEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW* pcs) {
    auto* app = App();
    if (!pcs || !pcs->hInstance || !app) return;
    if (!app->m_bLoadWindowPlacement) {
        // Keeps what a shortcut asks for.
        switch (app->m_nCmdShow) {
        case SW_SHOWMINIMIZED: case SW_MINIMIZE: case SW_SHOWMINNOACTIVE: case SW_SHOWMAXIMIZED: break;
        default: app->m_nCmdShow = SW_SHOWNORMAL;
        }
        return;
    }
    // Unsigned, because the position can be CW_USEDEFAULT.
    CRect bounds(pcs->x, pcs->y, static_cast<int>(UINT(pcs->x) + UINT(pcs->cx)),
                 static_cast<int>(UINT(pcs->y) + UINT(pcs->cy)));
    int flags = 0, show = SW_SHOWNORMAL;
    if (!app->LoadWindowPlacement(bounds, flags, show)) return;

    MONITORINFO monitor{sizeof(monitor)};
    ::GetMonitorInfoW(::MonitorFromRect(bounds, MONITOR_DEFAULTTONEAREST), &monitor);
    const RECT& work = monitor.rcWork;
    app->m_nCmdShow = show == SW_SHOWMAXIMIZED ? SW_SHOWMAXIMIZED : SW_SHOWNORMAL;
    if (show == SW_SHOWMAXIMIZED) {
        bounds = CRect(work.left, work.top, work.right, work.bottom);
    } else {
        RECT visible{};
        if (!::IntersectRect(&visible, bounds, &work)) return;
        ::OffsetRect(bounds, (std::max)(work.left - bounds.left, 0L), (std::max)(work.top - bounds.top, 0L));
    }
    pcs->x = bounds.left;
    pcs->y = bounds.top;
    pcs->cx = bounds.Width();
    pcs->cy = bounds.Height();
}

// Symbol: ?SaveDockState@CFrameImpl@@IEAAXPEB_W@Z
extern "C" void MS_ABI impl__SaveDockState_CFrameImpl__IEAAXPEB_W_Z(void* pThis, const wchar_t* lpszProfileName) {
    if (auto* manager = Impl(pThis).m_pDockManager) manager->SaveState(lpszProfileName, 0);
}
// Symbol: ?LoadDockState@CFrameImpl@@IEAAXPEB_W@Z
extern "C" void MS_ABI impl__LoadDockState_CFrameImpl__IEAAXPEB_W_Z(void* pThis, const wchar_t* lpszProfileName) {
    auto& impl = Impl(pThis);
    if (impl.m_pDockManager && impl.m_bLoadDockState) impl.m_pDockManager->LoadState(lpszProfileName, 0);
}
// The docking manager keeps the state, the argument has no effect.
// Symbol: ?SetDockState@CFrameImpl@@IEAAXAEBVCDockState@@@Z
extern "C" void MS_ABI impl__SetDockState_CFrameImpl__IEAAXAEBVCDockState___Z(void* pThis, const void*) {
    if (auto* manager = Impl(pThis).m_pDockManager) manager->SetDockState();
}
// Symbol: ?IsDockStateValid@CFrameImpl@@IEAAHAEBVCDockState@@@Z
extern "C" int MS_ABI impl__IsDockStateValid_CFrameImpl__IEAAHAEBVCDockState___Z(void*, const void*) {
    return TRUE;
}
// Symbol: ?LoadLargeIconsState@CFrameImpl@@IEAAHXZ
extern "C" int MS_ABI impl__LoadLargeIconsState_CFrameImpl__IEAAHXZ(void*) {
    auto* app = App();
    return app && impl__LoadLargeIconsState_CMFCToolBar__SAHPEB_W_Z(app->GetRegSectionPath());
}

// User-defined toolbars

// Symbol: ?GetFreeCtrlBarID@CFrameImpl@@KAIIIAEBVCObList@@@Z
extern "C" unsigned int MS_ABI impl__GetFreeCtrlBarID_CFrameImpl__KAIIIAEBVCObList___Z(
    unsigned int uiStart, unsigned int uiEnd, const CObList& lst) {
    return FreeControlBarID(uiStart, uiEnd, lst);
}
// Symbol: ?InitUserToolbars@CFrameImpl@@IEAAXPEB_WII@Z
extern "C" void MS_ABI impl__InitUserToolbars_CFrameImpl__IEAAXPEB_WII_Z(
    void* pThis, const wchar_t* lpszRegEntry, unsigned int uiUserToolbarFirst, unsigned int uiUserToolbarLast) {
    auto& impl = Impl(pThis);
    auto* app = App();
    impl.m_uiUserToolbarFirst = uiUserToolbarFirst;
    impl.m_uiUserToolbarLast = uiUserToolbarLast;
    impl.m_strControlBarRegEntry = lpszRegEntry ? CString(lpszRegEntry) : app ? app->GetRegSectionPath() : CString();
}
// Symbol: ?SetNewUserToolBarRTC@CFrameImpl@@QEAAXPEAUCRuntimeClass@@@Z
extern "C" void MS_ABI impl__SetNewUserToolBarRTC_CFrameImpl__QEAAXPEAUCRuntimeClass___Z(void* pThis, CRuntimeClass* pRTC) {
    if (!pRTC) impl__AfxThrowInvalidArgException__YAXXZ();
    Impl(pThis).m_pCustomUserToolBarRTC = pRTC;
}
// Symbol: ?CreateNewToolBar@CFrameImpl@@IEAAPEBVCMFCToolBar@@PEB_W@Z
extern "C" void* MS_ABI impl__CreateNewToolBar_CFrameImpl__IEAAPEBVCMFCToolBar__PEB_W_Z(void* pThis, const wchar_t* lpszName) {
    return pThis ? Impl(pThis).CreateUserToolBar(lpszName) : nullptr;
}
// Symbol: ?DeleteToolBar@CFrameImpl@@IEAAHPEAVCMFCToolBar@@@Z
extern "C" int MS_ABI impl__DeleteToolBar_CFrameImpl__IEAAHPEAVCMFCToolBar___Z(void* pThis, void* pToolBar) {
    return pThis && Impl(pThis).DeleteUserToolBar(static_cast<CMFCToolBar*>(pToolBar));
}
// Symbol: ?GetUserToolBarByIndex@CFrameImpl@@IEBAPEAVCMFCToolBar@@H@Z
extern "C" void* MS_ABI impl__GetUserToolBarByIndex_CFrameImpl__IEBAPEAVCMFCToolBar__H_Z(const void* pThis, int nIndex) {
    return pThis ? Impl(pThis).UserToolBar(nIndex) : nullptr;
}
// Symbol: ?IsUserDefinedToolbar@CFrameImpl@@IEBAHPEBVCMFCToolBar@@@Z
extern "C" int MS_ABI impl__IsUserDefinedToolbar_CFrameImpl__IEBAHPEBVCMFCToolBar___Z(
    const void* pThis, const void* pToolBar) {
    if (!pThis || !pToolBar) return FALSE;
    const UINT id = static_cast<const CMFCToolBar*>(pToolBar)->GetDlgCtrlID();
    return id >= Impl(pThis).m_uiUserToolbarFirst && id <= Impl(pThis).m_uiUserToolbarLast;
}
// Symbol: ?LoadUserToolbars@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__LoadUserToolbars_CFrameImpl__IEAAXXZ(void* pThis) {
    auto& impl = Impl(pThis);
    if (!impl.HasUserToolBars()) return;
    for (UINT id = impl.m_uiUserToolbarFirst; id <= impl.m_uiUserToolbarLast; ++id) {
        auto* bar = impl.CreateToolBarObject(id);
        if (!bar) continue;
        if (!bar->LoadState(impl.m_strControlBarRegEntry, -1, UINT(-1))) {
            bar->DestroyWindow();
            delete bar;
            continue;
        }
        impl.m_listUserDefinedToolbars.AddTail(bar);
        FrameImpl::SetUpUserToolBar(*bar);
        if (impl.m_pDockManager) impl.m_pDockManager->DockPane(bar);
    }
}
// Symbol: ?SaveUserToolbars@CFrameImpl@@IEAAXH@Z
extern "C" void MS_ABI impl__SaveUserToolbars_CFrameImpl__IEAAXH_Z(void* pThis, int bFrameBarsOnly) {
    auto& impl = Impl(pThis);
    if (!impl.HasUserToolBars()) return;
    for (auto* bar : Elements<CMFCToolBar>(impl.m_listUserDefinedToolbars))
        if (!bFrameBarsOnly || impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar) == impl.m_pFrame)
            bar->SaveState(impl.m_strControlBarRegEntry, -1, UINT(-1));
}
// Symbol: ?SetupToolbarMenu@CFrameImpl@@IEAAXAEAVCMenu@@II@Z
extern "C" void MS_ABI impl__SetupToolbarMenu_CFrameImpl__IEAAXAEAVCMenu__II_Z(
    void* pThis, CMenu* pMenu, unsigned int uiViewUserToolbarCmdFirst, unsigned int uiViewUserToolbarCmdLast) {
    const HMENU menu = pMenu ? pMenu->m_hMenu : nullptr;
    for (int i = ::GetMenuItemCount(menu) - 1; i >= 0; --i) {
        const UINT id = ::GetMenuItemID(menu, i);
        if (id < uiViewUserToolbarCmdFirst || id > uiViewUserToolbarCmdLast) continue;
        const auto* bar = Impl(pThis).UserToolBar(static_cast<int>(id - uiViewUserToolbarCmdFirst));
        if (!bar) {
            ::DeleteMenu(menu, i, MF_BYPOSITION);
            continue;
        }
        ::ModifyMenuW(menu, i, MF_BYPOSITION | MF_STRING, id, TextOf(*bar));
    }
}

// Torn-off menus

// Symbol: ?AddTearOffToolbar@CFrameImpl@@IEAAXPEAVCBasePane@@@Z
extern "C" void MS_ABI impl__AddTearOffToolbar_CFrameImpl__IEAAXPEAVCBasePane___Z(void* pThis, void* pPane) {
    Impl(pThis).m_listTearOffToolbars.AddTail(static_cast<CBasePane*>(pPane));
}
// Symbol: ?RemoveTearOffToolbar@CFrameImpl@@IEAAXPEAVCBasePane@@@Z
extern "C" void MS_ABI impl__RemoveTearOffToolbar_CFrameImpl__IEAAXPEAVCBasePane___Z(void* pThis, void* pPane) {
    auto& bars = Impl(pThis).m_listTearOffToolbars;
    const auto position = bars.Find(static_cast<CBasePane*>(pPane));
    if (position.pNode) bars.RemoveAt(position);
}
// Symbol: ?SaveTearOffMenus@CFrameImpl@@IEAAXH@Z
extern "C" void MS_ABI impl__SaveTearOffMenus_CFrameImpl__IEAAXH_Z(void* pThis, int bFrameBarsOnly) {
    auto& impl = Impl(pThis);
    const CString section = TearOffPath();
    std::vector<tearoff::TearOffToolbarProfile> menus;
    int index = 0;
    for (auto* bar : Elements<CBasePane>(impl.m_listTearOffToolbars)) {
        if (!bar || (bFrameBarsOnly && impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar) != impl.m_pFrame)) continue;
        if (!tearoff::IsManagedTearOffToolbar(*bar)) {
            SavePane(*bar, section, index++);
            continue;
        }
        tearoff::TearOffToolbarProfile menu;
        if (tearoff::CaptureTearOffToolbar(*impl.m_pFrame, *bar, menu)) menus.push_back(std::move(menu));
    }
    RemovePanesFrom(section, index);
    SaveTornMenus(menus, section);
}
// Symbol: ?LoadTearOffMenus@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__LoadTearOffMenus_CFrameImpl__IEAAXXZ(void* pThis) {
    auto& impl = Impl(pThis);
    CloseTornMenus(impl);
    if (!impl.m_pDockManager) return;
    for (const auto& menu : LoadTornMenus(TearOffPath()))
        tearoff::RestoreTearOffToolbar(*impl.m_pFrame, *impl.m_pDockManager, menu);
}

// Menus

// Symbol: ?SetMenuBar@CFrameImpl@@IEAAXPEAVCMFCMenuBar@@@Z
extern "C" void MS_ABI impl__SetMenuBar_CFrameImpl__IEAAXPEAVCMFCMenuBar___Z(void* pThis, void* pMenuBar) {
    Impl(pThis).SetMenuBar(static_cast<CMFCMenuBar*>(pMenuBar));
}
// Symbol: ?OnShowPopupMenu@CFrameImpl@@IEAAHPEAVCMFCPopupMenu@@PEAVCFrameWnd@@@Z
extern "C" int MS_ABI impl__OnShowPopupMenu_CFrameImpl__IEAAHPEAVCMFCPopupMenu__PEAVCFrameWnd___Z(
    void* pThis, void* pPopupMenu, CFrameWnd*) {
    auto* popup = static_cast<CMFCPopupMenu*>(pPopupMenu);
    if (!pThis || !popup) return TRUE;
    auto& impl = Impl(pThis);

    // One item of a menu can stand for the list of all toolbars and panes.
    const UINT listID = impl.m_uiControlbarsMenuEntryID;
    bool showsPanes = false;
    for (int i = 0; listID && impl.m_pDockManager && i < popup->GetMenuItemCount(); ++i) {
        const auto* item = popup->GetMenuItem(i);
        showsPanes = showsPanes || (item && item->m_nID == listID);
    }
    if (showsPanes) {
        CMenu menu;
        menu.CreatePopupMenu();
        impl__BuildPanesMenu_CDockingManager__QEAAXAEAVCMenu__H_Z(
            impl.m_pDockManager, &menu, impl.m_bViewMenuShowsToolbarsOnly);
        const HMENU panes = menu.Detach();
        ReloadPopupItems(*popup, panes, false);
        g_popupMenuStates[popup].menuLifetime.reset(panes, ::DestroyMenu);
    }

    // A pane of "Add or Remove Buttons" gets its items when it opens.
    if (auto* bar = CustomizedToolBar(popup)) PopulateQuickCustomizePane(*popup, *bar, pThis);

    if (impl__m_bForceMenuFocus_CMFCPopupMenu__1HA) {
        auto* bar = ParentToolBar(popup);
        if (bar && bar->IsDocked()) ::SetFocus(bar->m_hWnd);
    }
    return TRUE;
}
// Symbol: ?OnShowCustomizePane@CFrameImpl@@IEAAHPEAVCMFCPopupMenu@@I@Z
extern "C" int MS_ABI impl__OnShowCustomizePane_CFrameImpl__IEAAHPEAVCMFCPopupMenu__I_Z(
    void* pThis, void* pMenuPopup, UINT uiToolbarID) {
    return pThis && ShowCustomizePane(Impl(pThis).m_pFrame, static_cast<CMFCPopupMenu*>(pMenuPopup), uiToolbarID);
}
// Symbol: ?IsCustomizePane@CFrameImpl@@IEBAHPEBVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__IsCustomizePane_CFrameImpl__IEBAHPEBVCMFCPopupMenu___Z(const void*, const void* pMenuPopup) {
    return CustomizedToolBar(static_cast<const CMFCPopupMenu*>(pMenuPopup)) != nullptr;
}
// Symbol: ?ShowQuickCustomizePane@CFrameImpl@@IEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__ShowQuickCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu___Z(void* pThis, void* pMenuPopup) {
    auto* popup = static_cast<CMFCPopupMenu*>(pMenuPopup);
    if (auto* bar = CustomizedToolBar(popup)) PopulateQuickCustomizePane(*popup, *bar, pThis);
}
// Adds the buttons that the toolbar has originally, but not now.
// Symbol: ?AddDefaultButtonsToCustomizePane@CFrameImpl@@IEAAXPEAVCMFCPopupMenu@@I@Z
extern "C" void MS_ABI impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(
    void*, void* pMenuPopup, unsigned int) {
    auto* popup = static_cast<CMFCPopupMenu*>(pMenuPopup);
    auto* bar = CustomizedToolBar(popup);
    if (!bar) return;
    const auto* commands = impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
    int index = -1;
    for (const auto* button : Elements<CMFCToolBarButton>(bar->m_OrigResetButtons)) {
        ++index;
        if (!button || IsSeparator(*button) || PresentCommands().Lookup(static_cast<int>(button->m_nID)) != -1) continue;
        CString text;
        int image = -1;
        BOOL user = FALSE;
        if (!button->m_nID) {
            text.LoadStringW(newMenuText);
        } else {
            image = impl__GetCmdImage_CCommandManager__QEBAHIH_Z(commands, button->m_nID, FALSE);
            user = image == -1;
            if (user) image = impl__GetCmdImage_CCommandManager__QEBAHIH_Z(commands, button->m_nID, TRUE);
            if (image == -1 && button->GetImage() != -1) {
                image = button->GetImage();
                user = button->m_bUserButton;
            }
        }
        CZMenuButton item(button->m_nID ? button->m_nID : customizeItemID, nullptr, image, text, user);
        item.SetItemIndex(index, FALSE, FALSE);
        popup->InsertItem(item, index <= popup->GetMenuItemCount() ? index : -1);
    }
}

// Symbol: ?OnMenuChar@CFrameImpl@@IEAAHI@Z
extern "C" int MS_ABI impl__OnMenuChar_CFrameImpl__IEAAHI_Z(void* pThis, unsigned int nChar) {
    if (!pThis) return FALSE;
    auto& impl = Impl(pThis);
    if (impl.RibbonIsVisible() && impl.m_pRibbonBar->TranslateChar(nChar)) return TRUE;
    if (impl.m_pMenuBar && impl.m_pMenuBar->TranslateChar(nChar)) return TRUE;
    std::vector<HWND> windows;
    for (const auto* bar : Elements<CMFCToolBar>(*impl__GetAllToolbars_CMFCToolBar__SAAEBVCObList__XZ()))
        windows.push_back(bar->m_hWnd);
    for (const HWND window : windows) {
        auto* bar = PermanentWindow<CMFCToolBar>(window);
        if (!bar || bar == impl.m_pMenuBar || !(bar->GetStyle() & WS_VISIBLE) ||
            impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar) != impl.m_pFrame) continue;
        if (bar->TranslateChar(nChar)) return TRUE;
    }
    return FALSE;
}
// Symbol: ?DeactivateMenu@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__DeactivateMenu_CFrameImpl__IEAAXXZ(void* pThis) {
    if (!pThis) return;
    auto& impl = Impl(pThis);
    if (impl.m_pMenuBar && ActivePopup() && !impl__m_bCustomizeMode_CMFCToolBar__1HA) impl.m_pMenuBar->Deactivate();
    if (impl.m_pRibbonBar) impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(impl.m_pRibbonBar, FALSE);
}
// Symbol: ?ProcessKeyboard@CFrameImpl@@IEAAHHPEAH@Z
extern "C" int MS_ABI impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(void*, int nKey, int* pbProcessAccel) {
    return KeyPressed(nKey, pbProcessAccel);
}
// Symbol: ?ProcessMouseClick@CFrameImpl@@IEAAHIUtagPOINT@@PEAUHWND__@@@Z
extern "C" int MS_ABI impl__ProcessMouseClick_CFrameImpl__IEAAHIUtagPOINT__PEAUHWND_____Z(
    void* pThis, unsigned int, long long pt, HWND) {
    return MouseClicked(static_cast<FrameImpl*>(pThis), PointFrom(pt));
}
// Symbol: ?ProcessMouseMove@CFrameImpl@@IEAAHUtagPOINT@@@Z
extern "C" int MS_ABI impl__ProcessMouseMove_CFrameImpl__IEAAHUtagPOINT___Z(void*, long long pt) {
    return MouseMoved(PointFrom(pt));
}
// Symbol: ?ProcessMouseWheel@CFrameImpl@@IEAAH_K_J@Z
extern "C" int MS_ABI impl__ProcessMouseWheel_CFrameImpl__IEAAH_K_J_Z(void*, unsigned long long wParam, long long lParam) {
    return WheelTurned(wParam, lParam);
}
// Symbol: ?IsHelpKey@CFrameImpl@@KAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__IsHelpKey_CFrameImpl__KAHPEAUtagMSG___Z(MSG* lpMsg) {
    constexpr LPARAM repeated = 0x40000000;
    return lpMsg && lpMsg->message == WM_KEYDOWN && lpMsg->wParam == VK_F1 && !(lpMsg->lParam & repeated) &&
        ::GetKeyState(VK_SHIFT) >= 0 && ::GetKeyState(VK_CONTROL) >= 0 && ::GetKeyState(VK_MENU) >= 0;
}

// Appearance and activation

// Symbol: ?OnChangeVisualManager@CFrameImpl@@QEAAXXZ
extern "C" void MS_ABI impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(void* pThis) {
    if (pThis) Impl(pThis).ChangeVisualManager();
}
// Symbol: ?OnCompositionChanged@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCompositionChanged_CFrameImpl__IEAAXXZ(void* pThis) {
    if (!pThis) return;
    auto& impl = Impl(pThis);
    impl__ResetCheckCompositionFlag_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    if (impl.RibbonIsCaption()) impl.m_pRibbonBar->DWMCompositionChanged();
    impl.ChangeVisualManager();
}
// Symbol: ?IsPrintPreview@CFrameImpl@@IEAAHXZ
extern "C" int MS_ABI impl__IsPrintPreview_CFrameImpl__IEAAHXZ(void* pThis) {
    const auto* state = pThis ? openmfc::detail::mfccore::FindDockingState(Impl(pThis).m_pDockManager) : nullptr;
    return state && state->printPreviewMode;
}
// Symbol: ?OnActivateApp@CFrameImpl@@IEAAXH@Z
extern "C" void MS_ABI impl__OnActivateApp_CFrameImpl__IEAAXH_Z(void* pThis, int bActive) {
    if (!pThis) return;
    auto& impl = Impl(pThis);
    CMFCVisualManager::GetInstance()->OnActivateApp(impl.m_pFrame, bActive);
    if (!bActive && impl.m_pRibbonBar)
        impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(impl.m_pRibbonBar, FALSE);
}
// Symbol: ?OnSetText@CFrameImpl@@IEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(void* pThis, const wchar_t*) {
    if (pThis && Impl(pThis).RibbonIsCaption())
        ::RedrawWindow(Impl(pThis).m_pRibbonBar->m_hWnd, nullptr, nullptr,
                       RDW_FRAME | RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

// The window procedure of the frame still has its share of these messages when the result is FALSE.

// Symbol: ?OnNcActivate@CFrameImpl@@IEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CFrameImpl__IEAAHH_Z(void* pThis, int bActive) {
    if (!pThis) return FALSE;
    auto& impl = Impl(pThis);
    if (impl.m_bIsOleInPlaceActive || !::IsWindowVisible(impl.Window())) return FALSE;
    CMFCVisualManager::GetInstance()->OnNcActivate(impl.m_pFrame, bActive);
    if (impl.RibbonIsCaption()) {
        ::RedrawWindow(impl.m_pRibbonBar->m_hWnd, nullptr, nullptr,
                       RDW_FRAME | RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        impl.Repaint();
    }
    return FALSE;
}
// Symbol: ?OnNcPaint@CFrameImpl@@IEAAHXZ
extern "C" int MS_ABI impl__OnNcPaint_CFrameImpl__IEAAHXZ(void* pThis) {
    if (!pThis || !Impl(pThis).OwnsCaption()) return FALSE;
    auto& impl = Impl(pThis);
    return CMFCVisualManager::GetInstance()->OnNcPaint(impl.m_pFrame, impl.m_lstCaptionSysButtons, impl.m_rectRedraw);
}
// Symbol: ?OnNcCalcSize@CFrameImpl@@IEAAHHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" int MS_ABI impl__OnNcCalcSize_CFrameImpl__IEAAHHPEAUtagNCCALCSIZE_PARAMS___Z(
    void* pThis, int, NCCALCSIZE_PARAMS* lpncsp) {
    if (!pThis || !lpncsp) return FALSE;
    const auto& impl = Impl(pThis);
    RECT& client = lpncsp->rgrc[0];
    if (impl.RibbonIsCaption()) {
        const CSize borders = impl.Borders();
        client.left += borders.cx;
        client.right -= borders.cx;
        client.bottom -= borders.cy;
        return TRUE;
    }
    if (!impl.OwnsCaption()) return FALSE;
    client.top += ::GetSystemMetrics(SM_CYCAPTION);
    return ::IsZoomed(impl.Window());
}
// Symbol: ?OnNcHitTest@CFrameImpl@@IEAAIVCPoint@@@Z
extern "C" unsigned int MS_ABI impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(void* pThis, long long point) {
    if (!pThis) return HTNOWHERE;
    const auto& impl = Impl(pThis);
    // The desktop window manager draws the buttons above a transparent ribbon caption.
    if (impl.RibbonIsCaption() && impl.m_pRibbonBar->m_bIsTransparentCaption &&
        impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
        using Procedure = BOOL (WINAPI*)(HWND, UINT, WPARAM, LPARAM, LRESULT*);
        const HMODULE library = ::GetModuleHandleW(L"dwmapi.dll");
        const auto procedure = library ? reinterpret_cast<Procedure>(::GetProcAddress(library, "DwmDefWindowProc")) : nullptr;
        const POINT screen = PointFrom(point);
        LRESULT hit = 0;
        if (procedure && procedure(impl.Window(), WM_NCHITTEST, 0, MAKELPARAM(screen.x, screen.y), &hit))
            return static_cast<UINT>(hit);
    }
    return impl.HitTest(PointFrom(point));
}
// Symbol: ?OnGetMinMaxInfo@CFrameImpl@@IEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CFrameImpl__IEAAXPEAUtagMINMAXINFO___Z(void* pThis, MINMAXINFO* lpMMI) {
    if (!pThis || !lpMMI) return;
    const auto& impl = Impl(pThis);
    // A window with a normal caption gets the right size from the system.
    if ((impl.m_pFrame->GetStyle() & WS_CAPTION) == WS_CAPTION && !impl.RibbonIsCaption()) return;
    MONITORINFO monitor{sizeof(monitor)};
    if (!::GetMonitorInfoW(::MonitorFromWindow(impl.Window(), MONITOR_DEFAULTTONEAREST), &monitor)) return;
    RECT area = monitor.rcWork;
    ::OffsetRect(&area, -monitor.rcMonitor.left, -monitor.rcMonitor.top);

    // Leaves the mouse a way to reach a taskbar that hides itself.
    constexpr LONG gap = 2;
    const int hidden = GlobalData(shellAutohideBars);
    if (hidden & 1) area.left += gap;
    if (hidden & 2) area.right -= gap;
    if (hidden & 4) area.top += gap;
    if (hidden & 8) area.bottom -= gap;
    lpMMI->ptMaxPosition = POINT{area.left, area.top};
    lpMMI->ptMaxSize = POINT{area.right - area.left, area.bottom - area.top};
}
// Symbol: ?OnWindowPosChanging@CFrameImpl@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CFrameImpl__IEAAXPEAUtagWINDOWPOS___Z(void* pThis, WINDOWPOS* lpwp) {
    if (!pThis || !lpwp) return;
    auto& impl = Impl(pThis);
    if (impl.m_bWindowPosChanging || (!impl.OwnsCaption() && !impl.m_pRibbonBar)) return;
    if ((lpwp->flags & SWP_NOSIZE) && !(lpwp->flags & SWP_FRAMECHANGED)) return;
    impl.m_bWindowPosChanging = TRUE;
    impl.ApplyRegion(CSize(lpwp->cx, lpwp->cy));
    impl.m_bWindowPosChanging = FALSE;
}

// Caption drawn by the visual manager

// Symbol: ?UpdateCaption@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateCaption_CFrameImpl__IEAAXXZ(void* pThis) {
    if (pThis) Impl(pThis).UpdateCaption();
}
// Symbol: ?GetCaptionRect@CFrameImpl@@IEAA?AVCRect@@XZ
extern "C" RECT* MS_ABI impl__GetCaptionRect_CFrameImpl__IEAA_AVCRect__XZ(void* pThis, RECT* ret) {
    if (ret) ::new (ret) CRect(pThis ? Impl(pThis).CaptionRect() : CRect(0, 0, 0, 0));
    return ret;
}
// Symbol: ?GetSysButton@CFrameImpl@@IEAAPEAVCMFCCaptionButtonEx@@I@Z
extern "C" void* MS_ABI impl__GetSysButton_CFrameImpl__IEAAPEAVCMFCCaptionButtonEx__I_Z(void* pThis, unsigned int nHit) {
    return pThis ? Impl(pThis).Button(nHit) : nullptr;
}
// Symbol: ?SetHighlightedSysButton@CFrameImpl@@IEAAXI@Z
extern "C" void MS_ABI impl__SetHighlightedSysButton_CFrameImpl__IEAAXI_Z(void* pThis, unsigned int nHit) {
    if (auto* button = pThis ? Impl(pThis).Button(nHit) : nullptr) button->m_bFocused = TRUE;
}
// Symbol: ?RedrawCaptionButton@CFrameImpl@@IEAAXPEAVCMFCCaptionButtonEx@@@Z
extern "C" void MS_ABI impl__RedrawCaptionButton_CFrameImpl__IEAAXPEAVCMFCCaptionButtonEx___Z(void* pThis, void* pButton) {
    if (pThis) Impl(pThis).RedrawButton(static_cast<CMFCCaptionButton*>(pButton));
}
// Symbol: ?OnTrackCaptionButtons@CFrameImpl@@IEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnTrackCaptionButtons_CFrameImpl__IEAAXVCPoint___Z(void* pThis, long long point) {
    if (pThis) Impl(pThis).TrackButtons(PointFrom(point));
}
// Symbol: ?StopCaptionButtonsTracking@CFrameImpl@@IEAAXXZ
extern "C" void MS_ABI impl__StopCaptionButtonsTracking_CFrameImpl__IEAAXXZ(void* pThis) {
    if (pThis) Impl(pThis).StopTracking();
}
// Symbol: ?OnNcMouseMove@CFrameImpl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(void* pThis, unsigned int, long long point) {
    if (pThis) Impl(pThis).TrackButtons(PointFrom(point));
}
// Symbol: ?OnMouseMove@CFrameImpl@@IEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(void* pThis, long long point) {
    if (!pThis) return;
    POINT screen = PointFrom(point);
    ::ClientToScreen(Impl(pThis).Window(), &screen);
    Impl(pThis).TrackButtons(screen);
}
// Symbol: ?OnLButtonDown@CFrameImpl@@IEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(void* pThis, long long) {
    if (pThis) Impl(pThis).PressButton();
}
// Symbol: ?OnLButtonUp@CFrameImpl@@IEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(void* pThis, long long) {
    if (pThis) Impl(pThis).ReleaseButton();
}
