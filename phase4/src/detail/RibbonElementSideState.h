#pragma once
// Side-table model of the retail CMFCRibbonBaseElement / CMFCRibbonButton /
// CMFCRibbonButtonsGroup members that OpenMFC's compact declarations in
// include/openmfc/afxmfc.h do not carry.
//
// Why a side table and not the retail offsets: every constructor of these
// classes (featurepack/ribbon/Thunks.cpp) placement-constructs the compact
// OpenMFC object, so the retail members (afxbaseribbonelement.h: m_rect at
// +0xc8, m_pRibbonBar +0xd8, m_pParent +0xe0, m_pOriginal +0xe8, m_pParentGroup
// +0xf0, m_pParentMenu +0xf8, m_pPopupMenu +0x108, m_dwData +0x110, the BOOL
// flags +0x124..+0x17c; afxribbonbutton.h m_arSubItems; afxribbonbuttonsgroup.h
// m_arButtons at +0x180) are never initialised there, and objects created inside
// this DLL are not even retail-sized.  The retail field each entry stands for is
// named next to it; bodies that use this table cite the retail RVA they follow.
//
// Entries are created on first use and dropped by ~CMFCRibbonBaseElement.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "detail/RibbonState.h"

#include <algorithm>

#include <cstring>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

#ifndef MS_ABI
#  ifdef __GNUC__
#    define MS_ABI __attribute__((ms_abi))
#  else
#    define MS_ABI
#  endif
#endif

class CMFCRibbonPanelMenuBar;
class CMFCPopupMenu;

