// CTabView — OpenMFC implementation.
// Sources: collections_strings.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"
#include <cstddef>
#include "detail/OleDialogAbi.h"

extern void* const* OpenMFC_RetailVft_CTabView();
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);

namespace {
// Byte shadow: CView occupies 0xf8 bytes; retail CTabView places m_wndTabs
// there, then m_bIsReady and m_nFirstActiveTab at the offsets below.
struct CTabViewRetailLayout {
    unsigned char cView[0xf8];
    unsigned char wndTabs[0x3d68];
    BOOL isReady;
    int firstActiveTab;
};
static_assert(sizeof(CView) == 0xf8, "retail CView base size");
static_assert(offsetof(CTabViewRetailLayout, wndTabs) == 0xf8, "CTabView m_wndTabs offset");
static_assert(offsetof(CTabViewRetailLayout, isReady) == 0x3e60, "CTabView m_bIsReady offset");
static_assert(offsetof(CTabViewRetailLayout, firstActiveTab) == 0x3e64, "CTabView m_nFirstActiveTab offset");
static_assert(sizeof(CTabViewRetailLayout) == 0x3e68, "CTabView retail allocation size");
}

// Cross-file thunks (definitions located with grep; signatures from the mangled names).
extern "C" void* MS_ABI impl___0CView__IEAA_XZ(void* self);                                   // core/view/CView.cpp
extern "C" void MS_ABI impl___1CWnd__UEAA_XZ(CWnd* pThis);
extern "C" void MS_ABI impl___1CView__UEAA_XZ(CView* pThis);                                  // core/view/CView.cpp
extern "C" int MS_ABI impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(CView* pThis, CREATESTRUCTW* cs); // core/view/CView.cpp
extern "C" void MS_ABI impl__OnInitialUpdate_CView__UEAAXXZ(CView* pThis);                    // core/view/CView.cpp
extern "C" int MS_ABI impl__OnMouseActivate_CView__IEAAHPEAVCWnd__II_Z(CView*, CWnd*, unsigned int, unsigned int); // core/view/CView.cpp
extern "C" void MS_ABI impl__OnActivateView_CView__MEAAXHPEAV1_0_Z(
    CView* pThis, int bActivate, CView* pActivateView, CView* pDeactiveView);                // core/view/CView.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CView__SAPEAUCRuntimeClass__XZ();
extern "C" LONGLONG MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* self);                         // core/window
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
    CWnd* self, const CWnd* after, int x, int y, int cx, int cy, UINT flags);               // core/window/CWndPositioning.cpp
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd); // featurepack/CMFC_misc_stubs.cpp
extern "C" void MS_ABI impl__SetActiveView_CFrameWnd__QEAAXPEAVCView__H_Z(CFrameWnd* self, CView* view, BOOL notify); // core/frame/CFrameWndViews.cpp
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" int MS_ABI impl__IsDerivedFrom_CRuntimeClass__QEBAHPEBU1__Z(const CRuntimeClass* self, const CRuntimeClass* base);
extern "C" CObject* MS_ABI impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(CRuntimeClass* type); // core/runtime/RuntimeClassFactory.cpp
extern "C" void MS_ABI impl__AddView_CDocument__QEAAXPEAVCView___Z(CDocument* pThis, CView* pView);   // core/doc/Thunks.cpp
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
// featurepack/tabs
extern "C" void* MS_ABI impl___0CMFCTabCtrl__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCTabCtrl__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__Create_CMFCTabCtrl__QEAAHW4Style_1_AEBUtagRECT__PEAVCWnd__IW4Location_CMFCBaseTabCtrl__H_Z(
    CMFCTabCtrl* pThis, int style, const RECT* pRect, CWnd* pParentWnd, unsigned int nID, int location, int bCloseBtn);
extern "C" void MS_ABI impl__SetTabBorderSize_CMFCBaseTabCtrl__UEAAXHH_Z(CMFCBaseTabCtrl* pThis, int nSize, int bRepaint);
extern "C" CWnd* MS_ABI impl__GetTabWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z(const CMFCBaseTabCtrl* pThis, int iTab);
extern "C" void MS_ABI impl__InsertTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__PEB_WHIH_Z(
    CMFCBaseTabCtrl* pThis, CWnd* window, const wchar_t* label, int index, UINT image, int detachable);
