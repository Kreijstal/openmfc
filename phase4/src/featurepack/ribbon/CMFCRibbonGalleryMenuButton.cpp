// CMFCRibbonGalleryMenuButton embeds a gallery after the menu button.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonGallery.h"
#include "detail/ClassTables.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonGalleryMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonGallery__QEAAXAEAVCMFCToolBarImages___Z(
    CMFCRibbonGallery*, CMFCToolBarImages&);
extern "C" int MS_ABI impl__GetLastSelectedItem_CMFCRibbonGallery__SAHI_Z(UINT);
CMFCPopupMenu* OpenMfcNewGalleryMenu(CMFCRibbonGallery*);

namespace {
struct GalleryMenuButton final : CMFCToolBarMenuButton {
    CMFCRibbonGallery gallery;
    GalleryMenuButton(UINT id = 0, int image = -1, LPCWSTR text = nullptr, UINT palette = 0, int width = 0)
        : CMFCToolBarMenuButton(id, nullptr, image, text), gallery(id, text, image, -1, palette, width) {
        m_bDrawDownArrow = TRUE;
        Init();
        openmfc::detail::tables::InstallOnReturn(this, openmfc::detail::tables::of::CMFCRibbonGalleryMenuButton);
    }
    BOOL HasButton() const override { return TRUE; }
    CMFCPopupMenu* CreatePopupMenu() override {
        if (!gallery.icons) return nullptr;
        Init();
        if (gallery.entries.IsEmpty()) gallery.BuildIcons();
        const auto id = gallery.paletteID ? gallery.paletteID : gallery.GetID();
        gallery.Select(impl__GetLastSelectedItem_CMFCRibbonGallery__SAHI_Z(id));
        return OpenMfcNewGalleryMenu(&gallery);
    }
    void Init() {
        gallery.SetID(m_nID);
        HWND parent = m_pWndParent ? m_pWndParent->GetSafeHwnd() : nullptr;
        for (const auto& pair : openmfc::ribbon_state::RibbonBarStates()) {
            auto* bar = const_cast<CMFCRibbonBar*>(pair.first);
            if (!bar || !bar->GetSafeHwnd()) continue;
            if (parent && ::GetAncestor(parent, GA_ROOT) == ::GetAncestor(bar->GetSafeHwnd(), GA_ROOT)) {
                gallery.SetParentRibbonBar(bar);
                break;
            }
        }
    }
    void CopyFrom(const CMFCToolBarButton& source) override {
        if (&source == this) return;
        CMFCToolBarMenuButton::CopyFrom(source);
        if (source.IsKindOf(impl__GetThisClass_CMFCRibbonGalleryMenuButton__SAPEAUCRuntimeClass__XZ()))
            gallery.CopyGallery(static_cast<const GalleryMenuButton&>(source).gallery);
        Init();
    }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonGalleryMenuButton__SAPEAUCRuntimeClass__XZ();
    }
};
static_assert(offsetof(GalleryMenuButton, gallery) == 0x128);
static_assert(sizeof(GalleryMenuButton) == 0x620);
} // namespace

// Symbol: ??0CMFCRibbonGalleryMenuButton@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryMenuButton__IEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonGalleryMenuButton);
    return pThis ? new (pThis) GalleryMenuButton : nullptr;
}
// Symbol: ??0CMFCRibbonGalleryMenuButton@@QEAA@IHPEB_WAEAVCMFCToolBarImages@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryMenuButton__QEAA_IHPEB_WAEAVCMFCToolBarImages___Z(
    void* storage, UINT id, int image, LPCWSTR text, CMFCToolBarImages& images) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::CMFCRibbonGalleryMenuButton);
    if (!storage) return nullptr;
    auto* button = new (storage) GalleryMenuButton(id, image, text);
    impl__SetPalette_CMFCRibbonGallery__QEAAXAEAVCMFCToolBarImages___Z(&button->gallery, images);
    return button;
}
// Symbol: ??0CMFCRibbonGalleryMenuButton@@QEAA@IHPEB_WIH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryMenuButton__QEAA_IHPEB_WIH_Z(
    void* storage, UINT id, int image, LPCWSTR text, UINT resource, int width) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::CMFCRibbonGalleryMenuButton);
    return storage ? new (storage) GalleryMenuButton(id, image, text, resource, width) : nullptr;
}
// Symbol: ??1CMFCRibbonGalleryMenuButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonGalleryMenuButton__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<GalleryMenuButton*>(pThis)->GalleryMenuButton::~GalleryMenuButton();
}

// Symbol: ?CommonInit@CMFCRibbonGalleryMenuButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonGalleryMenuButton__IEAAXXZ(void* pThis) {
    if (pThis) static_cast<GalleryMenuButton*>(pThis)->Init();
}

// Symbol: ?CopyFrom@CMFCRibbonGalleryMenuButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGalleryMenuButton__UEAAXAEBVCMFCToolBarButton___Z(
    GalleryMenuButton* self, const CMFCToolBarButton* source) {
    if (self && source) self->GalleryMenuButton::CopyFrom(*source);
}

// Symbol: ?CreateObject@CMFCRibbonGalleryMenuButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonGalleryMenuButton__SAPEAVCObject__XZ() {
    return new GalleryMenuButton;
}

// Symbol: ?CreatePopupMenu@CMFCRibbonGalleryMenuButton@@UEAAPEAVCMFCPopupMenu@@XZ
extern "C" CMFCPopupMenu* MS_ABI impl__CreatePopupMenu_CMFCRibbonGalleryMenuButton__UEAAPEAVCMFCPopupMenu__XZ(
    GalleryMenuButton* self) {
    return self ? self->GalleryMenuButton::CreatePopupMenu() : nullptr;
}

