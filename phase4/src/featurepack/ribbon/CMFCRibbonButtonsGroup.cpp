#include "detail/RibbonRetailVtables.h"
#include "detail/RibbonContainerSupport.h"
// CMFCRibbonButtonsGroup — OpenMFC implementation.
// Sources: mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(CMFCRibbonBaseElement*,CArray<CMFCRibbonKeyTip*,CMFCRibbonKeyTip*>&);

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include "detail/RibbonElementSideState.h"
#include "detail/CMFCToolBarImagesSupport.h"
extern double OpenMfcRibbonImageScale();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" int MS_ABI impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(CMFCToolBarImages*,double);

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

namespace rs = openmfc::ribbon_side;
namespace {
using ElementArray = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>;
ElementArray& Buttons(const void* p) {
    return const_cast<CMFCRibbonButtonsGroup*>(reinterpret_cast<const CMFCRibbonButtonsGroup*>(p))->m_arButtons;
}
}

void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup* pThis);

CMFCRibbonButtonsGroup::CMFCRibbonButtonsGroup() { OpenMfcInstallRetailVft_CMFCRibbonButtonsGroup(this); }
// Retail ~CMFCRibbonButtonsGroup (RVA 0xea0a0, mfc140u) calls RemoveAll
// (0xea1c0) before destroying its images and array, so the buttons it owns are
// deleted here before the base and embedded members are destroyed.
CMFCRibbonButtonsGroup::~CMFCRibbonButtonsGroup() {
    OpenMfcInstallRetailVft_CMFCRibbonButtonsGroup(this);
    {
        OpenMfcRibbonGroupRemoveAll(this);
    }
}

// Retail RVA 0xea000 (mfc140u) runs the CMFCRibbonBaseElement constructor,
// initialises m_arButtons and the three image lists, then calls
// AddButton(pButton) (0xea100).  The group is placement-constructed in the
// caller's storage and the button is added.
// Symbol: ??0CMFCRibbonButtonsGroup@@QEAA@PEAVCMFCRibbonBaseElement@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonButtonsGroup__QEAA_PEAVCMFCRibbonBaseElement___Z(
    void* pThis, CMFCRibbonBaseElement* pButton);
extern "C" void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pButton);
extern "C" void* MS_ABI impl___0CMFCRibbonButtonsGroup__QEAA_PEAVCMFCRibbonBaseElement___Z(
    void* pThis, CMFCRibbonBaseElement* pButton) {
    if (pThis == nullptr) return nullptr;
    openmfc::ribbon::ConstructGroup(pThis,g_retailVft_CMFCRibbonButtonsGroup);
    impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(static_cast<CMFCRibbonButtonsGroup*>(pThis), pButton);
    return pThis;
}

// Retail mfc140u RVA 0xea100.
// Symbol: ?AddButton@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pButton) {
    rs::CallSetParentCategory(pButton, pThis->m_pParent);
    static_cast<CMFCRibbonBaseElement*>(pButton)->m_pParentGroup = pThis;
    Buttons(pThis).Add(pButton);
}

// Retail RVA 0xea180 (mfc140u) walks the CList from its head and calls
// AddButton (0xea100) for every element.
// Symbol: ?AddButtons@CMFCRibbonButtonsGroup@@QEAAXAEBV?$CList@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddButtons_CMFCRibbonButtonsGroup__QEAAXAEBV__CList_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, const CList<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& lstButtons) {
    auto pos = lstButtons.GetHeadPosition();
    while (pos.pNode != nullptr) {
        CMFCRibbonBaseElement* pButton = lstButtons.GetNext(pos);
        impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(pThis, pButton);
    }
}

// Retail mfc140u RVA 0xeb6e0.
// Symbol: ?AddToKeyList@CMFCRibbonButtonsGroup@@MEAAXAEAV?$CArray@PEAVCMFCRibbonKeyTip@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, RibbonKeyTipArray& arElems) {
    for (INT_PTR i = 0; i < Buttons(pThis).GetSize(); ++i) {
        auto* pButton = Buttons(pThis)[i];
        {
            rs::VSlot<void (*)(void*, RibbonKeyTipArray&)>(pButton, 0x3d0)(pButton, arElems);
        }
    }
}

// Retail mfc140u RVA 0xeb4f0.
// Symbol: ?AddToListBox@CMFCRibbonButtonsGroup@@MEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonButtonsGroup__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCommandsListBox* pWndListBox, int bDeep) {
    int nIndex = -1;
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        nIndex = rs::CallAddToListBox(buttons[i], pWndListBox, bDeep);
    }
    return nIndex;
}

