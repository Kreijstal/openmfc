// CMFCRibbonPanelMenu — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"
extern "C" int impl__GetBorderSize_CMFCRibbonPanelMenu__MEBAHXZ(const void*);
extern "C" CSize* impl__GetPaltteMinSize_CMFCRibbonPanel__IEBA_AVCSize__XZ(const CMFCRibbonPanel*,CSize*);

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

extern "C" void MS_ABI impl___1CMFCRibbonPanelMenuBar__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCPopupMenu__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z(void* pThis, CDC* pDC);
extern "C" int MS_ABI impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ(const void* pThis);
extern "C" void MS_ABI impl__OnDestroy_CMFCPopupMenu__IEAAXXZ(void* pThis);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern "C" void* MS_ABI impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(const void* pThis);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDrawMenuBorder_CMFCRibbonPanelMenuBar__MEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC);
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;

extern "C" void* impl___0CMFCPopupMenu__QEAA_XZ(void*);
extern "C" void* impl___0CMFCRibbonPanelMenuBar__IEAA_XZ(void*);
extern "C" void* impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(void*,CMFCRibbonBar*,const void*,int);
extern "C" void* impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonCategory__VCSize___Z(void*,CMFCRibbonCategory*,long long);
extern "C" void* impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonGallery___Z(void*,CMFCRibbonGallery*);
extern "C" void* impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonPanel___Z(void*,CMFCRibbonPanel*);
namespace {
void ConstructMenuBase(void* memory) {
    // Retail 0x1211a0 and the four public overloads share this base prologue.
    std::memset(memory,0,sizeof(CMFCRibbonPanelMenu));
    impl___0CMFCPopupMenu__QEAA_XZ(memory);
    openmfc::ribbon::ConstructPopupMembers(memory);
    *static_cast<void* const**>(memory)=g_retailVft_CMFCRibbonPanelMenu;
    static_cast<CMFCRibbonPanelMenu*>(memory)->m_bForceClose=FALSE;
}
}

// Symbol: ??0CMFCRibbonPanelMenu@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__IEAA_XZ(void* pThis) {
    ConstructMenuBase(pThis);
    impl___0CMFCRibbonPanelMenuBar__IEAA_XZ(&static_cast<CMFCRibbonPanelMenu*>(pThis)->m_wndRibbonBar);
    return pThis;
}
// Symbol: ??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonBar@@AEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
    void* pThis, void* pRibbonBar, const void* elements, int flags) {
    ConstructMenuBase(pThis);
    impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
        &static_cast<CMFCRibbonPanelMenu*>(pThis)->m_wndRibbonBar,static_cast<CMFCRibbonBar*>(pRibbonBar),elements,flags);
    return pThis;
}
// Symbol: ??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonCategory@@VCSize@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonCategory__VCSize___Z(
    void* pThis, void* pCategory, long long size) {
    ConstructMenuBase(pThis);
    impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonCategory__VCSize___Z(
        &static_cast<CMFCRibbonPanelMenu*>(pThis)->m_wndRibbonBar,static_cast<CMFCRibbonCategory*>(pCategory),size);
    return pThis;
}
// Symbol: ??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonGallery@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonGallery___Z(
    void* pThis, void* pGallery) {
    // Retail 0x121060.
    using namespace openmfc::ribbon;
    ConstructMenuBase(pThis);
    auto* menu=static_cast<CMFCRibbonPanelMenu*>(pThis);
    impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonGallery___Z(&menu->m_wndRibbonBar,static_cast<CMFCRibbonGallery*>(pGallery));
    Field<BOOL>(pThis,0x16a4)=TRUE;
    if(pGallery&&Field<BOOL>(pGallery,0x4d8)) {
        CSize minimum;impl__GetPaltteMinSize_CMFCRibbonPanel__IEBA_AVCSize__XZ(menu->m_wndRibbonBar.m_pPanel,&minimum);
        if(minimum.cx>0&&minimum.cy>0) {
            int packed=impl__GetBorderSize_CMFCRibbonPanelMenu__MEBAHXZ(pThis);
            minimum.cx+=2*short(packed);minimum.cy+=2*short(unsigned(packed)>>16);
            if(Field<BOOL>(pGallery,0x4dc)) {
                Field<BOOL>(pThis,0x1984)=minimum.cy>0;Field<int>(pThis,0x1988)=0;Field<int>(pThis,0x198c)=minimum.cy;
            } else {
                Field<BOOL>(pThis,0x1984)=minimum.cx||minimum.cy;
                if(Field<BOOL>(pThis,0x1984)) minimum.cy+=minimum.cx>0?12:9;
                Field<CSize>(pThis,0x1988)=minimum;
            }
        }
    }
    return pThis;
}
// Symbol: ??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonPanel@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonPanel___Z(
    void* pThis, void* pPanel) {
    ConstructMenuBase(pThis);
    impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonPanel___Z(
        &static_cast<CMFCRibbonPanelMenu*>(pThis)->m_wndRibbonBar,static_cast<CMFCRibbonPanel*>(pPanel));
    return pThis;
}
// Retail RVA 0x1211e0 (mfc140u): clear m_bForceClose, destroy the embedded
// CMFCRibbonPanelMenuBar, then tail-call the CMFCPopupMenu destructor.  OpenMFC
// does not expose the retail CMFCRibbonPanelMenu vftable address, so the retail
// vfptr reset is omitted; both subobject destructors are dispatched by thunk.
// Symbol: ??1CMFCRibbonPanelMenu@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonPanelMenu__UEAA_XZ(void* pThis) {
    if (!pThis) return;
    auto* bytes = static_cast<char*>(pThis);
    *reinterpret_cast<int*>(bytes + 0x2f58) = 0;
    impl___1CMFCRibbonPanelMenuBar__UEAA_XZ(bytes + 0x19c8);
    openmfc::ribbon::DestroyPopupMembers(pThis);
    impl___1CMFCPopupMenu__UEAA_XZ(pThis);
}

