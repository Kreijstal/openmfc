// CMFCRibbonButtonsGroup — OpenMFC implementation.
// Sources: mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include "detail/RibbonGallery.h"
#include "detail/RibbonTextControls.h"
#include "detail/RibbonElementSideState.h"
#include "detail/CMFCToolBarImagesSupport.h"
#include "detail/CbarcoreSupport.h"
#include "detail/VirtualCall.h"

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
rs::ItemList Buttons(const void* pThis) {
    return rs::ItemList(static_cast<CMFCRibbonButtonsGroup*>(const_cast<void*>(pThis))->m_arButtons);
}
} // namespace

void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup* pThis);

CMFCRibbonButtonsGroup::CMFCRibbonButtonsGroup() {  }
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
    if (!pThis || !pButton || pButton == pThis) return;
    if (std::find(Buttons(pThis).begin(), Buttons(pThis).end(), pButton) != Buttons(pThis).end()) return;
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

extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(
    CMFCRibbonBaseElement*, RibbonKeyTipArray&);

// Symbol: ?AddToKeyList@CMFCRibbonButtonsGroup@@MEAAXAEAV?$CArray@PEAVCMFCRibbonKeyTip@@PEAV1@@@@Z
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, RibbonKeyTipArray& arElems)
{
    if (!pThis) return;
    for (auto* button : Buttons(pThis)) {
        if (!rs::IsOwnObject(button))
            rs::VSlot<void (*)(void*, RibbonKeyTipArray&)>(button, 0x3d0)(button, arElems);
        else if (rs::KindOf(button) == rs::OwnKind::Group)
            openmfc::detail::Virtual<122>(impl__AddToKeyList_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z)(
                static_cast<CMFCRibbonButtonsGroup*>(button), arElems);
        else
            openmfc::detail::Virtual<122>(impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z)(
                button, arElems);
    }
}

// Retail RVA 0xeb4f0 (mfc140u): nIndex = -1; for each button nIndex =
// button->AddToListBox(pWndListBox, bDeep) (vtable +0x2f8); returns the last
// result.
// Symbol: ?AddToListBox@CMFCRibbonButtonsGroup@@MEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonButtonsGroup__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCommandsListBox* pWndListBox, int bDeep) {
    int nIndex = -1;
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        nIndex = rs::CallAddToListBox(buttons[i], pWndListBox, bDeep);
    }
    return nIndex;
}

// Retail RVA 0xeb570 (mfc140u) calls CleanUpSizes (vtable +0x318) on every
// button.
// Symbol: ?CleanUpSizes@CMFCRibbonButtonsGroup@@MEAAXXZ
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonButtonsGroup__MEAAXXZ(CMFCRibbonButtonsGroup* pThis) {
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallCleanUpSizes(buttons[i]);
    }
}

extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonRecentFilesList__SAPEAVCObject__XZ();
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonMainPanelButton__SAPEAVCObject__XZ();

extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonColorButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonColorButton*, const CMFCRibbonColorButton*);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGalleryIcon__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonGalleryIcon*, const CMFCRibbonBaseElement*);

extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonSlider__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonSlider*, CSize*, CDC*);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonSlider__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonSlider*, const CMFCRibbonBaseElement&);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonSlider__MEAAXPEAVCDC___Z(CMFCRibbonSlider*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonSlider__UEAAXPEAVCDC___Z(CMFCRibbonSlider*, CDC*);

// Group clones own their child objects and image wells independently of the source.
namespace openmfc::ribbon_side {
std::unique_ptr<CMFCRibbonBaseElement> CloneElement(CMFCRibbonBaseElement* source) {
    if (!source) return {};
    auto* type = source->GetRuntimeClass();
    if (!type) return {};
    std::unique_ptr<CMFCRibbonBaseElement> copy;
    if (IsKindOf(source, "CMFCRibbonProgressBar")) {
        auto progress = std::make_unique<CMFCRibbonProgressBar>();
        progress->CopyFrom(*source);
        return progress;
    }
    if (IsKindOf(source, "CMFCRibbonSlider")) {
        auto slider = std::make_unique<CMFCRibbonSlider>();
        openmfc::detail::Virtual<92>(impl__CopyFrom_CMFCRibbonSlider__MEAAXAEBVCMFCRibbonBaseElement___Z)(slider.get(), *source);
        slider->m_nID = slider->GetID();
        return slider;
    }
    if (IsKindOf(source, "CMFCRibbonColorButton")) {
        auto color = std::make_unique<CMFCRibbonColorButton>();
        openmfc::detail::Virtual<92>(impl__CopyFrom_CMFCRibbonColorButton__MEAAXAEBVCMFCRibbonBaseElement___Z)(
            color.get(), static_cast<CMFCRibbonColorButton*>(source));
        return color;
    }
    if (IsKindOf(source, "CMFCRibbonGalleryIcon")) {
        auto icon = std::make_unique<CMFCRibbonGalleryIcon>();
        openmfc::detail::Virtual<92>(impl__CopyFrom_CMFCRibbonGalleryIcon__MEAAXAEBVCMFCRibbonBaseElement___Z)(icon.get(), source);
        return icon;
    }
    if (type == RUNTIME_CLASS(CMFCRibbonGallery)) {
        auto gallery = std::make_unique<CMFCRibbonGallery>();
        gallery->CopyGallery(*static_cast<CMFCRibbonGallery*>(source));
        return gallery;
    }
    if (type == RUNTIME_CLASS(CMFCRibbonButton)) {
        const auto* button = static_cast<CMFCRibbonButton*>(source);
        const auto large = button->GetIcon(TRUE);
        const auto smallIcon = button->GetIcon(FALSE);
        copy = std::make_unique<CMFCRibbonButton>(button->GetID(), button->GetText(),
            large ? ::CopyIcon(large) : nullptr, FALSE, smallIcon ? ::CopyIcon(smallIcon) : nullptr, TRUE);
    } else if (type == RUNTIME_CLASS(CMFCRibbonButtonsGroup)) {
        copy = std::make_unique<CMFCRibbonButtonsGroup>();
    } else if (type == RUNTIME_CLASS(CMFCRibbonBaseElement)) {
        copy = std::make_unique<CMFCRibbonBaseElement>();
    } else if (type == RUNTIME_CLASS(CMFCRibbonSeparator)) {
        copy = std::make_unique<CMFCRibbonSeparator>(static_cast<CMFCRibbonSeparator*>(source)->m_bIsHoriz);
    } else if (IsKindOf(source, "CMFCRibbonLinkCtrl")) {
        auto link = std::make_unique<CMFCRibbonLinkCtrl>();
        openmfc::detail::Virtual<92>(impl__CopyFrom_CMFCRibbonLinkCtrl__UEAAXAEBVCMFCRibbonBaseElement___Z)(link.get(), source);
        return link;
    } else if (type == RUNTIME_CLASS(CMFCRibbonLabel)) {
        copy = std::make_unique<CMFCRibbonLabel>();
    } else if (type == RUNTIME_CLASS(CMFCRibbonCheckBox)) {
        copy = std::make_unique<CMFCRibbonCheckBox>();
    } else if (IsKindOf(source, "CMFCRibbonMainPanelButton")) {
        copy.reset(static_cast<CMFCRibbonBaseElement*>(impl__CreateObject_CMFCRibbonMainPanelButton__SAPEAVCObject__XZ()));
    } else if (IsKindOf(source, "CMFCRibbonRecentFilesList")) {
        copy.reset(static_cast<CMFCRibbonBaseElement*>(impl__CreateObject_CMFCRibbonRecentFilesList__SAPEAVCObject__XZ()));
    } else if (type->m_pfnCreateObject) {
        copy.reset(static_cast<CMFCRibbonBaseElement*>(type->CreateObject()));
    }
    if (copy) CallCopyFrom(copy.get(), *source);
    return copy;
}
} // namespace openmfc::ribbon_side

// Symbol: ?CopyFrom@CMFCRibbonButtonsGroup@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButtonsGroup__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement& src)
{
    if (!pThis || pThis == &src) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    OpenMfcRibbonGroupRemoveAll(pThis);
    if (rs::KindOf(&src) != rs::OwnKind::Group) return;
    auto& source = const_cast<CMFCRibbonButtonsGroup&>(static_cast<const CMFCRibbonButtonsGroup&>(src));
    source.m_Images.CopyTo(pThis->m_Images);
    source.m_HotImages.CopyTo(pThis->m_HotImages);
    source.m_DisabledImages.CopyTo(pThis->m_DisabledImages);
    for (auto* item : Buttons(&source)) {
        auto copy = rs::CloneElement(item);
        if (!copy) continue;
        State(copy.get()).pParentGroup = pThis;
        pThis->m_arButtons.Add(copy.release());
    }
}

// Retail RVA 0xeaa40 (mfc140u): first non-NULL button->Find(pElement)
// (vtable +0x348).
// Symbol: ?Find@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@PEBV2@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__Find_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEBV2__Z(
    CMFCRibbonButtonsGroup* pThis, const CMFCRibbonBaseElement* pElement) {
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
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
    if (pThis == nullptr) return -1;
    for (INT_PTR i = 0; i < pThis->m_arButtons.GetCount(); ++i) {
        if (pThis->m_arButtons[i] == pButton) return static_cast<int>(i);
    }
    return -1;
}

