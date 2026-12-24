// CMFCPrintPreviewToolBar: the toolbar of CPreviewViewEx.
#define OPENMFC_APPCORE_IMPL
#include "detail/PreviewViewEx.h"

extern "C" void MS_ABI impl__OnDestroy_CMFCToolBar__IEAAXXZ(CMFCToolBar*);

// Symbol: ?OnContextMenu@CMFCPrintPreviewToolBar@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CMFCPrintPreviewToolBar__IEAAXPEAVCWnd__VCPoint___Z(
    CMFCPrintPreviewToolBar*, CWnd*, CPoint) {
    // The menu of the other toolbars offers to customize them. This one is fixed.
}
// Symbol: ?OnDestroy@CMFCPrintPreviewToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCPrintPreviewToolBar__IEAAXXZ(CMFCPrintPreviewToolBar* self) {
    impl__OnDestroy_CMFCToolBar__IEAAXXZ(self);
}
// Symbol: ?OnToolHitTest@CMFCPrintPreviewToolBar@@MEBA_JVCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" long long MS_ABI impl__OnToolHitTest_CMFCPrintPreviewToolBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const CMFCPrintPreviewToolBar* self, CPoint point, TOOLINFOW* info) {
    return self->CMFCPrintPreviewToolBar::OnToolHitTest(point, info);
}