namespace openmfc { namespace ribbon_side {

struct GroupImages {
    CMFCToolBarImages normal, hot, disabled;
};

struct ElementState {
    CString keys, menuKeys;
    RECT rect = {0, 0, 0, 0};                      // m_rect              +0xc8
    CMFCRibbonBar* pRibbonBar = nullptr;           // m_pRibbonBar        +0xd8
    CMFCRibbonCategory* pParent = nullptr;         // m_pParent           +0xe0
    CMFCRibbonBaseElement* pOriginal = nullptr;    // m_pOriginal         +0xe8
    CMFCRibbonButtonsGroup* pParentGroup = nullptr;// m_pParentGroup      +0xf0
    CMFCRibbonPanelMenuBar* pParentMenu = nullptr; // m_pParentMenu       +0xf8
    int location = 0;                              // m_Location          +0x100
    CMFCPopupMenu* pPopupMenu = nullptr;           // m_pPopupMenu        +0x108
    DWORD_PTR dwData = 0;                          // m_dwData            +0x110
    BOOL bTextAlwaysOnRight = FALSE;               // +0x124
    BOOL bDontNotify = FALSE;                      // +0x128
    BOOL bCompactMode = FALSE;                     // +0x12c
    BOOL bIntermediateMode = FALSE;                // +0x130
    BOOL bFloatyMode = FALSE;                      // +0x134
    BOOL bQuickAccessMode = FALSE;                 // +0x138
    BOOL bIsHighlighted = FALSE;                   // +0x13c
    BOOL bIsFocused = FALSE;                       // +0x140
    BOOL bIsPressed = FALSE;                       // +0x144
    BOOL bIsDisabled = FALSE;                      // +0x148
    BOOL bIsChecked = FALSE;                       // +0x14c
    BOOL bIsRadio = FALSE;                         // +0x150
    BOOL bIsDroppedDown = FALSE;                   // +0x154
    BOOL bShowGroupBorder = FALSE;                 // +0x158
    BOOL bIsVisible = TRUE;                        // +0x15c (ctor stores 1)
    BOOL bIsDefaultMenuLook = FALSE;               // +0x160
    BOOL bIsAlwaysLarge = FALSE;                   // +0x164
    BOOL bDrawDefaultIcon = TRUE;                  // +0x168 (ctor stores 1)
    BOOL bIsOnPaletteTop = FALSE;                  // +0x16c
    BOOL bOnBeforeShowItemMenuIsSent = FALSE;      // +0x170
    BOOL bEnableUpdateTooltipInfo = TRUE;          // +0x174 (ctor stores 1)
    BOOL bEnableTooltipInfoShortcut = TRUE;        // +0x178 (ctor stores 1)
    BOOL bIsTabElement = FALSE;                    // +0x17c
    // CMFCRibbonButton::m_arSubItems (+0x248) or
    // CMFCRibbonButtonsGroup::m_arButtons (+0x180), depending on the class.
    std::vector<CMFCRibbonBaseElement*> items;
    std::unique_ptr<GroupImages> images;
    bool tabTruncated = false;
    int tabFullWidth = 0;
};

inline std::recursive_mutex& Mutex() {
    static std::recursive_mutex m;
    return m;
}

inline std::unordered_map<const void*, ElementState>& Table() {
    static std::unordered_map<const void*, ElementState> t;
    return t;
}

// unordered_map nodes are stable, so the reference stays valid until Drop().
inline ElementState& State(const void* pElement) {
    std::lock_guard<std::recursive_mutex> lock(Mutex());
    return Table()[pElement];
}

inline const ElementState* Find(const void* pElement) {
    std::lock_guard<std::recursive_mutex> lock(Mutex());
    auto it = Table().find(pElement);
    return it == Table().end() ? nullptr : &it->second;
}

inline void Drop(const void* pElement) {
    std::lock_guard<std::recursive_mutex> lock(Mutex());
    Table().erase(pElement);
}

// OpenMFC has two CRuntimeClass descriptors per ribbon class (see the comment
// above RuntimeClassDerivesFrom in featurepack/ribbon/CMFCRibbonPanel.cpp), so
// retail's descriptor-pointer IsKindOf is answered by a class-name walk.
inline bool ClassDerivesFrom(const CRuntimeClass* pClass, const char* szName) {
    while (pClass != nullptr) {
        if (pClass->m_lpszClassName != nullptr &&
            std::strcmp(pClass->m_lpszClassName, szName) == 0) {
            return true;
        }
        pClass = pClass->m_pfnGetBaseClass ? pClass->m_pfnGetBaseClass() : nullptr;
    }
    return false;
}

inline bool IsKindOf(const void* pObject, const char* szName) {
    if (pObject == nullptr) return false;
    if (*reinterpret_cast<const void* const*>(pObject) == nullptr) return false;
    return ClassDerivesFrom(static_cast<const CObject*>(pObject)->GetRuntimeClass(), szName);
}

inline bool RectIsEmpty(const RECT& rc) {
    return rc.right <= rc.left || rc.bottom <= rc.top;
}

inline RECT Rect(const void* element) {
    const auto* state = Find(element);
    return state ? state->rect : RECT{};
}

// The panel and button group use the same measurement and layout rules.
std::unique_ptr<CMFCRibbonBaseElement> CloneElement(CMFCRibbonBaseElement* source);
CSize MeasureElement(CMFCRibbonBaseElement* element, CDC* dc);
void PlaceElement(CMFCRibbonBaseElement* element, CDC* dc, RECT bounds);
void DrawElement(CMFCRibbonBaseElement* element, CDC* dc);
CSize MeasureKeys(CMFCRibbonBaseElement* element, CDC* dc, BOOL menu);
CRect KeyTipRect(CMFCRibbonBaseElement* element, CDC* dc, BOOL menu);
void LayoutTabs(CMFCRibbonBar& bar, CDC& dc, const RECT& client);
CMFCRibbonTab* HitTab(CMFCRibbonBar& bar, CPoint point);
void DrawTabs(CMFCRibbonBar& bar, CDC& dc);


// ---------------------------------------------------------------------------
// Virtual dispatch.  Retail calls the element virtuals through the object's own
// vftable.  An object a CLIENT built (class compiled against the real MFC
// headers) has a retail-shaped vftable, so the retail slot is used; an object
// this DLL built carries OpenMFC's compact vftable, where those slots do not
// exist, so the retail BASE behaviour is applied to the side state instead (a
// DEVIATION: an OpenMFC-side override is not reached).  The vptr's home image
// tells the two apart (same test as core/frame/CFrameImpl.cpp IsOwnObject).
// ---------------------------------------------------------------------------
}} // namespace openmfc::ribbon_side
extern "C" IMAGE_DOS_HEADER __ImageBase;
namespace openmfc { namespace ribbon_side {

inline bool IsOwnObject(const void* pObject) {
    const void* vptr = *reinterpret_cast<const void* const*>(pObject);
    if (vptr == nullptr) return true;  // see IsKindOf
    const unsigned char* base = reinterpret_cast<const unsigned char*>(&__ImageBase);
    const IMAGE_NT_HEADERS* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
        base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const unsigned char* p = static_cast<const unsigned char*>(vptr);
    return p >= base && p < base + nt->OptionalHeader.SizeOfImage;
}

template <typename Fn>
Fn VSlot(const void* pObject, unsigned nByteOffset) {
    void* const* vtbl = *reinterpret_cast<void* const* const*>(pObject);
    return reinterpret_cast<Fn>(vtbl[nByteOffset / sizeof(void*)]);
}

// Retail CMFCRibbonBaseElement vftable (mfc140u RVA 0x2dc5c0) slots used by
// the bodies; inline bodies quoted where the slot holds no export.
enum ElementSlot : unsigned {
    kSlotIsHighlighted = 0x1b0,   // 0xdee0  mov 0x13c(%rcx),%eax
    kSlotIsFocused = 0x1b8,       // 0xdef0  mov 0x140(%rcx),%eax
    kSlotIsPressed = 0x1c0,       // 0xdf00  mov 0x144(%rcx),%eax
    kSlotIsDisabled = 0x1c8,      // 0xdf10  mov 0x148(%rcx),%eax
    kSlotIsChecked = 0x1d0,       // 0xdf20  mov 0x14c(%rcx),%eax
    kSlotIsDroppedDown = 0x1d8,   // 0xdf30  mov 0x154(%rcx),%eax
    kSlotSetParentRibbonBar = 0x278, // 0xe180 mov %rdx,0xd8(%rcx)
    kSlotGetNotifyID = 0x2a0,     // 0xe190  mov 0x118(%rcx),%eax
    kSlotSetParentCategory = 0x2d8,
    kSlotCopyFrom = 0x2e0,
    kSlotSetParentMenu = 0x2e8,
    kSlotSetOriginal = 0x2f0,
    kSlotAddToListBox = 0x2f8,
    kSlotClosePopupMenu = 0x340,
    kSlotFind = 0x348,
    kSlotFindByID = 0x350,
    kSlotFindByData = 0x358,
    kSlotFindByOriginal = 0x360,
    kSlotRedraw = 0x380,
    kSlotGetPressed = 0x390,
    kSlotGetDroppedDown = 0x398,
    kSlotGetHighlighted = 0x3a0,
    kSlotGetFocused = 0x3a8,
    kSlotGetElementsByID = 0x3e0,
    kSlotGetVisibleElements = 0x3f0,
};

using BoolGetterFn = BOOL (*)(const void*);

inline BOOL ElementFlag(const void* pElement, unsigned slot, BOOL ElementState::*member) {
    if (!IsOwnObject(pElement)) return VSlot<BoolGetterFn>(pElement, slot)(pElement);
    const ElementState* st = Find(pElement);
    return st ? st->*member : ElementState().*member;
}

// CMFCRibbonCategory::m_pParentRibbonBar (+0x760) for OpenMFC's compact
// category: the bar whose ribbon_state category list holds it.
inline CMFCRibbonBar* CategoryParentBar(const CMFCRibbonCategory* pCategory) {
    if (pCategory == nullptr) return nullptr;
    std::lock_guard<std::mutex> lock(openmfc::ribbon_state::RibbonMutex());
    for (auto& entry : openmfc::ribbon_state::RibbonBarStates()) {
        const auto& cats = entry.second.categories;
        if (std::find(cats.begin(), cats.end(), pCategory) != cats.end()) {
            return const_cast<CMFCRibbonBar*>(entry.first);
        }
    }
    return nullptr;
}


// Which exported OpenMFC implementation a DLL-built element's virtual reaches.
enum class OwnKind { Base, Button, Group };
inline OwnKind KindOf(const void* pElement) {
    if (IsKindOf(pElement, "CMFCRibbonButtonsGroup")) return OwnKind::Group;
    if (IsKindOf(pElement, "CMFCRibbonButton")) return OwnKind::Button;
    return OwnKind::Base;
}

}} // namespace openmfc::ribbon_side

