// CMFCRibbonPanelMenu — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonCategoryLayout.h"
namespace rs = openmfc::ribbon_side;

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {
// The new member-function bodies below use defensive null-this guards; retail
// assumes valid object pointers.  The pre-existing constructor shims and explicit
// stubs do not dereference this.  CMFCRibbonPanelMenu has no declaration in include/openmfc.
// This minimal shadow pins only fields used below: CMFCPopupMenu (0x19c8), its embedded
// CMFCRibbonPanelMenuBar (0x1590), then m_bForceClose.  The 0x19c8 base size is
// pinned in detail/CMFCPopupMenuSupport.h; the menu-bar offsets/size are pinned
// in CMFCRibbonPanelMenuBar.cpp; RuntimeClasses.cpp records the retail class
// size as 12128 (0x2f60).
struct CMFCPopupMenuDestroyGateLayout {
    char beforeGate[0x19ac];
    int rawGate;
    char afterGate[0x19c8 - 0x19b0];
};
static_assert(offsetof(CMFCPopupMenuDestroyGateLayout, rawGate) == 0x19ac,
              "CMFCRibbonPanelMenu::OnDestroy raw gate");
static_assert(sizeof(CMFCPopupMenuDestroyGateLayout) == 0x19c8,
              "CMFCPopupMenu base subobject size");

struct CMFCRibbonPanelMenuLayout {
    CMFCPopupMenuDestroyGateLayout popup;
    char barBeforeOffset[0x1364];
    int menuOffset;
    char barBeforeMenuMode[0x1428 - 0x1368];
    int menuMode;
    char barBeforePanel[0x1560 - 0x142c];
    void* panel;
    char barBeforeCategory[0x1580 - 0x1568];
    void* category;
    void* pressed;
    int forceClose;
    int tail;
};
static_assert(offsetof(CMFCRibbonPanelMenuLayout, menuOffset) == 0x2d2c,
              "CMFCRibbonPanelMenu.m_wndRibbonBar.m_iOffset");
static_assert(offsetof(CMFCRibbonPanelMenuLayout, menuMode) == 0x2df0,
              "CMFCRibbonPanelMenu.m_wndRibbonBar.m_bIsMenuMode");
static_assert(offsetof(CMFCRibbonPanelMenuLayout, panel) == 0x2f28,
              "CMFCRibbonPanelMenu.m_wndRibbonBar.m_pPanel");
static_assert(offsetof(CMFCRibbonPanelMenuLayout, category) == 0x2f48,
              "CMFCRibbonPanelMenu.m_wndRibbonBar.m_pCategory");
static_assert(offsetof(CMFCRibbonPanelMenuLayout, forceClose) == 0x2f58,
              "CMFCRibbonPanelMenu.m_bForceClose");
static_assert(sizeof(CMFCRibbonPanelMenuLayout) == 0x2f60,
              "retail CMFCRibbonPanelMenu size");

static_assert(sizeof(void*) == 8, "the retail layout is x64");
} // namespace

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

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__IEAA_XZ(
    void* storage);
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
    void* storage, CMFCRibbonBar* bar, const void* items, int floaty);
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonCategory__VCSize___Z(
    void* storage, CMFCRibbonCategory* category, long long size);
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonGallery___Z(
    void* storage, CMFCRibbonGallery* gallery);
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonPanel___Z(
    void* storage, CMFCRibbonPanel* panel);

namespace {
struct PanelPopup final : CMFCPopupMenu {
    BYTE inherited[0x19c8 - sizeof(CMFCPopupMenu)]{};
    alignas(8) BYTE bar[0x1590]{};
    BOOL forceClose = FALSE;

    template<typename Init, typename... Args>
    explicit PanelPopup(Init init, Args... args) { init(bar, args...); }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ();
    }
    ~PanelPopup() override {
        CloseMenu();
        forceClose = FALSE;
        impl___1CMFCRibbonPanelMenuBar__UEAA_XZ(bar);
    }
};
static_assert(offsetof(PanelPopup, bar) == 0x19c8);
static_assert(offsetof(PanelPopup, forceClose) == 0x2f58);
static_assert(sizeof(PanelPopup) == 0x2f60);

