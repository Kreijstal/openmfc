#include "detail/RibbonRetailVtables.h"
// CMFCRibbonEdit — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
#include "detail/RibbonEditSupport.h"
#include "detail/RetailControlVftables.h"
#include <array>
#include <new>

extern "C" void* MS_ABI impl___0CMFCRibbonRichEditCtrl__QEAA_AEAVCMFCRibbonEdit___Z(void*,void*);
extern "C" int MS_ABI impl__Create_CRichEditCtrl__QEAAHKAEBUtagRECT__PEAVCWnd__I_Z(CRichEditCtrl*,unsigned long,const RECT*,CWnd*,unsigned int);
extern "C" void MS_ABI impl__SetSel_CRichEditCtrl__QEAAXJJ_Z(CRichEditCtrl*,long,long);
extern "C" void* MS_ABI impl___0CMFCSpinButtonCtrl__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CSpinButtonCtrl__UEAA_XZ(CSpinButtonCtrl*);
extern "C" void MS_ABI impl__OnDraw_CMFCSpinButtonCtrl__UEAAXPEAVCDC___Z(void*,CDC*);
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCRibbonSpinButtonCtrl__MEBAPEBUAFX_MSGMAP__XZ(const void*);
extern "C" int impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA;
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(CMFCRibbonButton*,CDC*);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(CMFCRibbonBaseElement*,long long);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(CMFCRibbonBaseElement*,int);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__HideKeyTips_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar*);
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(const CMFCRibbonBaseElement*);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd*,int);
extern "C" void MS_ABI impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(void*);
extern "C" int MS_ABI impl__CreateSpinButton_CMFCRibbonEdit__IEAAHPEAVCMFCRibbonRichEditCtrl__PEAVCWnd___Z(void*,void*,CWnd*);
extern "C" CPoint MS_ABI impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(CDC*,int,int);
extern "C" int MS_ABI impl__LineTo_CDC__QEAAHHH_Z(CDC*,int,int);
extern "C" CPen* MS_ABI impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(CDC*,CPen*);
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(CWnd*,const CWnd*,int,int,int,int,UINT);
namespace {
using openmfc::ribbon_side::VSlot;
using openmfc::ribbon_edit::SpinLayout;
bool VisibleRibbonControl(CWnd* control) {
    return control && control->m_hWnd && ::IsWindowVisible(control->m_hWnd);
}
void DeleteRibbonControl(void* control) {
    VSlot<void* (MS_ABI*)(void*,UINT)>(control,8)(control,1);
}
// Retail spin deleting destructor, RVA 0xfabf0.
void* MS_ABI DeleteRibbonSpin(void* control,UINT flags) {
    *static_cast<void* const**>(control)=g_retailVft_CMFCSpinButtonCtrl;
    impl___1CSpinButtonCtrl__UEAA_XZ(static_cast<CSpinButtonCtrl*>(control));
    // RVA 0xfac17: flag 4 selects the no-op deallocator at 0x27d0.
    if((flags&1) && !(flags&4)) ::operator delete(control);
    return control;
}
// Retail spin OnDraw, RVA 0xfab60.
void MS_ABI DrawRibbonSpin(void* control,CDC* dc) {
    const int glass=impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA;
    if(static_cast<SpinLayout*>(control)->quickAccess) {
        auto* parent=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(static_cast<CWnd*>(control)->m_hWnd));
        if(openmfc::ribbon_side::IsKindOf(parent,"CMFCRibbonBar")) {
            auto* bar=static_cast<CMFCRibbonBar*>(parent);
            if(bar->m_bQuickAccessToolbarOnTop && bar->m_bReplaceFrameCaption && bar->m_bIsTransparentCaption)
                impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA=TRUE;
        }
    }
    impl__OnDraw_CMFCSpinButtonCtrl__UEAAXPEAVCDC___Z(control,dc);
    impl__m_bIsDrawOnGlass_CMFCToolBarImages__2HA=glass;
}
void* const* RibbonSpinVtable() {
    // Retail tables 0x305748 and 0x30ffe8 differ only in these three slots.
    static const auto table=[] {
        std::array<void*,94> v{};
        std::copy(g_retailVft_CMFCSpinButtonCtrl,g_retailVft_CMFCSpinButtonCtrl+94,v.begin());
        v[1]=reinterpret_cast<void*>(&DeleteRibbonSpin);
        v[12]=reinterpret_cast<void*>(&impl__GetMessageMap_CMFCRibbonSpinButtonCtrl__MEBAPEBUAFX_MSGMAP__XZ);
        v[93]=reinterpret_cast<void*>(&DrawRibbonSpin);
        return v;
    }();
    return table.data();
}
}

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(CMFCRibbonButton*,CWnd*,CAccessibilityData&);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(CMFCRibbonButton*,const CMFCRibbonBaseElement*);