extern "C" int MS_ABI impl__RemoveTab_CMFCBaseTabCtrl__UEAAHHH_Z(CMFCBaseTabCtrl* pThis, int iTab, int bRecalcLayout);
extern "C" int MS_ABI impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z(CMFCTabCtrl* pThis, int iTab);
extern "C" void MS_ABI impl__OnDraw_CMFCTabCtrl__UEAAXPEAVCDC___Z(CMFCTabCtrl* pThis, CDC* pDC);

extern "C" IMAGE_DOS_HEADER __ImageBase;

// Retail CTabView (afxtabview.h; mfc140u ctor RVA 0x13d100):
//   CView base [0, 0xf8), CMFCTabCtrl m_wndTabs +0xf8, BOOL m_bIsReady +0x3e60,
//   int m_nFirstActiveTab +0x3e64; sizeof 0x3e68.
// Retail CTabView vftable (0x180312ce8) slots used here:
//   +0x378 OnActivateView(CView*) (base: inline empty, folded to 0x27d0 `ret`)
//   +0x380 IsScrollBar() const    (base: inline `return FALSE`, folded to 0x71e0)
// CMFCTabCtrl vftable (0x1803125d0) slots retail calls on m_wndTabs: +0x338 InsertTab,
// +0x340 RemoveTab, +0x368 GetTabsNum (inline, reads +0x150), +0x370 GetTabWnd,
// +0x428 GetActiveTab (inline, reads +0x154), +0x438 SetActiveTab, +0x498 SetTabBorderSize,
// +0x5c0 OnDraw. m_wndTabs is always exactly a CMFCTabCtrl, so those resolve to the
// CMFCTabCtrl/CMFCBaseTabCtrl bodies, reached here through their thunks / OpenMFC methods.
namespace {
constexpr std::size_t kOffTabs = 0xf8;
constexpr std::size_t kOffIsReady = 0x3e60;
constexpr std::size_t kOffFirstActiveTab = 0x3e64;
// Inline CMFCTabCtrl state retail writes directly from CTabView::OnCreate:
//   SetFlatFrame(): m_bFlatFrame at tab+0x3e0 (CTabView +0x4d8);
//   AutoDestroyWindow(FALSE): m_bAutoDestroyWindow at tab+0x1e4 (CTabView +0x2dc).
constexpr std::size_t kTabOffFlatFrame = 0x3e0;
constexpr std::size_t kTabOffAutoDestroyWindow = 0x1e4;
static_assert(sizeof(CMFCTabCtrl) == 0x3d68, "OpenMFC CMFCTabCtrl fills the retail m_wndTabs slot");
static_assert(offsetof(CView, m_pDocument) == 0xe8, "CView::m_pDocument at retail +0xe8");
static_assert(offsetof(CWnd, m_hWnd) == 0x40, "CWnd::m_hWnd at +0x40");
static_assert(offsetof(CFrameWnd, m_pViewActive) == 0x170, "CFrameWnd::m_pViewActive at +0x170");

template <typename T>
inline T& At(void* p, std::size_t off) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(p) + off); }
inline CMFCTabCtrl* Tabs(void* pThis) { return &At<CMFCTabCtrl>(pThis, kOffTabs); }

// Same dispatch scheme as core/frame/CMDIChildWnd.cpp: a client-built object carries
// an MSVC vftable with retail slot numbers; an object built by this DLL carries
// OpenMFC's own vtable, so it gets the retail base behaviour instead.
bool IsOwnObject(const void* pObject) {
    const void* vptr = *static_cast<const void* const*>(pObject);
    if (vptr == OpenMFC_RetailVft_CTabView()) return false;
    const unsigned char* base = reinterpret_cast<const unsigned char*>(&__ImageBase);
    const IMAGE_NT_HEADERS* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
        base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const unsigned char* p = static_cast<const unsigned char*>(vptr);
    return p >= base && p < base + nt->OptionalHeader.SizeOfImage;
}
template <typename Fn>
inline Fn VSlot(const void* pObject, std::size_t byteOff) {
    return reinterpret_cast<Fn>((*static_cast<void* const* const*>(pObject))[byteOff / 8]);
}