void AddMenuItem(HMENU menu, CMFCRibbonBaseElement* item) {
    if (!item || rs::IsKindOf(item, "CMFCRibbonSeparator")) {
        ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        return;
    }
    const auto& flags = rs::State(item);
    if (!flags.bIsVisible) return;
    if (rs::KindOf(item) == rs::OwnKind::Group) {
        for (auto* child : flags.items) AddMenuItem(menu, child);
        return;
    }
    UINT type = (flags.bIsDisabled ? MF_GRAYED : 0) | (flags.bIsChecked ? MF_CHECKED : 0);
    const auto label = item->GetText();
    if (flags.items.empty()) {
        ::AppendMenuW(menu, type, item->GetID(), label.GetString());
        return;
    }
    HMENU sub = ::CreatePopupMenu();
    if (!sub) return;
    for (auto* child : flags.items) AddMenuItem(sub, child);
    if (!::AppendMenuW(menu, type | MF_POPUP, reinterpret_cast<UINT_PTR>(sub), label.GetString()))
        ::DestroyMenu(sub);
}
}

CMFCPopupMenu* OpenMfcNewGalleryMenu(CMFCRibbonGallery* gallery) {
    return new PanelPopup(impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonGallery___Z, gallery);
}

CMFCPopupMenu* OpenMfcShowPanelPopup(CMFCRibbonPanel* panel, CWnd* owner,
                                    CMFCRibbonBaseElement* button, RECT anchor) {
    if (!panel || !owner || !::IsWindow(owner->GetSafeHwnd())) return nullptr;
    auto popup = std::make_unique<PanelPopup>(
        impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonPanel___Z, panel);
    auto* copy = reinterpret_cast<CMFCRibbonPanelMenuLayout*>(popup.get());
    OpenMfcAttachPanelMenu(static_cast<CMFCRibbonPanel*>(copy->panel),
                           reinterpret_cast<CMFCRibbonPanelMenuBar*>(popup->bar), button);
    std::shared_ptr<std::remove_pointer_t<HMENU>> menu(::CreatePopupMenu(), ::DestroyMenu);
    if (!menu) return nullptr;
    for (int i = 0; i < panel->GetCount(); ++i) AddMenuItem(menu.get(), panel->GetElement(i));
    if (auto* launch = OpenMfcPanelLaunchButton(panel)) AddMenuItem(menu.get(), launch);
    POINT pt{anchor.left, anchor.bottom};
    ::ClientToScreen(owner->GetSafeHwnd(), &pt);
    if (auto frame = ::GetParent(owner->GetSafeHwnd())) owner = CWnd::FromHandle(frame);
    if (!popup->Create(owner, pt.x, pt.y, menu.get())) return nullptr;
    g_popupMenuStates[popup.get()].menuLifetime = std::move(menu);
    return popup.release();
}

CMFCPopupMenu* OpenMfcShowRibbonButtonPopup(CMFCRibbonBaseElement* button, const RibbonElementArray& items,
                                           bool rightAlign) {
    if (!button || !items.GetSize()) return nullptr;
    auto* bar = button->GetTopLevelRibbonBar();
    if (!bar || !bar->GetSafeHwnd()) return nullptr;
    auto popup = std::make_unique<PanelPopup>(
        impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z,
        bar, &items, FALSE);
    auto* layout = reinterpret_cast<CMFCRibbonPanelMenuLayout*>(popup.get());
    auto* menuBar = reinterpret_cast<CMFCRibbonPanelMenuBar*>(popup->bar);
    OpenMfcAttachPanelMenu(static_cast<CMFCRibbonPanel*>(layout->panel), menuBar, button);
    OpenMfcSetRibbonMenuMode(menuBar, true);
    std::shared_ptr<std::remove_pointer_t<HMENU>> menu(::CreatePopupMenu(), ::DestroyMenu);
    if (!menu) return nullptr;
    for (INT_PTR index = 0; index < items.GetSize(); ++index) AddMenuItem(menu.get(), items[index]);
    auto bounds = rs::Rect(button);
    POINT pt{bounds.left, bounds.bottom};
    if (rightAlign) {
        int width = 0;
        for (INT_PTR index = 0; index < items.GetSize(); ++index)
            if (items[index]) width = std::max(width, rs::MeasureElement(items[index], nullptr).cx);
        pt.x = bounds.right - width;
    }
    ::ClientToScreen(bar->GetSafeHwnd(), &pt);
    const auto hwnd = ::GetParent(bar->GetSafeHwnd());
    if (!popup->Create(hwnd ? CWnd::FromHandle(hwnd) : bar, pt.x, pt.y, menu.get())) return nullptr;
    g_popupMenuStates[popup.get()].menuLifetime = std::move(menu);
    return popup.release();
}