// Retail RVA 0x121470 (mfc140u): call CMFCPopupMenu::DoPaint(this, pDC), then
// dispatch through m_wndRibbonBar's vtable byte offset 0x8c0, slot 280
// (OnDrawMenuBorder). OpenMFC calls that concrete embedded-bar method's thunk
// directly instead of repeating the retail virtual dispatch.
// Symbol: ?DoPaint@CMFCRibbonPanelMenu@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCRibbonPanelMenu__MEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC)
{
    if (!pThis) return;
    impl__DoPaint_CMFCPopupMenu__MEAAXPEAVCDC___Z(pThis, pDC);
    impl__OnDrawMenuBorder_CMFCRibbonPanelMenuBar__MEAAXPEAVCDC___Z(
        static_cast<char*>(pThis) + 0x19c8, pDC);
}

// Retail RVA 0x121530 (mfc140u): if m_wndRibbonBar.m_bIsMenuMode (+0x2df0)
// is nonzero, tail-call the base popup-menu border-size method. Otherwise get
// the visual manager and dispatch its virtual at byte offset 0x560 with this
// menu. OpenMFC approximates the base visual-manager implementation by reading
// m_nMenuBorderSize at +0xf4 (as the popup-menu base path does at RVA 0xbb420
// (mfc140u)); this does not model derived GetRibbonPopupBorderSize overrides.
// It also uses existing manager state rather than retail's lazy GetInstance.
// Symbol: ?GetBorderSize@CMFCRibbonPanelMenu@@MEBAHXZ
extern "C" int MS_ABI impl__GetBorderSize_CMFCRibbonPanelMenu__MEBAHXZ(
    const void* pThis)
{
    if (!pThis) return 0;
    const auto* layout = static_cast<const CMFCRibbonPanelMenu*>(pThis);
    if (layout->m_wndRibbonBar.m_bIsMenuMode != 0)
        return impl__GetBorderSize_CMFCPopupMenu__MEBAHXZ(pThis);
    const void* pVisualManager = impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;
    if (!pVisualManager) return 0;
    return *reinterpret_cast<const int*>(static_cast<const char*>(pVisualManager) + 0xf4);
}

