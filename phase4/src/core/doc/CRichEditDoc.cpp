// CRichEditDoc keeps the rich edit control's object cache in the document list.
#include "detail/RichEditObject.h"
#include <vector>
#include "detail/CRichEditDocSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include <richedit.h>
#include <richole.h>
#include <cstdlib>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Cross-file thunks (each definition located with grep; parameter lists follow
// the mangled names).
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);  // core/runtime/CObject.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CRichEditView__SAPEAUCRuntimeClass__XZ();          // core/view/RuntimeClasses.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CRichEditCntrItem__SAPEAUCRuntimeClass__XZ();      // core/ole/RuntimeClasses.cpp
extern "C" void* MS_ABI impl__GetNextItem_COleDocument__UEBAPEAVCDocItem__AEAPEAU__POSITION___Z(const COleDocument* pThis, void** pPos);  // core/ole/COleDocument.cpp
extern "C" unsigned long MS_ABI impl__GetStyle_CWnd__QEBAKXZ(const CWnd* pThis);                      // core/window/Thunks.cpp
extern "C" void MS_ABI impl__Close_COleClientItem__QEAAXW4tagOLECLOSE___Z(COleClientItem* pThis, tagOLECLOSE dwCloseOption);  // core/ole/Thunks.cpp
extern "C" void MS_ABI impl__UpdateItemType_COleClientItem__QEAAXXZ(COleClientItem* pThis);             // core/ole/COleClientItem.cpp
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();                                       // detail/RegcoreSupport.cpp
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);                    // core/runtime/CCmdTarget.cpp
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);                      // core/runtime/CCmdTarget.cpp
extern "C" void MS_ABI impl__DeleteContents_CRichEditView__UEAAXXZ(CRichEditView* pThis);               // core/view/CRichEditView.cpp
extern "C" void MS_ABI impl__Serialize_CRichEditView__UEAAXAEAVCArchive___Z(CRichEditView* pThis, CArchive& ar);  // core/view/Thunks.cpp
extern "C" void MS_ABI impl__DeleteContents_COleDocument__UEAAXXZ(COleDocument* pThis);                 // core/ole/COleDocument.cpp

// Same-file thunks the bodies below call before their definitions.
extern "C" CRichEditView* MS_ABI impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(const CRichEditDoc* pThis);
extern "C" void* MS_ABI impl__GetStartPosition_CRichEditDoc__UEBAPEAU__POSITION__XZ(const CRichEditDoc* pThis);
extern "C" CRichEditCntrItem* MS_ABI impl__CreateClientItem_CRichEditDoc__UEBAPEAVCRichEditCntrItem__PEAU_reobject___Z(const CRichEditDoc* pThis, REOBJECT* preo);
extern "C" void MS_ABI impl__MarkItemsClear_CRichEditDoc__IEBAXXZ(const CRichEditDoc* pThis);
extern "C" void MS_ABI impl__DeleteUnmarkedItems_CRichEditDoc__IEBAXXZ(const CRichEditDoc* pThis);

// Retail's CReObject ctor (mfc140u 0x283250) stores cbStruct = 0x48.
static_assert(sizeof(REOBJECT) == 0x48, "REOBJECT must match the retail CReObject cbStruct");

namespace {

bool IsRichEditItem(const CDocItem* item) {
    return item && (item->IsKindOf(CRichEditCntrItem::GetThisClass()) ||
        item->IsKindOf(impl__GetThisClass_CRichEditCntrItem__SAPEAUCRuntimeClass__XZ()));
}

HWND ViewCtrlHwnd(const CRichEditView* view) {
    return view->GetRichEditCtrl().m_hWnd;
}

IRichEditOle* ViewRichEditOle(const CRichEditView* view) {
    return view->GetRichEditCtrl().GetIRichEditOle();
}

char* ToAnsi(const wchar_t* lpsz) {
    if (lpsz == nullptr) lpsz = L"";
    int cb = ::WideCharToMultiByte(CP_THREAD_ACP, 0, lpsz, -1, nullptr, 0, nullptr, nullptr);
    if (cb <= 0) cb = 1;
    char* p = static_cast<char*>(std::malloc(static_cast<size_t>(cb)));
    if (p == nullptr) return nullptr;
    p[0] = '\0';
    ::WideCharToMultiByte(CP_THREAD_ACP, 0, lpsz, -1, p, cb, nullptr, nullptr);
    return p;
}

} // namespace

