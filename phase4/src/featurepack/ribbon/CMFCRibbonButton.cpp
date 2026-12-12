#include "detail/RibbonElementSideState.h"
#include "detail/ModuleThreadStateSupport.h"
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd*,RECT*);
extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd*);
extern "C" HWND MS_ABI impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(HWND,HWND*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__FillWindowList_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton*);
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(void*,void*,const void*,int);
extern "C" void* MS_ABI impl___0CMFCPopupMenu__QEAA_XZ(void*);
extern "C" void MS_ABI impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(CMFCRibbonBaseElement*,CMFCPopupMenu*);
extern "C" void MS_ABI impl__SetPreferedSize_CMFCRibbonPanelMenuBar__IEAAXVCSize___Z(void*,long long);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
namespace {
// CMDIFrameWndEx fields consumed at retail RVA 0xe9511 / 0xe96d3.
struct ButtonMdiFrameView {
    unsigned char frame[0x1d8];
    HWND mdiClient;
    CString windowsText;
    HMENU windowMenu;
    UINT windowsCommand;
    unsigned char flags[12];
    BOOL alwaysShowWindows;
};
static_assert(offsetof(ButtonMdiFrameView,mdiClient)==0x1d8);
static_assert(offsetof(ButtonMdiFrameView,windowsText)==0x1e0);
static_assert(offsetof(ButtonMdiFrameView,windowsCommand)==0x1f0);
static_assert(offsetof(ButtonMdiFrameView,alwaysShowWindows)==0x200);
}

