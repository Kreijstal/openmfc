// COleDocObjectItem — OpenMFC implementation.
// Sources: ole_olectors_exports.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/OleDialogAbi.h"
#include "detail/OleDocObjectPrintingSupport.h"
#include <new>
#include <utility>

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

























// Symbol: ??0COleDocObjectItem@@QEAA@PEAVCOleDocument@@@Z
// COleDocObjectItem::COleDocObjectItem(COleDocument* pContainerDoc)
extern "C" void* MS_ABI impl___0COleDocObjectItem__QEAA_PEAVCOleDocument___Z(
    void* storage, COleDocument* document) {
    return new (storage) COleDocObjectItem(document);
}
COleDocObjectItem::COleDocObjectItem(COleDocument* document) : COleClientItem(document) {}
COleDocObjectItem::~COleDocObjectItem() {
    ReleaseDocumentView();
}
BOOL COleDocObjectItem::IsDocObject() const {
    if (!m_lpObject) return FALSE;
    IOleDocument* document = nullptr;
    HRESULT hr = m_lpObject->QueryInterface(IID_IOleDocument, reinterpret_cast<void**>(&document));
    if (document) document->Release();
    return SUCCEEDED(hr);
}
BOOL COleDocObjectItem::IsActive() const { return COleClientItem::IsInPlaceActive(); }
IOleDocumentView* COleDocObjectItem::GetActiveView() const {
    return m_retailTail.m_pActiveView;
}
HRESULT COleDocObjectItem::GetDocument(IUnknown** ppDocument) {
    if (!ppDocument) return E_POINTER;
    *ppDocument = nullptr;
    if (!m_lpObject) return OLE_E_NOTRUNNING;

    IOleDocument* document = nullptr;
    HRESULT hr = m_lpObject->QueryInterface(IID_IOleDocument, reinterpret_cast<void**>(&document));
    if (SUCCEEDED(hr) && document) {
        *ppDocument = static_cast<IUnknown*>(document);
        return S_OK;
    }
    return hr;
}
void COleDocObjectItem::ActivateAndShow() {
    auto* view = GetActiveView();
    if (!view) return;
    view->AddRef();
    view->UIActivate(TRUE);
    if (view == GetActiveView()) {
        auto* host = COleClientItem::m_retailTail.m_pView;
        RECT bounds{};
        if (host && ::GetClientRect(host->GetSafeHwnd(), &bounds)) view->SetRect(&bounds);
    }
    if (view == GetActiveView()) view->Show(TRUE);
    view->Release();
}
BOOL COleDocObjectItem::IsOpen() const { return COleClientItem::IsOpen(); }
void COleDocObjectItem::OnActivateView() {
    if (!m_lpObject) return;
    if (GetActiveView()) ActivateAndShow();
    else if (FAILED(m_retailTail.m_xOleDocumentSite.ActivateMe(nullptr))) return;
    StatusRef() = OLE_OPEN;
}
BOOL COleDocObjectItem::OnPreparePrinting(void* pInfo) { (void)pInfo; return TRUE; }
void COleDocObjectItem::OnBeginPrinting(CDC* pDC, void* pInfo) { (void)pDC; (void)pInfo; }
void COleDocObjectItem::OnPrint(CDC* pDC, void* pInfo) { (void)pDC; (void)pInfo; }
void COleDocObjectItem::OnEndPrinting(CDC* pDC, void* pInfo) { (void)pDC; (void)pInfo; }
HRESULT COleDocObjectItem::ExecCommand(DWORD nCmdID, DWORD nCmdExecOpt, const GUID* pguidCmdGroup) {
    if (!m_lpObject) return OLE_E_NOTRUNNING;

    IOleCommandTarget* commandTarget = nullptr;
    HRESULT hr = m_lpObject->QueryInterface(IID_IOleCommandTarget, reinterpret_cast<void**>(&commandTarget));
    if (FAILED(hr) || !commandTarget) return hr == E_NOINTERFACE ? OLECMDERR_E_NOTSUPPORTED : hr;

    hr = commandTarget->Exec(pguidCmdGroup, nCmdID, nCmdExecOpt, nullptr, nullptr);
    commandTarget->Release();
    return hr;
}


//=============================================================================
// Exported COleDocObjectItem thunks, decoded from the retail export bodies.
//
// Image naming: "mfc140u" RVAs come from `disas.py --u`, or, for exports the
// Unicode symbol map does not list, from the mfc140u export table by ordinal
// (ordrva.py) and then disassembled there.  Where the ANSI twin mfc140.dll was
// what was read, its address is labelled "(mfc140)".  The two images have
// byte-identical function bodies, so control flow and member offsets read
// from either are the same; only the addresses differ.
//
// Retail layout.  The RTTI descriptors in retail (mfc140 .rdata 0x32c5f8 /
// 0x32c8f0) give sizeof(COleClientItem) == 0xf0 and sizeof(COleDocObjectItem)
// == 0x118, so COleDocObjectItem's own members occupy +0xf0..+0x118.  From
// retail afxole.h:799 (declaration order) and the disassembly below:
//   +0xf0   CMenu*            m_pHelpPopupMenu   OnInsertMenus   (mfc140u 0x255f00)
//   +0xf8   LPOLEDOCUMENTVIEW m_pActiveView      Release         (mfc140u 0x255c40),
//                                                 ActivateMe      (mfc140u 0x2559d0)
//   +0x100  LPPRINT           m_pIPrint          SupportsIPrint  (mfc140u 0x255da0),
//                                                 GetPageCount    (mfc140u 0x255e20)
//   +0x108  BOOL              m_bInHelpMenu      (not touched by any body here)
//   +0x110  XOleDocumentSite  m_xOleDocumentSite METHOD_PROLOGUE `lea -0x110(%rcx)`
//                                                 in ActivateMe; mfc140u .rdata
//                                                 0x34dff0 also holds the pair
//                                                 {&IID_IOleDocumentSite, 0x110}
//                                                 (interface-map entry shape)
//
// OpenMFC constructs the document site and tracks the view and IPrint
// references in the same 40-byte tail.
//
// Base-class members still differ: retail m_lpObject is +0x48, while OpenMFC
// keeps it at +0x50 and uses +0x48 for ContainerDocRef(). Base fields already
// declared by OpenMFC are reached BY NAME; newly modeled retail-only tail
// fields such as m_pView (+0x98) are accessed through RetailTailStorage. Some
// bodies remain stubs because other dependencies (notably CPrintDialog's
// PRINTDLG state and the uninstalled nested interface parts) are still absent.
//=============================================================================

