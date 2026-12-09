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

//=============================================================================
// Retail object layout
//=============================================================================
// CMFCRibbonSlider is 0x1e0 bytes in retail (CreateObject, RVA 0x123ad0,
// allocates 0x1e0).  Client code built against the retail afxribbonslider.h
// allocates that size and reads the inline accessors (GetPos/GetRangeMin/
// GetRangeMax/GetWidth/GetZoomIncrement/HasZoomButtons) straight from the
// members below, so the slider state is kept at the retail offsets (record
// layout of the retail header, matching the disassembly cited per function):
//   CMFCRibbonBaseElement: m_strToolTip +0xb8, m_rect +0xc8, m_nID +0x118,
//     m_bIsHighlighted +0x13c, m_bIsPressed +0x144, m_bIsDisabled +0x148
//   CMFCRibbonSlider: m_nMin +0x180, m_nMax +0x184, m_nPos +0x188,
//     m_nZoomIncrement +0x18c, m_nWidth +0x190, m_nHighlighted +0x194,
//     m_nPressed +0x198, m_bZoomButtons +0x19c, m_rectZoomOut +0x1a0,
//     m_rectZoomIn +0x1b0, m_rectSlider +0x1c0, m_rectThumb +0x1d0
// The clean-room CMFCRibbonSlider declaration is far smaller and only covers
// the first bytes of the object; it does not overlap any offset used here.
// The ctor thunks in Thunks.cpp initialise this block the way the retail
// constructors do.  (DynCreateFactories' CreateObject still allocates the
// clean-room size -- see the shard report.)
namespace {
constexpr std::size_t kOffToolTip       = 0xb8;
constexpr std::size_t kOffRect          = 0xc8;
constexpr std::size_t kOffID            = 0x118;
constexpr std::size_t kOffIsHighlighted = 0x13c;
constexpr std::size_t kOffIsPressed     = 0x144;
constexpr std::size_t kOffIsDisabled    = 0x148;

struct SliderMembers {          // retail +0x180 .. +0x1e0
    int  m_nMin;
    int  m_nMax;
    int  m_nPos;
    int  m_nZoomIncrement;
    int  m_nWidth;
    int  m_nHighlighted;        // -1 none, 0 thumb, 1 slider, 2 zoom in, 3 zoom out
    int  m_nPressed;
    BOOL m_bZoomButtons;
    RECT m_rectZoomOut;
    RECT m_rectZoomIn;
    RECT m_rectSlider;
    RECT m_rectThumb;
};
constexpr std::size_t kOffSlider = 0x180;
static_assert(offsetof(SliderMembers, m_nZoomIncrement) + kOffSlider == 0x18c, "m_nZoomIncrement");
static_assert(offsetof(SliderMembers, m_nPressed) + kOffSlider == 0x198, "m_nPressed");
static_assert(offsetof(SliderMembers, m_bZoomButtons) + kOffSlider == 0x19c, "m_bZoomButtons");
static_assert(offsetof(SliderMembers, m_rectZoomOut) + kOffSlider == 0x1a0, "m_rectZoomOut");
static_assert(offsetof(SliderMembers, m_rectZoomIn) + kOffSlider == 0x1b0, "m_rectZoomIn");
static_assert(offsetof(SliderMembers, m_rectSlider) + kOffSlider == 0x1c0, "m_rectSlider");
static_assert(offsetof(SliderMembers, m_rectThumb) + kOffSlider == 0x1d0, "m_rectThumb");
static_assert(sizeof(SliderMembers) + kOffSlider == 0x1e0, "retail CMFCRibbonSlider is 0x1e0 bytes");
static_assert(sizeof(CMFCRibbonSlider) <= kOffToolTip, "clean-room slider stays below the retail members used here");

template <class T> inline T& At(const void* p, std::size_t off) {
    return *reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(p)) + off);
}
inline SliderMembers& S(const void* p) { return At<SliderMembers>(p, kOffSlider); }
inline RECT& ElemRect(const void* p) { return At<RECT>(p, kOffRect); }
inline CMFCRibbonBaseElement* Elem(const void* p) {
    return const_cast<CMFCRibbonBaseElement*>(static_cast<const CMFCRibbonBaseElement*>(p));
}
// IsDisabled() is slot +0x1c8 of the slider vftable (0x30bf90); the target
// (0xdf10, the base-class inline) is `mov 0x148(%rcx),%eax`, i.e. m_bIsDisabled.
inline BOOL IsDisabled(const void* p) { return At<BOOL>(p, kOffIsDisabled); }
// Redraw() is slot +0x380 of the slider vftable: ?Redraw@CMFCRibbonBaseElement@@UEAAXXZ.
inline void Redraw(void* p) { impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(Elem(p)); }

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