extern double OpenMfcRibbonImageScale();
// Retail mfc140u RVA 0xfb230.
// Symbol: ?GetCompactSize@CMFCRibbonEdit@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetCompactSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonEdit* pThis, void* pRet, CDC* pDC) {
    auto* e=const_cast<CMFCRibbonEdit*>(pThis); LONG width=e->m_sizeTextRight.cx; e->m_sizeTextRight.cx=0;
    openmfc::ribbon_side::VSlot<void* (MS_ABI*)(void*,void*,CDC*)>(e,0x210)(e,pRet,pDC); e->m_sizeTextRight.cx=width; return pRet;
}

// Retail mfc140u RVA 0xfb040.
// Symbol: ?GetIntermediateSize@CMFCRibbonEdit@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetIntermediateSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonEdit* pThis, void* pRet, CDC* pDC) {
    auto* e=const_cast<CMFCRibbonEdit*>(pThis); int width=e->m_bFloatyMode?e->m_nWidthFloaty:e->m_nWidth;
    double scale=OpenMfcRibbonImageScale(); if(scale>1.) width=static_cast<int>(width*scale+.5);
    TEXTMETRICW tm{}; ::GetTextMetricsW(pDC->m_hAttribDC,&tm); int textHeight=tm.tmHeight+(tm.tmHeight&1);
    if(e->m_pParent) e->m_szMargin.cy=(std::max)(2,(e->m_pParent->GetImageSize(FALSE).cy-textHeight+6)/2);
    e->m_nLabelImageWidth=0; int height=textHeight+2*e->m_szMargin.cy;
    if(!e->m_bQuickAccessMode && !e->m_bFloatyMode) {
        CSize image; openmfc::ribbon_side::VSlot<CSize* (MS_ABI*)(void*,CSize*,int)>(e,0x238)(e,&image,1);
        if(image.cx || image.cy) { e->m_nLabelImageWidth+=image.cx+2*e->m_szMargin.cx; height=(std::max)(height,int(image.cy)); }
        if(e->m_sizeTextRight.cx>0) { e->m_nLabelImageWidth+=e->m_sizeTextRight.cx+2*e->m_szMargin.cx; height=(std::max)(height,int(e->m_sizeTextRight.cy)); }
        width+=e->m_nLabelImageWidth;
    }
    BuildCSizeResult(pRet,width,height); return pRet;
}
// Symbol: ?OnDraw@CMFCRibbonEdit@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonEdit__UEAAXPEAVCDC___Z(CMFCRibbonEdit* pThis, CDC* pDC) {
    if (pThis == nullptr || pDC == nullptr) {
        return;
    }
    (void)CMFCVisualManager::GetInstance();
}

// Retail mfc140u RVA 0xfc760.
// Symbol: ?OnEnable@CMFCRibbonEdit@@UEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CMFCRibbonEdit__UEAAXH_Z(CMFCRibbonEdit* pThis, int bEnable) {
    if(pThis->m_pWndEdit && pThis->m_pWndEdit->m_hWnd) ::EnableWindow(pThis->m_pWndEdit->m_hWnd,bEnable);
    if(pThis->m_pWndSpin && pThis->m_pWndSpin->m_hWnd) ::EnableWindow(pThis->m_pWndSpin->m_hWnd,bEnable);
}
CMFCRibbonEdit::CMFCRibbonEdit() { m_nMin = m_nMax = 0x7fffffff; m_bNotifyCommand = m_bForceDrawBorder = TRUE; m_szMargin = CSize(2,3); OpenMfcInstallRetailVft_CMFCRibbonEdit(this); }
extern "C" void MS_ABI impl__DestroyCtrl_CMFCRibbonEdit__UEAAXXZ(void*);
CMFCRibbonEdit::~CMFCRibbonEdit() { OpenMfcInstallRetailVft_CMFCRibbonEdit(this); impl__DestroyCtrl_CMFCRibbonEdit__UEAAXXZ(this); }
// Retail mfc140u RVA 0xfaf90.
// Symbol: ?CommonInit@CMFCRibbonEdit@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonEdit__IEAAXXZ(void* pThis) {

    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    p->m_szMargin=CSize(2,3); p->m_bHasSpinButtons=p->m_bIsEditFocused=FALSE;
    p->m_nWidth=p->m_nWidthFloaty=0; p->m_pWndEdit=p->m_pWndSpin=nullptr;
    p->m_bForceDrawBorder=p->m_bNotifyCommand=TRUE;
    p->m_nLabelImageWidth=p->m_bHasDropDownList=p->m_nAlign=0;
    p->m_nMin=p->m_nMax=0x7fffffff;

}