// Sibling / base thunks this section calls.  Signatures match the definitions:
// core/ole/COleClientItem.cpp, core/ole/Thunks.cpp, core/ole/COleDocument.cpp,
// core/ole/RuntimeClasses.cpp, core/runtime/CObject.cpp,
// core/runtime/CCmdTarget.cpp, detail/MfcExceptionsSupport.cpp.
extern "C" void* MS_ABI impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ(
    const COleDocument* pThis);
extern "C" void* MS_ABI impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(
    const COleDocument* pThis, void** pPos, CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleClientItem__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocObjectItem__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CCmdTarget* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo);
extern "C" const void* MS_ABI impl__GetThisCommandMap_CCmdTarget__KAPEBUAFX_OLECMDMAP__XZ();
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(
    const CWnd* pThis);
extern "C" CMenu* MS_ABI impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(HMENU hMenu);

// Forward declaration of this file's own SupportsIPrint thunk (defined below),
// which GetPageCount calls directly, as retail does (`call` to the
// SupportsIPrint entry, not through the vtable -- it is non-virtual).
extern "C" int MS_ABI impl__SupportsIPrint_COleDocObjectItem__IEAAHXZ(COleDocObjectItem* pThis);

namespace {

// ---- named retail tail offsets of COleDocObjectItem -------------------------
static_assert(sizeof(COleDocObjectItem) == 0x118,
              "COleDocObjectItem must retain its retail size");
#ifndef __GNUC__
static_assert(offsetof(COleDocObjectItem, m_retailTail) == 0xf0,
              "COleDocObjectItem retail tail begins at +0xf0");
static_assert(offsetof(COleDocObjectItem, m_retailTail) +
                  offsetof(COleDocObjectItem::RetailTailStorage, m_pHelpPopupMenu) == 0xf0,
              "COleDocObjectItem help menu at +0xf0");
static_assert(offsetof(COleDocObjectItem, m_retailTail) +
                  offsetof(COleDocObjectItem::RetailTailStorage, m_pActiveView) == 0xf8,
              "COleDocObjectItem active view at +0xf8");
static_assert(offsetof(COleDocObjectItem, m_retailTail) +
                  offsetof(COleDocObjectItem::RetailTailStorage, m_pIPrint) == 0x100,
              "COleDocObjectItem IPrint pointer at +0x100");
static_assert(offsetof(COleDocObjectItem, m_retailTail) +
                  offsetof(COleDocObjectItem::RetailTailStorage, m_bInHelpMenu) == 0x108,
              "COleDocObjectItem help-menu state at +0x108");
static_assert(offsetof(COleDocObjectItem, m_retailTail) +
                  offsetof(COleDocObjectItem::RetailTailStorage, m_reserved_10c) == 0x10c,
              "COleDocObjectItem reserved gap at +0x10c");
static_assert(offsetof(COleDocObjectItem, m_retailTail) +
                  offsetof(COleDocObjectItem::RetailTailStorage, m_xOleDocumentSite) == 0x110,
              "COleDocObjectItem document-site part at +0x110");
static_assert(offsetof(COleClientItem, m_retailTail) +
                  offsetof(COleClientItem::RetailTailStorage, m_pView) == 0x98,
              "COleClientItem retail view at +0x98");
static_assert(offsetof(CFrameWnd, m_retailPrefix) +
                  offsetof(CFrameWnd::RetailPrefixStorage, m_hMenuDefault) == 0xf0,
              "CFrameWnd default menu at +0xf0");
#endif

inline IPrint*& ItemIPrint(COleDocObjectItem* pThis) {
    return pThis->m_retailTail.m_pIPrint;
}
// SupportsIPrint caches (LPPRINT)-1 in m_pIPrint once OleRun has failed, so
// that later calls answer FALSE without retrying; Release skips that value.
IPrint* const kIPrintUnsupported = reinterpret_cast<IPrint*>(static_cast<intptr_t>(-1));

// ---- retail CPrintInfo prefix (retail afxext.h:1112) ------------------------
// OpenMFC declares no CPrintInfo; the object is the caller's.  Only m_bPreview
// is read here (DoDefaultPrinting, `mov 0xc(%rsi),%eax` in mfc140 0x255710).
struct S_PrintInfoHead {
    void* m_pPD;           // +0x00  CPrintDialog*
    BOOL  m_bDocObject;    // +0x08
    BOOL  m_bPreview;      // +0x0c
};
static_assert(offsetof(S_PrintInfoHead, m_bDocObject) == 0x08, "CPrintInfo::m_bDocObject at +0x08");
static_assert(offsetof(S_PrintInfoHead, m_bPreview) == 0x0c, "CPrintInfo::m_bPreview at +0x0c");

// ---- IIDs, read out of retail .rdata with rd.py -----------------------------
// mfc140 0x2d7f00: c9 bc 22 b7 68 4e 1b 10 a2 bc 00 aa 00 40 47 70 (IID_IPrint),
//   the operand of the `lea` in SupportsIPrint.
// mfc140 0x2d7f10: cb bc 22 b7 68 4e 1b 10 a2 bc 00 aa 00 40 47 70
//   (IID_IOleCommandTarget), the operand in QueryCommand / DoDefaultPrinting.
// Spelled out because this DLL links no uuid library.
const GUID kIID_IPrint = {
    0xB722BCC9, 0x4E68, 0x101B, { 0xA2, 0xBC, 0x00, 0xAA, 0x00, 0x40, 0x47, 0x70 } };
const GUID kIID_IOleCommandTarget = {
    0xB722BCCB, 0x4E68, 0x101B, { 0xA2, 0xBC, 0x00, 0xAA, 0x00, 0x40, 0x47, 0x70 } };

// Retail's file-local QueryInterface helper (mfc140u 0x26cc90 / mfc140
// 0x26ba50, no export):
//     p = NULL; hr = pUnk->QueryInterface(iid, &p); return hr != S_OK ? NULL : p;
// It does not null-check pUnk; callers here do (see each deviation note).
template <class I>
inline I* QueryIface(IUnknown* pUnk, const GUID& iid) {
    void* p = nullptr;
    HRESULT hr = pUnk->QueryInterface(iid, &p);
    return hr != S_OK ? nullptr : static_cast<I*>(p);
}
// Retail's release-and-clear helper (mfc140u 0x26ccc4 / mfc140 0x26ba84, no
// export):
//     if (*pp) { (*pp)->Release(); *pp = NULL; }
template <class I>
inline void ReleaseAndClear(I*& p) {
    if (p != nullptr) {
        p->Release();
        p = nullptr;
    }
}

// ---- COleDocObjectItem's OLE command map ------------------------------------
// Local mirror of AFX_OLECMDMAP / AFX_OLECMDMAP_ENTRY (retail afxwin.h, the
// _AFXDLL form: {pfnGetBaseMap, lpEntries}); CCmdTarget.cpp keeps the same
// private copy.  Retail's map (mfc140u .rdata 0x32eae0) is
//     { 0x1de8f0 /*CCmdTarget::GetThisCommandMap, folded with GetCommandMap*/,
//       0x34dfe0 }
// and the entry array at 0x34dfe0 starts with sixteen zero bytes, i.e. the
// {NULL, 0, 0} END_OLECMD_MAP terminator: the map is empty and chains to
// CCmdTarget.
struct S_OleCmdMapEntry { const GUID* pguid; ULONG cmdID; UINT nID; };
struct S_OleCmdMap {
    const void* (MS_ABI* pfnGetBaseMap)();
    const S_OleCmdMapEntry* lpEntries;
};
static_assert(sizeof(S_OleCmdMapEntry) == 0x10, "AFX_OLECMDMAP_ENTRY is 16 bytes");
static_assert(sizeof(S_OleCmdMap) == 0x10, "AFX_OLECMDMAP is 16 bytes");
const S_OleCmdMapEntry kCommandEntries_COleDocObjectItem[] = { { nullptr, 0, 0 } };
const S_OleCmdMap kCommandMap_COleDocObjectItem = {
    impl__GetThisCommandMap_CCmdTarget__KAPEBUAFX_OLECMDMAP__XZ,
    kCommandEntries_COleDocObjectItem
};

} // namespace