// Symbol: ??0CRichEditDoc@@IEAA@XZ
// CRichEditDoc::CRichEditDoc()
extern "C" void* MS_ABI impl___0CRichEditDoc__IEAA_XZ(void* memory) {
    return new (memory) CRichEditDoc;
}

// Symbol: ?GetInPlaceActiveItem@CRichEditDoc@@UEAAPEAVCOleClientItem@@PEAVCWnd@@@Z
extern "C" void* MS_ABI impl__GetInPlaceActiveItem_CRichEditDoc__UEAAPEAVCOleClientItem__PEAVCWnd___Z(CRichEditDoc* pThis, CWnd* pWnd) {
    return pThis ? pThis->CRichEditDoc::GetInPlaceActiveItem(pWnd) : nullptr;
}
// Symbol: ?GetPrimarySelectedItem@CRichEditDoc@@UEAAPEAVCOleClientItem@@PEAVCView@@@Z
extern "C" void* MS_ABI impl__GetPrimarySelectedItem_CRichEditDoc__UEAAPEAVCOleClientItem__PEAVCView___Z(CRichEditDoc* pThis, CView* pView) {
    return pThis ? pThis->CRichEditDoc::GetPrimarySelectedItem(pView) : nullptr;
}
// Symbol: ?LookupItem@CRichEditDoc@@QEBAPEAVCRichEditCntrItem@@PEAUIOleObject@@@Z
extern "C" void* MS_ABI impl__LookupItem_CRichEditDoc__QEBAPEAVCRichEditCntrItem__PEAUIOleObject___Z(CRichEditDoc* pThis, IOleObject* pOleObject) {
    return pThis ? pThis->LookupItem(pOleObject) : nullptr;
}
// Symbol: ?OnGetEmbeddedItem@CRichEditDoc@@MEAAPEAVCOleServerItem@@XZ
extern "C" COleServerItem* MS_ABI impl__OnGetEmbeddedItem_CRichEditDoc__MEAAPEAVCOleServerItem__XZ(CRichEditDoc* pThis) {
    COleClientItem* item = pThis ? pThis->GetPrimarySelectedItem(nullptr) : nullptr;
    return dynamic_cast<COleServerItem*>(item);
}
static_assert(sizeof(CRichEditDoc) == 0x2a0);
static_assert(offsetof(CRichEditDoc, m_bRTF) == 0x298);

CRichEditDoc::CRichEditDoc() = default;
CRichEditDoc::~CRichEditDoc() = default;

COleClientItem* CRichEditDoc::GetInPlaceActiveItem(CWnd* pWnd) {
    (void)pWnd;
    POSITION pos = reinterpret_cast<POSITION>(GetStartPosition());
    while (COleClientItem* item = GetNextClientItem(pos)) {
        if (item && item->IsInPlaceActive()) {
            return item;
        }
    }
    return nullptr;
}
COleClientItem* CRichEditDoc::GetPrimarySelectedItem(CView* pView) {
    (void)pView;
    COleClientItem* active = GetInPlaceActiveItem(nullptr);
    if (active) {
        return active;
    }

    POSITION pos = reinterpret_cast<POSITION>(GetStartPosition());
    return GetNextClientItem(pos);
}
CRichEditCntrItem* CRichEditDoc::LookupItem(IOleObject* object) const {
    if (!object) return nullptr;
    POSITION pos = reinterpret_cast<POSITION>(GetStartPosition());
    while (auto* item = GetNextClientItem(pos)) {
        if (item->GetObject() == object && IsRichEditItem(item))
            return static_cast<CRichEditCntrItem*>(item);
    }
    return nullptr;
}

