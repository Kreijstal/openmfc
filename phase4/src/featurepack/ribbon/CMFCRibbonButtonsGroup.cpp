// CMFCRibbonButtonsGroup — OpenMFC implementation.
// Sources: mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(CMFCRibbonBaseElement*,CArray<CMFCRibbonKeyTip*,CMFCRibbonKeyTip*>&);

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include "detail/RibbonElementSideState.h"
#include "detail/RibbonContainerSupport.h"
extern "C" void impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(CMFCRibbonBaseElement*,CDC*);
extern "C" void impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton*,CDC*);

#include "detail/CMFCToolBarImagesSupport.h"
extern "C" int impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(CMFCToolBarImages*,double);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---------------------------------------------------------------------------
// Object model.  Retail keeps the buttons in CArray m_arButtons (+0x180) and
// three embedded CMFCToolBarImages (+0x1a8 / +0x340 / +0x4d8).  OpenMFC's
// CMFCRibbonButtonsGroup is the compact afxmfc.h declaration, so the button
// array lives in the ribbon_side table (detail/RibbonElementSideState.h,
// ElementState::items) together with the inherited element members retail
// reads (m_pParent +0xe0, m_pRibbonBar +0xd8, m_pParentMenu +0xf8, m_pOriginal
// +0xe8, m_pParentGroup +0xf0 of each button).  Every retail virtual call on a
// button goes through the ribbon_side Call* helpers (retail slot for a
// client-built object, the exported OpenMFC implementation otherwise).
// Retail's CArray bounds ENSURE (AfxThrowInvalidArgException, 0x227720) cannot
// fire for the in-range indices these loops use, so it is not reproduced.
// ---------------------------------------------------------------------------

using openmfc::ribbon_side::State;
namespace rs = openmfc::ribbon_side;

namespace {
class ButtonsView {
    std::vector<CMFCRibbonBaseElement*>* compact=nullptr;
    openmfc::ribbon::ElementArray* native=nullptr;
public:
    explicit ButtonsView(const void* owner) {
        if(rs::IsOwnObject(owner)) compact=&State(owner).items;
        else native=&openmfc::ribbon::Field<openmfc::ribbon::ElementArray>(const_cast<void*>(owner),0x180);
    }
    size_t size() const { return native?size_t(native->GetSize()):compact->size(); }
    bool empty() const {return size()==0;}
    auto begin() const {return native?native->GetData():compact->data();}
    auto end() const {return size()?begin()+size():begin();}
    CMFCRibbonBaseElement*& operator[](size_t i) const {return begin()[i];}
    void push_back(CMFCRibbonBaseElement* value) {if(native)native->Add(value);else compact->push_back(value);}
    void clear() {if(native)native->RemoveAll();else compact->clear();}
    void swap(std::vector<CMFCRibbonBaseElement*>& out) {
        if(!native) {compact->swap(out);return;}
        openmfc::ribbon::Array(*native).swap(out);
    }
};
ButtonsView Buttons(const void* owner) {return ButtonsView(owner);}
RECT GroupChildRect(const CMFCRibbonBaseElement* child) {return rs::IsOwnObject(child)?State(child).rect:openmfc::ribbon::Field<RECT>(child,0xc8);}

} // namespace

void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup* pThis);

CMFCRibbonButtonsGroup::CMFCRibbonButtonsGroup() { memset(_pad, 0, sizeof(_pad)); }
// Retail ~CMFCRibbonButtonsGroup (RVA 0xea0a0, mfc140u) calls RemoveAll
// (0xea1c0) before destroying its images and array, so the buttons it owns are
// deleted here as well; ~CMFCRibbonBaseElement then drops the side entry.
CMFCRibbonButtonsGroup::~CMFCRibbonButtonsGroup() {
    if (rs::Find(this) != nullptr) {
        OpenMfcRibbonGroupRemoveAll(this);
    }
}

