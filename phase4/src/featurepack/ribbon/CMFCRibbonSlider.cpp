#include "detail/RibbonRetailVtables.h"
// CMFCRibbonSlider — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"

#include <cstddef>
#include <cstdio>
#include <cstring>

extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src);

extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(
    CMFCRibbonBaseElement* pThis, long long point);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pThis);
extern "C" void MS_ABI impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pThis);
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(
    const CMFCRibbonBaseElement* pThis);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParent, CAccessibilityData& data);
extern "C" int MS_ABI impl__DrawTextW_CDC__QEAAHPEB_WHPEAUTAGRECT__I_Z(
    void* pDC, const wchar_t* lpszString, int nCount, RECT* lpRect, unsigned int nFormat);
extern "C" void MS_ABI impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
    void* pThis, const wchar_t* pszSrc);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);

namespace {
constexpr std::size_t kOffToolTip=0xb8, kOffRect=0xc8, kOffID=0x118;
constexpr std::size_t kOffIsHighlighted=0x13c, kOffIsPressed=0x144, kOffIsDisabled=0x148;
template <class T> inline T& At(const void* p, std::size_t off) {
    return *reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(p)) + off);
}
inline CMFCRibbonSlider& S(const void* p) { return *const_cast<CMFCRibbonSlider*>(static_cast<const CMFCRibbonSlider*>(p)); }
inline RECT& ElemRect(const void* p) { return At<RECT>(p, kOffRect); }
inline CMFCRibbonBaseElement* Elem(const void* p) {
    return const_cast<CMFCRibbonBaseElement*>(static_cast<const CMFCRibbonBaseElement*>(p));
}
// IsDisabled() is slot +0x1c8 of the slider vftable (0x30bf90); the target
// (0xdf10, the base-class inline) is `mov 0x148(%rcx),%eax`, i.e. m_bIsDisabled.
inline BOOL IsDisabled(const void* p) { return reinterpret_cast<BOOL (MS_ABI*)(const void*)>((*reinterpret_cast<void* const* const*>(p))[0x1c8/8])(p); }
// Redraw() is slot +0x380 of the slider vftable: ?Redraw@CMFCRibbonBaseElement@@UEAAXXZ.
inline void Redraw(void* p) { reinterpret_cast<void (MS_ABI*)(void*)>((*reinterpret_cast<void***>(p))[0x380/8])(p); }

inline CMFCVisualManager* VisualManager() {
    // CMFCVisualManager::GetInstance() as this tree reads it (see
    // CMFCRibbonBar::OnFillBackground): the exported m_pVisManager static;
    // retail's inlined getter would create the default manager instead.
    return static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
}

// afxGlobalData.GetRibbonImageScale() behind the one-time Initialize gate
// (retail: afxGlobalData+0 at 0x1803c1620, Initialize 0x6a790,
// m_dblRibbonImageScale +0x2b8 / m_bIsRibbonImageScale +0x2c0).
inline double RibbonImageScale() {
    unsigned char* gd = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    int gate; std::memcpy(&gate, gd, sizeof gate);
    if (gate == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(gd);
        const int one = 1; std::memcpy(gd, &one, sizeof one);
    }
    int bScale; std::memcpy(&bScale, gd + 0x2c0, sizeof bScale);
    double dbl = 1.0;
    if (bScale != 0) std::memcpy(&dbl, gd + 0x2b8, sizeof dbl);
    return dbl;
}
// The scaled thumb width retail computes inline in OnAfterChangeRect and
// SetThumbRect: 10, or (int)(((scale - 1) * 0.5 + 1) * 10 + 0.5) when scale > 1.
inline bool ScaledThumbWidth(int& nWidth) {
    nWidth = 10;
    const double dblScale = RibbonImageScale();
    if (!(dblScale > 1.0)) return false;
    nWidth = static_cast<int>(((dblScale - 1.0) * 0.5 + 1.0) * 10.0 + 0.5);
    return true;
}
inline POINT PointFrom(long long point) {
    POINT pt;
    pt.x = static_cast<LONG>(static_cast<unsigned int>(static_cast<unsigned long long>(point) & 0xffffffffu));
    pt.y = static_cast<LONG>(static_cast<unsigned int>(static_cast<unsigned long long>(point) >> 32));
    return pt;
}
} // namespace

