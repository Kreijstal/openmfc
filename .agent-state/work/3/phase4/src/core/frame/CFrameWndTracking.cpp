// Tracking of menu commands, and the notifications about the menu bar.
#define OPENMFC_APPCORE_IMPL
#include "detail/WindowMessageSupport.h"
#include "detail/FrameAccessSupport.h"

int CFrameWnd::IsTracking() {
    // The idle text and that of the help mode belong to no command.
    const UINT id = GetTrackingID();
    return id && id != 0xe001 /* AFX_IDS_IDLEMESSAGE */ && id != 0xe002 /* AFX_IDS_HELPMODEMESSAGE */;
}

// Symbol: ?IsTracking@CFrameWnd@@QEAAHXZ
extern "C" BOOL MS_ABI impl__IsTracking_CFrameWnd__QEAAHXZ(CFrameWnd* self) {
    return self->IsTracking();
}

void CFrameWnd::OnShowMenuBar() {}
void CFrameWnd::OnHideMenuBar() {}
// Symbol: ?OnShowMenuBar@CFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowMenuBar_CFrameWnd__MEAAXXZ(CFrameWnd* self) {
    OpenMfcCFrameWndAccess::Show(self);
}
// Symbol: ?OnHideMenuBar@CFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__OnHideMenuBar_CFrameWnd__MEAAXXZ(CFrameWnd* self) {
    OpenMfcCFrameWndAccess::Hide(self);
}