// Retail RVA 0xeacb0 (mfc140u): first non-NULL button->GetDroppedDown()
// (vtable +0x398).
// Symbol: ?GetDroppedDown@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallGetElementsByID(buttons[i], uiCmdID, arElements);
    }
}

// Retail RVA 0xeb8f0 (mfc140u): first non-NULL button->GetFirstTabStop()
// (vtable +0x420).
// Symbol: ?GetFirstTabStop@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetHighlighted(buttons[i])) return p;
    }
    return nullptr;
}

// Symbol: ?GetImageSize@CMFCRibbonButtonsGroup@@QEBA?BVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetImageSize_CMFCRibbonButtonsGroup__QEBA_BVCSize__XZ(
    const CMFCRibbonButtonsGroup* pThis, CSize* pResult)
{
    if (!pResult) return nullptr;
    *pResult = pThis && pThis->m_Images.IsValid() ? pThis->m_Images.GetImageSize() : CSize();
    return pResult;
}
// Retail RVA 0xeb400 (mfc140u): button->GetItemIDsList(lstItems) (vtable
// +0x478) for every button.
// Symbol: ?GetItemIDsList@CMFCRibbonButtonsGroup@@MEBAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonButtonsGroup__MEBAXAEAV__CList_II___Z(
    const CMFCRibbonButtonsGroup* pThis, CList<unsigned int, unsigned int>& lstItems) {
    if (pThis == nullptr) return;
    for (auto* button : Buttons(pThis)) rs::CallGetItemIDsList(button, lstItems);
}

// Retail RVA 0xeb960 (mfc140u): walks the buttons from the last one down and
// returns the first non-NULL button->GetLastTabStop() (vtable +0x428).
// Symbol: ?GetLastTabStop@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonButtonsGroup* pThis) {
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (CMFCRibbonBaseElement* p = rs::CallGetPressed(buttons[i])) return p;
    }
    return nullptr;
}

// Symbol: ?GetRegularSize@CMFCRibbonButtonsGroup@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonButtonsGroup__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonButtonsGroup* pThis, CSize* pResult, CDC* pDC)
{
    if (!pResult) return nullptr;
    *pResult = CSize();
    if (!pThis) return pResult;
    for (auto* item : Buttons(pThis)) {
        const auto size = rs::MeasureElement(item, pDC);
        pResult->cx += size.cx;
        pResult->cy = std::max(pResult->cy, size.cy);
    }
    return pResult;
}
// Retail RVA 0xeb870 (mfc140u): button->GetVisibleElements(arElements)
// (vtable +0x3f0) for every button.
// Symbol: ?GetVisibleElements@CMFCRibbonButtonsGroup@@MEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButtonsGroup* pThis, RibbonElementArray& arElements) {
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        const RECT rc = State(buttons[i]).rect;
        if (!::PtInRect(&rc, pt)) continue;
        auto* button = buttons[i];
        if (rs::KindOf(button) == rs::OwnKind::Group)
            return openmfc::detail::Virtual<77>(impl__HitTest_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z)(
                static_cast<CMFCRibbonButtonsGroup*>(button), point);
        return button;
    }
    return nullptr;
}

