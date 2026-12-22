// CRichEditView — OpenMFC implementation.
// Sources: global_other-15_impl.cpp, viewrich.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/ViewrichSupport.h"
#include "detail/Other12MsgmapSupport.h"

#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/InterfaceMapsSupport.h"
#include "detail/RichEditObject.h"
#include <oledlg.h>
#include "openmfc/afxwin.h"
#include "openmfc/afxole.h"
#include <richedit.h>
#include <richole.h>
#include "detail/OleClientCreation.h"
#include <memory>
#include <string>
#include <shellapi.h>
#include <cwchar>
#include <new>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---------------------------------------------------------------------------
// Cross-file impl_ helpers (defined in other phase4/src files).
// ---------------------------------------------------------------------------

// CView::OnCreate / CView::OnDestroy (phase4/src/docview.cpp).
extern "C" int MS_ABI impl__DeleteDC_CDC__QEAAHXZ(CDC*);
extern "C" int MS_ABI impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(
    CView* pThis, CREATESTRUCTW* pCreateStruct);
extern "C" void MS_ABI impl__OnDestroy_CView__IEAAXXZ(CView* pThis);

// Static data member CRichEditView::lMaxSize (64 KB, defined in
// phase4/src/gdi_rgn_richeditview_rtti.cpp).
extern "C" unsigned long impl__lMaxSize_CRichEditView__2KA;

// Same-file impl_ helpers.
extern "C" void MS_ABI impl__OnCharEffect_CRichEditView__QEAAXKK_Z(
    CRichEditView* pThis, unsigned long dwMask, unsigned long dwEffect);
extern "C" void MS_ABI impl__OnEditFindReplace_CRichEditView__IEAAXH_Z(
    CRichEditView* pThis, int bFindOnly);
extern "C" CRichEditCntrItem* MS_ABI impl__GetSelectedItem_CRichEditView__QEBAPEAVCRichEditCntrItem__XZ(
    const CRichEditView* pThis);
extern "C" void MS_ABI impl__InsertFileAsObject_CRichEditView__QEAAXPEB_W_Z(
    CRichEditView* pThis, const wchar_t* lpszFileName);
extern "C" int MS_ABI impl__FindTextSimple_CRichEditView__QEAAHPEB_WHHH_Z(
    CRichEditView* pThis, const wchar_t* lpszFind, int bCase, int bWord, int bNext);
extern "C" long MS_ABI impl__FindAndSelect_CRichEditView__QEAAJKAEAU_findtextexw___Z(
    CRichEditView* pThis, unsigned long dwFlags, FINDTEXTEXW* pft);
extern "C" void MS_ABI impl__AdjustDialogPosition_CRichEditView__QEAAXPEAVCDialog___Z(
    CRichEditView* pThis, CDialog* pDlg);
extern "C" int MS_ABI impl__SameAsSelected_CRichEditView__IEAAHPEB_WHH_Z(
    CRichEditView* pThis, const wchar_t* lpszCompare, int bCase, int bWord);
extern "C" void MS_ABI impl__OnParaAlign_CRichEditView__QEAAXG_Z(
    CRichEditView* pThis, unsigned short wAlign);
extern "C" void MS_ABI impl__OnFindNext_CRichEditView__MEAAXPEB_WHHH_Z(
    CRichEditView* pThis, const wchar_t* lpszFind, int bNext, int bCase, int bWord);
extern "C" void MS_ABI impl__OnReplaceSel_CRichEditView__MEAAXPEB_WHHH0_Z(
    CRichEditView* pThis, const wchar_t* lpszFind, int bNext, int bCase, int bWord,
    const wchar_t* lpszReplace);
extern "C" void MS_ABI impl__OnReplaceAll_CRichEditView__MEAAXPEB_W0HH_Z(
    CRichEditView* pThis, const wchar_t* lpszFind, const wchar_t* lpszReplace, int bCase, int bWord);

// Cross-file thunks used by the bodies transcribed below (each definition was
// located with grep before being declared here; the parameter lists are derived
// from the mangled names, not copied from the auto-generated definitions).
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);                     // core/window/Thunks.cpp
extern "C" int MS_ABI impl__AfxInitRichEdit5__YAHXZ();                                    // featurepack/CMFC_misc_stubs.cpp
extern "C" int MS_ABI impl__PreCreateWindow_CCtrlView__MEAAHAEAUtagCREATESTRUCTW___Z(     // core/view/CCtrlView.cpp
    CView* pThis, CREATESTRUCTW* pcs);
extern "C" void MS_ABI impl__GetCharFormat_CFontDialog__QEBAXAEAU_charformatw___Z(        // core/dialog/CFontDialog.cpp
    const CFontDialog* pThis, CHARFORMATW* pcf);
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();                          // detail/RegcoreSupport.cpp
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);       // core/runtime/CCmdTarget.cpp
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);         // core/runtime/CCmdTarget.cpp
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd* pThis, const wchar_t* lpsz); // core/window
extern "C" CRichEditCntrItem* MS_ABI impl__CreateClientItem_CRichEditDoc__UEBAPEAVCRichEditCntrItem__PEAU_reobject___Z(
    const CRichEditDoc* pThis, REOBJECT* preo);                                           // core/doc/CRichEditDoc.cpp
extern "C" void MS_ABI impl__DoPaste_CRichEditView__QEAAXAEAVCOleDataObject__GPEAX_Z(
    CRichEditView* pThis, COleDataObject* pDataObject, unsigned short nFormat, void* hMetaPict);
// MSVC-layout CFile dispatch helpers (core/file/FileDispatch.cpp, declared in
// detail/FilecoreSupport.h): internal code must not use pFile->Read() virtual syntax.
extern "C" unsigned int MS_ABI OpenMFC_File_Read(CFile* pFile, void* pBuf, unsigned int nCount);
extern "C" void MS_ABI OpenMFC_File_Write(CFile* pFile, const void* pBuf, unsigned int nCount);
extern "C" void MS_ABI impl__Flush_CArchive__QEAAXXZ(CArchive* pThis);                    // core/runtime/Thunks.cpp
extern "C" CFontDialog* MS_ABI impl___0CFontDialog__QEAA_PEAUtagLOGFONTW__KPEAVCDC__PEAVCWnd___Z(
    CFontDialog* pThis, LOGFONTW* lpLogFont, unsigned long dwFlags, CDC* pdcPrinter, CWnd* pParentWnd); // core/dialog/CFontDialog.cpp
extern "C" unsigned long MS_ABI impl__FillInLogFont_CFontDialog__QEAAKAEBU_charformatw___Z(
    CFontDialog* pThis, const CHARFORMATW* pcf);                                          // core/dialog/CFontDialog.cpp
extern "C" __int64 MS_ABI impl__DoModal_CFontDialog__UEAA_JXZ(CFontDialog* pThis);       // core/dialog/Thunks.cpp
extern "C" void MS_ABI impl___1CDialog__UEAA_XZ(CDialog* pThis);                          // detail/DlgcoreSupport.cpp
                                           // core/controls/CRichEditCtrl.cpp

namespace {

// Registered clipboard formats.  Retail reads them from the process-wide
// AFX_OLEDATA block (_oleData.cfRichTextFormat / cfRichTextAndObjects, mfc140u
// .data 0x3c3360 / 0x3c3364, identified through CanPaste at 0x285370 which tests
// CF_TEXT, cfRichTextFormat, cfEmbedSource, cfEmbeddedObject, cfFileName,
// cfFileNameW, CF_METAFILEPICT, CF_DIB, CF_BITMAP in the documented MFC order).
// Registered formats are process-global by name, so registering them here is
// equivalent.
inline unsigned short RichTextFormat() {
    static unsigned short cf = (unsigned short)::RegisterClipboardFormatW(L"Rich Text Format");       // CF_RTF
    return cf;
}
inline unsigned short RichTextAndObjectsFormat() {
    static unsigned short cf = (unsigned short)::RegisterClipboardFormatW(L"RichEdit Text and Objects"); // CF_RETEXTOBJ
    return cf;
}

// CWaitCursor: retail's `CWaitCursor wait;` is AfxGetApp()->BeginWaitCursor()
// (through AfxGetModuleState()->m_pCurrentWinApp) with EndWaitCursor in the dtor.
struct WaitCursorScope {
    CWinApp* pApp;
    WaitCursorScope() : pApp(impl__AfxGetApp__YAPEAVCWinApp__XZ()) {
        if (pApp) impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(pApp);
    }
    ~WaitCursorScope() {
        if (pApp) impl__EndWaitCursor_CCmdTarget__QEAAXXZ(pApp);
    }
};

// Modeless dialogs and their last search belong to the UI thread.
struct RichEditFindState {
    std::unique_ptr<CFindReplaceDialog> ownedDialog;
    CFindReplaceDialog* pFindReplaceDlg = nullptr;
    BOOL bFindOnly = FALSE;
    CString strFind;
    CString strReplace;
    BOOL bCase = FALSE;
    BOOL bNext = FALSE;
    BOOL bWord = FALSE;
};
RichEditFindState& FindState() {
    static thread_local RichEditFindState state;
    return state;
}

inline HWND CtrlHwnd(const CRichEditView* pThis) {
    return pThis->m_hWnd;
}
inline LONG CtrlTextLength(const CRichEditView* pThis) {
    return (LONG)::SendMessageW(CtrlHwnd(pThis), WM_GETTEXTLENGTH, 0, 0);
}

}  // namespace

// Symbol: ?GetParaFormatSelection@CRichEditView@@QEAAAEAUPARAFORMAT2@@XZ
extern "C" PARAFORMAT2* MS_ABI impl__GetParaFormatSelection_CRichEditView__QEAAAEAUPARAFORMAT2__XZ(
    CRichEditView* pThis) {
    if (!pThis) {
        return nullptr;
    }
    return &pThis->GetParaFormatSelection();
}
// Symbol: ?GetSelectedItem@CRichEditView@@QEBAPEAVCRichEditCntrItem@@XZ
extern "C" CRichEditCntrItem* MS_ABI impl__GetSelectedItem_CRichEditView__QEBAPEAVCRichEditCntrItem__XZ(
    const CRichEditView* pThis) {
    if (!pThis || !pThis->m_pDocument) return nullptr;
    auto* editor = pThis->AcquireEditor();
    if (!editor) return nullptr;
    CReObject object;
    HRESULT result = editor->GetObject(REO_IOB_SELECTION, &object, REO_GETOBJ_ALL_INTERFACES);
    editor->Release();
    if (result != S_OK || !object.poleobj) return nullptr;
    auto* doc = static_cast<CRichEditDoc*>(pThis->m_pDocument);
    if (auto* item = doc->LookupItem(object.poleobj)) return item;
    return impl__CreateClientItem_CRichEditDoc__UEBAPEAVCRichEditCntrItem__PEAU_reobject___Z(doc, &object);
}
extern "C" long MS_ABI impl__InsertItem_CRichEditView__QEAAJPEAVCRichEditCntrItem___Z(CRichEditView*, CRichEditCntrItem*);