CMFCPopupMenu* OpenMfcShowCategoryPopup(CMFCRibbonCategory* category, CMFCRibbonBar* bar, CRect rect) {
    if (!category || !bar || !bar->GetSafeHwnd()) return nullptr;
    long long packed;
    const auto size = rect.Size();
    std::memcpy(&packed, &size, sizeof packed);
    auto popup = std::make_unique<PanelPopup>(
        impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonCategory__VCSize___Z, category, packed);
    auto* layout = reinterpret_cast<CMFCRibbonPanelMenuLayout*>(popup.get());
    auto* copy = static_cast<CMFCRibbonCategory*>(layout->category);
    auto* tab = openmfc::ribbon_state::RibbonCategoryStates()[category].tab.get();
    OpenMfcAttachCategoryMenu(copy, reinterpret_cast<CMFCRibbonPanelMenuBar*>(popup->bar), tab);
    OpenMfcLayoutRibbonCategory(copy, nullptr, CRect(CPoint(), size));
    std::shared_ptr<std::remove_pointer_t<HMENU>> menu(::CreatePopupMenu(), ::DestroyMenu);
    if (!menu) return nullptr;
    for (int i = 0; i < category->GetPanelCount(); ++i) {
        auto* panel = category->GetPanel(i);
        if (!panel) continue;
        if (::GetMenuItemCount(menu.get()) > 0) ::AppendMenuW(menu.get(), MF_SEPARATOR, 0, nullptr);
        for (int n = 0; n < panel->GetCount(); ++n) AddMenuItem(menu.get(), panel->GetElement(n));
        if (auto* launch = OpenMfcPanelLaunchButton(panel)) AddMenuItem(menu.get(), launch);
    }
    const auto hwnd = ::GetParent(bar->GetSafeHwnd());
    if (!popup->Create(hwnd ? CWnd::FromHandle(hwnd) : bar, rect.left, rect.top, menu.get())) return nullptr;
    g_popupMenuStates[popup.get()].menuLifetime = std::move(menu);
    return popup.release();
}

// Symbol: ??0CMFCRibbonPanelMenu@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__IEAA_XZ(void* pThis) {
    return pThis ? new (pThis) PanelPopup(
        impl___0CMFCRibbonPanelMenuBar__IEAA_XZ) : nullptr;
}
// Symbol: ??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonBar@@AEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(
    void* pThis, CMFCRibbonBar* bar, const void* items, int floaty) {
    return pThis ? new (pThis) PanelPopup(
        impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z, bar, items, floaty) : nullptr;
}
// Symbol: ??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonCategory@@VCSize@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonCategory__VCSize___Z(
    void* pThis, CMFCRibbonCategory* category, long long size) {
    return pThis ? new (pThis) PanelPopup(
        impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonCategory__VCSize___Z, category, size) : nullptr;
}
// Symbol: ??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonGallery@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonGallery___Z(
    void* pThis, CMFCRibbonGallery* gallery) {
    return pThis ? new (pThis) PanelPopup(
        impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonGallery___Z, gallery) : nullptr;
}
// Symbol: ??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonPanel@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonPanel___Z(
    void* pThis, CMFCRibbonPanel* panel) {
    return pThis ? new (pThis) PanelPopup(
        impl___0CMFCRibbonPanelMenuBar__QEAA_PEAVCMFCRibbonPanel___Z, panel) : nullptr;
}
// Symbol: ??1CMFCRibbonPanelMenu@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonPanelMenu__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<PanelPopup*>(pThis)->~PanelPopup();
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
    const auto* layout = static_cast<const CMFCRibbonPanelMenuLayout*>(pThis);
    if (layout->menuMode != 0)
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
    if (rs::IsOwnObject(parentPopup))
        return rs::IsKindOf(parentPopup, "CMFCRibbonPanelMenu") ? static_cast<PanelPopup*>(parentPopup)->bar : nullptr;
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