// Each child gets the full group height. A control that cannot fit loses
// its rectangle, so a resize also removes it from hit testing and tab order.
// Symbol: ?OnAfterChangeRect@CMFCRibbonButtonsGroup@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup* pThis, CDC* pDC)
{
    if (!pThis) return;
    const RECT bounds = rs::Rect(pThis);
    LONG x = bounds.left;
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        auto* item = buttons[i];
        rs::CallSetParentCategory(item, State(pThis).pParent);
        const CSize size = rs::MeasureElement(item, pDC);
        RECT rect{};
        if (!rs::RectIsEmpty(bounds) && size.cx > 0 && size.cx <= bounds.right - x) {
            rect = {x, bounds.top, x + size.cx, bounds.bottom};
            x += size.cx;
        }
        State(item).location = buttons.size() == 1 ? 0 : (i == 0 ? 1 : (i + 1 == buttons.size() ? 3 : 2));
        rs::PlaceElement(item, pDC, rect);
    }
}

// Symbol: ?OnDraw@CMFCRibbonButtonsGroup@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup* pThis, CDC* pDC)
{
    const RECT bounds = rs::Rect(pThis);
    if (!pDC || !pDC->GetSafeHdc() || rs::RectIsEmpty(bounds)) return;
    auto& state = State(pThis);
    if (state.bShowGroupBorder)
        ::FrameRect(pDC->GetSafeHdc(), &bounds, ::GetSysColorBrush(COLOR_3DSHADOW));
    for (auto* button : Buttons(pThis)) rs::DrawElement(button, pDC);
}

// Symbol: ?OnDrawImage@CMFCRibbonButtonsGroup@@UEAAXPEAVCDC@@VCRect@@PEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__OnDrawImage_CMFCRibbonButtonsGroup__UEAAXPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButtonsGroup* pThis, CDC* pDC, const RECT* rectImage,
    CMFCRibbonBaseElement* pButton, int nImageIndex)
{
    if (!pThis || !pDC || !pDC->GetSafeHdc() || !rectImage || rs::RectIsEmpty(*rectImage)) return;
    if (nImageIndex < 0) return;
    const bool disabled = pButton && rs::ElementFlag(pButton, rs::kSlotIsDisabled, &rs::ElementState::bIsDisabled);
    const bool hot = pButton && rs::ElementFlag(pButton, rs::kSlotIsHighlighted, &rs::ElementState::bIsHighlighted);
    CMFCToolBarImages* source = &pThis->m_Images;
    if (disabled && nImageIndex < pThis->m_DisabledImages.GetCount()) source = &pThis->m_DisabledImages;
    else if (!disabled && hot && nImageIndex < pThis->m_HotImages.GetCount()) source = &pThis->m_HotImages;
    if (nImageIndex >= source->GetCount()) return;
    tagAFXDrawState draw{};
    if (!source->PrepareDrawImage(draw)) return;
    const auto size = source->GetImageSize();
    const int x = rectImage->left + (rectImage->right - rectImage->left - size.cx) / 2;
    const int y = rectImage->top + (rectImage->bottom - rectImage->top - size.cy) / 2;
    source->Draw(pDC, x, y, nImageIndex, FALSE, disabled && source == &pThis->m_Images);
    source->EndDrawImage(draw);
}

// Retail RVA 0xeb760 (mfc140u) calls OnRTLChanged(bIsRTL) (vtable +0x3f8) on
// every button.
// Symbol: ?OnRTLChanged@CMFCRibbonButtonsGroup@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(
    CMFCRibbonButtonsGroup* pThis, int bIsRTL) {
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnRTLChanged(buttons[i], bIsRTL);
    }
}

// Retail RVA 0xea950 (mfc140u) calls OnShow(bShow) (vtable +0x260) on every
// button.
// Symbol: ?OnShow@CMFCRibbonButtonsGroup@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(
    CMFCRibbonButtonsGroup* pThis, int bShow) {
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnShow(buttons[i], bShow);
    }
}

// Retail RVA 0xea500 (mfc140u) calls OnUpdateCmdUI(pCmdUI, pTarget,
// bDisableIfNoHndler) (vtable +0x460) on every button.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallOnUpdateCmdUI(buttons[i], pCmdUI, pTarget, bDisableIfNoHndler);
    }
}