// Retail RVA 0xea000 (mfc140u) runs the CMFCRibbonBaseElement constructor,
// initialises m_arButtons and the three image lists, then calls
// AddButton(pButton) (0xea100).  The group is placement-constructed in the
// caller's storage (the compact OpenMFC object) and the button is added.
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

// Retail RVA 0xea100 (mfc140u): pButton->SetParentCategory(m_pParent) through
// vtable +0x2d8, pButton->m_pParentGroup (+0xf0) = this, m_arButtons.Add.
// Symbol: ?AddButton@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pButton) {
    rs::CallSetParentCategory(pButton, rs::IsOwnObject(pThis)?State(pThis).pParent:openmfc::ribbon::Field<CMFCRibbonCategory*>(pThis,0xe0));
    if(rs::IsOwnObject(pButton)) State(pButton).pParentGroup=pThis;else openmfc::ribbon::Field<CMFCRibbonButtonsGroup*>(pButton,0xf0)=pThis;
    Buttons(pThis).push_back(pButton);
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

// Retail RVA 0xeb6e0 (mfc140u) calls AddToKeyList (vtable +0x3d0) on every
// button.
// Symbol: ?AddToKeyList@CMFCRibbonButtonsGroup@@MEAAXAEAV?$CArray@PEAVCMFCRibbonKeyTip@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, RibbonKeyTipArray& arElems) {
    for (CMFCRibbonBaseElement* pButton : Buttons(pThis)) {
        if (!rs::IsOwnObject(pButton)) {
            rs::VSlot<void (*)(void*, RibbonKeyTipArray&)>(pButton, 0x3d0)(pButton, arElems);
        } else {
            impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(pButton, arElems);
        }
    }
}

// Retail RVA 0xeb4f0 (mfc140u): nIndex = -1; for each button nIndex =
// button->AddToListBox(pWndListBox, bDeep) (vtable +0x2f8); returns the last
// result.
// Symbol: ?AddToListBox@CMFCRibbonButtonsGroup@@MEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonButtonsGroup__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCommandsListBox* pWndListBox, int bDeep) {
    int nIndex = -1;
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        nIndex = rs::CallAddToListBox(buttons[i], pWndListBox, bDeep);
    }
    return nIndex;
}

// Retail RVA 0xeb570 (mfc140u) calls CleanUpSizes (vtable +0x318) on every
// button.
// Symbol: ?CleanUpSizes@CMFCRibbonButtonsGroup@@MEAAXXZ
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonButtonsGroup__MEAAXXZ(CMFCRibbonButtonsGroup* pThis) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallCleanUpSizes(buttons[i]);
    }
}

// Symbol: ?CopyFrom@CMFCRibbonButtonsGroup@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButtonsGroup__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement& src) {
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    OpenMfcRibbonGroupRemoveAll(pThis);
    const auto srcButtons = Buttons(&src);  // copy: src may alias this
    for (CMFCRibbonBaseElement* pSrcButton : srcButtons) {
        CObject* pObj = pSrcButton->GetRuntimeClass()->CreateObject();
        auto* pNew = static_cast<CMFCRibbonBaseElement*>(pObj);
        rs::CallCopyFrom(pNew, *pSrcButton);
        Buttons(pThis).push_back(pNew);
    }
    if(!rs::IsOwnObject(pThis)&&!rs::IsOwnObject(&src))
        for(size_t offset:{size_t(0x1a8),size_t(0x340),size_t(0x4d8)})
            openmfc::ribbon::Field<CMFCToolBarImages>(const_cast<CMFCRibbonBaseElement*>(&src),offset).CopyTo(openmfc::ribbon::Field<CMFCToolBarImages>(pThis,offset));
}

// Retail RVA 0xeaa40 (mfc140u): first non-NULL button->Find(pElement)
// (vtable +0x348).
// Symbol: ?Find@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@PEBV2@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__Find_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEBV2__Z(
    CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement* pElement) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallFind(buttons[i], pElement)) return p;
    }
    return nullptr;
}