// Symbol: ?CopyFrom@CMFCRibbonEdit@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
// Retail mfc140u RVA 0xfbd00.
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonEdit__UEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement* pSource) {

    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    const auto* src=static_cast<const CMFCRibbonEdit*>(pSource);
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(p,pSource);
    p->m_strEdit=src->m_strEdit;
    impl__DestroyCtrl_CMFCRibbonEdit__UEAAXXZ(p);
    p->m_nWidth=src->m_nWidth; p->m_nWidthFloaty=src->m_nWidthFloaty;
    p->m_bHasSpinButtons=src->m_bHasSpinButtons; p->m_bHasDropDownList=src->m_bHasDropDownList;
    p->m_nMin=src->m_nMin; p->m_nMax=src->m_nMax; p->m_nAlign=src->m_nAlign;
    p->m_nLabelImageWidth=src->m_nLabelImageWidth;

}

// Symbol: ?CreateEdit@CMFCRibbonEdit@@UEAAPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@K@Z
// Retail mfc140u RVA 0xfc1d0.
extern "C" void* MS_ABI impl__CreateEdit_CMFCRibbonEdit__UEAAPEAVCMFCRibbonRichEditCtrl__PEAVCWnd__K_Z(
    void* pThis, CWnd* pWndParent, unsigned long dwEditStyle) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    void* storage=::operator new(sizeof(CMFCRibbonRichEditCtrl));
    CMFCRibbonRichEditCtrl* edit;
    try {
        edit=static_cast<CMFCRibbonRichEditCtrl*>(impl___0CMFCRibbonRichEditCtrl__QEAA_AEAVCMFCRibbonEdit___Z(storage,p));
    } catch(...) {
        ::operator delete(storage);
        throw;
    }
    RECT rect{};
    if(!impl__Create_CRichEditCtrl__QEAAHKAEBUtagRECT__PEAVCWnd__I_Z(edit,dwEditStyle,&rect,pWndParent,p->m_nID)) {
        DeleteRibbonControl(edit);
        return nullptr;
    }
    if(p->m_bHasSpinButtons) impl__CreateSpinButton_CMFCRibbonEdit__IEAAHPEAVCMFCRibbonRichEditCtrl__PEAVCWnd___Z(p,edit,pWndParent);
    return edit;
}

// Symbol: ?CreateSpinButton@CMFCRibbonEdit@@IEAAHPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@@Z
// Retail mfc140u RVA 0xfc2a0.
extern "C" int MS_ABI impl__CreateSpinButton_CMFCRibbonEdit__IEAAHPEAVCMFCRibbonRichEditCtrl__PEAVCWnd___Z(
    void* pThis, void* pWndEdit, CWnd* pWndParent) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    if(!p->m_bHasSpinButtons) return FALSE;
    auto* spin=static_cast<SpinLayout*>(::operator new(sizeof(SpinLayout)));
    try {
        impl___0CMFCSpinButtonCtrl__QEAA_XZ(spin);
    } catch(...) {
        ::operator delete(spin);
        throw;
    }
    *reinterpret_cast<void* const**>(spin)=RibbonSpinVtable();
    spin->quickAccess=FALSE;
    spin->owner=p;
    p->m_pWndSpin=reinterpret_cast<CWnd*>(spin);
    RECT rect{};
    if(!VSlot<int (MS_ABI*)(void*,DWORD,const RECT*,CWnd*,UINT)>(spin,0x2d8)(spin,0x50000026,&rect,pWndParent,p->m_nID)) {
        DeleteRibbonControl(spin);
        return FALSE;
    }
    auto* edit=static_cast<CWnd*>(pWndEdit);
    impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(reinterpret_cast<HWND>(::SendMessageW(p->m_pWndSpin->m_hWnd,UDM_SETBUDDY,reinterpret_cast<WPARAM>(edit?edit->m_hWnd:nullptr),0)));
    ::SendMessageW(p->m_pWndSpin->m_hWnd,UDM_SETRANGE32,p->m_nMin,p->m_nMax);
    return TRUE;
}