// this->IsScrollBar() (CTabView slot +0x380).
BOOL VIsScrollBar(void* pThis) {
    if (IsOwnObject(pThis)) return FALSE;
    return VSlot<BOOL (MS_ABI*)(void*)>(pThis, 0x380)(pThis);
}
// this->OnActivateView(pView) (CTabView slot +0x378).
void VTabOnActivateView(void* pThis, CView* pView) {
    if (IsOwnObject(pThis)) return;
    VSlot<void (MS_ABI*)(void*, CView*)>(pThis, 0x378)(pThis, pView);
}
// pView->OnActivateView(bActivate, a, d) (CView slot +0x330).
void VViewOnActivateView(CView* pView, int bActivate, CView* a, CView* d) {
    if (IsOwnObject(pView)) {
        impl__OnActivateView_CView__MEAAXHPEAV1_0_Z(pView, bActivate, a, d);
        return;
    }
    VSlot<void (MS_ABI*)(void*, int, CView*, CView*)>(pView, 0x330)(pView, bActivate, a, d);
}
// pWnd->Create(...) (CWnd slot +0xb8).
BOOL VCreate(CWnd* pWnd, const wchar_t* cls, const wchar_t* name, DWORD style,
             const RECT& rect, CWnd* parent, UINT id, CCreateContext* ctx) {
    if (IsOwnObject(pWnd)) return pWnd->Create(cls, name, style, rect, parent, id, ctx);
    return VSlot<BOOL (MS_ABI*)(void*, const wchar_t*, const wchar_t*, DWORD, const RECT&, CWnd*, UINT, CCreateContext*)>(
        pWnd, 0xb8)(pWnd, cls, name, style, rect, parent, id, ctx);
}
// CDocument::GetFirstViewPosition / GetNextView (CDocument slots +0xe0 / +0xe8).
void* VGetFirstViewPosition(CDocument* pDoc) {
    if (IsOwnObject(pDoc)) return pDoc->GetFirstViewPosition();
    return VSlot<void* (MS_ABI*)(const void*)>(pDoc, 0xe0)(pDoc);
}
CView* VGetNextView(CDocument* pDoc, void*& pos) {
    if (IsOwnObject(pDoc)) return pDoc->GetNextView(pos);
    return VSlot<CView* (MS_ABI*)(const void*, void*&)>(pDoc, 0xe8)(pDoc, pos);
}
// DYNAMIC_DOWNCAST(CView, pObj)
CView* AsView(CWnd* pWnd) {
    if (pWnd && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pWnd, impl__GetThisClass_CView__SAPEAUCRuntimeClass__XZ()))
        return static_cast<CView*>(pWnd);
    return nullptr;
}
} // namespace

