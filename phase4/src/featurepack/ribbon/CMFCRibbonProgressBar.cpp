#include "detail/RibbonRetailVtables.h"
// CMFCRibbonProgressBar — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(CMFCRibbonBaseElement*, const CMFCRibbonBaseElement&);

// Retail mfc140u RVA 0x121940.
extern double OpenMfcRibbonImageScale();

// Retail mfc140u RVA 0x121940.
// Symbol: ?GetRegularSize@CMFCRibbonProgressBar@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonProgressBar__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonProgressBar* pThis, void* pRet, CDC* /*pDC*/) {
    // Retail RVA 0x121940 scales half the height delta, leaving width fixed.
    int height=pThis->m_nHeight; double scale=OpenMfcRibbonImageScale();
    if (scale!=1.) { int scaled=static_cast<int>(height*scale+.5); height=scaled-(scaled-height)/2; }
    BuildCSizeResult(pRet,pThis->m_nWidth,height); return pRet;
}
// Symbol: ?OnDraw@CMFCRibbonProgressBar@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonProgressBar__UEAAXPEAVCDC___Z(CMFCRibbonProgressBar* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) {
        return;
    }
    (void)CMFCVisualManager::GetInstance();
}

// Retail mfc140u RVA 0x121a20.
// Symbol: ?SetRange@CMFCRibbonProgressBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetRange_CMFCRibbonProgressBar__QEAAXHH_Z(CMFCRibbonProgressBar* pThis, int nMin, int nMax) {
    pThis->m_nMin = nMin; pThis->m_nMax = nMax; // RVA 0x121a20
}

// Retail mfc140u RVA 0x121a30.
// Symbol: ?SetPos@CMFCRibbonProgressBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetPos_CMFCRibbonProgressBar__QEAAXHH_Z(CMFCRibbonProgressBar* pThis, int nPos, int bRedraw) {
    pThis->m_nPos = (std::min)((std::max)(nPos, pThis->m_nMin), pThis->m_nMax);
    if (bRedraw) reinterpret_cast<void (MS_ABI*)(void*)>((*reinterpret_cast<void***>(pThis))[0x380/8])(pThis);
}

// Retail mfc140u RVA 0x121b10.
// Symbol: ?SetInfiniteMode@CMFCRibbonProgressBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetInfiniteMode_CMFCRibbonProgressBar__QEAAXH_Z(CMFCRibbonProgressBar* pThis, int bSet) {
    pThis->m_bInfiniteMode = bSet; // RVA 0x121b10
}

// Retail mfc140u RVA 0x121770.
// Symbol: ?CommonInit@CMFCRibbonProgressBar@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonProgressBar__IEAAXXZ(CMFCRibbonProgressBar* pThis) {
    pThis->m_nMin = pThis->m_nPos = 0; pThis->m_nMax = pThis->m_nWidth = 100; pThis->m_nHeight = 22; pThis->m_bInfiniteMode = FALSE; // RVA 0x121770
}

// Retail mfc140u RVA 0x1218d0.
// Symbol: ?CopyFrom@CMFCRibbonProgressBar@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonProgressBar__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonProgressBar* pThis, const CMFCRibbonBaseElement* src) {
    if (!pThis || !src) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, *src);
    const auto* p = static_cast<const CMFCRibbonProgressBar*>(src);
    pThis->m_nMin = p->m_nMin; pThis->m_nMax = p->m_nMax; pThis->m_nPos = p->m_nPos;
    pThis->m_nWidth = p->m_nWidth; pThis->m_nHeight = p->m_nHeight; pThis->m_bInfiniteMode = p->m_bInfiniteMode;
}