namespace {
std::unique_ptr<CRichEditCntrItem> NewRichItem(CRichEditView* view) {
    auto* doc = static_cast<CRichEditDoc*>(view->m_pDocument);
    return std::unique_ptr<CRichEditCntrItem>(
        impl__CreateClientItem_CRichEditDoc__UEBAPEAVCRichEditCntrItem__PEAU_reobject___Z(doc, nullptr));
}

CRichEditCntrItem* InsertRichItem(CRichEditView* view, std::unique_ptr<CRichEditCntrItem>& item) {
    item->m_bLock = TRUE;
    HRESULT hr = impl__InsertItem_CRichEditView__QEAAJPEAVCRichEditCntrItem___Z(view, item.get());
    item->m_bLock = FALSE;
    if (hr != S_OK) return nullptr;
    static_cast<CRichEditDoc*>(view->m_pDocument)->m_bUpdateObjectCache = TRUE;
    return item.release(); // document manages the item until the object is deleted
}

bool PasteRichText(CRichEditView* view, COleDataObject* source, CLIPFORMAT cf) {
    if (cf != CF_UNICODETEXT && cf != CF_TEXT && cf != RichTextFormat()) return false;
    STGMEDIUM medium{};
    FORMATETC format{cf, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    if (!source->GetData(cf, &medium, &format)) return false;
    struct MediumGuard {
        STGMEDIUM* data;
        ~MediumGuard() { ::ReleaseStgMedium(data); }
    } guard{&medium};
    if (medium.tymed != TYMED_HGLOBAL || !medium.hGlobal) return false;
    auto* bytes = static_cast<const char*>(::GlobalLock(medium.hGlobal));
    if (!bytes) return false;
    struct Unlock { HGLOBAL handle; ~Unlock() { ::GlobalUnlock(handle); } } unlock{medium.hGlobal};
    const SIZE_T size = ::GlobalSize(medium.hGlobal);
    if (cf == CF_UNICODETEXT) {
        auto* text = reinterpret_cast<LPCWSTR>(bytes);
        std::wstring copy(text, wcsnlen(text, size / sizeof(WCHAR)));
        view->GetRichEditCtrl().ReplaceSel(copy.c_str(), TRUE);
    } else if (cf == CF_TEXT) {
        SIZE_T len = strnlen(bytes, size);
        if (len > INT_MAX) return false;
        int n = ::MultiByteToWideChar(CP_ACP, 0, bytes, static_cast<int>(len), nullptr, 0);
        std::wstring text(n, L'\0');
        ::MultiByteToWideChar(CP_ACP, 0, bytes, static_cast<int>(len), text.data(), n);
        view->GetRichEditCtrl().ReplaceSel(text.c_str(), TRUE);
    } else {
        struct Input { const char* next; SIZE_T left; } input{bytes, size};
        EDITSTREAM stream{};
        stream.dwCookie = reinterpret_cast<DWORD_PTR>(&input);
        stream.pfnCallback = [](DWORD_PTR cookie, BYTE* target, LONG count, LONG* read) -> DWORD {
            auto* in = reinterpret_cast<Input*>(cookie);
            *read = in->left < static_cast<SIZE_T>(count) ? static_cast<LONG>(in->left) : count;
            memcpy(target, in->next, *read);
            in->next += *read;
            in->left -= *read;
            return 0;
        };
        view->GetRichEditCtrl().StreamIn(SF_RTF | SFF_SELECTION, stream);
        if (stream.dwError) return false;
    }
    return true;
}
}

// Symbol: ?InsertFileAsObject@CRichEditView@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__InsertFileAsObject_CRichEditView__QEAAXPEB_W_Z(
    CRichEditView* pThis, const wchar_t* lpszFileName) {
    if (!pThis || !pThis->m_pDocument || !lpszFileName || !*lpszFileName) return;
    auto item = NewRichItem(pThis);
    if (!item) return;
    WaitCursorScope wait;
    if (impl__CreateFromFile_COleClientItem__QEAAHPEB_WAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
            item.get(), lpszFileName, CLSID_NULL, OLERENDER_DRAW, 0, nullptr))
        InsertRichItem(pThis, item);
}
// Symbol: ?InsertItem@CRichEditView@@QEAAJPEAVCRichEditCntrItem@@@Z
extern "C" long MS_ABI impl__InsertItem_CRichEditView__QEAAJPEAVCRichEditCntrItem___Z(
    CRichEditView* pThis, CRichEditCntrItem* pItem) {
    if (!pThis || !pItem) return E_INVALIDARG;
    auto* editor = pThis->AcquireEditor();
    if (!editor) return E_NOINTERFACE;
    CReObject object(pItem);
    object.cp = REO_CP_SELECTION;
    HRESULT result = editor->InsertObject(&object);
    editor->Release();
    CHARRANGE range{};
    ::SendMessageW(pThis->m_hWnd, EM_EXGETSEL, 0, reinterpret_cast<LPARAM>(&range));
    range.cpMin = range.cpMax - 1;
    ::SendMessageW(pThis->m_hWnd, EM_EXSETSEL, 0, reinterpret_cast<LPARAM>(&range));
    return result;
}
// Symbol: ?IsRichEditFormat@CRichEditView@@SAHG@Z
extern "C" int MS_ABI impl__IsRichEditFormat_CRichEditView__SAHG_Z(unsigned short cf) {
    return (cf == RichTextFormat() || cf == RichTextAndObjectsFormat() || cf == CF_TEXT) ? 1 : 0;
}
// Symbol: ?IsSelected@CRichEditView@@MEBAHPEBVCObject@@@Z
extern "C" int MS_ABI impl__IsSelected_CRichEditView__MEBAHPEBVCObject___Z(
    const CRichEditView* pThis, const CObject* pObj) {
    if (!pThis) {
        return 0;
    }
    return (impl__GetSelectedItem_CRichEditView__QEBAPEAVCRichEditCntrItem__XZ(pThis) == pObj) ? 1 : 0;
}
// Symbol: ?OnActivateView@CRichEditView@@MEAAXHPEAVCView@@0@Z
extern "C" void MS_ABI impl__OnActivateView_CRichEditView__MEAAXHPEAVCView__0_Z(
    CRichEditView* pThis, int bActivate, CView* pActivateView, CView* pDeactiveView) {
    if (!pThis) return;
    pThis->CView::OnActivateView(bActivate, pActivateView, pDeactiveView);
    if (bActivate && pThis->m_nWordWrapMode == 2) pThis->WrapChanged();
}
// Symbol: ?OnBeginPrinting@CRichEditView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnBeginPrinting_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CRichEditView* pThis, void* pDC, void* pInfo) {
    if (!pThis) return;
    pThis->m_aPageStart.RemoveAll();
    pThis->m_aPageStart.Add(0);
    if (pThis->m_hWnd) ::SendMessageW(pThis->m_hWnd, EM_FORMATRANGE, 0, 0);
}
// Symbol: ?OnCreate@CRichEditView@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CRichEditView__IEAAHPEAUtagCREATESTRUCTW___Z(
    CRichEditView* pThis, CREATESTRUCTW* pCreateStruct) {
    if (!pThis || impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(pThis, pCreateStruct) == -1)
        return -1;
    HWND hwnd = pThis->m_hWnd;
    ::SendMessageW(hwnd, EM_EXLIMITTEXT, 0, impl__lMaxSize_CRichEditView__2KA);
    ::SendMessageW(hwnd, EM_SETEVENTMASK, 0, ENM_CHANGE | ENM_SCROLL | ENM_SELCHANGE);
    ::SendMessageW(hwnd, EM_SETOPTIONS, ECOOP_OR, ECO_AUTOWORDSELECTION);
    pThis->ReleaseEditor();
    pThis->m_lpRichEditOle = pThis->GetRichEditCtrl().GetIRichEditOle();
    if (pThis->m_lpRichEditOle)
        ::SendMessageW(hwnd, EM_SETOLECALLBACK, 0, reinterpret_cast<LPARAM>(&pThis->m_xRichEditOleCallback));
    pThis->WrapChanged();
    return 0;
}
// Symbol: ?OnDestroy@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (!pThis) return;
    auto& state = FindState();
    if (state.pFindReplaceDlg && ::GetParent(state.pFindReplaceDlg->m_hWnd) == pThis->m_hWnd) {
        ::SendMessageW(state.pFindReplaceDlg->m_hWnd, WM_CLOSE, 0, 0);
        state.pFindReplaceDlg = nullptr;
    }
    pThis->ReleaseEditor();
    impl__OnDestroy_CView__IEAAXXZ(pThis);
}
// Symbol: ?OnDevModeChange@CRichEditView@@IEAAXPEA_W@Z
extern "C" void MS_ABI impl__OnDevModeChange_CRichEditView__IEAAXPEA_W_Z(
    CRichEditView* pThis, wchar_t* lpDeviceName) {
    if (!pThis) return;
    HDC dc = lpDeviceName && *lpDeviceName ? ::CreateICW(L"WINSPOOL", lpDeviceName, nullptr, nullptr) : nullptr;
    if (pThis->m_dcTarget.m_hDC) impl__DeleteDC_CDC__QEAAHXZ(&pThis->m_dcTarget);
    if (dc && !pThis->m_dcTarget.Attach(dc)) ::DeleteDC(dc);
    pThis->OnPrinterChanged(pThis->m_dcTarget);
}
// Symbol: ?OnDropFiles@CRichEditView@@IEAAXPEAUHDROP__@@@Z
extern "C" void MS_ABI impl__OnDropFiles_CRichEditView__IEAAXPEAUHDROP_____Z(
    CRichEditView* pThis, HDROP hDropInfo) {
    if (!pThis || !hDropInfo) {
        return;
    }
    CRichEditCtrl& ctrl = pThis->GetRichEditCtrl();
    if (!ctrl.m_hWnd) {
        return;
    }

    // Save the current selection so it can be restored after the drop.
    CHARRANGE saved = {};
    ::SendMessageW(ctrl.m_hWnd, EM_EXGETSEL, 0, (LPARAM)&saved);

    const UINT nFiles = ::DragQueryFileW(hDropInfo, (UINT)-1, nullptr, 0);
    for (UINT i = 0; i < nFiles; ++i) {
        wchar_t szFile[MAX_PATH] = {};
        ::DragQueryFileW(hDropInfo, i, szFile, MAX_PATH);
        impl__InsertFileAsObject_CRichEditView__QEAAXPEB_W_Z(pThis, szFile);
        // Collapse the selection to the end of the inserted object.
        CHARRANGE cr = {};
        ::SendMessageW(ctrl.m_hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
        cr.cpMin = cr.cpMax;
        ::SendMessageW(ctrl.m_hWnd, EM_EXSETSEL, 0, (LPARAM)&cr);
        ::SetFocus(ctrl.m_hWnd);
    }

    // Restore the selection that was active when the drop began.
    ::SendMessageW(ctrl.m_hWnd, EM_EXSETSEL, 0, (LPARAM)&saved);
    ::DragFinish(hDropInfo);
}
// Symbol: ?OnBullet@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnBullet_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (!pThis) {
        return;
    }
    PARAFORMAT2& pf = pThis->GetParaFormatSelection();
    if (pf.dwMask & PFM_NUMBERING) {
        if (pf.wNumbering == PFN_BULLET) {
            // Currently a bullet: turn it off and clear the bullet indents.
            pf.wNumbering = 0;
            pf.dxStartIndent = 0;
            pf.dxOffset = 0;
        } else {
            // Numbered list: switch to a bulleted list.
            pf.wNumbering = PFN_BULLET;
        }
    } else {
        pf.wNumbering = PFN_BULLET;
    }
    if (pf.wNumbering == PFN_BULLET && !pf.dxOffset) pf.dxOffset = pThis->m_nBulletIndent;
    pf.dwMask = PFM_NUMBERING | PFM_STARTINDENT | PFM_OFFSET;
    pThis->SetParaFormat(pf);
}
// Symbol: ?OnCancelEditCntr@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelEditCntr_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (!pThis) return;
    if (auto* editor = pThis->AcquireEditor()) {
        editor->InPlaceDeactivate();
        editor->Release();
    }
}
// Symbol: ?OnCharBold@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnCharBold_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    impl__OnCharEffect_CRichEditView__QEAAXKK_Z(pThis, CFM_BOLD, CFE_BOLD);
}
// Symbol: ?OnCharEffect@CRichEditView@@QEAAXKK@Z
extern "C" void MS_ABI impl__OnCharEffect_CRichEditView__QEAAXKK_Z(
    CRichEditView* pThis, unsigned long dwMask, unsigned long dwEffect) {
    if (!pThis) {
        return;
    }
    CHARFORMAT2W cf = pThis->GetCharFormatSelection();
    DWORD dwOldMask = cf.dwMask;
    if (dwMask & dwOldMask) {
        cf.dwEffects ^= dwEffect;   // currently on: toggle off
    } else {
        cf.dwEffects |= dwEffect;   // currently off: turn on
    }
    cf.dwMask = dwMask;
    pThis->SetCharFormat(cf);
}
// Symbol: ?OnCharItalic@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnCharItalic_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    impl__OnCharEffect_CRichEditView__QEAAXKK_Z(pThis, CFM_ITALIC, CFE_ITALIC);
}
// Symbol: ?OnCharUnderline@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnCharUnderline_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    impl__OnCharEffect_CRichEditView__QEAAXKK_Z(pThis, CFM_UNDERLINE, CFE_UNDERLINE);
}
// Symbol: ?OnColorDefault@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnColorDefault_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (!pThis) {
        return;
    }
    CHARFORMAT2W cf = pThis->GetCharFormatSelection();
    cf.dwMask = CFM_COLOR;
    cf.dwEffects = CFE_AUTOCOLOR;
    pThis->SetCharFormat(cf);
}
// Symbol: ?OnColorPick@CRichEditView@@IEAAXK@Z
extern "C" void MS_ABI impl__OnColorPick_CRichEditView__IEAAXK_Z(
    CRichEditView* pThis, unsigned long cr) {
    if (!pThis) {
        return;
    }
    CHARFORMAT2W cf = pThis->GetCharFormatSelection();
    cf.dwMask = CFM_COLOR;
    cf.dwEffects = 0;
    cf.crTextColor = cr;
    pThis->SetCharFormat(cf);
}
// Symbol: ?OnEditClear@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditClear_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (pThis) {
        pThis->GetRichEditCtrl().Clear();
    }
}
// Symbol: ?OnEditCopy@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditCopy_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (pThis) {
        pThis->GetRichEditCtrl().Copy();
    }
}
// Symbol: ?OnEditCut@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditCut_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (pThis) {
        pThis->GetRichEditCtrl().Cut();
    }
}
// Symbol: ?OnEditFind@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditFind_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    impl__OnEditFindReplace_CRichEditView__IEAAXH_Z(pThis, TRUE);
}
// Symbol: ?OnEditFindReplace@CRichEditView@@IEAAXH@Z
extern "C" void MS_ABI impl__OnEditFindReplace_CRichEditView__IEAAXH_Z(
    CRichEditView* pThis, int bFindOnly) {
    if (!pThis || !pThis->m_hWnd) return;
    auto& state = FindState();
    if (state.pFindReplaceDlg) {
        HWND dialog = state.pFindReplaceDlg->m_hWnd;
        if (state.bFindOnly == bFindOnly && ::IsWindow(dialog)) {
            ::SetActiveWindow(dialog);
            ::ShowWindow(dialog, SW_SHOW);
            return;
        }
        if (::IsWindow(dialog)) ::SendMessageW(dialog, WM_CLOSE, 0, 0);
        state.pFindReplaceDlg = nullptr;
    }
    CString selected = pThis->GetRichEditCtrl().GetSelText();
    if (!selected.IsEmpty() && !wcspbrk(selected.GetString(), L"\r\n")) state.strFind = selected;
    pThis->m_bFirstSearch = TRUE;
    state.bFindOnly = bFindOnly;
    DWORD flags = FR_DOWN | (state.bCase ? FR_MATCHCASE : 0) | (state.bWord ? FR_WHOLEWORD : 0);
    auto* dialog = new CFindReplaceDialog;
    if (!dialog->Create(bFindOnly, state.strFind, state.strReplace, flags, pThis)) {
        delete dialog;
        return;
    }
    state.ownedDialog.reset(dialog);
    state.pFindReplaceDlg = dialog;
    impl__AdjustDialogPosition_CRichEditView__QEAAXPEAVCDialog___Z(pThis, dialog);
}
// Symbol: ?OnEditPaste@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditPaste_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (pThis) {
        pThis->GetRichEditCtrl().Paste();
    }
}
// Symbol: ?OnEditPasteSpecial@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditPasteSpecial_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (!pThis) return;
    COleDataObject source;
    if (!source.AttachClipboard()) return;
    COlePasteSpecialDialog dialog(PSF_SELECTPASTE, &source, pThis);
    WCHAR rtf[] = L"Formatted Text (RTF)", text[] = L"Unformatted Text";
    auto add = [&dialog](CLIPFORMAT cf, LPWSTR name) {
        FORMATETC format{cf, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        dialog.AddFormat(format, name, name, OLEUIPASTE_PASTEONLY);
    };
    add(RichTextFormat(), rtf);
    add(CF_UNICODETEXT, text);
    add(CF_TEXT, text);
    dialog.AddStandardFormats();
    if (dialog.DoModal() != IDOK) return;
    auto& ps = dialog.m_ps;
    if (ps.nSelectedIndex < 0 || ps.nSelectedIndex >= ps.cPasteEntries) return;
    CLIPFORMAT cf = ps.arrPasteEntries[ps.nSelectedIndex].fmtetc.cfFormat;
    pThis->m_nPasteType = dialog.GetSelectionType();
    struct RestorePasteType {
        CRichEditView* view;
        ~RestorePasteType() { view->m_nPasteType = 0; }
    } restore{pThis};
    if (pThis->m_nPasteType == COlePasteSpecialDialog::pasteOther)
        PasteRichText(pThis, &source, cf);
    else if (pThis->m_pDocument) {
        auto item = NewRichItem(pThis);
        if (item && dialog.CreateItem(item.get())) InsertRichItem(pThis, item);
    }
}
// Symbol: ?OnEditProperties@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditProperties_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (auto* item = impl__GetSelectedItem_CRichEditView__QEBAPEAVCRichEditCntrItem__XZ(pThis)) {
        COlePropertiesDialog dialog(item, 10, 500, pThis);
        dialog.DoModal();
    }
}
// Symbol: ?OnEditRedo@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditRedo_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (pThis) {
        pThis->GetRichEditCtrl().Redo();
    }
}
// Symbol: ?OnEditRepeat@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditRepeat_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (!pThis) return;
    auto& state = FindState();
    if (state.strFind.IsEmpty()) impl__OnEditFindReplace_CRichEditView__IEAAXH_Z(pThis, TRUE);
    else pThis->OnFindNext(state.strFind, state.bNext, state.bCase, state.bWord);
}
// Symbol: ?DoPaste@CRichEditView@@QEAAXAEAVCOleDataObject@@GPEAX@Z
extern "C" void MS_ABI impl__DoPaste_CRichEditView__QEAAXAEAVCOleDataObject__GPEAX_Z(
    CRichEditView* pThis, COleDataObject* pDataObject, unsigned short nFormat, void* meta) {
    if (!pThis || !pDataObject) return;
    if (!nFormat && !pThis->m_nPasteType) {
        for (auto cf : {RichTextFormat(), static_cast<CLIPFORMAT>(CF_UNICODETEXT), static_cast<CLIPFORMAT>(CF_TEXT)}) {
            if (pDataObject->IsDataAvailable(cf) && PasteRichText(pThis, pDataObject, cf)) return;
        }
    }
    if (PasteRichText(pThis, pDataObject, nFormat) || !pThis->m_pDocument) return;
    auto item = NewRichItem(pThis);
    if (!item) return;
    BOOL created;
    if (pThis->m_nPasteType == COlePasteSpecialDialog::pasteLink) {
        created = impl__CreateLinkFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
            item.get(), pDataObject, OLERENDER_DRAW, 0, nullptr);
    } else if (nFormat == CF_METAFILEPICT || nFormat == CF_BITMAP || nFormat == CF_DIB || nFormat == CF_ENHMETAFILE) {
        DWORD medium = nFormat == CF_METAFILEPICT ? TYMED_MFPICT : nFormat == CF_BITMAP ? TYMED_GDI
                       : nFormat == CF_DIB ? TYMED_HGLOBAL : TYMED_ENHMF;
        FORMATETC format{nFormat, nullptr, DVASPECT_CONTENT, -1, medium};
        created = impl__CreateStaticFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
            item.get(), pDataObject, OLERENDER_FORMAT, nFormat, &format);
    } else created = item->CreateFromData(pDataObject);
    if (!created) return;
    if (meta) item->SetIconicMetafile(static_cast<HGLOBAL>(meta));
    InsertRichItem(pThis, item);
}
// Symbol: ?GetContextMenu@CRichEditView@@MEAAPEAUHMENU__@@GPEAUIOleObject@@PEAU_charrange@@@Z
extern "C" HMENU MS_ABI impl__GetContextMenu_CRichEditView__MEAAPEAUHMENU____GPEAUIOleObject__PEAU_charrange___Z(
    CRichEditView* pThis, unsigned short /*nMenuType*/, IOleObject* /*pObject*/, void* /*pRange*/) {
    // Derived views may supply a menu. The base requests the editor's default.
    return nullptr;
}
// Symbol: ?GetWindowContext@CRichEditView@@QEAAJPEAPEAUIOleInPlaceFrame@@PEAPEAUIOleInPlaceUIWindow@@PEAUtagOIFI@@@Z
extern "C" long MS_ABI impl__GetWindowContext_CRichEditView__QEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagOIFI___Z(
    CRichEditView* pThis, IOleInPlaceFrame** ppFrame, IOleInPlaceUIWindow** ppDoc, LPOLEINPLACEFRAMEINFO lpFrameInfo) {
    if (ppFrame) *ppFrame = nullptr;
    if (ppDoc) *ppDoc = nullptr;
    auto* item = impl__GetSelectedItem_CRichEditView__QEBAPEAVCRichEditCntrItem__XZ(pThis);
    if (!item) return E_FAIL;
    item->m_retailTail.m_pView = pThis;
    HRESULT result = item->GetWindowContext(ppFrame, ppDoc, lpFrameInfo);
    item->m_retailTail.m_pView = nullptr;
    return result;
}
// Symbol: ?OnUpdateBullet@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateBullet_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) impl__SetCheck_CCmdUI__UEAAXH_Z(ui, (pThis && (pThis->GetParaFormatSelection().wNumbering & PFN_BULLET)) ? 1 : 0);
}
extern "C" void MS_ABI impl__OnUpdateCharEffect_CRichEditView__QEAAXPEAVCCmdUI__KK_Z(CRichEditView*, CCmdUI*, DWORD, DWORD);
// Symbol: ?OnUpdateCharBold@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateCharBold_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    impl__OnUpdateCharEffect_CRichEditView__QEAAXPEAVCCmdUI__KK_Z(pThis, ui, CFM_BOLD, CFE_BOLD);
}
// Symbol: ?OnUpdateCharEffect@CRichEditView@@QEAAXPEAVCCmdUI@@KK@Z
extern "C" void MS_ABI impl__OnUpdateCharEffect_CRichEditView__QEAAXPEAVCCmdUI__KK_Z(CRichEditView* pThis, CCmdUI* ui, unsigned long dwMask, unsigned long dwEffects) {
    if (!ui || !pThis) return;
    auto& cf = pThis->GetCharFormatSelection();
    impl__SetCheck_CCmdUI__UEAAXH_Z(ui, (cf.dwMask & dwMask) == dwMask ?
        ((cf.dwEffects & dwEffects) == dwEffects ? 1 : 0) : 2);
}
// Symbol: ?OnUpdateCharItalic@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateCharItalic_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    impl__OnUpdateCharEffect_CRichEditView__QEAAXPEAVCCmdUI__KK_Z(pThis, ui, CFM_ITALIC, CFE_ITALIC);
}
// Symbol: ?OnUpdateCharUnderline@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateCharUnderline_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    impl__OnUpdateCharEffect_CRichEditView__QEAAXPEAVCCmdUI__KK_Z(pThis, ui, CFM_UNDERLINE, CFE_UNDERLINE);
}
// Symbol: ?OnUpdateEditPasteSpecial@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditPasteSpecial_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, pThis ? pThis->CanPaste() : FALSE);
}
// Symbol: ?OnUpdateEditProperties@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditProperties_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui,
        impl__GetSelectedItem_CRichEditView__QEBAPEAVCRichEditCntrItem__XZ(pThis) != nullptr);
}
// Symbol: ?OnUpdateEditRedo@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditRedo_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, (pThis && pThis->m_hWnd) ? (BOOL)::SendMessageW(pThis->m_hWnd, EM_CANREDO, 0, 0) : FALSE);
}
// Symbol: ?OnUpdateEditUndo@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditUndo_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, (pThis && pThis->m_hWnd) ? (BOOL)::SendMessageW(pThis->m_hWnd, EM_CANUNDO, 0, 0) : FALSE);
}
// Symbol: ?OnUpdateNeedClip@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNeedClip_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, pThis && pThis->CanPaste());
}
// Symbol: ?OnUpdateNeedFind@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNeedFind_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, !FindState().strFind.IsEmpty());
}
// Symbol: ?OnUpdateNeedSel@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNeedSel_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) {
        DWORD s = 0, e = 0;
        if (pThis && pThis->m_hWnd)
            ::SendMessageW(pThis->m_hWnd, EM_GETSEL, (WPARAM)&s, (LPARAM)&e);
        impl__Enable_CCmdUI__UEAAXH_Z(ui, s != e);
    }
}
// Symbol: ?OnUpdateNeedText@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNeedText_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, pThis && pThis->GetRichEditCtrl().GetTextLength() > 0);
}
// Symbol: ?OnUpdateParaAlign@CRichEditView@@QEAAXPEAVCCmdUI@@G@Z
extern "C" void MS_ABI impl__OnUpdateParaAlign_CRichEditView__QEAAXPEAVCCmdUI__G_Z(CRichEditView* pThis, CCmdUI* ui, unsigned short nAlign) {
    if (ui) impl__SetCheck_CCmdUI__UEAAXH_Z(ui, (pThis && pThis->GetParaFormatSelection().wAlignment == nAlign) ? 1 : 0);
}
// Symbol: ?OnUpdateParaCenter@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateParaCenter_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    impl__OnUpdateParaAlign_CRichEditView__QEAAXPEAVCCmdUI__G_Z(pThis, ui, PFA_CENTER);
}
// Symbol: ?OnUpdateParaLeft@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateParaLeft_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    impl__OnUpdateParaAlign_CRichEditView__QEAAXPEAVCCmdUI__G_Z(pThis, ui, PFA_LEFT);
}
// Symbol: ?OnUpdateParaRight@CRichEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateParaRight_CRichEditView__IEAAXPEAVCCmdUI___Z(CRichEditView* pThis, CCmdUI* ui) {
    impl__OnUpdateParaAlign_CRichEditView__QEAAXPEAVCCmdUI__G_Z(pThis, ui, PFA_RIGHT);
}
CRichEditView::CRichEditView() {
    m_paraformat.cbSize = sizeof(m_paraformat);
    m_charformat.cbSize = sizeof(m_charformat);
}
CRichEditView::~CRichEditView() {
    ReleaseEditor();
}
BOOL CRichEditView::Create(LPCWSTR className, LPCWSTR caption, DWORD style, const RECT& rect,
                           CWnd* parent, UINT id, CCreateContext* context) {
    if (!impl__AfxInitRichEdit5__YAHXZ()) return FALSE;
    return CView::Create(className ? className : m_strClass.GetString(), caption,
                         style, rect, parent, id, context);
}
CRichEditCtrl& CRichEditView::GetRichEditCtrl() const {
    return *reinterpret_cast<CRichEditCtrl*>(const_cast<CRichEditView*>(this));
}
IRichEditOle* CRichEditView::AcquireEditor() const {
    if (!m_lpRichEditOle) return GetRichEditCtrl().GetIRichEditOle();
    m_lpRichEditOle->AddRef();
    return m_lpRichEditOle;
}
void CRichEditView::ReleaseEditor() {
    if (!m_lpRichEditOle) return;
    auto* editor = m_lpRichEditOle;
    m_lpRichEditOle = nullptr;
    editor->InPlaceDeactivate();
    if (::IsWindow(m_hWnd)) ::SendMessageW(m_hWnd, EM_SETOLECALLBACK, 0, 0);
    editor->Release();
}
void CRichEditView::SetCharFormat(const CHARFORMAT2W& cf) {
    GetRichEditCtrl().SetSelectionCharFormat(cf);
    m_bSyncCharFormat = TRUE;
}
void CRichEditView::GetCharFormat(CHARFORMAT2W& cf) const {
    GetRichEditCtrl().GetSelectionCharFormat(cf);
}
BOOL CRichEditView::SetParaFormat(const PARAFORMAT2& pf) {
    m_bSyncParaFormat = TRUE;
    return GetRichEditCtrl().SetParaFormat(pf);
}
void CRichEditView::GetParaFormat(PARAFORMAT2& pf) const {
    GetRichEditCtrl().GetParaFormat(pf);
}
LONG CRichEditView::PrintInsideRect(CDC* pDC, RECT& rectLayout,
                                    LONG nIndexStart, LONG nIndexEnd,
                                    BOOL bOutput) {
    if (!m_hWnd || !pDC || !pDC->m_hDC) return nIndexStart;

    FORMATRANGE fr = {};
    fr.hdc = pDC->m_hDC;
    fr.hdcTarget = pDC->m_hAttribDC ? pDC->m_hAttribDC : pDC->m_hDC;
    fr.rc = rectLayout;
    fr.rcPage = rectLayout;
    fr.chrg.cpMin = nIndexStart;
    fr.chrg.cpMax = nIndexEnd;

    LONG nextIndex = static_cast<LONG>(::SendMessageW(
        m_hWnd, EM_FORMATRANGE, bOutput ? TRUE : FALSE,
        reinterpret_cast<LPARAM>(&fr)));

    rectLayout = fr.rc;
    ::SendMessageW(m_hWnd, EM_FORMATRANGE, 0, 0);
    return nextIndex;
}
LONG CRichEditView::PrintPage(CDC* pDC, LONG nIndexStart, LONG nIndexEnd) {
    if (!pDC) return nIndexStart;

    CRect rcPage = GetPageRect();
    CRect rcPrint = GetPrintRect();

    FORMATRANGE fr = {};
    fr.hdc = pDC->m_hDC;
    fr.hdcTarget = pDC->m_hAttribDC ? pDC->m_hAttribDC : pDC->m_hDC;
    fr.rc = *(RECT*)&rcPrint;
    fr.rcPage = *(RECT*)&rcPage;
    fr.chrg.cpMin = nIndexStart;
    fr.chrg.cpMax = nIndexEnd;

    LONG nNewStart = (LONG)::SendMessageW(m_hWnd, EM_FORMATRANGE, TRUE, (LPARAM)&fr);
    ::SendMessageW(m_hWnd, EM_FORMATRANGE, 0, 0);
    return nNewStart;
}
void CRichEditView::PrintReplaceSel(const wchar_t* lpszNewText, BOOL bCanUndo) {
    GetRichEditCtrl().ReplaceSel(lpszNewText, bCanUndo);
}
BOOL CRichEditView::FindText(const wchar_t* lpszFind, BOOL bNext, BOOL bCase) {
    return FindTextSimple(lpszFind, bNext, bCase);
}
BOOL CRichEditView::FindTextSimple(const wchar_t* find, BOOL down, BOOL match) {
    return impl__FindTextSimple_CRichEditView__QEAAHPEB_WHHH_Z(this, find, match, FALSE, down);
}
int CRichEditView::FindTextW(const wchar_t* find, int match, int word, int down) {
    WaitCursorScope wait;
    return impl__FindTextSimple_CRichEditView__QEAAHPEB_WHHH_Z(this, find, match, word, down);
}
int CRichEditView::CanPaste() const {
    if (m_hWnd && ::SendMessageW(m_hWnd, EM_CANPASTE, 0, 0)) return TRUE;
    const UINT formats[] = {CF_UNICODETEXT, CF_TEXT, RichTextFormat(), RichTextAndObjectsFormat(),
        ::RegisterClipboardFormatW(L"Embed Source"), ::RegisterClipboardFormatW(L"Embedded Object"),
        ::RegisterClipboardFormatW(L"FileName"), ::RegisterClipboardFormatW(L"FileNameW"),
        CF_METAFILEPICT, CF_DIB, CF_BITMAP};
    for (auto format : formats)
        if (::IsClipboardFormatAvailable(format)) return TRUE;
    return FALSE;
}
CHARFORMAT2W& CRichEditView::GetCharFormatSelection() {
    if (m_bSyncCharFormat && m_hWnd) {
        GetRichEditCtrl().GetSelectionCharFormat(m_charformat);
        m_bSyncCharFormat = FALSE;
    }
    return m_charformat;
}
PARAFORMAT2& CRichEditView::GetParaFormatSelection() {
    if (m_bSyncParaFormat && m_hWnd) {
        GetRichEditCtrl().GetParaFormat(m_paraformat);
        m_bSyncParaFormat = FALSE;
    }
    return m_paraformat;
}
void CRichEditView::OnInitialUpdate() {
    CView::OnInitialUpdate();
    // Reset modification flag after initial load
    if (m_hWnd) {
        GetRichEditCtrl().SetModify(FALSE);
    }
}
void CRichEditView::OnDraw(void* pDC) {
    if (pDC && m_hWnd) {
        CRect rcClient;
        ::GetClientRect(m_hWnd, (RECT*)&rcClient);
        FORMATRANGE fr = {};
        fr.hdc = ((CDC*)pDC)->m_hDC;
        fr.hdcTarget = ((CDC*)pDC)->m_hDC;
        fr.rc = *(RECT*)&rcClient;
        fr.rcPage = *(RECT*)&rcClient;
        fr.chrg.cpMin = 0;
        fr.chrg.cpMax = -1;
        ::SendMessageW(m_hWnd, EM_FORMATRANGE, TRUE, (LPARAM)&fr);
        ::SendMessageW(m_hWnd, EM_FORMATRANGE, 0, 0);
    }
}
void CRichEditView::Serialize(CArchive& ar) {
    Stream(ar, FALSE);
}
void CRichEditView::Stream(CArchive& ar, int bSelection) {
    auto* doc = static_cast<CRichEditDoc*>(m_pDocument);
    int nFormat = !doc || doc->m_bRTF ? SF_RTF : SF_TEXT;
    if (bSelection) nFormat |= SFF_SELECTION;

    EDITSTREAM es = {};
    if (ar.IsStoring()) {
        es.pfnCallback = [](DWORD_PTR dwCookie, PBYTE pbBuff, LONG cb, PLONG pcb) -> DWORD {
            CArchive* pAr = (CArchive*)dwCookie;
            try {
                pAr->Write(pbBuff, cb);
                *pcb = cb;
                return 0;
            } catch (...) {
                *pcb = 0;
                return 1;
            }
        };
        es.dwCookie = (DWORD_PTR)&ar;
        GetRichEditCtrl().StreamOut(nFormat, es);
    } else {
        es.pfnCallback = [](DWORD_PTR dwCookie, PBYTE pbBuff, LONG cb, PLONG pcb) -> DWORD {
            CArchive* pAr = (CArchive*)dwCookie;
            try {
                UINT nRead = pAr->Read(pbBuff, cb);
                *pcb = (LONG)nRead;
                return 0;
            } catch (...) {
                *pcb = 0;
                return 1;
            }
        };
        es.dwCookie = (DWORD_PTR)&ar;
        GetRichEditCtrl().StreamIn(nFormat, es);
    }
}
void CRichEditView::WrapChanged() {
    if (!m_hWnd) return;
    // Recalculate layout after word wrap change
    HDC target = m_nWordWrapMode == 2 ? m_dcTarget.m_hAttribDC : nullptr;
    LONG width = m_nWordWrapMode == 0 ? 1 : 0;
    if (m_nWordWrapMode == 2) width = GetPrintRect().Width();
    ::SendMessageW(m_hWnd, EM_SETTARGETDEVICE, reinterpret_cast<WPARAM>(target), width);
}
WORD CRichEditView::GetWordWrapMode() const {
    return m_nWordWrapMode;
}
void CRichEditView::SetWordWrapMode(WORD nWordWrap) {
    m_nWordWrapMode = nWordWrap;
    WrapChanged();
}
void CRichEditView::SetPaperSize(CSize sizePaper) {
    m_sizePaper = sizePaper;
}
CSize CRichEditView::GetPaperSize() const {
    return m_sizePaper;
}
void CRichEditView::SetMargins(const CRect& rectMargins) {
    m_rectMargins = rectMargins;
}
CRect CRichEditView::GetMargins() const {
    return m_rectMargins;
}
CRect CRichEditView::GetPrintRect() const {
    CRect rc;
    rc.left = m_rectMargins.left;
    rc.top = m_rectMargins.top;
    rc.right = m_sizePaper.cx - m_rectMargins.right;
    rc.bottom = m_sizePaper.cy - m_rectMargins.bottom;
    return rc;
}
CRect CRichEditView::GetPageRect() const {
    return CRect(0, 0, m_sizePaper.cx, m_sizePaper.cy);
}
void CRichEditView::TextNotFound(const wchar_t* lpszFind) {
    m_bFirstSearch = TRUE;
    ::MessageBeep(MB_ICONEXCLAMATION);
}
void CRichEditView::OnTextNotFound(const wchar_t* lpszFind) {
    TextNotFound(lpszFind);
}

