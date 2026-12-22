// CButton — OpenMFC implementation.
// Sources: ctrl_ownerdraw.cpp, ctrlcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlOwnerdrawSupport.h"
#include "detail/CtrlcoreSupport.h"

// Symbol: ?DrawItem@CButton@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CButton* pThis, DRAWITEMSTRUCT* pDraw) {
    (void)pThis;
    FillOwnerDrawItem(pDraw);
}
// Symbol: ?GetRuntimeClass@CButton@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CButton__UEBAPEAUCRuntimeClass__XZ(const CButton* pThis) {
    return CButton::GetThisClass();
}
// Symbol: ?GetThisClass@CButton@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CButton__SAPEAUCRuntimeClass__XZ() {
    return CButton::GetThisClass();
}
// Symbol: ?OnChildNotify@CButton@@MEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnChildNotify_CButton__MEAAHI_K_JPEA_J_Z(
    CButton* pThis, UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult) {
    if (message != WM_DRAWITEM) return pThis->CWnd::OnChildNotify(message, wParam, lParam, pResult);
    pThis->DrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(lParam));
    return TRUE;
}
// MSVC symbol aliases for Create methods