// Retail mfc140u RVA 0xfc900.
// Symbol: ?DestroyCtrl@CMFCRibbonEdit@@UEAAXXZ
extern "C" void MS_ABI impl__DestroyCtrl_CMFCRibbonEdit__UEAAXXZ(void* pThis) {
    auto* p = static_cast<CMFCRibbonEdit*>(pThis);
    CWnd** controls[] = { &p->m_pWndEdit, &p->m_pWndSpin };
    for (auto** control : controls) {
        if (!*control) continue;
        auto** v = *reinterpret_cast<void***>(*control);
        reinterpret_cast<BOOL (MS_ABI*)(void*)>(v[0xd0/8])(*control);
        if (*control) {
            v = *reinterpret_cast<void***>(*control);
            reinterpret_cast<void* (MS_ABI*)(void*,UINT)>(v[1])(*control,1);
        }
        *control = nullptr;
    }
}

// Retail mfc140u RVA 0xfb420.
// Symbol: ?EnableSpinButtons@CMFCRibbonEdit@@QEAAXHH@Z
extern "C" void MS_ABI impl__EnableSpinButtons_CMFCRibbonEdit__QEAAXHH_Z(
    void* pThis, int nMin, int nMax) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    p->m_nMin=nMin; p->m_nMax=nMax; p->m_bHasSpinButtons=TRUE;
    if (p->m_pWndSpin && p->m_pWndSpin->GetSafeHwnd()) SendMessageW(p->m_pWndSpin->GetSafeHwnd(),UDM_SETRANGE32,nMin,nMax);
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonEdit@@UEAAXPEAVCDC@@@Z
// Retail mfc140u RVA 0xfbe20.
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonEdit__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(p,pDC);
    impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(p);
}

// Symbol: ?OnDrawLabelAndImage@CMFCRibbonEdit@@UEAAXPEAVCDC@@@Z
// Retail mfc140u RVA 0xfb720.
extern "C" void MS_ABI impl__OnDrawLabelAndImage_CMFCRibbonEdit__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    if(p->m_bQuickAccessMode || p->m_bFloatyMode) return;
    CSize image;
    VSlot<CSize* (MS_ABI*)(void*,CSize*,int)>(p,0x238)(p,&image,1);
    int textLeft=p->m_rect.left;
    if(image.cx || image.cy) {
        CRect rect=p->m_rect;
        rect.left+=p->m_szMargin.cx;
        rect.right=rect.left+image.cx;
        rect.OffsetRect(0,(std::max)(0,int((rect.Height()-image.cy)/2)));
        // RVA 0xfb7df: DrawImage receives a by-value copy.
        CRect drawRect=rect;
        VSlot<void (MS_ABI*)(void*,CDC*,int,CRect*)>(p,0x250)(p,pDC,1,&drawRect);
        textLeft=rect.right;
    }
    if(p->m_sizeTextRight.cx<=0 || p->m_bCompactMode) return;
    COLORREF old=CLR_INVALID;
    if(VSlot<BOOL (MS_ABI*)(void*)>(p,0x1c8)(p)) {
        auto* manager=CMFCVisualManager::GetInstance();
        COLORREF disabled=VSlot<COLORREF (MS_ABI*)(void*)>(manager,0x198)(manager);
        old=VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,disabled);
    }
    CRect rect=p->m_rect;
    rect.left=textLeft+p->m_szMargin.cx;
    UINT flags=p->m_nAlign==1?0x825:(p->m_nAlign==2?0x826:0x824);
    VSlot<int (MS_ABI*)(void*,CDC*,const CString*,CRect*,UINT,COLORREF)>(p,0x4d0)(p,pDC,&p->m_strText,&rect,flags,CLR_INVALID);
    if(old!=CLR_INVALID) VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,old);
}