// Symbol: ?FindTextSimple@CRichEditView@@QEAAHPEB_WHHH@Z
extern "C" int MS_ABI impl__FindTextSimple_CRichEditView__QEAAHPEB_WHHH_Z(
    CRichEditView* pThis, const wchar_t* lpszFind, int bCase, int bWord, int bNext) {
    if (!pThis || !lpszFind || !*lpszFind || !CtrlHwnd(pThis)) {
        return FALSE;
    }
    FINDTEXTEXW ft = {};
    ::SendMessageW(CtrlHwnd(pThis), EM_EXGETSEL, 0, (LPARAM)&ft.chrg);
    if (pThis->m_bFirstSearch) {
        pThis->m_lInitialSearchPos = bNext ? ft.chrg.cpMin : ft.chrg.cpMax;
        pThis->m_bFirstSearch = FALSE;
        pThis->m_bChangeFindRange = FALSE;
    }
    ft.lpstrText = lpszFind;
    if (ft.chrg.cpMin != ft.chrg.cpMax) {
        if (bNext) {
            const LONG nLen = CtrlTextLength(pThis);
            ft.chrg.cpMin = (ft.chrg.cpMin + 1 < nLen) ? ft.chrg.cpMin + 1 : CtrlTextLength(pThis);
        } else {
            ft.chrg.cpMin = (ft.chrg.cpMin - 1 > 0) ? ft.chrg.cpMin - 1 : 0;
        }
    }
    unsigned long dwFlags = (bCase ? FR_MATCHCASE : 0) | (bWord ? FR_WHOLEWORD : 0);
    if (bNext) {
        ft.chrg.cpMax = CtrlTextLength(pThis);
        dwFlags |= FR_DOWN;
    } else {
        ft.chrg.cpMax = 0;
    }
    if (impl__FindAndSelect_CRichEditView__QEAAJKAEAU_findtextexw___Z(pThis, dwFlags, &ft) != -1) {
        pThis->m_bChangeFindRange = TRUE;
        return TRUE;
    }
    if (pThis->m_bChangeFindRange) {
        return FALSE;
    }
    pThis->m_bChangeFindRange = TRUE;
    const LONG nFindLen = (LONG)wcslen(lpszFind);
    if (bNext) {
        ft.chrg.cpMin = 0;
        const LONG nLen = CtrlTextLength(pThis);
        ft.chrg.cpMax = (nFindLen + pThis->m_lInitialSearchPos < nLen)
                            ? pThis->m_lInitialSearchPos + nFindLen
                            : CtrlTextLength(pThis);
        pThis->m_lInitialSearchPos = 0;
    } else {
        ft.chrg.cpMin = CtrlTextLength(pThis);
        ft.chrg.cpMax = (pThis->m_lInitialSearchPos - nFindLen > 0) ? pThis->m_lInitialSearchPos - nFindLen : 0;
        pThis->m_lInitialSearchPos = CtrlTextLength(pThis);
    }
    return impl__FindAndSelect_CRichEditView__QEAAJKAEAU_findtextexw___Z(pThis, dwFlags, &ft) != -1
               ? TRUE : FALSE;
}

