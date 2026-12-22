#pragma once
// Access to the state of ribbon elements, and dispatch to their functions.
// The members are declared in openmfc/afxmfc.h at the offsets of the public
// headers, so this works for library objects and for application classes.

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

using ElementState = CMFCRibbonElementState;

inline std::recursive_mutex& Mutex() {
    static std::recursive_mutex m;
    return m;
}

inline ElementState& State(const CMFCRibbonBaseElement* element) {
    return *const_cast<CMFCRibbonBaseElement*>(element);
}
inline const ElementState* Find(const CMFCRibbonBaseElement* element) { return element; }

// Callers that hold an element behind an opaque pointer or in the storage of a
// ribbon bar name it here. The element is always the first part of the object.
inline CMFCRibbonBaseElement* Element(const void* object) {
    return static_cast<CMFCRibbonBaseElement*>(const_cast<void*>(object));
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

// A point as the exported functions receive it: both coordinates in one register.
inline long long PackPoint(CPoint point) {
    long long packed;
    static_assert(sizeof point == sizeof packed);
    std::memcpy(&packed, &point, sizeof packed);
    return packed;
}

inline RECT Rect(const CMFCRibbonBaseElement* element) {
    const auto* state = Find(element);
    return state ? state->rect : RECT{};
}

// The elements inside a button (its menu) or a button group.
class ItemList {
public:
    explicit ItemList(CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements) : m_elements(&elements) {}
    CMFCRibbonBaseElement** begin() const { return m_elements->GetData(); }
    CMFCRibbonBaseElement** end() const { return begin() + size(); }
    size_t size() const { return static_cast<size_t>(m_elements->GetSize()); }
    bool empty() const { return m_elements->GetSize() == 0; }
    CMFCRibbonBaseElement*& operator[](size_t index) const { return begin()[index]; }
    CMFCRibbonBaseElement* front() const { return begin()[0]; }
    CMFCRibbonBaseElement* back() const { return end()[-1]; }
    void push_back(CMFCRibbonBaseElement* element) const { m_elements->Add(element); }
    CMFCRibbonBaseElement** insert(CMFCRibbonBaseElement** position, CMFCRibbonBaseElement* element) const {
        const auto index = position - begin();
        m_elements->InsertAt(index, element);
        return begin() + index;
    }
    CMFCRibbonBaseElement** erase(CMFCRibbonBaseElement** position) const {
        const auto index = position - begin();
        m_elements->RemoveAt(index);
        return begin() + index;
    }
    void reserve(size_t) const {}
    void clear() const { m_elements->RemoveAll(); }
    std::vector<CMFCRibbonBaseElement*> release() const {
        std::vector<CMFCRibbonBaseElement*> elements(begin(), end());
        clear();
        return elements;
    }

private:
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>* m_elements;
};

inline ItemList Items(const CMFCRibbonBaseElement* element) {
    auto* owner = const_cast<CMFCRibbonBaseElement*>(element);
    if (IsKindOf(owner, "CMFCRibbonButtonsGroup")) return ItemList(static_cast<CMFCRibbonButtonsGroup*>(owner)->m_arButtons);
    if (IsKindOf(owner, "CMFCRibbonButton")) return ItemList(static_cast<CMFCRibbonButton*>(owner)->m_arSubItems);
    static CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> none;
    return ItemList(none);
}

// The panel and button group use the same measurement and layout rules.
std::unique_ptr<CMFCRibbonBaseElement> CloneElement(CMFCRibbonBaseElement* source);
CSize MeasureElement(CMFCRibbonBaseElement* element, CDC* dc);
void PlaceElement(CMFCRibbonBaseElement* element, CDC* dc, RECT bounds);
void DrawElement(CMFCRibbonBaseElement* element, CDC* dc);
// What the library's own functions do. The exported bodies of the virtual
// functions use these, because the functions above call those virtuals.
CSize MeasureContent(CMFCRibbonBaseElement* element, CDC* dc);
void DrawContent(CMFCRibbonBaseElement* element, CDC* dc);
CSize MeasureKeys(CMFCRibbonBaseElement* element, CDC* dc, BOOL menu);
CRect KeyTipRect(CMFCRibbonBaseElement* element, CDC* dc, BOOL menu);
void LayoutTabs(CMFCRibbonBar& bar, CDC& dc, const RECT& client);
CMFCRibbonTab* HitTab(CMFCRibbonBar& bar, CPoint point);
void DrawTabs(CMFCRibbonBar& bar, CDC& dc);


// True for objects whose virtual functions this DLL supplied, false for classes
// that an application derived.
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

inline BOOL ElementFlag(const CMFCRibbonBaseElement* pElement, unsigned slot, BOOL ElementState::*member) {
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

// Short names for the virtual calls that the ribbon code makes on its elements.
using IDList = CList<unsigned int, unsigned int>;
inline CMFCRibbonBaseElement* CallFind(CMFCRibbonBaseElement* e, const CMFCRibbonBaseElement* p) { return e->Find(p); }
inline CMFCRibbonBaseElement* CallFindByID(CMFCRibbonBaseElement* e, unsigned int id) { return e->FindByID(id); }
inline CMFCRibbonBaseElement* CallFindByData(CMFCRibbonBaseElement* e, unsigned long long data) { return e->FindByData(data); }
inline CMFCRibbonBaseElement* CallFindByOriginal(CMFCRibbonBaseElement* e, CMFCRibbonBaseElement* original) { return e->FindByOriginal(original); }
inline void CallGetElementsByID(CMFCRibbonBaseElement* e, unsigned int id, RibbonElementArray& out) { e->GetElementsByID(id, out); }
inline void CallGetItemIDsList(CMFCRibbonBaseElement* e, IDList& out) { e->GetItemIDsList(out); }
inline void CallGetVisibleElements(CMFCRibbonBaseElement* e, RibbonElementArray& out) { e->GetVisibleElements(out); }
inline CMFCRibbonBaseElement* CallGetPressed(CMFCRibbonBaseElement* e) { return e->GetPressed(); }
inline CMFCRibbonBaseElement* CallGetDroppedDown(CMFCRibbonBaseElement* e) { return e->GetDroppedDown(); }
inline CMFCRibbonBaseElement* CallGetHighlighted(CMFCRibbonBaseElement* e) { return e->GetHighlighted(); }
inline CMFCRibbonBaseElement* CallGetFocused(CMFCRibbonBaseElement* e) { return e->GetFocused(); }
inline CMFCRibbonBaseElement* CallTabStop(CMFCRibbonBaseElement* e, bool first) { return first ? e->GetFirstTabStop() : e->GetLastTabStop(); }
inline void CallSetParentCategory(CMFCRibbonBaseElement* e, CMFCRibbonCategory* category) { e->SetParentCategory(category); }
inline void CallSetParentRibbonBar(CMFCRibbonBaseElement* e, CMFCRibbonBar* bar) { e->SetParentRibbonBar(bar); }
inline void CallSetParentMenu(CMFCRibbonBaseElement* e, CMFCRibbonPanelMenuBar* menu) { e->SetParentMenu(menu); }
inline void CallSetOriginal(CMFCRibbonBaseElement* e, CMFCRibbonBaseElement* original) { e->SetOriginal(original); }
inline void CallCopyFrom(CMFCRibbonBaseElement* e, const CMFCRibbonBaseElement& source) { e->CopyFrom(source); }
inline void CallClosePopupMenu(CMFCRibbonBaseElement* e) { e->ClosePopupMenu(); }
inline void CallRedraw(CMFCRibbonBaseElement* e) { e->Redraw(); }
inline void CallOnUpdateCmdUI(CMFCRibbonBaseElement* e, CMFCRibbonCmdUI* ui, CFrameWnd* frame, int disable) { e->OnUpdateCmdUI(ui, frame, disable); }
inline BOOL CallReplaceByID(CMFCRibbonBaseElement* e, unsigned int id, CMFCRibbonBaseElement* element) { return e->ReplaceByID(id, element); }
inline void CallOnShow(CMFCRibbonBaseElement* e, int show) { if (e) e->OnShow(show); }
inline void CallOnRTLChanged(CMFCRibbonBaseElement* e, int rtl) { if (e) e->OnRTLChanged(rtl); }
inline void CallCleanUpSizes(CMFCRibbonBaseElement* e) { e->CleanUpSizes(); }
inline int CallAddToListBox(CMFCRibbonBaseElement* e, CMFCRibbonCommandsListBox* list, int deep) { return e->AddToListBox(list, deep); }

}} // namespace openmfc::ribbon_side