// Symbol: ?CreateClientItem@CRichEditDoc@@UEBAPEAVCRichEditCntrItem@@PEAU_reobject@@@Z
extern "C" CRichEditCntrItem* MS_ABI impl__CreateClientItem_CRichEditDoc__UEBAPEAVCRichEditCntrItem__PEAU_reobject___Z(const CRichEditDoc* pThis, REOBJECT* preo) {
    return pThis ? new CRichEditCntrItem(preo, const_cast<CRichEditDoc*>(pThis)) : nullptr;
}

// CRichEditDoc::DeleteContents() -- mfc140u 0x287150:
//     COleServerDoc::DeleteContents();              // mfc140u 0x265960
//     CWaitCursor wait;                             // AfxGetModuleState()->m_pCurrentWinApp->BeginWaitCursor()
//     CRichEditView* pView = GetView();             // vtable slot 107 (+0x358)
//     if (pView != NULL) {
//         pView->DeleteContents();                  // view vtable slot 121 (+0x3c8)
//         ::SendMessage(pView->m_hWnd, EM_SETMODIFY, 0, 0);   // import SendMessageW
//     }
//     // ~CWaitCursor: m_pCurrentWinApp->EndWaitCursor()
// COleServerDoc::DeleteContents (mfc140u 0x265960) first calls
// COleDocument::DeleteContents (mfc140u 0x2541a0: release, unlist and drop
// every COleClientItem), then makes three passes over the COleServerItems
// (InternalAddRef each; delete those with m_bAutoDelete; InternalRelease each).
// Symbol: ?DeleteContents@CRichEditDoc@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_CRichEditDoc__UEAAXXZ(CRichEditDoc* pThis) {
    if (!pThis) return;
    impl__DeleteContents_COleDocument__UEAAXXZ(pThis);
    pThis->m_bUpdateObjectCache = FALSE;
    CWinApp* pApp = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    if (pApp) impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(pApp);
    CRichEditView* pView = impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(pThis);
    if (pView != nullptr) {
        impl__DeleteContents_CRichEditView__UEAAXXZ(pView);
        ::SendMessageW(ViewCtrlHwnd(pView), EM_SETMODIFY, 0, 0);
    }
    if (pApp) impl__EndWaitCursor_CCmdTarget__QEAAXXZ(pApp);
}

// Symbol: ?DeleteUnmarkedItems@CRichEditDoc@@IEBAXXZ
extern "C" void MS_ABI impl__DeleteUnmarkedItems_CRichEditDoc__IEBAXXZ(const CRichEditDoc* pThis) {
    if (!pThis) return;
    // Removing an item changes the document iteration order. Collect first.
    std::vector<CRichEditCntrItem*> victims;
    POSITION pos = reinterpret_cast<POSITION>(pThis->GetStartPosition());
    while (auto* base = pThis->GetNextClientItem(pos)) {
        if (!IsRichEditItem(base)) continue;
        auto* item = static_cast<CRichEditCntrItem*>(base);
        if (!item->m_bMark && !item->m_bLock) victims.push_back(item);
    }
    for (auto* item : victims) delete item;
}

extern "C" void MS_ABI impl__UpdateObjectCache_CRichEditDoc__IEAAXXZ(CRichEditDoc*);

// Symbol: ?GetStartPosition@CRichEditDoc@@UEBAPEAU__POSITION@@XZ
extern "C" void* MS_ABI impl__GetStartPosition_CRichEditDoc__UEBAPEAU__POSITION__XZ(const CRichEditDoc* pThis) {
    if (!pThis) return nullptr;
    if (pThis->m_bUpdateObjectCache)
        impl__UpdateObjectCache_CRichEditDoc__IEAAXXZ(const_cast<CRichEditDoc*>(pThis));
    return reinterpret_cast<void*>(pThis->COleDocument::GetStartPosition());
}