// Symbol: ?GetCharFormatSelection@CRichEditView@@QEAAAEAUCHARFORMAT2W@@XZ
extern "C" CHARFORMAT2W* MS_ABI impl__GetCharFormatSelection_CRichEditView__QEAAAEAUCHARFORMAT2W__XZ(
    CRichEditView* pThis) {
    if (!pThis) {
        return nullptr;
    }
    return &pThis->GetCharFormatSelection();
}

// Symbol: ?AdjustDialogPosition@CRichEditView@@QEAAXPEAVCDialog@@@Z
extern "C" void MS_ABI impl__AdjustDialogPosition_CRichEditView__QEAAXPEAVCDialog___Z(
    CRichEditView* pThis, CDialog* pDlg) {
    if (!pThis || !pDlg || !CtrlHwnd(pThis)) {
        return;
    }
    CHARRANGE cr = {};
    ::SendMessageW(CtrlHwnd(pThis), EM_EXGETSEL, 0, (LPARAM)&cr);
    POINT pt = {0, 0};
    ::SendMessageW(CtrlHwnd(pThis), EM_POSFROMCHAR, (WPARAM)&pt, (LPARAM)cr.cpMin);
    ::ClientToScreen(CtrlHwnd(pThis), &pt);
    RECT rc = {};
    ::GetWindowRect(pDlg->m_hWnd, &rc);
    if (!::PtInRect(&rc, pt)) {
        return;
    }
    const int nHeight = rc.bottom - rc.top;
    if (pt.y > nHeight) {
        ::OffsetRect(&rc, 0, pt.y - rc.bottom - 20);
    } else {
        const int nVertExt = ::GetSystemMetrics(SM_CYSCREEN);
        if (nHeight + pt.y < nVertExt) {
            ::OffsetRect(&rc, 0, 40 + pt.y - rc.top);
        }
    }
    ::MoveWindow(pDlg->m_hWnd, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, TRUE);
}