// CTabView::CTabView() -- retail RVA 0x13d100: CView::CView(this); vptr = CTabView
// vftable; m_wndTabs (+0xf8) constructed; m_bIsReady = FALSE; m_nFirstActiveTab = -1.
// Symbol: ??0CTabView@@IEAA@XZ
extern "C" void* MS_ABI impl___0CTabView__IEAA_XZ(void* self) {
    impl___0CView__IEAA_XZ(self);
    *static_cast<void* const**>(self) = OpenMFC_RetailVft_CTabView();
    try {
        impl___0CMFCTabCtrl__QEAA_XZ(Tabs(self));
    } catch (...) {
        impl___1CView__UEAA_XZ(static_cast<CView*>(self));
        impl___1CWnd__UEAA_XZ(static_cast<CWnd*>(self));
        throw;
    }
    At<BOOL>(self, kOffIsReady) = FALSE;
    At<int>(self, kOffFirstActiveTab) = -1;
    return self;
}
// CTabView::~CTabView() -- retail RVA 0x13d1a0: ~CMFCTabCtrl(m_wndTabs), then ~CView.
// Symbol: ??1CTabView@@MEAA@XZ
extern "C" void MS_ABI impl___1CTabView__MEAA_XZ(void* self) {
    *static_cast<void* const**>(self) = OpenMFC_RetailVft_CTabView(); // retail RVA 0x13d1a0
    impl___1CMFCTabCtrl__UEAA_XZ(Tabs(self));
    impl___1CView__UEAA_XZ(static_cast<CView*>(self));
    // The internal CView destructor thunk detaches views; finish its CWnd base lifetime.
    impl___1CWnd__UEAA_XZ(static_cast<CWnd*>(self));
}
// int CTabView::AddView(CRuntimeClass*, const CString&, int iIndex, CCreateContext*)
// Retail RVA 0x13d350: ENSURE(pViewClass && IsDerivedFrom(CView)); pView =
// DYNAMIC_DOWNCAST(CView, CreateObject()); pView->Create(NULL, L"", WS_CHILD|WS_VISIBLE,
// CRect(0,0,0,0), &m_wndTabs, (UINT)-1, pContext) (failure -> -1); if GetDocument()
// does not already list the view, CDocument::AddView(pView); m_wndTabs.InsertTab(pView,
// label, iIndex, (UINT)-1, TRUE); return GetTabsNum() - 1.
// Symbol: ?AddView@CTabView@@QEAAHPEAUCRuntimeClass@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__AddView_CTabView__QEAAHPEAUCRuntimeClass__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HPEAUCCreateContext___Z(
    void* self, CRuntimeClass* runtimeClass, const CString* title, int iIndex, CCreateContext* pContext) {
    if (!runtimeClass ||
        !impl__IsDerivedFrom_CRuntimeClass__QEBAHPEBU1__Z(runtimeClass, impl__GetThisClass_CView__SAPEAUCRuntimeClass__XZ()))
        impl__AfxThrowInvalidArgException__YAXXZ();
    CObject* pObject = impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(runtimeClass);
    CView* pView = (pObject && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                                  pObject, impl__GetThisClass_CView__SAPEAUCRuntimeClass__XZ()))
                       ? static_cast<CView*>(pObject) : nullptr;
    // Retail dereferences pView unconditionally here (ASSERT_VALID only in debug).
    RECT rectEmpty = {0, 0, 0, 0};
    if (!VCreate(pView, nullptr, L"", WS_CHILD | WS_VISIBLE, rectEmpty, Tabs(self), (UINT)-1, pContext))
        return -1;
    CDocument* pDoc = static_cast<CView*>(self)->m_pDocument;
    if (pDoc) {
        BOOL bFound = FALSE;
        for (void* pos = VGetFirstViewPosition(pDoc); !bFound && pos;) {
            if (VGetNextView(pDoc, pos) == pView) bFound = TRUE;
        }
        if (!bFound) impl__AddView_CDocument__QEAAXPEAVCView___Z(pDoc, pView);
    }
    impl__InsertTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__PEB_WHIH_Z(Tabs(self), pView, title->GetString(), iIndex, (UINT)-1, TRUE);
    return Tabs(self)->GetTabsCount() - 1;
}
// int CTabView::FindTab(HWND) const -- retail RVA 0x13d590: index of the tab whose
// window's m_hWnd (NULL for a NULL tab window) equals hWndView, else -1.
// Symbol: ?FindTab@CTabView@@QEBAHPEAUHWND__@@@Z
extern "C" int MS_ABI impl__FindTab_CTabView__QEBAHPEAUHWND_____Z(const void* self, HWND hwnd) {
    CMFCTabCtrl* pTabs = Tabs(const_cast<void*>(self));
    for (int i = 0; i < pTabs->GetTabsCount(); ++i) {
        CWnd* pWnd = impl__GetTabWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z(pTabs, i);
        if ((pWnd ? pWnd->m_hWnd : nullptr) == hwnd) return i;
    }
    return -1;
}
// CView* CTabView::GetActiveView() const -- retail RVA 0x13d660:
// iActive = m_wndTabs.GetActiveTab(); < 0 -> NULL; else DYNAMIC_DOWNCAST(CView, GetTabWnd(iActive)).
// Symbol: ?GetActiveView@CTabView@@QEBAPEAVCView@@XZ
extern "C" CView* MS_ABI impl__GetActiveView_CTabView__QEBAPEAVCView__XZ(const void* self) {
    CMFCTabCtrl* pTabs = Tabs(const_cast<void*>(self));
    int iActive = pTabs->GetActiveTab();
    if (iActive < 0) return nullptr;
    return AsView(impl__GetTabWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z(pTabs, iActive));
}
// BOOL CTabView::SetActiveView(int) -- retail RVA 0x13d640: tail-calls m_wndTabs.SetActiveTab.
// Symbol: ?SetActiveView@CTabView@@QEAAHH@Z
extern "C" int MS_ABI impl__SetActiveView_CTabView__QEAAHH_Z(void* self, int index) {
    return impl__SetActiveTab_CMFCTabCtrl__UEAAHH_Z(Tabs(self), index);
}
// BOOL CTabView::RemoveView(int) -- retail RVA 0x13d620: tail-calls m_wndTabs.RemoveTab(i, TRUE).
// Symbol: ?RemoveView@CTabView@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveView_CTabView__QEAAHH_Z(void* self, int index) {
    return impl__RemoveTab_CMFCBaseTabCtrl__UEAAHHH_Z(Tabs(self), index, TRUE);
}
// Retail RVA 0x13d0b0: allocate 0x3e68 bytes and construct the dynamic view.
// Symbol: ?CreateObject@CTabView@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CTabView__SAPEAVCObject__XZ() {
    void* object = impl___2_YAPEAX_K_Z(sizeof(CTabViewRetailLayout));
    if (!object) return nullptr;
    try {
        return impl___0CTabView__IEAA_XZ(object);
    } catch (...) {
        impl___3_YAXPEAX_Z(object);
        throw;
    }
}

