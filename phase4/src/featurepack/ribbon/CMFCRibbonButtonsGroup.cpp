// CMFCRibbonButtonsGroup — OpenMFC implementation.
// Sources: mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include "detail/RibbonElementSideState.h"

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
std::vector<CMFCRibbonBaseElement*>& Buttons(const void* pThis) {
    return State(pThis).items;
}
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
    auto* group = new (pThis) CMFCRibbonButtonsGroup();
    impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(group, pButton);
    return pThis;
}

// Retail RVA 0xea100 (mfc140u): pButton->SetParentCategory(m_pParent) through
// vtable +0x2d8, pButton->m_pParentGroup (+0xf0) = this, m_arButtons.Add.
// Symbol: ?AddButton@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pButton) {
    rs::CallSetParentCategory(pButton, State(pThis).pParent);
    State(pButton).pParentGroup = pThis;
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
// STUB: key tips are not modeled -- the base element AddToKeyList that every
// DLL-built button reaches is itself a stub (CMFCRibbonKeyTip has no OpenMFC
// layout), so only client-built buttons could take part.
// Symbol: ?AddToKeyList@CMFCRibbonButtonsGroup@@MEAAXAEAV?$CArray@PEAVCMFCRibbonKeyTip@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, RibbonKeyTipArray& arElems) {
    for (CMFCRibbonBaseElement* pButton : Buttons(pThis)) {
        if (!rs::IsOwnObject(pButton)) {
            rs::VSlot<void (*)(void*, RibbonKeyTipArray&)>(pButton, 0x3d0)(pButton, arElems);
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
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        nIndex = rs::CallAddToListBox(buttons[i], pWndListBox, bDeep);
    }
    return nIndex;
}

// Retail RVA 0xeb570 (mfc140u) calls CleanUpSizes (vtable +0x318) on every
// button.
// Symbol: ?CleanUpSizes@CMFCRibbonButtonsGroup@@MEAAXXZ
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonButtonsGroup__MEAAXXZ(CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallCleanUpSizes(buttons[i]);
    }
}

// Retail RVA 0xeb1a0 (mfc140u): CMFCRibbonBaseElement::CopyFrom(src)
// (0x10350), RemoveAll (0xea1c0), then for every source button
// pNew = src->GetRuntimeClass()->CreateObject() (0x234d60),
// pNew->CopyFrom(*srcButton) (vtable +0x2e0) and m_arButtons.Add(pNew) -- not
// AddButton, so the copies get no parent group.  Finally retail copies the
// three embedded image lists with CMFCToolBarImages::CopyTo (0x16f2f0); the
// group image lists are not modeled (SetImages below is a stub), so that last
// step has nothing to copy here.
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
}

// Retail RVA 0xeaa40 (mfc140u): first non-NULL button->Find(pElement)
// (vtable +0x348).
// Symbol: ?Find@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@PEBV2@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__Find_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEBV2__Z(
    CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement* pElement) {
    auto& buttons = Buttons(pThis);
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
    auto& buttons = Buttons(pThis);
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
    auto& buttons = Buttons(pThis);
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
    auto& buttons = Buttons(pThis);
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
    if (pButton == nullptr) return -1;
    const rs::ElementState* st = rs::Find(pThis);
    if (st == nullptr) return -1;
    for (size_t i = 0; i < st->items.size(); ++i) {
        if (st->items[i] == pButton) return static_cast<int>(i);
    }
    return -1;
}

// Retail RVA 0xeacb0 (mfc140u): first non-NULL button->GetDroppedDown()
// (vtable +0x398).
// Symbol: ?GetDroppedDown@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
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
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallGetElementsByID(buttons[i], uiCmdID, arElements);
    }
}

// Retail RVA 0xeb8f0 (mfc140u): first non-NULL button->GetFirstTabStop()
// (vtable +0x420).
// Symbol: ?GetFirstTabStop@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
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
    auto& buttons = Buttons(pThis);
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
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetHighlighted(buttons[i])) return p;
    }
    return nullptr;
}