// Symbol: ?DeleteContents@CRichEditView@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_CRichEditView__UEAAXXZ(CRichEditView* pThis) {
    if (!pThis) {
        return;
    }
    impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(&pThis->GetRichEditCtrl(), L"");
    if (CtrlHwnd(pThis)) {
        ::SendMessageW(CtrlHwnd(pThis), EM_EMPTYUNDOBUFFER, 0, 0);
    }
}

// Symbol: ?EditStreamCallBack@CRichEditView@@SAK_KPEAEJPEAJ@Z
extern "C" unsigned long MS_ABI impl__EditStreamCallBack_CRichEditView__SAK_KPEAEJPEAJ_Z(
    unsigned __int64 dwCookie, unsigned char* pbBuff, long cb, long* pcb) {
    struct StreamCookie {
        CArchive* pArchive;
        DWORD dwError;
    };
    StreamCookie* pCookie = reinterpret_cast<StreamCookie*>(dwCookie);
    if (!pCookie || !pCookie->pArchive || !pcb) {
        return 1;   // retail has no such guard (it would fault)
    }
    CArchive* pArchive = pCookie->pArchive;
    try {
        impl__Flush_CArchive__QEAAXXZ(pArchive);
        *pcb = cb;
        CFile* pFile = pArchive->GetFile();
        if (pArchive->IsLoading()) {
            *pcb = (long)OpenMFC_File_Read(pFile, pbBuff, (unsigned int)cb);
        } else {
            OpenMFC_File_Write(pFile, pbBuff, (unsigned int)cb);
        }
    } catch (...) {
        *pcb = 0;
        pCookie->dwError = 1;   // CFileException::genericException
        return 1;
    }
    return 0;
}

// Symbol: ?FindAndSelect@CRichEditView@@QEAAJKAEAU_findtextexw@@@Z
extern "C" long MS_ABI impl__FindAndSelect_CRichEditView__QEAAJKAEAU_findtextexw___Z(
    CRichEditView* pThis, unsigned long dwFlags, FINDTEXTEXW* pft) {
    if (!pThis || !pft || !CtrlHwnd(pThis)) {
        return -1;
    }
    const long nIndex = (long)::SendMessageW(CtrlHwnd(pThis), EM_FINDTEXTEX, (WPARAM)dwFlags, (LPARAM)pft);
    if (nIndex != -1) {
        ::SendMessageW(CtrlHwnd(pThis), EM_EXSETSEL, 0, (LPARAM)&pft->chrgText);
    }
    return nIndex;
}

// Symbol: ?GetClipboardData@CRichEditView@@MEAAJPEAU_charrange@@KPEAUIDataObject@@PEAPEAU3@@Z
extern "C" long MS_ABI impl__GetClipboardData_CRichEditView__MEAAJPEAU_charrange__KPEAUIDataObject__PEAPEAU3__Z(
    CRichEditView* pThis, CHARRANGE* lpchrg, unsigned long dwReco, IDataObject* lpRichDataObj,
    IDataObject** lplpdataobj) {
    (void)pThis; (void)lpchrg; (void)dwReco; (void)lpRichDataObj; (void)lplpdataobj;
    return E_NOTIMPL;
}