// Exported implementations the dispatchers below reach (definitions in
// featurepack/ribbon/CMFCRibbonBaseElement.cpp, CMFCRibbonButton.cpp and
// CMFCRibbonButtonsGroup.cpp).
using RibbonElementArray = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>;
class CMFCRibbonCmdUI;
class CMFCRibbonKeyTip;
class CMFCRibbonCommandsListBox;
using RibbonKeyTipArray = CArray<CMFCRibbonKeyTip*, CMFCRibbonKeyTip*>;

extern "C" {
CMFCRibbonBaseElement* MS_ABI impl__Find_CMFCRibbonBaseElement__UEAAPEAV1_PEBV1__Z(CMFCRibbonBaseElement*, const CMFCRibbonBaseElement*);
CMFCRibbonBaseElement* MS_ABI impl__Find_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEBV2__Z(CMFCRibbonButtonsGroup*, const CMFCRibbonBaseElement*);
CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBaseElement__UEAAPEAV1_I_Z(CMFCRibbonBaseElement*, unsigned int);
CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement__I_Z(CMFCRibbonButton*, unsigned int);
CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__I_Z(CMFCRibbonButtonsGroup*, unsigned int);
CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonBaseElement__UEAAPEAV1__K_Z(CMFCRibbonBaseElement*, unsigned long long);
CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement___K_Z(CMFCRibbonButton*, unsigned long long);
CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement___K_Z(CMFCRibbonButtonsGroup*, unsigned long long);
CMFCRibbonBaseElement* MS_ABI impl__FindByOriginal_CMFCRibbonBaseElement__UEAAPEAV1_PEAV1__Z(CMFCRibbonBaseElement*, CMFCRibbonBaseElement*);
CMFCRibbonBaseElement* MS_ABI impl__FindByOriginal_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEAV2__Z(CMFCRibbonButtonsGroup*, CMFCRibbonBaseElement*);
void MS_ABI impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonBaseElement*, unsigned int, RibbonElementArray&);
void MS_ABI impl__GetElementsByID_CMFCRibbonButton__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonButton*, unsigned int, RibbonElementArray&);
void MS_ABI impl__GetElementsByID_CMFCRibbonButtonsGroup__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonButtonsGroup*, unsigned int, RibbonElementArray&);
void MS_ABI impl__GetItemIDsList_CMFCRibbonBaseElement__MEBAXAEAV__CList_II___Z(const CMFCRibbonBaseElement*, CList<unsigned int, unsigned int>&);
void MS_ABI impl__GetItemIDsList_CMFCRibbonButtonsGroup__MEBAXAEAV__CList_II___Z(const CMFCRibbonButtonsGroup*, CList<unsigned int, unsigned int>&);
void MS_ABI impl__GetVisibleElements_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonBaseElement*, RibbonElementArray&);
void MS_ABI impl__GetVisibleElements_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonButtonsGroup*, RibbonElementArray&);
CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonBaseElement__UEAAPEAV1_XZ(CMFCRibbonBaseElement*);
CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonButtonsGroup*);
CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(CMFCRibbonBaseElement*);
CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonButtonsGroup*);
CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonBaseElement__UEAAPEAV1_XZ(CMFCRibbonBaseElement*);
CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonButtonsGroup*);
CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonBaseElement__UEAAPEAV1_XZ(CMFCRibbonBaseElement*);
CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonButtonsGroup*);
CMFCRibbonBaseElement* MS_ABI impl__GetFirstTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonButtonsGroup*);
CMFCRibbonBaseElement* MS_ABI impl__GetLastTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonButtonsGroup*);
void MS_ABI impl__SetParentCategory_CMFCRibbonBaseElement__UEAAXPEAVCMFCRibbonCategory___Z(CMFCRibbonBaseElement*, CMFCRibbonCategory*);
void MS_ABI impl__SetParentCategory_CMFCRibbonButton__UEAAXPEAVCMFCRibbonCategory___Z(CMFCRibbonButton*, CMFCRibbonCategory*);
void MS_ABI impl__SetParentCategory_CMFCRibbonButtonsGroup__UEAAXPEAVCMFCRibbonCategory___Z(CMFCRibbonButtonsGroup*, CMFCRibbonCategory*);
void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBar___Z(CMFCRibbonButton*, CMFCRibbonBar*);
void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBar___Z(CMFCRibbonButtonsGroup*, CMFCRibbonBar*);
void MS_ABI impl__SetParentMenu_CMFCRibbonBaseElement__UEAAXPEAVCMFCRibbonPanelMenuBar___Z(CMFCRibbonBaseElement*, CMFCRibbonPanelMenuBar*);
void MS_ABI impl__SetParentMenu_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonPanelMenuBar___Z(CMFCRibbonButtonsGroup*, CMFCRibbonPanelMenuBar*);
void MS_ABI impl__SetOriginal_CMFCRibbonBaseElement__UEAAXPEAV1__Z(CMFCRibbonBaseElement*, CMFCRibbonBaseElement*);
void MS_ABI impl__SetOriginal_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBaseElement___Z(CMFCRibbonButton*, CMFCRibbonBaseElement*);
void MS_ABI impl__SetOriginal_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBaseElement___Z(CMFCRibbonButtonsGroup*, CMFCRibbonBaseElement*);
void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(CMFCRibbonBaseElement*, const CMFCRibbonBaseElement&);
void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(CMFCRibbonButton*, const CMFCRibbonBaseElement&);
void MS_ABI impl__CopyFrom_CMFCRibbonButtonsGroup__MEAAXAEBVCMFCRibbonBaseElement___Z(CMFCRibbonButtonsGroup*, const CMFCRibbonBaseElement&);
void MS_ABI impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
void MS_ABI impl__ClosePopupMenu_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton*);
void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(CMFCRibbonBaseElement*, CMFCRibbonCmdUI*, CFrameWnd*, int);
void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(CMFCRibbonButtonsGroup*, CMFCRibbonCmdUI*, CFrameWnd*, int);
int MS_ABI impl__ReplaceByID_CMFCRibbonButtonsGroup__MEAAHIPEAVCMFCRibbonBaseElement___Z(CMFCRibbonButtonsGroup*, unsigned int, CMFCRibbonBaseElement*);
void MS_ABI impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(CMFCRibbonButtonsGroup*, int);
void MS_ABI impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(CMFCRibbonButtonsGroup*, int);
void MS_ABI impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(void*, int);
void MS_ABI impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(void*, int);
void MS_ABI impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(CMFCRibbonGallery*, int);
void MS_ABI impl__CleanUpSizes_CMFCRibbonButtonsGroup__MEAAXXZ(CMFCRibbonButtonsGroup*);
int MS_ABI impl__AddToListBox_CMFCRibbonBaseElement__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(CMFCRibbonBaseElement*, CMFCRibbonCommandsListBox*, int);
int MS_ABI impl__AddToListBox_CMFCRibbonButton__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(CMFCRibbonButton*, CMFCRibbonCommandsListBox*, int);
int MS_ABI impl__AddToListBox_CMFCRibbonButtonsGroup__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(CMFCRibbonButtonsGroup*, CMFCRibbonCommandsListBox*, int);
}