// CRichEditDoc::GetView() const -- mfc140u 0x286c30:
//     POSITION pos = GetFirstViewPosition();        // vtable slot 28 (+0xe0)
//     while (pos != NULL) {
//         CView* pView = GetNextView(pos);          // vtable slot 29 (+0xe8)
//         if (pView->IsKindOf(RUNTIME_CLASS(CRichEditView)))   // CObject::IsKindOf, mfc140u 0x234cf0
//             return (CRichEditView*)pView;
//     }
//     return NULL;
// Symbol: ?GetView@CRichEditDoc@@UEBAPEAVCRichEditView@@XZ
extern "C" CRichEditView* MS_ABI impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(const CRichEditDoc* pThis) {
    if (!pThis) return nullptr;
    void* pos = pThis->GetFirstViewPosition();
    while (pos != nullptr) {
        CView* pView = pThis->GetNextView(pos);
        if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                pView, impl__GetThisClass_CRichEditView__SAPEAUCRuntimeClass__XZ())) {
            return static_cast<CRichEditView*>(pView);
        }
    }
    return nullptr;
}

// CRichEditDoc::IsModified() -- mfc140u 0x286ca0:
//     CRichEditView* pView = GetView();             // vtable slot 107 (+0x358)
//     if (pView == NULL) return FALSE;
//     return (BOOL)::SendMessage(pView->m_hWnd, EM_GETMODIFY, 0, 0);   // tail-jump, import SendMessageW
// Symbol: ?IsModified@CRichEditDoc@@UEAAHXZ
extern "C" int MS_ABI impl__IsModified_CRichEditDoc__UEAAHXZ(CRichEditDoc* pThis) {
    if (!pThis) return FALSE;
    CRichEditView* pView = impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(pThis);
    if (pView == nullptr) return FALSE;
    return static_cast<int>(::SendMessageW(ViewCtrlHwnd(pView), EM_GETMODIFY, 0, 0));
}

// Symbol: ?MarkItemsClear@CRichEditDoc@@IEBAXXZ
extern "C" void MS_ABI impl__MarkItemsClear_CRichEditDoc__IEBAXXZ(const CRichEditDoc* pThis) {
    if (!pThis) return;
    void* pos = reinterpret_cast<void*>(pThis->GetStartPosition());
    while (pos != nullptr) {
        CDocItem* pItem = static_cast<CDocItem*>(
            impl__GetNextItem_COleDocument__UEBAPEAVCDocItem__AEAPEAU__POSITION___Z(pThis, &pos));
        if (pItem && IsRichEditItem(pItem)) {
            auto* client = static_cast<CRichEditCntrItem*>(pItem);
            client->m_bMark = client->m_lpObject == nullptr;
        }
    }
}