// Retail mfc140u RVA 0xeb570.
// Symbol: ?CleanUpSizes@CMFCRibbonButtonsGroup@@MEAAXXZ
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonButtonsGroup__MEAAXXZ(CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallCleanUpSizes(buttons[i]);
    }
}

// Retail mfc140u RVA 0xeb1a0.
// Symbol: ?CopyFrom@CMFCRibbonButtonsGroup@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButtonsGroup__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement& src) {
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    OpenMfcRibbonGroupRemoveAll(pThis);
    auto& srcButtons = Buttons(&src);
    for (INT_PTR i = 0; i < srcButtons.GetSize(); ++i) {
        auto* pSrcButton = srcButtons[i];
        CObject* pObj = pSrcButton->GetRuntimeClass()->CreateObject();
        auto* pNew = static_cast<CMFCRibbonBaseElement*>(pObj);
        rs::CallCopyFrom(pNew, *pSrcButton);
        Buttons(pThis).Add(pNew);
    }
    const auto& group=static_cast<const CMFCRibbonButtonsGroup&>(src);
    group.m_Images.CopyTo(pThis->m_Images); group.m_HotImages.CopyTo(pThis->m_HotImages); group.m_DisabledImages.CopyTo(pThis->m_DisabledImages);
}

// Retail mfc140u RVA 0xeaa40.
// Symbol: ?Find@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@PEBV2@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__Find_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEBV2__Z(
    CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement* pElement) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallFind(buttons[i], pElement)) return p;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xeab40.
// Symbol: ?FindByData@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement___K_Z(
    CMFCRibbonButtonsGroup* pThis, unsigned long long dwData) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallFindByData(buttons[i], dwData)) return p;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xeaac0.
// Symbol: ?FindByID@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__I_Z(
    CMFCRibbonButtonsGroup* pThis, unsigned int uiCmdID) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallFindByID(buttons[i], uiCmdID)) return p;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xeabc0.
// Symbol: ?FindByOriginal@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@PEAV2@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByOriginal_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEAV2__Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pOriginal) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallFindByOriginal(buttons[i], pOriginal)) return p;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xeb9c0.
// Symbol: ?GetButtonIndex@CMFCRibbonButtonsGroup@@QEBAHPEBVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__GetButtonIndex_CMFCRibbonButtonsGroup__QEBAHPEBVCMFCRibbonBaseElement___Z(
    const CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement* pButton) {
    if (pButton == nullptr) return -1;
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (buttons[i] == pButton) return static_cast<int>(i);
    }
    return -1;
}

// Retail mfc140u RVA 0xeacb0.
// Symbol: ?GetDroppedDown@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetDroppedDown(buttons[i])) return p;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xeb480.
// Symbol: ?GetElementsByID@CMFCRibbonButtonsGroup@@MEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonButtonsGroup__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, unsigned int uiCmdID, RibbonElementArray& arElements) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallGetElementsByID(buttons[i], uiCmdID, arElements);
    }
}

// Retail mfc140u RVA 0xeb8f0.
// Symbol: ?GetFirstTabStop@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallTabStop(buttons[i], true)) return p;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xeb800.
// Symbol: ?GetFocused@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetFocused(buttons[i])) return p;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xead20.
// Symbol: ?GetHighlighted@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetHighlighted(buttons[i])) return p;
    }
    return nullptr;
}

// Symbol: ?GetImageSize@CMFCRibbonButtonsGroup@@QEBA?BVCSize@@XZ
// Retail mfc140u RVA 0xeb7e0.
extern "C" long long* MS_ABI impl__GetImageSize_CMFCRibbonButtonsGroup__QEBA_BVCSize__XZ(
    const void* pThis, long long* pResult) {
    const auto* group=static_cast<const CMFCRibbonButtonsGroup*>(pThis);
    CSize size=group->m_Images.GetCount()>0 ? group->m_Images.GetImageSize() : CSize(0,0);
    memcpy(pResult,&size,sizeof(size));
    return pResult;
}

// Retail mfc140u RVA 0xeb400.
// Symbol: ?GetItemIDsList@CMFCRibbonButtonsGroup@@MEBAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonButtonsGroup__MEBAXAEAV__CList_II___Z(
    const CMFCRibbonButtonsGroup* pThis, CList<unsigned int, unsigned int>& lstItems) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallGetItemIDsList(buttons[i], lstItems);
    }
}

