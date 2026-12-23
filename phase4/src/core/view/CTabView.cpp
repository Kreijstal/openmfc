// CTabView owns its tab control. Each child view belongs to the document and
// follows the same window lifetime rules as a view created by CFrameWnd.
#define OPENMFC_APPCORE_IMPL
#include "detail/Other13MsgmapSupport.h"
#include "detail/ViewMessageMap.h"
#include "detail/WindowCreationSupport.h"
#include "openmfc/afxmfc.h"
#include <new>
#include "detail/VirtualCall.h"

extern "C" int MS_ABI impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(CView*, CREATESTRUCTW*);
extern "C" int MS_ABI impl__OnMouseActivate_CView__IEAAHPEAVCWnd__II_Z(CView*, CWnd*, UINT, UINT);
extern "C" int MS_ABI impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z(CMFCTabCtrl*, int);
extern "C" void MS_ABI impl__OnDraw_CMFCTabCtrl__UEAAXPEAVCDC___Z(CMFCTabCtrl*, CDC*);
extern "C" UINT impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA;
extern CRuntimeClass classCTabView;

class CTabView : public CView {
public:
    CRuntimeClass* GetRuntimeClass() const override { return &classCTabView; }
    const AFX_MSGMAP* GetMessageMap() const override { return &classCTabView_msgmap; }
    void OnInitialUpdate() override;
    // The tab control and the contained view paint the entire client area.
    void OnDraw(void*) override {}
    virtual void OnActivateView(CView*) {}
    virtual BOOL IsScrollBar() const { return FALSE; }

    CView* ViewAt(int index) const {
        CWnd* child = index < 0 ? nullptr : m_wndTabs.GetTabWnd(index);
        return child && child->IsKindOf(CView::GetThisClass()) ? static_cast<CView*>(child) : nullptr;
    }

    CMFCTabCtrl m_wndTabs;
    BOOL m_bIsReady = FALSE;
    int m_nFirstActiveTab = -1;
};
static_assert(offsetof(CTabView, m_wndTabs) == 0xf8);
static_assert(offsetof(CTabView, m_bIsReady) == 0x3e60);
static_assert(sizeof(CTabView) == 0x3e68);

// Symbol: ??0CTabView@@IEAA@XZ
extern "C" void* MS_ABI impl___0CTabView__IEAA_XZ(CTabView* self) {
    return new (self) CTabView();
}

// Symbol: ??1CTabView@@MEAA@XZ
extern "C" void MS_ABI impl___1CTabView__MEAA_XZ(CTabView* self) {
    self->CTabView::~CTabView();
}

// Symbol: ?CreateObject@CTabView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CTabView__SAPEAVCObject__XZ() {
    return new CTabView();
}

// Symbol: ?AddView@CTabView@@QEAAHPEAUCRuntimeClass@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__AddView_CTabView__QEAAHPEAUCRuntimeClass__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HPEAUCCreateContext___Z(
    CTabView* self, CRuntimeClass* runtimeClass, const CString* title, int iIndex, CCreateContext* pContext) {
    if (!runtimeClass || !runtimeClass->IsDerivedFrom(CView::GetThisClass()))
        AfxThrowInvalidArgException();
    CObject* object = runtimeClass->CreateObject();
    if (!object || !object->IsKindOf(CView::GetThisClass())) {
        delete object;
        return -1;
    }
    auto* view = static_cast<CView*>(object);
    openmfc::detail::WindowCreationOwner owner(view);
    view->m_bFrameOwnsView = TRUE;
    if (!view->Create(nullptr, L"", WS_CHILD | WS_VISIBLE, RECT{}, &self->m_wndTabs, UINT(-1), pContext))
        return -1;
    owner.Release();

    // OnCreate may already have registered the view through the create context.
    if (CDocument* doc = self->m_pDocument) {
        bool attached = false;
        for (void* pos = doc->GetFirstViewPosition(); pos && !attached;)
            attached = doc->GetNextView(pos) == view;
        if (!attached) doc->AddView(view);
    }
    self->m_wndTabs.InsertTab(view, title->GetString(), iIndex, UINT(-1), TRUE);
    return self->m_wndTabs.GetTabsCount() - 1;
}

// Symbol: ?FindTab@CTabView@@QEBAHPEAUHWND__@@@Z
extern "C" int MS_ABI impl__FindTab_CTabView__QEBAHPEAUHWND_____Z(const CTabView* self, HWND hwnd) {
    for (int i = 0; i < self->m_wndTabs.GetTabsCount(); ++i) {
        CWnd* child = self->m_wndTabs.GetTabWnd(i);
        if ((child ? child->m_hWnd : nullptr) == hwnd) return i;
    }
    return -1;
}

// Symbol: ?GetActiveView@CTabView@@QEBAPEAVCView@@XZ
extern "C" CView* MS_ABI impl__GetActiveView_CTabView__QEBAPEAVCView__XZ(const CTabView* self) {
    return self->ViewAt(self->m_wndTabs.GetActiveTab());
}

