#pragma once
#include "openmfc/afxmfc.h"
#include <new>
#include <oleacc.h>
#ifndef MS_ABI
#define MS_ABI
#endif
namespace {
template<class F> F RibbonSlot(const void* p, unsigned off) {
    return reinterpret_cast<F>((*reinterpret_cast<void* const* const*>(p))[off / 8]);
}
using RibbonBool = BOOL (MS_ABI*)(const void*);
using RibbonSize = CSize* (MS_ABI*)(const void*, CSize*, CDC*);
using RibbonImageSize = CSize* (MS_ABI*)(const void*, CSize*, int);
using RibbonArray = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>;
// Inline bodies in afxbaseribbonelement.h / afxribbonbutton.h. Names are
// keyed by the retail RVA so folded slots share exactly the same body.
static void MS_ABI ri_27d0() {}
static uintptr_t MS_ABI ri_71e0() { return 0; }
static BOOL MS_ABI ri_3a60() { return TRUE; }
#define RIBBON_GET(Rva, Class, Field) static auto MS_ABI ri_##Rva(const Class* p) -> decltype(p->Field) { return p->Field; }
RIBBON_GET(dee0, CMFCRibbonBaseElement, m_bIsHighlighted)
RIBBON_GET(def0, CMFCRibbonBaseElement, m_bIsFocused)
RIBBON_GET(df00, CMFCRibbonBaseElement, m_bIsPressed)
RIBBON_GET(df10, CMFCRibbonBaseElement, m_bIsDisabled)
RIBBON_GET(df20, CMFCRibbonBaseElement, m_bIsChecked)
RIBBON_GET(df30, CMFCRibbonBaseElement, m_bIsDroppedDown)
RIBBON_GET(df40, CMFCRibbonBaseElement, m_bIsAlwaysLarge)
static void MS_ABI ri_df50(CMFCRibbonBaseElement* p, BOOL compact) {
    if (!compact) {
        if (p->m_bCompactMode) {
            p->m_bIntermediateMode = RibbonSlot<RibbonBool>(p, 0x220)(p) != FALSE;
            p->m_bCompactMode = FALSE;
        }
    } else if (!p->m_bCompactMode) {
        if (p->m_bIntermediateMode) {
            if (RibbonSlot<RibbonBool>(p, 0x228)(p)) { p->m_bCompactMode = TRUE; p->m_bIntermediateMode = FALSE; }
        } else if (RibbonSlot<RibbonBool>(p, 0x220)(p)) {
            p->m_bCompactMode = FALSE; p->m_bIntermediateMode = TRUE;
        }
    }
}
static BOOL MS_ABI ri_dff0(const CMFCRibbonBaseElement* p) {
    if (RibbonSlot<RibbonBool>(p, 0x1e0)(p) || p->m_bCompactMode) return FALSE;
    return RibbonSlot<RibbonBool>(p, p->m_bIntermediateMode ? 0x228 : 0x220)(p);
}
static CSize* MS_ABI ri_e050(const CMFCRibbonBaseElement* p, CSize* out, CDC* dc) {
    return RibbonSlot<RibbonSize>(p, p->m_bIntermediateMode ? 0x210 : p->m_bCompactMode ? 0x208 : 0x200)(p, out, dc);
}
static CSize* MS_ABI ri_e0b0(const void* p, CSize* out, CDC* dc) { RibbonSlot<RibbonSize>(p, 0x200)(p, out, dc); return out; }
static void MS_ABI ri_e0e0(CMFCRibbonBaseElement* p, BOOL oneRow) {
    p->m_bIntermediateMode = p->m_bCompactMode = FALSE;
    if (p->m_pParentGroup || oneRow) {
        if (RibbonSlot<RibbonBool>(p, 0x228)(p)) p->m_bCompactMode = TRUE;
        else if (RibbonSlot<RibbonBool>(p, 0x220)(p)) p->m_bIntermediateMode = TRUE;
    } else if (!RibbonSlot<RibbonBool>(p, 0x218)(p) && RibbonSlot<RibbonBool>(p, 0x220)(p)) p->m_bIntermediateMode = TRUE;
}
static CSize* MS_ABI ri_88e0(const void*, CSize* out, int) { *out = CSize(0,0); return out; }
static void MS_ABI ri_e180(CMFCRibbonBaseElement* p, CMFCRibbonBar* bar) { p->m_pRibbonBar = bar; }
RIBBON_GET(e190, CMFCRibbonBaseElement, m_nID)
static BOOL MS_ABI ri_e1a0(void* p, CDC* dc, const CRect* rect) {
    CRect copy=*rect; RibbonSlot<void (MS_ABI*)(void*,CDC*,int,const CRect*)>(p,0x250)(p,dc,1,&copy); return TRUE;
}
static CRect* MS_ABI ri_e1e0(const void*, CRect* out, CDC*, BOOL) { *out = CRect(0,0,0,0); return out; }
static void MS_ABI ri_e1f0(CMFCRibbonBaseElement* p, RibbonArray& a) { a.Add(p); }
static BOOL MS_ABI ri_e240(const CMFCRibbonBaseElement* p) { return !p->m_pRibbonBar; }
static CMFCRibbonBaseElement* MS_ABI ri_e250(CMFCRibbonBaseElement* p) {
    return RibbonSlot<RibbonBool>(p,0x248)(p) && !p->m_rect.IsRectEmpty() ? p : nullptr;
}
static BOOL MS_ABI ri_d77a0(const CMFCRibbonButton* p) { return p->m_bIsAlwaysLarge || (p->m_nLargeImageIndex >= 0 && p->m_nSmallImageIndex < 0); }
static BOOL RibbonHasImage(const void* p, int type) {
    CSize size; RibbonSlot<RibbonImageSize>(p,0x238)(p,&size,type); return size.cx != 0 || size.cy != 0;
}
static BOOL MS_ABI ri_d77c0(const void* p) { return RibbonHasImage(p,0); }
static BOOL MS_ABI ri_d7800(const CMFCRibbonButton* p) { return !p->m_strText.IsEmpty(); }
static BOOL MS_ABI ri_d7810(const void* p) { return RibbonHasImage(p,1); }
static BOOL MS_ABI ri_d7720(const CMFCRibbonButton* p) { return p->m_hMenu || p->m_arSubItems.GetSize() > 0; }
static void MS_ABI ri_d7850(CMFCRibbonButton* p) { p->m_sizeTextRight = p->m_sizeTextBottom = CSize(0,0); }
static BOOL MS_ABI ri_d7740(const CMFCRibbonButton* p) { return p->m_bIsCommandHighlighted && RibbonSlot<RibbonBool>(p,0x1b0)(p); }
static BOOL MS_ABI ri_d7770(const CMFCRibbonButton* p) { return p->m_bIsMenuHighlighted && RibbonSlot<RibbonBool>(p,0x1b0)(p); }
RIBBON_GET(87b10, CMFCRibbonButton, m_bForceDrawBorder)
RIBBON_GET(d7870, CMFCRibbonButton, m_szMargin.cx)
static void MS_ABI ri_d7880(CMFCRibbonButton* p, const CSize& margin) { p->m_szMargin = margin; }
static int MS_ABI ri_88a0() { return -1; }
static CSize* MS_ABI ri_f0a00(const void* p, CSize* out, CDC* dc) { return RibbonSlot<RibbonSize>(p,0x210)(p,out,dc); }
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(CMFCRibbonButton*, CWnd*, CAccessibilityData&);
static BOOL MS_ABI ri_f3670(CMFCRibbonGallery* p, CWnd* wnd, CAccessibilityData& d) {
    impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(p,wnd,d); d.m_nAccRole = ROLE_SYSTEM_BUTTONDROPDOWNGRID; return TRUE;
}
static BOOL MS_ABI ri_f3710(const CMFCRibbonGallery* p) { return !p->m_bIsButtonMode || RibbonHasImage(p,0); }
static void MS_ABI ri_f36e0(CMFCRibbonGallery* p, BOOL oneRow) { ri_e0e0(p,oneRow); p->m_bResetColumns = TRUE; p->m_bIsCollapsed = FALSE; }
static BOOL MS_ABI ri_111640(const CMFCRibbonGallery* p) { return p->m_nIcons > 0; }
extern "C" void MS_ABI impl__SetNotifyParentID_CMFCRibbonGallery__IEAAXH_Z(CMFCRibbonGallery*, int);
static UINT MS_ABI ri_f3690(CMFCRibbonGallery* p) { if (p->m_bNotifyPaletteID) { impl__SetNotifyParentID_CMFCRibbonGallery__IEAAXH_Z(p,FALSE); return p->m_nPaletteID; } return p->m_nID; }
static BOOL MS_ABI ri_f36c0(const CMFCRibbonGallery* p) { return !p->m_bIsButtonMode && !p->m_bIsCollapsed; }
static void MS_ABI ri_f3750(CMFCRibbonGallery* p) { if (p->m_bSmallIcons || p->m_nPanelColumns <= 3) p->m_bIsCollapsed = TRUE; else --p->m_nPanelColumns; }
static BOOL MS_ABI ri_f57b0(const CMFCRibbonEdit* p) { return p->m_bIsHighlighted || p->m_bIsEditFocused; }
RIBBON_GET(f57d0, CMFCRibbonEdit, m_bIsEditFocused)
RIBBON_GET(f57e0, CMFCRibbonEdit, m_bHasSpinButtons)
RIBBON_GET(91da0, CMFCRibbonEdit, m_nMin)
RIBBON_GET(f57f0, CMFCRibbonEdit, m_nMax)
static BOOL MS_ABI ri_f0a30(CMFCRibbonCheckBox* p, CWnd* wnd, CAccessibilityData& d) {
    impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(p,wnd,d);
    d.m_strAccDefAction = RibbonSlot<RibbonBool>(p,0x1d0)(p) ? L"Uncheck" : L"Check";
    d.m_nAccRole = ROLE_SYSTEM_CHECKBUTTON; return TRUE;
}
static BOOL MS_ABI ri_127650(const CMFCRibbonStatusBarPane* p) { return p->m_AnimImages.GetCount() <= 0; }
static int MS_ABI ri_127640(const CMFCRibbonStatusBarPane* p) { return p->m_szMargin.cx / 2; }
static void MS_ABI ri_127660(CMFCRibbonStatusBarPane* p, const CSize& margin) { (void)margin; p->m_szMargin = CSize(9,0); }
static int MS_ABI ri_f3790(const CMFCRibbonColorButton*) { return 2; }
RIBBON_GET(f3780, CMFCRibbonColorButton, m_bSimpleButtonLook)
extern "C" CWnd* MS_ABI impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(const CMFCRibbonBaseElement*);
static CWnd* MS_ABI ri_111670(const CMFCRibbonGalleryIcon* p) { return p->m_pOwner ? RibbonSlot<CWnd* (MS_ABI*)(void*)>(p->m_pOwner,0x158)(p->m_pOwner) : impl__GetParentWnd_CMFCRibbonBaseElement__UEBAPEAVCWnd__XZ(p); }
static UINT MS_ABI ri_111650(const CMFCRibbonGalleryIcon* p) { return p->m_pOwner ? p->m_pOwner->m_nID : p->m_nID; }
static BOOL MS_ABI ri_1116a0(const CMFCRibbonGalleryIcon* p) { return !p->m_pOwner || !RibbonSlot<RibbonBool>(p->m_pOwner,0x548)(p->m_pOwner); }
static CString* MS_ABI ri_10ebc0(const CMFCRibbonLinkCtrl* p, CString* out) { return new(out) CString(p->m_strLink); }
static CSize* MS_ABI ri_d78a0(const CMFCRibbonApplicationButton* p, CSize* out, int) { *out = p->m_Image.GetImageSize(); return out; }
extern "C" int MS_ABI impl__ShowMainMenu_CMFCRibbonApplicationButton__IEAAHXZ(void*);
static void MS_ABI ri_d78b0(void* p) { impl__ShowMainMenu_CMFCRibbonApplicationButton__IEAAHXZ(p); }
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CRibbonUndoLabel__UEBAPEAUCRuntimeClass__XZ(const void*);
static CRuntimeClass* MS_ABI ri_128690(const void* p) { return impl__GetRuntimeClass_CRibbonUndoLabel__UEBAPEAUCRuntimeClass__XZ(p); }
static void MS_ABI ri_128590(CMFCRibbonButton* p, CDC* dc) {
    CRect rect = p->m_rect; rect.InflateRect(-5,0);
    RibbonSlot<int (MS_ABI*)(void*,CDC*,const CString*,const CRect*,UINT,COLORREF)>(p,0x4d0)(p,dc,&p->m_strText,&rect,0x24,COLORREF(-1));
}
#undef RIBBON_GET
} // namespace