// CMFCRibbonSlider::GetRegularSize(CDC*) -- retail RVA 0x123fa0 (mfc140u):
//     CSize size(m_nWidth, 18);                                  // +0x190
//     double dblScale = afxGlobalData.GetRibbonImageScale();
//     if (dblScale > 1.) size.cy = (int)(((dblScale - 1.) * .5 + 1.) * size.cy + .5);
//     if (m_bZoomButtons) size.cx += 2 * size.cy;                // +0x19c
//     return size;
// Hidden return buffer in RDX after `this` (member function returning CSize).
// Symbol: ?GetRegularSize@CMFCRibbonSlider@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonSlider__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonSlider* pThis, CSize* pRet, CDC* /*pDC*/) {
    const SliderMembers& s = S(pThis);
    pRet->cx = s.m_nWidth;
    pRet->cy = 18;
    const double dblScale = RibbonImageScale();
    if (dblScale > 1.0) {
        pRet->cy = static_cast<int>(((dblScale - 1.0) * 0.5 + 1.0) * pRet->cy + 0.5);
    }
    if (s.m_bZoomButtons) pRet->cx += 2 * pRet->cy;
    return pRet;
}
// CMFCRibbonSlider::OnDraw(CDC*) -- retail RVA 0x123cf0 (mfc140u):
//     if (::IsRectEmpty(m_rect)) return;
//     if (m_bZoomButtons) {
//         VM->OnDrawRibbonSliderZoomButton(pDC, this, m_rectZoomOut, TRUE,
//             m_bIsHighlighted && m_nHighlighted == 3, m_bIsPressed && m_nPressed == 3, IsDisabled());
//         VM->OnDrawRibbonSliderZoomButton(pDC, this, m_rectZoomIn, FALSE,
//             m_bIsHighlighted && m_nHighlighted == 2, m_bIsPressed && m_nPressed == 2, IsDisabled());
//     }
//     int y = m_rectSlider.CenterPoint().y - 1;
//     VM->OnDrawRibbonSliderChannel(pDC, this, CRect(m_rectSlider.left, y, m_rectSlider.right, y + 2));
//     VM->OnDrawRibbonSliderThumb(pDC, this, m_rectThumb,
//         m_bIsHighlighted && (UINT)m_nHighlighted <= 1, m_bIsPressed && m_nPressed == 0, IsDisabled());
// (visual-manager vftable 0x31c128: +0x538 ZoomButton, +0x540 Channel,
// +0x548 Thumb -- called here as the C++ virtuals of OpenMFC's manager.)
// Symbol: ?OnDraw@CMFCRibbonSlider@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonSlider__UEAAXPEAVCDC___Z(CMFCRibbonSlider* pThis, CDC* pDC) {
    if (::IsRectEmpty(&ElemRect(pThis))) return;
    CMFCVisualManager* pVM = VisualManager();
    if (pVM == nullptr) return;
    const SliderMembers& s = S(pThis);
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
// CMFCRibbonSlider::SetPos(int, BOOL) -- retail RVA 0x124050 (mfc140u):
//     m_nPos = min(max(m_nMin, nPos), m_nMax);
//     SetThumbRect();
//     if (bRedraw) Redraw();                                     // vtable +0x380
// Symbol: ?SetPos@CMFCRibbonSlider@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetPos_CMFCRibbonSlider__QEAAXHH_Z(CMFCRibbonSlider* pThis, int nPos, int bRedraw) {
    SliderMembers& s = S(pThis);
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
CMFCRibbonSlider::CMFCRibbonSlider() { memset(_pad, 0, sizeof(_pad)); }
CMFCRibbonSlider::~CMFCRibbonSlider() {}
// CMFCRibbonSlider::CommonInit() -- retail RVA 0x123c70 (mfc140u):
//     m_nMin = 0; m_nMax = 100; m_nPos = 0; m_nZoomIncrement = 10;
//     m_nWidth = 100; m_bZoomButtons = FALSE;
//     m_rectZoomOut/m_rectZoomIn/m_rectSlider/m_rectThumb.SetRectEmpty();
//     m_nHighlighted = m_nPressed = -1;
// Symbol: ?CommonInit@CMFCRibbonSlider@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonSlider__IEAAXXZ(CMFCRibbonSlider* pThis) {
    SliderMembers& s = S(pThis);
    s.m_nMin = 0;
    s.m_bZoomButtons = FALSE;
    s.m_nMax = 100;
    s.m_nPos = 0;
    s.m_nWidth = 100;
    s.m_nZoomIncrement = 10;
    ::SetRectEmpty(&s.m_rectZoomOut);
    ::SetRectEmpty(&s.m_rectZoomIn);
    ::SetRectEmpty(&s.m_rectSlider);
    ::SetRectEmpty(&s.m_rectThumb);
    s.m_nHighlighted = -1;
    s.m_nPressed = -1;
}