// Retail RVA 0xeab40 (mfc140u): first non-NULL button->FindByData(dwData)
// (vtable +0x358).
// Symbol: ?FindByData@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement___K_Z(
    CMFCRibbonButtonsGroup* pThis, unsigned long long dwData) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallFindByData(buttons[i], dwData)) return p;
    }
    return nullptr;
}

// Retail RVA 0xeaac0 (mfc140u): first non-NULL button->FindByID(uiCmdID)
// (vtable +0x350).
// Symbol: ?FindByID@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__I_Z(
    CMFCRibbonButtonsGroup* pThis, unsigned int uiCmdID) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallFindByID(buttons[i], uiCmdID)) return p;
    }
    return nullptr;
}

// Retail RVA 0xeabc0 (mfc140u): first non-NULL button->FindByOriginal(p)
// (vtable +0x360).
// Symbol: ?FindByOriginal@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@PEAV2@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByOriginal_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEAV2__Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pOriginal) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallFindByOriginal(buttons[i], pOriginal)) return p;
    }
    return nullptr;
}

// Retail RVA 0xeb9c0 (mfc140u): -1 for a NULL argument, else the index of the
// matching pointer in m_arButtons, else -1.
// Symbol: ?GetButtonIndex@CMFCRibbonButtonsGroup@@QEBAHPEBVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__GetButtonIndex_CMFCRibbonButtonsGroup__QEBAHPEBVCMFCRibbonBaseElement___Z(
    const CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement* pButton) {
    // Retail 0xeb9c0.
    if(!pButton) return -1;
    auto items=Buttons(pThis);
    for(size_t i=0;i<items.size();++i) if(items[i]==pButton) return int(i);
    return -1;
}

// Retail RVA 0xeacb0 (mfc140u): first non-NULL button->GetDroppedDown()
// (vtable +0x398).
// Symbol: ?GetDroppedDown@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetDroppedDown(buttons[i])) return p;
    }
    return nullptr;
}

// Retail RVA 0xeb480 (mfc140u): button->GetElementsByID(uiCmdID, arElements)
// (vtable +0x3e0) for every button.
// Symbol: ?GetElementsByID@CMFCRibbonButtonsGroup@@MEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonButtonsGroup__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, unsigned int uiCmdID, RibbonElementArray& arElements) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallGetElementsByID(buttons[i], uiCmdID, arElements);
    }
}

// Retail RVA 0xeb8f0 (mfc140u): first non-NULL button->GetFirstTabStop()
// (vtable +0x420).
// Symbol: ?GetFirstTabStop@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallTabStop(buttons[i], true)) return p;
    }
    return nullptr;
}

// Retail RVA 0xeb800 (mfc140u): first non-NULL button->GetFocused()
// (vtable +0x3a8).
// Symbol: ?GetFocused@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetFocused(buttons[i])) return p;
    }
    return nullptr;
}

// Retail RVA 0xead20 (mfc140u): first non-NULL button->GetHighlighted()
// (vtable +0x3a0).
// Symbol: ?GetHighlighted@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetHighlighted(buttons[i])) return p;
    }
    return nullptr;
}

// Symbol: ?GetImageSize@CMFCRibbonButtonsGroup@@QEBA?BVCSize@@XZ
extern "C" long long* MS_ABI impl__GetImageSize_CMFCRibbonButtonsGroup__QEBA_BVCSize__XZ(const void* pThis,long long* pResult) {
    // Retail 0xeb7e0.
    using namespace openmfc::ribbon;
    *pResult=!IsCompactElement(pThis)&&Field<void*>(pThis,0x1b0)?Field<long long>(pThis,0x210):0;
    return pResult;
}
// Retail RVA 0xeb400 (mfc140u): button->GetItemIDsList(lstItems) (vtable
// +0x478) for every button.
// Symbol: ?GetItemIDsList@CMFCRibbonButtonsGroup@@MEBAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonButtonsGroup__MEBAXAEAV__CList_II___Z(
    const CMFCRibbonButtonsGroup* pThis, CList<unsigned int, unsigned int>& lstItems) {
    for(auto* item:Buttons(pThis)) rs::CallGetItemIDsList(item,lstItems);
}