namespace openmfc { namespace ribbon_side {

#define OPENMFC_RS_GROUP(p) reinterpret_cast<CMFCRibbonButtonsGroup*>(p)
#define OPENMFC_RS_BUTTON(p) reinterpret_cast<CMFCRibbonButton*>(p)

// Each Call* helper performs the retail virtual call on `e` (vftable slot
// named after it) with the dispatch rule described above.
inline CMFCRibbonBaseElement* CallFind(CMFCRibbonBaseElement* e, const CMFCRibbonBaseElement* p) {
    if (!IsOwnObject(e)) return VSlot<CMFCRibbonBaseElement* (*)(void*, const void*)>(e, kSlotFind)(e, p);
    if (KindOf(e) == OwnKind::Group) return impl__Find_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEBV2__Z(OPENMFC_RS_GROUP(e), p);
    return impl__Find_CMFCRibbonBaseElement__UEAAPEAV1_PEBV1__Z(e, p);
}
inline CMFCRibbonBaseElement* CallFindByID(CMFCRibbonBaseElement* e, unsigned int id) {
    if (!IsOwnObject(e)) return VSlot<CMFCRibbonBaseElement* (*)(void*, unsigned int)>(e, kSlotFindByID)(e, id);
    switch (KindOf(e)) {
    case OwnKind::Group: return impl__FindByID_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__I_Z(OPENMFC_RS_GROUP(e), id);
    case OwnKind::Button: return impl__FindByID_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement__I_Z(OPENMFC_RS_BUTTON(e), id);
    default: return impl__FindByID_CMFCRibbonBaseElement__UEAAPEAV1_I_Z(e, id);
    }
}
inline CMFCRibbonBaseElement* CallFindByData(CMFCRibbonBaseElement* e, unsigned long long d) {
    if (!IsOwnObject(e)) return VSlot<CMFCRibbonBaseElement* (*)(void*, unsigned long long)>(e, kSlotFindByData)(e, d);
    switch (KindOf(e)) {
    case OwnKind::Group: return impl__FindByData_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement___K_Z(OPENMFC_RS_GROUP(e), d);
    case OwnKind::Button: return impl__FindByData_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement___K_Z(OPENMFC_RS_BUTTON(e), d);
    default: return impl__FindByData_CMFCRibbonBaseElement__UEAAPEAV1__K_Z(e, d);
    }
}
inline CMFCRibbonBaseElement* CallFindByOriginal(CMFCRibbonBaseElement* e, CMFCRibbonBaseElement* o) {
    if (!IsOwnObject(e)) return VSlot<CMFCRibbonBaseElement* (*)(void*, void*)>(e, kSlotFindByOriginal)(e, o);
    if (KindOf(e) == OwnKind::Group) return impl__FindByOriginal_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__PEAV2__Z(OPENMFC_RS_GROUP(e), o);
    return impl__FindByOriginal_CMFCRibbonBaseElement__UEAAPEAV1_PEAV1__Z(e, o);
}
inline void CallGetElementsByID(CMFCRibbonBaseElement* e, unsigned int id, RibbonElementArray& ar) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, unsigned int, RibbonElementArray&)>(e, kSlotGetElementsByID)(e, id, ar); return; }
    switch (KindOf(e)) {
    case OwnKind::Group: impl__GetElementsByID_CMFCRibbonButtonsGroup__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(OPENMFC_RS_GROUP(e), id, ar); return;
    case OwnKind::Button: impl__GetElementsByID_CMFCRibbonButton__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(OPENMFC_RS_BUTTON(e), id, ar); return;
    default: impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(e, id, ar); return;
    }
}
inline void CallGetItemIDsList(CMFCRibbonBaseElement* e, CList<unsigned int, unsigned int>& lst) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, CList<unsigned int, unsigned int>&)>(e, 0x478)(e, lst); return; }
    if (KindOf(e) == OwnKind::Group) { impl__GetItemIDsList_CMFCRibbonButtonsGroup__MEBAXAEAV__CList_II___Z(OPENMFC_RS_GROUP(e), lst); return; }
    impl__GetItemIDsList_CMFCRibbonBaseElement__MEBAXAEAV__CList_II___Z(e, lst);
}
inline void CallGetVisibleElements(CMFCRibbonBaseElement* e, RibbonElementArray& ar) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, RibbonElementArray&)>(e, kSlotGetVisibleElements)(e, ar); return; }
    if (KindOf(e) == OwnKind::Group) { impl__GetVisibleElements_CMFCRibbonButtonsGroup__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(OPENMFC_RS_GROUP(e), ar); return; }
    impl__GetVisibleElements_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(e, ar);
}
#define OPENMFC_RS_STATE_GETTER(Name, Slot) \
inline CMFCRibbonBaseElement* Call##Name(CMFCRibbonBaseElement* e) { \
    if (!IsOwnObject(e)) return VSlot<CMFCRibbonBaseElement* (*)(void*)>(e, Slot)(e); \
    if (KindOf(e) == OwnKind::Group) return impl__##Name##_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(OPENMFC_RS_GROUP(e)); \
    return impl__##Name##_CMFCRibbonBaseElement__UEAAPEAV1_XZ(e); \
}
OPENMFC_RS_STATE_GETTER(GetPressed, kSlotGetPressed)
OPENMFC_RS_STATE_GETTER(GetDroppedDown, kSlotGetDroppedDown)
OPENMFC_RS_STATE_GETTER(GetHighlighted, kSlotGetHighlighted)
OPENMFC_RS_STATE_GETTER(GetFocused, kSlotGetFocused)
#undef OPENMFC_RS_STATE_GETTER