class CMFCRibbonDefaultPanelButton;
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(const CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__HideKeyTips_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar*);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
extern "C" void MS_ABI impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(CMFCRibbonPanel*,CMFCRibbonBaseElement*);
extern "C" CMFCRibbonPanelMenu* MS_ABI impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(CMFCRibbonPanel*,CMFCRibbonDefaultPanelButton*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByOrigin_CMFCRibbonPanelMenuBar__QEBAPEAVCMFCRibbonBaseElement__PEAV2__Z(const void*,CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(CMFCRibbonBaseElement*,int);

extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(CMFCRibbonBaseElement*,long long);
extern "C" int MS_ABI impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(const CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*,int);
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonBaseElement__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(CMFCRibbonBaseElement*,CMFCRibbonCommandsListBox*,int);
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(CMFCRibbonButton*,HMENU,int,int);
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(CMFCRibbonButton*,CMFCRibbonBaseElement*,int);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*,const wchar_t*);
namespace { POINT RibbonPoint(long long value) { POINT p; memcpy(&p,&value,sizeof p); return p; } }

#include "detail/CMFCToolBarImagesSupport.h"
extern "C" BOOL impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA;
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
// Retail mfc140u RVA 0xe7300.
// Symbol: ?OnLButtonUp@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonButton__MEAAXVCPoint___Z(CMFCRibbonButton* pThis,long long point) {
    BOOL pressed=pThis->m_bIsPressed || impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis);
    if(pThis->m_bIsDisabled || !pressed || !pThis->m_bIsHighlighted) return;
    if(pThis->m_bIsDroppedDown) {
        if(pThis->m_rectCommand.IsRectEmpty() || !::PtInRect(pThis->m_rectCommand,RibbonPoint(point)) || !impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis)) return;
    } else if(!pThis->m_rectCommand.IsRectEmpty() && !::PtInRect(pThis->m_rectCommand,RibbonPoint(point))) return;
    VSlot<void (MS_ABI*)(void*,long long)>(pThis,0x4d8)(pThis,point);
}
// Retail mfc140u RVA 0xe73c0.
// Symbol: ?OnMouseMove@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonButton__MEAAXVCPoint___Z(CMFCRibbonButton* pThis,long long point) {
    if(!ButtonQuery(pThis,0x280) || pThis->m_nID-1>0xfffffffdU) return;
    BOOL menu=pThis->m_bIsMenuHighlighted, command=pThis->m_bIsCommandHighlighted;
    pThis->m_bIsMenuHighlighted=::PtInRect(pThis->m_rectMenu,RibbonPoint(point));
    pThis->m_bIsCommandHighlighted=::PtInRect(pThis->m_rectCommand,RibbonPoint(point));
    if(menu==pThis->m_bIsMenuHighlighted && command==pThis->m_bIsCommandHighlighted) return;
    openmfc::ribbon_side::CallRedraw(pThis);
    if(pThis->m_pParentMenu) VSlot<void (MS_ABI*)(void*,void*)>(pThis->m_pParentMenu,0x8b8)(pThis->m_pParentMenu,pThis);
}
// Retail mfc140u RVA 0xe7550.
// Symbol: ?OnShowPopupMenu@CMFCRibbonButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(
    CMFCRibbonButton* pThis)
{
    if(ButtonQuery(pThis,0x1d8)) return;
    auto* parent=VSlot<CWnd* (MS_ABI*)(void*)>(pThis,0x158)(pThis);
    if(!parent || !parent->m_hWnd) return;
    auto* bar=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(pThis);
    if(!bar || !bar->m_hWnd) return;
    impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(pThis);
    bool rtl=(impl__GetExStyle_CWnd__QEBAKXZ(bar)&WS_EX_LAYOUTRTL)!=0;
    auto* owner=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(nullptr,nullptr));
    auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar);
    auto* thread=impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ()->m_pCurrentWinThread;
    auto* main=thread?VSlot<CWnd* (MS_ABI*)(void*)>(thread,0xf8)(thread):nullptr;
    if((frame?frame->m_hWnd:nullptr)!=(main?main->m_hWnd:nullptr)) owner=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar);
    CMFCPopupMenu* popup;
    int x,y;
    HMENU menu=nullptr;
    if(pThis->m_arSubItems.GetSize()>0) {
        if(pThis->m_bIsWindowsMenu) impl__FillWindowList_CMFCRibbonButton__IEAAXXZ(pThis);
        popup=static_cast<CMFCPopupMenu*>(::operator new(sizeof(CMFCRibbonPanelMenu)));
        impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(popup,bar,&pThis->m_arSubItems,FALSE);
        popup->m_pParentRibbonElement=pThis; pThis->m_pPopupMenu=popup;
        auto* panelMenu=static_cast<CMFCRibbonPanelMenu*>(popup);
        panelMenu->m_wndRibbonBar.m_bIsMenuMode=TRUE;
        BOOL defaultLook=ButtonQuery(pThis,0x4e8);
        for(INT_PTR i=0;defaultLook && i<pThis->m_arSubItems.GetSize();++i) defaultLook=defaultLook && pThis->m_arSubItems[i]->m_bIsDefaultMenuLook;
        panelMenu->m_wndRibbonBar.m_bIsDefaultMenuLook=defaultLook;
        if(pThis->m_pOriginal) {
            auto* panel=VSlot<CMFCRibbonPanel* (MS_ABI*)(void*)>(pThis->m_pOriginal,0x270)(pThis->m_pOriginal);
            if(panel) {
                panel=VSlot<CMFCRibbonPanel* (MS_ABI*)(void*)>(pThis->m_pOriginal,0x270)(pThis->m_pOriginal);
                if(VSlot<BOOL (MS_ABI*)(void*)>(panel,0x178)(panel)) panelMenu->m_wndRibbonBar.m_bIsDefaultMenuLook=FALSE;
            }
        }
        CRect bounds=pThis->m_rect; impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(parent,reinterpret_cast<RECT*>(&bounds));
        x=(pThis->m_bRightAlignMenu || rtl)?bounds.right:bounds.left; y=bounds.bottom;
        if(pThis->m_bCreatedFromMenu && pThis->m_bRightAlignMenu && !rtl) popup->m_bRightAlign=TRUE;
        if(impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis)) { x=rtl?bounds.left:bounds.right; y=bounds.top; }
        auto* panel=VSlot<CMFCRibbonPanel* (MS_ABI*)(void*)>(pThis,0x270)(pThis);
        CRect area;
        if(panel && VSlot<BOOL (MS_ABI*)(void*,CRect*)>(panel,0x198)(panel,&area)) {
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(parent,reinterpret_cast<RECT*>(&area));
            x=rtl?area.right:area.left; y=area.top;
            CSize size(area.Width(),area.Height()); long long packed; memcpy(&packed,&size,8);
            impl__SetPreferedSize_CMFCRibbonPanelMenuBar__IEAAXVCSize___Z(&panelMenu->m_wndRibbonBar,packed);
            panelMenu->m_wndRibbonBar.m_bIsDefaultMenuLook=FALSE;
        }
    } else {
        menu=pThis->m_hMenu; if(!menu) return;
        CRect bounds=pThis->m_rect; impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(parent,reinterpret_cast<RECT*>(&bounds));
        popup=static_cast<CMFCPopupMenu*>(::operator new(sizeof(CMFCPopupMenu))); impl___0CMFCPopupMenu__QEAA_XZ(popup);
        popup->m_bAutoDestroy=FALSE; popup->m_bRightAlign=pThis->m_bRightAlignMenu && !rtl;
        popup->m_pParentRibbonElement=pThis; pThis->m_pPopupMenu=popup;
        auto* active=static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA);
        if(active) {
            auto* parentWnd=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(parent->m_hWnd));
            if(active->m_hWnd!=(parentWnd?parentWnd->m_hWnd:nullptr)) ::SendMessageW(active->m_hWnd,WM_CLOSE,0,0);
        }
        x=(pThis->m_bRightAlignMenu || rtl)?bounds.right:bounds.left; y=bounds.bottom;
    }
    VSlot<BOOL (MS_ABI*)(void*,CWnd*,int,int,HMENU,BOOL,BOOL)>(popup,0x430)(popup,owner,x,y,menu,FALSE,FALSE);
    impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(pThis,popup);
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
// Retail mfc140u RVA 0xe5580.
// Symbol: ?SetMenu@CMFCRibbonButton@@QEAAXIHH@Z
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXIHH_Z(
    CMFCRibbonButton* pThis, unsigned int uiMenuResID, int defaultCommand, int rightAlign)
{
    const wchar_t* resource=MAKEINTRESOURCEW(static_cast<WORD>(uiMenuResID));
    HMENU menu=::LoadMenuW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(resource,RT_MENU),resource);
    impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(pThis,menu,defaultCommand,rightAlign);
    pThis->m_bAutodestroyMenu=TRUE;
}
// Retail mfc140u RVA 0xe52c0.
// Symbol: ?SetMenu@CMFCRibbonButton@@QEAAXPEAUHMENU__@@HH@Z
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(CMFCRibbonButton* pThis,HMENU hMenu,int defaultCommand,int rightAlign) {
    pThis->m_bIsWindowsMenu=FALSE; pThis->m_nWindowsMenuItems=0;
    if(pThis->m_bAutodestroyMenu && pThis->m_hMenu) ::DestroyMenu(pThis->m_hMenu);
    pThis->m_bAutodestroyMenu=FALSE;
    if(impl__m_bUseMenuHandle_CMFCRibbonButton__2HA) pThis->m_hMenu=hMenu;
    else
    for(int i=0;i<::GetMenuItemCount(hMenu);++i) {
        UINT id=::GetMenuItemID(hMenu,i);
        CMFCRibbonBaseElement* item;
        if(id) {
            int len=::GetMenuStringW(hMenu,i,nullptr,0,MF_BYPOSITION);
            std::vector<wchar_t> text(len+1); ::GetMenuStringW(hMenu,i,text.data(),len+1,MF_BYPOSITION);
            CString label(text.data()); int tab=label.Find(L'\t');
            if(tab>=0) label=pThis->m_strText.Left(tab);
            auto* button=new CMFCRibbonButton(id,label,-1,-1,FALSE);
            item=button; item->m_bIsDefaultMenuLook=TRUE; item->m_pRibbonBar=pThis->m_pRibbonBar;
            if(id==UINT(-1)) impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(button,::GetSubMenu(hMenu,i),FALSE,rightAlign);
            impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis,item,-1);
            if(id-0xe130<=0xf) pThis->m_bIsWindowsMenu=TRUE;
        } else {
            item=new CMFCRibbonSeparator(TRUE); item->m_bIsDefaultMenuLook=TRUE;
            impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis,item,-1);
        }
    }
    pThis->m_bIsDefaultCommand=(pThis->m_nID==0 || pThis->m_nID==UINT(-1))?FALSE:defaultCommand;
    pThis->m_bRightAlignMenu=rightAlign; pThis->m_sizeTextRight=pThis->m_sizeTextBottom=CSize(0,0); pThis->m_bCreatedFromMenu=TRUE;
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