// Symbol: ?OnPreparePrinting@COleDocObjectItem@@SAHPEAVCView@@PEAUCPrintInfo@@H@Z
// static BOOL COleDocObjectItem::OnPreparePrinting(CView*, CPrintInfo*, BOOL bPrintAll)
// -- PARTIAL IMPLEMENTATION. Retail function entry RVA 0x256270 (mfc140u;
// ordinal-resolved) walks the document and updates print-page state; this body
// implements only its null/non-COleDocument early-out and success return.
// The corresponding ANSI-twin entry is RVA 0x255330 (mfc140). It walks
// the caller's COleDocument (pCaller->m_pDocument, +0xe8; returns FALSE when
// that is NULL or not a COleDocument) with GetStartPosition /
// GetNextItemOfKind(COleClientItem), and for each item that
// IsKindOf(COleDocObjectItem):
//   * when !bPrintAll, skips the item unless its m_pView (item +0x98) is
//     non-NULL and m_pView->m_hWnd == pCaller->m_hWnd;
//   * if SupportsIPrint(): calls GetPageCount(NULL, &nPages), adds nPages only
//     when that returns TRUE, and sets pInfo->m_bDocObject either way;
//     otherwise counts one page (m_bDocObject untouched);
//   * when !bPrintAll, stops after that item.
// If the total is > 0 it adds it to pInfo->m_pPD->m_pd.nMaxPage (or stores it
// when nMaxPage is 0xffff) and sets m_bDocObject.  Then, if m_bDocObject,
// m_pd.Flags |= PD_NOSELECTION, and also |= PD_NOPAGENUMS when bPrintAll.
// Returns TRUE.
// This body does not implement item enumeration/filtering or page counts.
// Although the item's m_pView (+0x98) is now modeled, no in-tree path assigns
// it. It also cannot update nMaxPage/Flags faithfully because OpenMFC lacks the
// retail CPrintDialog PRINTDLG-backed state (reference slot at +0x130).
// What IS done is retail's own early-out and its return value: FALSE when the
// caller has no document or it is not a COleDocument, TRUE otherwise.  The
// previous placeholder returned FALSE unconditionally, which cancels printing
// in any view whose OnPreparePrinting returns FALSE when this call does --
// retail only answers FALSE for a missing or non-OLE document.  For a document with no qualifying COleDocObjectItem (and
// m_bDocObject FALSE on entry, as CPrintInfo's constructor leaves it) this is
// exactly retail's result; for one with such items the page-count, the
// m_bDocObject flag and the m_pd.Flags/nMaxPage updates are all skipped.
extern "C" int MS_ABI impl__OnPreparePrinting_COleDocObjectItem__SAHPEAVCView__PEAUCPrintInfo__H_Z(
        CView* pCaller, void* pInfo, int bPrintAll) {
    (void)pInfo;
    (void)bPrintAll;
    // Retail does not null-check pCaller (it loads +0xe8 straight away).
    CDocument* pDoc = pCaller != nullptr ? pCaller->m_pDocument : nullptr;
    if (pDoc == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pDoc, impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ())) {
        return FALSE;
    }
    return TRUE;
}