// Retail mfc140u RVA 0xeb960.
// Symbol: ?GetLastTabStop@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (int i = static_cast<int>(buttons.GetSize()) - 1; i >= 0; --i) {
        if (CMFCRibbonBaseElement* p = rs::CallTabStop(buttons[static_cast<size_t>(i)], false)) return p;
    }
    return nullptr;
}

// Retail mfc140u RVA 0xeac40.
// Symbol: ?GetPressed@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetPressed(buttons[i])) return p;
    }
    return nullptr;
}

// Symbol: ?GetRegularSize@CMFCRibbonButtonsGroup@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" long long* MS_ABI impl__GetRegularSize_CMFCRibbonButtonsGroup__UEAA_AVCSize__PEAVCDC___Z(void* pThis,long long* pResult,void* pDC) {
    // Retail 0xea3f0.
    using namespace openmfc::ribbon;
    auto* group=static_cast<CMFCRibbonButtonsGroup*>(pThis);CSize size(0,0);
    for(auto* item:Array(Buttons(group))) {
        ElementMode(item,TRUE);ElementCalcText(item,static_cast<CDC*>(pDC));CSize measured=ElementSize(item,static_cast<CDC*>(pDC));
        size.cx+=measured.cx;size.cy=std::max(size.cy,measured.cy);
    }
    void* bar=group->m_pRibbonBar;
    if(bar&&rs::IsKindOf(bar,"CMFCRibbonStatusBar")) size.cx+=2;
    std::memcpy(pResult,&size,sizeof(size));return pResult;
}

// Retail mfc140u RVA 0xeb870.
// Symbol: ?GetVisibleElements@CMFCRibbonButtonsGroup@@MEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, RibbonElementArray& arElements) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallGetVisibleElements(buttons[i], arElements);
    }
}

// Retail mfc140u RVA 0xea9d0.
// Symbol: ?HitTest@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonButtonsGroup* pThis, long long point) {
    POINT pt;
    memcpy(&pt, &point, sizeof(pt));
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        const CRect& rc = buttons[i]->m_rect;
        if (::PtInRect(reinterpret_cast<const RECT*>(&rc), pt)) return buttons[i];
    }
    return nullptr;
}

// Retail mfc140u RVA 0xea580.
// Symbol: ?OnAfterChangeRect@CMFCRibbonButtonsGroup@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup* pThis, CDC* pDC) {
    // Retail 0xea580.
    bool status=pThis->m_pRibbonBar && rs::IsKindOf(pThis->m_pRibbonBar,"CMFCRibbonStatusBar");
    bool qat=rs::VSlot<BOOL (MS_ABI*)(void*)>(pThis,0x4b0)(pThis)!=FALSE;
    int top=qat && pThis->m_pRibbonBar && (!pThis->m_pRibbonBar->m_bQuickAccessToolbarOnTop || !pThis->m_pRibbonBar->m_bReplaceFrameCaption) ? 2 : status ? 1 : 0;
    int bottom=(qat || status) ? 1 : 0;
    int height=pThis->m_rect.Height()-bottom-top;
    int x=pThis->m_rect.left+(qat ? 2 : 0), limit=pThis->m_rect.right;
    INT_PTR custom=qat && pThis->m_arButtons.GetSize()>0 ? pThis->m_arButtons.GetSize()-1 : -1;
    if(custom>=0) { CSize size; rs::VSlot<CSize* (MS_ABI*)(void*,CSize*,CDC*)>(pThis->m_arButtons[custom],0x1f8)(pThis->m_arButtons[custom],&size,pDC); limit-=size.cx; }
    bool hidden=false,first=true;
    for(INT_PTR i=0;i<pThis->m_arButtons.GetSize();++i) {
        auto* child=pThis->m_arButtons[i]; child->m_bShowGroupBorder=TRUE;
        if(child->m_pRibbonBar) child->m_bShowGroupBorder=rs::VSlot<BOOL (MS_ABI*)(void*,CMFCRibbonButtonsGroup*)>(child->m_pRibbonBar,0x698)(child->m_pRibbonBar,pThis);
        if(pThis->m_rect.IsRectEmpty()) {
            child->m_rect.SetRectEmpty(); rs::VSlot<void (MS_ABI*)(void*,CDC*)>(child,0x258)(child,pDC); continue;
        }
        rs::CallSetParentCategory(child,pThis->m_pParent);
        CSize size; rs::VSlot<CSize* (MS_ABI*)(void*,CSize*,CDC*)>(child,0x1f8)(child,&size,pDC);
        int y=pThis->m_rect.top+(i==custom ? 0 : top), h=height-(i==custom ? 1 : 0);
        child->m_rect=CRect(x,y,x+size.cx,y+h);
        bool separator=hidden && rs::VSlot<BOOL (MS_ABI*)(void*)>(child,0x240)(child);
        if((child->m_rect.right>limit || separator) && i!=custom) { child->m_rect.SetRectEmpty(); hidden=true; }
        else x+=size.cx;
        rs::VSlot<void (MS_ABI*)(void*,CDC*)>(child,0x258)(child,pDC);
        child->m_Location=first ? (i==pThis->m_arButtons.GetSize()-1 ? 1 : 2) : (i==pThis->m_arButtons.GetSize()-1 ? 3 : 4);
        first=false;
    }
}