// Retail mfc140u RVA 0xe87a0.
// Symbol: ?AddToListBox@CMFCRibbonButton@@MEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonButton__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonButton* pThis, CMFCRibbonCommandsListBox* pWndListBox, int bDeep) {
    int result=impl__AddToListBox_CMFCRibbonBaseElement__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(pThis,pWndListBox,bDeep);
    if(bDeep && !pThis->m_bCreatedFromMenu) for(INT_PTR i=0;i<pThis->m_arSubItems.GetSize();++i) {
        auto* child=pThis->m_arSubItems[i];
        if(child->m_nID) result=openmfc::ribbon_side::CallAddToListBox(child,pWndListBox,TRUE);
    }
    return result;
}

// Retail mfc140u RVA 0xe8850.
// Symbol: ?ClosePopupMenu@CMFCRibbonButton@@UEAAXXZ
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton* pThis) {
    for(INT_PTR i=0;i<pThis->m_arSubItems.GetSize();++i) openmfc::ribbon_side::CallClosePopupMenu(pThis->m_arSubItems[i]);
    impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(pThis);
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

// Retail mfc140u RVA 0xe8a30.
// Symbol: ?DrawRibbonText@CMFCRibbonButton@@UEAAHPEAVCDC@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@IK@Z
extern "C" int MS_ABI impl__DrawRibbonText_CMFCRibbonButton__UEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
    CMFCRibbonButton* pThis, CDC* pDC, const CString* strText,
    const CRect* rectText, unsigned int uiDTFlags, unsigned long clrText) {
    CRect bounds=*rectText;
    if(impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA) {
        bool zoomed=false;
        if(pThis->m_pRibbonBar && pThis->m_pRibbonBar->m_hWnd) {
            auto* parent=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_pRibbonBar->m_hWnd));
            zoomed=::IsZoomed(parent->m_hWnd)!=FALSE;
        }
        auto* manager=CMFCVisualManager::GetInstance();
        alignas(CString) unsigned char storage[sizeof(CString)];
        auto* text=new(storage) CString(*strText);
        VSlot<int (MS_ABI*)(void*,CDC*,CString*,CRect*,UINT,int,COLORREF)>(manager,0x5a8)(manager,pDC,text,&bounds,uiDTFlags,0,zoomed?RGB(255,255,255):clrText);
        return ButtonMeasure(pDC,*strText).cy;
    }
    COLORREF old=CLR_INVALID;
    if(clrText!=CLR_INVALID) old=VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,clrText);
    int result=VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0)(pDC,*strText,strText->GetLength(),&bounds,uiDTFlags);
    if(old!=CLR_INVALID) VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,old);
    return result;
}

