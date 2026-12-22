// Right-aligned system command glyphs on a maximized MDI menu bar.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"

CMFCToolBarMenuButtonsButton::CMFCToolBarMenuButtonsButton() : m_uiSystemCommand(0) {}
CMFCToolBarMenuButtonsButton::CMFCToolBarMenuButtonsButton(UINT command) : m_uiSystemCommand(command) {}
CMFCToolBarMenuButtonsButton::~CMFCToolBarMenuButtonsButton() = default;

void CMFCToolBarMenuButtonsButton::CopyFrom(const CMFCToolBarButton& source) {
    CMFCToolBarButton::CopyFrom(source);
    if (source.IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButtonsButton)))
        m_uiSystemCommand = static_cast<const CMFCToolBarMenuButtonsButton&>(source).m_uiSystemCommand;
}

SIZE CMFCToolBarMenuButtonsButton::OnCalculateSize(CDC*, const CSize&, BOOL) {
    return {::GetSystemMetrics(SM_CXMENUSIZE), ::GetSystemMetrics(SM_CYMENUSIZE)};
}

void CMFCToolBarMenuButtonsButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages*,
                                        BOOL, BOOL, BOOL hot, BOOL, BOOL) {
    if (auto* manager = CMFCVisualManager::GetInstance())
        manager->OnDrawMenuSystemButton(dc, bounds, m_uiSystemCommand, m_nStyle, hot);
}

// SDK export adapters
// Symbol: ??0CMFCToolBarMenuButtonsButton@@QEAA@XZ
extern "C" CMFCToolBarMenuButtonsButton* MS_ABI impl___0CMFCToolBarMenuButtonsButton__QEAA_XZ(CMFCToolBarMenuButtonsButton* self) {
    return new (self) CMFCToolBarMenuButtonsButton();
}
// Symbol: ??1CMFCToolBarMenuButtonsButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarMenuButtonsButton__UEAA_XZ(CMFCToolBarMenuButtonsButton* self) {
    self->CMFCToolBarMenuButtonsButton::~CMFCToolBarMenuButtonsButton();
}
// Symbol: ??0CMFCToolBarMenuButtonsButton@@QEAA@I@Z
extern "C" CMFCToolBarMenuButtonsButton* MS_ABI impl___0CMFCToolBarMenuButtonsButton__QEAA_I_Z(
    CMFCToolBarMenuButtonsButton* self, UINT command) {
    return new (self) CMFCToolBarMenuButtonsButton(command);
}
// Symbol: ?CopyFrom@CMFCToolBarMenuButtonsButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarMenuButtonsButton__UEAAXAEBVCMFCToolBarButton___Z(
    CMFCToolBarMenuButtonsButton* self, const CMFCToolBarButton& source) {
    self->CMFCToolBarMenuButtonsButton::CopyFrom(source);
}
// Symbol: ?OnDraw@CMFCToolBarMenuButtonsButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarMenuButtonsButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarMenuButtonsButton* self, CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
    BOOL horizontal, BOOL customize, BOOL hot, BOOL border, BOOL gray) {
    self->CMFCToolBarMenuButtonsButton::OnDraw(dc, bounds, images, horizontal, customize, hot, border, gray);
}
// Symbol: ?OnCalculateSize@CMFCToolBarMenuButtonsButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarMenuButtonsButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCToolBarMenuButtonsButton* self, SIZE* out, CDC* dc, const CSize& size, BOOL horizontal) {
    *out = self->CMFCToolBarMenuButtonsButton::OnCalculateSize(dc, size, horizontal);
    return out;
}