// Retail mfc140u RVA 0x121b20.
// Symbol: ?OnDrawOnList@CMFCRibbonProgressBar@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonProgressBar__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonProgressBar* pThis, CDC* pDC, void* /*CStringT<wchar_t> by-val*/, int /*nTextOffset*/,
    CRect rect, int bIsHighlighted, int bIsDisabled) {
    if (!pThis || !pDC || !pDC->GetSafeHdc() || rect.Width() <= 0 || rect.Height() <= 0) return;

    const auto& state = *pThis;

    CRect chunk = rect;
    if (!state.m_bInfiniteMode) {
        const int range = state.m_nMax - state.m_nMin;
        const int completed = range > 0 ? std::clamp(state.m_nPos - state.m_nMin, 0, range) : 0;
        chunk.right = chunk.left + (range > 0 ? ::MulDiv(rect.Width(), completed, range) : 0);
    }

    CMFCVisualManager::GetInstance()->OnDrawRibbonProgressBar(
        pDC, pThis, rect, chunk, state.m_bInfiniteMode ? TRUE : FALSE);

    const RECT drawRect = { rect.left, rect.top, rect.right, rect.bottom };
    if (bIsDisabled) {
        HBRUSH hatch = ::CreateHatchBrush(HS_BDIAGONAL, ::GetSysColor(COLOR_GRAYTEXT));
        if (hatch) {
            ::SetBkMode(pDC->GetSafeHdc(), TRANSPARENT);
            ::FillRect(pDC->GetSafeHdc(), &drawRect, hatch);
            ::DeleteObject(hatch);
        }
    } else if (bIsHighlighted) {
        ::DrawFocusRect(pDC->GetSafeHdc(), &drawRect);
    }
}

// Retail mfc140u RVA 0x121ca0.
// Symbol: ?SetACCData@CMFCRibbonProgressBar@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonProgressBar__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonProgressBar* pThis, CWnd* pParentWnd, void* data) {
    if (!pThis || !data) return FALSE;

    const auto& state = *pThis;

    CAccessibilityData& acc = *static_cast<CAccessibilityData*>(data);
    acc.m_strAccName = pThis->GetText();
    if (acc.m_strAccName.IsEmpty()) acc.m_strAccName = L"Progress";

    const int range = state.m_nMax - state.m_nMin;
    const int completed = range > 0 ? std::clamp(state.m_nPos - state.m_nMin, 0, range) : 0;
    const int percent = range > 0 ? ::MulDiv(completed, 100, range) : 0;
    wchar_t value[16] = {};
    _snwprintf(value, sizeof(value) / sizeof(value[0]) - 1, L"%d%%", percent);
    acc.m_strAccValue = value;
    acc.m_nAccRole = ROLE_SYSTEM_PROGRESSBAR;
    acc.m_bAccState = STATE_SYSTEM_READONLY;
    acc.m_nAccHit = CHILDID_SELF;

    HWND parent = pParentWnd ? pParentWnd->GetSafeHwnd() : nullptr;
    RECT location = {};
    if (parent && ::GetClientRect(parent, &location)) {
        ::MapWindowPoints(parent, nullptr, reinterpret_cast<POINT*>(&location), 2);
        acc.m_rectAccLocation = location;
    } else {
        acc.m_rectAccLocation.SetRectEmpty();
    }
    return TRUE;
}
CMFCRibbonProgressBar::CMFCRibbonProgressBar() { m_nMax = 100; m_nWidth = 100; m_nHeight = 22; OpenMfcInstallRetailVft_CMFCRibbonProgressBar(this); }
CMFCRibbonProgressBar::~CMFCRibbonProgressBar() {}
void CMFCRibbonProgressBar::OnDraw(CDC* pDC) { (void)pDC; }
CSize CMFCRibbonProgressBar::GetRegularSize(CDC* pDC) const { (void)pDC; return CSize(0, 0); }
void CMFCRibbonProgressBar::CopyFrom(const CMFCRibbonBaseElement& src) { (void)src; }
void CMFCRibbonProgressBar::OnDrawOnList(CDC* pDC, const CString& strText, int nTextOffset, CRect rect, int bIsHighlighted, int bIsDisabled) {
    (void)pDC; (void)strText; (void)nTextOffset; (void)rect; (void)bIsHighlighted; (void)bIsDisabled;
}
int CMFCRibbonProgressBar::SetACCData(CWnd* pParentWnd, CAccessibilityData& data) {
    (void)pParentWnd;

    data.m_strAccName = GetText();
    if (data.m_strAccName.IsEmpty()) {
        data.m_strAccName = L"Progress";
    }

    data.m_nAccRole = ROLE_SYSTEM_PROGRESSBAR;
    data.m_bAccState = STATE_SYSTEM_READONLY;
    data.m_nAccHit = CHILDID_SELF;
    data.m_strAccValue.Empty();
    data.m_strDescription.Empty();
    data.m_strAccKeys.Empty();
    data.m_strAccHelp.Empty();
    data.m_strAccDefAction.Empty();
    return TRUE;
}

CMFCRibbonProgressBar::CMFCRibbonProgressBar(UINT id, int width, int height) : CMFCRibbonProgressBar() { m_nID = id; m_nWidth = width; m_nHeight = height; }