// Retail mfc140u RVA 0xea240.
// Symbol: ?OnDraw@CMFCRibbonButtonsGroup@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup* pThis, CDC* pDC) {
    if(pThis->m_rect.IsRectEmpty()) return;
    auto* vm=CMFCVisualManager::GetInstance(); CRect rect=pThis->m_rect;
    COLORREF color=rs::VSlot<COLORREF (MS_ABI*)(void*,CDC*,CMFCRibbonButtonsGroup*,const CRect*)>(vm,0x4d8)(vm,pDC,pThis,&rect);
    COLORREF previous=COLORREF(-1);
    if(color!=COLORREF(-1)) previous=rs::VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,color);
    for(INT_PTR i=0;i<pThis->m_arButtons.GetSize();++i) {
        auto* child=pThis->m_arButtons[i]; if(child->m_rect.IsRectEmpty()) continue;
        CString text=child->m_strText; CSize image=rs::CallImageSize(child,1);
        if(image.cx || image.cy) child->m_strText.Empty();
        rs::VSlot<void (MS_ABI*)(void*,CDC*)>(child,0x308)(child,pDC);
        child->m_strText=text;
    }
    if(previous!=COLORREF(-1)) rs::VSlot<COLORREF (MS_ABI*)(void*,COLORREF)>(pDC,0x70)(pDC,previous);
}

// Retail mfc140u RVA 0xeb000.
// Symbol: ?OnDrawImage@CMFCRibbonButtonsGroup@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__OnDrawImage_CMFCRibbonButtonsGroup__UEAAXPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButtonsGroup* pThis, CDC* pDC, const RECT* rectImage,
    CMFCRibbonBaseElement* pButton, int nImageIndex) {
    BOOL disabled=rs::VSlot<BOOL (MS_ABI*)(void*)>(pButton,0x1c8)(pButton);
    CMFCToolBarImages* images=&pThis->m_Images;
    if(disabled && pThis->m_DisabledImages.GetCount()>0) images=&pThis->m_DisabledImages;
    else if(rs::VSlot<BOOL (MS_ABI*)(void*)>(pButton,0x1b0)(pButton) && pThis->m_HotImages.GetCount()>0) images=&pThis->m_HotImages;
    if(images->GetCount()<=0) return;
    OpenMfcRibbonImageScale();
    *reinterpret_cast<COLORREF*>(reinterpret_cast<char*>(images)+0xd8)=*reinterpret_cast<COLORREF*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A+0x28);
    tagAFXDrawState state{}; images->PrepareDrawImage(state,CSize(0,0),FALSE);
    BOOL faded=rs::VSlot<BOOL (MS_ABI*)(void*)>(pButton,0x1c8)(pButton) && pThis->m_DisabledImages.GetCount()==0;
    images->Draw(pDC,rectImage->left+1,rectImage->top,nImageIndex,FALSE,faded,FALSE,FALSE,FALSE,255);
    images->EndDrawImage(state);
}

// Retail mfc140u RVA 0xeb760.
// Symbol: ?OnRTLChanged@CMFCRibbonButtonsGroup@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(
    CMFCRibbonButtonsGroup* pThis, int bIsRTL) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallOnRTLChanged(buttons[i], bIsRTL);
    }
}

// Retail mfc140u RVA 0xea950.
// Symbol: ?OnShow@CMFCRibbonButtonsGroup@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(
    CMFCRibbonButtonsGroup* pThis, int bShow) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallOnShow(buttons[i], bShow);
    }
}

// Retail mfc140u RVA 0xea500.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallOnUpdateCmdUI(buttons[i], pCmdUI, pTarget, bDisableIfNoHndler);
    }
}