// Retail RVA 0x121230 (mfc140u): get the parent popup menu, invoke its
// GetMenuBar virtual at vtable byte offset 0x3a0 (slot 116), and return that bar only if
// it IsKindOf(CMFCRibbonPanelMenuBar).
// Symbol: ?GetParentRibbonMenuBar@CMFCRibbonPanelMenu@@QEBAPEAVCMFCRibbonPanelMenuBar@@XZ
extern "C" void* MS_ABI impl__GetParentRibbonMenuBar_CMFCRibbonPanelMenu__QEBAPEAVCMFCRibbonPanelMenuBar__XZ(
    const void* pThis)
{
    if (!pThis) return nullptr;
    void* parentPopup = impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(pThis);
    if (!parentPopup) return nullptr;
    void** vtable = *reinterpret_cast<void***>(parentPopup);
    using GetMenuBarFn = void* (MS_ABI *)(void*);
    auto getMenuBar = reinterpret_cast<GetMenuBarFn>(vtable[0x3a0 / sizeof(void*)]);
    void* menuBar = getMenuBar(parentPopup);
    if (!menuBar || !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(menuBar),
            impl__GetThisClass_CMFCRibbonPanelMenuBar__SAPEAUCRuntimeClass__XZ())) {
        return nullptr;
    }
    return menuBar;
}

// Retail RVA 0x121430 (mfc140u): return TRUE for m_bForceClose (+0x2f58);
// otherwise, if m_pPanel (+0x2f28) exists, return its IsMainPanel virtual
// (vtable byte offset 0x178, slot 47).
// Symbol: ?IsAlwaysClose@CMFCRibbonPanelMenu@@UEBAHXZ
extern "C" int MS_ABI impl__IsAlwaysClose_CMFCRibbonPanelMenu__UEBAHXZ(
    const void* pThis)
{
    if (!pThis) return 0;
    const auto* layout = static_cast<const CMFCRibbonPanelMenu*>(pThis);
    if (layout->m_bForceClose != 0) return 1;
    if (!layout->m_wndRibbonBar.m_pPanel) return 0;
    void** vtable = *reinterpret_cast<void***>(layout->m_wndRibbonBar.m_pPanel);
    using IsMainPanelFn = int (MS_ABI *)(const void*);
    auto isMainPanel = reinterpret_cast<IsMainPanelFn>(vtable[0x178 / sizeof(void*)]);
    return isMainPanel(layout->m_wndRibbonBar.m_pPanel) != 0;
}

// Retail RVA 0x121580 (mfc140u): return FALSE only when m_pPanel exists and
// its m_bScrollDnAvailable field at +0xd8 is FALSE; a null panel returns TRUE.
// Symbol: ?IsScrollDnAvailable@CMFCRibbonPanelMenu@@UEAAHXZ
extern "C" int MS_ABI impl__IsScrollDnAvailable_CMFCRibbonPanelMenu__UEAAHXZ(
    void* pThis)
{
    if (!pThis) return 0;
    const auto* layout = static_cast<const CMFCRibbonPanelMenu*>(pThis);
    if (!layout->m_wndRibbonBar.m_pPanel) return 1;
    const auto* panel = layout->m_wndRibbonBar.m_pPanel;
    return panel->m_bScrollDnAvailable != 0;
}

// Retail RVA 0x121570 (mfc140u): IsScrollUpAvailable is m_wndRibbonBar's
// signed m_iOffset (+0x2d2c) > 0.
// Symbol: ?IsScrollUpAvailable@CMFCRibbonPanelMenu@@UEAAHXZ
extern "C" int MS_ABI impl__IsScrollUpAvailable_CMFCRibbonPanelMenu__UEAAHXZ(
    void* pThis)
{
    if (!pThis) return 0;
    return openmfc::ribbon::Field<int>(pThis,0x2d2c) > 0;
}

