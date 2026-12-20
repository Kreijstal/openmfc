// CTreeView — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"
#include "detail/ViewMessageMap.h"

CTreeView::CTreeView() : CCtrlView(WC_TREEVIEWW, WS_CHILD | WS_VISIBLE | WS_BORDER) {}
CTreeCtrl* CTreeView::GetTreeCtrl() const {
    return reinterpret_cast<CTreeCtrl*>(const_cast<CTreeView*>(this));
}
const AFX_MSGMAP* CTreeView::GetMessageMap() const { return GetThisMessageMap(); }

// Symbol: ?CreateObject@CTreeView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CTreeView__SAPEAVCObject__XZ() {
    return new CTreeView();
}
// Symbol: ?GetRuntimeClass@CTreeView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CTreeView__UEBAPEAUCRuntimeClass__XZ(const CTreeView*) { return &CTreeView::classCTreeView; }
// Symbol: ?GetThisClass@CTreeView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CTreeView__SAPEAUCRuntimeClass__XZ() { return &CTreeView::classCTreeView; }
// Symbol: ?GetMessageMap@CTreeView@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CTreeView__MEBAPEBUAFX_MSGMAP__XZ(const CTreeView*) { return CTreeView::GetThisMessageMap(); }
// Symbol: ?GetThisMessageMap@CTreeView@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CTreeView__KAPEBUAFX_MSGMAP__XZ() { return CTreeView::GetThisMessageMap(); }
extern "C" void MS_ABI impl__RemoveImageList_CTreeView__IEAAXH_Z(CTreeView*, int);
extern "C" void MS_ABI impl__OnDestroy_CView__IEAAXXZ(CView*);
// Symbol: ?OnDestroy@CTreeView@@QEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CTreeView__QEAAXXZ(CTreeView* pThis) {
    impl__RemoveImageList_CTreeView__IEAAXH_Z(pThis, TVSIL_NORMAL);
    impl__RemoveImageList_CTreeView__IEAAXH_Z(pThis, TVSIL_STATE);
    impl__OnDestroy_CView__IEAAXXZ(pThis);
}
// Symbol: ?PreCreateWindow@CTreeView@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CTreeView__UEAAHAEAUtagCREATESTRUCTW___Z(
    CTreeView* self, CREATESTRUCTW* cs) {
    return cs && self->CCtrlView::PreCreateWindow(*cs);
}
// Symbol: ?RemoveImageList@CTreeView@@IEAAXH@Z
extern "C" void MS_ABI impl__RemoveImageList_CTreeView__IEAAXH_Z(CTreeView* pThis, int type) {
    if (!pThis || !pThis->m_hWnd) return;
    auto image = TreeView_GetImageList(pThis->m_hWnd, type);
    if (image && CImageList::FromHandlePermanent(image))
        TreeView_SetImageList(pThis->m_hWnd, nullptr, type);
}

const AFX_MSGMAP* CTreeView::GetThisMessageMap() {
    static const AFX_MSGMAP_ENTRY entries[] = {
        {WM_DESTROY, 0, 0, 0, AfxSig_vv, ViewHandler(&impl__OnDestroy_CTreeView__QEAAXXZ)},
        {}
    };
    static const AFX_MSGMAP map{&CCtrlView::GetThisMessageMap, entries};
    return &map;
}
