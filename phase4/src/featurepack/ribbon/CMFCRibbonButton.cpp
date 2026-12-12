#include "detail/CMFCToolBarImagesSupport.h"
#include "detail/RibbonElementSideState.h"
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(CMFCRibbonBaseElement*,long long);
extern "C" int MS_ABI impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(const CMFCRibbonBaseElement*);
extern double OpenMfcRibbonImageScale();
#include "detail/RibbonRetailVtables.h"
// CMFCRibbonButton — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-22_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CMFCRibbonBaseElementSupport.h"
#include "detail/MfccoreSupport.h"

#include "detail/RibbonContainerSupport.h"
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void* MS_ABI impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement* pThis, void* pResult);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(CMFCRibbonBaseElement*, const CMFCRibbonBaseElement&);
extern "C" BOOL impl__m_bUseMenuHandle_CMFCRibbonButton__2HA;
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBaseElement__UEAAPEAV1_I_Z(
    CMFCRibbonBaseElement* pThis, unsigned int nID);
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, unsigned int nID,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements);


extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" int MS_ABI impl__GetGroupButtonExtraWidth_CMFCRibbonButton__IEAAHXZ(CMFCRibbonButton*);
extern "C" CSize* MS_ABI impl__DrawBottomText_CMFCRibbonButton__QEAA_AVCSize__PEAVCDC__H_Z(CMFCRibbonButton*,CSize*,CDC*,int);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(CDC*,int,const CRect*,int,const CSize*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ();
namespace {
std::vector<CMFCRibbonBaseElement*> ButtonItems(const CMFCRibbonButton* button) {
    return openmfc::ribbon::Array(button->m_arSubItems);
}
}
namespace {
using openmfc::ribbon_side::VSlot;
static int ButtonQuery(const void* b,unsigned slot) { return VSlot<int (MS_ABI*)(const void*)>(b,slot)(b); }
static CSize ButtonImage(const void* b,int type) { CSize r; VSlot<CSize* (MS_ABI*)(const void*,CSize*,int)>(b,0x238)(b,&r,type); return r; }
static void ButtonMargin(CMFCRibbonButton* b,CSize size) { VSlot<void (MS_ABI*)(void*,const CSize&)>(b,0x508)(b,size); }
static void ButtonChildrenCategory(CMFCRibbonButton* b) {
    for(INT_PTR i=0;i<b->m_arSubItems.GetSize();++i) openmfc::ribbon_side::CallSetParentCategory(b->m_arSubItems[i],b->m_pParent);
}
static CString ButtonPlainText(CString text) { text.Replace(L"&&",L"\1\1"); text.Remove(L'&'); text.Replace(L"\1\1",L"&"); return text; }
static CSize ButtonMeasure(CDC* dc,const CString& text) { SIZE r{}; ::GetTextExtentPoint32W(dc->m_hAttribDC,text,text.GetLength(),&r); return CSize(r.cx,r.cy); }
}

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(CMFCRibbonBaseElement*,CWnd*,CAccessibilityData&);
// Symbol: ??0CMFCRibbonButton@@QEAA@IPEB_WPEAUHICON__@@H1HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonButton__QEAA_IPEB_WPEAUHICON____H1HH_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, HICON hIcon, int bAlwaysShowDescription,
    HICON hIconSmall, int bAutoDestroyIcon, int bAlphaBlendIcon) {
    if (!pThis) return nullptr;
    return new(pThis) CMFCRibbonButton(nID, lpszText, hIcon, bAlwaysShowDescription, hIconSmall, bAutoDestroyIcon, bAlphaBlendIcon);
}

// Retail mfc140u RVA 0xe51e0.
// Symbol: ?SetText@CMFCRibbonButton@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetText_CMFCRibbonButton__UEAAXPEB_W_Z(CMFCRibbonButton* pThis, const wchar_t* lpszText) {
    pThis->CMFCRibbonButton::SetText(lpszText);
}

// Retail mfc140u RVA 0xd77c0.
// Symbol: ?CanBeStretched@CMFCRibbonButton@@UEAAHXZ
extern "C" int MS_ABI impl__CanBeStretched_CMFCRibbonButton__UEAAHXZ(CMFCRibbonButton* pThis) {
    CSize size;
    openmfc::ribbon_side::VSlot<CSize* (MS_ABI*)(void*,CSize*,int)>(pThis,0x238)(pThis,&size,0);
    return size.cx != 0 || size.cy != 0;
}

// Retail mfc140u RVA 0xe6a40.
// Symbol: ?GetRegularSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton* pThis, void* pRet, CDC* pDC) {
    auto* b=const_cast<CMFCRibbonButton*>(pThis); ButtonChildrenCategory(b);
    if(b->m_bQuickAccessMode || b->m_bFloatyMode) return VSlot<void* (MS_ABI*)(void*,void*,CDC*)>(b,0x208)(b,pRet,pDC);
    if(!ButtonQuery(b,0x218)) return VSlot<void* (MS_ABI*)(void*,void*,CDC*)>(b,0x210)(b,pRet,pDC);
    CSize large=ButtonImage(b,0),image=ButtonImage(b,1);
    if(ButtonQuery(b,0x4b0)) { *static_cast<CSize*>(pRet)=large; return pRet; }
    int extra=impl__GetGroupButtonExtraWidth_CMFCRibbonButton__IEAAHXZ(b),width,height;
    if((large.cx || large.cy) && !b->m_bTextAlwaysOnRight) {
        ButtonMargin(b,CSize(5,1)); if(ButtonQuery(b,0x4a8)) large.cx+=2+2*b->m_szMargin.cx;
        width=(std::max)(large.cx+2*b->m_szMargin.cx,b->m_sizeTextBottom.cx+5);
        if(ButtonQuery(b,0x4a8)) width+=2;
        if(b->m_bIsDefaultMenuLook) width+=6;
        height=large.cy+1+(std::max)(b->m_sizeTextBottom.cy,large.cy+1);
    } else {
        bool right=b->m_bTextAlwaysOnRight && (large.cx || large.cy);
        if(right) { image=CSize(large.cx+2,large.cy+2); b->m_szMargin.cy=5; }
        width=image.cx+2*b->m_szMargin.cx;
        if(b->m_sizeTextRight.cx>0) { width+=b->m_sizeTextRight.cx+b->m_szMargin.cx; if(right) width+=b->m_szMargin.cx; }
        if(right) width+=b->m_szMargin.cx;
        height=(std::max)(image.cy,b->m_sizeTextRight.cy)+2*b->m_szMargin.cy;
        if(image.cy==0) height+=2*b->m_szMargin.cy;
        if(ButtonQuery(b,0x280)) { width+=ButtonQuery(b,0x490); if(b->m_bIsDefaultCommand && b->m_nID && b->m_nID!=UINT(-1) && b->m_sizeTextRight.cx>0) width+=b->m_nMenuArrowMargin; }
        if(b->m_bIsDefaultMenuLook && !b->m_bQuickAccessMode) width+=6;
    }
    BuildCSizeResult(pRet,width+extra,height); return pRet;
}