// Symbol: ?GetImageSize@CMFCRibbonButtonsGroup@@QEBA?BVCSize@@XZ
// Retail RVA 0xeb7e0 (mfc140u) writes its CSize through the hidden result pointer
// and returns that pointer. Preserve the ABI with a zero-size stub; the required
// image fields at +0x1b0/+0x210 are not modeled here.
extern "C" long long* MS_ABI impl__GetImageSize_CMFCRibbonButtonsGroup__QEBA_BVCSize__XZ(
    const void* /*pThis*/, long long* pResult) {
    *pResult = 0;
    return pResult;
}
// Retail RVA 0xeb400 (mfc140u): button->GetItemIDsList(lstItems) (vtable
// +0x478) for every button.
// Symbol: ?GetItemIDsList@CMFCRibbonButtonsGroup@@MEBAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonButtonsGroup__MEBAXAEAV__CList_II___Z(
    const CMFCRibbonButtonsGroup* pThis, CList<unsigned int, unsigned int>& lstItems) {
    const rs::ElementState* st = rs::Find(pThis);
    if (st == nullptr) return;
    for (size_t i = 0; i < st->items.size(); ++i) {
        rs::CallGetItemIDsList(st->items[i], lstItems);
    }
}

// Retail RVA 0xeb960 (mfc140u): walks the buttons from the last one down and
// returns the first non-NULL button->GetLastTabStop() (vtable +0x428).
// Symbol: ?GetLastTabStop@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    auto& buttons = Buttons(pThis);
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
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetPressed(buttons[i])) return p;
    }
    return nullptr;
}

// Symbol: ?GetRegularSize@CMFCRibbonButtonsGroup@@UEAA?AVCSize@@PEAVCDC@@@Z
// Retail RVA 0xea3f0 (mfc140u) receives a hidden CSize result pointer in RDX,
// the CDC pointer in R8, and returns the result pointer. Preserve that ABI with
// a zero-size stub; the required button and image storage is not modeled here.
extern "C" long long* MS_ABI impl__GetRegularSize_CMFCRibbonButtonsGroup__UEAA_AVCSize__PEAVCDC___Z(
    void* /*pThis*/, long long* pResult, void* /*pDC*/) {
    *pResult = 0;
    return pResult;
}
// Retail RVA 0xeb870 (mfc140u): button->GetVisibleElements(arElements)
// (vtable +0x3f0) for every button.
// Symbol: ?GetVisibleElements@CMFCRibbonButtonsGroup@@MEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, RibbonElementArray& arElements) {
    auto& buttons = Buttons(pThis);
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
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        const RECT rc = State(buttons[i]).rect;
        if (::PtInRect(&rc, pt)) return buttons[i];
    }
    return nullptr;
}

// Retail RVA 0xea580 (mfc140u) lays the buttons out inside m_rect: it asks the
// parent bar (IsKindOf CMFCRibbonQuickAccessToolBar's bar, +0x434/+0x468), the
// group's IsQuickAccessToolBar (+0x4b0), each button's GetSize (+0x1f8),
// IsDrawTooltipImage/ibid (+0x240), the bar's IsQATItemVisible (+0x698) and
// then calls each button's SetParentCategory, OnAfterChangeRect (+0x258) and
// sets m_Location (+0x100).
// STUB: the per-button sizing virtual GetSize (+0x1f8) and OnAfterChangeRect
// (+0x258) have no exported OpenMFC implementation a DLL-built button can be
// dispatched to, so the layout cannot be computed.
// Symbol: ?OnAfterChangeRect@CMFCRibbonButtonsGroup@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup* /*pThis*/, CDC* /*pDC*/) {}

// Retail RVA 0xea240 (mfc140u): returns for an empty m_rect; otherwise draws
// the group frame through CMFCVisualManager slot +0x4d8
// (OnDrawRibbonButtonsGroup), sets the returned text colour, and for every
// button with a non-empty rect clears its text when GetImageSize (+0x238) is
// non-zero, calls its OnDraw (+0x308) and restores the text.
// STUB: needs the button OnDraw/GetImageSize virtuals of DLL-built buttons
// and the visual-manager group painter, none of which is dispatchable here.
// Symbol: ?OnDraw@CMFCRibbonButtonsGroup@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup* /*pThis*/, CDC* /*pDC*/) {}

// Retail RVA 0xeb000 (mfc140u) picks the disabled (+0x4d8), hot (+0x340) or
// normal (+0x1a8) image list from the button's IsDisabled/IsHighlighted state,
// and draws image nImageIndex through CMFCToolBarImages::PrepareDrawImage /
// Draw / EndDrawImage (0x16c060 / 0x16c6d0 / 0x16c270).
// STUB: CMFCToolBarImages' draw pipeline (PrepareDrawImage/Draw/EndDrawImage)
// is not available as OpenMFC exports with retail semantics.
// Symbol: ?OnDrawImage@CMFCRibbonButtonsGroup@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__OnDrawImage_CMFCRibbonButtonsGroup__UEAAXPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButtonsGroup* /*pThis*/, CDC* /*pDC*/, const RECT* /*rectImage*/,
    CMFCRibbonBaseElement* /*pButton*/, int /*nImageIndex*/) {}