// Retail RVA 0xea1c0 (mfc140u) deletes every non-NULL button through its
// scalar deleting destructor (vtable +0x8, flag 1) and SetSize(0)s the array.
void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup* pThis) {
    const auto buttons = Buttons(pThis).release();
    for (CMFCRibbonBaseElement* pButton : buttons) {
        if (pButton != nullptr) delete static_cast<CObject*>(pButton);
    }
}
// Symbol: ?RemoveAll@CMFCRibbonButtonsGroup@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(CMFCRibbonButtonsGroup* pThis) {
    OpenMfcRibbonGroupRemoveAll(pThis);
}

// Symbol: ?ReplaceByID@CMFCRibbonButtonsGroup@@MEAAHIPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__ReplaceByID_CMFCRibbonButtonsGroup__MEAAHIPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup* pThis, unsigned int uiCmdID, CMFCRibbonBaseElement* pElem) {
    if (!pThis || !pElem) return FALSE;
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        auto* item = buttons[i];
        if (item->GetID() != uiCmdID) {
            if (rs::CallReplaceByID(item, uiCmdID, pElem)) return TRUE;
            continue;
        }
        if (item == pElem) return TRUE;
        rs::CallCopyFrom(pElem, *item);
        rs::CallSetParentCategory(pElem, State(pThis).pParent);
        rs::CallSetParentRibbonBar(pElem, State(pThis).pRibbonBar);
        rs::CallSetParentMenu(pElem, State(pThis).pParentMenu);
        State(pElem).pParentGroup = pThis;
        buttons[i] = pElem;
        delete item;
        return TRUE;
    }
    return FALSE;
}

// Preserve the supplied cell size. OpenMFC has no global ribbon image scale.
// Symbol: ?SetImages@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCToolBarImages@@00@Z
extern "C" void MS_ABI impl__SetImages_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCToolBarImages__00_Z(
    CMFCRibbonButtonsGroup* pThis, CMFCToolBarImages* pImages,
    CMFCToolBarImages* pHotImages, CMFCToolBarImages* pDisabledImages)
{
    if (!pThis) return;
    if (pImages) pImages->CopyTo(pThis->m_Images);
    if (pHotImages) pHotImages->CopyTo(pThis->m_HotImages);
    if (pDisabledImages) pDisabledImages->CopyTo(pThis->m_DisabledImages);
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
        while (State(pRoot).pOriginal != nullptr) pRoot = State(pRoot).pOriginal;
    }
    State(pThis).pOriginal = pRoot;
    if (pOriginal == nullptr || !rs::IsKindOf(pOriginal, "CMFCRibbonButtonsGroup")) return;
    const auto mine = Buttons(pThis);
    const auto theirs = Buttons(pOriginal);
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
    pThis->CMFCRibbonBaseElement::SetParentCategory(pCategory);
    const auto buttons = Buttons(pThis);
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
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallSetParentMenu(buttons[i], pMenuBar);
    }
}

// Retail RVA 0xeb5e0 (mfc140u): m_pRibbonBar (+0xd8) = pRibbonBar, then
// button->SetParentRibbonBar(pRibbonBar) (vtable +0x278) for every button.
// Symbol: ?SetParentRibbonBar@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBar___Z(
    CMFCRibbonButtonsGroup* pThis, CMFCRibbonBar* pRibbonBar) {
    pThis->CMFCRibbonBaseElement::SetParentRibbonBar(pRibbonBar);
    const auto buttons = Buttons(pThis);
    for (size_t i = 0; i < buttons.size(); ++i) {
        rs::CallSetParentRibbonBar(buttons[i], pRibbonBar);
    }
}