// Retail mfc140u RVA 0xe6d70.
// Symbol: ?GetCompactSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton* pThis, void* pRet, CDC* pDC) {
    auto* b=const_cast<CMFCRibbonButton*>(pThis); ButtonChildrenCategory(b);
    CSize image=ButtonImage(b,1);
    if(ButtonQuery(b,0x4b0)) { *static_cast<CSize*>(pRet)=image; return pRet; }
    int arrow=ButtonQuery(b,0x490),extra=0;
    if(!b->m_bQuickAccessMode && !b->m_bFloatyMode) {
        ButtonMargin(b,CSize(3,3)); extra=impl__GetGroupButtonExtraWidth_CMFCRibbonButton__IEAAHXZ(b);
        if(b->m_bIsDefaultMenuLook) extra+=6;
    } else {
        double scale=OpenMfcRibbonImageScale(); ButtonMargin(b,CSize(3,scale==1. ? 3 : 2));
        if(!image.cx && !image.cy) image=CSize(static_cast<int>(16*scale+.5),static_cast<int>(16*scale+.5));
    }
    int menu=0;
    if(ButtonQuery(b,0x280)) menu=b->m_bIsDefaultCommand ? arrow+b->m_szMargin.cx/2+1 : arrow-b->m_szMargin.cx/2-1;
    BuildCSizeResult(pRet,image.cx+2*b->m_szMargin.cx+extra+menu,image.cy+2*b->m_szMargin.cy); return pRet;
}

// Retail mfc140u RVA 0xe70a0.
// Symbol: ?GetIntermediateSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton* pThis, void* pRet, CDC* pDC) {
    auto* b=const_cast<CMFCRibbonButton*>(pThis); ButtonChildrenCategory(b);
    if(b->m_bQuickAccessMode || b->m_bFloatyMode) return VSlot<void* (MS_ABI*)(void*,void*,CDC*)>(b,0x208)(b,pRet,pDC);
    ButtonMargin(b,CSize(3,3)); int arrow=ButtonQuery(b,0x280) ? ButtonQuery(b,0x490) : 0;
    CSize image=ButtonImage(b,1); image.cy=(std::max)(16,image.cy);
    int offset=ButtonQuery(b,0x500)+impl__GetGroupButtonExtraWidth_CMFCRibbonButton__IEAAHXZ(b);
    BuildCSizeResult(pRet,image.cx+b->m_sizeTextRight.cx+2*b->m_szMargin.cx+1+(b->m_bIsDefaultMenuLook?6:0)+offset+arrow,
        (std::max)(image.cy,b->m_sizeTextRight.cy)+2*b->m_szMargin.cy); return pRet;
}