// Retail RVA 0xeb960 (mfc140u): walks the buttons from the last one down and
// returns the first non-NULL button->GetLastTabStop() (vtable +0x428).
// Symbol: ?GetLastTabStop@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto buttons = Buttons(pThis);
    for (int i = static_cast<int>(buttons.size()) - 1; i >= 0; --i) {
        if (CMFCRibbonBaseElement* p = rs::CallTabStop(buttons[static_cast<size_t>(i)], false)) return p;
    }
    return nullptr;
}

// Retail RVA 0xeac40 (mfc140u): first non-NULL button->GetPressed() (vtable
// +0x390).
// Symbol: ?GetPressed@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetPressed(buttons[i])) return p;
    }
    return nullptr;
}

// Symbol: ?GetRegularSize@CMFCRibbonButtonsGroup@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" long long* MS_ABI impl__GetRegularSize_CMFCRibbonButtonsGroup__UEAA_AVCSize__PEAVCDC___Z(void* pThis,long long* pResult,void* pDC) {
    // Retail 0xea3f0.
    using namespace openmfc::ribbon;
    auto* group=static_cast<CMFCRibbonButtonsGroup*>(pThis);CSize size(0,0);
    for(auto* item:Buttons(group)) {
        ElementMode(item,TRUE);ElementCalcText(item,static_cast<CDC*>(pDC));CSize measured=ElementSize(item,static_cast<CDC*>(pDC));
        size.cx+=measured.cx;size.cy=std::max(size.cy,measured.cy);
    }
    void* bar=IsCompactElement(pThis)?State(pThis).pRibbonBar:Field<void*>(pThis,0xd8);
    if(bar&&rs::IsKindOf(bar,"CMFCRibbonStatusBar")) size.cx+=2;
    std::memcpy(pResult,&size,sizeof(size));return pResult;
}
// Retail RVA 0xeb870 (mfc140u): button->GetVisibleElements(arElements)
// (vtable +0x3f0) for every button.
// Symbol: ?GetVisibleElements@CMFCRibbonButtonsGroup@@MEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, RibbonElementArray& arElements) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallGetVisibleElements(buttons[i], arElements);
    }
}

// Retail RVA 0xea9d0 (mfc140u): the first button whose m_rect (+0xc8)
// contains the point (USER32 PtInRect), else NULL.  CPoint arrives as one
// 8-byte register.
// Symbol: ?HitTest@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonButtonsGroup* pThis, long long point) {
    POINT pt;
    memcpy(&pt, &point, sizeof(pt));
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        const RECT rc = GroupChildRect(buttons[i]);
        if (::PtInRect(&rc, pt)) return buttons[i];
    }
    return nullptr;
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonButtonsGroup@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(CMFCRibbonButtonsGroup* pThis,CDC* pDC) {
    // Retail 0xea580.
    using namespace openmfc::ribbon;
    auto buttons=Buttons(pThis);auto& bounds=ElementBounds(pThis);
    auto* bar=IsCompactElement(pThis)?State(pThis).pRibbonBar:Field<CMFCRibbonBar*>(pThis,0xd8);
    BOOL status=bar&&rs::IsKindOf(bar,"CMFCRibbonStatusBar");
    BOOL qat=!IsCompactElement(pThis)&&Call<BOOL>(pThis,0x4b0);
    BOOL top=qat&&(!Field<BOOL>(bar,0x434)||!Field<BOOL>(bar,0x468));
    int inset=top?2:(status?1:0),vertical=qat||status?1:0;
    int x=bounds.left+(qat?2:0),height=bounds.bottom-bounds.top-vertical-inset,right=bounds.right;
    int overflow=qat&&!buttons.empty()?int(buttons.size())-1:-1;
    if(overflow>=0) right-=ElementSize(buttons[overflow],pDC).cx;
    BOOL hidden=FALSE,first=TRUE;
    for(int i=0;i<int(buttons.size());++i) {
      auto* e=buttons[i];ElementBool(e,0x158)=TRUE;
      auto* childBar=IsCompactElement(e)?State(e).pRibbonBar:Field<CMFCRibbonBar*>(e,0xd8);
      if(childBar&&!Call<BOOL>(childBar,0x698,pThis)) ElementBool(e,0x158)=FALSE;
      auto after=[&]() {if(IsCompactElement(e)) impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(e,pDC);else Call<void>(e,0x258,pDC);};
      if(::IsRectEmpty(&bounds)) {::SetRectEmpty(&ElementBounds(e));after();continue;}
      rs::CallSetParentCategory(e,IsCompactElement(pThis)?State(pThis).pParent:Field<CMFCRibbonCategory*>(pThis,0xe0));
      CSize size=ElementSize(e,pDC);int y=bounds.top+(i==overflow?0:inset),h=height-(i==overflow?1:0);
      ElementBounds(e)={x,y,x+size.cx,y+h};
      if((ElementBounds(e).right>right||(hidden&&ElementTest(e,0x240)))&&i!=overflow) {::SetRectEmpty(&ElementBounds(e));hidden=TRUE;} else x+=size.cx;
      after();int location=first?(i==int(buttons.size())-1?1:2):(i==int(buttons.size())-1?3:4);
      if(IsCompactElement(e)) State(e).location=location;else Field<int>(e,0x100)=location;
      first=FALSE;
    }
}