// Retail mfc140u RVA 0xe9430.
// Symbol: ?FillWindowList@CMFCRibbonButton@@IEAAXXZ
extern "C" void MS_ABI impl__FillWindowList_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton* pThis) {
    for(int i=0;i<pThis->m_nWindowsMenuItems;++i) {
        INT_PTR index=pThis->m_arSubItems.GetSize()-1;
        if(index<0) AfxThrowInvalidArgException();
        auto* child=pThis->m_arSubItems[index];
        if(child) VSlot<void* (MS_ABI*)(void*,UINT)>(child,8)(child,1);
        pThis->m_arSubItems.RemoveAt(index);
    }
    pThis->m_nWindowsMenuItems=0;
    auto* bar=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(pThis);
    auto* frame=bar?impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar):nullptr;
    if(!frame || !openmfc::ribbon_side::IsKindOf(frame,"CMDIFrameWndEx")) return;
    auto* mdi=reinterpret_cast<ButtonMdiFrameView*>(frame);
    HWND child=::GetWindow(mdi->mdiClient,GW_CHILD);
    int n=0;
    for(;child && n<9;++n) {
        auto* wnd=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(child);
        if(wnd && openmfc::ribbon_side::IsKindOf(wnd,"CMDIChildWnd") && VSlot<BOOL (MS_ABI*)(void*)>(wnd,0x3e0)(wnd)) {
            if(n==0) {
                auto* separator=new CMFCRibbonSeparator(TRUE); separator->m_bIsDefaultMenuLook=TRUE;
                impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis,separator,-1); pThis->m_nWindowsMenuItems=1;
            }
            wchar_t title[256]; ::GetWindowTextW(child,title,256); CString label; label.Format(L"&%d %s",n+1,title);
            auto* item=new CMFCRibbonButton(0xff00,label,-1,-1,FALSE);
            item->m_dwData=reinterpret_cast<DWORD_PTR>(child); item->m_bIsDefaultMenuLook=TRUE; item->m_pRibbonBar=pThis->m_pRibbonBar;
            impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis,item,-1); ++pThis->m_nWindowsMenuItems;
        }
        child=::GetWindow(child,GW_HWNDNEXT);
    }
    UINT id=mdi->windowsCommand;
    if(id && (n==9 || mdi->alwaysShowWindows)) {
        auto* item=new CMFCRibbonButton(id,mdi->windowsText,-1,-1,FALSE);
        item->m_bIsDefaultMenuLook=TRUE; item->m_pRibbonBar=pThis->m_pRibbonBar;
        impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis,item,-1); ++pThis->m_nWindowsMenuItems;
    }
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