// Base GetFirstTabStop / GetLastTabStop (slots +0x420 / +0x428) are the
// inline afxbaseribbonelement.h body at mfc140u 0xe250: IsTabStop() (+0x248,
// base 0x3a60 `mov $1,%eax`) && !m_rect.IsRectEmpty() ? this : NULL.
inline CMFCRibbonBaseElement* CallTabStop(CMFCRibbonBaseElement* e, bool bFirst) {
    if (!IsOwnObject(e)) return VSlot<CMFCRibbonBaseElement* (*)(void*)>(e, bFirst ? 0x420u : 0x428u)(e);
    if (KindOf(e) == OwnKind::Group) {
        return bFirst ? impl__GetFirstTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(OPENMFC_RS_GROUP(e))
                      : impl__GetLastTabStop_CMFCRibbonButtonsGroup__MEAAPEAVCMFCRibbonBaseElement__XZ(OPENMFC_RS_GROUP(e));
    }
    const ElementState* st = Find(e);
    if (!st || RectIsEmpty(st->rect) || !st->bIsVisible || st->bIsDisabled ||
        IsKindOf(e, "CMFCRibbonSeparator") || IsKindOf(e, "CMFCRibbonLabel")) return nullptr;
    return e;
}
inline void CallSetParentCategory(CMFCRibbonBaseElement* e, CMFCRibbonCategory* c) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, void*)>(e, kSlotSetParentCategory)(e, c); return; }
    switch (KindOf(e)) {
    case OwnKind::Group: impl__SetParentCategory_CMFCRibbonButtonsGroup__UEAAXPEAVCMFCRibbonCategory___Z(OPENMFC_RS_GROUP(e), c); return;
    case OwnKind::Button: impl__SetParentCategory_CMFCRibbonButton__UEAAXPEAVCMFCRibbonCategory___Z(OPENMFC_RS_BUTTON(e), c); return;
    default: impl__SetParentCategory_CMFCRibbonBaseElement__UEAAXPEAVCMFCRibbonCategory___Z(e, c); return;
    }
}
// Base SetParentRibbonBar is the inline body at mfc140u 0xe180
// (`mov %rdx,0xd8(%rcx)`).
inline void CallSetParentRibbonBar(CMFCRibbonBaseElement* e, CMFCRibbonBar* b) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, void*)>(e, kSlotSetParentRibbonBar)(e, b); return; }
    switch (KindOf(e)) {
    case OwnKind::Group: impl__SetParentRibbonBar_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBar___Z(OPENMFC_RS_GROUP(e), b); return;
    case OwnKind::Button: impl__SetParentRibbonBar_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBar___Z(OPENMFC_RS_BUTTON(e), b); return;
    default: e->CMFCRibbonBaseElement::SetParentRibbonBar(b); return;
    }
}
inline void CallSetParentMenu(CMFCRibbonBaseElement* e, CMFCRibbonPanelMenuBar* m) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, void*)>(e, kSlotSetParentMenu)(e, m); return; }
    if (KindOf(e) == OwnKind::Group) { impl__SetParentMenu_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonPanelMenuBar___Z(OPENMFC_RS_GROUP(e), m); return; }
    impl__SetParentMenu_CMFCRibbonBaseElement__UEAAXPEAVCMFCRibbonPanelMenuBar___Z(e, m);
}
inline void CallSetOriginal(CMFCRibbonBaseElement* e, CMFCRibbonBaseElement* o) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, void*)>(e, kSlotSetOriginal)(e, o); return; }
    switch (KindOf(e)) {
    case OwnKind::Group: impl__SetOriginal_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonBaseElement___Z(OPENMFC_RS_GROUP(e), o); return;
    case OwnKind::Button: impl__SetOriginal_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBaseElement___Z(OPENMFC_RS_BUTTON(e), o); return;
    default: impl__SetOriginal_CMFCRibbonBaseElement__UEAAXPEAV1__Z(e, o); return;
    }
}
inline void CallCopyFrom(CMFCRibbonBaseElement* e, const CMFCRibbonBaseElement& src) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, const void*)>(e, kSlotCopyFrom)(e, &src); return; }
    switch (KindOf(e)) {
    case OwnKind::Group: impl__CopyFrom_CMFCRibbonButtonsGroup__MEAAXAEBVCMFCRibbonBaseElement___Z(OPENMFC_RS_GROUP(e), src); return;
    case OwnKind::Button: impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(OPENMFC_RS_BUTTON(e), src); return;
    default: impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(e, src); return;
    }
}
inline void CallClosePopupMenu(CMFCRibbonBaseElement* e) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*)>(e, kSlotClosePopupMenu)(e); return; }
    if (KindOf(e) == OwnKind::Button) { impl__ClosePopupMenu_CMFCRibbonButton__UEAAXXZ(OPENMFC_RS_BUTTON(e)); return; }
    impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(e);
}
inline void CallRedraw(CMFCRibbonBaseElement* e) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*)>(e, kSlotRedraw)(e); return; }
    impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(e);
}
inline void CallOnUpdateCmdUI(CMFCRibbonBaseElement* e, CMFCRibbonCmdUI* ui, CFrameWnd* f, int b) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, void*, void*, int)>(e, 0x460)(e, ui, f, b); return; }
    if (KindOf(e) == OwnKind::Group) { impl__OnUpdateCmdUI_CMFCRibbonButtonsGroup__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(OPENMFC_RS_GROUP(e), ui, f, b); return; }
    impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(e, ui, f, b);
}
// Base ReplaceByID (slot +0x470) is mfc140u 0x71e0 `xor %eax,%eax`.
inline BOOL CallReplaceByID(CMFCRibbonBaseElement* e, unsigned int id, CMFCRibbonBaseElement* n) {
    if (!IsOwnObject(e)) return VSlot<BOOL (*)(void*, unsigned int, void*)>(e, 0x470)(e, id, n);
    if (KindOf(e) == OwnKind::Group) return impl__ReplaceByID_CMFCRibbonButtonsGroup__MEAAHIPEAVCMFCRibbonBaseElement___Z(OPENMFC_RS_GROUP(e), id, n);
    return FALSE;
}
// Base OnShow (+0x260), OnRTLChanged (+0x3f8) and CleanUpSizes (+0x318) are
// the empty `ret` at mfc140u 0x27d0.
inline void CallOnShow(CMFCRibbonBaseElement* e, int b) {
    if (!e) return;
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, int)>(e, 0x260)(e, b); return; }
    if (KindOf(e) == OwnKind::Group) impl__OnShow_CMFCRibbonButtonsGroup__MEAAXH_Z(OPENMFC_RS_GROUP(e), b);
    else if (IsKindOf(e, "CMFCRibbonEdit")) impl__OnShow_CMFCRibbonEdit__UEAAXH_Z(e, b);
}
inline void CallOnRTLChanged(CMFCRibbonBaseElement* e, int b) {
    if (!e) return;
    if (!IsOwnObject(e)) { VSlot<void (*)(void*, int)>(e, 0x3f8)(e, b); return; }
    if (KindOf(e) == OwnKind::Group) impl__OnRTLChanged_CMFCRibbonButtonsGroup__MEAAXH_Z(OPENMFC_RS_GROUP(e), b);
    else if (IsKindOf(e, "CMFCRibbonEdit")) impl__OnRTLChanged_CMFCRibbonEdit__UEAAXH_Z(e, b);
    else if (IsKindOf(e, "CMFCRibbonGallery"))
        impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(static_cast<CMFCRibbonGallery*>(e), b);
}
inline void CallCleanUpSizes(CMFCRibbonBaseElement* e) {
    if (!IsOwnObject(e)) { VSlot<void (*)(void*)>(e, 0x318)(e); return; }
    if (KindOf(e) == OwnKind::Group) impl__CleanUpSizes_CMFCRibbonButtonsGroup__MEAAXXZ(OPENMFC_RS_GROUP(e));
    else if (KindOf(e) == OwnKind::Button) OPENMFC_RS_BUTTON(e)->CleanUpSizes();
}
inline int CallAddToListBox(CMFCRibbonBaseElement* e, CMFCRibbonCommandsListBox* lb, int bDeep) {
    if (!IsOwnObject(e)) return VSlot<int (*)(void*, void*, int)>(e, kSlotAddToListBox)(e, lb, bDeep);
    switch (KindOf(e)) {
    case OwnKind::Group: return impl__AddToListBox_CMFCRibbonButtonsGroup__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(OPENMFC_RS_GROUP(e), lb, bDeep);
    case OwnKind::Button: return impl__AddToListBox_CMFCRibbonButton__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(OPENMFC_RS_BUTTON(e), lb, bDeep);
    default: return impl__AddToListBox_CMFCRibbonBaseElement__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(e, lb, bDeep);
    }
}
#undef OPENMFC_RS_GROUP
#undef OPENMFC_RS_BUTTON

}} // namespace openmfc::ribbon_side