// Symbol: ?OnDraw@CMFCRibbonButtonsGroup@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(CMFCRibbonButtonsGroup* pThis,CDC* pDC) {
    // Retail 0xea240.
    using namespace openmfc::ribbon;
    auto& bounds=ElementBounds(pThis);if(::IsRectEmpty(&bounds)) return;
    auto* manager=CMFCVisualManager::GetInstance();COLORREF color=CLR_INVALID,old=CLR_INVALID;
    CRect rect(bounds.left,bounds.top,bounds.right,bounds.bottom);
    if(IsCompactElement(manager)) color=manager->OnDrawRibbonButtonsGroup(pDC,pThis,rect);
    else color=Call<COLORREF>(manager,0x4d8,pDC,pThis,rect);
    if(color!=CLR_INVALID) old=pDC->SetTextColor(color);
    for(auto* e:Buttons(pThis)) {
      if(::IsRectEmpty(&ElementBounds(e))) continue;
      CString text=IsCompactElement(e)?e->GetText():Field<CString>(e,0xa0);
      CSize image;
      if(IsCompactElement(e)) image=e->GetImageSize(CMFCRibbonBaseElement::RibbonImageSmall);
      else Call<CSize*>(e,0x238,&image,1);
      if(image.cx||image.cy) {if(IsCompactElement(e)) e->SetText(L"");else Field<CString>(e,0xa0).Empty();}
      if(!IsCompactElement(e)) Call<void>(e,0x308,pDC);
      else if(rs::IsKindOf(e,"CMFCRibbonButtonsGroup")) impl__OnDraw_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(static_cast<CMFCRibbonButtonsGroup*>(e),pDC);
      else if(rs::IsKindOf(e,"CMFCRibbonButton")) impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(static_cast<CMFCRibbonButton*>(e),pDC);
      if(IsCompactElement(e)) e->SetText(text);else Field<CString>(e,0xa0)=text;
    }
    if(old!=CLR_INVALID) pDC->SetTextColor(old);
}

