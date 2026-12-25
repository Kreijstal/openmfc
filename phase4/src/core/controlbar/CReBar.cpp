// CReBar: a control bar around the rebar control of the common controls. Each
// band holds one child window, usually a toolbar or a dialog bar.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxole.h"

#include <commctrl.h>

#include <new>

extern "C" CRuntimeClass* impl__GetThisClass_CReBar__SAPEAUCRuntimeClass__XZ();
extern "C" void impl__EraseNonClient_CControlBar__QEAAXXZ(CControlBar* bar);
extern "C" long impl__GetCommCtrlVersion__YAJPEAK0_Z(unsigned long* major, unsigned long* minor);
extern "C" void impl__AfxThrowInvalidArgException__YAXXZ();

namespace {
constexpr UINT messageSetMessageString = 0x0362;
constexpr UINT messagePopMessageString = 0x0375;
constexpr UINT defaultReBarId = 0xE804;    // AFX_IDW_REBAR
constexpr int unlimited = 32767;

// The members for chevrons and headers came with version 6.10 of the common
// controls. Older versions refuse a structure that has them.
UINT SupportedBandInfoSize() {
    struct BeforeVersion610 {
        UINT cbSize, fMask, fStyle;
        COLORREF clrFore, clrBack;
        LPWSTR lpText;
        UINT cch;
        int iImage;
        HWND hwndChild;
        UINT cxMinChild, cyMinChild, cx;
        HBITMAP hbmBack;
        UINT wID, cyChild, cyMaxChild, cyIntegral, cxIdeal;
        LPARAM lParam;
        UINT cxHeader;
    };
    unsigned long major = 0, minor = 0;
    if (FAILED(impl__GetCommCtrlVersion__YAJPEAK0_Z(&major, &minor))) return sizeof(BeforeVersion610);
    return major > 6 || (major == 6 && minor >= 10) ? sizeof(REBARBANDINFOW) : sizeof(BeforeVersion610);
}

CControlBar* ControlBarFromHandle(HWND window) {
    auto* object = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
    return object && object->IsKindOf(CControlBar::GetThisClass()) ? static_cast<CControlBar*>(object) : nullptr;
}

bool ShouldBeVisible(HWND child) {
    if (!child) return false;
    // A control bar can wait for the next layout to be shown or hidden.
    if (auto* bar = ControlBarFromHandle(child)) return bar->IsVisible() != FALSE;
    return (::GetWindowLongW(child, GWL_STYLE) & WS_VISIBLE) != 0;
}
}  // namespace

class CReBar : public CControlBar {
public:
    CReBar();
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CReBar__SAPEAUCRuntimeClass__XZ(); }
    virtual BOOL Create(CWnd* parent, DWORD controlStyle, DWORD style, UINT id);
    void OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler) override;
    INT_PTR OnToolHitTest(CPoint point, TOOLINFOW* info) const override;
    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override;
    CSize CalcDynamicLayout(int length, DWORD mode) override;
    const AFX_MSGMAP* GetMessageMap() const override;

    BOOL AddBar(CWnd* bar, REBARBANDINFOW& band, const wchar_t* text, DWORD style);
    BOOL OnNcCreate();
    void OnNcCalcSize(NCCALCSIZE_PARAMS* params);
    void OnHeightChange(LRESULT* result);
    LRESULT HandleByDefault() { return Default(); }
    void LayOutFrame();
    LRESULT HandleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
        return CReBar::WindowProc(message, wParam, lParam);
    }

protected:
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override;

private:
    REBARBANDINFOW BandInfo(int band, UINT mask);
    void ShowBandsLikeChildren(int count);
    CSize VisibleBandsSize(int count);

    UINT m_nReBarBandInfoSize;
};

CReBar::CReBar() : m_nReBarBandInfoSize(SupportedBandInfoSize()) {
    m_cxLeftBorder = m_cxRightBorder = m_cyTopBorder = m_cyBottomBorder = 0;
}

// Symbol: ??0CReBar@@QEAA@XZ
extern "C" void* impl___0CReBar__QEAA_XZ(void* pThis) {
    return new (pThis) CReBar();
}