extern "C" void MS_ABI impl__SetThumbRect_CMFCRibbonSlider__IEAAXXZ(CMFCRibbonSlider* pThis);
extern "C" void MS_ABI impl__NotifyCommand_CMFCRibbonSlider__IEAAXXZ(CMFCRibbonSlider* pThis);
extern "C" int MS_ABI impl__GetHitTest_CMFCRibbonSlider__IEBAHVCPoint___Z(const CMFCRibbonSlider* pThis, long long point);
extern "C" int MS_ABI impl__GetPosFromPoint_CMFCRibbonSlider__IEAAHH_Z(CMFCRibbonSlider* pThis, int x);
extern "C" void MS_ABI impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(CMFCRibbonSlider* pThis, int nPos, int bRedraw);

// Retail mfc140u RVA 0x123fa0.
// Symbol: ?GetRegularSize@CMFCRibbonSlider@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonSlider__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonSlider* pThis, CSize* pRet, CDC* /*pDC*/) {
    const CMFCRibbonSlider& s = S(pThis);
    pRet->cx = s.m_nWidth;
    pRet->cy = 18;
    const double dblScale = RibbonImageScale();
    if (dblScale > 1.0) {
        pRet->cy = static_cast<int>(((dblScale - 1.0) * 0.5 + 1.0) * pRet->cy + 0.5);
    }
    if (s.m_bZoomButtons) pRet->cx += 2 * pRet->cy;
    return pRet;
}

// Retail mfc140u RVA 0x123cf0.
// Symbol: ?OnDraw@CMFCRibbonSlider@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonSlider__UEAAXPEAVCDC___Z(CMFCRibbonSlider* pThis, CDC* pDC) {
    if (::IsRectEmpty(&ElemRect(pThis))) return;
    CMFCVisualManager* pVM = VisualManager();
    if (pVM == nullptr) return;
    const CMFCRibbonSlider& s = S(pThis);
    const BOOL bHighlighted = At<BOOL>(pThis, kOffIsHighlighted);
    const BOOL bPressed = At<BOOL>(pThis, kOffIsPressed);
    if (s.m_bZoomButtons) {
        pVM->OnDrawRibbonSliderZoomButton(pDC, pThis, CRect(s.m_rectZoomOut), TRUE,
            bHighlighted && s.m_nHighlighted == 3, bPressed && s.m_nPressed == 3, IsDisabled(pThis));
        pVM->OnDrawRibbonSliderZoomButton(pDC, pThis, CRect(s.m_rectZoomIn), FALSE,
            bHighlighted && s.m_nHighlighted == 2, bPressed && s.m_nPressed == 2, IsDisabled(pThis));
    }
    const int y = (s.m_rectSlider.top + s.m_rectSlider.bottom) / 2 - 1;
    pVM->OnDrawRibbonSliderChannel(pDC, pThis, CRect(s.m_rectSlider.left, y, s.m_rectSlider.right, y + 2));
    pVM->OnDrawRibbonSliderThumb(pDC, pThis, CRect(s.m_rectThumb),
        bHighlighted && static_cast<unsigned int>(s.m_nHighlighted) <= 1u,
        bPressed && s.m_nPressed == 0, IsDisabled(pThis));
}
// CMFCRibbonSlider::SetRange(int, int) -- retail RVA 0x121a20 (mfc140u, folded
// with CMFCRibbonProgressBar::SetRange): m_nMin = nMin; m_nMax = nMax.
// Symbol: ?SetRange@CMFCRibbonSlider@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetRange_CMFCRibbonSlider__QEAAXHH_Z(CMFCRibbonSlider* pThis, int nMin, int nMax) {
    S(pThis).m_nMin = nMin;
    S(pThis).m_nMax = nMax;
}