// Symbol: ?OnDrawOnList@CMFCRibbonEdit@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
// Retail mfc140u RVA 0xfb920.
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonEdit__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    void* pThis, CDC* pDC, const CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bIsHighlighted) {
    struct ValueParameter { const CString* text; ~ValueParameter() { text->~CString(); } } value{strText};
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    const int editWidth=2*rect->Height();
    const BOOL disabled=p->m_bIsDisabled;
    p->m_bIsDisabled=FALSE;
    CRect imageRect=*rect;
    imageRect.right=imageRect.left+nTextOffset;
    CSize image;
    VSlot<CSize* (MS_ABI*)(void*,CSize*,int)>(p,0x238)(p,&image,1);
    if(image.cx || image.cy) {
        imageRect.InflateRect(-1,0);
        imageRect.top+=(std::max)(0,int((imageRect.Height()-image.cy)/2));
        imageRect.bottom=imageRect.top+image.cy;
        VSlot<void (MS_ABI*)(void*,CDC*,int,CRect*)>(p,0x250)(p,pDC,1,&imageRect);
    }
    CRect editRect=*rect;
    editRect.left=editRect.right-editWidth;
    editRect.InflateRect(-1,-1);
    CRect textRect=*rect;
    textRect.left+=nTextOffset;
    textRect.right=editRect.left;
    textRect.InflateRect(-3,0);
    VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0)(pDC,*strText,strText->GetLength(),&textRect,0x824);
    CRect oldRect=p->m_rect,oldCommand=p->m_rectCommand;
    p->m_rect=p->m_rectCommand=editRect;
    p->m_rectCommand.right-=15;
    auto* manager=CMFCVisualManager::GetInstance();
    VSlot<COLORREF (MS_ABI*)(void*,CDC*,CMFCRibbonButton*)>(manager,0x480)(manager,pDC,p);
    manager=CMFCVisualManager::GetInstance();
    VSlot<void (MS_ABI*)(void*,CDC*,CMFCRibbonButton*)>(manager,0x490)(manager,pDC,p);
    if(p->m_bHasDropDownList) {
        CMFCToolBarComboBoxButton combo;
        CRect drop=editRect;
        drop.left=p->m_rectCommand.right;
        drop.InflateRect(-2,-2);
        manager=CMFCVisualManager::GetInstance();
        VSlot<void (MS_ABI*)(void*,CDC*,CRect*,BOOL,BOOL,BOOL,CMFCToolBarComboBoxButton*)>(manager,0xe8)(manager,pDC,&drop,FALSE,FALSE,FALSE,&combo);
    } else {
        CRect lines=editRect;
        lines.InflateRect(-3,-3);
        --lines.bottom;
        lines.right=lines.left+7;
        auto* oldPen=VSlot<void* (MS_ABI*)(void*,int)>(pDC,0x58)(pDC,BLACK_PEN);
        impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC,lines.left,lines.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC,lines.right,lines.top);
        impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC,(lines.left+lines.right)/2,lines.top);
        impl__LineTo_CDC__QEAAHHH_Z(pDC,(lines.left+lines.right)/2,lines.bottom);
        impl__MoveTo_CDC__QEAA_AVCPoint__HH_Z(pDC,lines.left,lines.bottom);
        impl__LineTo_CDC__QEAAHHH_Z(pDC,lines.right,lines.bottom);
        impl__SelectObject_CDC__QEAAPEAVCPen__PEAV2__Z(pDC,static_cast<CPen*>(oldPen));
    }
    p->m_rect=oldRect;
    p->m_rectCommand=oldCommand;
    p->m_bIsDisabled=disabled;
}

// Symbol: ?OnHighlight@CMFCRibbonEdit@@UEAAXH@Z
// Retail mfc140u RVA 0xfc4d0.
extern "C" void MS_ABI impl__OnHighlight_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bHighlight) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    if(VisibleRibbonControl(p->m_pWndEdit)) {
        static_cast<CMFCRibbonRichEditCtrl*>(p->m_pWndEdit)->m_bIsHighlighted=bHighlight;
        ::RedrawWindow(p->m_pWndEdit->m_hWnd,nullptr,nullptr,0x105);
    }
}

