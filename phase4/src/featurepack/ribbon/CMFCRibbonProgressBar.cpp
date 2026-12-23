// CMFCRibbonProgressBar — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"

#include "detail/RibbonElementSideState.h"
#include "detail/VirtualCall.h"

extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement*, const CMFCRibbonBaseElement&);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
double OpenMfcRibbonImageScale();

static_assert(offsetof(CMFCRibbonProgressBar, m_nMin) == 0x180);
static_assert(offsetof(CMFCRibbonProgressBar, m_bInfiniteMode) == 0x194);

CMFCRibbonProgressBar::CMFCRibbonProgressBar() = default;
CMFCRibbonProgressBar::CMFCRibbonProgressBar(UINT id, int width, int height)
    : m_nWidth(width), m_nHeight(height) {
    m_nID = id;
    SetID(id);
}
CMFCRibbonProgressBar::~CMFCRibbonProgressBar() = default;

void CMFCRibbonProgressBar::CommonInit() {
    m_nMin = m_nPos = 0;
    m_nMax = m_nWidth = 100;
    m_nHeight = 22;
    m_bInfiniteMode = FALSE;
}

CSize CMFCRibbonProgressBar::GetRegularSize(CDC*) {
    const auto scaled = static_cast<int>(m_nHeight * OpenMfcRibbonImageScale() + 0.5);
    return CSize(m_nWidth, scaled - (scaled - m_nHeight) / 2);
}

void CMFCRibbonProgressBar::SetRange(int minimum, int maximum) {
    m_nMin = minimum;
    m_nMax = maximum;
}

void CMFCRibbonProgressBar::SetPos(int position, BOOL redraw) {
    m_nPos = (std::min)(m_nMax, (std::max)(m_nMin, position));
    if (redraw) openmfc::detail::Virtual<112>(impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ)(this);
}

void CMFCRibbonProgressBar::SetInfiniteMode(BOOL enabled) {
    m_bInfiniteMode = enabled;
}

void CMFCRibbonProgressBar::CopyFrom(const CMFCRibbonBaseElement& source) {
    if (&source == this || !openmfc::ribbon_side::IsKindOf(&source, "CMFCRibbonProgressBar")) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(this, source);
    const auto& src = static_cast<const CMFCRibbonProgressBar&>(source);
    m_nID = GetID();
    m_nMin = src.m_nMin;
    m_nMax = src.m_nMax;
    m_nPos = src.m_nPos;
    m_nWidth = src.m_nWidth;
    m_nHeight = src.m_nHeight;
    m_bInfiniteMode = src.m_bInfiniteMode;
}

namespace {
void DrawProgress(CDC* dc, CMFCRibbonProgressBar* bar, CRect rect) {
    if (!dc || !dc->GetSafeHdc() || rect.IsRectEmpty() || bar->m_nMax <= bar->m_nMin) return;
    const auto range = static_cast<long long>(bar->m_nMax) - bar->m_nMin;
    const auto done = static_cast<long long>(std::clamp(bar->m_nPos, bar->m_nMin, bar->m_nMax)) - bar->m_nMin;
    CRect chunk = rect;
    chunk.right = chunk.left + static_cast<int>(done * rect.Width() / range);
    chunk.DeflateRect(1, 1);
    CMFCVisualManager::GetInstance()->OnDrawRibbonProgressBar(dc, bar, rect, chunk, bar->m_bInfiniteMode);
}
}

void CMFCRibbonProgressBar::OnDraw(CDC* dc) {
    CRect rect = rect;
    rect.DeflateRect(5, 5);
    DrawProgress(dc, this, rect);
}

void CMFCRibbonProgressBar::OnDrawOnList(CDC* dc, CString text, int textOffset,
                                         CRect rect, int highlighted, int disabled) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || rect.IsRectEmpty()) return;
    const int saved = ::SaveDC(hdc);
    if (disabled) ::SetTextColor(hdc, ::GetSysColor(COLOR_GRAYTEXT));
    else if (highlighted) ::SetTextColor(hdc, ::GetSysColor(COLOR_HIGHLIGHTTEXT));
    ::SetBkMode(hdc, TRANSPARENT);
    rect.left += textOffset;
    CRect gauge = rect;
    gauge.left = (std::max)(gauge.left, gauge.right - (std::min)(rect.Width() / 2, m_nWidth));
    gauge.DeflateRect(2, 3);
    rect.right = gauge.left - 4;
    ::DrawTextW(hdc, text, -1, rect, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    DrawProgress(dc, this, gauge);
    if (saved) ::RestoreDC(hdc, saved);
}

int CMFCRibbonProgressBar::SetACCData(CWnd* parent, CAccessibilityData& data) {
    if (!impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, data))
        return FALSE;
    data.m_nAccRole = ROLE_SYSTEM_PROGRESSBAR;
    data.m_strAccDefAction.Empty();
    data.m_bAccState = 0;
    wchar_t value[24]{};
    _snwprintf(value, _countof(value) - 1, L"%d", m_nPos);
    data.m_strAccValue = value;
    return TRUE;
}

// Symbol: ?GetRegularSize@CMFCRibbonProgressBar@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonProgressBar__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonProgressBar* pThis, CSize* result, CDC* dc) {
    if (pThis && result) *result = pThis->CMFCRibbonProgressBar::GetRegularSize(dc);
    return result;
}
// Symbol: ?OnDraw@CMFCRibbonProgressBar@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonProgressBar__UEAAXPEAVCDC___Z(CMFCRibbonProgressBar* pThis, CDC* pDC) {
    if (pThis) pThis->CMFCRibbonProgressBar::OnDraw(pDC);
}
// Symbol: ?SetRange@CMFCRibbonProgressBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetRange_CMFCRibbonProgressBar__QEAAXHH_Z(CMFCRibbonProgressBar* pThis, int nMin, int nMax) {
    if (pThis) pThis->SetRange(nMin, nMax);
}
// Symbol: ?SetPos@CMFCRibbonProgressBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetPos_CMFCRibbonProgressBar__QEAAXHH_Z(CMFCRibbonProgressBar* pThis, int nPos, int bRedraw) {
    if (pThis) pThis->SetPos(nPos, bRedraw);
}
// Symbol: ?SetInfiniteMode@CMFCRibbonProgressBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetInfiniteMode_CMFCRibbonProgressBar__QEAAXH_Z(CMFCRibbonProgressBar* pThis, int bSet) {
    if (pThis) pThis->SetInfiniteMode(bSet);
}
// Symbol: ?CommonInit@CMFCRibbonProgressBar@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonProgressBar__IEAAXXZ(CMFCRibbonProgressBar* pThis) {
    if (pThis) pThis->CommonInit();
}
// Symbol: ?CopyFrom@CMFCRibbonProgressBar@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonProgressBar__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonProgressBar* pThis, const CMFCRibbonBaseElement* src) {
    if (pThis && src) pThis->CMFCRibbonProgressBar::CopyFrom(*src);
}
// Symbol: ?OnDrawOnList@CMFCRibbonProgressBar@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonProgressBar__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonProgressBar* pThis, CDC* dc, CString label, int offset, CRect rect, int highlighted, int disabled) {
    if (pThis) pThis->CMFCRibbonProgressBar::OnDrawOnList(dc, label, offset, rect, highlighted, disabled);
}
// Symbol: ?SetACCData@CMFCRibbonProgressBar@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonProgressBar__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonProgressBar* pThis, CWnd* pParentWnd, void* data) {
    return pThis && data && pThis->CMFCRibbonProgressBar::SetACCData(pParentWnd, *static_cast<CAccessibilityData*>(data));
}
