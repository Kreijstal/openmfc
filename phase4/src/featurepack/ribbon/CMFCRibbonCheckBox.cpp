#include "detail/RibbonElementSideState.h"
extern double OpenMfcRibbonImageScale();

#include "detail/RibbonRetailVtables.h"
// CMFCRibbonCheckBox — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"

// Retail entry RVA 0xf0bb0 (mfc140u) writes the CSize through its hidden result
// buffer (RDX) and calculates it from checkbox fields that are not modeled here.
// Keep the existing fallback dimensions, but honor the result-buffer ABI.
// Symbol: ?GetIntermediateSize@CMFCRibbonCheckBox@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetIntermediateSize_CMFCRibbonCheckBox__UEAA_AVCSize__PEAVCDC___Z(
    void* pThis, void* pResult, void* pDC) {
    (void)pThis;
    (void)pDC;
    if (pResult == nullptr) {
        return nullptr;
    }
    *static_cast<CSize*>(pResult) = CSize(16, 16);
    return pResult;
}
// Retail mfc140u RVA 0xf0cc0.
// Symbol: ?OnDraw@CMFCRibbonCheckBox@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCheckBox__UEAAXPEAVCDC___Z(
    void* pThis, void* pDC) {
    using openmfc::ribbon_side::VSlot;
    auto* box=static_cast<CMFCRibbonCheckBox*>(pThis); auto* dc=static_cast<CDC*>(pDC);
    if(box->m_rect.IsRectEmpty()) return;
    int side=OpenMfcRibbonImageScale()==1.?16:20;
    CRect check=box->m_rect; check.DeflateRect(box->m_szMargin.cx,box->m_szMargin.cy);
    check.left++; check.right=check.left+side;
    check.top=(check.top+check.bottom)/2-side/2; check.bottom=check.top+side;
    auto query=[&](unsigned slot){ return VSlot<int (MS_ABI*)(void*)>(box,slot)(box); };
    BOOL hot=(query(0x1b0)||query(0x1b8)) && !query(0x1c8);
    int state=box->m_bIsChecked==2?2:(query(0x1d0)||(query(0x1c0)&&hot)?1:0);
    auto* manager=CMFCVisualManager::GetInstance(); CRect copy=check;
    BOOL enabled=!query(0x1c8),pressed=query(0x1c0)&&hot;
    VSlot<void (MS_ABI*)(void*,CDC*,CRect*,int,BOOL,BOOL,BOOL)>(manager,0x358)(manager,dc,&copy,state,hot,pressed,enabled);
    COLORREF old=CLR_INVALID;
    if(box->m_bIsDisabled) {
        COLORREF color=box->m_bQuickAccessMode ? VSlot<COLORREF (MS_ABI*)(void*,int)>(manager,0x4c8)(manager,TRUE) : VSlot<COLORREF (MS_ABI*)(void*)>(manager,0x198)(manager);
        old=VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(dc,0x70)(dc,color);
    }
    CRect text(check.right+4,box->m_rect.top,box->m_rect.right,box->m_rect.bottom); copy=text;
    VSlot<int (MS_ABI*)(void*,CDC*,const CString*,CRect*,UINT,COLORREF)>(box,0x4d0)(box,dc,&box->m_strText,&copy,0x24,CLR_INVALID);
    if(old!=CLR_INVALID) VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(dc,0x70)(dc,old);
    if(query(0x1b8)) { text.OffsetRect(-2,0); text.InflateRect(0,-2); ::DrawFocusRect(dc->m_hDC,text); }
}
// Symbol: ?OnDrawOnList@CMFCRibbonCheckBox@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
// Approximation: retail delegates checkbox-list rendering to the visual manager.
// This keeps the local GDI fallback, but uses the actual by-value argument layout.
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonCheckBox__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    void* pThis, CDC* pDC, const CString* text, int textOffset, const CRect* rect,
    int isSelected, int isHighlighted) {
    (void)pThis;
    (void)text;
    (void)textOffset;
    if (pDC == nullptr || pDC->GetSafeHdc() == nullptr || rect == nullptr) {
        return;
    }
    const RECT* itemRect = reinterpret_cast<const RECT*>(rect);
    COLORREF bg = isHighlighted ? COLOR_BTNFACE : COLOR_WINDOW;
    HBRUSH brush = ::CreateSolidBrush(::GetSysColor(bg));
    if (brush != nullptr) {
        ::FillRect(pDC->GetSafeHdc(), itemRect, brush);
        ::DeleteObject(brush);
    }
    if (isSelected) {
        ::FrameRect(pDC->GetSafeHdc(), itemRect, (HBRUSH)(intptr_t)(COLOR_3DLIGHT + 1));
    }
}
CMFCRibbonCheckBox::CMFCRibbonCheckBox() { OpenMfcInstallRetailVft_CMFCRibbonCheckBox(this); }
CMFCRibbonCheckBox::~CMFCRibbonCheckBox() {}

CMFCRibbonCheckBox::CMFCRibbonCheckBox(UINT id, const wchar_t* text) : CMFCRibbonCheckBox() { m_nID = id; SetText(text); }