// Symbol: ?OnKey@CMFCRibbonEdit@@UEAAHH@Z
// Retail mfc140u RVA 0xfc7b0.
extern "C" int MS_ABI impl__OnKey_CMFCRibbonEdit__UEAAHH_Z(void* pThis, int bIsMenuKey) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    if(p->m_bIsDisabled) return FALSE;
    if(p->m_rect.IsRectEmpty()) return impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(p,bIsMenuKey);
    if(auto* bar=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(p)) impl__HideKeyTips_CMFCRibbonBar__QEAAXXZ(bar);
    if(!bIsMenuKey && p->m_pWndEdit && p->m_pWndEdit->m_hWnd) {
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(p->m_pWndEdit);
        if(!p->m_strEdit.IsEmpty()) impl__SetSel_CRichEditCtrl__QEAAXJJ_Z(static_cast<CRichEditCtrl*>(p->m_pWndEdit),0,-1);
    } else VSlot<void (MS_ABI*)(void*)>(p,0x540)(p);
    return TRUE;
}

// Symbol: ?OnLButtonDown@CMFCRibbonEdit@@UEAAXVCPoint@@@Z
// Retail mfc140u RVA 0xfbcf0.
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonEdit__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(static_cast<CMFCRibbonEdit*>(pThis),point);
}

// Symbol: ?OnLButtonUp@CMFCRibbonEdit@@UEAAXVCPoint@@@Z
// Neither the Unicode nor ANSI symbol map resolves this entry, and no local
// CMFCRibbonEdit layout is available to safely infer stateful mouse behavior.
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonEdit__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    (void)pThis;
    (void)point;
}

// Symbol: ?OnRTLChanged@CMFCRibbonEdit@@UEAAXH@Z
// Retail mfc140u RVA 0xfc860.
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bIsRTL) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    p->m_rectCommand.SetRectEmpty();
    p->m_rectMenu.SetRectEmpty();
    if(!p->m_rect.IsRectEmpty() && VisibleRibbonControl(p->m_pWndEdit)) {
        auto* parent=VSlot<CWnd* (MS_ABI*)(void*)>(p,0x158)(p);
        CClientDC dc(parent);
        VSlot<void (MS_ABI*)(void*,CDC*)>(p,0x258)(p,&dc);
    }
}

// Symbol: ?OnSetFocus@CMFCRibbonEdit@@UEAAXH@Z
// Retail mfc140u RVA 0xfc540.
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bSet) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    if(!VisibleRibbonControl(p->m_pWndEdit)) return;
    if(bSet) {
        if(impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus())==p->m_pWndEdit) return;
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(p->m_pWndEdit);
        impl__SetSel_CRichEditCtrl__QEAAXJJ_Z(static_cast<CRichEditCtrl*>(p->m_pWndEdit),0,-1);
    } else {
        auto* parent=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(p->m_pWndEdit->m_hWnd));
        if(openmfc::ribbon_side::IsKindOf(parent,"CMFCRibbonBar")) {
            if(impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus())!=parent) {
                static_cast<CMFCRibbonBar*>(parent)->m_bDontSetKeyTips=TRUE;
                impl__SetFocus_CWnd__QEAAPEAV1_XZ(parent);
            }
        } else {
            parent=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(p->m_pWndEdit->m_hWnd));
            if(openmfc::ribbon_side::IsKindOf(parent,"CMFCRibbonPanelMenuBar") &&
               impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(parent->m_hWnd))) {
                auto* popup=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(parent->m_hWnd));
                if(impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus())!=popup)
                    impl__SetFocus_CWnd__QEAAPEAV1_XZ(impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(parent->m_hWnd)));
            }
            p->m_bIsEditFocused=FALSE;
            impl__SetSel_CRichEditCtrl__QEAAXJJ_Z(static_cast<CRichEditCtrl*>(p->m_pWndEdit),0,0);
            VSlot<void (MS_ABI*)(void*)>(p,0x380)(p);
        }
    }
    ::RedrawWindow(p->m_pWndEdit->m_hWnd,nullptr,nullptr,0x105);
}

// Symbol: ?OnShow@CMFCRibbonEdit@@UEAAXH@Z
// Retail mfc140u RVA 0xfc3e0.
extern "C" void MS_ABI impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bShow) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    if(p->m_pWndEdit && p->m_pWndEdit->m_hWnd) impl__ShowWindow_CWnd__QEAAHH_Z(p->m_pWndEdit,bShow?SW_SHOWNOACTIVATE:SW_HIDE);
    if(p->m_pWndSpin && p->m_pWndSpin->m_hWnd) impl__ShowWindow_CWnd__QEAAHH_Z(p->m_pWndSpin,bShow?SW_SHOWNOACTIVATE:SW_HIDE);
}