namespace {
using openmfc::detail::oledocobjectprinting::PrintInfoView;

// Internal target-device builder, mfc140u RVA 0x26031c. The strings start at
// +0x10, and the DEVMODE copy includes its driver-private trailing bytes.
DVTARGETDEVICE* PrintTargetDevice(const DEVNAMES* names, const DEVMODEW* mode) {
    if (!names->wDriverOffset || !names->wDeviceOffset || !names->wOutputOffset || !mode)
        impl__AfxThrowInvalidArgException__YAXXZ();
    const auto* base = reinterpret_cast<const wchar_t*>(names);
    const wchar_t* driver = base + names->wDriverOffset;
    const wchar_t* device = base + names->wDeviceOffset;
    const wchar_t* output = base + names->wOutputOffset;
    const DWORD driverBytes = static_cast<DWORD>((wcslen(driver) + 1) * sizeof(wchar_t));
    const DWORD deviceBytes = static_cast<DWORD>((wcslen(device) + 1) * sizeof(wchar_t));
    const DWORD outputBytes = static_cast<DWORD>((wcslen(output) + 1) * sizeof(wchar_t));
    const DWORD size = 0x10 + driverBytes + deviceBytes + outputBytes + mode->dmSize + mode->dmDriverExtra;
    auto* target = static_cast<DVTARGETDEVICE*>(::CoTaskMemAlloc(size));
    if (!target) return nullptr;
    target->tdSize = size;
    target->tdDriverNameOffset = 0x10;
    auto* bytes = reinterpret_cast<unsigned char*>(target);
    memcpy(bytes + target->tdDriverNameOffset, driver, driverBytes);
    target->tdDeviceNameOffset = static_cast<WORD>(target->tdDriverNameOffset + driverBytes);
    memcpy(bytes + target->tdDeviceNameOffset, device, deviceBytes);
    target->tdPortNameOffset = static_cast<WORD>(target->tdDeviceNameOffset + deviceBytes);
    memcpy(bytes + target->tdPortNameOffset, output, outputBytes);
    target->tdExtDevmodeOffset = static_cast<WORD>(target->tdPortNameOffset + outputBytes);
    const size_t modeBytes = sizeof(DEVMODEW) + mode->dmDriverExtra;
    if (size - target->tdExtDevmodeOffset < modeBytes)
        impl__AfxThrowInvalidArgException__YAXXZ();
    memcpy(bytes + target->tdExtDevmodeOffset, mode, modeBytes);
    return target;
}
}

extern "C" long MS_ABI impl__ExecCommand_COleDocObjectItem__QEAAJKKPEBU_GUID___Z(
    COleDocObjectItem*, unsigned long, unsigned long, const GUID*);

// Symbol: ?OnPrint@COleDocObjectItem@@SAXPEAVCView@@PEAUCPrintInfo@@H@Z
// mfc140u RVA 0x2563d0: visit every matching item and print without a prompt.
extern "C" void MS_ABI impl__OnPrint_COleDocObjectItem__SAXPEAVCView__PEAUCPrintInfo__H_Z(
        CView* pCaller, void* pInfo, int bPrintAll) {
    auto* document = pCaller->m_pDocument;
    if (!document || !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            document, impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ())) return;
    auto* oleDocument = static_cast<COleDocument*>(document);
    void* position = openmfc::ole_dialog_abi::Call<71, void*>(oleDocument);
    auto* info = static_cast<PrintInfoView*>(pInfo);
    while (position) {
        auto* candidate = static_cast<CDocItem*>(
            impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(
                oleDocument, &position, impl__GetThisClass_COleClientItem__SAPEAUCRuntimeClass__XZ()));
        if (!candidate || !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                candidate, impl__GetThisClass_COleDocObjectItem__SAPEAUCRuntimeClass__XZ())) continue;
        auto* item = static_cast<COleDocObjectItem*>(candidate);
        if (!bPrintAll) {
            auto* view = item->COleClientItem::m_retailTail.m_pView;
            if (!view || view->m_hWnd != pCaller->m_hWnd) continue;
        }
        if (!impl__SupportsIPrint_COleDocObjectItem__IEAAHXZ(item)) {
            impl__ExecCommand_COleDocObjectItem__QEAAJKKPEBU_GUID___Z(item, OLECMDID_PRINT,
                OLECMDEXECOPT_DONTPROMPTUSER, nullptr);
            continue;
        }
        auto* pd = info->dialog->pd;
        auto* names = static_cast<DEVNAMES*>(::GlobalLock(pd->hDevNames));
        if (!names) continue;
        auto* mode = static_cast<DEVMODEW*>(::GlobalLock(pd->hDevMode));
        if (mode) {
            DVTARGETDEVICE* target = PrintTargetDevice(names, mode);
            if (target) {
                auto* pages = static_cast<PAGESET*>(::CoTaskMemAlloc(0x18));
                if (pages) {
                    pages->cbStruct = 0x18;
                    pages->fOddPages = TRUE;
                    pages->fEvenPages = TRUE;
                    pages->cPageRange = 1;
                    pages->rgPages[0].nFromPage = pd->nFromPage;
                    pages->rgPages[0].nToPage = pd->nToPage;
                    LONG lastPage = pages->rgPages[0].nFromPage;
                    LONG pagesPrinted;
                    ItemIPrint(item)->Print(2 * ((pd->Flags & 0x20) | 4), &target, &pages,
                        nullptr, nullptr, info->currentPage, &pagesPrinted, &lastPage);
                    ::CoTaskMemFree(pages);
                }
                ::CoTaskMemFree(target);
            }
            ::GlobalUnlock(info->dialog->pd->hDevMode);
        }
        ::GlobalUnlock(info->dialog->pd->hDevNames);
    }
}