// Retail RVA 0x1215a0 (mfc140u): for a valid this, when the popup's +0x19ac
// gate and embedded ribbon bar's m_pCategory (+0x2f48) are nonzero, prefer
// g_pTopLevelFrame; if it is null, test GetTopLevelFrame(m_wndRibbonBar), reload
// the global, and, only if that first frame result was non-null and the global
// remains null, call GetTopLevelFrame a second time. Pass the selected result
// to the internal CWnd::SetFocus body at RVA 0x2a9b60 (mfc140u), then tail-call
// CMFCPopupMenu::OnDestroy. The gate remains a raw 32-bit read because its
// field name is not established by this shadow; OpenMFC's null-this guard is
// an additional deviation.
// Symbol: ?OnDestroy@CMFCRibbonPanelMenu@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCRibbonPanelMenu__IEAAXXZ(void* pThis) {
    if (!pThis) return;
    auto* bytes = static_cast<char*>(pThis);
    const auto* layout = static_cast<const CMFCRibbonPanelMenu*>(pThis);
    if (openmfc::ribbon::Field<int>(pThis,0x19ac) != 0 && layout->m_wndRibbonBar.m_pCategory != nullptr) {
        auto* pFrame = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
        if (pFrame != nullptr) {
            impl__SetFocus_CWnd__QEAAPEAV1_XZ(static_cast<CWnd*>(pFrame));
        } else {
            auto* pRibbonBar = reinterpret_cast<const CWnd*>(bytes + 0x19c8);
            if (impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pRibbonBar) != nullptr) {
                pFrame = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
                if (pFrame == nullptr)
                    pFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pRibbonBar);
                impl__SetFocus_CWnd__QEAAPEAV1_XZ(static_cast<CWnd*>(pFrame));
            }
        }
    }
    impl__OnDestroy_CMFCPopupMenu__IEAAXXZ(pThis);
}

extern "C" int MS_ABI impl__IsScrollUpAvailable_CMFCRibbonPanelMenu__UEAAHXZ(void* pThis);
extern "C" int MS_ABI impl__IsScrollDnAvailable_CMFCRibbonPanelMenu__UEAAHXZ(void* pThis);

// Embedded-bar / base-popup / panel thunks the three message handlers below
// reach (definitions: CMFCRibbonPanelMenuBar.cpp, menu/CMFCPopupMenu.cpp,
// CMFCRibbonMainPanel.cpp).
extern "C" int MS_ABI impl__OnKey_CMFCRibbonPanelMenuBar__UEAAHI_Z(void* pThis, unsigned int nChar);
extern "C" void MS_ABI impl__OnKeyDown_CMFCPopupMenu__IEAAXIII_Z(
    void* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCPopupMenu__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, long long point);
extern "C" void MS_ABI impl__OnVScroll_CMFCRibbonPanelMenuBar__IEAAXIIPEAVCScrollBar___Z(
    void* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar);
extern "C" void MS_ABI impl__AdjustLocations_CMFCRibbonPanelMenuBar__UEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(void* pThis, int bForceMenuBarResize);
extern "C" void* MS_ABI impl__MouseButtonDown_CMFCRibbonMainPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    void* pThis, long long point);

namespace {
constexpr std::size_t kOffMenuHWnd = 0x40;            // CWnd::m_hWnd of the popup
constexpr std::size_t kOffRibbonBar = 0x19c8;         // m_wndRibbonBar
constexpr std::size_t kOffRibbonBarHWnd = 0x19c8 + 0x40;
constexpr std::size_t kOffRibbonBarScrollVert = 0x19c8 + 0x1470; // m_wndScrollBarVert

// CMFCRibbonPanel::IsMainPanel() is the unexported vtable slot +0x178:
// CMFCRibbonPanel's target (mfc140u 0x71e0) returns FALSE, CMFCRibbonMainPanel's
// (vftable 0x3079a8 +0x178 -> 0x3a60) returns TRUE.  OpenMFC panels carry
// OpenMFC vtables, so the slot is folded to a class test (walking the
// m_pfnGetBaseClass chain by name, as CMFCRibbonPanel.cpp does, because the
// ribbon classes have two descriptor instances).
bool PanelIsMainPanel(const void* pPanel) {
    if (pPanel == nullptr) return false;
    const CRuntimeClass* pClass = static_cast<const CObject*>(pPanel)->GetRuntimeClass();
    while (pClass != nullptr) {
        if (pClass->m_lpszClassName != nullptr &&
            std::strcmp(pClass->m_lpszClassName, "CMFCRibbonMainPanel") == 0) {
            return true;
        }
        pClass = pClass->m_pfnGetBaseClass ? pClass->m_pfnGetBaseClass() : nullptr;
    }
    return false;
}
} // namespace

