// Globals — OpenMFC implementation.
// Sources: ole_olectors_exports.cpp

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include "detail/ClassTables.h"
#include "detail/RibbonBarElements.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif






// Symbol: ??0CMFCRibbonContextCaption@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonContextCaption__IEAA_XZ(void* self) {
    const openmfc::detail::tables::InstallOnReturn installTable(self, openmfc::detail::tables::of::CMFCRibbonContextCaption);
    return self ? ::new (self) openmfc::ribbon_bar::ContextCaption : nullptr;
}
// Symbol: ??0CMFCRibbonCaptionButton@@IEAA@IPEAUHWND__@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCaptionButton__IEAA_IPEAUHWND_____Z(void* self, unsigned int command, HWND target) {
    const openmfc::detail::tables::InstallOnReturn installTable(self, openmfc::detail::tables::of::CMFCRibbonCaptionButton);
    if (!self) return nullptr;
    auto* button = ::new (self) openmfc::ribbon_bar::CaptionButton;
    button->SetID(command);
    button->target = target;
    return button;
}