// Retail mfc140u RVA 0xe55d0.
// Symbol: ?OnCalcTextSize@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if(pThis->m_strText.IsEmpty() || ButtonQuery(pThis,0x4b0)) { pThis->m_sizeTextRight=pThis->m_sizeTextBottom=CSize(0,0); return; }
    if((pThis->m_sizeTextRight.cx || pThis->m_sizeTextRight.cy) && (pThis->m_sizeTextBottom.cx || pThis->m_sizeTextBottom.cy)) return;
    CString text=ButtonPlainText(pThis->m_strText);
    if(pThis->m_bAlwaysShowDescription && !pThis->m_strDescription.IsEmpty()) {
        OpenMfcRibbonImageScale(); // retail global-data initialization before fontBold
        auto select=VSlot<void* (MS_ABI*)(void*,void*)>(pDC,0x60);
        void* old=select(pDC,impl__afxGlobalData__3UAFX_GLOBAL_DATA__A+0x1c8); if(!old) AfxThrowInvalidArgException();
        CSize title=ButtonMeasure(pDC,text); select(pDC,old);
        CRect description; int height=0;
        for(int width=title.cx;width<title.cx*10;width+=10) {
            description=CRect(0,0,width,10000);
            height=VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0)(pDC,pThis->m_strDescription,pThis->m_strDescription.GetLength(),&description,0x410);
            if(height<=2*title.cy) break;
        }
        pThis->m_sizeTextRight=CSize((std::max)(title.cx,description.Width()),title.cy+(std::min)(2*title.cy,height)+2*pThis->m_szMargin.cy);
    } else pThis->m_sizeTextRight=ButtonMeasure(pDC,text);
    CSize large=ButtonImage(pThis,0);
    if(!large.cx && !large.cy) pThis->m_sizeTextBottom=CSize(0,0);
    else impl__DrawBottomText_CMFCRibbonButton__QEAA_AVCSize__PEAVCDC__H_Z(pThis,&pThis->m_sizeTextBottom,pDC,TRUE);
}
// Symbol: ?OnDraw@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) {
        return;
    }
    if (CMFCVisualManager* manager = CMFCVisualManager::GetInstance(); manager != nullptr) {
        manager->OnDrawRibbonDefaultPaneButton(pDC, pThis);
    }
}
// Symbol: ?OnDrawBorder@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) {
        return;
    }
    if (CMFCVisualManager* manager = CMFCVisualManager::GetInstance(); manager != nullptr) {
        manager->OnDrawRibbonButtonBorder(pDC, pThis);
    }
}
// Symbol: ?OnFillBackground@CMFCRibbonButton@@UEAAKPEAVCDC@@@Z
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonButton__UEAAKPEAVCDC___Z(CMFCRibbonButton* /*pThis*/, CDC* pDC) {
    const COLORREF color = FeaturePackBackgroundColor();
    return color;
}
// Retail mfc140u RVA 0xe7250: base mouse handling, menu-mode and hit checks, then virtual popup dispatch.
// Symbol: ?OnLButtonDown@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long point) {
    impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(pThis,point);
    if (!openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*)>(pThis,0x280)(pThis) ||
        impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis)) return;
    const auto* menu=reinterpret_cast<const RECT*>(&pThis->m_rectMenu);
    POINT position; std::memcpy(&position,&point,sizeof(position));
    if (!::IsRectEmpty(menu) && !::PtInRect(menu,position)) return;
    if (pThis->m_bIsDefaultCommand) {
        if (pThis->m_bIsDisabled) return;
    } else if (pThis->m_bIsDisabled && ::IsRectEmpty(reinterpret_cast<const RECT*>(&pThis->m_rectCommand))) return;
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(pThis,0x288)(pThis);
}
// CMFCRibbonButton::OnLButtonUp(CPoint) -- retail reads the flag words
// (+0x144/+0x148/+0x13c/+0x154), the rect at +0x1a8, and dispatches through
// vtable+0x4d8.  None of these exist in the clean-room declaration.
// TODO(clean-room): transcribed partially -- button interaction state is not
// modeled.
// Symbol: ?OnLButtonUp@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long /*point*/)
{
    if (!pThis) return;
}
// CMFCRibbonButton::OnMouseMove(CPoint) -- retail checks virtual IsDisabled
// (vtable+0x280), the ID range (+0x118), the rects at +0x198/+0x1a8 and the
// flags at +0x1f8/+0x1fc.  The ID is modeled but nothing else is, and the
// body largely drives mouse-over highlight state, which is not modeled.
// TODO(clean-room): transcribed partially -- button hover state is not
// modeled.
// Symbol: ?OnMouseMove@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long /*point*/)
{
    if (!pThis) return;
}
// CMFCRibbonButton::OnShowPopupMenu() -- retail (RVA 0xe7550 (mfc140u),
// about 0x490 bytes)
// builds the whole popup menu from the button's sub-items, sizes the menu
// window, tracks it, and unwinds the drop-down state.  The sub-item array
// (+0x248/+0x250/+0x258), menu state and geometry are not modeled.
// TODO(clean-room): transcribed partially -- popup-menu construction is not
// modeled.
// Symbol: ?OnShowPopupMenu@CMFCRibbonButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(
    CMFCRibbonButton* pThis)
{
    if (!pThis) return;
}

// Retail mfc140u RVA 0xe8620.
// Symbol: ?RemoveAllSubItems@CMFCRibbonButton@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(
    CMFCRibbonButton* pThis)
{
    for (INT_PTR i=0; i<pThis->m_arSubItems.GetSize(); ++i) {
        auto* child=pThis->m_arSubItems[i];
        if (child) openmfc::ribbon_side::VSlot<void* (MS_ABI*)(void*,UINT)>(child,8)(child,1);
    }
    pThis->m_arSubItems.RemoveAll();
}

