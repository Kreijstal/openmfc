// CRichEditDoc keeps the rich edit control's object cache in the document list.
#include "detail/RichEditObject.h"
#include <memory>
#include <vector>
#include "detail/CRichEditDocSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include <richedit.h>
#include <richole.h>
#include <cstdlib>
#include "detail/VirtualCall.h"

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

static_assert(sizeof(REOBJECT) == 0x48, "REOBJECT layout");

namespace {

bool IsRichEditItem(const CDocItem* item) {
    return item && (item->IsKindOf(CRichEditCntrItem::GetThisClass()) ||
        item->IsKindOf(impl__GetThisClass_CRichEditCntrItem__SAPEAUCRuntimeClass__XZ()));
}

HWND ViewCtrlHwnd(const CRichEditView* view) {
    return view->GetRichEditCtrl().m_hWnd;
}

IRichEditOle* ViewRichEditOle(const CRichEditView* view) {
    return view->AcquireEditor();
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

// Symbol: ?DeleteContents@CRichEditDoc@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_CRichEditDoc__UEAAXXZ(CRichEditDoc* pThis) {
    impl__DeleteContents_COleDocument__UEAAXXZ(pThis);
    if (auto* view = pThis->GetView()) view->DeleteContents();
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

// Symbol: ?GetView@CRichEditDoc@@UEBAPEAVCRichEditView@@XZ
extern "C" CRichEditView* MS_ABI impl__GetView_CRichEditDoc__UEBAPEAVCRichEditView__XZ(const CRichEditDoc* pThis) {
    if (!pThis) return nullptr;
    for (auto position = pThis->GetFirstViewPosition(); position;) {
        CView* view = pThis->GetNextView(position);
        if (view && view->IsKindOf(impl__GetThisClass_CRichEditView__SAPEAUCRuntimeClass__XZ()))
            return static_cast<CRichEditView*>(view);
    }
    return nullptr;
}

// Symbol: ?IsModified@CRichEditDoc@@UEAAHXZ
extern "C" int MS_ABI impl__IsModified_CRichEditDoc__UEAAHXZ(CRichEditDoc* pThis) {
    // The control knows whether its text has changed.
    auto* view = pThis ? pThis->GetView() : nullptr;
    return view ? static_cast<int>(::SendMessageW(ViewCtrlHwnd(view), EM_GETMODIFY, 0, 0)) : FALSE;
}

// Symbol: ?MarkItemsClear@CRichEditDoc@@IEBAXXZ
extern "C" void MS_ABI impl__MarkItemsClear_CRichEditDoc__IEBAXXZ(const CRichEditDoc* pThis) {
    if (!pThis) return;
    void* pos = reinterpret_cast<void*>(pThis->GetStartPosition());
    while (pos != nullptr) {
        CDocItem* pItem = static_cast<CDocItem*>(
            pThis->GetNextItem(pos));
        if (pItem && IsRichEditItem(pItem)) {
            auto* client = static_cast<CRichEditCntrItem*>(pItem);
            client->m_bMark = client->m_lpObject == nullptr;
        }
    }
}

// Symbol: ?PreCloseFrame@CRichEditDoc@@UEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__PreCloseFrame_CRichEditDoc__UEAAXPEAVCFrameWnd___Z(CRichEditDoc* pThis, CFrameWnd* pFrame) {
    (void)pFrame;
    if (!pThis) return;
    // Servers must finish while the control that shows their objects still exists.
    for (POSITION position = reinterpret_cast<POSITION>(pThis->GetStartPosition()); position;) {
        auto* item = pThis->GetNextClientItem(position);
        if (!item) break;
        if (IsRichEditItem(item)) impl__Close_COleClientItem__QEAAXW4tagOLECLOSE___Z(item, OLECLOSE_SAVEIFDIRTY);
    }
}

// Symbol: ?Serialize@CRichEditDoc@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CRichEditDoc__UEAAXAEAVCArchive___Z(CRichEditDoc* pThis, CArchive& ar) {
    // The text carries its embedded objects with it.
    if (auto* view = pThis->GetView()) view->Serialize(ar);
}

// Symbol: ?SetModifiedFlag@CRichEditDoc@@UEAAXH@Z
extern "C" void MS_ABI impl__SetModifiedFlag_CRichEditDoc__UEAAXH_Z(CRichEditDoc* pThis, int bModified) {
    if (auto* view = pThis->GetView()) ::SendMessageW(ViewCtrlHwnd(view), EM_SETMODIFY, bModified, 0);
}

// Symbol: ?SetPathName@CRichEditDoc@@UEAAXPEB_WH@Z
extern "C" void MS_ABI impl__SetPathName_CRichEditDoc__UEAAXPEB_WH_Z(CRichEditDoc* pThis, const wchar_t* lpszPathName, int bAddToMRU) {
    pThis->COleServerDoc::SetPathName(lpszPathName, bAddToMRU);
}

// Symbol: ?SetTitle@CRichEditDoc@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetTitle_CRichEditDoc__UEAAXPEB_W_Z(CRichEditDoc* pThis, const wchar_t* lpszTitle) {
    pThis->COleServerDoc::SetTitle(lpszTitle);
    auto* view = pThis->GetView();
    if (!view || !::IsWindow(ViewCtrlHwnd(view))) return;
    // Servers show the names of the program and the document in their own windows.
    IRichEditOle* editor = ViewRichEditOle(view);
    if (!editor) return;
    const CWinApp* app = AfxGetApp();
    const std::unique_ptr<char, decltype(&std::free)> program(ToAnsi(app ? app->m_pszAppName : nullptr), &std::free);
    const std::unique_ptr<char, decltype(&std::free)> title(ToAnsi(lpszTitle), &std::free);
    if (program && title) editor->SetHostNames(program.get(), title.get());
    editor->Release();
}

// Symbol: ?UpdateModifiedFlag@CRichEditDoc@@UEAAXXZ
extern "C" void MS_ABI impl__UpdateModifiedFlag_CRichEditDoc__UEAAXXZ(CRichEditDoc* pThis) {
    (void)pThis;
}

// Symbol: ?UpdateObjectCache@CRichEditDoc@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateObjectCache_CRichEditDoc__IEAAXXZ(CRichEditDoc* pThis) {
    if (!pThis) return;
    // GetObject may reenter through an OLE callback and invalidate the cache again.
    pThis->m_bUpdateObjectCache = FALSE;
    auto* view = pThis->GetView();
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
            item = pThis->CreateClientItem(&object);
            if (item) impl__UpdateItemType_COleClientItem__QEAAXXZ(item);
        }
        if (item) item->m_bMark = TRUE;
    }
    editor->Release();
    if (complete) impl__DeleteUnmarkedItems_CRichEditDoc__IEBAXXZ(pThis);
    else pThis->m_bUpdateObjectCache = TRUE;
}