// Symbol: ?DoDefaultPrinting@COleDocObjectItem@@SAJPEAVCView@@PEAUCPrintInfo@@@Z
// static HRESULT COleDocObjectItem::DoDefaultPrinting(CView* pCaller, CPrintInfo* pInfo)
// -- transcribed from retail mfc140u 0x256650:
//     if (pCaller == NULL || pInfo == NULL) AfxThrowInvalidArgException();
//     CDocument* pDoc = pCaller->m_pDocument;                       // +0xe8
//     if (pDoc == NULL || !pDoc->IsKindOf(RUNTIME_CLASS(COleDocument)))
//         return E_FAIL;
//     POSITION pos = pDoc->GetStartPosition();       // COleDocument vtable 0x238
//                                   // (slot 71; identified in COleServerItem.cpp)
//     if (pos == NULL) return E_FAIL;
//     do {
//         CDocItem* pItem = pDoc->GetNextItemOfKind(pos, RUNTIME_CLASS(COleClientItem));
//         if (pItem != NULL && pItem->IsKindOf(RUNTIME_CLASS(COleDocObjectItem)))
//             goto found;
//     } while (pos != NULL);
//     return E_FAIL;
//   found:
//     if (pItem->m_lpObject == NULL) return E_FAIL;
//     IOleCommandTarget* pCmd = NULL;
//     HRESULT hr = pItem->m_lpObject->QueryInterface(IID_IOleCommandTarget, &pCmd);
//     if (hr != S_OK) return hr;
//     OLECMD cmd;
//     cmd.cmdID = pInfo->m_bPreview ? OLECMDID_PRINTPREVIEW /*7*/ : OLECMDID_PRINT /*6*/;
//     hr = pCmd->QueryStatus(NULL, 1, &cmd, NULL);                // vtable 0x18
//     if (hr == S_OK && (cmd.cmdf & (OLECMDF_SUPPORTED|OLECMDF_ENABLED)) == 3) {
//         hr = pCmd->Exec(NULL, cmd.cmdID, OLECMDEXECOPT_PROMPTUSER /*1*/,
//                         NULL, NULL);                            // vtable 0x20
//         if (hr == OLECMDERR_E_CANCELED /*0x80040103*/) hr = S_OK;
//     }
//     pCmd->Release();
//     return hr;
// Note that retail returns S_OK when QueryStatus succeeds but the command is
// not both supported and enabled -- nothing is printed and no error surfaces.
// Deviations:
//  * GetStartPosition is called through the exported thunk rather than
//    through the COleDocument vtable, so a client override of it is not seen
//    (OpenMFC's POSITION encoding is private to COleDocument.cpp, and the
//    thunk and GetNextItemOfKind agree on it).  COleServerItem.cpp and
//    COleUILinkInfo.cpp iterate documents the same way.
//  * pItem->m_lpObject is OpenMFC's named member (+0x50), not retail +0x48
//    (see the layout note at the top of this section).
//  * cmd.cmdf is zeroed before QueryStatus; retail leaves it uninitialised.
extern "C" long MS_ABI impl__DoDefaultPrinting_COleDocObjectItem__SAJPEAVCView__PEAUCPrintInfo___Z(
        CView* pCaller, void* pInfo) {
    if (pCaller == nullptr || pInfo == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return E_FAIL;
    }
    CDocument* pDoc = pCaller->m_pDocument;
    if (pDoc == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pDoc, impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ())) {
        return E_FAIL;
    }
    const COleDocument* pOleDoc = static_cast<const COleDocument*>(pDoc);

    COleDocObjectItem* pItem = nullptr;
    void* pos = impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ(pOleDoc);
    while (pos != nullptr) {
        CDocItem* pDocItem = static_cast<CDocItem*>(
            impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(
                pOleDoc, &pos, impl__GetThisClass_COleClientItem__SAPEAUCRuntimeClass__XZ()));
        if (pDocItem != nullptr &&
            impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                pDocItem, impl__GetThisClass_COleDocObjectItem__SAPEAUCRuntimeClass__XZ())) {
            pItem = static_cast<COleDocObjectItem*>(pDocItem);
            break;
        }
    }
    if (pItem == nullptr) return E_FAIL;

    if (pItem->m_lpObject == nullptr) return E_FAIL;
    IOleCommandTarget* pCmdTarget = nullptr;
    HRESULT hr = pItem->m_lpObject->QueryInterface(kIID_IOleCommandTarget,
                                                   reinterpret_cast<void**>(&pCmdTarget));
    if (hr != S_OK) return hr;

    OLECMD cmd;
    cmd.cmdID = static_cast<const S_PrintInfoHead*>(pInfo)->m_bPreview != 0
                    ? OLECMDID_PRINTPREVIEW : OLECMDID_PRINT;
    cmd.cmdf = 0;
    hr = pCmdTarget->QueryStatus(nullptr, 1, &cmd, nullptr);
    if (hr == S_OK && (cmd.cmdf & (OLECMDF_SUPPORTED | OLECMDF_ENABLED)) ==
                          (OLECMDF_SUPPORTED | OLECMDF_ENABLED)) {
        hr = pCmdTarget->Exec(nullptr, cmd.cmdID, OLECMDEXECOPT_PROMPTUSER, nullptr, nullptr);
        if (hr == OLECMDERR_E_CANCELED) hr = S_OK;
    }
    pCmdTarget->Release();
    return hr;
}

// Symbol: ?GetCommandMap@COleDocObjectItem@@MEBAPEBUAFX_OLECMDMAP@@XZ
// const AFX_OLECMDMAP* COleDocObjectItem::GetCommandMap() const -- retail
// mfc140u 0x2567d0 is `lea 0x18032eae0,%rax ; ret`: it returns the class's own
// command map (the BEGIN_OLECMD_MAP body `return &theClass::commandMap;`).
// GetThisCommandMap below has the identical body and is folded onto it.
extern "C" const void* MS_ABI impl__GetCommandMap_COleDocObjectItem__MEBAPEBUAFX_OLECMDMAP__XZ(
        const COleDocObjectItem* pThis) {
    (void)pThis;
    return &kCommandMap_COleDocObjectItem;
}

// Symbol: ?GetHelpMenu@COleDocObjectItem@@MEAAPEAVCMenu@@AEAI@Z
extern "C" CMenu* MS_ABI impl__GetHelpMenu_COleDocObjectItem__MEAAPEAVCMenu__AEAI_Z(
    COleDocObjectItem* item, UINT* position) {
    if (!item || !position) return nullptr;
    CView* view = item->COleClientItem::m_retailTail.m_pView;
    auto* frame = view ? view->GetTopLevelFrame() : nullptr;
    if (!frame) return nullptr;
    HMENU handle = frame->m_retailPrefix.m_hMenuDefault;
    if (!handle) handle = ::GetMenu(frame->m_hWnd);
    const int count = ::GetMenuItemCount(handle);
    if (count <= 0) return nullptr;
    *position = count - 1;
    return impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(handle);
}

