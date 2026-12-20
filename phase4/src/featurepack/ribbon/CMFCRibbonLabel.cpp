// CMFCRibbonLabel — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonTextControls.h"

namespace rs = openmfc::ribbon_side;
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(
    CMFCRibbonBaseElement*, CDC*);
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonLabel__MEAAXPEAVCDC___Z(CMFCRibbonLabel*, CDC*);

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParentWnd, CAccessibilityData& data);

CMFCRibbonLabel::CMFCRibbonLabel() = default;
CMFCRibbonLabel::CMFCRibbonLabel(const wchar_t* text, BOOL multiline)
    : CMFCRibbonButton(0, text) {
    rs::State(this).bIsAlwaysLarge = multiline;
}
CMFCRibbonLabel::~CMFCRibbonLabel() = default;
// Symbol: ?GetIntermediateSize@CMFCRibbonLabel@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonLabel__MEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonLabel* pThis, CSize* pRet, CDC* pDC) {
    if (!pThis || !pRet) return nullptr;
    impl__OnCalcTextSize_CMFCRibbonLabel__MEAAXPEAVCDC___Z(pThis, pDC);
    const bool menu = rs::State(pThis).pParentMenu != nullptr;
    *pRet = CSize(pThis->m_labelSize.cx + (menu ? 6 : 4),
                  pThis->m_labelSize.cy + (menu ? 6 : 8));
    return pRet;
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonLabel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonLabel__MEAAXPEAVCDC___Z(
    CMFCRibbonLabel* pThis, CDC* pDC) {
    impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(pThis, pDC);
}

// Symbol: ?OnCalcTextSize@CMFCRibbonLabel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonLabel__MEAAXPEAVCDC___Z(
    CMFCRibbonLabel* pThis, CDC* pDC) {
    if (!pThis) return;
    auto& size = pThis->m_labelSize;
    size = rs::ControlTextSize(pThis, pDC);
    const auto& state = rs::State(pThis);
    HDC dc = pDC ? pDC->GetSafeHdc() : nullptr;
    if (!dc || !state.bIsAlwaysLarge || state.pParentMenu || !size.cx) return;

    // Find a narrow column that fits the caption in at most two lines.
    auto text = pThis->GetText();
    const int height = size.cy * 2;
    for (int width = 10; width < 200; width += 10) {
        RECT bounds{0, 0, width, 0};
        ::DrawTextW(dc, text.GetString(), text.GetLength(), &bounds,
                    DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        if (bounds.bottom <= height && bounds.right >= bounds.bottom) {
            size = CSize(bounds.right, bounds.bottom);
            break;
        }
    }
}

// Symbol: ?OnDraw@CMFCRibbonLabel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonLabel__MEAAXPEAVCDC___Z(
    CMFCRibbonLabel* pThis, CDC* pDC) {
    HDC dc = pDC ? pDC->GetSafeHdc() : nullptr;
    if (!pThis || !dc) return;
    const auto& state = rs::State(pThis);
    RECT bounds = state.rect;
    if (::IsRectEmpty(&bounds)) return;
    const auto caption = pThis->GetText();
    const int saved = ::SaveDC(dc);
    ::SetBkMode(dc, TRANSPARENT);
    ::SetTextColor(dc, ::GetSysColor(state.bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT));
    ::InflateRect(&bounds, -2, 0);
    UINT flags = DT_NOPREFIX | DT_END_ELLIPSIS;
    if (state.bIsAlwaysLarge && !state.pParentMenu) {
        RECT measured = bounds;
        ::DrawTextW(dc, caption.GetString(), -1, &measured, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        bounds.top += std::max(0L, (bounds.bottom - measured.bottom) / 2);
        flags |= DT_WORDBREAK | DT_CENTER;
    } else {
        flags |= DT_SINGLELINE | DT_VCENTER;
    }
    ::DrawTextW(dc, caption.GetString(), -1, &bounds, flags);
    ::RestoreDC(dc, saved);
}

// The mfc140u ordinal map contains this export, although --u does not resolve
// its RVA. The ANSI-twin body at RVA 0x10f4f0 (mfc140) calls the base method,
// writes role 0x29 and state 0, empties the default-action string, and returns
// TRUE. Bodies are byte-identical across the two images. The base thunk here is
// still a stub, so only the label-specific post-base updates are reproduced.
// Symbol: ?SetACCData@CMFCRibbonLabel@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonLabel__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonLabel* pThis, CWnd* pParentWnd, CAccessibilityData& data) {
    impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        pThis, pParentWnd, data);
    data.m_nAccRole = 0x29;
    data.m_bAccState = 0;
    data.m_strAccDefAction.Empty();
    return TRUE;
}