// Symbol: ?GetInPlaceActiveItem@CRichEditView@@QEBAPEAVCRichEditCntrItem@@XZ
extern "C" CRichEditCntrItem* MS_ABI impl__GetInPlaceActiveItem_CRichEditView__QEBAPEAVCRichEditCntrItem__XZ(
    const CRichEditView* pThis) {
    if (!pThis || !pThis->m_pDocument) return nullptr;
    auto* editor = pThis->AcquireEditor();
    if (!editor) return nullptr;
    CReObject object;
    HRESULT result = editor->GetObject(REO_IOB_SELECTION, &object, REO_GETOBJ_ALL_INTERFACES);
    editor->Release();
    if (result != S_OK || !(object.dwFlags & REO_INPLACEACTIVE)) return nullptr;
    auto* doc = static_cast<CRichEditDoc*>(pThis->m_pDocument);
    if (auto* item = doc->LookupItem(object.poleobj)) return item;
    return impl__CreateClientItem_CRichEditDoc__UEBAPEAVCRichEditCntrItem__PEAU_reobject___Z(doc, &object);
}

// Symbol: ?OnEditReplace@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditReplace_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    impl__OnEditFindReplace_CRichEditView__IEAAXH_Z(pThis, FALSE);
}

// Symbol: ?OnEditSelectAll@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditSelectAll_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (pThis) {
        pThis->GetRichEditCtrl().SetSel(0, -1);
    }
}

// Symbol: ?OnEditUndo@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditUndo_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (pThis && CtrlHwnd(pThis)) {
        ::SendMessageW(CtrlHwnd(pThis), EM_UNDO, 0, 0);
    }
}

// Symbol: ?OnEndPrinting@CRichEditView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnEndPrinting_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CRichEditView* pThis, CDC* pDC, void* pInfo) {
    if (!pThis) return;
    pThis->m_aPageStart.RemoveAll();
    if (pThis->m_hWnd) ::SendMessageW(pThis->m_hWnd, EM_FORMATRANGE, 0, 0);
}

// Symbol: ?OnFindNext@CRichEditView@@MEAAXPEB_WHHH@Z
extern "C" void MS_ABI impl__OnFindNext_CRichEditView__MEAAXPEB_WHHH_Z(
    CRichEditView* pThis, const wchar_t* lpszFind, int bNext, int bCase, int bWord) {
    if (!pThis) {
        return;
    }
    RichEditFindState& st = FindState();
    st.strFind = lpszFind ? lpszFind : L"";
    st.bWord = bWord;
    st.bCase = bCase;
    st.bNext = bNext;
    BOOL bFound;
    {
        WaitCursorScope wait;
        bFound = impl__FindTextSimple_CRichEditView__QEAAHPEB_WHHH_Z(
            pThis, (const wchar_t*)st.strFind, bCase, bWord, bNext);
    }
    if (!bFound) {
        pThis->m_bFirstSearch = TRUE;
        pThis->OnTextNotFound(st.strFind);
    } else {
        impl__AdjustDialogPosition_CRichEditView__QEAAXPEAVCDialog___Z(pThis, st.pFindReplaceDlg);
    }
}

// Symbol: ?OnFindReplaceCmd@CRichEditView@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnFindReplaceCmd_CRichEditView__IEAA_J_K_J_Z(
    CRichEditView* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    if (!pThis || !lParam) {
        return 0;
    }
    const FINDREPLACEW* pfr = reinterpret_cast<const FINDREPLACEW*>(lParam);
    const DWORD dwFlags = pfr->Flags;
    if (dwFlags & FR_DIALOGTERM) {
        auto& state = FindState();
        if (state.pFindReplaceDlg) state.pFindReplaceDlg->m_hWnd = nullptr;
        state.pFindReplaceDlg = nullptr;
    } else if (dwFlags & FR_FINDNEXT) {
        CString strFind(pfr->lpstrFindWhat ? pfr->lpstrFindWhat : L"");
        pThis->OnFindNext((const wchar_t*)strFind, (dwFlags & FR_DOWN) ? 1 : 0,
            (dwFlags & FR_MATCHCASE) ? 1 : 0, (dwFlags & FR_WHOLEWORD) ? 1 : 0);
    } else if (dwFlags & FR_REPLACE) {
        CString strReplace(pfr->lpstrReplaceWith ? pfr->lpstrReplaceWith : L"");
        CString strFind(pfr->lpstrFindWhat ? pfr->lpstrFindWhat : L"");
        pThis->OnReplaceSel((const wchar_t*)strFind, (dwFlags & FR_DOWN) ? 1 : 0,
            (dwFlags & FR_MATCHCASE) ? 1 : 0, (dwFlags & FR_WHOLEWORD) ? 1 : 0,
            (const wchar_t*)strReplace);
    } else if (dwFlags & FR_REPLACEALL) {
        CString strReplace(pfr->lpstrReplaceWith ? pfr->lpstrReplaceWith : L"");
        CString strFind(pfr->lpstrFindWhat ? pfr->lpstrFindWhat : L"");
        pThis->OnReplaceAll((const wchar_t*)strFind, (const wchar_t*)strReplace,
            (dwFlags & FR_MATCHCASE) ? 1 : 0, (dwFlags & FR_WHOLEWORD) ? 1 : 0);
    }
    return 0;
}

// Symbol: ?OnFormatFont@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnFormatFont_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (!pThis) {
        return;
    }
    CHARFORMAT2W& cf = pThis->GetCharFormatSelection();
    alignas(16) unsigned char dlgStorage[sizeof(CFontDialog)] = {};
    CFontDialog* pDlg = impl___0CFontDialog__QEAA_PEAUtagLOGFONTW__KPEAVCDC__PEAVCWnd___Z(
        reinterpret_cast<CFontDialog*>(dlgStorage), nullptr, CF_BOTH | CF_NOOEMFONTS, nullptr, nullptr);
    impl__FillInLogFont_CFontDialog__QEAAKAEBU_charformatw___Z(pDlg, reinterpret_cast<const CHARFORMATW*>(&cf));
    if (impl__DoModal_CFontDialog__UEAA_JXZ(pDlg) == IDOK) {
        impl__GetCharFormat_CFontDialog__QEBAXAEAU_charformatw___Z(pDlg, reinterpret_cast<CHARFORMATW*>(&cf));
        pThis->SetCharFormat(cf);
    }
    impl___1CDialog__UEAA_XZ(pDlg);
}

// Symbol: ?OnInsertObject@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnInsertObject_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    if (!pThis || !pThis->m_pDocument) return;
    COleInsertDialog dialog(IOF_SELECTCREATENEW, pThis);
    if (dialog.DoModal() != IDOK) return;
    auto item = NewRichItem(pThis);
    if (!item) return;
    WaitCursorScope wait;
    if (!dialog.CreateItem(item.get())) return;
    if (auto* inserted = InsertRichItem(pThis, item)) {
        if (dialog.IsCreateNew()) inserted->DoVerb(OLEIVERB_SHOW, pThis);
    }
}

// Symbol: ?OnKeyDown@CRichEditView@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CRichEditView__IEAAXIII_Z(
    CRichEditView* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    (void)nRepCnt;
    (void)nFlags;
    if (!pThis) {
        return;
    }
    if (nChar == VK_F10 && ::GetKeyState(VK_SHIFT) < 0) {
        RECT rc = {};
        ::GetClientRect(pThis->m_hWnd, &rc);
        const int x = (rc.left + rc.right) / 2;
        const int y = (rc.top + rc.bottom) / 2;
        ::SendMessageW(pThis->m_hWnd, WM_CONTEXTMENU, (WPARAM)pThis->m_hWnd, MAKELPARAM(x, y));
    } else {
        impl__Default_CWnd__IEAA_JXZ(pThis);
    }
}

// Symbol: ?OnParaAlign@CRichEditView@@QEAAXG@Z
extern "C" void MS_ABI impl__OnParaAlign_CRichEditView__QEAAXG_Z(
    CRichEditView* pThis, unsigned short wAlign) {
    if (!pThis) {
        return;
    }
    PARAFORMAT2& pf = pThis->GetParaFormatSelection();
    pf.wAlignment = wAlign;
    pf.dwMask = PFM_ALIGNMENT;
    pThis->SetParaFormat(pf);
}

// Symbol: ?OnParaCenter@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnParaCenter_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    impl__OnParaAlign_CRichEditView__QEAAXG_Z(pThis, PFA_CENTER);
}

// Symbol: ?OnParaLeft@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnParaLeft_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    impl__OnParaAlign_CRichEditView__QEAAXG_Z(pThis, PFA_LEFT);
}

// Symbol: ?OnParaRight@CRichEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnParaRight_CRichEditView__IEAAXXZ(CRichEditView* pThis) {
    impl__OnParaAlign_CRichEditView__QEAAXG_Z(pThis, PFA_RIGHT);
}

// Symbol: ?OnPasteNativeObject@CRichEditView@@MEAAHPEAUIStorage@@@Z
extern "C" int MS_ABI impl__OnPasteNativeObject_CRichEditView__MEAAHPEAUIStorage___Z(
    CRichEditView* pThis, IStorage* lpStg) {
    (void)pThis;
    (void)lpStg;
    return FALSE;
}

extern "C" int MS_ABI impl__PaginateTo_CRichEditView__IEAAHPEAVCDC__PEAUCPrintInfo___Z(
    CRichEditView*, CDC*, void*);
// Symbol: ?OnPrepareDC@CRichEditView@@UEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnPrepareDC_CRichEditView__UEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CRichEditView* pThis, CDC* pDC, void* pInfo) {
    if (!pThis || !pDC) return;
    pDC->SetMapMode(MM_TEXT);
    auto* info = static_cast<CPrintInfo*>(pInfo);
    if (info && info->m_nCurPage > pThis->m_aPageStart.GetSize() &&
        !impl__PaginateTo_CRichEditView__IEAAHPEAVCDC__PEAUCPrintInfo___Z(pThis, pDC, info))
        info->m_bContinuePrinting = FALSE;
}

// Symbol: ?OnPrint@CRichEditView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnPrint_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CRichEditView* pThis, CDC* pDC, void* pInfo) {
    if (!pThis || !pDC || !pInfo) return;
    auto* info = static_cast<CPrintInfo*>(pInfo);
    auto& pages = pThis->m_aPageStart;
    const UINT page = info->m_nCurPage;
    if (!page || page > pages.GetSize()) AfxThrowInvalidArgException();
    const LONG start = pages[page - 1];
    const LONG next = pThis->PrintPage(pDC, start, -1);
    GETTEXTLENGTHEX length{GTL_PRECISE | GTL_NUMCHARS, 1200};
    LONG end = static_cast<LONG>(::SendMessageW(pThis->m_hWnd, EM_GETTEXTLENGTHEX,
                                               reinterpret_cast<WPARAM>(&length), 0));
    if (next >= end || next <= start) info->SetMaxPage(page);
    else if (page == pages.GetSize()) pages.Add(next);
}