CMenu* COleDocObjectItem::GetHelpMenu(UINT& position) {
    return impl__GetHelpMenu_COleDocObjectItem__MEAAPEAVCMenu__AEAI_Z(this, &position);
}

// Symbol: ?GetPageCount@COleDocObjectItem@@QEAAHPEAJ0@Z
// BOOL COleDocObjectItem::GetPageCount(LPLONG pnFirstPage, LPLONG pcPages) --
// transcribed from retail mfc140u 0x255e20:
//     if (!SupportsIPrint()) return FALSE;
//     LONG nFirst, nPages;
//     HRESULT hr = m_pIPrint /*+0x100*/->GetPageInfo(&nFirst, &nPages); // vtable 0x20
//     if (pnFirstPage != NULL) *pnFirstPage = nFirst;
//     if (pcPages != NULL) *pcPages = nPages;
//     return SUCCEEDED(hr);                                   // `setns`
// The out-parameters are written whatever GetPageInfo returned, as in retail.
// Deviation: nFirst/nPages start at 0 here; retail leaves them uninitialised,
// so on a failing GetPageInfo that writes nothing retail stores stack garbage.
extern "C" int MS_ABI impl__GetPageCount_COleDocObjectItem__QEAAHPEAJ0_Z(
        COleDocObjectItem* pThis, LONG* pnFirstPage, LONG* pcPages) {
    if (!impl__SupportsIPrint_COleDocObjectItem__IEAAHXZ(pThis)) return FALSE;
    LONG nFirst = 0;
    LONG nPages = 0;
    HRESULT hr = ItemIPrint(pThis)->GetPageInfo(&nFirst, &nPages);
    if (pnFirstPage != nullptr) *pnFirstPage = nFirst;
    if (pcPages != nullptr) *pcPages = nPages;
    return SUCCEEDED(hr) ? TRUE : FALSE;
}

// Symbol: ?GetThisCommandMap@COleDocObjectItem@@KAPEBUAFX_OLECMDMAP@@XZ
// static const AFX_OLECMDMAP* COleDocObjectItem::GetThisCommandMap() --
// retail (mfc140) 0x255890 is `lea 0x18032c920,%rax ; ret`.  In mfc140u the
// body is identical-code-folded with GetCommandMap: the export table puts
// this ordinal (7185) and GetCommandMap's (5063) at the same RVA, 0x2567d0.
// Returns the same map as GetCommandMap above: empty, with
// CCmdTarget::GetThisCommandMap as its base.
extern "C" const void* MS_ABI impl__GetThisCommandMap_COleDocObjectItem__KAPEBUAFX_OLECMDMAP__XZ() {
    return &kCommandMap_COleDocObjectItem;
}

// Symbol: ?OnCmdMsg@COleDocObjectItem@@MEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
// BOOL COleDocObjectItem::OnCmdMsg(UINT nID, int nCode, void* pExtra,
//                                  AFX_CMDHANDLERINFO* pHandlerInfo)
// -- retail mfc140u 0x2567e0:
//     if (m_pView /*+0x98*/ != NULL &&
//         m_pView->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))   // vtable 0x28
//         return TRUE;
//     return CCmdTarget::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);  // direct call
// DEVIATION: only the second line is implemented. The item's m_pView is now
// named in RetailTailStorage, but this body still does not dispatch to it; the
// first retail branch remains to be implemented.
// The reinterpret_cast: retail's CDocItem derives CCmdTarget (retail afxole.h:
// `class CDocItem : public CCmdTarget`), so the CCmdTarget sub-object sits at
// offset 0 and retail passes `this` unchanged (`mov %rbx,%rcx`).  OpenMFC's
// CDocItem derives CObject instead, so the C++ conversion does not exist here;
// the pointer is passed through unchanged, exactly as retail does.
// Precondition inherited from the callee: the CCmdTarget::OnCmdMsg thunk
// (core/runtime/CCmdTarget.cpp) reaches GetMessageMap / GetCommandMap through
// retail vtable slots 12 / 13, so `this` must carry an MSVC-layout vtable --
// which is the case for the callers of this export (a client class's vtable
// referencing it).  An object built with OpenMFC's g++ COleDocObjectItem
// vtable has unrelated virtuals in those slots; do not call this on one.
extern "C" int MS_ABI impl__OnCmdMsg_COleDocObjectItem__MEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
        COleDocObjectItem* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo) {
    return impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
        reinterpret_cast<CCmdTarget*>(pThis), nID, nCode, pExtra, pHandlerInfo);
}

// Symbol: ?OnGetItemPosition@COleDocObjectItem@@MEAAXAEAVCRect@@@Z
// void COleDocObjectItem::OnGetItemPosition(CRect& rPosition) -- transcribed
// from the retail function entry RVA 0x246570 (mfc140u). The three
// instructions load m_pView from item +0x98, load that CView's m_hWnd at
// +0x40, then tail-jump to USER32!GetClientRect. The ANSI twin's function
// entry is RVA 0x244b70 (mfc140); iat.py resolves its ANSI import slot
// 0x1802c5358 to USER32!GetClientRect. The +0x98 overlay is asserted above.
extern "C" void MS_ABI impl__OnGetItemPosition_COleDocObjectItem__MEAAXAEAVCRect___Z(
        COleDocObjectItem* pThis, CRect* rPosition) {
    if (!pThis || !rPosition) return;
    rPosition->SetRectEmpty();
    CView* pView = static_cast<COleClientItem*>(pThis)->m_retailTail.m_pView;
    if (pView == nullptr) return;
    ::GetClientRect(pView->GetSafeHwnd(), static_cast<RECT*>(*rPosition));
}
void COleDocObjectItem::OnGetItemPosition(CRect& position) {
    impl__OnGetItemPosition_COleDocObjectItem__MEAAXAEAVCRect___Z(this, &position);
}