// Symbol: ?IsAlwaysClose@CMFCRibbonPanelMenu@@UEBAHXZ
extern "C" int MS_ABI impl__IsAlwaysClose_CMFCRibbonPanelMenu__UEBAHXZ(
    const void* pThis) {
    if (!pThis) return FALSE;
    const auto* layout = static_cast<const CMFCRibbonPanelMenuLayout*>(pThis);
    return layout->forceClose || (layout->panel && rs::IsKindOf(layout->panel, "CMFCRibbonMainPanel"));
}

// Symbol: ?IsScrollDnAvailable@CMFCRibbonPanelMenu@@UEAAHXZ
extern "C" int MS_ABI impl__IsScrollDnAvailable_CMFCRibbonPanelMenu__UEAAHXZ(
    void* pThis) {
    if (!pThis) return FALSE;
    const auto* layout = static_cast<const CMFCRibbonPanelMenuLayout*>(pThis);
    return !layout->panel || OpenMfcPanelCanScrollDown(static_cast<CMFCRibbonPanel*>(layout->panel));
}

// Retail RVA 0x121570 (mfc140u): IsScrollUpAvailable is m_wndRibbonBar's
// signed m_iOffset (+0x2d2c) > 0.
// Symbol: ?IsScrollUpAvailable@CMFCRibbonPanelMenu@@UEAAHXZ
extern "C" int MS_ABI impl__IsScrollUpAvailable_CMFCRibbonPanelMenu__UEAAHXZ(
    void* pThis)
{
    if (!pThis) return 0;
    return static_cast<CMFCRibbonPanelMenuLayout*>(pThis)->menuOffset > 0;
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
    const auto* layout = static_cast<const CMFCRibbonPanelMenuLayout*>(pThis);
    if (layout->popup.rawGate != 0 && layout->category != nullptr) {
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
    auto* layout = static_cast<CMFCRibbonPanelMenuLayout*>(pThis);
    if (layout->panel == nullptr || !PanelIsMainPanel(layout->panel)) return;
    POINT pt;
    std::memcpy(&pt, &point, sizeof pt);
    HWND hWnd = *reinterpret_cast<HWND*>(static_cast<char*>(pThis) + kOffMenuHWnd);
    ::ClientToScreen(hWnd, &pt);
    ::ScreenToClient(hWnd, &pt);
    long long packed = 0;
    std::memcpy(&packed, &pt, sizeof pt);
    impl__MouseButtonDown_CMFCRibbonMainPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
        layout->panel, packed);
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
    auto* layout = static_cast<CMFCRibbonPanelMenuLayout*>(pThis);
    char* bar = static_cast<char*>(pThis) + kOffRibbonBar;
    const int nSteps = std::abs(static_cast<int>(zDelta)) / 120;
    const int nOldOffset = layout->menuOffset;
    for (int i = 0; i < nSteps; ++i) {
        if (!impl__IsScrollUpAvailable_CMFCRibbonPanelMenu__UEAAHXZ(pThis) &&
            !impl__IsScrollDnAvailable_CMFCRibbonPanelMenu__UEAAHXZ(pThis)) {
            impl__OnVScroll_CMFCRibbonPanelMenuBar__IEAAXIIPEAVCScrollBar___Z(
                bar, zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0,
                reinterpret_cast<CScrollBar*>(static_cast<char*>(pThis) + kOffRibbonBarScrollVert));
            continue;
        }
        int nOffset = layout->menuOffset;
        if (zDelta > 0) {
            if (!impl__IsScrollUpAvailable_CMFCRibbonPanelMenu__UEAAHXZ(pThis)) continue;
            --nOffset;
        } else {
            if (!impl__IsScrollDnAvailable_CMFCRibbonPanelMenu__UEAAHXZ(pThis)) continue;
            ++nOffset;
        }
        if (layout->menuOffset != nOffset) {
            layout->menuOffset = nOffset;
            impl__AdjustLocations_CMFCRibbonPanelMenuBar__UEAAXXZ(bar);
        }
        impl__AdjustScroll_CMFCPopupMenu__IEAAHH_Z(pThis, FALSE);
    }
    if (layout->menuOffset != nOldOffset) {
        HWND hWndBar = *reinterpret_cast<HWND*>(static_cast<char*>(pThis) + kOffRibbonBarHWnd);
        ::RedrawWindow(hWndBar, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    }
    return TRUE;
}