// CRichEditDoc::PreCloseFrame(CFrameWnd*) -- mfc140u 0x287200:
//     BOOL bSetRedraw = FALSE;
//     if (pFrame->GetStyle() & WS_VISIBLE) {        // CWnd::GetStyle, mfc140u 0x2a9690
//         ::SendMessage(pFrame->m_hWnd, WM_SETREDRAW, FALSE, 0);   // import SendMessageW
//         bSetRedraw = TRUE;
//     }
//     CRichEditView* pView = GetView();             // vtable slot 107 (+0x358)
//     if (pView != NULL)
//         pView->m_lpRichEditOle->InPlaceDeactivate();   // +0x110, IRichEditOle slot 15
//     POSITION pos = GetStartPosition();            // vtable slot 71 (+0x238)
//     while (pos != NULL) {
//         COleClientItem* pItem = GetNextItemOfKind(pos, RUNTIME_CLASS(COleClientItem));  // mfc140u 0x254120
//         if (pItem == NULL) break;
//         pItem->Close(OLECLOSE_SAVEIFDIRTY);       // mfc140u 0x244630
//     }
//     if (bSetRedraw)
//         ::SendMessage(pFrame->m_hWnd, WM_SETREDRAW, TRUE, 0);
// Retail does not call a base-class PreCloseFrame.  Deviations: a NULL pFrame
// skips the redraw bracket instead of faulting, and IRichEditOle is fetched
// from the control per call (see ViewRichEditOle).
// Symbol: ?PreCloseFrame@CRichEditDoc@@UEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__PreCloseFrame_CRichEditDoc__UEAAXPEAVCFrameWnd___Z(CRichEditDoc* pThis, CFrameWnd* pFrame) {
    if (!pThis) return;
    BOOL bSetRedraw = FALSE;
    if (pFrame != nullptr && (impl__GetStyle_CWnd__QEBAKXZ(pFrame) & WS_VISIBLE)) {
        ::SendMessageW(pFrame->m_hWnd, WM_SETREDRAW, FALSE, 0);
        bSetRedraw = TRUE;
    }
    CRichEditView* pView = impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(pThis);
    if (pView != nullptr) {
        IRichEditOle* pOle = ViewRichEditOle(pView);
        if (pOle != nullptr) {
            pOle->InPlaceDeactivate();
            pOle->Release();
        }
    }
    void* pos = impl__GetStartPosition_CRichEditDoc__UEBAPEAU__POSITION__XZ(pThis);
    while (pos != nullptr) {
        COleClientItem* pItem = pThis->GetNextClientItem(pos);   // GetNextItemOfKind(pos, COleClientItem)
        if (pItem == nullptr) break;
        impl__Close_COleClientItem__QEAAXW4tagOLECLOSE___Z(pItem, OLECLOSE_SAVEIFDIRTY);
    }
    if (bSetRedraw) {
        ::SendMessageW(pFrame->m_hWnd, WM_SETREDRAW, TRUE, 0);
    }
}

// CRichEditDoc::Serialize(CArchive&) -- mfc140u 0x2871c0:
//     CRichEditView* pView = GetView();             // vtable slot 107 (+0x358)
//     if (pView != NULL) pView->Serialize(ar);      // view vtable slot 2 (+0x10)
// No base-class Serialize is called.  The view's Serialize is reached through
// its thunk, which dispatches virtually through OpenMFC's vtable.
// Symbol: ?Serialize@CRichEditDoc@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CRichEditDoc__UEAAXAEAVCArchive___Z(CRichEditDoc* pThis, CArchive& ar) {
    if (!pThis) return;
    CRichEditView* pView = impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(pThis);
    if (pView != nullptr) impl__Serialize_CRichEditView__UEAAXAEAVCArchive___Z(pView, ar);
}

// CRichEditDoc::SetModifiedFlag(BOOL) -- mfc140u 0x286ce0:
//     CRichEditView* pView = GetView();             // vtable slot 107 (+0x358)
//     if (pView != NULL)
//         ::SendMessage(pView->m_hWnd, EM_SETMODIFY, (WPARAM)bModified, 0);  // import SendMessageW
// The document's own modified flag is not touched.
// Symbol: ?SetModifiedFlag@CRichEditDoc@@UEAAXH@Z
extern "C" void MS_ABI impl__SetModifiedFlag_CRichEditDoc__UEAAXH_Z(CRichEditDoc* pThis, int bModified) {
    if (!pThis) return;
    CRichEditView* pView = impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(pThis);
    if (pView != nullptr) {
        ::SendMessageW(ViewCtrlHwnd(pView), EM_SETMODIFY, static_cast<WPARAM>(static_cast<INT_PTR>(bModified)), 0);
    }
}

// CRichEditDoc::SetPathName(LPCTSTR, BOOL) -- mfc140u 0x286d60 is a single
// `jmp` to CDocument::SetPathName (mfc140u 0x21afe0), so
// COleDocument::SetPathName (mfc140u 0x254260) and any other intermediate
// override are not run.
// Symbol: ?SetPathName@CRichEditDoc@@UEAAXPEB_WH@Z
extern "C" void MS_ABI impl__SetPathName_CRichEditDoc__UEAAXPEB_WH_Z(CRichEditDoc* pThis, const wchar_t* lpszPathName, int bAddToMRU) {
    if (!pThis) return;
    pThis->CDocument::SetPathName(lpszPathName, bAddToMRU);
}