// Symbol: ?OnInsertMenus@COleDocObjectItem@@UEAAXPEAVCMenu@@PEAUtagOleMenuGroupWidths@@@Z
extern "C" void MS_ABI impl__OnInsertMenus_COleDocObjectItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z(
    COleDocObjectItem* item, CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (item) item->COleDocObjectItem::OnInsertMenus(shared, widths);
}

void COleDocObjectItem::OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (!widths) return;
    widths->width[0] = 1;
    widths->width[2] = widths->width[4] = 0;
    for (int group : {1, 3, 5}) {
        if (widths->width[group] == -1) widths->width[group] = 0;
    }

    if (shared && shared->m_hMenu) COleClientItem::OnRemoveMenus(shared);
    auto source = GetOleMenuResource(ContainerDocRef(), false);
    if (!source || !shared || !shared->m_hMenu) {
        widths->width[0] = 0;
        return;
    }
    UINT helpPosition = 0;
    auto* help = GetHelpMenu(helpPosition);

    auto& menu = GetClientItemState(this, true)->mergedMenus[shared->m_hMenu];
    menu.source = std::move(source);
    if (help) {
        wchar_t title[256]{};
        HMENU popup = ::GetSubMenu(help->m_hMenu, helpPosition);
        if (popup && ::GetMenuStringW(help->m_hMenu, helpPosition, title, 256, MF_BYPOSITION)) {
            if (HMENU wrapper = ::CreateMenu()) {
                MenuResource helpResource(wrapper, [](HMENU handle) {
                    while (::GetMenuItemCount(handle) > 0 && ::RemoveMenu(handle, 0, MF_BYPOSITION)) {
                    }
                    ::DestroyMenu(handle);
                });
                const auto* module = reinterpret_cast<const BYTE*>(impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ());
                const auto* app = *reinterpret_cast<const wchar_t* const*>(module + 0x20);
                std::wstring label = app && *app ? std::wstring(app) + L" " : std::wstring{};
                label += title;
                label.erase(std::remove(label.begin(), label.end(), L'&'), label.end());
                if (::AppendMenuW(wrapper, MF_POPUP, reinterpret_cast<UINT_PTR>(popup), label.c_str()) &&
                    ::AppendMenuW(shared->m_hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(wrapper), title)) {
                    menu.help = std::move(helpResource);
                    widths->width[5] = 1;
                }
            }
        }
    }
    impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(
        shared->m_hMenu, menu.source.get(), widths->width, 0, TRUE);
}

// Symbol: ?OnRemoveMenus@COleDocObjectItem@@UEAAXPEAVCMenu@@@Z
extern "C" void MS_ABI impl__OnRemoveMenus_COleDocObjectItem__UEAAXPEAVCMenu___Z(
    COleDocObjectItem* item, CMenu* shared) {
    if (item) item->COleDocObjectItem::OnRemoveMenus(shared);
}

void COleDocObjectItem::OnRemoveMenus(CMenu* shared) {
    m_retailTail.m_bInHelpMenu = FALSE;
    COleClientItem::OnRemoveMenus(shared);
}

// Symbol: ?QueryCommand@COleDocObjectItem@@QEAAJKPEAKPEAU_tagOLECMDTEXT@@PEBU_GUID@@@Z
// HRESULT COleDocObjectItem::QueryCommand(ULONG nCmdID, DWORD* pdwStatus,
//                                         OLECMDTEXT* pCmdText,
//                                         const GUID* pguidCmdGroup)
// -- transcribed from retail mfc140u 0x255d10 (by export ordinal; mfc140
// 0x254de0):
//     IOleCommandTarget* p = _AfxQueryInterface(m_lpObject, IID_IOleCommandTarget);
//     HRESULT hr = E_NOTIMPL;
//     if (p != NULL) {
//         OLECMD cmd = { nCmdID, 0 };
//         hr = p->QueryStatus(pguidCmdGroup, 1, &cmd, pCmdText); // vtable 0x18
//         if (hr == S_OK) *pdwStatus = cmd.cmdf;
//     }
//     _AfxRelease(&p);
//     return hr;
// Deviation: a NULL m_lpObject is treated as a failed QueryInterface (E_NOTIMPL);
// retail's helper dereferences it unchecked.
extern "C" long MS_ABI impl__QueryCommand_COleDocObjectItem__QEAAJKPEAKPEAU_tagOLECMDTEXT__PEBU_GUID___Z(
        COleDocObjectItem* pThis, ULONG nCmdID, DWORD* pdwStatus, OLECMDTEXT* pCmdText,
        const GUID* pguidCmdGroup) {
    IOleCommandTarget* pCmdTarget = pThis->m_lpObject != nullptr
        ? QueryIface<IOleCommandTarget>(pThis->m_lpObject, kIID_IOleCommandTarget)
        : nullptr;
    HRESULT hr = E_NOTIMPL;
    if (pCmdTarget != nullptr) {
        OLECMD cmd;
        cmd.cmdID = nCmdID;
        cmd.cmdf = 0;
        hr = pCmdTarget->QueryStatus(pguidCmdGroup, 1, &cmd, pCmdText);
        if (hr == S_OK) *pdwStatus = cmd.cmdf;
    }
    ReleaseAndClear(pCmdTarget);
    return hr;
}

