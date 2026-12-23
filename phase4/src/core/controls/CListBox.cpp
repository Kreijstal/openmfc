// CListBox — OpenMFC implementation.
// Sources: ctrl_ownerdraw.cpp, ctrlcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlOwnerdrawSupport.h"
#include "detail/CtrlcoreSupport.h"

extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(LONG);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);

// Symbol: ?CharToItem@CListBox@@UEAAHII@Z
extern "C" int MS_ABI impl__CharToItem_CListBox__UEAAHII_Z(CListBox* pThis, UINT nChar, UINT nIndex) {
    (void)nChar;
    (void)nIndex;
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}
// Symbol: ?CompareItem@CListBox@@UEAAHPEAUtagCOMPAREITEMSTRUCT@@@Z
extern "C" int MS_ABI impl__CompareItem_CListBox__UEAAHPEAUtagCOMPAREITEMSTRUCT___Z(
    CListBox* pThis, COMPAREITEMSTRUCT* pCompare) {
    return pThis ? pThis->CListBox::CompareItem(pCompare) : 0;
}
// Symbol: ?DeleteItem@CListBox@@UEAAXPEAUtagDELETEITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DeleteItem_CListBox__UEAAXPEAUtagDELETEITEMSTRUCT___Z(
    CListBox* pThis, DELETEITEMSTRUCT* pDelete) {
    if (pThis) pThis->CListBox::DeleteItem(pDelete);
}
// Symbol: ?DrawItem@CListBox@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CListBox* pThis, DRAWITEMSTRUCT* pDraw) {
    if (pThis) pThis->CListBox::DrawItem(pDraw);
}
// Symbol: ?GetRuntimeClass@CListBox@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CListBox__UEBAPEAUCRuntimeClass__XZ(const CListBox* pThis) {
    return CListBox::GetThisClass();
}
// Symbol: ?GetThisClass@CListBox@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CListBox__SAPEAUCRuntimeClass__XZ() {
    return CListBox::GetThisClass();
}
// Symbol: ?ItemFromPoint@CListBox@@QEBAIVCPoint@@AEAH@Z
extern "C" UINT MS_ABI impl__ItemFromPoint_CListBox__QEBAIVCPoint__AEAH_Z(
    const CListBox* pThis, CPoint pt, int* pOutside) {
    return (UINT)ListBoxItemFromPoint_CtrlOwnerdraw(pThis ? pThis->m_hWnd : nullptr, pt, pOutside);
}
// Symbol: ?MeasureItem@CListBox@@UEAAXPEAUtagMEASUREITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__MeasureItem_CListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z(
    CListBox* pThis, MEASUREITEMSTRUCT* pMeasure) {
    if (pThis) pThis->CListBox::MeasureItem(pMeasure);
}
BOOL CListBox::OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) {
    LRESULT ignored{};
    if (!result) result = &ignored;
    switch (message) {
    case WM_DRAWITEM:
        DrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(lp));
        break;
    case WM_MEASUREITEM:
        MeasureItem(reinterpret_cast<MEASUREITEMSTRUCT*>(lp));
        break;
    case WM_COMPAREITEM:
        *result = CompareItem(reinterpret_cast<COMPAREITEMSTRUCT*>(lp));
        break;
    case WM_DELETEITEM:
        DeleteItem(reinterpret_cast<DELETEITEMSTRUCT*>(lp));
        break;
    case WM_CHARTOITEM:
        *result = CharToItem(LOWORD(wp), HIWORD(wp));
        break;
    case WM_VKEYTOITEM:
        *result = VKeyToItem(LOWORD(wp), HIWORD(wp));
        break;
    default:
        return CWnd::OnChildNotify(message, wp, lp, result);
    }
    return TRUE;
}

// Symbol: ?OnChildNotify@CListBox@@MEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnChildNotify_CListBox__MEAAHI_K_JPEA_J_Z(
    CListBox* pThis, UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult) {
    return pThis && pThis->CListBox::OnChildNotify(message, wParam, lParam, pResult);
}
// Symbol: ?VKeyToItem@CListBox@@UEAAHII@Z
extern "C" int MS_ABI impl__VKeyToItem_CListBox__UEAAHII_Z(CListBox* pThis, UINT nKey, UINT nIndex) {
    (void)nKey;
    (void)nIndex;
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}
// Symbol: ?GetText@CListBox@@QEBAXHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetText_CListBox__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CListBox* pThis, int nIndex, CString* rString) {
    const LRESULT length = ::SendMessageW(pThis->m_hWnd, LB_GETTEXTLEN, nIndex, 0);
    if (length == LB_ERR) impl__AfxThrowOleException__YAXJ_Z(E_INVALIDARG);
    const LRESULT copied = ::SendMessageW(pThis->m_hWnd, LB_GETTEXT, nIndex,
        reinterpret_cast<LPARAM>(rString->GetBufferSetLength(static_cast<int>(length))));
    rString->ReleaseBuffer(copied == LB_ERR ? 0 : static_cast<int>(copied));
}
