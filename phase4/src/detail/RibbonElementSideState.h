#pragma once
// Ribbon element state is stored in the public retail member declarations.
#include "openmfc/afxmfc.h"
#include <cstring>
#ifndef MS_ABI
#define MS_ABI
#endif
class CMFCRibbonCmdUI;
class CMFCRibbonCommandsListBox;
class CMFCRibbonKeyTip;
using RibbonElementArray = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>;
using RibbonKeyTipArray = CArray<CMFCRibbonKeyTip*, CMFCRibbonKeyTip*>;
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(CMFCRibbonBaseElement*, const CMFCRibbonBaseElement&);
extern "C" IMAGE_DOS_HEADER __ImageBase;
namespace openmfc { namespace ribbon_side {
template <typename Fn> Fn VSlot(const void* p, unsigned byteOffset) {
    return reinterpret_cast<Fn>((*reinterpret_cast<void* const* const*>(p))[byteOffset / sizeof(void*)]);
}
inline bool IsKindOf(const void* p, const char* name) {
    if (!p) return false;
    auto* c = static_cast<const CObject*>(p)->GetRuntimeClass();
    while (c) {
        if (c->m_lpszClassName && std::strcmp(c->m_lpszClassName, name) == 0) return true;
        c = c->m_pfnGetBaseClass ? c->m_pfnGetBaseClass() : nullptr;
    }
    return false;
}
// Element layouts are native after integration. Keep DLL-local detection for
// the existing window/visual-manager adapters that also use this helper.
inline bool IsOwnObject(const void* p) {
    if(!p) return false;
    auto* table=*static_cast<void* const* const*>(p);
    if(!table) return true;
    if(IsKindOf(p,"CMFCRibbonBaseElement")) return false;
    const auto* base=reinterpret_cast<const unsigned char*>(&__ImageBase);
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS*>(base+__ImageBase.e_lfanew);
    const auto* address=reinterpret_cast<const unsigned char*>(table);
    return address>=base&&address<base+nt->OptionalHeader.SizeOfImage;
}
inline bool RectIsEmpty(const RECT& r) { return r.right <= r.left || r.bottom <= r.top; }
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


using RibbonElementArray = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>;
inline CMFCRibbonBaseElement* CallFind(CMFCRibbonBaseElement* e, const CMFCRibbonBaseElement* p) { return VSlot<CMFCRibbonBaseElement* (*)(void*, const void*)>(e, kSlotFind)(e, p); }
inline CMFCRibbonBaseElement* CallFindByID(CMFCRibbonBaseElement* e, unsigned int id) { return VSlot<CMFCRibbonBaseElement* (*)(void*, unsigned int)>(e, kSlotFindByID)(e, id); }
inline CMFCRibbonBaseElement* CallFindByData(CMFCRibbonBaseElement* e, unsigned long long d) { return VSlot<CMFCRibbonBaseElement* (*)(void*, unsigned long long)>(e, kSlotFindByData)(e, d); }
inline CMFCRibbonBaseElement* CallFindByOriginal(CMFCRibbonBaseElement* e, CMFCRibbonBaseElement* o) { return VSlot<CMFCRibbonBaseElement* (*)(void*, void*)>(e, kSlotFindByOriginal)(e, o); }
inline void CallGetElementsByID(CMFCRibbonBaseElement* e, unsigned int id, RibbonElementArray& ar) { VSlot<void (*)(void*, unsigned int, RibbonElementArray&)>(e, kSlotGetElementsByID)(e, id, ar); return; }
inline void CallGetItemIDsList(CMFCRibbonBaseElement* e, CList<unsigned int, unsigned int>& lst) { VSlot<void (*)(void*, CList<unsigned int, unsigned int>&)>(e, 0x478)(e, lst); return; }
inline void CallGetVisibleElements(CMFCRibbonBaseElement* e, RibbonElementArray& ar) { VSlot<void (*)(void*, RibbonElementArray&)>(e, kSlotGetVisibleElements)(e, ar); return; }
inline CMFCRibbonBaseElement* CallTabStop(CMFCRibbonBaseElement* e, bool bFirst) { return VSlot<CMFCRibbonBaseElement* (*)(void*)>(e, bFirst ? 0x420u : 0x428u)(e); }
inline void CallSetParentCategory(CMFCRibbonBaseElement* e, CMFCRibbonCategory* c) { VSlot<void (*)(void*, void*)>(e, kSlotSetParentCategory)(e, c); return; }
inline void CallSetParentRibbonBar(CMFCRibbonBaseElement* e, CMFCRibbonBar* b) { VSlot<void (*)(void*, void*)>(e, kSlotSetParentRibbonBar)(e, b); return; }
inline void CallSetParentMenu(CMFCRibbonBaseElement* e, CMFCRibbonPanelMenuBar* m) { VSlot<void (*)(void*, void*)>(e, kSlotSetParentMenu)(e, m); return; }
inline void CallSetOriginal(CMFCRibbonBaseElement* e, CMFCRibbonBaseElement* o) { VSlot<void (*)(void*, void*)>(e, kSlotSetOriginal)(e, o); return; }
inline void CallCopyFrom(CMFCRibbonBaseElement* e, const CMFCRibbonBaseElement& src) { VSlot<void (*)(void*, const void*)>(e, kSlotCopyFrom)(e, &src); return; }
inline void CallClosePopupMenu(CMFCRibbonBaseElement* e) { VSlot<void (*)(void*)>(e, kSlotClosePopupMenu)(e); return; }
inline void CallRedraw(CMFCRibbonBaseElement* e) { VSlot<void (*)(void*)>(e, kSlotRedraw)(e); return; }
inline void CallOnUpdateCmdUI(CMFCRibbonBaseElement* e, CMFCRibbonCmdUI* ui, CFrameWnd* f, int b) { VSlot<void (*)(void*, void*, void*, int)>(e, 0x460)(e, ui, f, b); return; }
inline BOOL CallReplaceByID(CMFCRibbonBaseElement* e, unsigned int id, CMFCRibbonBaseElement* n) { return VSlot<BOOL (*)(void*, unsigned int, void*)>(e, 0x470)(e, id, n); }
inline void CallOnShow(CMFCRibbonBaseElement* e, int b) { VSlot<void (*)(void*, int)>(e, 0x260)(e, b); return; }
inline void CallOnRTLChanged(CMFCRibbonBaseElement* e, int b) { VSlot<void (*)(void*, int)>(e, 0x3f8)(e, b); return; }
inline void CallCleanUpSizes(CMFCRibbonBaseElement* e) { VSlot<void (*)(void*)>(e, 0x318)(e); return; }
inline int CallAddToListBox(CMFCRibbonBaseElement* e, CMFCRibbonCommandsListBox* lb, int bDeep) { return VSlot<int (*)(void*, void*, int)>(e, kSlotAddToListBox)(e, lb, bDeep); }
inline CMFCRibbonBaseElement* CallGetPressed(CMFCRibbonBaseElement* e) { return VSlot<CMFCRibbonBaseElement* (*)(void*)>(e, kSlotGetPressed)(e); }
inline CMFCRibbonBaseElement* CallGetDroppedDown(CMFCRibbonBaseElement* e) { return VSlot<CMFCRibbonBaseElement* (*)(void*)>(e, kSlotGetDroppedDown)(e); }
inline CMFCRibbonBaseElement* CallGetHighlighted(CMFCRibbonBaseElement* e) { return VSlot<CMFCRibbonBaseElement* (*)(void*)>(e, kSlotGetHighlighted)(e); }
inline CMFCRibbonBaseElement* CallGetFocused(CMFCRibbonBaseElement* e) { return VSlot<CMFCRibbonBaseElement* (*)(void*)>(e, kSlotGetFocused)(e); }
inline CSize CallImageSize(const CMFCRibbonBaseElement* e, int type) {
    CSize out; VSlot<CSize* (MS_ABI*)(const void*, CSize*, int)>(e,0x238)(e,&out,type); return out;
}
inline void CallDrawImage(CMFCRibbonBaseElement* e, CDC* dc, int type, const CRect& bounds) {
    VSlot<void (MS_ABI*)(void*,CDC*,int,const CRect*)>(e,0x250)(e,dc,type,&bounds);
}
}}
