// A docking pane that has its controls from a dialog template.
#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"
#include "detail/RegcoreSupport.h"
#include "detail/WindowMessageSupport.h"
#include "openmfc/afxole.h"

#include <algorithm>
#include <new>

extern "C" {
int MS_ABI impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__VCSize__HIKKK_Z(
    CDockablePane* pThis, const wchar_t* lpszCaption, CWnd* pParentWnd, CSize sizeDefault,
    int bHasGripper, unsigned int nID, unsigned long dwStyle, unsigned long dwTabbedStyle,
    unsigned long dwControlBarStyle);
void MS_ABI impl__OnUpdateCmdUI_CDockablePane__UEAAXPEAVCFrameWnd__H_Z(
    CDockablePane* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler);
__int64 MS_ABI impl__HandleInitDialog_CBasePane__IEAA_J_K_J_Z(
    CBasePane* pThis, unsigned __int64 wParam, __int64 lParam);
void* MS_ABI impl___0CPaneDialog__QEAA_XZ(void* pThis);
void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
}

namespace {
constexpr size_t publicPaneSize = 1248;   // CDockablePane of afxdockablepane.h
constexpr DWORD regularTabs = 1;          // AFX_CBRS_REGULAR_TABS
constexpr DWORD defaultPaneStyle = 15;    // AFX_DEFAULT_DOCKING_PANE_STYLE

class PaneDialog : public CDockablePane {
public:
    using CDockablePane::OnLButtonDown;
    using CDockablePane::OnLButtonDblClk;

    BYTE m_restOfPane[publicPaneSize - sizeof(CDockablePane)]{};
    CSize m_sizeDefault{0, 0};
    _AFX_OCC_DIALOG_INFO* m_pOccDialogInfo = nullptr;
};
static_assert(sizeof(PaneDialog) == 1264);

PaneDialog& Pane(void* pane) { return *static_cast<PaneDialog*>(pane); }

CPoint Unpack(long long point) { return CPoint(static_cast<int>(point), static_cast<int>(point >> 32)); }

// The mouse acts on the pane at its caption only, elsewhere on the dialog.
bool IsOnCaption(PaneDialog& pane, CPoint point) {
    ::ClientToScreen(pane.m_hWnd, reinterpret_cast<POINT*>(&point));
    return pane.HitTest(point, TRUE) == HTCAPTION;
}

HBRUSH FaceBrush() {
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (BOOL& initialized = *reinterpret_cast<BOOL*>(data); !initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        initialized = TRUE;
    }
    constexpr size_t faceBrush = 0xa8;   // AFX_GLOBAL_DATA::brBtnFace
    return static_cast<HBRUSH>(reinterpret_cast<CBrush*>(data + faceBrush)->m_hObject);
}
}

// Symbol: ??0CPaneDialog@@QEAA@XZ
extern "C" void* MS_ABI impl___0CPaneDialog__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CPaneDialog);
    return ::new (pThis) PaneDialog;
}

// Symbol: ??1CPaneDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CPaneDialog__UEAA_XZ(void* pThis) {
    Pane(pThis).PaneDialog::~PaneDialog();
}

// Symbol: ?Create@CPaneDialog@@QEAAHPEB_WPEAVCWnd@@H0IIKK@Z
extern "C" int MS_ABI impl__Create_CPaneDialog__QEAAHPEB_WPEAVCWnd__H0IIKK_Z(
    void* pThis, const wchar_t* lpszWindowName, CWnd* pParentWnd, int bHasGripper,
    const wchar_t* lpszTemplateName, unsigned int nStyle, unsigned int nID,
    unsigned long dwTabbedStyle, unsigned long dwControlBarStyle) {
    auto& pane = Pane(pThis);
    pane.m_lpszBarTemplateName = lpszTemplateName;
    if (!impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__VCSize__HIKKK_Z(&pane, lpszWindowName, pParentWnd,
            pane.m_sizeDefault, bHasGripper, nID, nStyle, dwTabbedStyle, dwControlBarStyle)) return FALSE;
    pane.m_lpszBarTemplateName = nullptr;   // the string belongs to the caller
    return TRUE;
}