// Retail mfc140u RVA 0xe85c0.
// Symbol: ?RemoveSubItem@CMFCRibbonButton@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveSubItem_CMFCRibbonButton__QEAAHH_Z(
    CMFCRibbonButton* pThis, int nIndex)
{
    if (nIndex < 0 || nIndex >= pThis->m_arSubItems.GetSize()) return FALSE;
    auto* p = pThis->m_arSubItems[nIndex];
    if (p) openmfc::ribbon_side::VSlot<void* (MS_ABI*)(void*,UINT)>(p,8)(p,1);
    pThis->m_arSubItems.RemoveAt(nIndex); return TRUE;
}
// Retail mfc140u RVA 0xe83b0.
// Symbol: ?SetACCData@CMFCRibbonButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton* pThis, CWnd* pWndParent, CAccessibilityData& data)
{
    if(!impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis,pWndParent,data)) return FALSE;
    if(ButtonQuery(pThis,0x280)) {
        data.m_nAccRole=ButtonQuery(pThis,0x4b8)?62:56;
        if(!ButtonQuery(pThis,0x4b8)) {
            data.m_bAccState|=0x40000000; data.m_strAccDefAction=L"Open";
            if(ButtonQuery(pThis,0x1d8)) { data.m_bAccState|=8; data.m_strAccDefAction=L"Close"; }
        }
    }
    return TRUE;
}
// CMFCRibbonButton::SetDescription(const wchar_t*) -- retail forwards to
// CMFCRibbonBaseElement::SetDescription and, when the flag at +0x210 is set,
// zeroes the +0x180/+0x188 pointers.  The base forwarding is implemented
// (ribbon_state side table); the flag/pointer members are not modeled.
// TODO(clean-room): transcribed partially -- the +0x180/+0x188 pointer reset
// behind the +0x210 flag is not modeled.
// Symbol: ?SetDescription@CMFCRibbonButton@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetDescription_CMFCRibbonButton__UEAAXPEB_W_Z(
    CMFCRibbonButton* pThis, const wchar_t* lpszText)
{
    if (!pThis) return;
    impl__SetDescription_CMFCRibbonBaseElement__UEAAXPEB_W_Z(pThis, lpszText);
}
// CMFCRibbonButton::SetMenu(UINT, int, int) -- retail loads the menu resource
// through the app resource handle, delegates to the HMENU overload
// (RVA 0xe52c0 (mfc140u)) and sets the resource-menu flag (+0x1f0).
// Menu/resource state is not modeled.
// TODO(clean-room): transcribed partially -- menu resource state is not
// modeled.
// Symbol: ?SetMenu@CMFCRibbonButton@@QEAAXIHH@Z
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXIHH_Z(
    CMFCRibbonButton* pThis, unsigned int /*uiMenuResID*/, int /*x*/, int /*y*/)
{
    if (!pThis) return;
}
// CMFCRibbonButton::SetMenu(HMENU, int, int) -- retail (RVA 0xe52c0 (mfc140u),
// about 0x2c0 bytes) resets +0x21c/+0x1c4, releases a non-null owned menu
// (+0x1d0 when +0x1f0 is set), and clears +0x1f0. A global branch gate then
// either stores the supplied HMENU at +0x1d0 and returns, or parses its items
// into the sub-item CArray (+0x248/+0x250/+0x258) and updates ghost-menu state
// as applicable. None of this state is modeled.
// TODO(clean-room): transcribed partially -- menu/sub-item state is not
// modeled.
// Symbol: ?SetMenu@CMFCRibbonButton@@QEAAXPEAUHMENU__@@HH@Z
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(
    CMFCRibbonButton* pThis, HMENU /*hMenu*/, int /*x*/, int /*y*/)
{
    if (!pThis) return;
}
// Retail mfc140u RVA 0xe7d00.
// Symbol: ?SetOriginal@CMFCRibbonButton@@MEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetOriginal_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton* button, CMFCRibbonBaseElement* original)
{

    button->CMFCRibbonBaseElement::SetOriginal(original);
    if (!original || !openmfc::ribbon_side::IsKindOf(original,"CMFCRibbonButton")) return;
    auto* source=static_cast<CMFCRibbonButton*>(original);
    if (source->m_arSubItems.GetSize()!=button->m_arSubItems.GetSize()) return;
    for (INT_PTR i=0;i<button->m_arSubItems.GetSize();++i)
        openmfc::ribbon_side::CallSetOriginal(button->m_arSubItems[i],source->m_arSubItems[i]);

}
// Retail mfc140u RVA 0xe79f0.
// Symbol: ?SetParentCategory@CMFCRibbonButton@@UEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonButton__UEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonButton* button, CMFCRibbonCategory* category)
{

    button->m_pParent=category;
    for (INT_PTR i=0;i<button->m_arSubItems.GetSize();++i) {
        auto* child=button->m_arSubItems[i];
        openmfc::ribbon_side::CallSetParentCategory(child,button->m_pParent);
        child->m_bIsDefaultMenuLook=!impl__m_bUseMenuHandle_CMFCRibbonButton__2HA &&
            !openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*)>(child,0x218)(child);
    }

}
// Retail mfc140u RVA 0xe8ba0.
// Symbol: ?SetParentRibbonBar@CMFCRibbonButton@@MEAAXPEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBar___Z(
    CMFCRibbonButton* button, CMFCRibbonBar* bar)
{

    button->m_pRibbonBar=bar;
    for (INT_PTR i=0;i<button->m_arSubItems.GetSize();++i)
        openmfc::ribbon_side::CallSetParentRibbonBar(button->m_arSubItems[i],bar);

}

extern "C" void MS_ABI impl__CommonInit_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton*);
// Retail constructor family RVAs 0xe4d60, 0xe4e60, 0xe4f60.
CMFCRibbonButton::CMFCRibbonButton() {
    impl__CommonInit_CMFCRibbonButton__IEAAXXZ(this);
    OpenMfcInstallRetailVft_CMFCRibbonButton(this);
}
CMFCRibbonButton::CMFCRibbonButton(UINT id, const wchar_t* text, int smallImage, int large, BOOL description)
    : CMFCRibbonButton() {
    m_nID = id; SetText(text); m_nSmallImageIndex = smallImage; m_nLargeImageIndex = large;
    m_bAlwaysShowDescription = description;
}
CMFCRibbonButton::CMFCRibbonButton(UINT id, const wchar_t* text, HICON large, BOOL description, HICON smallIcon,
                                 BOOL autoDestroy, BOOL alpha) : CMFCRibbonButton() {
    m_nID = id; SetText(text); m_hIcon = large; m_hIconSmall = smallIcon;
    m_bAlwaysShowDescription = description; m_bAutoDestroyIcon = autoDestroy; m_bAlphaBlendIcon = alpha;
}
// RVA 0xe5150 releases owned sub-items, menu, icons and native arrays.
CMFCRibbonButton::~CMFCRibbonButton() {
    OpenMfcInstallRetailVft_CMFCRibbonButton(this);
    for (INT_PTR i = 0; i < m_arSubItems.GetSize(); ++i) {
        auto* p = m_arSubItems[i];
        if (p) reinterpret_cast<void* (MS_ABI*)(void*,unsigned)>((*reinterpret_cast<void***>(p))[1])(p,1);
    }
    m_arSubItems.RemoveAll();
    if (m_bAutodestroyMenu && m_hMenu) ::DestroyMenu(m_hMenu);
    if (m_bAutoDestroyIcon) {
        if (m_hIcon) ::DestroyIcon(m_hIcon);
        if (m_hIconSmall) ::DestroyIcon(m_hIconSmall);
    }
}

void CMFCRibbonButton::SetImageIndex(int index, BOOL large) {
    (large ? m_nLargeImageIndex : m_nSmallImageIndex) = index;
}

BOOL CMFCRibbonButton::IsLargeImage() const {
    return m_bIsLargeImage;
}