// Symbol: ?OnPrinterChanged@CRichEditView@@MEAAXAEBVCDC@@@Z
extern "C" void MS_ABI impl__OnPrinterChanged_CRichEditView__MEAAXAEBVCDC___Z(
    CRichEditView* pThis, const CDC* pDC) {
    if (!pThis || !pDC) {
        return;
    }
    LONG cx, cy;
    if (pDC->m_hDC != nullptr) {
        cx = ::MulDiv(::GetDeviceCaps(pDC->m_hAttribDC, PHYSICALWIDTH), 1440,
                      ::GetDeviceCaps(pDC->m_hAttribDC, LOGPIXELSX));
        cy = ::MulDiv(::GetDeviceCaps(pDC->m_hAttribDC, PHYSICALHEIGHT), 1440,
                      ::GetDeviceCaps(pDC->m_hAttribDC, LOGPIXELSY));
    } else {
        cx = 12240;
        cy = 15840;
    }
    if (pThis->m_sizePaper.cx != cx || pThis->m_sizePaper.cy != cy) {
        pThis->m_sizePaper.cx = cx;
        pThis->m_sizePaper.cy = cy;
        if (pThis->m_nWordWrapMode == 2 /* WrapToTargetDevice */) {
            pThis->WrapChanged();
        }
    }
}

// Symbol: ?OnReplaceAll@CRichEditView@@MEAAXPEB_W0HH@Z
extern "C" void MS_ABI impl__OnReplaceAll_CRichEditView__MEAAXPEB_W0HH_Z(
    CRichEditView* pThis, const wchar_t* lpszFind, const wchar_t* lpszReplace, int bCase, int bWord) {
    if (!pThis || !CtrlHwnd(pThis)) {
        return;
    }
    RichEditFindState& st = FindState();
    st.strFind = lpszFind ? lpszFind : L"";
    st.strReplace = lpszReplace ? lpszReplace : L"";
    st.bCase = bCase;
    st.bWord = bWord;
    st.bNext = TRUE;
    WaitCursorScope wait;
    const HWND hWnd = CtrlHwnd(pThis);
    CHARRANGE cr = {};
    ::SendMessageW(hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
    long lInitial = cr.cpMin;
    ::SendMessageW(hWnd, EM_HIDESELECTION, TRUE, 0);
    pThis->GetRichEditCtrl().SetSel(0, 0);
    while (impl__FindTextSimple_CRichEditView__QEAAHPEB_WHHH_Z(
               pThis, (const wchar_t*)st.strFind, st.bCase, st.bWord, st.bNext)) {
        ::SendMessageW(hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
        ::SendMessageW(hWnd, EM_REPLACESEL, FALSE, (LPARAM)(const wchar_t*)st.strReplace);
        if (cr.cpMin < lInitial) {
            lInitial += st.strReplace.GetLength() - st.strFind.GetLength();
        }
    }
    pThis->m_bFirstSearch = TRUE;
    pThis->OnTextNotFound(st.strFind);
    pThis->GetRichEditCtrl().SetSel((int)lInitial, (int)lInitial);
    ::SendMessageW(hWnd, EM_HIDESELECTION, FALSE, 0);
}

// Symbol: ?OnReplaceSel@CRichEditView@@MEAAXPEB_WHHH0@Z
extern "C" void MS_ABI impl__OnReplaceSel_CRichEditView__MEAAXPEB_WHHH0_Z(
    CRichEditView* pThis, const wchar_t* lpszFind, int bNext, int bCase, int bWord,
    const wchar_t* lpszReplace) {
    if (!pThis || !CtrlHwnd(pThis)) {
        return;
    }
    RichEditFindState& st = FindState();
    st.strFind = lpszFind ? lpszFind : L"";
    st.strReplace = lpszReplace ? lpszReplace : L"";
    st.bWord = bWord;
    st.bCase = bCase;
    st.bNext = bNext;
    if (impl__SameAsSelected_CRichEditView__IEAAHPEB_WHH_Z(pThis, (const wchar_t*)st.strFind, bCase, bWord)) {
        ::SendMessageW(CtrlHwnd(pThis), EM_REPLACESEL, FALSE, (LPARAM)(const wchar_t*)st.strReplace);
    }
    BOOL bFound;
    {
        WaitCursorScope wait;
        bFound = impl__FindTextSimple_CRichEditView__QEAAHPEB_WHHH_Z(
            pThis, (const wchar_t*)st.strFind, st.bCase, st.bWord, st.bNext);
    }
    if (!bFound) {
        pThis->m_bFirstSearch = TRUE;
        pThis->OnTextNotFound(st.strFind);
    } else {
        impl__AdjustDialogPosition_CRichEditView__QEAAXPEAVCDialog___Z(pThis, st.pFindReplaceDlg);
    }
}

// Symbol: ?OnSelChange@CRichEditView@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnSelChange_CRichEditView__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CRichEditView* pThis, NMHDR* pNMHDR, __int64* pResult) {
    if (pThis) pThis->m_bSyncCharFormat = pThis->m_bSyncParaFormat = TRUE;
    if (pResult) *pResult = 0;
}

// Symbol: ?PaginateTo@CRichEditView@@IEAAHPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" int MS_ABI impl__PaginateTo_CRichEditView__IEAAHPEAVCDC__PEAUCPrintInfo___Z(
    CRichEditView* pThis, CDC* pDC, void* pInfo) {
    if (!pThis || !pDC || !pInfo) return FALSE;
    auto& pages = pThis->m_aPageStart;
    auto* info = static_cast<CPrintInfo*>(pInfo);
    const UINT target = info->m_nCurPage;
    if (!target || !pages.GetSize()) return FALSE;
    if (target <= pages.GetSize()) return TRUE;
    // Drive the normal virtual print hooks while suppressing output.
    const CRect saved = info->m_rectDraw;
    int state = pDC->SaveDC();
    if (!state) return FALSE;
    ::IntersectClipRect(pDC->m_hDC, 0, 0, 0, 0);
    HDC dc = pDC->m_hAttribDC ? pDC->m_hAttribDC : pDC->m_hDC;
    try {
        while (pages.GetSize() < target) {
            UINT page = static_cast<UINT>(pages.GetSize());
            info->m_nCurPage = page;
            pThis->OnPrepareDC(pDC, info);
            if (!info->m_bContinuePrinting) break;
            info->m_rectDraw.SetRect(0, 0, ::GetDeviceCaps(dc, HORZRES), ::GetDeviceCaps(dc, VERTRES));
            ::DPtoLP(dc, reinterpret_cast<POINT*>(&info->m_rectDraw), 2);
            pThis->OnPrint(pDC, info);
            if (page >= pages.GetSize()) break;
        }
    } catch (...) {
        pDC->RestoreDC(-1);
        info->m_nCurPage = target;
        info->m_rectDraw = saved;
        throw;
    }
    pDC->RestoreDC(-1);
    info->m_nCurPage = target;
    info->m_rectDraw = saved;
    return target <= pages.GetSize();
}

// Symbol: ?PreCreateWindow@CRichEditView@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CRichEditView__MEAAHAEAUtagCREATESTRUCTW___Z(
    CRichEditView* pThis, CREATESTRUCTW* pcs) {
    if (!pcs) {
        return FALSE;
    }
    if (!impl__AfxInitRichEdit5__YAHXZ()) {
        return FALSE;
    }
    if (!impl__PreCreateWindow_CCtrlView__MEAAHAEAUtagCREATESTRUCTW___Z(pThis, pcs)) return FALSE;
    pcs->style |= WS_CLIPSIBLINGS;
    pcs->lpszName = L"";
    pcs->cx = 100;
    pcs->cy = 100;
    return TRUE;
}

// Symbol: ?QueryAcceptData@CRichEditView@@MEAAJPEAUIDataObject@@PEAGKHPEAX@Z
extern "C" long MS_ABI impl__QueryAcceptData_CRichEditView__MEAAJPEAUIDataObject__PEAGKHPEAX_Z(
    CRichEditView* pThis, IDataObject* lpdataobj, unsigned short* lpcfFormat, unsigned long dwReco,
    int bReally, void* hMetaPict) {
    if (!pThis || !lpcfFormat || !bReally || !lpdataobj) return S_OK;
    CLIPFORMAT cf = *lpcfFormat;
    if (cf == RichTextFormat() || cf == RichTextAndObjectsFormat() || cf == CF_TEXT || cf == CF_UNICODETEXT)
        return S_OK;
    COleDataObject source;
    source.Attach(lpdataobj, FALSE);
    if (!cf && !pThis->m_nPasteType) {
        if (source.IsDataAvailable(RichTextAndObjectsFormat())) return S_OK;
        for (CLIPFORMAT type : {RichTextFormat(), static_cast<CLIPFORMAT>(CF_TEXT), static_cast<CLIPFORMAT>(CF_UNICODETEXT)}) {
            if (source.IsDataAvailable(type)) {
                *lpcfFormat = type;
                return S_OK;
            }
        }
    }
    impl__DoPaste_CRichEditView__QEAAXAEAVCOleDataObject__GPEAX_Z(pThis, &source, cf, hMetaPict);
    return S_FALSE;
}

// Symbol: ?SameAsSelected@CRichEditView@@IEAAHPEB_WHH@Z
extern "C" int MS_ABI impl__SameAsSelected_CRichEditView__IEAAHPEB_WHH_Z(
    CRichEditView* pThis, const wchar_t* lpszCompare, int bCase, int bWord) {
    (void)bWord;
    if (!pThis || !lpszCompare) {
        return FALSE;
    }
    const CString selection = pThis->GetRichEditCtrl().GetSelText();
    return (bCase ? ::lstrcmpW(lpszCompare, selection.GetString())
                  : ::lstrcmpiW(lpszCompare, selection.GetString())) == 0;
}

extern "C" HRESULT MS_ABI impl__ShowContainerUI_CRichEditCntrItem__QEAAJH_Z(CRichEditCntrItem*, int);
// Symbol: ?ShowContainerUI@CRichEditView@@QEAAJH@Z
extern "C" long MS_ABI impl__ShowContainerUI_CRichEditView__QEAAJH_Z(CRichEditView* pThis, int bShow) {
    auto* item = impl__GetSelectedItem_CRichEditView__QEBAPEAVCRichEditCntrItem__XZ(pThis);
    if (!item) return E_FAIL;
    if (bShow) item->m_retailTail.m_pView = pThis;
    HRESULT hr = impl__ShowContainerUI_CRichEditCntrItem__QEAAJH_Z(item, bShow);
    if (!bShow || FAILED(hr)) item->m_retailTail.m_pView = nullptr;
    return hr;
}