// Retail RVA 0xeb760 (mfc140u) calls OnRTLChanged(bIsRTL) (vtable +0x3f8) on
// every button.
// Symbol: ?OnRTLChanged@CMFCRibbonButtonsGroup@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(
    CMFCRibbonButtonsGroup* pThis, int bIsRTL) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnRTLChanged(buttons[i], bIsRTL);
    }
}

// Retail RVA 0xea950 (mfc140u) calls OnShow(bShow) (vtable +0x260) on every
// button.
// Symbol: ?OnShow@CMFCRibbonButtonsGroup@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(
    CMFCRibbonButtonsGroup* pThis, int bShow) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnShow(buttons[i], bShow);
    }
}

// Retail RVA 0xea500 (mfc140u) calls OnUpdateCmdUI(pCmdUI, pTarget,
// bDisableIfNoHndler) (vtable +0x460) on every button.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnUpdateCmdUI(buttons[i], pCmdUI, pTarget, bDisableIfNoHndler);
    }
}

// Retail RVA 0xea1c0 (mfc140u) deletes every non-NULL button through its
// scalar deleting destructor (vtable +0x8, flag 1) and SetSize(0)s the array.
void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup* pThis) {
    std::vector<CMFCRibbonBaseElement*> buttons;
    buttons.swap(Buttons(pThis));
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
    auto& buttons = Buttons(pThis);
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

// Retail RVA 0xeae70 (mfc140u) copies each non-NULL argument into the
// matching embedded image list with CMFCToolBarImages::CopyTo (0x16f2f0); then,
// when the global ribbon image scale differs from 1.0 and the normal list's
// image size is 16x16, it SmoothResize (0x171a30)s all three lists to that scale.
// STUB: the global ribbon image-scale state (afxGlobalData at 0x3c1620 /
// 0x3c18d8 / 0x3c18e0) is not modeled, so the resize tail cannot be
// reproduced; and CMFCToolBarImages::CopyTo is itself a stub, so the copy
// would not transfer any image either.
// Symbol: ?SetImages@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCToolBarImages@@00@Z
extern "C" void MS_ABI impl__SetImages_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCToolBarImages__00_Z(
    CMFCRibbonButtonsGroup* /*pThis*/, CMFCToolBarImages* /*pImages*/,
    CMFCToolBarImages* /*pHotImages*/, CMFCToolBarImages* /*pDisabledImages*/) {}

// Retail RVA 0xeb330 (mfc140u): m_pOriginal (+0xe8) = the last link of the
// pOriginal->m_pOriginal chain (pOriginal itself when it has none); then, when
// pOriginal IsKindOf CMFCRibbonButtonsGroup and both groups hold the same number
// of buttons, button[i]->SetOriginal(original->button[i]) (vtable +0x2f0).
// Symbol: ?SetOriginal@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetOriginal_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBaseElement* pOriginal) {
    CMFCRibbonBaseElement* pRoot = pOriginal;
    if (pRoot != nullptr) {
        while (State(pRoot).pOriginal != nullptr) pRoot = State(pRoot).pOriginal;
    }
    State(pThis).pOriginal = pRoot;
    if (pOriginal == nullptr || !rs::IsKindOf(pOriginal, "CMFCRibbonButtonsGroup")) return;
    auto& mine = Buttons(pThis);
    auto& theirs = Buttons(pOriginal);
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
    State(pThis).pParent = pCategory;
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallSetParentCategory(buttons[i], pCategory);
    }
}

// Retail RVA 0xeb2b0 (mfc140u): m_pParentMenu (+0xf8) = pMenuBar, then
// button->SetParentMenu(pMenuBar) (vtable +0x2e8) for every button.
// Symbol: ?SetParentMenu@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" void MS_ABI impl__SetParentMenu_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonPanelMenuBar___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonPanelMenuBar* pMenuBar) {
    State(pThis).pParentMenu = pMenuBar;
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallSetParentMenu(buttons[i], pMenuBar);
    }
}

// Retail RVA 0xeb5e0 (mfc140u): m_pRibbonBar (+0xd8) = pRibbonBar, then
// button->SetParentRibbonBar(pRibbonBar) (vtable +0x278) for every button.
// Symbol: ?SetParentRibbonBar@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBar___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBar* pRibbonBar) {
    State(pThis).pRibbonBar = pRibbonBar;
    auto& buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallSetParentRibbonBar(buttons[i], pRibbonBar);
    }
}