// Retail mfc140u RVA 0x124050.
// Symbol: ?SetPos@CMFCRibbonSlider@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(CMFCRibbonSlider* pThis, int nPos, int bRedraw) {
    CMFCRibbonSlider& s = S(pThis);
    int v = (s.m_nMin > nPos) ? s.m_nMin : nPos;
    if (v >= s.m_nMax) v = s.m_nMax;
    s.m_nPos = v;
    impl__SetThumbRect_CMFCRibbonSlider__IEAAXXZ(pThis);
    if (bRedraw) Redraw(pThis);
}
// CMFCRibbonSlider::SetZoomButtons(BOOL) -- retail RVA 0x1240d0: m_bZoomButtons = bSet.
// Symbol: ?SetZoomButtons@CMFCRibbonSlider@@QEAAXH@Z
extern "C" void MS_ABI impl__SetZoomButtons_CMFCRibbonSlider__QEAAXH_Z(CMFCRibbonSlider* pThis, int bSet) {
    S(pThis).m_bZoomButtons = bSet;
}
// CMFCRibbonSlider::SetZoomIncrement(int) -- retail RVA 0x1240c0: m_nZoomIncrement = n.
// Symbol: ?SetZoomIncrement@CMFCRibbonSlider@@QEAAXH@Z
extern "C" void MS_ABI impl__SetZoomIncrement_CMFCRibbonSlider__QEAAXH_Z(CMFCRibbonSlider* pThis, int nDelta) {
    S(pThis).m_nZoomIncrement = nDelta;
}
// The clean-room C++ constructor only clears the declared opaque tail.  The
// retail member initialisation (RVA 0x123b10: four CRects zeroed, then
// CommonInit) is performed by the exported constructor thunks in Thunks.cpp,
// which are only reached with retail-sized (0x1e0-byte) client storage.
CMFCRibbonSlider::CMFCRibbonSlider() { m_nMax = m_nWidth = 100; m_nZoomIncrement = 10; m_nHighlighted = m_nPressed = -1; OpenMfcInstallRetailVft_CMFCRibbonSlider(this); }
CMFCRibbonSlider::~CMFCRibbonSlider() {}

// Retail mfc140u RVA 0x123c70.
// Symbol: ?CommonInit@CMFCRibbonSlider@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonSlider__IEAAXXZ(CMFCRibbonSlider* pThis) {
    CMFCRibbonSlider& s = S(pThis);
    s.m_nMin = 0;
    s.m_bZoomButtons = FALSE;
    s.m_nMax = 100;
    s.m_nPos = 0;
    s.m_nWidth = 100;
    s.m_nZoomIncrement = 10;
    ::SetRectEmpty(static_cast<RECT*>(s.m_rectZoomOut));
    ::SetRectEmpty(static_cast<RECT*>(s.m_rectZoomIn));
    ::SetRectEmpty(static_cast<RECT*>(s.m_rectSlider));
    ::SetRectEmpty(static_cast<RECT*>(s.m_rectThumb));
    s.m_nHighlighted = -1;
    s.m_nPressed = -1;
}

// Retail mfc140u RVA 0x123f40.
// Symbol: ?CopyFrom@CMFCRibbonSlider@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonSlider__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonSlider* pThis, const CMFCRibbonBaseElement& src) {
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    CMFCRibbonSlider& d = S(pThis);
    const CMFCRibbonSlider& o = S(&src);
    d.m_nMin = o.m_nMin;
    d.m_nMax = o.m_nMax;
    d.m_nPos = o.m_nPos;
    d.m_bZoomButtons = o.m_bZoomButtons;
    d.m_nWidth = o.m_nWidth;
}

// Retail mfc140u RVA 0x124520.
// Symbol: ?GetHitTest@CMFCRibbonSlider@@IEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__GetHitTest_CMFCRibbonSlider__IEBAHVCPoint___Z(
    const CMFCRibbonSlider* pThis, long long point) {
    const CMFCRibbonSlider& s = S(pThis);
    const POINT pt = PointFrom(point);
    if (::PtInRect(static_cast<const RECT*>(s.m_rectThumb), pt)) return 0;
    if (::PtInRect(static_cast<const RECT*>(s.m_rectSlider), pt)) return 1;
    if (::PtInRect(static_cast<const RECT*>(s.m_rectZoomOut), pt)) return 3;
    return ::PtInRect(static_cast<const RECT*>(s.m_rectZoomIn), pt) ? 2 : -1;
}

// Retail mfc140u RVA 0x1245a0.
// Symbol: ?GetPosFromPoint@CMFCRibbonSlider@@IEAAHH@Z
extern "C" int MS_ABI impl__GetPosFromPoint_CMFCRibbonSlider__IEAAHH_Z(
    CMFCRibbonSlider* pThis, int x) {
    const CMFCRibbonSlider& s = S(pThis);
    if (s.m_nMax <= s.m_nMin || ::IsRectEmpty(&ElemRect(pThis))) return s.m_nMin;
    const double dblDelta = static_cast<double>(s.m_rectSlider.right - s.m_rectSlider.left) /
                            static_cast<double>(s.m_nMax - s.m_nMin);
    return static_cast<int>(static_cast<double>(x - s.m_rectSlider.left) / dblDelta) + s.m_nMin;
}

