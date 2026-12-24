// The small frame around a floating control bar: a mini frame with a dock bar inside.
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassicDockingSupport.h"
#include "detail/DockContextSupport.h"
#include "detail/MessageMapEntries.h"

#include <new>

extern "C" void* MS_ABI impl___0CDockBar__QEAA_H_Z(void* pThis, int bFloating);
extern "C" void MS_ABI impl___1CDockBar__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__ShowAll_CDockBar__QEAAXH_Z(void* pThis, int bShow);
extern "C" CControlBar* MS_ABI impl__GetDockedControlBar_CDockBar__IEBAPEAVCControlBar__H_Z(const void* pThis, int nPos);
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* pThis, CString* pString);
extern "C" void MS_ABI impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(HWND hWnd, const wchar_t* lpszText);

using openmfc::detail::dock::DockContext;

namespace {
constexpr UINT hideCommandText = 0xf011;   // AFX_IDS_HIDE
constexpr DWORD synchronizeActivation = 0x0100;   // MFS_SYNCACTIVE
constexpr DWORD fourThickEdges = 0x0200;          // MFS_4THICKFRAME
constexpr DWORD onlyMoves = 0x0800;               // MFS_MOVEFRAME
constexpr DWORD snapsToBars = 0x2000;             // FWS_SNAPTOBARS
constexpr DWORD noSystemMenuIcon = 0x1000;        // MFS_BLOCKSYSMENU
constexpr DWORD dockBarStyle = 0x54000000;        // WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS

// CDockBar has its class in core/controlbar/CDockBar.cpp.
constexpr size_t dockBarSize = 0x190;

bool IsSizingEdge(UINT hitTest) { return hitTest >= HTLEFT && hitTest <= HTBOTTOMRIGHT; }

void ReplaceSystemMenu(HWND window) {
    const HMENU menu = ::GetSystemMenu(window, FALSE);
    if (!menu) return;
    for (UINT command : {SC_SIZE, SC_MINIMIZE, SC_MAXIMIZE, SC_RESTORE, SC_CLOSE})
        ::DeleteMenu(menu, command, MF_BYCOMMAND);
    // The close button hides the bars.
    CString hide;
    if (hide.LoadString(hideCommandText)) ::AppendMenuW(menu, MF_STRING, SC_CLOSE, hide);
}
}

class CMiniDockFrameWnd : public CMiniFrameWnd {
public:
    CMiniDockFrameWnd();
    ~CMiniDockFrameWnd() override;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMiniDockFrameWnd__SAPEAUCRuntimeClass__XZ();
    }
    void RecalcLayout(BOOL notify) override;
    virtual BOOL Create(CWnd* parent, DWORD barStyle);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();

    CControlBar* DockBar() { return reinterpret_cast<CControlBar*>(m_wndDockBar); }

    void OnClose();
    int OnMouseActivate(CWnd* desktop, UINT hitTest, UINT message);
    void OnNcLButtonDown(UINT hitTest, CPoint point);
    void OnNcLButtonDblClk(UINT hitTest, CPoint point);

private:
    const AFX_MSGMAP* GetMessageMap() const override;
    DockContext* DragContext();
    // Such a frame moves on its own; the bars in it keep their places.
    bool CanHaveSeveralBars() { return (DockBar()->m_dwStyle & openmfc::detail::dock::floatMulti) != 0; }

    alignas(CControlBar) BYTE m_wndDockBar[dockBarSize];
};

namespace {
CMiniDockFrameWnd& Frame(void* frame) { return *static_cast<CMiniDockFrameWnd*>(frame); }
CPoint Unpack(long long point) { return CPoint(static_cast<int>(point), static_cast<int>(point >> 32)); }
long long Pack(CPoint point) {
    return static_cast<unsigned int>(point.x) | static_cast<long long>(point.y) << 32;
}

// The virtual functions of a docking context, which the program can replace.
enum ContextFunction { startDrag, startResize, toggleDocking };
template<class... Arguments>
void Call(DockContext* context, ContextFunction function, Arguments... arguments) {
    auto* const* functions = static_cast<void* const*>(context->vfptr);
    reinterpret_cast<void (*)(DockContext*, Arguments...)>(functions[function])(context, arguments...);
}
}

CMiniDockFrameWnd::CMiniDockFrameWnd() {
    impl___0CDockBar__QEAA_H_Z(m_wndDockBar, TRUE);
    DockBar()->m_bAutoDelete = FALSE;
}