// Symbol: ?PreLMouseDown@CMFCRibbonEdit@@UEAAHVCPoint@@@Z
// Retail mfc140u RVA 0xfc710.
extern "C" int MS_ABI impl__PreLMouseDown_CMFCRibbonEdit__UEAAHVCPoint___Z(
    void* pThis, long long point) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    POINT pt{static_cast<LONG>(point),static_cast<LONG>(static_cast<unsigned long long>(point)>>32)};
    if(!::PtInRect(p->m_rect,pt) && p->m_bIsEditFocused && !p->m_bIsFocused) {
        VSlot<void (MS_ABI*)(void*,BOOL)>(p,0x458)(p,FALSE);
        return TRUE;
    }
    return FALSE;
}

// Symbol: ?Redraw@CMFCRibbonEdit@@UEAAXXZ
// Retail mfc140u RVA 0xfc440.
extern "C" void MS_ABI impl__Redraw_CMFCRibbonEdit__UEAAXXZ(void* pThis) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(p);
    if(VisibleRibbonControl(p->m_pWndEdit)) ::RedrawWindow(p->m_pWndEdit->m_hWnd,nullptr,nullptr,0x105);
    if(VisibleRibbonControl(p->m_pWndSpin)) ::RedrawWindow(p->m_pWndSpin->m_hWnd,nullptr,nullptr,0x105);
}

// Symbol: ?RepositionRibbonEditCtrl@CMFCRibbonEdit@@IEAAXXZ
// Retail mfc140u RVA 0xfbe40.
extern "C" void MS_ABI impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(
    void* pThis) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    if(p->m_rect.IsRectEmpty()) {
        if(p->m_pWndEdit && p->m_pWndEdit->m_hWnd) impl__ShowWindow_CWnd__QEAAHH_Z(p->m_pWndEdit,SW_HIDE);
        if(p->m_pWndSpin && p->m_pWndSpin->m_hWnd) impl__ShowWindow_CWnd__QEAAHH_Z(p->m_pWndSpin,SW_HIDE);
        return;
    }
    CRect old=p->m_rectCommand;
    p->m_Location=static_cast<decltype(p->m_Location)>(1);
    p->m_rectCommand=p->m_rect;
    if(!p->m_pWndEdit) {
        DWORD style=p->m_nAlign|0x40011080;
        auto* parent=VSlot<CWnd* (MS_ABI*)(void*)>(p,0x158)(p);
        p->m_pWndEdit=VSlot<CWnd* (MS_ABI*)(void*,CWnd*,DWORD)>(p,0x538)(p,parent,style);
        if(!p->m_pWndEdit) return;
        ::SendMessageW(p->m_pWndEdit->m_hWnd,0x459,1,0);
        auto* edit=p->m_pWndEdit;
        LRESULT mask=::SendMessageW(edit->m_hWnd,0x43b,0,0);
        ::SendMessageW(edit->m_hWnd,0x445,0,static_cast<DWORD>(mask)|1);
        edit=p->m_pWndEdit;
        auto* bar=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(p);
        HFONT font=reinterpret_cast<HFONT>(::SendMessageW(bar->m_hWnd,WM_GETFONT,0,0));
        ::SendMessageW(edit->m_hWnd,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);
        ::SetWindowTextW(p->m_pWndEdit->m_hWnd,p->m_strEdit);
    }
    if(::EqualRect(old,p->m_rectCommand) && ::IsWindowVisible(p->m_pWndEdit->m_hWnd)) return;
    CRect rect=p->m_rectCommand;
    int width=p->m_bFloatyMode?p->m_nWidthFloaty:p->m_nWidth;
    double scale=OpenMfcRibbonImageScale();
    if(scale>1.) width=static_cast<int>(width*scale+.5);
    rect.left=rect.right-width;
    if(p->m_bHasSpinButtons) {
        rect.left+=p->m_szMargin.cx;
        rect.top+=p->m_szMargin.cy;
        rect.bottom-=p->m_szMargin.cy;
        rect.right-=2;
    } else rect.InflateRect(-p->m_szMargin.cx,-p->m_szMargin.cy);
    impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(p->m_pWndEdit,nullptr,rect.left,rect.top,rect.Width(),rect.Height(),0x14);
    impl__ShowWindow_CWnd__QEAAHH_Z(p->m_pWndEdit,SW_SHOWNOACTIVATE);
    if(p->m_pWndSpin && p->m_pWndSpin->m_hWnd) {
        reinterpret_cast<SpinLayout*>(p->m_pWndSpin)->quickAccess=p->m_bQuickAccessMode;
        impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(reinterpret_cast<HWND>(::SendMessageW(p->m_pWndSpin->m_hWnd,UDM_SETBUDDY,reinterpret_cast<WPARAM>(p->m_pWndEdit?p->m_pWndEdit->m_hWnd:nullptr),0)));
        impl__ShowWindow_CWnd__QEAAHH_Z(p->m_pWndSpin,SW_SHOWNOACTIVATE);
    }
}