// CMFCRibbonSlider::IsAutoRepeatMode(int&) const -- retail RVA 0x124630
// (mfc140u): return m_nPressed == 2 || m_nPressed == 3; nDelay is not written.
// Symbol: ?IsAutoRepeatMode@CMFCRibbonSlider@@MEBAHAEAH@Z
extern "C" int MS_ABI impl__IsAutoRepeatMode_CMFCRibbonSlider__MEBAHAEAH_Z(
    const CMFCRibbonSlider* pThis, int* /*pDelay*/) {
    return static_cast<unsigned int>(S(pThis).m_nPressed - 2) <= 1u;
}

// CMFCRibbonSlider::NotifyCommand() -- retail RVA 0x1246b0 (mfc140u):
//     if (m_nID == 0 || m_nID == (UINT)-1) return;               // +0x118
//     CMFCRibbonBar* pRibbonBar = GetTopLevelRibbonBar();        // 0x10140
//     if (pRibbonBar == NULL) return;
//     CWnd* pWndParent = CWnd::FromHandle(::GetParent(pRibbonBar->GetSafeHwnd()));
//     if (pWndParent == NULL) return;
//     ::SendMessageW(pWndParent->GetSafeHwnd(), WM_COMMAND, m_nID, 0);
// (retail reads m_hWnd at +0x40 directly.)
// Symbol: ?NotifyCommand@CMFCRibbonSlider@@IEAAXXZ
extern "C" void MS_ABI impl__NotifyCommand_CMFCRibbonSlider__IEAAXXZ(CMFCRibbonSlider* pThis) {
    const UINT nID = At<UINT>(pThis, kOffID);
    if (nID - 1u > 0xfffffffdu) return;
    CMFCRibbonBar* pRibbonBar = impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(pThis);
    if (pRibbonBar == nullptr) return;
    CWnd* pWndParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pRibbonBar->m_hWnd));
    if (pWndParent == nullptr) return;
    ::SendMessageW(pWndParent->m_hWnd, WM_COMMAND, At<UINT>(pThis, kOffID), 0);
}

// Retail mfc140u RVA 0x1240e0.
// Symbol: ?OnAfterChangeRect@CMFCRibbonSlider@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonSlider__MEAAXPEAVCDC___Z(
    CMFCRibbonSlider* pThis, CDC* /*pDC*/) {
    const wchar_t* pszToolTip = At<const wchar_t*>(pThis, kOffToolTip);
    if (pszToolTip == nullptr || *reinterpret_cast<const int*>(
            reinterpret_cast<const char*>(pszToolTip) - 0x10) == 0) {
        reinterpret_cast<void (MS_ABI*)(void*)>((*reinterpret_cast<void***>(pThis))[0x368/8])(pThis);
    }
    CMFCRibbonSlider& s = S(pThis);
    ::SetRectEmpty(static_cast<RECT*>(s.m_rectZoomOut));
    ::SetRectEmpty(static_cast<RECT*>(s.m_rectZoomIn));
    ::SetRectEmpty(static_cast<RECT*>(s.m_rectThumb));
    s.m_rectSlider = ElemRect(pThis);
    if (::IsRectEmpty(&ElemRect(pThis))) return;
    if (s.m_bZoomButtons) {
        s.m_rectZoomOut = s.m_rectSlider;
        s.m_rectZoomOut.right = s.m_rectZoomOut.left + (s.m_rectZoomOut.bottom - s.m_rectZoomOut.top);
        s.m_rectZoomIn = s.m_rectSlider;
        s.m_rectZoomIn.left = s.m_rectZoomIn.right - (s.m_rectZoomIn.bottom - s.m_rectZoomIn.top);
        s.m_rectSlider.right = s.m_rectZoomIn.left;
        s.m_rectSlider.left = s.m_rectZoomOut.right;
    }
    int cxThumb;
    (void)ScaledThumbWidth(cxThumb);
    ::InflateRect(static_cast<RECT*>(s.m_rectSlider), -(cxThumb / 2), 0);
    impl__SetThumbRect_CMFCRibbonSlider__IEAAXXZ(pThis);
}

// Retail mfc140u RVA 0x124650.
// Symbol: ?OnAutoRepeat@CMFCRibbonSlider@@MEAAHXZ
extern "C" int MS_ABI impl__OnAutoRepeat_CMFCRibbonSlider__MEAAHXZ(CMFCRibbonSlider* pThis) {
    if (At<BOOL>(pThis, kOffIsDisabled)) return FALSE;
    const CMFCRibbonSlider& s = S(pThis);
    if (s.m_nPressed == 2) {
        impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(pThis, s.m_nZoomIncrement + s.m_nPos, TRUE);
        impl__NotifyCommand_CMFCRibbonSlider__IEAAXXZ(pThis);
    } else if (s.m_nPressed == 3) {
        impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(pThis, s.m_nPos - s.m_nZoomIncrement, TRUE);
        impl__NotifyCommand_CMFCRibbonSlider__IEAAXXZ(pThis);
    }
    return TRUE;
}

