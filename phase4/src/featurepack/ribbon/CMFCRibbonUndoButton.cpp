#include "detail/RibbonElementSideState.h"
#include "detail/RibbonRetailVtables.h"
// CMFCRibbonUndoButton — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(CMFCRibbonButton*,CMFCRibbonBaseElement*,int);
extern "C" void MS_ABI impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(
    void* pThis, long long point);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGallery__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement* pSource);
extern "C" void MS_ABI impl__Copy_CStringArray__QEAAXAEBV1__Z(
    CStringArray* pThis, const CStringArray* pSource);
extern "C" void MS_ABI impl__SetAtGrow_CStringArray__QEAAX_JPEB_W_Z(
    CStringArray* pThis, long long nIndex, const wchar_t* value);
extern "C" void MS_ABI impl__SetSize_CStringArray__QEAAX_J0_Z(
    CStringArray* pThis, long long nNewSize, long long nGrowBy);

extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonGallery__MEAAXXZ(CMFCRibbonGallery*);
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(CMFCRibbonBaseElement*,int);
extern "C" void MS_ABI impl__RedrawIcons_CMFCRibbonGallery__QEAAXXZ(CMFCRibbonGallery*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ();
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetElement_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__H_Z(const CMFCRibbonPanel*,int);
// Retail mfc140u RVA 0x128810.
// Symbol: ??0CMFCRibbonUndoButton@@QEAA@IPEB_WHH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_IPEB_WHH_Z(
    void* pThis, int id, const wchar_t* text, int width, int height) {
    return new(pThis) CMFCRibbonUndoButton(id,text,width,height);
}

// Retail mfc140u RVA 0x128920.
// Symbol: ??0CMFCRibbonUndoButton@@QEAA@IPEB_WPEAUHICON__@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_IPEB_WPEAUHICON_____Z(
    void* pThis, int id, const wchar_t* text, void* icon) {
    return new(pThis) CMFCRibbonUndoButton(id,text,static_cast<HICON>(icon));
}

// Retail mfc140u RVA 0x1286e0.
// Symbol: ??0CMFCRibbonUndoButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_XZ(void* pThis) {
    return new(pThis) CMFCRibbonUndoButton();
}

// Retail mfc140u RVA 0x128b90.
// Symbol: ??1CMFCRibbonUndoButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonUndoButton__UEAA_XZ(void* pThis) {
    static_cast<CMFCRibbonUndoButton*>(pThis)->CMFCRibbonUndoButton::~CMFCRibbonUndoButton();
}

// Retail mfc140u RVA 0x128c40.
// Symbol: ?AddUndoAction@CMFCRibbonUndoButton@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__AddUndoAction_CMFCRibbonUndoButton__QEAAXPEB_W_Z(
    void* pThis, const wchar_t* lpszLabel) {
    auto* p = static_cast<CMFCRibbonUndoButton*>(pThis);
    reinterpret_cast<void (MS_ABI*)(void*)>((*static_cast<void***>(pThis))[0x510/8])(pThis);
    p->m_arLabels.Add(CString(lpszLabel)); p->m_nIcons = static_cast<int>(p->m_arLabels.GetSize());
    p->m_sizeMaxText = CSize(0,0);
}

// Retail mfc140u RVA 0x128ca0.
// Symbol: ?CleanUpUndoList@CMFCRibbonUndoButton@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUpUndoList_CMFCRibbonUndoButton__QEAAXXZ(
    void* pThis) {
    auto* p = static_cast<CMFCRibbonUndoButton*>(pThis);
    reinterpret_cast<void (MS_ABI*)(void*)>((*static_cast<void***>(pThis))[0x510/8])(pThis);
    p->m_arLabels.RemoveAll(); p->m_sizeMaxText = CSize(0,0);
}