// Retail mfc140u RVA 0xe7500.
// Symbol: ?OnAccDefaultAction@CMFCRibbonButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton* pThis) {
    if(!impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(pThis,TRUE) && ButtonQuery(pThis,0x280)) VSlot<void (MS_ABI*)(void*)>(pThis,0x288)(pThis);
}

// Retail mfc140u RVA 0xe91b0.
// Symbol: ?OnAfterChangeRect@CMFCRibbonButton@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC) {
    if(pThis->m_strToolTip.IsEmpty()) VSlot<void (MS_ABI*)(void*)>(pThis,0x368)(pThis);
    if(ButtonQuery(pThis,0x4b0)) { pThis->m_bIsLargeImage=TRUE; return; }
    pThis->m_bIsLargeImage=FALSE;
    if(pThis->m_bQuickAccessMode || pThis->m_bFloatyMode) return;
    CSize large=ButtonImage(pThis,0),smallImage=ButtonImage(pThis,1);
    bool hasLarge=large.cx || large.cy;
    if(!pThis->m_bCompactMode && !pThis->m_bIntermediateMode) {
        bool tooSmall=false;
        if(pThis->m_hIcon) {
            int side=static_cast<int>(32*OpenMfcRibbonImageScale()+.5);
            tooSmall=side>pThis->m_rect.Width() || side>pThis->m_rect.Height();
        }
        pThis->m_bIsLargeImage=hasLarge && !tooSmall;
    } else pThis->m_bIsLargeImage=hasLarge && !smallImage.cx && !smallImage.cy;
    if(pThis->m_bIsLargeImage) ButtonMargin(pThis,CSize(5,1));
    else if(pThis->m_szMargin.cx==5 && pThis->m_szMargin.cy==1) ButtonMargin(pThis,CSize(3,3));
}

// Retail mfc140u RVA 0xe7480.
// Symbol: ?OnClick@CMFCRibbonButton@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long point) {
    if(impl__IsMenuMode_CMFCRibbonBaseElement__QEBAHXZ(pThis) && ButtonQuery(pThis,0x280) && pThis->m_rectCommand.IsRectEmpty()) return;
    if(pThis->m_pParentMenu) VSlot<void (MS_ABI*)(void*,void*,long long)>(pThis->m_pParentMenu,0x8b0)(pThis->m_pParentMenu,pThis,point);
    else impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(pThis,FALSE);
}