CSize CMFCRibbonButton::GetImageSize(RibbonImageType type) const {
    if (m_pOriginal && openmfc::ribbon_side::IsKindOf(m_pOriginal,"CMFCRibbonButton")) return openmfc::ribbon_side::CallImageSize(m_pOriginal,type);
    const BOOL large=type==RibbonImageLarge;
    if (m_hIcon) { int side=int((large ? 32 : 16)*OpenMfcRibbonImageScale()+0.5); return CSize(side,side); }
    int index=large ? m_nLargeImageIndex : m_nSmallImageIndex;
    if(index<0) return CSize(0,0);
    if(m_pParentGroup && m_pParentGroup->m_Images.GetCount()>0) return m_pParentGroup->m_Images.GetImageSize();
    return m_pParent && index<m_pParent->GetImageCount(large) ? m_pParent->GetImageSize(large) : CSize(0,0);
}

void CMFCRibbonButton::DrawImage(CDC* dc, RibbonImageType type, CRect bounds) {
    namespace rs=openmfc::ribbon_side;
    if(auto* original=GetOriginal(); original && original->IsKindOf(impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ())) {
        BOOL disabled=original->m_bIsDisabled; CRect rect=original->m_rect;
        original->m_bIsDisabled=m_bIsDisabled; original->m_rect=m_rect;
        rs::CallDrawImage(original,dc,type,bounds);
        original->m_bIsDisabled=disabled; original->m_rect=rect; return;
    }
    // Retail 0xe7e97: a small icon alone does not enter the icon branch.
    if(m_hIcon) {
        HICON icon=type!=RibbonImageLarge && m_hIconSmall ? m_hIconSmall : m_hIcon;
        int side=type==RibbonImageLarge ? 32 : 16;
        double scale=OpenMfcRibbonImageScale(); int scaled=static_cast<int>(side*scale+.5);
        CSize size(scaled,scaled);
        if(m_bIsDisabled) {
            CMFCToolBarImages images;
            *reinterpret_cast<CSize*>(reinterpret_cast<char*>(&images)+0x68)=CSize(side,side);
            images.AddIcon(icon,m_bAlphaBlendIcon);
            tagAFXDrawState state{}; images.PrepareDrawImage(state,size,FALSE);
            images.Draw(dc,bounds.left,bounds.top,0,FALSE,TRUE,FALSE,FALSE,FALSE,255);
            images.EndDrawImage(state);
        } else {
            UINT flags=DI_NORMAL;
            if(auto* parent=rs::VSlot<CWnd* (MS_ABI*)(const void*)>(this,0x158)(this))
                flags|=(::GetWindowLongPtrW(parent->m_hWnd,GWL_EXSTYLE)&WS_EX_LAYOUTRTL) ? DI_NOMIRROR : 0;
            ::DrawIconEx(dc ? dc->m_hDC : nullptr,bounds.left,bounds.top,icon,size.cx,size.cy,0,nullptr,flags);
        }
        return;
    }
    if(m_pParentGroup && m_pParentGroup->m_Images.GetCount()>0) {
        rs::VSlot<void (MS_ABI*)(void*,CDC*,const CRect*,CMFCRibbonBaseElement*,int)>(m_pParentGroup,0x4a8)(m_pParentGroup,dc,&bounds,this,m_nSmallImageIndex);
        return;
    }
    if(m_pParent && bounds.Width()!=0 && bounds.Height()!=0)
        rs::VSlot<BOOL (MS_ABI*)(void*,CDC*,const CRect*,CMFCRibbonBaseElement*,BOOL,BOOL,BOOL)>(m_pParent,0x1b0)(m_pParent,dc,&bounds,this,type==RibbonImageLarge,GetImageIndex(type==RibbonImageLarge),FALSE);
}

// Retail mfc140u RVA 0xe84a0.
// Symbol: ?AddSubItem@CMFCRibbonButton@@QEAAXPEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButton* pThis, CMFCRibbonBaseElement* pSubItem, int nIndex) {
    // Retail RVA 0xe84a0.
    openmfc::ribbon_side::CallSetParentCategory(pSubItem,pThis->m_pParent);
    pSubItem->m_bIsDefaultMenuLook = !impl__m_bUseMenuHandle_CMFCRibbonButton__2HA && !openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*)>(pSubItem,0x218)(pSubItem);
    if (nIndex == -1) pThis->m_arSubItems.Add(pSubItem);
    else pThis->m_arSubItems.InsertAt(nIndex,pSubItem);
}

// Stub: mfc140u RVA 0xe87a0 calls the base list-box handler; only when the
// deep flag is set and +0x218 is clear does it visit sub-items (+0x250/+0x258).
// Symbol: ?AddToListBox@CMFCRibbonButton@@MEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonButton__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonButton* pThis, CMFCRibbonCommandsListBox* pWndListBox, int bDeep) {
    (void)pThis; (void)pWndListBox; (void)bDeep;
    return 0;
}

// Stub: mfc140u RVA 0xe8850 walks the sub-item array (+0x250/+0x258), calls
// each child's vtable byte offset +0x340, then tail-jumps to
// CMFCRibbonBaseElement::ClosePopupMenu (RVA 0x110a0, mfc140u). The declared
// button has neither the retail array layout nor matching virtual slots.
// Symbol: ?ClosePopupMenu@CMFCRibbonButton@@UEAAXXZ
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton* pThis) {
    (void)pThis;
}

