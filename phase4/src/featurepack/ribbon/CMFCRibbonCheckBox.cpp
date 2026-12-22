// CMFCRibbonCheckBox — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonTextControls.h"

namespace rs = openmfc::ribbon_side;
namespace {
void DrawCheckBox(CMFCRibbonCheckBox* button, CDC* dc, RECT bounds, const CString& text,
                  int offset, bool highlighted, bool disabled) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!button || !hdc || ::IsRectEmpty(&bounds)) return;
    const auto& state = rs::State(button);
    const int saved = ::SaveDC(hdc);
    if (highlighted)
        ::FillRect(hdc, &bounds, ::GetSysColorBrush(COLOR_3DLIGHT));
    const int side = std::min<LONG>(16, bounds.bottom - bounds.top);
    const int top = (bounds.top + bounds.bottom - side) / 2;
    RECT box{bounds.left + 2, top, bounds.left + side + 2, top + side};
    UINT flags = state.bIsRadio ? DFCS_BUTTONRADIO : DFCS_BUTTONCHECK;
    if (state.bIsChecked) flags |= DFCS_CHECKED;
    if (state.bIsPressed) flags |= DFCS_PUSHED;
    if (disabled) flags |= DFCS_INACTIVE;
    ::DrawFrameControl(hdc, &box, DFC_BUTTON, flags);
    if (state.bIsFocused) ::DrawFocusRect(hdc, &bounds);
    bounds.left += std::max(offset, side + 8);
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, ::GetSysColor(disabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT));
    ::DrawTextW(hdc, text.GetString(), text.GetLength(), &bounds,
                DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::RestoreDC(hdc, saved);
}
} // namespace

// Symbol: ?GetIntermediateSize@CMFCRibbonCheckBox@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonCheckBox__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonCheckBox* pThis, CSize* pResult, CDC* pDC) {
    if (!pThis || !pResult) return nullptr;
    const CSize text = rs::ControlTextSize(pThis, pDC);
    *pResult = CSize(text.cx + 28, std::max<int>(16, text.cy) + 6);
    return pResult;
}
// Symbol: ?OnDraw@CMFCRibbonCheckBox@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCheckBox__UEAAXPEAVCDC___Z(
    CMFCRibbonCheckBox* pThis, CDC* pDC) {
    if (!pThis) return;
    const auto& state = rs::State(pThis);
    DrawCheckBox(pThis, pDC, state.rect, pThis->GetText(), 24, state.bIsHighlighted, state.bIsDisabled);
}
// Symbol: ?OnDrawOnList@CMFCRibbonCheckBox@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonCheckBox__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonCheckBox* pThis, CDC* pDC, const CString* text, int textOffset, const CRect* rect,
    int highlighted, int disabled) {
    if (pThis && rect)
        DrawCheckBox(pThis, pDC, {rect->left, rect->top, rect->right, rect->bottom},
                     text ? *text : pThis->GetText(), textOffset, highlighted, disabled);
}

CMFCRibbonCheckBox::CMFCRibbonCheckBox() = default;
CMFCRibbonCheckBox::~CMFCRibbonCheckBox() = default;