// CRichEditDoc::SetTitle(LPCTSTR) -- mfc140u 0x286d70:
//     CDocument::SetTitle(lpszTitle);               // mfc140u 0x21ad60 (called directly)
//     CRichEditView* pView = GetView();             // vtable slot 107 (+0x358)
//     CStringA strApp(AfxGetModuleState()->m_lpszCurrentAppName);   // module state +0x20
//     CStringA strTitle(lpszTitle);
//     pView->m_lpRichEditOle->SetHostNames(strApp, strTitle);      // +0x110, IRichEditOle slot 10
// Retail dereferences pView without a NULL check.  Deviations: no view (or no
// IRichEditOle) skips the SetHostNames call instead of faulting; the app name
// is CWinApp::m_pszAppName, which is what retail's CWinApp::SetCurrentHandles
// copies into the module state (as core/ole/COleDocument.cpp's SetPathName
// also does); the ANSI conversion is ToAnsi above.
// Symbol: ?SetTitle@CRichEditDoc@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetTitle_CRichEditDoc__UEAAXPEB_W_Z(CRichEditDoc* pThis, const wchar_t* lpszTitle) {
    if (!pThis) return;
    pThis->CDocument::SetTitle(lpszTitle);
    CRichEditView* pView = impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(pThis);
    if (pView == nullptr) return;
    IRichEditOle* pOle = ViewRichEditOle(pView);
    if (pOle == nullptr) return;
    CWinApp* pApp = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    char* strApp = ToAnsi(pApp ? pApp->m_pszAppName : nullptr);
    char* strTitle = ToAnsi(lpszTitle);
    if (strApp != nullptr && strTitle != nullptr) pOle->SetHostNames(strApp, strTitle);
    std::free(strApp);
    std::free(strTitle);
    pOle->Release();
}

// CRichEditDoc::UpdateModifiedFlag() -- the export resolves to mfc140u 0x27d0,
// a bare `ret` that the linker shares with other empty bodies (the mfc140u
// symbol map names it ?AddDockSite@CFrameWndEx@@QEAAXXZ).  Retail therefore
// does nothing here -- in particular it does not run COleDocument's
// item-modified scan -- and neither does this body.
// Symbol: ?UpdateModifiedFlag@CRichEditDoc@@UEAAXXZ
extern "C" void MS_ABI impl__UpdateModifiedFlag_CRichEditDoc__UEAAXXZ(CRichEditDoc* pThis) {
    (void)pThis;
}

// Symbol: ?UpdateObjectCache@CRichEditDoc@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateObjectCache_CRichEditDoc__IEAAXXZ(CRichEditDoc* pThis) {
    if (!pThis) return;
    // GetObject may reenter through an OLE callback and invalidate the cache again.
    pThis->m_bUpdateObjectCache = FALSE;
    auto* view = impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(pThis);
    if (!view) return;
    auto* editor = ViewRichEditOle(view);
    if (!editor) return;
    const LONG count = editor->GetObjectCount();
    impl__MarkItemsClear_CRichEditDoc__IEBAXXZ(pThis);
    bool complete = count >= 0;
    for (LONG i = 0; i < count; ++i) {
        CReObject object;
        if (editor->GetObject(i, &object, REO_GETOBJ_ALL_INTERFACES) != S_OK) {
            complete = false;
            continue;
        }
        auto* item = pThis->LookupItem(object.poleobj);
        if (!item) {
            item = impl__CreateClientItem_CRichEditDoc__UEBAPEAVCRichEditCntrItem__PEAU_reobject___Z(pThis, &object);
            if (item) impl__UpdateItemType_COleClientItem__QEAAXXZ(item);
        }
        if (item) item->m_bMark = TRUE;
    }
    editor->Release();
    if (complete) impl__DeleteUnmarkedItems_CRichEditDoc__IEBAXXZ(pThis);
    else pThis->m_bUpdateObjectCache = TRUE;
}