// Retail mfc140u RVA 0xe6750.
// Symbol: ?OnDrawOnList@CMFCRibbonButton@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonButton__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonButton* pThis, CDC* pDC, CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bHighlighted) {
    BOOL disabled=pThis->m_bIsDisabled; pThis->m_bIsDisabled=FALSE;
    CRect image=*rect; image.right=image.left+nTextOffset;
    CSize size=ButtonImage(pThis,1);
    if(!size.cx && !size.cy) {
        if(pThis->m_bDrawDefaultIcon) {
            auto* manager=CMFCVisualManager::GetInstance(); CRect copy=image;
            VSlot<void (MS_ABI*)(void*,CDC*,CRect*,int,int,int)>(manager,0x4e0)(manager,pDC,&copy,FALSE,FALSE,FALSE);
        }
    } else {
        image.DeflateRect(1,0); image.top+=(std::max)(0,(image.Height()-size.cy)/2); image.bottom=image.top+size.cy;
        openmfc::ribbon_side::CallDrawImage(pThis,pDC,1,image);
    }
    CRect text=*rect;
    if(ButtonQuery(pThis,0x280)) {
        CRect arrow=*rect; arrow.left=arrow.right-arrow.Height(); CRect shadow=arrow; shadow.OffsetRect(0,1);
        COLORREF color=::GetSysColor(COLOR_HIGHLIGHTTEXT);
        bool dark=!(bHighlighted && GetRValue(color)>128 && GetGValue(color)>128 && GetBValue(color)>128);
        CSize zero(0,0); int id=OpenMfcRibbonImageScale()>1.?14:1;
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC,id,&shadow,dark?3:0,&zero);
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC,id,&arrow,dark?0:3,&zero);
        text.right=arrow.left;
    }
    text.left+=nTextOffset; text.DeflateRect(3,0);
    VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0)(pDC,*strText,strText->GetLength(),&text,0x824);
    pThis->m_bIsDisabled=disabled;
    strText->~CString();
}

// Retail mfc140u RVA 0xe8f40.
// Symbol: ?OnKey@CMFCRibbonButton@@MEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(
    CMFCRibbonButton* pThis, int bIsMenuKey) {
    if(ButtonQuery(pThis,0x1c8)) return FALSE;
    if(pThis->m_rect.IsRectEmpty()) return impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(pThis,bIsMenuKey);
    auto* bar=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(pThis);
    if(ButtonQuery(pThis,0x280) && (bIsMenuKey || pThis->m_strMenuKeys.IsEmpty())) {
        if(ButtonQuery(pThis,0x1d8)) return TRUE;
        if(bar) impl__HideKeyTips_CMFCRibbonBar__QEAAXXZ(bar);
        if(auto* panel=VSlot<CMFCRibbonPanel* (MS_ABI*)(void*)>(pThis,0x270)(pThis)) impl__SetFocused_CMFCRibbonPanel__QEAAXPEAVCMFCRibbonBaseElement___Z(panel,pThis);
        VSlot<void (MS_ABI*)(void*)>(pThis,0x288)(pThis);
        if(pThis->m_pPopupMenu) ::SendMessageW(reinterpret_cast<CWnd*>(pThis->m_pPopupMenu)->m_hWnd,WM_KEYDOWN,VK_HOME,0);
        return pThis->m_hMenu!=nullptr;
    }
    if(bar && impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar)) impl__SetFocus_CWnd__QEAAPEAV1_XZ(impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar));
    long long point; memcpy(&point,&pThis->m_rect,8);
    VSlot<void (MS_ABI*)(void*,long long)>(pThis,0x4d8)(pThis,point); return TRUE;
}

void CMFCRibbonButton::SetText(const wchar_t* text) {
    CMFCRibbonBaseElement::SetText(text);
    m_sizeTextRight = m_sizeTextBottom = CSize(0,0);
    m_arWordIndexes.RemoveAll();
    for (int i=0; (i=m_strText.Find(L' ',i)) >= 0; ++i) m_arWordIndexes.Add(i);
}