CMiniDockFrameWnd::~CMiniDockFrameWnd() {
    // The dock bar must not outlive the frame that it is a part of.
    if (m_hWnd) DestroyWindow();
    impl___1CDockBar__UEAA_XZ(m_wndDockBar);
}

BOOL CMiniDockFrameWnd::Create(CWnd* parent, DWORD barStyle) {
    m_retailTail.m_bInRecalcLayout = TRUE;   // no layout before the dock bar exists

    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU | snapsToBars |
        synchronizeActivation | fourThickEdges | noSystemMenuIcon;
    if (!(barStyle & openmfc::detail::dock::sizeDynamic)) style |= onlyMoves;
    const RECT anywhere{CW_USEDEFAULT, CW_USEDEFAULT, 0, 0};
    if (!CMiniFrameWnd::CreateEx(0, nullptr, L"", style, anywhere, parent)) {
        m_retailTail.m_bInRecalcLayout = FALSE;
        return FALSE;
    }
    ReplaceSystemMenu(m_hWnd);

    using namespace openmfc::detail::dock;
    const DWORD side = barStyle & (alignLeft | alignRight) ? alignLeft : alignTop;
    if (!impl__Create_CDockBar__UEAAHPEAVCWnd__KI_Z(
            m_wndDockBar, parent, dockBarStyle | side | (barStyle & floatMulti), floatingBarId)) {
        m_retailTail.m_bInRecalcLayout = FALSE;
        return FALSE;
    }
    ::SetParent(DockBar()->m_hWnd, m_hWnd);
    m_retailTail.m_bInRecalcLayout = FALSE;
    return TRUE;
}

void CMiniDockFrameWnd::RecalcLayout(BOOL notify) {
    if (m_retailTail.m_bInRecalcLayout) return;
    CMiniFrameWnd::RecalcLayout(notify);   // snapsToBars makes the frame as large as its bars

    CString title;
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(DockBar(), &title);
    impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(m_hWnd, title);
}

void CMiniDockFrameWnd::OnClose() {
    impl__ShowAll_CDockBar__QEAAXH_Z(m_wndDockBar, FALSE);
}

int CMiniDockFrameWnd::OnMouseActivate(CWnd*, UINT hitTest, UINT) {
    return IsSizingEdge(hitTest) ? MA_NOACTIVATE : static_cast<int>(Default());
}

// The docking context of the first bar tracks the mouse.
DockContext* CMiniDockFrameWnd::DragContext() {
    if (!impl__GetDockedCount_CDockBar__QEBAHXZ(m_wndDockBar)) return nullptr;
    CControlBar* bar = nullptr;
    for (int i = 0; !bar; ++i)   // the ends of rows and the places of absent bars are between the bars
        bar = impl__GetDockedControlBar_CDockBar__IEBAPEAVCControlBar__H_Z(m_wndDockBar, i);
    return reinterpret_cast<DockContext*>(bar->m_pDockContext);
}

void CMiniDockFrameWnd::OnNcLButtonDown(UINT hitTest, CPoint point) {
    if (IsSizingEdge(hitTest) || (hitTest == HTCAPTION && !CanHaveSeveralBars())) {
        if (auto* context = DragContext()) {
            ActivateTopParent();
            if (hitTest == HTCAPTION) Call(context, startDrag, Pack(point));
            else Call(context, startResize, static_cast<int>(hitTest), Pack(point));
            return;
        }
    }
    Default();
}

void CMiniDockFrameWnd::OnNcLButtonDblClk(UINT hitTest, CPoint) {
    if (hitTest == HTCAPTION && !CanHaveSeveralBars()) {
        if (auto* context = DragContext()) {
            ActivateTopParent();
            Call(context, toggleDocking);
            return;
        }
    }
    Default();
}

// Symbol: ??0CMiniDockFrameWnd@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMiniDockFrameWnd__QEAA_XZ(void* self) {
    return ::new (self) CMiniDockFrameWnd;
}

// Symbol: ?Create@CMiniDockFrameWnd@@UEAAHPEAVCWnd@@K@Z
extern "C" int MS_ABI impl__Create_CMiniDockFrameWnd__UEAAHPEAVCWnd__K_Z(void* pThis, CWnd* pParent, unsigned long dwBarStyle) {
    return Frame(pThis).CMiniDockFrameWnd::Create(pParent, dwBarStyle);
}