// Retail RVA 0x121280 (mfc140u):
//     if (!m_wndRibbonBar.OnKey(nChar))                 // bar vtable +0x810
//         CMFCPopupMenu::OnKeyDown(nChar, nRepCnt, nFlags);   // 0xb70b0
// The bar's +0x810 slot (vftable 0x30a748) is CMFCRibbonPanelMenuBar::OnKey
// (0x1207e0); it is called through its thunk.
// Symbol: ?OnKeyDown@CMFCRibbonPanelMenu@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCRibbonPanelMenu__IEAAXIII_Z(
    void* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags)
{
    if (!pThis) return;
    if (impl__OnKey_CMFCRibbonPanelMenuBar__UEAAHI_Z(static_cast<char*>(pThis) + kOffRibbonBar, nChar) == 0) {
        impl__OnKeyDown_CMFCPopupMenu__IEAAXIII_Z(pThis, nChar, nRepCnt, nFlags);
    }
}

// Retail RVA 0x1214b0 (mfc140u):
//     CMFCPopupMenu::OnLButtonDown(nFlags, point);       // 0xb9d00
//     if (m_wndRibbonBar.m_pPanel != NULL && m_pPanel->IsMainPanel()) {  // +0x2f28, slot +0x178
//         ::ClientToScreen(m_hWnd, &point);
//         ::ScreenToClient(m_hWnd, &point);              // both on this->m_hWnd (+0x40)
//         m_pPanel->MouseButtonDown(point);              // panel vtable +0x240
//     }
// IsMainPanel is folded to a class test (see PanelIsMainPanel); the panel is
// then a CMFCRibbonMainPanel, whose +0x240 slot is
// CMFCRibbonMainPanel::MouseButtonDown (vftable 0x3079a8 -> 0x110b20), called
// through its thunk.  CPoint travels as an 8-byte by-value aggregate.
// Symbol: ?OnLButtonDown@CMFCRibbonPanelMenu@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonPanelMenu__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, long long point)
{
    if (!pThis) return;
    impl__OnLButtonDown_CMFCPopupMenu__IEAAXIVCPoint___Z(pThis, nFlags, point);
    auto* layout = static_cast<CMFCRibbonPanelMenu*>(pThis);
    if (layout->m_wndRibbonBar.m_pPanel == nullptr || !openmfc::ribbon::Call<BOOL>(layout->m_wndRibbonBar.m_pPanel,0x178)) return;
    POINT pt;
    std::memcpy(&pt, &point, sizeof pt);
    HWND hWnd = *reinterpret_cast<HWND*>(static_cast<char*>(pThis) + kOffMenuHWnd);
    ::ClientToScreen(hWnd, &pt);
    ::ScreenToClient(hWnd, &pt);
    long long packed = 0;
    std::memcpy(&packed, &pt, sizeof pt);
    openmfc::ribbon::Call<CMFCRibbonBaseElement*>(layout->m_wndRibbonBar.m_pPanel,0x240,packed);
}