// Symbol: ?OnDrawImage@CMFCRibbonButtonsGroup@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__OnDrawImage_CMFCRibbonButtonsGroup__UEAAXPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__H_Z(CMFCRibbonButtonsGroup* pThis,CDC* pDC,const RECT* rectImage,CMFCRibbonBaseElement* pButton,int nImageIndex) {
    // Retail 0xeb000.
    using namespace openmfc::ribbon;
    if(IsCompactElement(pThis)) return;
    BOOL disabled=ElementTest(pButton,0x1c8);size_t offset=0x1a8;
    if(disabled&&Field<int>(pThis,0x4e0)) offset=0x4d8;
    else if(ElementTest(pButton,0x1b0)&&Field<int>(pThis,0x348)) offset=0x340;
    auto& images=Field<CMFCToolBarImages>(pThis,offset);if(images.GetCount()<=0) return;
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!Field<int>(data,0)) impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
    Field<COLORREF>(&images,0xd8)=Field<COLORREF>(data,0x28);
    tagAFXDrawState state{};images.PrepareDrawImage(state,CSize(0,0),FALSE);
    Field<COLORREF>(&images,0xd8)=Field<COLORREF>(data,0x28);
    images.Draw(pDC,rectImage->left+1,rectImage->top,nImageIndex,FALSE,FALSE,ElementTest(pButton,0x1c8)&&!Field<int>(pThis,0x4e0),FALSE,FALSE,255);
    images.EndDrawImage(state);
}

// Retail RVA 0xeb760 (mfc140u) calls OnRTLChanged(bIsRTL) (vtable +0x3f8) on
// every button.
// Symbol: ?OnRTLChanged@CMFCRibbonButtonsGroup@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(
    CMFCRibbonButtonsGroup* pThis, int bIsRTL) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnRTLChanged(buttons[i], bIsRTL);
    }
}

// Retail RVA 0xea950 (mfc140u) calls OnShow(bShow) (vtable +0x260) on every
// button.
// Symbol: ?OnShow@CMFCRibbonButtonsGroup@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(
    CMFCRibbonButtonsGroup* pThis, int bShow) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnShow(buttons[i], bShow);
    }
}

// Retail RVA 0xea500 (mfc140u) calls OnUpdateCmdUI(pCmdUI, pTarget,
// bDisableIfNoHndler) (vtable +0x460) on every button.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnUpdateCmdUI(buttons[i], pCmdUI, pTarget, bDisableIfNoHndler);
    }
}

// Retail RVA 0xea1c0 (mfc140u) deletes every non-NULL button through its
// scalar deleting destructor (vtable +0x8, flag 1) and SetSize(0)s the array.
void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup* pThis) {
    std::vector<CMFCRibbonBaseElement*> buttons;
    Buttons(pThis).swap(buttons);
    for (CMFCRibbonBaseElement* pButton : buttons) {
        if (pButton != nullptr) delete static_cast<CObject*>(pButton);
    }
}
// Symbol: ?RemoveAll@CMFCRibbonButtonsGroup@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(CMFCRibbonButtonsGroup* pThis) {
    OpenMfcRibbonGroupRemoveAll(pThis);
}

// Retail RVA 0xead90 (mfc140u): for each button, if its m_nID (+0x118) equals
// uiCmdID then pElem->CopyFrom(*button) (vtable +0x2e0), the slot is replaced
// by pElem, the old button is deleted (vtable +0x8, flag 1) and TRUE is
// returned; otherwise button->ReplaceByID(uiCmdID, pElem) (vtable +0x470) is
// tried and a TRUE result returned.  FALSE when nothing matched.
// Symbol: ?ReplaceByID@CMFCRibbonButtonsGroup@@MEAAHIPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__ReplaceByID_CMFCRibbonButtonsGroup__MEAAHIPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, unsigned int uiCmdID, CMFCRibbonBaseElement* pElem) {
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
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