// Retail mfc140u RVA 0x128a40.
// Symbol: ?CommonInit@CMFCRibbonUndoButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonUndoButton__IEAAXXZ(
    void* pThis) {
    auto* p = static_cast<CMFCRibbonUndoButton*>(pThis);
    p->m_nActionNumber = -1; p->m_nIconsInRow = p->m_bIsButtonMode = p->m_bIsDefaultCommand = TRUE;
    p->m_sizeMaxText = CSize(0,0);
    CString* strings[]={&p->m_strCancel,&p->m_strUndoOne,&p->m_strUndoFmt};
    const UINT ids[]={0x42cd,0x42cf,0x42ce};
    for(int i=0;i<3;++i) {
        auto module=static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(ids[i]));
        if(!module || !strings[i]->LoadString(module,ids[i])) AfxThrowInvalidArgException();
    }
    auto* label = new CMFCRibbonButton(0, p->m_strCancel);
    OpenMfcInstallRetailVft_CRibbonUndoLabel(label);
    label->m_szMargin = CSize(0,0); label->m_bIsOnPaletteTop = FALSE;
    impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(p,label,-1);
}

// Retail mfc140u RVA 0x128e00.
// Symbol: ?CopyFrom@CMFCRibbonUndoButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonUndoButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* pSource) {
    impl__CopyFrom_CMFCRibbonGallery__MEAAXAEBVCMFCRibbonBaseElement___Z(pThis, static_cast<const CMFCRibbonBaseElement*>(pSource));
    auto* p = static_cast<CMFCRibbonUndoButton*>(pThis); const auto* src = static_cast<const CMFCRibbonUndoButton*>(pSource);
    p->m_arLabels.Copy(src->m_arLabels); p->m_nActionNumber = src->m_nActionNumber;
    p->m_nIcons = src->m_nIcons; p->m_sizeMaxText = src->m_sizeMaxText;
}

// Retail mfc140u RVA 0x1286a0.
// Symbol: ?CreateObject@CMFCRibbonUndoButton@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonUndoButton__SAPEAVCObject__XZ() {
    return new CMFCRibbonUndoButton();
}

// Symbol: ?GetIconSize@CMFCRibbonUndoButton@@MEBA?AVCSize@@XZ
extern "C" void* MS_ABI impl__GetIconSize_CMFCRibbonUndoButton__MEBA_AVCSize__XZ(
    const void* pThis, void* pResult) {
    // Retail RVA 0x128e90 (mfc140u) reads eight bytes from this+0x4fc
    // into the hidden return buffer and returns that buffer.
    std::memcpy(pResult, static_cast<const std::uint8_t*>(pThis) + 0x4fc, sizeof(std::uint64_t));
    return pResult;
}

// Retail mfc140u RVA 0x128ce0.
// Symbol: ?NotifyHighlightListItem@CMFCRibbonUndoButton@@MEAAXH@Z
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonUndoButton__MEAAXH_Z(
    void* pThis, int nIndex) {
    auto* undo=static_cast<CMFCRibbonUndoButton*>(pThis);
    if(undo->m_pPopupMenu) {
        undo->m_nActionNumber=nIndex+1; CString text=undo->m_strCancel;
        if(undo->m_nActionNumber==1) text=undo->m_strUndoOne;
        else if(undo->m_nActionNumber>1) text.Format(undo->m_strUndoFmt,undo->m_nActionNumber);
        auto* popup=reinterpret_cast<CObject*>(undo->m_pPopupMenu);
        if(popup->IsKindOf(impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ())) {
            auto* panel=*reinterpret_cast<CMFCRibbonPanel**>(reinterpret_cast<char*>(popup)+0x2f28);
            if(panel) if(auto* label=impl__GetElement_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__H_Z(panel,0)) {
                openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,const wchar_t*)>(label,0x178)(label,text);
                openmfc::ribbon_side::CallRedraw(label);
            }
        }
        impl__RedrawIcons_CMFCRibbonGallery__QEAAXXZ(undo);
    }
    impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(undo,nIndex);
}

// Retail mfc140u RVA 0x128e80.
// Symbol: ?OnClick@CMFCRibbonUndoButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonUndoButton__MEAAXVCPoint___Z(
    void* pThis, long long point) {
    static_cast<CMFCRibbonUndoButton*>(pThis)->m_nActionNumber = -1;
    impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(pThis, point);
}