BOOL CReBar::Create(CWnd* parent, DWORD controlStyle, DWORD style, UINT id) {
    if (!parent) return FALSE;
    const INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_COOL_CLASSES};
    if (!::InitCommonControlsEx(&controls)) return FALSE;

    m_dwStyle = style & CBRS_ALL;
    if (id == defaultReBarId) m_dwStyle |= CBRS_HIDE_INPLACE;
    // The frame places the bar, not the control itself.
    const DWORD windowStyle = (style & ~CBRS_ALL) | controlStyle | RBS_VARHEIGHT |
        CCS_NOPARENTALIGN | CCS_NOMOVEY | CCS_NODIVIDER | CCS_NORESIZE;
    const RECT nowhere{};
    return CWnd::Create(REBARCLASSNAMEW, nullptr, windowStyle, nowhere, parent, id, nullptr);
}

// Symbol: ?Create@CReBar@@UEAAHPEAVCWnd@@KKI@Z
extern "C" BOOL impl__Create_CReBar__UEAAHPEAVCWnd__KKI_Z(
    CReBar* bar, CWnd* parent, DWORD controlStyle, DWORD style, UINT id) {
    return bar->CReBar::Create(parent, controlStyle, style, id);
}

BOOL CReBar::OnNcCreate() {
    if (!Default()) return FALSE;
    // The control reports to its parent unless it is told otherwise.
    if (m_hWndOwner) DefWindowProcW(RB_SETPARENT, reinterpret_cast<WPARAM>(m_hWndOwner), 0);
    return TRUE;
}

// Symbol: ?OnNcCreate@CReBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int impl__OnNcCreate_CReBar__IEAAHPEAUtagCREATESTRUCTW___Z(CReBar* pThis, CREATESTRUCTW*) {
    return pThis->OnNcCreate();
}

REBARBANDINFOW CReBar::BandInfo(int band, UINT mask) {
    REBARBANDINFOW info{};
    info.cbSize = m_nReBarBandInfoSize;
    info.fMask = mask;
    DefWindowProcW(RB_GETBANDINFOW, band, reinterpret_cast<LPARAM>(&info));
    return info;
}

BOOL CReBar::AddBar(CWnd* bar, REBARBANDINFOW& band, const wchar_t* text, DWORD style) {
    if (!bar) impl__AfxThrowInvalidArgException__YAXXZ();
    CSize size;
    if (bar->IsKindOf(CControlBar::GetThisClass())) {
        size = static_cast<CControlBar*>(bar)->CalcFixedLayout(FALSE, m_dwStyle & CBRS_ORIENT_HORZ);
    } else {
        RECT rect{};
        ::GetWindowRect(bar->m_hWnd, &rect);
        size = CSize(rect.right - rect.left, rect.bottom - rect.top);
    }

    band.cbSize = m_nReBarBandInfoSize;
    band.fMask |= RBBIM_CHILD | RBBIM_CHILDSIZE | RBBIM_SIZE | RBBIM_STYLE;
    band.fStyle = style;
    band.hwndChild = bar->m_hWnd;
    band.cx = band.cxMinChild = size.cx;
    band.cyMinChild = size.cy;
    if (text) {
        band.fMask |= RBBIM_TEXT;
        band.lpText = const_cast<wchar_t*>(text);
    }
    if (style & RBBS_USECHEVRON) {
        // Such a band can become too narrow for its bar and then has a chevron.
        band.fMask |= RBBIM_IDEALSIZE;
        band.cxIdeal = size.cx;
        band.cxMinChild = size.cy;
    }
    if (!DefWindowProcW(RB_INSERTBANDW, static_cast<WPARAM>(-1), reinterpret_cast<LPARAM>(&band))) return FALSE;

    LayOutFrame();
    if (!(BandInfo(0, RBBIM_STYLE).fStyle & RBBS_HIDDEN)) SendMessageW(RB_MAXIMIZEBAND, 0, 0);
    return TRUE;
}