// Retail RVA 0x1212d0 (mfc140u), transcribed:
//     int nSteps = abs(zDelta) / 120;
//     int nOldOffset = m_wndRibbonBar.m_iOffset;                    // +0x2d2c
//     for (int i = 0; i < nSteps; i++) {
//         if (!IsScrollUpAvailable() && !IsScrollDnAvailable()) {   // own vtable +0x3d8 / +0x3e0
//             m_wndRibbonBar.OnVScroll(zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0,
//                                      &m_wndRibbonBar.m_wndScrollBarVert);   // 0x120bd0, +0x2e38
//             continue;
//         }
//         int nOffset = m_wndRibbonBar.m_iOffset;
//         if (zDelta > 0) { if (!IsScrollUpAvailable()) continue; nOffset--; }
//         else            { if (!IsScrollDnAvailable()) continue; nOffset++; }
//         if (m_wndRibbonBar.m_iOffset != nOffset) {
//             m_wndRibbonBar.m_iOffset = nOffset;
//             m_wndRibbonBar.AdjustLocations();                      // bar vtable +0x7d8
//         }
//         AdjustScroll(FALSE);                                       // 0xb9820
//     }
//     if (m_wndRibbonBar.m_iOffset != nOldOffset)
//         ::RedrawWindow(m_wndRibbonBar.m_hWnd, NULL, NULL,
//                        RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);    // 0x105
//     return TRUE;
// Own slots +0x3d8 / +0x3e0 (vftable 0x30a128) are this class's
// IsScrollUpAvailable / IsScrollDnAvailable and the bar's +0x7d8 (vftable
// 0x30a748) is CMFCRibbonPanelMenuBar::AdjustLocations; all are called through
// their thunks.
// Symbol: ?OnMouseWheel@CMFCRibbonPanelMenu@@IEAAHIFVCPoint@@@Z
extern "C" int MS_ABI impl__OnMouseWheel_CMFCRibbonPanelMenu__IEAAHIFVCPoint___Z(
    void* pThis, unsigned int nFlags, short zDelta, long long point)
{
    (void)nFlags;
    (void)point;
    if (!pThis) return 0;
    auto* layout = static_cast<CMFCRibbonPanelMenu*>(pThis);
    char* bar = static_cast<char*>(pThis) + kOffRibbonBar;
    const int nSteps = std::abs(static_cast<int>(zDelta)) / 120;
    const int nOldOffset = openmfc::ribbon::Field<int>(&layout->m_wndRibbonBar,0x1364);
    for (int i = 0; i < nSteps; ++i) {
        if (!openmfc::ribbon::Slot<decltype(&impl__IsScrollUpAvailable_CMFCRibbonPanelMenu__UEAAHXZ)>(pThis,0x3d8)(pThis) &&
            !openmfc::ribbon::Slot<decltype(&impl__IsScrollDnAvailable_CMFCRibbonPanelMenu__UEAAHXZ)>(pThis,0x3e0)(pThis)) {
            impl__OnVScroll_CMFCRibbonPanelMenuBar__IEAAXIIPEAVCScrollBar___Z(
                bar, zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0,
                reinterpret_cast<CScrollBar*>(static_cast<char*>(pThis) + kOffRibbonBarScrollVert));
            continue;
        }
        int nOffset = openmfc::ribbon::Field<int>(&layout->m_wndRibbonBar,0x1364);
        if (zDelta > 0) {
            if (!openmfc::ribbon::Slot<decltype(&impl__IsScrollUpAvailable_CMFCRibbonPanelMenu__UEAAHXZ)>(pThis,0x3d8)(pThis)) continue;
            --nOffset;
        } else {
            if (!openmfc::ribbon::Slot<decltype(&impl__IsScrollDnAvailable_CMFCRibbonPanelMenu__UEAAHXZ)>(pThis,0x3e0)(pThis)) continue;
            ++nOffset;
        }
        if (openmfc::ribbon::Field<int>(&layout->m_wndRibbonBar,0x1364) != nOffset) {
            openmfc::ribbon::Field<int>(&layout->m_wndRibbonBar,0x1364) = nOffset;
            openmfc::ribbon::Slot<decltype(&impl__AdjustLocations_CMFCRibbonPanelMenuBar__UEAAXXZ)>(bar,0x7d8)(bar);
        }
        impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(pThis, FALSE);
    }
    if (openmfc::ribbon::Field<int>(&layout->m_wndRibbonBar,0x1364) != nOldOffset) {
        HWND hWndBar = *reinterpret_cast<HWND*>(static_cast<char*>(pThis) + kOffRibbonBarHWnd);
        ::RedrawWindow(hWndBar, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    }
    return TRUE;
}