namespace openmfc::ribbon_side {
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(
    CMFCRibbonButton*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonSeparator__MEAAXPEAVCDC___Z(CMFCRibbonSeparator*, CDC*);

extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonEdit*, CSize*, CDC*);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonEdit__UEAAXPEAVCDC___Z(void*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonEdit__UEAAXPEAVCDC___Z(CMFCRibbonEdit*, CDC*);

CSize MeasureElement(CMFCRibbonBaseElement* element, CDC* dc) {
    if (!element || !element->bIsVisible) return CSize(0, 0);
    if (!IsOwnObject(element) || KindOf(element) == OwnKind::Group) return element->GetRegularSize(dc);
    return MeasureContent(element, dc);
}

CSize MeasureContent(CMFCRibbonBaseElement* element, CDC* dc) {
    CSize size;
    if (!element || !element->bIsVisible) return size;
    if (KindOf(element) == OwnKind::Group) {
        openmfc::detail::Virtual<64>(impl__GetRegularSize_CMFCRibbonButtonsGroup__UEAA_AVCSize__PEAVCDC___Z)(
            static_cast<CMFCRibbonButtonsGroup*>(element), &size, dc);
        return size;
    }
    if (IsKindOf(element, "CMFCRibbonProgressBar"))
        return static_cast<CMFCRibbonProgressBar*>(element)->GetRegularSize(dc);
    if (IsKindOf(element, "CMFCRibbonSlider"))
        return *openmfc::detail::Virtual<64>(impl__GetRegularSize_CMFCRibbonSlider__UEAA_AVCSize__PEAVCDC___Z)(
            static_cast<CMFCRibbonSlider*>(element), &size, dc);
    if (IsKindOf(element, "CMFCRibbonLabel"))
        return *openmfc::detail::Virtual<66>(impl__GetIntermediateSize_CMFCRibbonLabel__MEAA_AVCSize__PEAVCDC___Z)(
            static_cast<CMFCRibbonLabel*>(element), &size, dc);
    if (IsKindOf(element, "CMFCRibbonCheckBox"))
        return *openmfc::detail::Virtual<66>(impl__GetIntermediateSize_CMFCRibbonCheckBox__UEAA_AVCSize__PEAVCDC___Z)(
            static_cast<CMFCRibbonCheckBox*>(element), &size, dc);
    if (IsKindOf(element, "CMFCRibbonLinkCtrl"))
        return *openmfc::detail::Virtual<64>(impl__GetRegularSize_CMFCRibbonLinkCtrl__UEAA_AVCSize__PEAVCDC___Z)(
            static_cast<CMFCRibbonLinkCtrl*>(element), &size, dc);
    if (IsKindOf(element, "CMFCRibbonGallery"))
        return static_cast<CMFCRibbonGallery*>(element)->Measure(dc, false);
    if (IsKindOf(element, "CMFCRibbonGalleryIcon")) {
        auto* owner = static_cast<CMFCRibbonGalleryIcon*>(element)->owner;
        if (!owner) return CSize(0, 0);
        const auto image = owner->IconSize();
        const int border = owner->smallIcons ? 0 : 8;
        return CSize(image.cx + border, image.cy + border);
    }
    if (IsKindOf(element, "CMFCRibbonSeparator")) return CSize(4, 4);
    if (IsKindOf(element, "CMFCRibbonComboBox"))
        return static_cast<CMFCRibbonComboBox*>(element)->GetIntermediateSize(dc);
    if (IsKindOf(element, "CMFCRibbonEdit"))
        return *openmfc::detail::Virtual<66>(impl__GetIntermediateSize_CMFCRibbonEdit__UEAA_AVCSize__PEAVCDC___Z)(
            static_cast<CMFCRibbonEdit*>(element), &size, dc);

    // Compact OpenMFC buttons can show a group strip, an icon, a category
    // image or a text label. Measure the same content DrawElement will use.
    const CSize text = KindOf(element) == OwnKind::Button
        ? static_cast<CMFCRibbonButton*>(element)->MeasureButtonText(dc)
        : MeasureRibbonText(element, dc);
    const CSize image = element->GetImageSize(CMFCRibbonBaseElement::RibbonImageSmall);
    const int arrow = KindOf(element) == OwnKind::Button && !Items(element).empty() ? 14 : 0;
    if (image.cx > 0 && State(element).pParentGroup)
        return CSize(image.cx + 6 + arrow, image.cy + 6);
    return CSize(std::max(22, text.cx + image.cx + 8 + arrow), std::max(text.cy, image.cy) + 6);
}

void PlaceElement(CMFCRibbonBaseElement* element, CDC* dc, RECT bounds) {
    auto& state = State(element);
    state.rect = bounds;
    if (RectIsEmpty(bounds)) {
        state.bIsFocused = state.bIsPressed = state.bIsHighlighted = FALSE;
    }
    if (!IsOwnObject(element) || KindOf(element) == OwnKind::Group) {
        element->OnAfterChangeRect(dc);
    } else if (IsKindOf(element, "CMFCRibbonProgressBar")) {
        static_cast<CMFCRibbonProgressBar*>(element)->rect = bounds;
    } else if (IsKindOf(element, "CMFCRibbonSlider")) {
        auto* slider = static_cast<CMFCRibbonSlider*>(element);
        slider->rect = bounds;
        openmfc::detail::Virtual<75>(impl__OnAfterChangeRect_CMFCRibbonSlider__MEAAXPEAVCDC___Z)(slider, dc);
    } else if (IsKindOf(element, "CMFCRibbonLabel")) {
        openmfc::detail::Virtual<75>(impl__OnAfterChangeRect_CMFCRibbonLabel__MEAAXPEAVCDC___Z)(static_cast<CMFCRibbonLabel*>(element), dc);
    } else if (IsKindOf(element, "CMFCRibbonComboBox")) {
        static_cast<CMFCRibbonComboBox*>(element)->SetRect(CRect(bounds));
    } else if (IsKindOf(element, "CMFCRibbonEdit")) {
        openmfc::detail::Virtual<75>(impl__OnAfterChangeRect_CMFCRibbonEdit__UEAAXPEAVCDC___Z)(element, dc);
    } else if (IsKindOf(element, "CMFCRibbonGallery")) {
        static_cast<CMFCRibbonGallery*>(element)->PositionIcons(dc);
    } else if (IsKindOf(element, "CMFCRibbonGalleryIcon")) {
        static_cast<CMFCRibbonGalleryIcon*>(element)->rect = bounds;
    } else if (KindOf(element) == OwnKind::Button) {
        openmfc::detail::Virtual<75>(impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z)(static_cast<CMFCRibbonButton*>(element), dc);
    }
}

extern "C" void MS_ABI impl__OnDrawBorder_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton*, CDC*);
extern "C" COLORREF MS_ABI impl__OnFillBackground_CMFCRibbonButton__UEAAKPEAVCDC___Z(CMFCRibbonButton*, CDC*);
extern "C" void MS_ABI impl__OnDrawBorder_CMFCRibbonMainPanelButton__MEAAXPEAVCDC___Z(CMFCRibbonButton*, CDC*);
extern "C" COLORREF MS_ABI impl__OnFillBackground_CMFCRibbonMainPanelButton__MEAAKPEAVCDC___Z(CMFCRibbonButton*, CDC*);

void DrawElement(CMFCRibbonBaseElement* element, CDC* dc) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    RECT rect = Rect(element);
    if (!hdc || RectIsEmpty(rect)) return;
    if (!IsOwnObject(element) || KindOf(element) == OwnKind::Group) element->OnDraw(dc);
    else DrawContent(element, dc);
}

