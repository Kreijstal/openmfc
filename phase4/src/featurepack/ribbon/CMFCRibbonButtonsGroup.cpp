#include "detail/RibbonRetailVtables.h"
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
    auto* group = new (pThis) CMFCRibbonButtonsGroup();
    impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(group, pButton);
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
// Retail RVA 0xeb7e0 (mfc140u) writes its CSize through the hidden result pointer
// and returns that pointer. Preserve the ABI with a zero-size stub; the required
// image fields at +0x1b0/+0x210 are not modeled here.
extern "C" long long* MS_ABI impl__GetImageSize_CMFCRibbonButtonsGroup__QEBA_BVCSize__XZ(
    const void* /*pThis*/, long long* pResult) {
    *pResult = 0;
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
// Retail RVA 0xea3f0 (mfc140u) receives a hidden CSize result pointer in RDX,
// the CDC pointer in R8, and returns the result pointer. Preserve that ABI with
// a zero-size stub; the required button and image storage is not modeled here.
extern "C" long long* MS_ABI impl__GetRegularSize_CMFCRibbonButtonsGroup__UEAA_AVCSize__PEAVCDC___Z(
    void* /*pThis*/, long long* pResult, void* /*pDC*/) {
    *pResult = 0;
    return pResult;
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
