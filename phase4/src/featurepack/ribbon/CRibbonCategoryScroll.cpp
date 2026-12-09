// CRibbonCategoryScroll — OpenMFC implementation.
// Sources: global_cribboncategoryscroll.cpp

#include "detail/CRibbonCategoryScrollSupport.h"

#include "openmfc/afxmfc.h"

// Retail CMFCRibbonBaseElement members this file reads (offsets from the
// afxbaseribbonelement.h declaration order, confirmed by the disassembly
// cited below): m_rect at +0xc8, m_pParent (CMFCRibbonCategory*) at +0xe0,
// m_bIsHighlighted at +0x13c.  The object is the full 632-byte retail
// layout (S_Cribboncategoryscroll).
static_assert(sizeof(S_Cribboncategoryscroll) == 632, "retail CRibbonCategoryScroll size");
static_assert(offsetof(S_Cribboncategoryscroll, m_bIsLeft) == 0x270, "m_bIsLeft +0x270 (OnAutoRepeat reads 0x270)");
namespace {
inline RECT* ScrollRect(void* p) { return reinterpret_cast<RECT*>(static_cast<char*>(p) + 0xc8); }
inline CMFCRibbonCategory* ScrollParent(void* p) {
    return *reinterpret_cast<CMFCRibbonCategory**>(static_cast<char*>(p) + 0xe0);
}
inline int& ScrollHighlighted(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 0x13c); }
} // namespace

extern "C" int MS_ABI impl__OnScrollHorz_CMFCRibbonCategory__UEAAHHH_Z(
    CMFCRibbonCategory* pThis, int bScrollLeft, int nScrollOffset);
extern "C" void MS_ABI impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement* pThis);
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;