// CMFCRibbonSlider::CopyFrom(const CMFCRibbonBaseElement&) -- retail RVA
// 0x123f40 (mfc140u):
//     CMFCRibbonBaseElement::CopyFrom(src);                      // 0x10350
//     m_nMin = src.m_nMin; m_nMax = src.m_nMax; m_nPos = src.m_nPos;
//     m_bZoomButtons = src.m_bZoomButtons; m_nWidth = src.m_nWidth;
// (retail casts src to CMFCRibbonSlider without a check).
// Symbol: ?CopyFrom@CMFCRibbonSlider@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonSlider__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonSlider* pThis, const CMFCRibbonBaseElement& src) {
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    SliderMembers& d = S(pThis);
    const SliderMembers& o = S(&src);
    d.m_nMin = o.m_nMin;
    d.m_nMax = o.m_nMax;
    d.m_nPos = o.m_nPos;
    d.m_bZoomButtons = o.m_bZoomButtons;
    d.m_nWidth = o.m_nWidth;
}

// CMFCRibbonSlider::GetHitTest(CPoint) const -- retail RVA 0x124520 (mfc140u):
//     if (m_rectThumb.PtInRect(point)) return 0;
//     if (m_rectSlider.PtInRect(point)) return 1;
//     if (m_rectZoomOut.PtInRect(point)) return 3;
//     if (m_rectZoomIn.PtInRect(point)) return 2;
//     return -1;
// Symbol: ?GetHitTest@CMFCRibbonSlider@@IEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__GetHitTest_CMFCRibbonSlider__IEBAHVCPoint___Z(
    const CMFCRibbonSlider* pThis, long long point) {
    const SliderMembers& s = S(pThis);
    const POINT pt = PointFrom(point);
    if (::PtInRect(&s.m_rectThumb, pt)) return 0;
    if (::PtInRect(&s.m_rectSlider, pt)) return 1;
    if (::PtInRect(&s.m_rectZoomOut, pt)) return 3;
    return ::PtInRect(&s.m_rectZoomIn, pt) ? 2 : -1;
}

// CMFCRibbonSlider::GetPosFromPoint(int x) -- retail RVA 0x1245a0 (mfc140u):
//     if (m_nMax <= m_nMin || m_rect.IsRectEmpty()) return m_nMin;
//     double dblDelta = (double)m_rectSlider.Width() / (m_nMax - m_nMin);
//     return m_nMin + (int)((x - m_rectSlider.left) / dblDelta);
// Symbol: ?GetPosFromPoint@CMFCRibbonSlider@@IEAAHH@Z
extern "C" int MS_ABI impl__GetPosFromPoint_CMFCRibbonSlider__IEAAHH_Z(
    CMFCRibbonSlider* pThis, int x) {
    const SliderMembers& s = S(pThis);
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

// CMFCRibbonSlider::OnAfterChangeRect(CDC*) -- retail RVA 0x1240e0 (mfc140u):
//     if (m_strToolTip.IsEmpty()) UpdateTooltipInfo();           // +0xb8, vtable +0x368
//     m_rectZoomOut.SetRectEmpty(); m_rectZoomIn.SetRectEmpty(); m_rectThumb.SetRectEmpty();
//     m_rectSlider = m_rect;
//     if (m_rect.IsRectEmpty()) return;
//     if (m_bZoomButtons) {
//         m_rectZoomOut = m_rectSlider; m_rectZoomOut.right = m_rectZoomOut.left + m_rectZoomOut.Height();
//         m_rectZoomIn = m_rectSlider;  m_rectZoomIn.left = m_rectZoomIn.right - m_rectZoomIn.Height();
//         m_rectSlider.left = m_rectZoomOut.right; m_rectSlider.right = m_rectZoomIn.left;
//     }
//     int cxThumb = 10, scaled when afxGlobalData.GetRibbonImageScale() > 1;
//     m_rectSlider.DeflateRect(cxThumb / 2, 0);
//     SetThumbRect();
// Slot +0x368 of the slider vftable is ?UpdateTooltipInfo@CMFCRibbonBaseElement@@UEAAXXZ
// (called statically).  m_strToolTip is a retail CStringT the clean-room base
// constructor never builds; a NULL buffer pointer there counts as empty.
// Symbol: ?OnAfterChangeRect@CMFCRibbonSlider@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonSlider__MEAAXPEAVCDC___Z(
    CMFCRibbonSlider* pThis, CDC* /*pDC*/) {
    const wchar_t* pszToolTip = At<const wchar_t*>(pThis, kOffToolTip);
    if (pszToolTip == nullptr || *reinterpret_cast<const int*>(
            reinterpret_cast<const char*>(pszToolTip) - 0x10) == 0) {
        impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ(Elem(pThis));
    }
    SliderMembers& s = S(pThis);
    ::SetRectEmpty(&s.m_rectZoomOut);
    ::SetRectEmpty(&s.m_rectZoomIn);
    ::SetRectEmpty(&s.m_rectThumb);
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
    ::InflateRect(&s.m_rectSlider, -(cxThumb / 2), 0);
    impl__SetThumbRect_CMFCRibbonSlider__IEAAXXZ(pThis);
}