// Retail mfc140u RVA 0xe5080.
// Symbol: ?CommonInit@CMFCRibbonButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton* pThis) {
    pThis->m_hMenu = nullptr;
    pThis->m_bRightAlignMenu = FALSE; pThis->m_bIsDefaultCommand = TRUE; pThis->m_bAutodestroyMenu = FALSE;
    pThis->m_nMenuArrowMargin = 2; pThis->m_nSmallImageIndex = pThis->m_nLargeImageIndex = -1;
    pThis->m_szMargin = CSize(3,3); pThis->m_sizeTextRight = pThis->m_sizeTextBottom = CSize(0,0);
    pThis->m_rectMenu.SetRectEmpty(); pThis->m_rectCommand.SetRectEmpty();
    pThis->m_bMenuOnBottom = pThis->m_bIsMenuHighlighted = pThis->m_bAlwaysShowDescription = pThis->m_bIsLargeImage = FALSE;
    pThis->m_bIsCommandHighlighted = pThis->m_bAutoDestroyIcon = pThis->m_bAlphaBlendIcon = FALSE;
    pThis->m_hIcon = pThis->m_hIconSmall = nullptr;
    pThis->m_bForceDrawBorder = pThis->m_bToBeClosed = pThis->m_bCreatedFromMenu = pThis->m_bIsWindowsMenu = FALSE;
    pThis->m_nWindowsMenuItems = 0; pThis->m_nWrapIndex = -1;
}

// Retail mfc140u RVA 0xe7aa0.
// Symbol: ?CopyFrom@CMFCRibbonButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton* pThis, const CMFCRibbonBaseElement* pSource) {
    // Retail RVA 0xe7aa0: ownership of shared handles is not copied.
    const auto& src = *static_cast<const CMFCRibbonButton*>(pSource);
    if (pThis->m_bAutodestroyMenu && pThis->m_hMenu) DestroyMenu(pThis->m_hMenu);
    if (pThis->m_bAutoDestroyIcon) {
        if (pThis->m_hIcon) DestroyIcon(pThis->m_hIcon);
        if (pThis->m_hIconSmall) DestroyIcon(pThis->m_hIconSmall);
    }
    impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(pThis);
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis,*pSource);
    pThis->m_nSmallImageIndex = src.m_nSmallImageIndex;
    pThis->m_nLargeImageIndex = src.m_nLargeImageIndex;
    pThis->m_hMenu = src.m_hMenu;
    pThis->m_bRightAlignMenu = src.m_bRightAlignMenu;
    pThis->m_bIsDefaultCommand = src.m_bIsDefaultCommand;
    pThis->m_szMargin = src.m_szMargin;
    pThis->m_hIcon = src.m_hIcon;
    pThis->m_hIconSmall = src.m_hIconSmall;
    pThis->m_bAlphaBlendIcon = src.m_bAlphaBlendIcon;
    pThis->m_bForceDrawBorder = src.m_bForceDrawBorder;
    pThis->m_bAlwaysShowDescription = src.m_bAlwaysShowDescription;
    pThis->m_bCreatedFromMenu = src.m_bCreatedFromMenu;
    pThis->m_bIsWindowsMenu = src.m_bIsWindowsMenu;
    pThis->m_nWindowsMenuItems = src.m_nWindowsMenuItems;
    pThis->m_bAutodestroyMenu = pThis->m_bAutoDestroyIcon = FALSE;
    for (INT_PTR i=0; i<src.m_arSubItems.GetSize(); ++i) {
        auto* from = src.m_arSubItems[i];
        auto* clone = static_cast<CMFCRibbonBaseElement*>(from->GetRuntimeClass()->CreateObject());
        openmfc::ribbon_side::CallCopyFrom(clone,*from); pThis->m_arSubItems.Add(clone);
    }
    pThis->m_nWrapIndex=src.m_nWrapIndex;
    pThis->m_arWordIndexes.Copy(src.m_arWordIndexes);
}

// Retail mfc140u RVA 0xe97e0.
// Symbol: ?DrawBottomText@CMFCRibbonButton@@QEAA?AVCSize@@PEAVCDC@@H@Z
extern "C" CSize* MS_ABI impl__DrawBottomText_CMFCRibbonButton__QEAA_AVCSize__PEAVCDC__H_Z(
    CMFCRibbonButton* pThis, CSize* pResult, CDC* pDC, int bCalcOnly) {
    *pResult=CSize(0,0);
    if(!pThis->m_pParent || pThis->m_strText.IsEmpty()) return pResult;
    CSize large=pThis->m_pParent->GetImageSize(TRUE); if(!large.cx && !large.cy) return pResult;
    CSize full=ButtonMeasure(pDC,pThis->m_strText); int arrow=0;
    if(ButtonQuery(pThis,0x280) || ButtonQuery(pThis,0x4a8)) { CSize glyph; impl__Size_CMenuImages__SA_AVCSize__XZ(&glyph); arrow=glyph.cx; double scale=OpenMfcRibbonImageScale(); if(scale>1.) arrow=static_cast<int>(arrow*scale+.5); }
    if(bCalcOnly) {
        pThis->m_nWrapIndex=-1; int best=full.cx;
        if(pThis->m_arWordIndexes.GetSize()) {
            best=0x7fff;
            for(INT_PTR i=0;i<pThis->m_arWordIndexes.GetSize();++i) {
                int index=pThis->m_arWordIndexes[i]; CString first=pThis->m_strText.Left(index),second=pThis->m_strText.Mid(index+1);
                if(!ButtonQuery(pThis,0x4a8)) { first=ButtonPlainText(first); second=ButtonPlainText(second); }
                int width=(std::max)(ButtonMeasure(pDC,first).cx,ButtonMeasure(pDC,second).cx+arrow);
                if(width<best) { best=width; pThis->m_nWrapIndex=index; }
            }
        }
        pResult->cx=best-(best&1); pResult->cy=2*full.cy; return pResult;
    }
    // Retail 0xe9b59..0xe9eaf: separate line and arrow rectangles.
    int textTop=pThis->m_rect.top+large.cy+(ButtonQuery(pThis,0x4a8)?8:6);
    UINT flags=ButtonQuery(pThis,0x4a8)?0x821:0x21;
    CRect text=pThis->m_rect; text.top=textTop; CRect arrowRect;
    auto draw=VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0);
    if(pThis->m_nWrapIndex==-1) {
        draw(pDC,pThis->m_strText,pThis->m_strText.GetLength(),&text,flags);
        if(ButtonQuery(pThis,0x280) || ButtonQuery(pThis,0x4a8)) {
            arrowRect=pThis->m_rect; arrowRect.top=textTop+full.cy+2;
            CSize glyph; impl__Size_CMenuImages__SA_AVCSize__XZ(&glyph);
            arrowRect.left=(pThis->m_rect.left+pThis->m_rect.right)/2-glyph.cx/2-1;
        }
    } else {
        CString first=pThis->m_strText.Left(pThis->m_nWrapIndex);
        draw(pDC,first,first.GetLength(),&text,flags);
        text.top=textTop+full.cy; text.right-=arrow;
        CString second=pThis->m_strText.Mid(pThis->m_nWrapIndex+1);
        draw(pDC,second,second.GetLength(),&text,flags);
        if(ButtonQuery(pThis,0x280) || ButtonQuery(pThis,0x4a8)) {
            arrowRect=text; arrowRect.top+=2;
            arrowRect.left=text.right-(text.Width()-ButtonMeasure(pDC,second).cx)/2;
        }
    }
    if(!arrowRect.IsRectEmpty()) {
        CSize glyph; impl__Size_CMenuImages__SA_AVCSize__XZ(&glyph);
        arrowRect.bottom=arrowRect.top+glyph.cy; arrowRect.right=arrowRect.left+arrow;
        CRect shadow=arrowRect; shadow.OffsetRect(0,1); CSize zero(0,0);
        int id=OpenMfcRibbonImageScale()>1.?13:0;
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC,id,&shadow,3,&zero);
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC,id,&arrowRect,pThis->m_bIsDisabled?1:0,&zero);
    }

    return pResult;
}