// Retail mfc140u RVA 0xfc9a0.
// Symbol: ?SetACCData@CMFCRibbonEdit@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
// mfc140.dll ANSI-twin entry RVA 0xfd550 calls base accessibility handling,
// copies text from +0x298 and dispatches virtual getters; --u has no resolved entry.
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonEdit__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParent, CAccessibilityData* pData) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(p,pParent,*pData);
    pData->m_strAccValue=p->m_strEdit;
    BOOL spin=openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*)>(p,0x4c0)(p);
    pData->m_nAccRole=spin ? ROLE_SYSTEM_PUSHBUTTON : ROLE_SYSTEM_TEXT;
    if(spin) pData->m_bAccState=0;
    if(openmfc::ribbon_side::VSlot<BOOL (MS_ABI*)(void*)>(p,0x1b8)(p)) pData->m_bAccState|=STATE_SYSTEM_PRESSED;
    return TRUE;
}

extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonBar*,UINT,RibbonElementArray&);
namespace {
void SetRibbonEditText(CMFCRibbonEdit* p,const CString& text) {
    if (p->m_strEdit!=text) {
        p->m_strEdit=text;
        if (p->m_pWndEdit && p->m_pWndEdit->m_hWnd) ::SetWindowTextW(p->m_pWndEdit->m_hWnd,p->m_strEdit);
        openmfc::ribbon_side::CallRedraw(p);
    }
    if (p->m_bDontNotify) return;
    auto* bar=p->GetTopLevelRibbonBar();
    if (!bar) return;
    RibbonElementArray peers;
    impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(bar,p->m_nID,peers);
    for (INT_PTR i=0;i<peers.GetSize();++i) {
        auto* other=peers[i];
        if (!other || other==p || !openmfc::ribbon_side::IsKindOf(other,"CMFCRibbonEdit")) continue;
        other->m_bDontNotify=TRUE;
        SetRibbonEditText(static_cast<CMFCRibbonEdit*>(other),text);
        other->m_bDontNotify=FALSE;
    }
}
}
// Symbol: ?SetEditText@CMFCRibbonEdit@@QEAAXV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
// Retail mfc140u RVA 0xfb280; consumes its CString value parameter.
extern "C" void MS_ABI impl__SetEditText_CMFCRibbonEdit__QEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, const CString* strText) {

    struct ValueParameter { const CString* text; ~ValueParameter() { text->~CString(); } } value{strText};
    SetRibbonEditText(static_cast<CMFCRibbonEdit*>(pThis),*strText);

}

// Retail mfc140u RVA 0xfb470.
// Symbol: ?SetTextAlign@CMFCRibbonEdit@@QEAAXH@Z
extern "C" void MS_ABI impl__SetTextAlign_CMFCRibbonEdit__QEAAXH_Z(
    void* pThis, int nAlign) {
    static_cast<CMFCRibbonEdit*>(pThis)->m_nAlign=nAlign;
}

// Retail mfc140u RVA 0xfb480.
// Symbol: ?SetWidth@CMFCRibbonEdit@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetWidth_CMFCRibbonEdit__QEAAXHH_Z(
    void* pThis, int nWidth, int bInFloatyMode) {
    auto* p=static_cast<CMFCRibbonEdit*>(pThis);
    if (p->m_pWndEdit && p->m_pWndEdit->GetSafeHwnd()) return;
    (bInFloatyMode ? p->m_nWidthFloaty : p->m_nWidth)=nWidth;
}

CMFCRibbonEdit::CMFCRibbonEdit(UINT id, int width, const wchar_t* text, int image) : CMFCRibbonEdit() { m_nID = id; m_nWidth = m_nWidthFloaty = width; m_nSmallImageIndex = image; SetText(text); }
