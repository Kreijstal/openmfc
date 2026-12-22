// CListView — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"
#include "detail/ViewMessageMap.h"

CListView::CListView() : CCtrlView(WC_LISTVIEWW, WS_CHILD | WS_VISIBLE | WS_BORDER) {}
CListCtrl* CListView::GetListCtrl() const {
    return reinterpret_cast<CListCtrl*>(const_cast<CListView*>(this));
}
const AFX_MSGMAP* CListView::GetMessageMap() const { return GetThisMessageMap(); }

// Symbol: ?CreateObject@CListView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CListView__SAPEAVCObject__XZ() {
    return new CListView();
}
// Symbol: ?GetRuntimeClass@CListView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CListView__UEBAPEAUCRuntimeClass__XZ(const CListView*) { return &CListView::classCListView; }
// Symbol: ?GetThisClass@CListView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CListView__SAPEAUCRuntimeClass__XZ() { return &CListView::classCListView; }
// Symbol: ?GetMessageMap@CListView@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CListView__MEBAPEBUAFX_MSGMAP__XZ(const CListView*) { return CListView::GetThisMessageMap(); }
// Symbol: ?GetThisMessageMap@CListView@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CListView__KAPEBUAFX_MSGMAP__XZ() { return CListView::GetThisMessageMap(); }
// Owner-drawn applications override the empty SDK drawing hook.
void CListView::DrawItem(DRAWITEMSTRUCT*) {}

BOOL CListView::OnChildNotify(UINT message, WPARAM w, LPARAM l, LRESULT* result) {
    if (message != WM_DRAWITEM) return CWnd::OnChildNotify(message, w, l, result);
    DrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(l));
    return TRUE;
}
// Symbol: ?DrawItem@CListView@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CListView__UEAAXPEAUtagDRAWITEMSTRUCT___Z(CListView* pThis, DRAWITEMSTRUCT* pDis) {
    pThis->CListView::DrawItem(pDis);
}
// Symbol: ?OnChildNotify@CListView@@MEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnChildNotify_CListView__MEAAHI_K_JPEA_J_Z(CListView* pThis, unsigned int p0, unsigned long long p1, long long p2, long long* p3) {
    if (!pThis) return FALSE;
    return (int)pThis->CListView::OnChildNotify(p0, p1, p2, p3);
}
extern "C" void MS_ABI impl__RemoveImageList_CListView__IEAAXH_Z(CListView*, int);
// Symbol: ?OnNcDestroy@CListView@@QEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CListView__QEAAXXZ(CListView* pThis) {
    for (int type : {LVSIL_NORMAL, LVSIL_SMALL, LVSIL_STATE})
        impl__RemoveImageList_CListView__IEAAXH_Z(pThis, type);
    pThis->CWnd::OnNcDestroy();
}
// Symbol: ?PreCreateWindow@CListView@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CListView__UEAAHAEAUtagCREATESTRUCTW___Z(
    CListView* self, CREATESTRUCTW* cs) {
    return cs && self->CCtrlView::PreCreateWindow(*cs);
}
// Symbol: ?RemoveImageList@CListView@@IEAAXH@Z
extern "C" void MS_ABI impl__RemoveImageList_CListView__IEAAXH_Z(CListView* pThis, int type) {
    if (!pThis || !pThis->m_hWnd) return;
    auto image = ListView_GetImageList(pThis->m_hWnd, type);
    if (image && CImageList::FromHandlePermanent(image))
        ListView_SetImageList(pThis->m_hWnd, nullptr, type);
}

const AFX_MSGMAP* CListView::GetThisMessageMap() {
    static const AFX_MSGMAP_ENTRY entries[] = {
        {WM_NCDESTROY, 0, 0, 0, AfxSig_vv, ViewHandler(&impl__OnNcDestroy_CListView__QEAAXXZ)},
        {}
    };
    static const AFX_MSGMAP map{&CCtrlView::GetThisMessageMap, entries};
    return &map;
}