// Retail mfc140u RVA 0xe7dd0.
// Symbol: ?DrawImage@CMFCRibbonButton@@UEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    CMFCRibbonButton* button, CDC* dc, int type, const CRect* bounds) {
    if (button && bounds)
        button->CMFCRibbonButton::DrawImage(dc, static_cast<CMFCRibbonBaseElement::RibbonImageType>(type), *bounds);
}

// Stub: mfc140u RVA 0xe8a30 checks text-rendering context and performs text
// drawing; the required object/layout and CDC behavior are not modeled.
// Symbol: ?DrawRibbonText@CMFCRibbonButton@@UEAAHPEAVCDC@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@IK@Z
extern "C" int MS_ABI impl__DrawRibbonText_CMFCRibbonButton__UEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
    CMFCRibbonButton* pThis, CDC* pDC, const CString* strText,
    const CRect* rectText, unsigned int uiDTFlags, unsigned long clrText) {
    (void)pThis; (void)pDC; (void)strText; (void)rectText; (void)uiDTFlags; (void)clrText;
    return 0;
}

// Stub: mfc140u RVA 0xe9430 clears/rebuilds window-list sub-items, traversing
// the array at +0x248/+0x250/+0x258 and using button/window state. That array
// and the required retail button fields are absent from the declared layout.
// Symbol: ?FillWindowList@CMFCRibbonButton@@IEAAXXZ
extern "C" void MS_ABI impl__FillWindowList_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton* pThis) {
    (void)pThis;
}

// Retail mfc140u RVA 0xe8950.
// Symbol: ?FindByData@CMFCRibbonButton@@MEAAPEAVCMFCRibbonBaseElement@@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement___K_Z(
    CMFCRibbonButton* pThis, unsigned __int64 dwData) {
    if (pThis->m_dwData == dwData) return pThis;
    for (INT_PTR i=0; i<pThis->m_arSubItems.GetSize(); ++i) {
        if (auto* found = openmfc::ribbon_side::CallFindByData(pThis->m_arSubItems[i],dwData)) return found;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xe88c0.
// Symbol: ?FindByID@CMFCRibbonButton@@MEAAPEAVCMFCRibbonBaseElement@@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement__I_Z(
    CMFCRibbonButton* pThis, unsigned int uiCmdID) {
    if (pThis->m_nID == uiCmdID) return pThis;
    for (INT_PTR i=0; i<pThis->m_arSubItems.GetSize(); ++i) {
        if (auto* found = openmfc::ribbon_side::CallFindByID(pThis->m_arSubItems[i],uiCmdID)) return found;
    }
    return nullptr;
}

// Symbol: ?FindSubItemIndexByID@CMFCRibbonButton@@QEBAHI@Z
extern "C" int MS_ABI impl__FindSubItemIndexByID_CMFCRibbonButton__QEBAHI_Z(
    const CMFCRibbonButton* pThis, unsigned int uiID) {
    // Retail 0xe8560.
    auto items=ButtonItems(pThis);for(int i=0;i<int(items.size());++i) if(items[i]->GetID()==uiID) return i;return -1;
}

// Retail mfc140u RVA 0xe9110.
// Symbol: ?GetElements@CMFCRibbonButton@@MEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElements_CMFCRibbonButton__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButton* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements) {
    elements.Add(pThis);
    for (INT_PTR i=0; i<pThis->m_arSubItems.GetSize(); ++i) {
        auto* child=pThis->m_arSubItems[i];
        openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,RibbonElementArray&)>(child,0x3e8)(child,elements);
    }
}

// Retail mfc140u RVA 0xe90a0.
// Symbol: ?GetElementsByID@CMFCRibbonButton@@MEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonButton__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButton* pThis, unsigned int uiCmdID,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements) {
    impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis,uiCmdID,elements);
    for (INT_PTR i=0; i<pThis->m_arSubItems.GetSize(); ++i) openmfc::ribbon_side::CallGetElementsByID(pThis->m_arSubItems[i],uiCmdID,elements);
}