// Symbol: ?SetActiveView@CTabView@@QEAAHH@Z
extern "C" int MS_ABI impl__SetActiveView_CTabView__QEAAHH_Z(CTabView* self, int index) {
    return openmfc::detail::Virtual<135>(impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z)(&self->m_wndTabs, index);
}

// Symbol: ?RemoveView@CTabView@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveView_CTabView__QEAAHH_Z(CTabView* self, int index) {
    return self->m_wndTabs.RemoveTab(index, TRUE);
}

// Symbol: ?OnChangeActiveTab@CTabView@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeActiveTab_CTabView__IEAA_J_K_J_Z(CTabView* self, unsigned __int64 wp, __int64 lp) {
    (void)lp;
    int index = static_cast<int>(wp);
    if (!self->m_bIsReady) {
        self->m_nFirstActiveTab = index;
    } else {
        CView* view = self->ViewAt(index);
        if (CFrameWnd* frame = self->GetParentFrame()) frame->SetActiveView(view, TRUE);
        self->OnActivateView(view);
    }
    return 0;
}

// Symbol: ?OnCreate@CTabView@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CTabView__IEAAHPEAUtagCREATESTRUCTW___Z(CTabView* self, CREATESTRUCTW* createStruct) {
    if (impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(self, createStruct) == -1)
        return -1;
    auto& tabs = self->m_wndTabs;
    auto style = self->IsScrollBar() ? CMFCTabCtrl::STYLE_FLAT_SHARED_HORZ_SCROLL : CMFCTabCtrl::STYLE_FLAT;
    if (!tabs.CreateTabs(style, RECT{}, self, 1, CMFCBaseTabCtrl::LOCATION_BOTTOM, FALSE))
        return -1;
    tabs.SetFlatFrame();
    tabs.SetTabBorderSize(0);
    tabs.AutoDestroyWindow(FALSE);
    return 0;
}

// Symbol: ?OnDraw@CTabView@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CTabView__MEAAXPEAVCDC___Z(CTabView* self, CDC* pDC) {
    self->CTabView::OnDraw(pDC);
}

void CTabView::OnInitialUpdate() {
    CView::OnInitialUpdate();
    m_bIsReady = TRUE;
    impl__OnChangeActiveTab_CTabView__IEAA_J_K_J_Z(this, m_nFirstActiveTab, 0);
}

// Symbol: ?OnInitialUpdate@CTabView@@UEAAXXZ
extern "C" void MS_ABI impl__OnInitialUpdate_CTabView__UEAAXXZ(CTabView* self) {
    self->CTabView::OnInitialUpdate();
}

// Symbol: ?OnMouseActivate@CTabView@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CTabView__IEAAHPEAVCWnd__II_Z(CTabView* self, CWnd* desktopWnd, unsigned int hitTest, unsigned int message) {
    CView* view = self->ViewAt(self->m_wndTabs.GetActiveTab());
    if (!view)
        return impl__OnMouseActivate_CView__IEAAHPEAVCWnd__II_Z(self, desktopWnd, hitTest, message);
    int result = static_cast<int>(self->Default());
    if (result == MA_NOACTIVATE || result == MA_NOACTIVATEANDEAT) return result;
    if (CFrameWnd* frame = self->GetParentFrame()) {
        HWND focus = ::GetFocus();
        if (frame->m_pViewActive == view && view->m_hWnd != focus && !::IsChild(view->m_hWnd, focus))
            view->OnActivateView(TRUE, view, view);
        else
            frame->SetActiveView(view, TRUE);
    }
    return result;
}

// Symbol: ?OnPrintClient@CTabView@@IEAA_JPEAVCDC@@I@Z
extern "C" __int64 MS_ABI impl__OnPrintClient_CTabView__IEAA_JPEAVCDC__I_Z(CTabView* self, CDC* pDC, unsigned int flags) {
    if (flags & PRF_CLIENT)
        openmfc::detail::Virtual<184>(impl__OnDraw_CMFCTabCtrl__UEAAXPEAVCDC___Z)(&self->m_wndTabs, pDC);
    return 0;
}

// Symbol: ?OnSize@CTabView@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CTabView__IEAAXIHH_Z(CTabView* self, unsigned int type, int cx, int cy) {
    (void)type;
    self->Default();
    self->m_wndTabs.SetWindowPos(nullptr, -1, -1, cx + 1, cy + 3, SWP_NOACTIVATE | SWP_NOZORDER);
}

namespace openmfc::detail::other13msgmap {
using docview::ViewHandler;
extern const AFX_MSGMAP_ENTRY CTabViewEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, ViewHandler(&impl__OnCreate_CTabView__IEAAHPEAUtagCREATESTRUCTW___Z)},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, ViewHandler(&impl__OnSize_CTabView__IEAAXIHH_Z)},
    {WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_iWww, ViewHandler(&impl__OnMouseActivate_CTabView__IEAAHPEAVCWnd__II_Z)},
    {0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA),
        ViewHandler(&impl__OnChangeActiveTab_CTabView__IEAA_J_K_J_Z)},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_D_u, ViewHandler(&impl__OnPrintClient_CTabView__IEAA_JPEAVCDC__I_Z)},
    {}
};
}