// LRESULT CTabView::OnChangeActiveTab(WPARAM, LPARAM) -- retail RVA 0x13d4d0:
// before m_bIsReady, remember (int)wp in m_nFirstActiveTab; otherwise
// pFrame = AFXGetParentFrame(this); for wp >= 0, pView = DYNAMIC_DOWNCAST(CView,
// m_wndTabs.GetTabWnd(wp)), pFrame->SetActiveView(pView, TRUE), OnActivateView(pView);
// for wp < 0, pFrame->SetActiveView(NULL, TRUE), OnActivateView(NULL). Returns 0.
// Symbol: ?OnChangeActiveTab@CTabView@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeActiveTab_CTabView__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wp, __int64 lp) {
    (void)lp;
    int iTab = static_cast<int>(wp);
    if (!At<BOOL>(pThis, kOffIsReady)) {
        At<int>(pThis, kOffFirstActiveTab) = iTab;
        return 0;
    }
    CFrameWnd* pFrame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(static_cast<CWnd*>(pThis));
    CView* pView = nullptr;
    if (iTab >= 0) pView = AsView(impl__GetTabWnd_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z(Tabs(pThis), iTab));
    impl__SetActiveView_CFrameWnd__QEAAXPEAVCView__H_Z(pFrame, pView, TRUE);
    VTabOnActivateView(pThis, pView);
    return 0;
}

// int CTabView::OnCreate(LPCREATESTRUCT) -- retail RVA 0x13d1e0:
// CView::OnCreate == -1 -> -1; m_wndTabs.Create(IsScrollBar() ? STYLE_FLAT_SHARED_HORZ_SCROLL (2)
// : STYLE_FLAT (1), CRect() empty, this, 1, LOCATION_BOTTOM (0), FALSE) failure -> -1;
// inline SetFlatFrame(): if m_bFlatFrame != TRUE { m_bFlatFrame = TRUE; if tab HWND:
// InvalidateRect(h, NULL, TRUE), UpdateWindow(h) }; SetTabBorderSize(0, TRUE);
// inline AutoDestroyWindow(FALSE); return 0.
// Symbol: ?OnCreate@CTabView@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CTabView__IEAAHPEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW* createStruct) {
    if (impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(static_cast<CView*>(pThis), createStruct) == -1)
        return -1;
    RECT rectDummy;
    ::SetRectEmpty(&rectDummy);
    CMFCTabCtrl* pTabs = Tabs(pThis);
    int style = VIsScrollBar(pThis) ? 2 : 1;
    if (!impl__Create_CMFCTabCtrl__QEAAHW4Style_1_AEBUtagRECT__PEAVCWnd__IW4Location_CMFCBaseTabCtrl__H_Z(
            pTabs, style, &rectDummy, static_cast<CWnd*>(pThis), 1, 0, FALSE))
        return -1;
    if (At<BOOL>(pTabs, kTabOffFlatFrame) != TRUE) {
        At<BOOL>(pTabs, kTabOffFlatFrame) = TRUE;
        if (HWND hTabs = pTabs->m_hWnd) {
            ::InvalidateRect(hTabs, nullptr, TRUE);
            ::UpdateWindow(hTabs);
        }
    }
    impl__SetTabBorderSize_CMFCBaseTabCtrl__UEAAXHH_Z(pTabs, 0, TRUE);
    At<BOOL>(pTabs, kTabOffAutoDestroyWindow) = FALSE;
    return 0;
}

// CTabView::OnDraw -- the export is RVA 0x27d0 (mfc140u), a folded bare `ret`.
// Symbol: ?OnDraw@CTabView@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CTabView__MEAAXPEAVCDC___Z(void* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
}