// Retail mfc140u RVA 0xe9790.
// Symbol: ?GetGroupButtonExtraWidth@CMFCRibbonButton@@IEAAHXZ
extern "C" int MS_ABI impl__GetGroupButtonExtraWidth_CMFCRibbonButton__IEAAHXZ(CMFCRibbonButton* pThis) {
    if(!pThis->m_pParentGroup) return 0;
    int count=static_cast<int>(pThis->m_pParentGroup->m_arButtons.GetSize());
    if(count==1) return 2;
    if(count==2 && pThis->m_Location!=2) return 0;
    return pThis->m_Location==2 || pThis->m_Location==3 ? 1 : 2;
}

// Retail mfc140u RVA 0xe81c0.
// Symbol: ?GetImageSize@CMFCRibbonButton@@UEBA?AVCSize@@W4RibbonImageType@CMFCRibbonBaseElement@@@Z
extern "C" CSize* MS_ABI impl__GetImageSize_CMFCRibbonButton__UEBA_AVCSize__W4RibbonImageType_CMFCRibbonBaseElement___Z(
    const CMFCRibbonButton* button, CSize* result, int type) {
    // Retail 0xe81c0.
    using namespace openmfc::ribbon;
    if(IsCompactElement(button)) {*result=button->CMFCRibbonButton::GetImageSize(static_cast<CMFCRibbonBaseElement::RibbonImageType>(type));return result;}
    auto* original=Field<CMFCRibbonBaseElement*>(button,0xe8);
    if(original&&openmfc::ribbon_side::IsKindOf(original,"CMFCRibbonButton")) {
      if(IsCompactElement(original)) *result=original->GetImageSize(static_cast<CMFCRibbonBaseElement::RibbonImageType>(type));
      else Call<void*>(original,0x238,result,type);return result;
    }
    if(Field<HICON>(button,0x1d8)) {
      auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;if(!Field<int>(data,0)) impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
      double scale=Field<BOOL>(data,0x2c0)?Field<double>(data,0x2b8):1.;int size=type?16:32;
      if(scale!=1.) size=int(.5+scale*size);*result=CSize(size,size);return result;
    }
    *result=CSize(0,0);int index=Field<int>(button,type?0x1b8:0x1bc);if(index<0) return result;
    auto* group=Field<void*>(button,0xf0);
    if(group&&!IsCompactElement(group)&&Field<int>(group,0x1b0)>0) {*result=Field<CSize>(group,0x210);return result;}
    auto* category=Field<void*>(button,0xe0);size_t strip=type?0x7d0:0x968;
    if(category&&index<Field<int>(category,strip+8)) *result=Field<CSize>(category,strip+0x68);
    return result;
}

// Partial: mfc140u RVA 0xe8c20 calls a virtual sizing method and reads button
// geometry that is not modeled. Initialize its MS ABI CRect result buffer safely.
// Symbol: ?GetKeyTipRect@CMFCRibbonButton@@MEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonButton__MEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonButton* /*pThis*/, CRect* pResult, CDC* pDC, int /*bIsMenu*/) {
    if (!pResult) return nullptr;
    return new (pResult) CRect();
}

// Retail mfc140u RVA 0xe89e0.
// Symbol: ?GetToolTipText@CMFCRibbonButton@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonButton__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonButton* pThis, CString* pResult) {
    if (!pResult) return nullptr;
    if (!pThis->m_bQuickAccessMode && pThis->m_bAlwaysShowDescription && !pThis->m_strDescription.IsEmpty()) return new(pResult) CString();
    impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
        pThis, pResult);
    return pResult;
}

// Stub: mfc140u RVA 0xe7500 calls NotifyCommand(this, 1) and returns if it is
// nonzero; otherwise it calls virtual byte slot +0x280, then calls +0x288 only
// if the first slot returns nonzero. The NotifyCommand thunk is itself a stub,
// and this declaration does not model the retail vtable slots.
// Symbol: ?OnAccDefaultAction@CMFCRibbonButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton* pThis) {
    (void)pThis;
}

// Stub: mfc140u RVA 0xe91b0 reads base strings and calls virtual slots +0x368,
// +0x4b0 and +0x238, then updates button state including +0x214; unmodeled here.
// Symbol: ?OnAfterChangeRect@CMFCRibbonButton@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC) {
    (void)pThis; (void)pDC;
}

// Stub: mfc140u RVA 0xe7480 checks interaction/highlight state, the command
// rect (+0x1a8), and parent-menu state (+0xf8); those fields are not modeled.
// CPoint is passed as an 8-byte MS ABI aggregate in RDX.
// Symbol: ?OnClick@CMFCRibbonButton@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long point) {
    (void)pThis; (void)point;
}

// Stub: mfc140u RVA 0xe6750 reads button flags/geometry and invokes virtual
// sizing/drawing methods; the button and text-rendering state are not modeled.
// Symbol: ?OnDrawOnList@CMFCRibbonButton@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonButton__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonButton* pThis, CDC* pDC, CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bHighlighted) {
    (void)pThis; (void)pDC; (void)strText; (void)nTextOffset;
    (void)rect; (void)bIsSelected; (void)bHighlighted;
}

// Stub: the ANSI twin's body at RVA 0xe9b40 (mfc140) dispatches through
// several virtual slots and reads button/menu state; the mfc140u symbol is
// unresolved by the supplied map, and that state/slot layout is not modeled.
// Symbol: ?OnKey@CMFCRibbonButton@@MEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(
    CMFCRibbonButton* pThis, int bIsMenuKey) {
    (void)pThis; (void)bIsMenuKey;
    return 0;
}

void CMFCRibbonButton::SetText(const wchar_t* text) {
    CMFCRibbonBaseElement::SetText(text);
    m_sizeTextRight = m_sizeTextBottom = CSize(0,0);
    m_arWordIndexes.RemoveAll();
    for (int i=0; (i=m_strText.Find(L' ',i)) >= 0; ++i) m_arWordIndexes.Add(i);
}