// Retail RVA 0x129000 (mfc140u) checks pButton with CObject::IsKindOf
// against the CMFCRibbonButton descriptor, dispatches this object's vtable
// slot 0x340 on a match, and returns 1; otherwise it returns 0. Both the
// runtime-class getter and IsKindOf thunk are available in OpenMFC.
// Symbol: ?OnClickPaletteSubItem@CMFCRibbonUndoButton@@MEAAHPEAVCMFCRibbonButton@@PEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" int MS_ABI impl__OnClickPaletteSubItem_CMFCRibbonUndoButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(
    void* pThis, void* pButton, void* pMenuBar) {
    (void)pMenuBar;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(static_cast<CMFCRibbonButton*>(pButton)),
            impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ())) {
        return 0;
    }
    void** vtable = *reinterpret_cast<void***>(pThis);
    using DispatchFn = void (MS_ABI *)(void*);
    reinterpret_cast<DispatchFn>(vtable[0x340 / sizeof(void*)])(pThis);
    return 1;
}

// Retail mfc140u RVA 0x128ea0.
// Symbol: ?OnDrawPaletteIcon@CMFCRibbonUndoButton@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonUndoButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    void* pThis, void* pDC, const void* rectIcon, int nIconIndex,
    void* pIcon, unsigned long clrText) {
    auto* undo=static_cast<CMFCRibbonUndoButton*>(pThis); auto* icon=static_cast<CMFCRibbonGalleryIcon*>(pIcon);
    auto* dc=static_cast<CDC*>(pDC); BOOL checked=icon->m_bIsChecked,highlighted=icon->m_bIsHighlighted;
    icon->m_bIsChecked=FALSE; icon->m_bIsHighlighted=nIconIndex<undo->m_nActionNumber;
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,CDC*)>(icon,0x4f0)(icon,dc);
    CRect rect=*static_cast<const CRect*>(rectIcon); rect.DeflateRect(5,0); COLORREF old=COLORREF(-1);
    if(clrText!=COLORREF(-1)) old=openmfc::ribbon_side::VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(dc,0x70)(dc,clrText);
    if(nIconIndex<0 || nIconIndex>=undo->m_arLabels.GetSize()) AfxThrowInvalidArgException();
    const CString& label=undo->m_arLabels[nIconIndex];
    openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(dc,0xe0)(dc,label,label.GetLength(),&rect,0x24);
    if(clrText!=COLORREF(-1)) openmfc::ribbon_side::VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(dc,0x70)(dc,old);
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*,CDC*)>(icon,0x4f8)(icon,dc);
    icon->m_bIsChecked=checked; icon->m_bIsHighlighted=highlighted;
}

// Retail mfc140u RVA 0x129050.
// Symbol: ?OnShowPopupMenu@CMFCRibbonUndoButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonUndoButton__MEAAXXZ(
    void* pThis) {
    auto* undo=static_cast<CMFCRibbonUndoButton*>(pThis);
    impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(undo); undo->m_bSmallIcons=FALSE;
    if(undo->m_sizeMaxText.cx==0 && undo->m_sizeMaxText.cy==0) {
        auto* bar=undo->GetTopLevelRibbonBar(); HWND window=bar->m_hWnd; HDC dc=::GetDC(window);
        HGDIOBJ font=reinterpret_cast<HGDIOBJ>(::SendMessageW(window,WM_GETFONT,0,0)); HGDIOBJ old=::SelectObject(dc,font);
        for(INT_PTR i=0;i<undo->m_arLabels.GetSize();++i) { SIZE size{}; const CString& label=undo->m_arLabels[i]; ::GetTextExtentPoint32W(dc,label,label.GetLength(),reinterpret_cast<SIZE*>(&size));
            undo->m_sizeMaxText.cx=(std::max)(undo->m_sizeMaxText.cx,int(size.cx)); undo->m_sizeMaxText.cy=(std::max)(undo->m_sizeMaxText.cy,int(size.cy)); }
        const CString* labels[]={&undo->m_strCancel,&undo->m_strUndoOne,&undo->m_strUndoFmt};
        for(auto* label:labels) { SIZE size{}; ::GetTextExtentPoint32W(dc,*label,label->GetLength(),reinterpret_cast<SIZE*>(&size)); undo->m_sizeMaxText.cx=(std::max)(undo->m_sizeMaxText.cx,int(size.cx)); }
        undo->m_sizeMaxText.cx+=10; ::SelectObject(dc,old); ::ReleaseDC(window,dc);
    }
    undo->m_nActionNumber=-1; impl__OnShowPopupMenu_CMFCRibbonGallery__MEAAXXZ(undo);
}