// Symbol: ?AddBar@CReBar@@QEAAHPEAVCWnd@@KKPEB_WK@Z
extern "C" int impl__AddBar_CReBar__QEAAHPEAVCWnd__KKPEB_WK_Z(
    CReBar* pThis, CWnd* pBar, unsigned long clrFore, unsigned long clrBack,
    const wchar_t* pszText, unsigned long dwStyle) {
    REBARBANDINFOW band{};
    band.fMask = RBBIM_COLORS;
    band.clrFore = clrFore;
    band.clrBack = clrBack;
    return pThis->AddBar(pBar, band, pszText, dwStyle);
}

// Symbol: ?AddBar@CReBar@@QEAAHPEAVCWnd@@PEB_WPEAVCBitmap@@K@Z
extern "C" int impl__AddBar_CReBar__QEAAHPEAVCWnd__PEB_WPEAVCBitmap__K_Z(
    CReBar* pThis, CWnd* pBar, const wchar_t* pszText, CBitmap* pbmp, unsigned long dwStyle) {
    REBARBANDINFOW band{};
    if (pbmp) {
        band.fMask = RBBIM_BACKGROUND;
        band.hbmBack = static_cast<HBITMAP>(pbmp->m_hObject);
    }
    return pThis->AddBar(pBar, band, pszText, dwStyle);
}

void CReBar::ShowBandsLikeChildren(int count) {
    for (int band = count - 1; band >= 0; --band) {
        const auto info = BandInfo(band, RBBIM_CHILD | RBBIM_STYLE);
        const bool visible = ShouldBeVisible(info.hwndChild);
        if (visible == ((info.fStyle & RBBS_HIDDEN) != 0)) DefWindowProcW(RB_SHOWBAND, band, visible);
    }
}

CSize CReBar::VisibleBandsSize(int count) {
    RECT all{};
    for (int band = count - 1; band >= 0; --band) {
        if (BandInfo(band, RBBIM_STYLE).fStyle & RBBS_HIDDEN) continue;
        RECT rect{};
        DefWindowProcW(RB_GETRECT, band, reinterpret_cast<LPARAM>(&rect));
        ::UnionRect(&all, &all, &rect);
    }
    return CSize(all.right - all.left, all.bottom - all.top);
}

CSize CReBar::CalcFixedLayout(BOOL stretch, BOOL horizontal) {
    const int count = static_cast<int>(DefWindowProcW(RB_GETBANDCOUNT, 0, 0));
    ShowBandsLikeChildren(count);
    CSize size = VisibleBandsSize(count);
    if (size.cx || size.cy) {
        CRect borders(0, 0, 0, 0);
        CalcInsideRect(borders, horizontal);
        size.cx -= borders.right - borders.left;
        size.cy -= borders.bottom - borders.top;
    }
    if (stretch) (horizontal ? size.cx : size.cy) = unlimited;
    return size;
}

// Symbol: ?CalcFixedLayout@CReBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* impl__CalcFixedLayout_CReBar__UEAA_AVCSize__HH_Z(
    CReBar* pThis, CSize* pRet, int bStretch, int bHorz) {
    return new (pRet) CSize(pThis->CReBar::CalcFixedLayout(bStretch, bHorz));
}

CSize CReBar::CalcDynamicLayout(int length, DWORD mode) {
    return CControlBar::CalcDynamicLayout(length, mode);
}

// Symbol: ?CalcDynamicLayout@CReBar@@UEAA?AVCSize@@HK@Z
extern "C" CSize* impl__CalcDynamicLayout_CReBar__UEAA_AVCSize__HK_Z(
    CReBar* bar, CSize* result, int length, DWORD mode) {
    return new (result) CSize(bar->CReBar::CalcDynamicLayout(length, mode));
}

// Symbol: ?OnEraseBkgnd@CReBar@@IEAAHPEAVCDC@@@Z
extern "C" int impl__OnEraseBkgnd_CReBar__IEAAHPEAVCDC___Z(CReBar* pThis, CDC*) {
    return static_cast<int>(pThis->HandleByDefault());
}

void CReBar::LayOutFrame() {
    if (CFrameWnd* frame = GetParentFrame()) frame->RecalcLayout(TRUE);
}