void DrawContent(CMFCRibbonBaseElement* element, CDC* dc) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    RECT rect = Rect(element);
    if (!hdc || RectIsEmpty(rect)) return;
    if (KindOf(element) == OwnKind::Group) {
        openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonButtonsGroup__MEAAXPEAVCDC___Z)(static_cast<CMFCRibbonButtonsGroup*>(element), dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonProgressBar")) {
        static_cast<CMFCRibbonProgressBar*>(element)->OnDraw(dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonSlider")) {
        auto* slider = static_cast<CMFCRibbonSlider*>(element);
        auto& state = State(slider);
        slider->bIsHighlighted = state.bIsHighlighted;
        slider->bIsPressed = state.bIsPressed;
        slider->bIsDisabled = state.bIsDisabled;
        openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonSlider__UEAAXPEAVCDC___Z)(slider, dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonLabel")) {
        openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonLabel__MEAAXPEAVCDC___Z)(static_cast<CMFCRibbonLabel*>(element), dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonCheckBox")) {
        openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonCheckBox__UEAAXPEAVCDC___Z)(static_cast<CMFCRibbonCheckBox*>(element), dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonLinkCtrl")) {
        openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonLinkCtrl__UEAAXPEAVCDC___Z)(static_cast<CMFCRibbonLinkCtrl*>(element), dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonComboBox")) {
        static_cast<CMFCRibbonComboBox*>(element)->OnDraw(dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonEdit")) {
        openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonEdit__UEAAXPEAVCDC___Z)(static_cast<CMFCRibbonEdit*>(element), dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonGalleryIcon")) {
        static_cast<CMFCRibbonGalleryIcon*>(element)->Draw(dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonGallery") && !static_cast<CMFCRibbonGallery*>(element)->IsButtonLook()) {
        static_cast<CMFCRibbonGallery*>(element)->DrawPalette(dc);
        return;
    }
    if (IsKindOf(element, "CMFCRibbonSeparator")) {
        openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonSeparator__MEAAXPEAVCDC___Z)(static_cast<CMFCRibbonSeparator*>(element), dc);
        return;
    }
    const auto& state = State(element);
    COLORREF textColor = CLR_INVALID;
    if (KindOf(element) == OwnKind::Button) {
        auto* button = static_cast<CMFCRibbonButton*>(element);
        if (IsKindOf(element, "CMFCRibbonMainPanelButton")) {
            textColor = openmfc::detail::Virtual<158>(impl__OnFillBackground_CMFCRibbonMainPanelButton__MEAAKPEAVCDC___Z)(button, dc);
            openmfc::detail::Virtual<159>(impl__OnDrawBorder_CMFCRibbonMainPanelButton__MEAAXPEAVCDC___Z)(button, dc);
        } else {
            textColor = openmfc::detail::Virtual<158>(impl__OnFillBackground_CMFCRibbonButton__UEAAKPEAVCDC___Z)(button, dc);
            openmfc::detail::Virtual<159>(impl__OnDrawBorder_CMFCRibbonButton__UEAAXPEAVCDC___Z)(button, dc);
        }
    } else if (state.bIsHighlighted || state.bIsPressed || state.bIsChecked) {
        ::FillRect(hdc, &rect, ::GetSysColorBrush(COLOR_3DLIGHT));
        ::FrameRect(hdc, &rect, ::GetSysColorBrush(COLOR_3DSHADOW));
    }
    const CSize image = element->GetImageSize(CMFCRibbonBaseElement::RibbonImageSmall);
    if (!Items(element).empty() && KindOf(element) == OwnKind::Button) {
        RECT arrow{std::max(rect.left, rect.right - 14), rect.top, rect.right, rect.bottom};
        ::DrawFrameControl(hdc, &arrow, DFC_SCROLL, DFCS_SCROLLDOWN | DFCS_FLAT |
                          (state.bIsDisabled ? DFCS_INACTIVE : 0));
        rect.right = arrow.left;
    }
    const bool imageOnly = (state.pParentGroup || state.bQuickAccessMode) && image.cx > 0;
    if (image.cx > 0) {
        const int x = imageOnly ? (rect.left + rect.right - image.cx) / 2 : rect.left + 3;
        const int y = (rect.top + rect.bottom - image.cy) / 2;
        element->DrawImage(dc, CMFCRibbonBaseElement::RibbonImageSmall, CRect(x, y, x + image.cx, y + image.cy));
        if (imageOnly) return;
        rect.left = x + image.cx + 3;
    }
    const auto text = element->GetText();
    const int mode = ::SetBkMode(hdc, TRANSPARENT);
    if (textColor == CLR_INVALID) textColor = ::GetSysColor(state.bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT);
    const COLORREF color = ::SetTextColor(hdc, textColor);
    const UINT align = DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
    if (KindOf(element) == OwnKind::Button && static_cast<CMFCRibbonButton*>(element)->ShowsDescription() &&
        !element->Description().IsEmpty()) {
        auto top = rect;
        rect.left = top.left += 3;
        top.bottom = (rect.top + rect.bottom) / 2;
        rect.top = top.bottom;
        ::DrawTextW(hdc, text, text.GetLength(), &top, align);
        ::DrawTextW(hdc, element->Description(), -1, &rect, align | DT_NOPREFIX);
    } else {
        ::DrawTextW(hdc, text.GetString(), text.GetLength(), &rect, align | DT_CENTER);
    }
    ::SetTextColor(hdc, color);
    ::SetBkMode(hdc, mode);
}
} // namespace openmfc::ribbon_side
