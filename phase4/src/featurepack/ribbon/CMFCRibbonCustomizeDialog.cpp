// CMFCRibbonCustomizeDialog owns its toolbar customization page.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/ClassTables.h"

extern "C" void* MS_ABI impl___0CMFCPropertySheet__QEAA_PEB_WPEAVCWnd__I_Z(
    void*, const wchar_t*, CWnd*, UINT);
extern "C" void MS_ABI impl___1CMFCPropertySheet__UEAA_XZ(void*);
extern "C" void MS_ABI impl__AddPage_CMFCPropertySheet__QEAAXPEAVCPropertyPage___Z(
    void*, CPropertyPage*);
CPropertyPage* OpenMfcNewRibbonCustomizePage(CMFCRibbonBar*);

namespace {
struct CustomizeDialog {
    alignas(8) BYTE sheet[0x7230];
    CPropertyPage* page;
};
static_assert(offsetof(CustomizeDialog, page) == 0x7230);
static_assert(sizeof(CustomizeDialog) == 0x7238);
} // namespace

// Symbol: ??0CMFCRibbonCustomizeDialog@@QEAA@PEAVCWnd@@PEAVCMFCRibbonBar@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCustomizeDialog__QEAA_PEAVCWnd__PEAVCMFCRibbonBar___Z(
    CustomizeDialog* self, CWnd* owner, CMFCRibbonBar* ribbon) {
    const openmfc::detail::tables::InstallOnReturn installTable(self, openmfc::detail::tables::of::CMFCRibbonCustomizeDialog);
    if (!self) return nullptr;
    auto page = std::unique_ptr<CPropertyPage>(OpenMfcNewRibbonCustomizePage(ribbon));
    impl___0CMFCPropertySheet__QEAA_PEB_WPEAVCWnd__I_Z(self->sheet, L"Customize", owner, 0);
    impl__AddPage_CMFCPropertySheet__QEAAXPEAVCPropertyPage___Z(self->sheet, page.get());
    self->page = page.release();
    return self;
}

// Symbol: ??1CMFCRibbonCustomizeDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCustomizeDialog__UEAA_XZ(CustomizeDialog* self) {
    if (!self) return;
    delete self->page;
    self->page = nullptr;
    impl___1CMFCPropertySheet__UEAA_XZ(self->sheet);
}

INT_PTR OpenMfcCustomizeRibbon(CMFCRibbonBar* ribbon, CWnd* owner) {
    auto dialog = std::make_unique<CustomizeDialog>();
    impl___0CMFCRibbonCustomizeDialog__QEAA_PEAVCWnd__PEAVCMFCRibbonBar___Z(dialog.get(), owner, ribbon);
    auto* sheet = reinterpret_cast<CPropertySheet*>(dialog->sheet);
    const auto result = sheet->DoModal();
    impl___1CMFCRibbonCustomizeDialog__UEAA_XZ(dialog.get());
    return result;
}