// Symbol: ?Create@CPaneDialog@@QEAAHPEB_WPEAVCWnd@@HIII@Z
extern "C" int MS_ABI impl__Create_CPaneDialog__QEAAHPEB_WPEAVCWnd__HIII_Z(
    void* pThis, const wchar_t* lpszWindowName, CWnd* pParentWnd, int bHasGripper,
    unsigned int nIDTemplate, unsigned int nStyle, unsigned int nID) {
    return impl__Create_CPaneDialog__QEAAHPEB_WPEAVCWnd__H0IIKK_Z(pThis, lpszWindowName, pParentWnd, bHasGripper,
        MAKEINTRESOURCEW(nIDTemplate), nStyle, nID, regularTabs, defaultPaneStyle);
}

// Symbol: ?CreateObject@CPaneDialog@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CPaneDialog__SAPEAVCObject__XZ() {
    return impl___0CPaneDialog__QEAA_XZ(::operator new(sizeof(PaneDialog)));
}

// Symbol: ?HandleInitDialog@CPaneDialog@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__HandleInitDialog_CPaneDialog__QEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam) {
    auto& pane = Pane(pThis);
    impl__HandleInitDialog_CBasePane__IEAA_J_K_J_Z(&pane, wParam, lParam);
    pane.Default();
    auto* manager = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_pOccManager;
    if (!manager || !pane.m_pOccDialogInfo) return TRUE;
    using CreateControls = BOOL (MS_ABI*)(COccManager*, CWnd*, const wchar_t*, _AFX_OCC_DIALOG_INFO*);
    constexpr unsigned createControlsByName = 9;
    return openmfc::detail::WindowSlot<CreateControls>(manager, createControlsByName)(
        manager, &pane, pane.m_lpszBarTemplateName, pane.m_pOccDialogInfo) != FALSE;
}

// Symbol: ?OnEraseBkgnd@CPaneDialog@@QEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CPaneDialog__QEAAHPEAVCDC___Z(void* pThis, CDC* pDC) {
    RECT client{};
    ::GetClientRect(Pane(pThis).m_hWnd, &client);
    if (pDC) ::FillRect(pDC->m_hDC, &client, FaceBrush());
    return TRUE;
}

// Symbol: ?OnLButtonDblClk@CPaneDialog@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CPaneDialog__QEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, long long point) {
    auto& pane = Pane(pThis);
    if (IsOnCaption(pane, Unpack(point))) pane.OnLButtonDblClk(nFlags, Unpack(point));
    else pane.Default();
}

// Symbol: ?OnLButtonDown@CPaneDialog@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CPaneDialog__QEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, long long point) {
    auto& pane = Pane(pThis);
    if (IsOnCaption(pane, Unpack(point))) pane.OnLButtonDown(nFlags, Unpack(point));
    else pane.Default();
}

// Symbol: ?OnPrintClient@CPaneDialog@@QEAA_JPEAVCDC@@I@Z
extern "C" __int64 MS_ABI impl__OnPrintClient_CPaneDialog__QEAA_JPEAVCDC__I_Z(
    void* pThis, CDC* pDC, unsigned int nFlags) {
    if (pDC && (nFlags & PRF_ERASEBKGND))
        ::SendMessageW(Pane(pThis).m_hWnd, WM_ERASEBKGND, reinterpret_cast<WPARAM>(pDC->m_hDC), 0);
    return 0;
}

// Symbol: ?OnUpdateCmdUI@CPaneDialog@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CPaneDialog__UEAAXPEAVCFrameWnd__H_Z(
    void* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    impl__OnUpdateCmdUI_CDockablePane__UEAAXPEAVCFrameWnd__H_Z(&Pane(pThis), pTarget, bDisableIfNoHndler);
}

// Symbol: ?OnWindowPosChanging@CPaneDialog@@QEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CPaneDialog__QEAAXPEAUtagWINDOWPOS___Z(
    void* pThis, WINDOWPOS* lpwndpos) {
    auto& pane = Pane(pThis);
    pane.Default();
    if (!lpwndpos || pane.CanBeResized()) return;
    CSize least(0, 0);
    pane.GetMinSize(least);
    lpwndpos->cx = (std::max)(lpwndpos->cx, static_cast<int>(least.cx));
}

// Symbol: ?SetOccDialogInfo@CPaneDialog@@UEAAHPEAU_AFX_OCC_DIALOG_INFO@@@Z
extern "C" int MS_ABI impl__SetOccDialogInfo_CPaneDialog__UEAAHPEAU_AFX_OCC_DIALOG_INFO___Z(
    void* pThis, void* pOccDialogInfo) {
    Pane(pThis).m_pOccDialogInfo = static_cast<_AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);
    return TRUE;
}