// Symbol: ?Release@COleDocObjectItem@@UEAAXW4tagOLECLOSE@@@Z
// void COleDocObjectItem::Release(OLECLOSE dwCloseOption) -- transcribed from
// retail mfc140u 0x255c40 (by export ordinal; mfc140 0x254d10):
//     _AfxRelease(&m_pActiveView);                       // +0xf8
//     if (m_pIPrint != (LPPRINT)-1) _AfxRelease(&m_pIPrint);   // +0x100
//     COleClientItem::Release(dwCloseOption);            // tail jump, direct
// A cached -1 ("IPrint unsupported") in m_pIPrint is left in place.
// m_pActiveView / m_pIPrint are the pinned retail offsets (see the layout
// note at the top of this section); the base Release is OpenMFC's own thunk,
// whose deviations from retail are documented in COleClientItem.cpp.
extern "C" void MS_ABI impl__Release_COleDocObjectItem__UEAAXW4tagOLECLOSE___Z(
        COleDocObjectItem* pThis, OLECLOSE dwCloseOption) {
    if (pThis) pThis->COleDocObjectItem::Release(dwCloseOption);
}
void COleDocObjectItem::Release(OLECLOSE closeOption) {
    ReleaseDocumentView();
    COleClientItem::Release(closeOption);
}
void COleDocObjectItem::ReleaseDocumentView() {
    if (auto* view = std::exchange(m_retailTail.m_pActiveView, nullptr)) view->Release();
    if (m_retailTail.m_pIPrint != kIPrintUnsupported) {
        if (auto* print = std::exchange(m_retailTail.m_pIPrint, nullptr)) print->Release();
    }
}

// Symbol: ?SupportsIPrint@COleDocObjectItem@@IEAAHXZ
// BOOL COleDocObjectItem::SupportsIPrint() -- transcribed from retail mfc140u
// 0x255da0 (by export ordinal; mfc140 0x254e70):
//     if (m_pIPrint /*+0x100*/ == NULL) {
//         m_pIPrint = _AfxQueryInterface(m_lpObject, IID_IPrint);
//         if (m_pIPrint == NULL) {
//             if (FAILED(::OleRun(m_lpObject))) {       // IAT: ole32!OleRun
//                 m_pIPrint = (LPPRINT)-1;
//                 return FALSE;
//             }
//             m_pIPrint = _AfxQueryInterface(m_lpObject, IID_IPrint);
//             if (m_pIPrint == NULL) return FALSE;
//         }
//     }
//     return m_pIPrint != (LPPRINT)-1;
// Deviation: with a NULL m_lpObject this returns FALSE without touching
// m_pIPrint; retail dereferences m_lpObject unchecked.
extern "C" int MS_ABI impl__SupportsIPrint_COleDocObjectItem__IEAAHXZ(COleDocObjectItem* pThis) {
    IPrint*& pIPrint = ItemIPrint(pThis);
    if (pIPrint == nullptr) {
        if (pThis->m_lpObject == nullptr) return FALSE;
        pIPrint = QueryIface<IPrint>(pThis->m_lpObject, kIID_IPrint);
        if (pIPrint == nullptr) {
            if (FAILED(::OleRun(pThis->m_lpObject))) {
                pIPrint = kIPrintUnsupported;
                return FALSE;
            }
            pIPrint = QueryIface<IPrint>(pThis->m_lpObject, kIID_IPrint);
            if (pIPrint == nullptr) return FALSE;
        }
    }
    return pIPrint != kIPrintUnsupported ? TRUE : FALSE;
}

// Symbol: ?ActivateMe@XOleDocumentSite@COleDocObjectItem@@UEAAJPEAUIOleDocumentView@@@Z
extern "C" long MS_ABI impl__ActivateMe_XOleDocumentSite_COleDocObjectItem__UEAAJPEAUIOleDocumentView___Z(
    void* part, IOleDocumentView* view) {
    if (!part) return E_FAIL;
    auto* site = static_cast<COleDocObjectItem::XOleDocumentSite*>(part);
    return site->COleDocObjectItem::XOleDocumentSite::ActivateMe(view);
}

namespace {
COleDocObjectItem* ItemFromDocumentSite(COleDocObjectItem::XOleDocumentSite* part) {
    constexpr auto offset = offsetof(COleDocObjectItem, m_retailTail) +
        offsetof(COleDocObjectItem::RetailTailStorage, m_xOleDocumentSite);
    return reinterpret_cast<COleDocObjectItem*>(reinterpret_cast<BYTE*>(part) - offset);
}
}

HRESULT STDMETHODCALLTYPE COleDocObjectItem::XOleDocumentSite::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
        ItemFromDocumentSite(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleDocObjectItem::XOleDocumentSite::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ItemFromDocumentSite(this));
}
ULONG STDMETHODCALLTYPE COleDocObjectItem::XOleDocumentSite::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ItemFromDocumentSite(this));
}

HRESULT STDMETHODCALLTYPE COleDocObjectItem::XOleDocumentSite::ActivateMe(IOleDocumentView* view) {
    auto* item = ItemFromDocumentSite(this);
    openmfc::detail::CmdTargetModuleScope module(item->m_pModuleState);
    if (!item->GetClientSite()) return E_FAIL;
    auto* inPlace = static_cast<IOleInPlaceSite*>(item->GetInterface(&IID_IOleInPlaceSite));
    if (!inPlace) return E_FAIL;

    auto& tail = item->m_retailTail;
    if (tail.m_pActiveView &&
        (tail.m_pActiveView == view || (!view && item->COleClientItem::m_retailTail.m_pView))) {
        item->ActivateAndShow();
        return S_OK;
    }
    if (!view) {
        if (!item->m_lpObject) return E_FAIL;
        auto* document = QueryIface<IOleDocument>(item->m_lpObject, IID_IOleDocument);
        if (!document) return E_FAIL;
        const HRESULT created = document->CreateView(inPlace, nullptr, 0, &view);
        document->Release();
        if (FAILED(created) || !view) {
            if (view) view->Release();
            return E_OUTOFMEMORY;
        }
    } else {
        const HRESULT attached = view->SetInPlaceSite(inPlace);
        if (FAILED(attached)) return attached;
        view->AddRef();
    }

    if (auto* previous = std::exchange(tail.m_pActiveView, view)) {
        auto* print = std::exchange(tail.m_pIPrint, nullptr);
        previous->Show(FALSE);
        previous->UIActivate(FALSE);
        previous->Release();
        if (print && print != kIPrintUnsupported) print->Release();
    }
    if (tail.m_pActiveView == view) item->ActivateAndShow();
    return S_OK;
}
