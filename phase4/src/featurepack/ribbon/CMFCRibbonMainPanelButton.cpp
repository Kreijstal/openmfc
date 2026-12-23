// CMFCRibbonMainPanelButton — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include "detail/RibbonMainPanel.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

using openmfc::ribbon_bar::MainPanelButton;
namespace rs = openmfc::ribbon_side;
extern "C" CMFCRibbonPanel* MS_ABI impl__GetParentPanel_CMFCRibbonBaseElement__UEBAPEAVCMFCRibbonPanel__XZ(
    CMFCRibbonBaseElement*);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnDrawBorder_CMFCRibbonButton__UEAAXPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC);
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonButton__UEAAKPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC);
extern "C" unsigned long MS_ABI impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCRibbonButton* pButton);

namespace {
bool IsMainPanel(void* pThis) {
    auto* panel = openmfc::detail::Virtual<78>(impl__GetParentPanel_CMFCRibbonBaseElement__UEBAPEAVCMFCRibbonPanel__XZ)(
        static_cast<CMFCRibbonBaseElement*>(pThis));
    return panel && panel->IsKindOf(impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ());
}

} // namespace

// Symbol: ??0CMFCRibbonMainPanelButton@@QEAA@IPEB_WH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonMainPanelButton__QEAA_IPEB_WH_Z(
    void* pThis, UINT id, const wchar_t* text, int image) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonMainPanelButton);
    return pThis ? new (pThis) MainPanelButton(id, text, image, -1) : nullptr;
}
// Symbol: ??0CMFCRibbonMainPanelButton@@QEAA@IPEB_WPEAUHICON__@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonMainPanelButton__QEAA_IPEB_WPEAUHICON_____Z(
    void* pThis, UINT id, const wchar_t* text, HICON icon) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonMainPanelButton);
    return pThis ? new (pThis) MainPanelButton(id, text, icon) : nullptr;
}

// Symbol: ??1CMFCRibbonMainPanelButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonMainPanelButton__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<MainPanelButton*>(pThis)->MainPanelButton::~MainPanelButton();
}

// Symbol: ?CreateObject@CMFCRibbonMainPanelButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonMainPanelButton__SAPEAVCObject__XZ() {
    return new MainPanelButton;
}

// Symbol: ?OnDrawBorder@CMFCRibbonMainPanelButton@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCRibbonMainPanelButton__MEAAXPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC) {
    if (!pThis || !pDC) return;
    if (!IsMainPanel(pThis)) {
        impl__OnDrawBorder_CMFCRibbonButton__UEAAXPEAVCDC___Z(pThis, pDC);
        return;
    }
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager) return;
    if (rs::IsOwnObject(manager)) manager->OnDrawRibbonMainPanelButtonBorder(pDC, pThis);
    else rs::VSlot<void (*)(void*, CDC*, CMFCRibbonButton*)>(manager, 0x4a8)(manager, pDC, pThis);
}

// Symbol: ?OnFillBackground@CMFCRibbonMainPanelButton@@MEAAKPEAVCDC@@@Z
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonMainPanelButton__MEAAKPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC) {
    if (!pThis || !pDC) return CLR_INVALID;
    if (!IsMainPanel(pThis))
        return impl__OnFillBackground_CMFCRibbonButton__UEAAKPEAVCDC___Z(pThis, pDC);
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager) return CLR_INVALID;
    if (rs::IsOwnObject(manager))
        return openmfc::detail::Virtual<148>(impl__OnFillRibbonMainPanelButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z)(
            manager, pDC, pThis);
    return rs::VSlot<COLORREF (*)(void*, CDC*, CMFCRibbonButton*)>(manager, 0x4a0)(manager, pDC, pThis);
}

// Symbol: ??0CMFCRibbonMainPanelButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonMainPanelButton__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonMainPanelButton);
    return pThis ? new (pThis) MainPanelButton : nullptr;
}

namespace openmfc::ribbon_bar {
COLORREF MainPanelButton::OnFillBackground(CDC* dc) {
    return impl__OnFillBackground_CMFCRibbonMainPanelButton__MEAAKPEAVCDC___Z(this, dc);
}

void MainPanelButton::OnDrawBorder(CDC* dc) {
    impl__OnDrawBorder_CMFCRibbonMainPanelButton__MEAAXPEAVCDC___Z(this, dc);
}
}