// Symbol: ??0CRibbonCategoryScroll@@AEAA@XZ
// Private default constructor.  Installs the vfptr and clears the direction
// flag (CMFCRibbonCategory sets m_bIsLeft afterwards).
extern "C" void* MS_ABI
impl___0CRibbonCategoryScroll__AEAA_XZ(void* pThis) {
    S_Cribboncategoryscroll* self = (S_Cribboncategoryscroll*)pThis;
    std::memset(self, 0, sizeof(S_Cribboncategoryscroll));           // zero-init the full object (base ctors do this)
    self->vfptr    = (void*)&g_CRibbonCategoryScroll_vtbl[0];
    InstallBaseDefaults(self);                 // non-zero base defaults (harvested, byte-verified)
    self->m_bIsLeft = FALSE;
    return pThis;
}
// Symbol: ?CopyFrom@CRibbonCategoryScroll@@EEAAXAEBVCMFCRibbonBaseElement@@@Z
// virtual void CopyFrom(const CMFCRibbonBaseElement& src)
// Copies the scroll-direction flag from the source element (which, when it is
// actually a CRibbonCategoryScroll, carries m_bIsLeft at the same offset).
extern "C" void MS_ABI
impl__CopyFrom_CRibbonCategoryScroll__EEAAXAEBVCMFCRibbonBaseElement___Z(
        void* pThis, const void* src) {
    S_Cribboncategoryscroll* self = (S_Cribboncategoryscroll*)pThis;
    if (src) {
        const S_Cribboncategoryscroll* other = (const S_Cribboncategoryscroll*)src;
        self->m_bIsLeft = other->m_bIsLeft;
    }
}
// Symbol: ?OnAutoRepeat@CRibbonCategoryScroll@@EEAAHXZ
// virtual BOOL OnAutoRepeat() -- retail RVA 0xecdf0 (mfc140u):
//     if (::IsRectEmpty(&m_rect)) return FALSE;                 // +0xc8
//     return m_pParent->OnScrollHorz(m_bIsLeft, 0);             // +0xe0, category vtable +0x1d0
// Category vftable 0x3014c8 slot +0x1d0 is ?OnScrollHorz@CMFCRibbonCategory@@UEAAHHH@Z;
// OpenMFC categories carry OpenMFC vtables, so that thunk is called statically.
// Deviation: retail dereferences m_pParent unconditionally; OpenMFC's category
// code never links a scroll button to a category (m_pParent stays NULL from
// the zeroing ctor), so a NULL parent returns FALSE instead of faulting.
extern "C" int MS_ABI
impl__OnAutoRepeat_CRibbonCategoryScroll__EEAAHXZ(void* pThis) {
    const RECT* rect = ScrollRect(pThis);
    if (::IsRectEmpty(rect)) return FALSE;
    CMFCRibbonCategory* pParent = ScrollParent(pThis);
    if (pParent == nullptr) return FALSE;
    return impl__OnScrollHorz_CMFCRibbonCategory__UEAAHHH_Z(
        pParent, static_cast<S_Cribboncategoryscroll*>(pThis)->m_bIsLeft, 0);
}
// Symbol: ?OnDraw@CRibbonCategoryScroll@@EEAAXPEAVCDC@@@Z
// virtual void OnDraw(CDC* pDC) -- retail RVA 0xecda0 (mfc140u):
//     if (!::IsRectEmpty(&m_rect))                               // +0xc8
//         CMFCVisualManager::GetInstance()->OnDrawRibbonCategoryScroll(pDC, this);
// (visual-manager vftable 0x31c128 slot +0x448 is
// ?OnDrawRibbonCategoryScroll@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCRibbonCategoryScroll@@@Z.)
// As in CMFCRibbonBar::OnFillBackground, the call is a real C++ virtual on the
// exported m_pVisManager static (the C++ GetInstance is not an impl__ thunk);
// retail's inlined getter creates the default manager when none exists, here
// the drawing is skipped in that case.  OpenMFC's declaration names the
// parameter type CMFCRibbonCategoryScroll; the object passed is this one.
extern "C" void MS_ABI
impl__OnDraw_CRibbonCategoryScroll__EEAAXPEAVCDC___Z(
        void* pThis, void* pDC) {
    if (::IsRectEmpty(ScrollRect(pThis))) return;
    CMFCVisualManager* pVM = static_cast<CMFCVisualManager*>(
        impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (pVM == nullptr) return;
    pVM->OnDrawRibbonCategoryScroll(static_cast<CDC*>(pDC),
                                    reinterpret_cast<CMFCRibbonCategoryScroll*>(pThis));
}
// Symbol: ?OnMouseMove@CRibbonCategoryScroll@@EEAAXVCPoint@@@Z
// virtual void OnMouseMove(CPoint point) -- retail RVA 0xece40 (mfc140u):
//     if (::IsRectEmpty(&m_rect)) { m_bIsHighlighted = FALSE; return; }   // +0xc8 / +0x13c
//     BOOL bWasHighlighted = m_bIsHighlighted;
//     m_bIsHighlighted = ::PtInRect(&m_rect, point);
//     if (bWasHighlighted == m_bIsHighlighted) return;
//     if (m_pParent->m_pParentMenuBar != NULL)                  // category +0x768
//         m_pParent->m_pParentMenuBar->PopTooltip();            // 0x120190
//     else if (m_pParent->m_pParentRibbonBar != NULL)           // category +0x760
//         m_pParent->m_pParentRibbonBar->PopTooltip();          // 0xde8b0
//     Redraw();                                                 // vtable +0x380
// The category's +0x760/+0x768 links are not modeled by OpenMFC's clean-room
// CMFCRibbonCategory (and no scroll button is ever parented to one, see
// OnAutoRepeat), so both are treated as NULL and no tooltip is popped.
// Redraw: slot +0x380 of the CMFCRibbonButton vftable (0x300570) and of this
// class's retail vftable (0x3016b8) is ?Redraw@CMFCRibbonBaseElement@@UEAAXXZ;
// this object's OpenMFC vtable has only the CObject/CCmdTarget slots, so that
// thunk is called statically.
extern "C" void MS_ABI
impl__OnMouseMove_CRibbonCategoryScroll__EEAAXVCPoint___Z(
        void* pThis, unsigned long long point) {
    RECT* rect = ScrollRect(pThis);
    int& bHighlighted = ScrollHighlighted(pThis);
    if (::IsRectEmpty(rect)) {
        bHighlighted = FALSE;
        return;
    }
    const int bWasHighlighted = bHighlighted;
    POINT pt;
    pt.x = static_cast<LONG>(static_cast<unsigned int>(point & 0xffffffffu));
    pt.y = static_cast<LONG>(static_cast<unsigned int>(point >> 32));
    bHighlighted = ::PtInRect(rect, pt);
    if (bHighlighted == bWasHighlighted) return;
    impl__Redraw_CMFCRibbonBaseElement__UEAAXXZ(static_cast<CMFCRibbonBaseElement*>(pThis));
}

// CRibbonCategoryScroll's MSVC-layout vtable: defined here, next to the
// implementations it points at.
extern void* const g_CRibbonCategoryScroll_vtbl[10] = {
    (void*)&slot_GetRuntimeClass_Cribboncategoryscroll,    // 0 CMFCRibbonButton::GetRuntimeClass
    (void*)&slot_vecDelDtor_Cribboncategoryscroll,         // 1 {dtor}
    (void*)&slot_Serialize_Cribboncategoryscroll,          // 2 CObject::Serialize
    (void*)&slot_AssertValid_Cribboncategoryscroll,        // 3 CObject::AssertValid
    (void*)&slot_Dump_Cribboncategoryscroll,               // 4 CObject::Dump
    (void*)&slot_OnCmdMsg,           // 5 CCmdTarget::OnCmdMsg
    (void*)&slot_OnFinalRelease,     // 6 CCmdTarget::OnFinalRelease
    (void*)&slot_IsInvokeAllowed,    // 7 CCmdTarget::IsInvokeAllowed
    (void*)&slot_GetDispatchIID,     // 8 CCmdTarget::GetDispatchIID
    (void*)&slot_GetTypeInfoCount,   // 9 CCmdTarget::GetTypeInfoCount
};