// void CTabView::OnInitialUpdate() -- retail RVA 0x13d790: CView::OnInitialUpdate();
// m_bIsReady = TRUE; tail-call (non-virtual) OnChangeActiveTab(m_nFirstActiveTab, 0).
// Symbol: ?OnInitialUpdate@CTabView@@UEAAXXZ
extern "C" void MS_ABI impl__OnInitialUpdate_CTabView__UEAAXXZ(void* pThis) {
    impl__OnInitialUpdate_CView__UEAAXXZ(static_cast<CView*>(pThis));
    At<BOOL>(pThis, kOffIsReady) = TRUE;
    impl__OnChangeActiveTab_CTabView__IEAA_J_K_J_Z(
        pThis, static_cast<unsigned __int64>(static_cast<__int64>(At<int>(pThis, kOffFirstActiveTab))), 0);
}

// int CTabView::OnMouseActivate(CWnd*, UINT, UINT) -- retail RVA 0x13d6d0:
// no active view -> CView::OnMouseActivate(...); else nResult = CWnd::Default();
// MA_NOACTIVATE/MA_NOACTIVATEANDEAT (3/4) -> return it; pFrame = AFXGetParentFrame(this);
// if pFrame: hFocus = ::GetFocus(); if pFrame->m_pViewActive == pView && pView->m_hWnd
// != hFocus && !::IsChild(pView->m_hWnd, hFocus) -> pView->OnActivateView(TRUE, pView,
// pView); else pFrame->SetActiveView(pView, TRUE). Returns nResult.
// Symbol: ?OnMouseActivate@CTabView@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CTabView__IEAAHPEAVCWnd__II_Z(void* pThis, CWnd* desktopWnd, unsigned int hitTest, unsigned int message) {
    CView* pView = impl__GetActiveView_CTabView__QEBAPEAVCView__XZ(pThis);
    if (!pView)
        return impl__OnMouseActivate_CView__IEAAHPEAVCWnd__II_Z(static_cast<CView*>(pThis), desktopWnd, hitTest, message);
    int nResult = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis)));
    if (nResult == MA_NOACTIVATE || nResult == MA_NOACTIVATEANDEAT) return nResult;
    CFrameWnd* pFrame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(static_cast<CWnd*>(pThis));
    if (pFrame) {
        CWnd* pActive = pFrame->m_pViewActive;
        HWND hFocus = ::GetFocus();
        if (pActive == pView && pView->m_hWnd != hFocus && !::IsChild(pView->m_hWnd, hFocus))
            VViewOnActivateView(pView, TRUE, pView, pView);
        else
            impl__SetActiveView_CFrameWnd__QEAAXPEAVCView__H_Z(pFrame, pView, TRUE);
    }
    return nResult;
}

// LRESULT CTabView::OnPrintClient(CDC*, UINT) -- retail RVA 0x13d7c0: if (nFlags &
// PRF_CLIENT) { CRect rect; ::GetClientRect(m_hWnd, &rect); m_wndTabs.OnDraw(pDC); } return 0.
// Symbol: ?OnPrintClient@CTabView@@IEAA_JPEAVCDC@@I@Z
extern "C" __int64 MS_ABI impl__OnPrintClient_CTabView__IEAA_JPEAVCDC__I_Z(void* pThis, CDC* pDC, unsigned int flags) {
    if (flags & PRF_CLIENT) {
        RECT rect = {0, 0, 0, 0};
        ::GetClientRect(static_cast<CWnd*>(pThis)->m_hWnd, &rect);
        impl__OnDraw_CMFCTabCtrl__UEAAXPEAVCDC___Z(Tabs(pThis), pDC);
    }
    return 0;
}

// void CTabView::OnSize(UINT, int cx, int cy) -- retail RVA 0x13d2f0: CWnd::Default();
// m_wndTabs.SetWindowPos(NULL, -1, -1, cx + 1, cy + 3, SWP_NOACTIVATE | SWP_NOZORDER).
// Symbol: ?OnSize@CTabView@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CTabView__IEAAXIHH_Z(void* pThis, unsigned int type, int cx, int cy) {
    (void)type;
    impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(Tabs(pThis), nullptr, -1, -1, cx + 1, cy + 3,
                                                SWP_NOACTIVATE | SWP_NOZORDER);
}