// CMFCRibbonSlider::OnDrawOnList(CDC*, CString, int, CRect, BOOL, BOOL) --
// retail RVA 0x124710 (mfc140u):
//     const int nSliderWidth = rect.Height() * 2;
//     BOOL bIsDisabled = m_bIsDisabled; m_bIsDisabled = FALSE;   // +0x148
//     CRect rectText = rect; rectText.left += nTextOffset; rectText.right -= nSliderWidth;
//     rectText.DeflateRect(3, 0);
//     pDC->DrawText(strText, strText.GetLength(), rectText,
//                   DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);   // 0x824, CDC vtable +0xe0
//     int y = rect.CenterPoint().y - 1;
//     CRect rectChannel(rect.right - nSliderWidth, y, rect.right, y + 2);
//     VM->OnDrawRibbonSliderChannel(pDC, this, rectChannel);      // VM +0x540
//     CRect rectThumb = rect;
//     rectThumb.left = (2 * rect.right - nSliderWidth) / 2 - 2;
//     rectThumb.right = (rectThumb.left + rect.right) / 2 + 2;   // as the code computes it
//     rectThumb.DeflateRect(0, 1);
//     VM->OnDrawRibbonSliderThumb(pDC, this, rectThumb, FALSE, FALSE, FALSE);   // VM +0x548
//     m_bIsDisabled = bIsDisabled;
// The last two BOOL parameters are not read.  DrawText goes through OpenMFC's
// CDC::DrawText(LPCTSTR,int,LPRECT,UINT) thunk.
// Symbol: ?OnDrawOnList@CMFCRibbonSlider@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonSlider__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonSlider* pThis, CDC* pDC, CString strText, int nTextOffset,
    CRect rect, int /*bIsHighlighted*/, int /*bIsDisabled*/) {
    const int nSliderWidth = (rect.bottom - rect.top) * 2;
    BOOL& bDisabledRef = At<BOOL>(pThis, kOffIsDisabled);
    const BOOL bWasDisabled = bDisabledRef;
    bDisabledRef = FALSE;

    RECT rectText = {rect.left, rect.top, rect.right, rect.bottom};
    rectText.left += nTextOffset;
    rectText.right -= nSliderWidth;
    ::InflateRect(&rectText, -3, 0);
    impl__DrawTextW_CDC__QEAAHPEB_WHPEAUTAGRECT__I_Z(
        pDC, static_cast<const wchar_t*>(strText), strText.GetLength(), &rectText, 0x824);

    const int right = rect.right;
    const int y = (rect.top + rect.bottom) / 2 - 1;
    CMFCVisualManager* pVM = VisualManager();
    if (pVM != nullptr) {
        pVM->OnDrawRibbonSliderChannel(pDC, pThis, CRect(right - nSliderWidth, y, right, y + 2));
    }
    RECT rectThumb = {rect.left, rect.top, rect.right, rect.bottom};
    rectThumb.left = (2 * right - nSliderWidth) / 2 - 2;
    rectThumb.right = (rectThumb.left + right) / 2 + 2;
    ::InflateRect(&rectThumb, 0, -1);
    pVM = VisualManager();
    if (pVM != nullptr) {
        pVM->OnDrawRibbonSliderThumb(pDC, pThis, CRect(rectThumb), FALSE, FALSE, FALSE);
    }
    bDisabledRef = bWasDisabled;
}

// CMFCRibbonSlider::OnLButtonDown(CPoint) -- retail RVA 0x124380 (mfc140u):
//     CMFCRibbonBaseElement::OnLButtonDown(point);               // 0x10000
//     if (IsDisabled()) return;                                  // vtable +0x1c8
//     m_nPressed = GetHitTest(point);
//     Redraw();                                                  // vtable +0x380
// Symbol: ?OnLButtonDown@CMFCRibbonSlider@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonSlider__MEAAXVCPoint___Z(
    CMFCRibbonSlider* pThis, long long point) {
    impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(pThis, point);
    if (IsDisabled(pThis)) return;
    S(pThis).m_nPressed = impl__GetHitTest_CMFCRibbonSlider__IEBAHVCPoint___Z(pThis, point);
    Redraw(pThis);
}