void CReBar::OnHeightChange(LRESULT* result) {
    CFrameWnd* frame = GetParentFrame();
    // The control also reports the new height of a layout that is under way.
    if (frame && !frame->m_retailTail.m_bInRecalcLayout) frame->RecalcLayout(TRUE);
    if (result) *result = 0;
}

// Symbol: ?OnHeightChange@CReBar@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void impl__OnHeightChange_CReBar__IEAAXPEAUtagNMHDR__PEA_J_Z(CReBar* pThis, NMHDR*, __int64* pResult) {
    pThis->OnHeightChange(pResult);
}

void CReBar::OnNcCalcSize(NCCALCSIZE_PARAMS* params) {
    CRect rect(params->rgrc[0]);
    CControlBar::CalcInsideRect(rect, m_dwStyle & CBRS_ORIENT_HORZ);
    params->rgrc[0] = {rect.left, rect.top, rect.right, rect.bottom};
}

// Symbol: ?OnNcCalcSize@CReBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void impl__OnNcCalcSize_CReBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CReBar* pThis, int, NCCALCSIZE_PARAMS* lpncsp) {
    pThis->OnNcCalcSize(lpncsp);
}

// Symbol: ?OnNcPaint@CReBar@@IEAAXXZ
extern "C" void impl__OnNcPaint_CReBar__IEAAXXZ(CReBar* pThis) {
    impl__EraseNonClient_CControlBar__QEAAXXZ(pThis);
}

// The control paints itself. A control bar would call DoPaint.
// Symbol: ?OnPaint@CReBar@@IEAAXXZ
extern "C" void impl__OnPaint_CReBar__IEAAXXZ(CReBar* pThis) {
    pThis->HandleByDefault();
}

// Symbol: ?OnRecalcParent@CReBar@@IEAAXXZ
extern "C" void impl__OnRecalcParent_CReBar__IEAAXXZ(CReBar* pThis) {
    pThis->LayOutFrame();
}

// Symbol: ?OnShowBand@CReBar@@IEAA_J_K_J@Z
extern "C" __int64 impl__OnShowBand_CReBar__IEAA_J_K_J_Z(CReBar* pThis, unsigned __int64, __int64) {
    // The control shows or hides the child window as well and reports its new height.
    return pThis->HandleByDefault();
}

INT_PTR CReBar::OnToolHitTest(CPoint point, TOOLINFOW* info) const {
    const HWND window = ::ChildWindowFromPointEx(m_hWnd, point, CWP_SKIPINVISIBLE);
    if (!window || window == m_hWnd) return -1;
    // The child gets the point in the coordinates of this window.
    if (auto* child = static_cast<CWnd*>(CWnd::FromHandlePermanent(window))) return child->OnToolHitTest(point, info);
    return CWnd::OnToolHitTest(point, info);
}

// Symbol: ?OnToolHitTest@CReBar@@UEBA_JVCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" INT_PTR impl__OnToolHitTest_CReBar__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const CReBar* bar, CPoint point, TOOLINFOW* info) {
    return bar->CReBar::OnToolHitTest(point, info);
}

void CReBar::OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler) {
    UpdateDialogControls(target, disableIfNoHandler);
}

// Symbol: ?OnUpdateCmdUI@CReBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void impl__OnUpdateCmdUI_CReBar__UEAAXPEAVCFrameWnd__H_Z(
    CReBar* bar, CFrameWnd* target, BOOL disableIfNoHandler) {
    bar->CReBar::OnUpdateCmdUI(target, disableIfNoHandler);
}

LRESULT CReBar::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
    // The bars in the bands send their status texts to this window.
    if (message == messageSetMessageString || message == messagePopMessageString) {
        const HWND owner = m_hWndOwner ? m_hWndOwner : ::GetParent(m_hWnd);
        return ::SendMessageW(owner, message, wParam, lParam);
    }
    return CControlBar::WindowProc(message, wParam, lParam);
}

// Symbol: ?WindowProc@CReBar@@MEAA_JI_K_J@Z
extern "C" LRESULT impl__WindowProc_CReBar__MEAA_JI_K_J_Z(
    CReBar* bar, UINT message, WPARAM wParam, LPARAM lParam) {
    return bar->HandleMessage(message, wParam, lParam);
}