// The C++ virtuals also serve SDK subclasses calling back through the view.
const AFX_INTERFACEMAP* CRichEditView::GetInterfaceMap() const { return &g_imap_CRichEditView; }
BOOL CRichEditView::PreCreateWindow(CREATESTRUCTW& cs) {
    return impl__PreCreateWindow_CRichEditView__MEAAHAEAUtagCREATESTRUCTW___Z(this, &cs);
}
BOOL CRichEditView::IsSelected(const CObject* object) const {
    return impl__IsSelected_CRichEditView__MEBAHPEBVCObject___Z(this, object);
}
void CRichEditView::OnActivateView(BOOL active, CView* next, CView* previous) {
    impl__OnActivateView_CRichEditView__MEAAXHPEAVCView__0_Z(this, active, next, previous);
}
void CRichEditView::OnPrepareDC(CDC* dc, void* info) {
    impl__OnPrepareDC_CRichEditView__UEAAXPEAVCDC__PEAUCPrintInfo___Z(this, dc, info);
}
void CRichEditView::OnBeginPrinting(void* dc, void* info) {
    impl__OnBeginPrinting_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(this, dc, info);
}
void CRichEditView::OnPrint(CDC* dc, void* info) {
    impl__OnPrint_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(this, dc, info);
}
void CRichEditView::OnEndPrinting(void* dc, void* info) {
    impl__OnEndPrinting_CRichEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(this, static_cast<CDC*>(dc), info);
}
void CRichEditView::OnPrinterChanged(const CDC& dc) {
    impl__OnPrinterChanged_CRichEditView__MEAAXAEBVCDC___Z(this, &dc);
}
void CRichEditView::DeleteContents() { impl__DeleteContents_CRichEditView__UEAAXXZ(this); }
void CRichEditView::OnFindNext(LPCWSTR text, BOOL down, BOOL match, BOOL whole) {
    impl__OnFindNext_CRichEditView__MEAAXPEB_WHHH_Z(this, text, down, match, whole);
}
void CRichEditView::OnReplaceSel(LPCWSTR text, BOOL down, BOOL match, BOOL whole, LPCWSTR replace) {
    impl__OnReplaceSel_CRichEditView__MEAAXPEB_WHHH0_Z(this, text, down, match, whole, replace);
}
void CRichEditView::OnReplaceAll(LPCWSTR text, LPCWSTR replace, BOOL match, BOOL whole) {
    impl__OnReplaceAll_CRichEditView__MEAAXPEB_W0HH_Z(this, text, replace, match, whole);
}
BOOL CRichEditView::OnPasteNativeObject(IStorage* storage) {
    return impl__OnPasteNativeObject_CRichEditView__MEAAHPEAUIStorage___Z(this, storage);
}
HMENU CRichEditView::GetContextMenu(WORD type, IOleObject* object, CHARRANGE* range) {
    return impl__GetContextMenu_CRichEditView__MEAAPEAUHMENU____GPEAUIOleObject__PEAU_charrange___Z(this, type, object, range);
}
HRESULT CRichEditView::GetClipboardData(CHARRANGE* range, DWORD op, IDataObject* original, IDataObject** result) {
    return impl__GetClipboardData_CRichEditView__MEAAJPEAU_charrange__KPEAUIDataObject__PEAPEAU3__Z(this, range, op, original, result);
}
HRESULT CRichEditView::QueryAcceptData(IDataObject* data, CLIPFORMAT* cf, DWORD op, BOOL paste, HGLOBAL meta) {
    return impl__QueryAcceptData_CRichEditView__MEAAJPEAUIDataObject__PEAGKHPEAX_Z(this, data, cf, op, paste, meta);
}

CRichEditView* CRichEditView::XRichEditOleCallback::Owner() {
    return reinterpret_cast<CRichEditView*>(reinterpret_cast<BYTE*>(this)
                                           - offsetof(CRichEditView, m_xRichEditOleCallback));
}
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Owner(), &iid, result);
}
ULONG STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Owner());
}
ULONG STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Owner());
}

// Symbol: ?ContextSensitiveHelp@XRichEditOleCallback@CRichEditView@@UEAAJH@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::ContextSensitiveHelp(BOOL) {
    return E_NOTIMPL;
}

// Symbol: ?DeleteObject@XRichEditOleCallback@CRichEditView@@UEAAJPEAUIOleObject@@@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::DeleteObject(IOleObject*) {
    if (auto* doc = static_cast<CRichEditDoc*>(Owner()->m_pDocument)) doc->m_bUpdateObjectCache = TRUE;
    return S_OK;
}

// Symbol: ?QueryInsertObject@XRichEditOleCallback@CRichEditView@@UEAAJPEAU_GUID@@PEAUIStorage@@J@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::QueryInsertObject(CLSID*, IStorage*, LONG) {
    if (auto* doc = static_cast<CRichEditDoc*>(Owner()->m_pDocument)) doc->m_bUpdateObjectCache = TRUE;
    return S_OK;
}

// Symbol: ?GetClipboardData@XRichEditOleCallback@CRichEditView@@UEAAJPEAU_charrange@@KPEAPEAUIDataObject@@@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::GetClipboardData(CHARRANGE* range, DWORD op, IDataObject** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    auto* view = Owner();
    auto* editor = view->AcquireEditor();
    if (!editor) return E_NOTIMPL;
    IDataObject* original = nullptr;
    HRESULT hr = editor->GetClipboardData(range, op, &original);
    editor->Release();
    if (FAILED(hr) || !original) return E_NOTIMPL;
    hr = view->GetClipboardData(range, op, original, result);
    if (SUCCEEDED(hr)) original->Release();
    else {
        *result = original;
        hr = S_OK;
    }
    return hr;
}

// Symbol: ?GetContextMenu@XRichEditOleCallback@CRichEditView@@UEAAJGPEAUIOleObject@@PEAU_charrange@@PEAPEAUHMENU__@@@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::GetContextMenu(WORD type, IOleObject* object, CHARRANGE* range, HMENU* menu) {
    if (!menu) return E_POINTER;
    *menu = Owner()->GetContextMenu(type, object, range);
    return *menu ? S_OK : E_NOTIMPL;
}

// Symbol: ?GetDragDropEffect@XRichEditOleCallback@CRichEditView@@UEAAJHKPEAK@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::GetDragDropEffect(BOOL drag, DWORD keys, DWORD* effect) {
    if (!effect) return E_POINTER;
    if (!drag) {
        DWORD preferred = keys & MK_CONTROL ? (keys & MK_SHIFT ? DROPEFFECT_LINK : DROPEFFECT_COPY)
                                            : DROPEFFECT_MOVE;
        if (*effect & preferred) *effect = preferred;
    }
    return S_OK;
}

// Symbol: ?GetInPlaceContext@XRichEditOleCallback@CRichEditView@@UEAAJPEAPEAUIOleInPlaceFrame@@PEAPEAUIOleInPlaceUIWindow@@PEAUtagOIFI@@@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::GetInPlaceContext(
        IOleInPlaceFrame** frame, IOleInPlaceUIWindow** doc, OLEINPLACEFRAMEINFO* info) {
    return impl__GetWindowContext_CRichEditView__QEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagOIFI___Z(
        Owner(), frame, doc, info);
}

// Symbol: ?GetNewStorage@XRichEditOleCallback@CRichEditView@@UEAAJPEAPEAUIStorage@@@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::GetNewStorage(IStorage** storage) {
    if (!storage) return E_POINTER;
    *storage = nullptr;
    ILockBytes* bytes = nullptr;
    HRESULT hr = ::CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes);
    if (FAILED(hr)) return hr;
    hr = ::StgCreateDocfileOnILockBytes(bytes, STGM_READWRITE | STGM_SHARE_EXCLUSIVE | STGM_CREATE, 0, storage);
    bytes->Release();
    if (auto* doc = static_cast<CRichEditDoc*>(Owner()->m_pDocument)) doc->m_bUpdateObjectCache = TRUE;
    return hr;
}

// Symbol: ?QueryAcceptData@XRichEditOleCallback@CRichEditView@@UEAAJPEAUIDataObject@@PEAGKHPEAX@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::QueryAcceptData(
        IDataObject* data, CLIPFORMAT* cf, DWORD op, BOOL paste, HGLOBAL meta) {
    return Owner()->QueryAcceptData(data, cf, op, paste, meta);
}

// Symbol: ?ShowContainerUI@XRichEditOleCallback@CRichEditView@@UEAAJH@Z
HRESULT STDMETHODCALLTYPE CRichEditView::XRichEditOleCallback::ShowContainerUI(BOOL show) {
    return impl__ShowContainerUI_CRichEditView__QEAAJH_Z(Owner(), show);
}

// Window messages arrive through both the SDK message map and subclass calls.
const AFX_MSGMAP* CRichEditView::GetMessageMap() const { return GetThisMessageMap(); }
const AFX_MSGMAP* CRichEditView::GetThisMessageMap() { return &classCRichEditView_msgmap; }
int CRichEditView::OnCreate(CREATESTRUCTW* cs) {
    if (m_pfnSuper && ::CallWindowProcW(m_pfnSuper, m_hWnd, WM_CREATE, 0, reinterpret_cast<LPARAM>(cs)) == -1)
        return -1;
    return impl__OnCreate_CRichEditView__IEAAHPEAUtagCREATESTRUCTW___Z(this, cs);
}
void CRichEditView::OnDestroy() {
    impl__OnDestroy_CRichEditView__IEAAXXZ(this);
    if (m_pfnSuper) ::CallWindowProcW(m_pfnSuper, m_hWnd, WM_DESTROY, 0, 0);
}
void CRichEditView::OnKeyDown(UINT key, UINT count, UINT flags) {
    impl__OnKeyDown_CRichEditView__IEAAXIII_Z(this, key, count, flags);
}
void CRichEditView::OnDevModeChange(LPWSTR name) {
    impl__OnDevModeChange_CRichEditView__IEAAXPEA_W_Z(this, name);
}
void CRichEditView::OnDropFiles(HDROP files) {
    impl__OnDropFiles_CRichEditView__IEAAXPEAUHDROP_____Z(this, files);
}
void CRichEditView::OnSelChange(NMHDR* header, LRESULT* result) {
    impl__OnSelChange_CRichEditView__IEAAXPEAUtagNMHDR__PEA_J_Z(this, header, result);
}
LRESULT CRichEditView::OnFindReplaceCmd(WPARAM w, LPARAM l) {
    return impl__OnFindReplaceCmd_CRichEditView__IEAA_J_K_J_Z(this, w, l);
}
void CRichEditView::OnEditClear() { impl__OnEditClear_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditCopy() { impl__OnEditCopy_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditCut() { impl__OnEditCut_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditFind() { impl__OnEditFind_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditPaste() { impl__OnEditPaste_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditPasteSpecial() { impl__OnEditPasteSpecial_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditRepeat() { impl__OnEditRepeat_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditReplace() { impl__OnEditReplace_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditSelectAll() { impl__OnEditSelectAll_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditUndo() { impl__OnEditUndo_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditRedo() { impl__OnEditRedo_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnFormatFont() { impl__OnFormatFont_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnInsertObject() { impl__OnInsertObject_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnEditProperties() { impl__OnEditProperties_CRichEditView__IEAAXXZ(this); }
void CRichEditView::OnUpdateEditPasteSpecial(CCmdUI* ui) { impl__OnUpdateEditPasteSpecial_CRichEditView__IEAAXPEAVCCmdUI___Z(this, ui); }
void CRichEditView::OnUpdateEditProperties(CCmdUI* ui) { impl__OnUpdateEditProperties_CRichEditView__IEAAXPEAVCCmdUI___Z(this, ui); }
void CRichEditView::OnUpdateEditRedo(CCmdUI* ui) { impl__OnUpdateEditRedo_CRichEditView__IEAAXPEAVCCmdUI___Z(this, ui); }
void CRichEditView::OnUpdateEditUndo(CCmdUI* ui) { impl__OnUpdateEditUndo_CRichEditView__IEAAXPEAVCCmdUI___Z(this, ui); }
void CRichEditView::OnUpdateNeedClip(CCmdUI* ui) { impl__OnUpdateNeedClip_CRichEditView__IEAAXPEAVCCmdUI___Z(this, ui); }
void CRichEditView::OnUpdateNeedFind(CCmdUI* ui) { impl__OnUpdateNeedFind_CRichEditView__IEAAXPEAVCCmdUI___Z(this, ui); }
void CRichEditView::OnUpdateNeedSel(CCmdUI* ui) { impl__OnUpdateNeedSel_CRichEditView__IEAAXPEAVCCmdUI___Z(this, ui); }
void CRichEditView::OnUpdateNeedText(CCmdUI* ui) { impl__OnUpdateNeedText_CRichEditView__IEAAXPEAVCCmdUI___Z(this, ui); }