// Retail mfc140u RVA 0x1243e0.
// Symbol: ?OnLButtonUp@CMFCRibbonSlider@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonSlider__MEAAXVCPoint___Z(
    CMFCRibbonSlider* pThis, long long point) {
    const CMFCRibbonSlider& s = S(pThis);
    if (s.m_nPressed != s.m_nHighlighted || IsDisabled(pThis)) return;
    int nPos;
    switch (s.m_nPressed) {
    case 2: nPos = s.m_nZoomIncrement + s.m_nPos; break;
    case 3: nPos = s.m_nPos - s.m_nZoomIncrement; break;
    default: nPos = impl__GetPosFromPoint_CMFCRibbonSlider__IEAAHH_Z(pThis, PointFrom(point).x); break;
    }
    impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(pThis, nPos, TRUE);
    impl__NotifyCommand_CMFCRibbonSlider__IEAAXXZ(pThis);
}

// Retail mfc140u RVA 0x124470.
// Symbol: ?OnMouseMove@CMFCRibbonSlider@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonSlider__MEAAXVCPoint___Z(
    CMFCRibbonSlider* pThis, long long point) {
    if (IsDisabled(pThis)) return;
    CMFCRibbonSlider& s = S(pThis);
    const int nHighlightedOld = s.m_nHighlighted;
    s.m_nHighlighted = impl__GetHitTest_CMFCRibbonSlider__IEBAHVCPoint___Z(pThis, point);
    if (s.m_nHighlighted != nHighlightedOld) Redraw(pThis);
    if (At<BOOL>(pThis, kOffIsPressed) != 0 && s.m_nPressed == 0) {
        const int nPos = impl__GetPosFromPoint_CMFCRibbonSlider__IEAAHH_Z(pThis, PointFrom(point).x);
        if (nPos != s.m_nPos) {
            impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(pThis, nPos, TRUE);
            impl__NotifyCommand_CMFCRibbonSlider__IEAAXXZ(pThis);
        }
    }
}

// CMFCRibbonSlider::SetACCData(CWnd*, CAccessibilityData&) -- retail RVA
// 0x1248d0 (mfc140u):
//     if (!CMFCRibbonBaseElement::SetACCData(pParent, data)) return FALSE;   // 0x11200
//     data.m_nAccRole = ROLE_SYSTEM_SLIDER;                      // 0x33
//     data.m_strAccDefAction.Empty();
//     data.m_bAccState = 0;
//     data.m_strAccValue.Format(L"%d", m_nPos);
//     return TRUE;
// Symbol: ?SetACCData@CMFCRibbonSlider@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonSlider__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonSlider* pThis, CWnd* pParent, CAccessibilityData& data) {
    if (!impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, pParent, data)) {
        return FALSE;
    }
    data.m_nAccRole = 0x33;
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(&data.m_strAccDefAction, L"");
    data.m_bAccState = 0;
    wchar_t szPos[16];
    std::swprintf(szPos, sizeof(szPos) / sizeof(szPos[0]), L"%d", S(pThis).m_nPos);
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(&data.m_strAccValue, szPos);
    return TRUE;
}

// Retail mfc140u RVA 0x124240.
// Symbol: ?SetThumbRect@CMFCRibbonSlider@@IEAAXXZ
extern "C" void MS_ABI impl__SetThumbRect_CMFCRibbonSlider__IEAAXXZ(CMFCRibbonSlider* pThis) {
    CMFCRibbonSlider& s = S(pThis);
    if (s.m_nMax <= s.m_nMin || ::IsRectEmpty(&ElemRect(pThis))) {
        ::SetRectEmpty(static_cast<RECT*>(s.m_rectThumb));
        return;
    }
    s.m_rectThumb = s.m_rectSlider;
    const double dblDelta = static_cast<double>(s.m_rectSlider.right - s.m_rectSlider.left) /
                            static_cast<double>(s.m_nMax - s.m_nMin);
    const int x = static_cast<int>(dblDelta * static_cast<double>(s.m_nPos - s.m_nMin) + 0.5);
    int cxThumb;
    if (ScaledThumbWidth(cxThumb)) {
        ::InflateRect(static_cast<RECT*>(s.m_rectThumb), 0, -4);
    }
    s.m_rectThumb.left += x - cxThumb / 2;
    s.m_rectThumb.right = s.m_rectThumb.left + cxThumb;
}

CMFCRibbonSlider::CMFCRibbonSlider(UINT id, int width) : CMFCRibbonSlider() { m_nID = id; m_nWidth = width; }