// Retail RVA 0xea1c0 (mfc140u) deletes every non-NULL button through its
// scalar deleting destructor (vtable +0x8, flag 1) and SetSize(0)s the array.
void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (INT_PTR i = 0; i < buttons.GetSize(); ++i) {
        auto* button = buttons[i];
        if (button) rs::VSlot<void* (*)(void*, unsigned)>(button, 8)(button, 1);
    }
    buttons.RemoveAll();
}
// Symbol: ?RemoveAll@CMFCRibbonButtonsGroup@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(CMFCRibbonButtonsGroup* pThis) {
    OpenMfcRibbonGroupRemoveAll(pThis);
}

// Retail mfc140u RVA 0xead90.
// Symbol: ?ReplaceByID@CMFCRibbonButtonsGroup@@MEAAHIPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__ReplaceByID_CMFCRibbonButtonsGroup__MEAAHIPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, unsigned int uiCmdID, CMFCRibbonBaseElement* pElem) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        CMFCRibbonBaseElement* pButton = buttons[i];
        if (pButton->GetID() == uiCmdID) {
            rs::CallCopyFrom(pElem, *pButton);
            Buttons(pThis)[i] = pElem;
            delete static_cast<CObject*>(pButton);
            return TRUE;
        }
        if (rs::CallReplaceByID(pButton, uiCmdID, pElem)) return TRUE;
    }
    return FALSE;
}

// Retail mfc140u RVA 0xeae70.
// Symbol: ?SetImages@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCToolBarImages@@00@Z
extern "C" void MS_ABI impl__SetImages_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCToolBarImages__00_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCToolBarImages* pImages,
    CMFCToolBarImages* pHotImages, CMFCToolBarImages* pDisabledImages) {
    if(pImages) pImages->CopyTo(pThis->m_Images);
    if(pHotImages) pHotImages->CopyTo(pThis->m_HotImages);
    if(pDisabledImages) pDisabledImages->CopyTo(pThis->m_DisabledImages);
    double scale=OpenMfcRibbonImageScale(); CSize size=pThis->m_Images.GetImageSize();
    if(scale!=1. && size.cx==16 && size.cy==16) {
        COLORREF transparent=*reinterpret_cast<COLORREF*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A+0x28);
        for(auto* images : {&pThis->m_Images,&pThis->m_HotImages,&pThis->m_DisabledImages}) {
            *reinterpret_cast<COLORREF*>(reinterpret_cast<char*>(images)+0xd8)=transparent;
            impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(images,scale);
        }
    }
}

// Retail mfc140u RVA 0xeb330.
// Symbol: ?SetOriginal@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetOriginal_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pOriginal) {
    CMFCRibbonBaseElement* pRoot = pOriginal;
    if (pRoot != nullptr) {
        while (static_cast<CMFCRibbonBaseElement*>(pRoot)->m_pOriginal != nullptr) pRoot = static_cast<CMFCRibbonBaseElement*>(pRoot)->m_pOriginal;
    }
    pThis->m_pOriginal = pRoot;
    if (pOriginal == nullptr || !rs::IsKindOf(pOriginal, "CMFCRibbonButtonsGroup")) return;
    auto& mine = Buttons(pThis);
    auto& theirs = Buttons(pOriginal);
    if (mine.GetSize() != theirs.GetSize()) return;
    for (size_t i = 0; i < mine.GetSize(); ++i) {
        rs::CallSetOriginal(mine[i], theirs[i]);
    }
}

// Retail mfc140u RVA 0xeb660.
// Symbol: ?SetParentCategory@CMFCRibbonButtonsGroup@@UEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonButtonsGroup__UEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCategory* pCategory) {
    pThis->m_pParent = pCategory;
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallSetParentCategory(buttons[i], pCategory);
    }
}

// Retail mfc140u RVA 0xeb2b0.
// Symbol: ?SetParentMenu@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" void MS_ABI impl__SetParentMenu_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonPanelMenuBar___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonPanelMenuBar* pMenuBar) {
    pThis->m_pParentMenu = pMenuBar;
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallSetParentMenu(buttons[i], pMenuBar);
    }
}

// Retail mfc140u RVA 0xeb5e0.
// Symbol: ?SetParentRibbonBar@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBar___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBar* pRibbonBar) {
    pThis->m_pRibbonBar = pRibbonBar;
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.GetSize(); ++i) {
        rs::CallSetParentRibbonBar(buttons[i], pRibbonBar);
    }
}