// Symbol: ?CreateObject@CMiniDockFrameWnd@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMiniDockFrameWnd__SAPEAVCObject__XZ() {
    return new CMiniDockFrameWnd;
}

namespace {
CRuntimeClass* AFXAPI MiniDockBase() { return CMiniFrameWnd::GetThisClass(); }
CRuntimeClass miniDockType{
    "CMiniDockFrameWnd", sizeof(CMiniDockFrameWnd), 0xffff,
    &impl__CreateObject_CMiniDockFrameWnd__SAPEAVCObject__XZ, &MiniDockBase, nullptr, nullptr
};
}

// Symbol: ?GetThisClass@CMiniDockFrameWnd@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* impl__GetThisClass_CMiniDockFrameWnd__SAPEAUCRuntimeClass__XZ() {
    return &miniDockType;
}

// Symbol: ?GetRuntimeClass@CMiniDockFrameWnd@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* impl__GetRuntimeClass_CMiniDockFrameWnd__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return &miniDockType;
}

namespace openmfc::detail::dock {
CMiniDockFrameWnd* CreateFloatingFrame(CFrameWnd* owner, DWORD style, CRuntimeClass* type) {
    if (!type) type = &miniDockType;
    if (!type->IsDerivedFrom(&miniDockType)) return nullptr;
    auto* frame = static_cast<CMiniDockFrameWnd*>(type->CreateObject());
    if (!frame) return nullptr;
    if (frame->Create(owner, style)) return frame;
    if (frame->m_hWnd) frame->DestroyWindow();   // the object goes with its window
    else delete frame;
    return nullptr;
}

CFrameWnd* FrameWindow(CMiniDockFrameWnd* frame) { return frame; }

CControlBar* FloatingDockBar(CMiniDockFrameWnd* frame) { return frame->DockBar(); }
}

// Symbol: ?OnClose@CMiniDockFrameWnd@@QEAAXXZ
extern "C" void MS_ABI impl__OnClose_CMiniDockFrameWnd__QEAAXXZ(void* pThis) {
    Frame(pThis).OnClose();
}

// Symbol: ?OnMouseActivate@CMiniDockFrameWnd@@QEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CMiniDockFrameWnd__QEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* pDesktopWnd, unsigned int nHitTest, unsigned int message) {
    return Frame(pThis).OnMouseActivate(pDesktopWnd, nHitTest, message);
}

// Symbol: ?OnNcLButtonDblClk@CMiniDockFrameWnd@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcLButtonDblClk_CMiniDockFrameWnd__QEAAXIVCPoint___Z(
    void* pThis, unsigned int nHitTest, long long point) {
    Frame(pThis).OnNcLButtonDblClk(nHitTest, Unpack(point));
}

// Symbol: ?OnNcLButtonDown@CMiniDockFrameWnd@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcLButtonDown_CMiniDockFrameWnd__QEAAXIVCPoint___Z(
    void* pThis, unsigned int nHitTest, long long point) {
    Frame(pThis).OnNcLButtonDown(nHitTest, Unpack(point));
}

// Symbol: ?RecalcLayout@CMiniDockFrameWnd@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CMiniDockFrameWnd__UEAAXH_Z(void* pThis, int bNotify) {
    Frame(pThis).CMiniDockFrameWnd::RecalcLayout(bNotify);
}

OPENMFC_BEGIN_MESSAGE_MAP(CMiniDockFrameWnd, CMiniFrameWnd)
    ON_WM_CLOSE()
    OPENMFC_MAP_ENTRY(WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_i_W_uu, &ThisClass::OnMouseActivate)
    OPENMFC_MAP_ENTRY(WM_NCLBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, &ThisClass::OnNcLButtonDown)
    OPENMFC_MAP_ENTRY(WM_NCLBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, &ThisClass::OnNcLButtonDblClk)
END_MESSAGE_MAP()

// Symbol: ?GetMessageMap@CMiniDockFrameWnd@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetMessageMap_CMiniDockFrameWnd__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CMiniDockFrameWnd::GetThisMessageMap();
}

// Symbol: ?GetThisMessageMap@CMiniDockFrameWnd@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CMiniDockFrameWnd__KAPEBUAFX_MSGMAP__XZ() {
    return CMiniDockFrameWnd::GetThisMessageMap();
}