// CMFCRibbonSlider::OnAutoRepeat() -- retail RVA 0x124650 (mfc140u):
//     if (m_bIsDisabled) return FALSE;                           // +0x148 (direct read)
//     if (m_nPressed == 2) { SetPos(m_nPos + m_nZoomIncrement); NotifyCommand(); }
//     else if (m_nPressed == 3) { SetPos(m_nPos - m_nZoomIncrement); NotifyCommand(); }
//     return TRUE;
// Symbol: ?OnAutoRepeat@CMFCRibbonSlider@@MEAAHXZ
extern "C" int MS_ABI impl__OnAutoRepeat_CMFCRibbonSlider__MEAAHXZ(CMFCRibbonSlider* pThis) {
    if (At<BOOL>(pThis, kOffIsDisabled)) return FALSE;
    const SliderMembers& s = S(pThis);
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

// CMFCRibbonSlider::OnLButtonUp(CPoint) -- retail RVA 0x1243e0 (mfc140u):
//     if (m_nPressed == m_nHighlighted && !IsDisabled()) {
//         switch (m_nPressed) {
//         case 2:  SetPos(m_nPos + m_nZoomIncrement); break;    // zoom in
//         case 3:  SetPos(m_nPos - m_nZoomIncrement); break;    // zoom out
//         default: SetPos(GetPosFromPoint(point.x)); break;
//         }
//         NotifyCommand();
//     }
// Symbol: ?OnLButtonUp@CMFCRibbonSlider@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonSlider__MEAAXVCPoint___Z(
    CMFCRibbonSlider* pThis, long long point) {
    const SliderMembers& s = S(pThis);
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

// CMFCRibbonSlider::OnMouseMove(CPoint) -- retail RVA 0x124470 (mfc140u):
//     if (IsDisabled()) return;
//     int nHighlightedOld = m_nHighlighted;
//     m_nHighlighted = GetHitTest(point);
//     if (nHighlightedOld != m_nHighlighted) Redraw();
//     if (m_bIsPressed && m_nPressed == 0) {                     // dragging the thumb
//         int nPos = GetPosFromPoint(point.x);
//         if (nPos != m_nPos) { SetPos(nPos); NotifyCommand(); }
//     }
// Symbol: ?OnMouseMove@CMFCRibbonSlider@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonSlider__MEAAXVCPoint___Z(
    CMFCRibbonSlider* pThis, long long point) {
    if (IsDisabled(pThis)) return;
    SliderMembers& s = S(pThis);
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

// CMFCRibbonSlider::SetThumbRect() -- retail RVA 0x124240 (mfc140u):
//     if (m_nMax <= m_nMin || m_rect.IsRectEmpty()) { m_rectThumb.SetRectEmpty(); return; }
//     m_rectThumb = m_rectSlider;
//     int x = (int)((double)m_rectSlider.Width() / (m_nMax - m_nMin) * (m_nPos - m_nMin) + .5);
//     int cxThumb = 10;
//     if (afxGlobalData.GetRibbonImageScale() > 1) {
//         cxThumb = (int)(((dblScale - 1) * .5 + 1) * 10 + .5);
//         m_rectThumb.DeflateRect(0, 4);
//     }
//     m_rectThumb.left += x - cxThumb / 2;
//     m_rectThumb.right = m_rectThumb.left + cxThumb;
// Symbol: ?SetThumbRect@CMFCRibbonSlider@@IEAAXXZ
extern "C" void MS_ABI impl__SetThumbRect_CMFCRibbonSlider__IEAAXXZ(CMFCRibbonSlider* pThis) {
    SliderMembers& s = S(pThis);
    if (s.m_nMax <= s.m_nMin || ::IsRectEmpty(&ElemRect(pThis))) {
        ::SetRectEmpty(&s.m_rectThumb);
        return;
    }
    s.m_rectThumb = s.m_rectSlider;
    const double dblDelta = static_cast<double>(s.m_rectSlider.right - s.m_rectSlider.left) /
                            static_cast<double>(s.m_nMax - s.m_nMin);
    const int x = static_cast<int>(dblDelta * static_cast<double>(s.m_nPos - s.m_nMin) + 0.5);
    int cxThumb;
    if (ScaledThumbWidth(cxThumb)) {
        ::InflateRect(&s.m_rectThumb, 0, -4);
    }
    s.m_rectThumb.left += x - cxThumb / 2;
    s.m_rectThumb.right = s.m_rectThumb.left + cxThumb;
}
