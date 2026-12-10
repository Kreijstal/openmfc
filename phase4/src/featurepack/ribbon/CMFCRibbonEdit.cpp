#include "detail/RibbonRetailVtables.h"
// CMFCRibbonEdit — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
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
// Retail mfc140u RVA 0xfc1d0 allocates/constructs the edit control and reads
// CMFCRibbonEdit state at +0x118 and +0x28c; it cannot safely use this layout.
extern "C" void* MS_ABI impl__CreateEdit_CMFCRibbonEdit__UEAAPEAVCMFCRibbonRichEditCtrl__PEAVCWnd__K_Z(
    void* pThis, CWnd* pWndParent, unsigned long dwEditStyle) {
    (void)pThis;
    (void)pWndParent;
    (void)dwEditStyle;
    return nullptr;
}

// Symbol: ?CreateSpinButton@CMFCRibbonEdit@@IEAAHPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@@Z
// Retail mfc140u RVA 0xfc2a0 conditionally creates a spin control using owner
// fields at +0x278..+0x2a8; the corresponding retail layout is absent locally.
extern "C" int MS_ABI impl__CreateSpinButton_CMFCRibbonEdit__IEAAHPEAVCMFCRibbonRichEditCtrl__PEAVCWnd___Z(
    void* pThis, void* pWndEdit, CWnd* pWndParent) {
    (void)pThis;
    (void)pWndEdit;
    (void)pWndParent;
    return 0;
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
// Retail mfc140u RVA 0xfbe20 delegates to the base then may create/reposition
// edit and spin controls using inherited/edit-specific fields through +0x2a8.
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonEdit__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
}

// Symbol: ?OnDrawLabelAndImage@CMFCRibbonEdit@@UEAAXPEAVCDC@@@Z
// Retail mfc140u RVA 0xfb720 reads inherited ribbon state and performs virtual
// drawing calls; those base fields/vtable layout do not match this declaration.
extern "C" void MS_ABI impl__OnDrawLabelAndImage_CMFCRibbonEdit__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
}

// Symbol: ?OnDrawOnList@CMFCRibbonEdit@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
// Retail mfc140u RVA 0xfb920 draws through inherited ribbon state and virtual
// calls, and temporarily mutates base-element fields; the layout is unavailable.
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonEdit__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    void* pThis, CDC* pDC, const CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bIsHighlighted) {
    (void)pThis;
    (void)pDC;
    (void)strText;
    (void)nTextOffset;
    (void)rect;
    (void)bIsSelected;
    (void)bIsHighlighted;
}

// Symbol: ?OnHighlight@CMFCRibbonEdit@@UEAAXH@Z
// mfc140.dll ANSI-twin entry RVA 0xfd080: when the owned edit HWND exists, sets
// its highlighted state and sends a control message; --u has no resolved entry.
extern "C" void MS_ABI impl__OnHighlight_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bHighlight) {
    (void)pThis;
    (void)bHighlight;
}

// Symbol: ?OnKey@CMFCRibbonEdit@@UEAAHH@Z
// mfc140.dll ANSI-twin entry RVA 0xfd360 reads edit/focus members (+0x148,
// +0x298, +0x2a0) and dispatches through virtual calls; --u has no resolved entry.
extern "C" int MS_ABI impl__OnKey_CMFCRibbonEdit__UEAAHH_Z(void* pThis, int bIsMenuKey) {
    (void)pThis;
    (void)bIsMenuKey;
    return 0;
}

// Symbol: ?OnLButtonDown@CMFCRibbonEdit@@UEAAXVCPoint@@@Z
// mfc140.dll ANSI-twin entry RVA 0xfc8a0 is a tail jump to a fixed helper;
// --u has no resolved entry and the required base-class layout is not modeled.
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonEdit__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    (void)pThis;
    (void)point;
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
// mfc140.dll ANSI-twin entry RVA 0xfd410 adjusts inherited rectangles and
// conditionally dispatches virtual calls; --u has no resolved entry.
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bIsRTL) {
    (void)pThis;
    (void)bIsRTL;
}

// Symbol: ?OnSetFocus@CMFCRibbonEdit@@UEAAXH@Z
// mfc140.dll ANSI-twin entry RVA 0xfd0f0 accesses the edit control at +0x2a0,
// updates focus state at +0x290 and calls virtual slots; --u has no resolved entry.
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bSet) {
    (void)pThis;
    (void)bSet;
}

// Symbol: ?OnShow@CMFCRibbonEdit@@UEAAXH@Z
// mfc140.dll ANSI-twin entry RVA 0xfcf90 conditionally toggles visibility on
// the edit/spin HWNDs at +0x2a0/+0x2a8; --u has no resolved entry.
extern "C" void MS_ABI impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(
    void* pThis, int bShow) {
    (void)pThis;
    (void)bShow;
}

// Symbol: ?PreLMouseDown@CMFCRibbonEdit@@UEAAHVCPoint@@@Z
// mfc140.dll ANSI-twin entry RVA 0xfd2c0 checks inherited/edit focus fields
// and invokes a virtual slot; --u has no resolved entry and the layout is absent.
extern "C" int MS_ABI impl__PreLMouseDown_CMFCRibbonEdit__UEAAHVCPoint___Z(
    void* pThis, long long point) {
    (void)pThis;
    (void)point;
    return 0;
}

// Symbol: ?Redraw@CMFCRibbonEdit@@UEAAXXZ
// mfc140.dll ANSI-twin entry RVA 0xfcff0 calls the base redraw then redraws
// the edit/spin controls at +0x2a0/+0x2a8; --u has no resolved entry.
extern "C" void MS_ABI impl__Redraw_CMFCRibbonEdit__UEAAXXZ(void* pThis) {
    (void)pThis;
}

// Symbol: ?RepositionRibbonEditCtrl@CMFCRibbonEdit@@IEAAXXZ
// mfc140.dll ANSI-twin entry RVA 0xfc9f0 creates and positions controls using
// a large set of inherited/edit members; --u has no resolved entry or layout.
extern "C" void MS_ABI impl__RepositionRibbonEditCtrl_CMFCRibbonEdit__IEAAXXZ(
    void* pThis) {
    (void)pThis;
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