// Symbol: ?SetImages@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCToolBarImages@@00@Z
extern "C" void MS_ABI impl__SetImages_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCToolBarImages__00_Z(CMFCRibbonButtonsGroup* pThis,CMFCToolBarImages* pImages,CMFCToolBarImages* pHotImages,CMFCToolBarImages* pDisabledImages) {
    // Retail 0xeae70.
    using namespace openmfc::ribbon;
    if(IsCompactElement(pThis)) return;
    if(pImages) pImages->CopyTo(Field<CMFCToolBarImages>(pThis,0x1a8));
    if(pHotImages) pHotImages->CopyTo(Field<CMFCToolBarImages>(pThis,0x340));
    if(pDisabledImages) pDisabledImages->CopyTo(Field<CMFCToolBarImages>(pThis,0x4d8));
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!Field<int>(data,0)) impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
    double scale=Field<int>(data,0x2c0)?Field<double>(data,0x2b8):1.0;
    CSize size=Field<CSize>(pThis,0x210);
    if(scale!=1.0&&size.cx==16&&size.cy==16) for(size_t offset:{size_t(0x1a8),size_t(0x340),size_t(0x4d8)}) {
        auto& images=Field<CMFCToolBarImages>(pThis,offset);Field<COLORREF>(&images,0xd8)=Field<COLORREF>(data,0x28);
        impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(&images,scale);
    }
}

// Retail RVA 0xeb330 (mfc140u): m_pOriginal (+0xe8) = the last link of the
// pOriginal->m_pOriginal chain (pOriginal itself when it has none); then, when
// pOriginal IsKindOf CMFCRibbonButtonsGroup and both groups hold the same number
// of buttons, button[i]->SetOriginal(original->button[i]) (vtable +0x2f0).
// Symbol: ?SetOriginal@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetOriginal_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pOriginal) {
    CMFCRibbonBaseElement* pRoot = pOriginal;
    if (pRoot != nullptr) {
        while (pRoot->GetOriginal()!=nullptr) pRoot=pRoot->GetOriginal();
    }
    if(rs::IsOwnObject(pThis)) State(pThis).pOriginal=pRoot;else openmfc::ribbon::Field<CMFCRibbonBaseElement*>(pThis,0xe8)=pRoot;
    if (pOriginal == nullptr || !rs::IsKindOf(pOriginal, "CMFCRibbonButtonsGroup")) return;
    auto mine = Buttons(pThis);
    auto theirs = Buttons(pOriginal);
    if (mine.size() != theirs.size()) return;
    for (size_t i = 0; i < mine.size(); ++i) {
        rs::CallSetOriginal(mine[i], theirs[i]);
    }
}

// Retail RVA 0xeb660 (mfc140u): m_pParent (+0xe0) = pCategory, then
// button->SetParentCategory(pCategory) (vtable +0x2d8) for every button.
// Symbol: ?SetParentCategory@CMFCRibbonButtonsGroup@@UEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonButtonsGroup__UEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCategory* pCategory) {
    if(rs::IsOwnObject(pThis)) State(pThis).pParent=pCategory;else openmfc::ribbon::Field<CMFCRibbonCategory*>(pThis,0xe0)=pCategory;
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallSetParentCategory(buttons[i], pCategory);
    }
}

// Retail RVA 0xeb2b0 (mfc140u): m_pParentMenu (+0xf8) = pMenuBar, then
// button->SetParentMenu(pMenuBar) (vtable +0x2e8) for every button.
// Symbol: ?SetParentMenu@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" void MS_ABI impl__SetParentMenu_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonPanelMenuBar___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonPanelMenuBar* pMenuBar) {
    if(rs::IsOwnObject(pThis)) State(pThis).pParentMenu=pMenuBar;else openmfc::ribbon::Field<CMFCRibbonPanelMenuBar*>(pThis,0xf8)=pMenuBar;
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallSetParentMenu(buttons[i], pMenuBar);
    }
}

// Retail RVA 0xeb5e0 (mfc140u): m_pRibbonBar (+0xd8) = pRibbonBar, then
// button->SetParentRibbonBar(pRibbonBar) (vtable +0x278) for every button.
// Symbol: ?SetParentRibbonBar@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBar___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBar* pRibbonBar) {
    if(rs::IsOwnObject(pThis)) State(pThis).pRibbonBar=pRibbonBar;else openmfc::ribbon::Field<CMFCRibbonBar*>(pThis,0xd8)=pRibbonBar;
    auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallSetParentRibbonBar(buttons[i], pRibbonBar);
    }
}
