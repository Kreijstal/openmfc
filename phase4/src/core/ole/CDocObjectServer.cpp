// CDocObjectServer: an ActiveX document. Next to a COleServerDoc it supplies the
// interfaces that let a container show the document in its whole window
// (IOleDocument, IOleDocumentView), send it commands (IOleCommandTarget) and
// print it (IPrint). IOleObject is the one of the owning document.

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxdocob.h"
#include "openmfc/afxmsg_.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/OlePrintDevice.h"
#include <algorithm>
#include <new>
#include <utility>

extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT id, UINT type, UINT help);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDocObjectServer__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocIPFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__GetItemPosition_COleServerDoc__QEBAXPEAUtagRECT___Z(const COleServerDoc* document, RECT* position);

// ---- defined further down ----
extern "C" int MS_ABI impl__DoPreparePrinting_CDocObjectServer__IEAAHPEAVCView__PEAUCPrintInfo___Z(void*, CView*, void*);
extern "C" void MS_ABI impl__DoBeginPrinting_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(void*, CView*, void*, void*);
extern "C" void MS_ABI impl__DoPrepareDC_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(void*, CView*, void*, void*);
extern "C" void MS_ABI impl__DoPrint_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(void*, CView*, void*, void*);
extern "C" void MS_ABI impl__DoEndPrinting_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(void*, CView*, void*, void*);
extern "C" CFrameWnd* MS_ABI impl__GetControllingFrame_CDocObjectServer__QEBAPEAVCOleDocIPFrameWnd__XZ(const void*);
extern "C" long MS_ABI impl__OnExecOleCmd_CDocObjectServer__IEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(
    void*, const GUID*, DWORD, DWORD, VARIANTARG*, VARIANTARG*);
extern "C" void MS_ABI impl__OnSetItemRects_CDocObjectServer__IEAAXPEAUtagRECT__0_Z(void*, RECT*, RECT*);

using openmfc::detail::CmdTargetModuleScope;

namespace {
constexpr LONG kNoInitialPage = -1;
constexpr WORD kLastPage = 0xFFFF;               // of the print dialog: the number of pages is not known
constexpr UINT kIdFailedToStartPrint = 0xF106;   // AFX_IDP_FAILED_TO_START_PRINT
constexpr HRESULT kPrintCancelled = 0x80040160L; // PRINT_E_CANCELLED of afxdocob.h

// The exported functions get the interface part.
template<class Part> CDocObjectServer* ServerOf(void* part) { return static_cast<Part*>(part)->Server(); }

// IOleObject is implemented by the document.
template<class Call> HRESULT OwnerObject(void* part, Call call) {
    auto* server = ServerOf<CDocObjectServer::XOleObject>(part);
    CmdTargetModuleScope state(server->m_pModuleState);
    COleServerDoc* owner = server->m_pOwner;
    return owner ? call(static_cast<IOleObject*>(&owner->m_retailTail.m_xOleObject)) : E_UNEXPECTED;
}

// ---- the state of a view in a stream ----
template<class Use> HRESULT UseViewState(IStream* stream, UINT mode, Use use) {
    if (!stream) return E_POINTER;
    COleStreamFile file(stream);
    CArchive archive(&file, mode);
    HRESULT result = S_OK;
    try {
        use(archive);
        archive.Close();
    } catch (CException* error) {
        // Only an OLE exception tells what went wrong.
        result = error->IsKindOf(COleException::GetThisClass()) ? static_cast<COleException*>(error)->m_sc : E_UNEXPECTED;
        error->Delete();
        archive.Abort();
    }
    file.Detach();
    return result;
}

// ---- commands ----
CString CommandText(const COleCmdUI& state, const OLECMDTEXT& request) {
    const int room = static_cast<int>((std::min<ULONG>)(request.cwBuf, INT_MAX));
    return state.m_strText.Left((std::max)(room - 1, 0));
}

// ---- printing ----
CView* PrintedView(COleServerDoc* document) {
    void* position = document ? document->GetFirstViewPosition() : nullptr;
    return position ? document->GetNextView(position) : nullptr;
}

const wchar_t* DeviceText(const DVTARGETDEVICE& device, WORD offset) {
    return offset ? reinterpret_cast<const wchar_t*>(reinterpret_cast<const BYTE*>(&device) + offset) : nullptr;
}
HDC CreateDeviceContext(const DVTARGETDEVICE& device) {
    const void* mode = DeviceText(device, device.tdExtDevmodeOffset);
    return ::CreateDCW(DeviceText(device, device.tdDriverNameOffset), DeviceText(device, device.tdDeviceNameOffset),
                       DeviceText(device, device.tdPortNameOffset), static_cast<const DEVMODEW*>(mode));
}

bool Contains(const PAGESET* pages, UINT page) {
    if (!pages) return true;
    if (!(page % 2 ? pages->fOddPages : pages->fEvenPages)) return false;
    if (!pages->cPageRange) return true;
    const LONG number = static_cast<LONG>(page);
    return std::any_of(pages->rgPages, pages->rgPages + pages->cPageRange, [=](const PAGERANGE& range) {
        return range.nFromPage <= number && number <= range.nToPage;
    });
}

// Writes the pages into the set of the container, if that has room, or into a new one.
HRESULT ReturnPages(PAGESET*& pages, WORD first, WORD last) {
    if (pages && !pages->cPageRange) return E_INVALIDARG;
    if (!pages) pages = static_cast<PAGESET*>(::CoTaskMemAlloc(sizeof(PAGESET)));
    if (!pages) return E_OUTOFMEMORY;
    *pages = {sizeof(PAGESET), TRUE, TRUE, 1, {{first, last}}};
    return S_OK;
}

// A device context that belongs to somebody else.
struct PrintDC : CDC {
    explicit PrintDC(HDC device) { Attach(device); m_bPrinting = TRUE; }
    ~PrintDC() { Detach(); }
};

// Prints the pages between the two pages of the dialog that are in the set. It
// returns false if the container wants to stop.
bool PrintPages(CDocObjectServer* server, CView* view, CDC& dc, CPrintInfo& info, const PAGESET* pages,
                IContinueCallback* callback, LONG& printed) {
    const PRINTDLGW& dialog = info.m_pPD->m_pd;
    const auto inside = [&](int page) { return (std::min<int>)((std::max<int>)(page, dialog.nMinPage), dialog.nMaxPage); };
    const int first = inside(dialog.nFromPage), last = inside(dialog.nToPage);
    const int step = first <= last ? 1 : -1;
    info.m_nCurPage = first;
    // The view may change the current page.
    for (; (last - static_cast<int>(info.m_nCurPage)) * step >= 0; info.m_nCurPage += step) {
        if (!Contains(pages, info.m_nCurPage)) continue;
        info.m_bContinuePrinting = TRUE;
        impl__DoPrepareDC_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(server, view, &dc, &info);
        if (!info.m_bContinuePrinting) break;
        info.m_rectDraw.SetRect(0, 0, ::GetDeviceCaps(dc.m_hDC, HORZRES), ::GetDeviceCaps(dc.m_hDC, VERTRES));
        ::DPtoLP(dc.m_hDC, reinterpret_cast<POINT*>(&info.m_rectDraw), 2);
        // A new page has the attributes of the device again.
        ::StartPage(dc.m_hDC);
        impl__DoPrepareDC_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(server, view, &dc, &info);
        const LONG page = static_cast<LONG>(info.m_nCurPage);
        const bool stop = callback && callback->FContinuePrinting(page, page + server->m_nFirstPage, nullptr) != S_OK;
        impl__DoPrint_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(server, view, &dc, &info);
        ::EndPage(dc.m_hDC);
        if (stop) return false;
        ++printed;
    }
    return true;
}
}  // namespace

//=============================================================================
// Construction and lifetime
//=============================================================================
// Symbol: ??0CDocObjectServer@@QEAA@PEAVCOleServerDoc@@PEAUIOleDocumentSite@@@Z
extern "C" void* MS_ABI impl___0CDocObjectServer__QEAA_PEAVCOleServerDoc__PEAUIOleDocumentSite___Z(
    void* storage, COleServerDoc* owner, IOleDocumentSite* site) {
    return new (storage) CDocObjectServer(owner, site);
}

CDocObjectServer::CDocObjectServer(COleServerDoc* owner, IOleDocumentSite* site)
    : m_pDocSite(site), m_pOwner(owner) {
    if (owner) owner->m_bCompoundFile = TRUE;
}
CDocObjectServer::~CDocObjectServer() {
    if (auto* site = std::exchange(m_pViewSite, nullptr)) site->Release();
    if (auto* site = std::exchange(m_pDocSite, nullptr)) site->Release();
}
CRuntimeClass* CDocObjectServer::GetRuntimeClass() const {
    return impl__GetThisClass_CDocObjectServer__SAPEAUCRuntimeClass__XZ();
}
const AFX_INTERFACEMAP* CDocObjectServer::GetInterfaceMap() const {
    return &openmfc::detail::interfacemaps::g_imap_CDocObjectServer;
}

namespace openmfc::detail::olecore {
ULONG AddRefDocObjectServer(CDocObjectServer* server) {
    CmdTargetModuleScope state(server->m_pModuleState);
    CCmdTarget* lifetime = !server->m_pOuterUnknown && server->m_pOwner
        ? static_cast<CCmdTarget*>(server->m_pOwner) : server;
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(lifetime);
}
ULONG ReleaseDocObjectServer(CDocObjectServer* server) {
    CmdTargetModuleScope state(server->m_pModuleState);
    CCmdTarget* lifetime = !server->m_pOuterUnknown && server->m_pOwner
        ? static_cast<CCmdTarget*>(server->m_pOwner) : server;
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(lifetime);
}
HRESULT QueryDocObjectServer(CDocObjectServer* server, bool queryOwner, REFIID iid, void** result) {
    if (!result) return E_POINTER;
    CmdTargetModuleScope state(server->m_pModuleState);
    if (queryOwner && server->m_pOwner)
        return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(server->m_pOwner, &iid, result);
    if (server->m_pOuterUnknown) return server->m_pOuterUnknown->QueryInterface(iid, result);
    *result = server->GetInterface(&iid);
    if (!*result) return E_NOINTERFACE;
    AddRefDocObjectServer(server);
    return S_OK;
}
}

// Symbol: ??1CDocObjectServer@@UEAA@XZ
extern "C" void MS_ABI impl___1CDocObjectServer__UEAA_XZ(CDocObjectServer* server) {
    if (server) server->CDocObjectServer::~CDocObjectServer();
}

//=============================================================================
// The document site
//=============================================================================
// Symbol: ?ActivateDocObject@CDocObjectServer@@QEAAXXZ
extern "C" void MS_ABI impl__ActivateDocObject_CDocObjectServer__QEAAXXZ(CDocObjectServer* server) {
    if (server) server->ActivateDocObject();
}
void CDocObjectServer::ActivateDocObject() {
    RequestActivation();
}
HRESULT CDocObjectServer::RequestActivation() {
    if (!m_pDocSite || !m_pOwner || m_pOwner->m_retailTail.m_pDocObjectServer != this) return OLE_E_NOTRUNNING;
    // The container may replace the site during the call.
    auto* site = m_pDocSite;
    site->AddRef();
    const HRESULT result = site->ActivateMe(nullptr);
    site->Release();
    return result;
}

// Symbol: ?ReleaseDocSite@CDocObjectServer@@QEAAXXZ
extern "C" void MS_ABI impl__ReleaseDocSite_CDocObjectServer__QEAAXXZ(void* pThis) {
    if (pThis) static_cast<CDocObjectServer*>(pThis)->ReleaseDocSite();
}
void CDocObjectServer::ReleaseDocSite() {
    SetDocSite(nullptr);
}

// Symbol: ?SetDocSite@CDocObjectServer@@QEAAXPEAUIOleDocumentSite@@@Z
extern "C" void MS_ABI impl__SetDocSite_CDocObjectServer__QEAAXPEAUIOleDocumentSite___Z(
    CDocObjectServer* server, IOleDocumentSite* site) {
    if (server) server->SetDocSite(site);
}
void CDocObjectServer::SetDocSite(IOleDocumentSite* site) {
    if (auto* previous = std::exchange(m_pDocSite, site)) previous->Release();
}

//=============================================================================
// Overridables and helpers
//=============================================================================
// Symbol: ?GetControllingFrame@CDocObjectServer@@QEBAPEAVCOleDocIPFrameWnd@@XZ
extern "C" CFrameWnd* MS_ABI impl__GetControllingFrame_CDocObjectServer__QEBAPEAVCOleDocIPFrameWnd__XZ(
    const void* pThis) {
    const COleServerDoc* owner = static_cast<const CDocObjectServer*>(pThis)->m_pOwner;
    COleIPFrameWnd* frame = owner ? owner->m_retailTail.m_pInPlaceFrame : nullptr;
    return frame && frame->IsKindOf(impl__GetThisClass_COleDocIPFrameWnd__SAPEAUCRuntimeClass__XZ()) ? frame : nullptr;
}

// Symbol: ?OnActivateView@CDocObjectServer@@MEAAJXZ
extern "C" long MS_ABI impl__OnActivateView_CDocObjectServer__MEAAJXZ(void* server) {
    return server ? static_cast<CDocObjectServer*>(server)->CDocObjectServer::OnActivateView() : E_UNEXPECTED;
}
HRESULT CDocObjectServer::OnActivateView() {
    if (!m_pOwner) return E_UNEXPECTED;
    return m_pViewSite ? m_pOwner->ActivateInPlace(m_pViewSite, true) : E_FAIL;
}

// The state of a view has no data by default.
// Symbol: ?OnApplyViewState@CDocObjectServer@@MEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__OnApplyViewState_CDocObjectServer__MEAAXAEAVCArchive___Z(void*, CArchive&) {}
// Symbol: ?OnSaveViewState@CDocObjectServer@@MEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__OnSaveViewState_CDocObjectServer__MEAAXAEAVCArchive___Z(void*, CArchive&) {}

// Symbol: ?OnCloseDocument@CDocObjectServer@@UEAAXXZ
extern "C" void MS_ABI impl__OnCloseDocument_CDocObjectServer__UEAAXXZ(void* pThis) {
    auto* server = static_cast<CDocObjectServer*>(pThis);
    server->ReleaseDocSite();
    if (server->m_pOwner) server->m_pOwner->OnCloseDocument();   // deletes both
}

// Symbol: ?OnExecOleCmd@CDocObjectServer@@IEAAJPEBU_GUID@@KKPEAUtagVARIANT@@1@Z
extern "C" long MS_ABI impl__OnExecOleCmd_CDocObjectServer__IEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(
    void* pThis, const GUID* pguidCmdGroup, DWORD nCmdID, DWORD nCmdExecOpt,
    VARIANTARG* pvarargIn, VARIANTARG* pvarargOut) {
    COleServerDoc* owner = static_cast<CDocObjectServer*>(pThis)->m_pOwner;
    return owner ? owner->OnExecOleCmd(pguidCmdGroup, nCmdID, nCmdExecOpt, pvarargIn, pvarargOut) : E_NOTIMPL;
}

// Symbol: ?OnSetItemRects@CDocObjectServer@@IEAAXPEAUtagRECT@@0@Z
extern "C" void MS_ABI impl__OnSetItemRects_CDocObjectServer__IEAAXPEAUtagRECT__0_Z(
    void* pThis, RECT* lpPosRect, RECT* lpClipRect) {
    if (COleServerDoc* owner = static_cast<CDocObjectServer*>(pThis)->m_pOwner) owner->OnSetItemRects(lpPosRect, lpClipRect);
}

// The view prints like for the commands of a frame window.
// Symbol: ?DoPreparePrinting@CDocObjectServer@@IEAAHPEAVCView@@PEAUCPrintInfo@@@Z
extern "C" int MS_ABI impl__DoPreparePrinting_CDocObjectServer__IEAAHPEAVCView__PEAUCPrintInfo___Z(
    void*, CView* pView, void* pInfo) {
    return pView->OnPreparePrinting(pInfo);
}
// Symbol: ?DoBeginPrinting@CDocObjectServer@@IEAAXPEAVCView@@PEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__DoBeginPrinting_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(
    void*, CView* pView, void* pDC, void* pInfo) {
    pView->OnBeginPrinting(pDC, pInfo);
}
// Symbol: ?DoPrepareDC@CDocObjectServer@@IEAAXPEAVCView@@PEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__DoPrepareDC_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(
    void*, CView* pView, void* pDC, void* pInfo) {
    pView->OnPrepareDC(static_cast<CDC*>(pDC), pInfo);
}
// Symbol: ?DoPrint@CDocObjectServer@@IEAAXPEAVCView@@PEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__DoPrint_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(
    void*, CView* pView, void* pDC, void* pInfo) {
    pView->OnPrint(static_cast<CDC*>(pDC), pInfo);
}
// Symbol: ?DoEndPrinting@CDocObjectServer@@IEAAXPEAVCView@@PEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__DoEndPrinting_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(
    void*, CView* pView, void* pDC, void* pInfo) {
    pView->OnEndPrinting(pDC, pInfo);
}

//=============================================================================
// IOleObject
//=============================================================================
// The document attaches the document site of the client to its server. Another
// server object of the same document asks for that site itself.
// Symbol: ?SetClientSite@XOleObject@CDocObjectServer@@UEAAJPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__SetClientSite_XOleObject_CDocObjectServer__UEAAJPEAUIOleClientSite___Z(
    void* part, IOleClientSite* client) {
    auto* server = ServerOf<CDocObjectServer::XOleObject>(part);
    COleServerDoc* owner = server->m_pOwner;
    if (!owner) return E_UNEXPECTED;
    // Without a client the document deletes its server.
    const bool attachedToOwner = owner->m_retailTail.m_pDocObjectServer == server;
    const HRESULT attached = owner->m_retailTail.m_xOleObject.SetClientSite(client);
    if (FAILED(attached)) return attached;
    if (attachedToOwner) return client && !server->m_pDocSite ? E_NOINTERFACE : S_OK;

    IOleDocumentSite* site = nullptr;
    const HRESULT result = client
        ? client->QueryInterface(IID_IOleDocumentSite, reinterpret_cast<void**>(&site))
        : S_OK;
    server->SetDocSite(site);
    return result;
}

// Symbol: ?GetClientSite@XOleObject@CDocObjectServer@@UEAAJPEAPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__GetClientSite_XOleObject_CDocObjectServer__UEAAJPEAPEAUIOleClientSite___Z(
    void* pThis, IOleClientSite** ppClientSite) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->GetClientSite(ppClientSite); });
}

// Symbol: ?SetHostNames@XOleObject@CDocObjectServer@@UEAAJPEB_W0@Z
extern "C" long MS_ABI impl__SetHostNames_XOleObject_CDocObjectServer__UEAAJPEB_W0_Z(
    void* pThis, const wchar_t* szContainerApp, const wchar_t* szContainerObj) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->SetHostNames(szContainerApp, szContainerObj); });
}

// Symbol: ?Close@XOleObject@CDocObjectServer@@UEAAJK@Z
extern "C" long MS_ABI impl__Close_XOleObject_CDocObjectServer__UEAAJK_Z(
    void* pThis, unsigned long dwSaveOption) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->Close(dwSaveOption); });
}

// Symbol: ?SetMoniker@XOleObject@CDocObjectServer@@UEAAJKPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__SetMoniker_XOleObject_CDocObjectServer__UEAAJKPEAUIMoniker___Z(
    void* pThis, unsigned long dwWhichMoniker, IMoniker* pmk) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->SetMoniker(dwWhichMoniker, pmk); });
}

// Symbol: ?GetMoniker@XOleObject@CDocObjectServer@@UEAAJKKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__GetMoniker_XOleObject_CDocObjectServer__UEAAJKKPEAPEAUIMoniker___Z(
    void* pThis, unsigned long dwAssign, unsigned long dwWhichMoniker, IMoniker** ppmk) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->GetMoniker(dwAssign, dwWhichMoniker, ppmk); });
}

// Symbol: ?InitFromData@XOleObject@CDocObjectServer@@UEAAJPEAUIDataObject@@HK@Z
extern "C" long MS_ABI impl__InitFromData_XOleObject_CDocObjectServer__UEAAJPEAUIDataObject__HK_Z(
    void* pThis, IDataObject* pDataObject, int fCreation, unsigned long dwReserved) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->InitFromData(pDataObject, fCreation, dwReserved); });
}

// Symbol: ?GetClipboardData@XOleObject@CDocObjectServer@@UEAAJKPEAPEAUIDataObject@@@Z
extern "C" long MS_ABI impl__GetClipboardData_XOleObject_CDocObjectServer__UEAAJKPEAPEAUIDataObject___Z(
    void* pThis, unsigned long dwReserved, IDataObject** ppDataObject) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->GetClipboardData(dwReserved, ppDataObject); });
}

// Symbol: ?DoVerb@XOleObject@CDocObjectServer@@UEAAJJPEAUtagMSG@@PEAUIOleClientSite@@JPEAUHWND__@@PEBUtagRECT@@@Z
extern "C" long MS_ABI impl__DoVerb_XOleObject_CDocObjectServer__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(
    void* pThis, long iVerb, MSG* lpmsg, IOleClientSite* pActiveSite, long lindex,
    HWND hwndParent, const RECT* lprcPosRect) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->DoVerb(iVerb, lpmsg, pActiveSite, lindex, hwndParent, lprcPosRect); });
}

// Symbol: ?EnumVerbs@XOleObject@CDocObjectServer@@UEAAJPEAPEAUIEnumOLEVERB@@@Z
extern "C" long MS_ABI impl__EnumVerbs_XOleObject_CDocObjectServer__UEAAJPEAPEAUIEnumOLEVERB___Z(
    void* pThis, IEnumOLEVERB** ppenumOleVerb) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->EnumVerbs(ppenumOleVerb); });
}

// Symbol: ?Update@XOleObject@CDocObjectServer@@UEAAJXZ
extern "C" long MS_ABI impl__Update_XOleObject_CDocObjectServer__UEAAJXZ(
    void* pThis) {
    return OwnerObject(pThis, [](IOleObject* object) { return object->Update(); });
}

// Symbol: ?IsUpToDate@XOleObject@CDocObjectServer@@UEAAJXZ
extern "C" long MS_ABI impl__IsUpToDate_XOleObject_CDocObjectServer__UEAAJXZ(
    void* pThis) {
    return OwnerObject(pThis, [](IOleObject* object) { return object->IsUpToDate(); });
}

// Symbol: ?GetUserClassID@XOleObject@CDocObjectServer@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetUserClassID_XOleObject_CDocObjectServer__UEAAJPEAU_GUID___Z(
    void* pThis, CLSID* pClsid) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->GetUserClassID(pClsid); });
}

// Symbol: ?GetUserType@XOleObject@CDocObjectServer@@UEAAJKPEAPEA_W@Z
extern "C" long MS_ABI impl__GetUserType_XOleObject_CDocObjectServer__UEAAJKPEAPEA_W_Z(
    void* pThis, unsigned long dwFormOfType, wchar_t** pszUserType) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->GetUserType(dwFormOfType, pszUserType); });
}

// The container gives the document the size of its window (SetRect).
// Symbol: ?SetExtent@XOleObject@CDocObjectServer@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__SetExtent_XOleObject_CDocObjectServer__UEAAJKPEAUtagSIZE___Z(
    void*, unsigned long, SIZE*) {
    return E_FAIL;
}

// Symbol: ?GetExtent@XOleObject@CDocObjectServer@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetExtent_XOleObject_CDocObjectServer__UEAAJKPEAUtagSIZE___Z(
    void* pThis, unsigned long dwDrawAspect, SIZE* psizel) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->GetExtent(dwDrawAspect, psizel); });
}

// Symbol: ?Advise@XOleObject@CDocObjectServer@@UEAAJPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__Advise_XOleObject_CDocObjectServer__UEAAJPEAUIAdviseSink__PEAK_Z(
    void* pThis, IAdviseSink* pAdvSink, unsigned long* pdwConnection) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->Advise(pAdvSink, pdwConnection); });
}

// Symbol: ?Unadvise@XOleObject@CDocObjectServer@@UEAAJK@Z
extern "C" long MS_ABI impl__Unadvise_XOleObject_CDocObjectServer__UEAAJK_Z(
    void* pThis, unsigned long dwConnection) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->Unadvise(dwConnection); });
}

// Symbol: ?EnumAdvise@XOleObject@CDocObjectServer@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumAdvise_XOleObject_CDocObjectServer__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pThis, IEnumSTATDATA** ppenumAdvise) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->EnumAdvise(ppenumAdvise); });
}

// Symbol: ?GetMiscStatus@XOleObject@CDocObjectServer@@UEAAJKPEAK@Z
extern "C" long MS_ABI impl__GetMiscStatus_XOleObject_CDocObjectServer__UEAAJKPEAK_Z(
    void* pThis, unsigned long dwAspect, unsigned long* pdwStatus) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->GetMiscStatus(dwAspect, pdwStatus); });
}

// Symbol: ?SetColorScheme@XOleObject@CDocObjectServer@@UEAAJPEAUtagLOGPALETTE@@@Z
extern "C" long MS_ABI impl__SetColorScheme_XOleObject_CDocObjectServer__UEAAJPEAUtagLOGPALETTE___Z(
    void* pThis, LOGPALETTE* pLogpal) {
    return OwnerObject(pThis, [&](IOleObject* object) { return object->SetColorScheme(pLogpal); });
}

//=============================================================================
// IOleDocument
//=============================================================================
// Symbol: ?CreateView@XOleDocument@CDocObjectServer@@UEAAJPEAUIOleInPlaceSite@@PEAUIStream@@KPEAPEAUIOleDocumentView@@@Z
// There is one view. It can be created again after CloseView.
extern "C" long MS_ABI impl__CreateView_XOleDocument_CDocObjectServer__UEAAJPEAUIOleInPlaceSite__PEAUIStream__KPEAPEAUIOleDocumentView___Z(
    void* pThis, IOleInPlaceSite* pIPSite, IStream* pstm, unsigned long dwReserved, IOleDocumentView** ppView) {
    if (!ppView) return E_POINTER;
    *ppView = nullptr;
    auto* server = ServerOf<CDocObjectServer::XOleDocument>(pThis);
    CmdTargetModuleScope state(server->m_pModuleState);
    if (dwReserved || server->m_pViewSite) return E_FAIL;
    IOleDocumentView* view = &server->m_xOleDocumentView;
    if (pIPSite) view->SetInPlaceSite(pIPSite);
    view->AddRef();
    *ppView = view;
    // A view without its former state is still usable: it stays attached.
    return pstm ? view->ApplyViewState(pstm) : S_OK;
}

// Symbol: ?EnumViews@XOleDocument@CDocObjectServer@@UEAAJPEAPEAUIEnumOleDocumentViews@@PEAPEAUIOleDocumentView@@@Z
// A single view is returned without an enumerator.
extern "C" long MS_ABI impl__EnumViews_XOleDocument_CDocObjectServer__UEAAJPEAPEAUIEnumOleDocumentViews__PEAPEAUIOleDocumentView___Z(
    void* part, void** enumerator, IOleDocumentView** view) {
    if (!enumerator) return E_POINTER;
    *enumerator = nullptr;
    if (!part || !view) return E_POINTER;
    auto* document = static_cast<CDocObjectServer::XOleDocument*>(part);
    return document->QueryInterface(IID_IOleDocumentView, reinterpret_cast<void**>(view));
}

// Symbol: ?GetDocMiscStatus@XOleDocument@CDocObjectServer@@UEAAJPEAK@Z
extern "C" long MS_ABI impl__GetDocMiscStatus_XOleDocument_CDocObjectServer__UEAAJPEAK_Z(void*, DWORD* pdwStatus) {
    if (!pdwStatus) return E_POINTER;
    *pdwStatus = 0;   // no restrictions
    return S_OK;
}

//=============================================================================
// IOleDocumentView
//=============================================================================
// Symbol: ?SetInPlaceSite@XOleDocumentView@CDocObjectServer@@UEAAJPEAUIOleInPlaceSite@@@Z
extern "C" long MS_ABI impl__SetInPlaceSite_XOleDocumentView_CDocObjectServer__UEAAJPEAUIOleInPlaceSite___Z(
    void* pThis, IOleInPlaceSite* pIPSite) {
    auto* server = ServerOf<CDocObjectServer::XOleDocumentView>(pThis);
    CmdTargetModuleScope state(server->m_pModuleState);
    if (server->m_pOwner) server->m_pOwner->m_retailTail.m_xOleInPlaceObject.InPlaceDeactivate();
    if (pIPSite) pIPSite->AddRef();
    if (auto* previous = std::exchange(server->m_pViewSite, pIPSite)) previous->Release();
    return S_OK;
}

// Symbol: ?GetInPlaceSite@XOleDocumentView@CDocObjectServer@@UEAAJPEAPEAUIOleInPlaceSite@@@Z
extern "C" long MS_ABI impl__GetInPlaceSite_XOleDocumentView_CDocObjectServer__UEAAJPEAPEAUIOleInPlaceSite___Z(
    void* pThis, IOleInPlaceSite** ppIPSite) {
    if (!ppIPSite) return E_POINTER;
    *ppIPSite = ServerOf<CDocObjectServer::XOleDocumentView>(pThis)->m_pViewSite;
    if (*ppIPSite) (*ppIPSite)->AddRef();
    return S_OK;
}

// Symbol: ?GetDocument@XOleDocumentView@CDocObjectServer@@UEAAJPEAPEAUIUnknown@@@Z
extern "C" long MS_ABI impl__GetDocument_XOleDocumentView_CDocObjectServer__UEAAJPEAPEAUIUnknown___Z(
    void* part, IUnknown** document) {
    if (!part || !document) return E_POINTER;
    auto* view = static_cast<CDocObjectServer::XOleDocumentView*>(part);
    return view->Server()->m_xOleDocument.QueryInterface(IID_IUnknown, reinterpret_cast<void**>(document));
}

// Symbol: ?SetRect@XOleDocumentView@CDocObjectServer@@UEAAJPEAUtagRECT@@@Z
extern "C" long MS_ABI impl__SetRect_XOleDocumentView_CDocObjectServer__UEAAJPEAUtagRECT___Z(void* part, RECT* rect) {
    if (!rect) return E_POINTER;
    auto* server = ServerOf<CDocObjectServer::XOleDocumentView>(part);
    CmdTargetModuleScope state(server->m_pModuleState);
    try {
        impl__OnSetItemRects_CDocObjectServer__IEAAXPEAUtagRECT__0_Z(server, rect, rect);
    } catch (CException* error) {
        error->Delete();
        return E_UNEXPECTED;
    }
    return S_OK;
}

// Symbol: ?GetRect@XOleDocumentView@CDocObjectServer@@UEAAJPEAUtagRECT@@@Z
extern "C" long MS_ABI impl__GetRect_XOleDocumentView_CDocObjectServer__UEAAJPEAUtagRECT___Z(void* pThis, RECT* prcView) {
    if (!prcView) return E_POINTER;
    impl__GetItemPosition_COleServerDoc__QEBAXPEAUtagRECT___Z(
        ServerOf<CDocObjectServer::XOleDocumentView>(pThis)->m_pOwner, prcView);
    return S_OK;
}

// Symbol: ?SetRectComplex@XOleDocumentView@CDocObjectServer@@UEAAJPEAUtagRECT@@000@Z
extern "C" long MS_ABI impl__SetRectComplex_XOleDocumentView_CDocObjectServer__UEAAJPEAUtagRECT__000_Z(
    void*, RECT*, RECT*, RECT*, RECT*) {
    return E_NOTIMPL;   // the scroll bars belong to the view
}

// Symbol: ?Show@XOleDocumentView@CDocObjectServer@@UEAAJH@Z
extern "C" long MS_ABI impl__Show_XOleDocumentView_CDocObjectServer__UEAAJH_Z(void* part, BOOL show) {
    auto* server = ServerOf<CDocObjectServer::XOleDocumentView>(part);
    CmdTargetModuleScope state(server->m_pModuleState);
    COleServerDoc* owner = server->m_pOwner;
    if (!owner) return E_UNEXPECTED;
    if (!show) return owner->m_retailTail.m_xOleInPlaceObject.InPlaceDeactivate();
    return owner->ActivateInPlace() ? S_OK : E_FAIL;
}

// Symbol: ?UIActivate@XOleDocumentView@CDocObjectServer@@UEAAJH@Z
extern "C" long MS_ABI impl__UIActivate_XOleDocumentView_CDocObjectServer__UEAAJH_Z(void* part, BOOL activate) {
    if (!part) return E_UNEXPECTED;
    return static_cast<CDocObjectServer::XOleDocumentView*>(part)->CDocObjectServer::XOleDocumentView::UIActivate(activate);
}

// Symbol: ?Open@XOleDocumentView@CDocObjectServer@@UEAAJXZ
extern "C" long MS_ABI impl__Open_XOleDocumentView_CDocObjectServer__UEAAJXZ(void* pThis) {
    COleServerDoc* owner = ServerOf<CDocObjectServer::XOleDocumentView>(pThis)->m_pOwner;
    return owner ? owner->m_retailTail.m_xOleObject.DoVerb(OLEIVERB_OPEN, nullptr, nullptr, 0, nullptr, nullptr) : E_UNEXPECTED;
}

// Symbol: ?CloseView@XOleDocumentView@CDocObjectServer@@UEAAJK@Z
extern "C" long MS_ABI impl__CloseView_XOleDocumentView_CDocObjectServer__UEAAJK_Z(void* pThis, DWORD) {
    IOleDocumentView* view = static_cast<CDocObjectServer::XOleDocumentView*>(pThis);
    view->Show(FALSE);
    view->SetInPlaceSite(nullptr);
    return S_OK;
}

// Symbol: ?SaveViewState@XOleDocumentView@CDocObjectServer@@UEAAJPEAUIStream@@@Z
extern "C" long MS_ABI impl__SaveViewState_XOleDocumentView_CDocObjectServer__UEAAJPEAUIStream___Z(
    void* pThis, IStream* pstm) {
    auto* server = ServerOf<CDocObjectServer::XOleDocumentView>(pThis);
    CmdTargetModuleScope state(server->m_pModuleState);
    return UseViewState(pstm, CArchive::store, [=](CArchive& archive) { server->OnSaveViewState(archive); });
}

// Symbol: ?ApplyViewState@XOleDocumentView@CDocObjectServer@@UEAAJPEAUIStream@@@Z
extern "C" long MS_ABI impl__ApplyViewState_XOleDocumentView_CDocObjectServer__UEAAJPEAUIStream___Z(
    void* pThis, IStream* pstm) {
    auto* server = ServerOf<CDocObjectServer::XOleDocumentView>(pThis);
    CmdTargetModuleScope state(server->m_pModuleState);
    return UseViewState(pstm, CArchive::load, [=](CArchive& archive) { server->OnApplyViewState(archive); });
}

// Symbol: ?Clone@XOleDocumentView@CDocObjectServer@@UEAAJPEAUIOleInPlaceSite@@PEAPEAUIOleDocumentView@@@Z
extern "C" long MS_ABI impl__Clone_XOleDocumentView_CDocObjectServer__UEAAJPEAUIOleInPlaceSite__PEAPEAUIOleDocumentView___Z(
    void*, IOleInPlaceSite*, IOleDocumentView**) {
    return E_NOTIMPL;
}

//=============================================================================
// IOleCommandTarget: the command maps of the active frame and what it routes to
//=============================================================================
// Symbol: ?QueryStatus@XOleCommandTarget@CDocObjectServer@@UEAAJPEBU_GUID@@KQEAU_tagOLECMD@@PEAU_tagOLECMDTEXT@@@Z
extern "C" long MS_ABI impl__QueryStatus_XOleCommandTarget_CDocObjectServer__UEAAJPEBU_GUID__KQEAU_tagOLECMD__PEAU_tagOLECMDTEXT___Z(
    void* pThis, const GUID* pguidCmdGroup, ULONG cCmds, OLECMD* prgCmds,
    OLECMDTEXT* pCmdText) {
    if (!prgCmds) return E_POINTER;
    auto* server = ServerOf<CDocObjectServer::XOleCommandTarget>(pThis);
    CmdTargetModuleScope state(server->m_pModuleState);
    CFrameWnd* frame = impl__GetControllingFrame_CDocObjectServer__QEBAPEAVCOleDocIPFrameWnd__XZ(server);
    if (!frame) {
        for (ULONG i = 0; i < cCmds; ++i) prgCmds[i].cmdf = 0;
        return S_OK;
    }
    COleCmdUI command(prgCmds, cCmds, pguidCmdGroup);
    command.m_nCmdTextFlag = pCmdText ? pCmdText->cmdtextf : OLECMDTEXTF_NONE;
    for (ULONG i = 0; i < cCmds; ++i) {
        command.m_nIndex = i;
        command.m_nID = prgCmds[i].cmdID;
        command.DoUpdate(frame, TRUE);
    }
    // There is room for one text only; it is the one that was set last.
    if (pCmdText && (pCmdText->cmdtextf & (OLECMDTEXTF_NAME | OLECMDTEXTF_STATUS))) {
        const CString text = CommandText(command, *pCmdText);
        pCmdText->cwActual = static_cast<ULONG>(text.GetLength());
        if (pCmdText->cwBuf) ::wmemcpy(pCmdText->rgwz, text.GetString(), text.GetLength() + size_t(1));
    }
    return S_OK;
}

// Symbol: ?Exec@XOleCommandTarget@CDocObjectServer@@UEAAJPEBU_GUID@@KKPEAUtagVARIANT@@1@Z
extern "C" long MS_ABI impl__Exec_XOleCommandTarget_CDocObjectServer__UEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(
    void* pThis, const GUID* pguidCmdGroup, DWORD nCmdID, DWORD nCmdExecOpt,
    VARIANTARG* pvarargIn, VARIANTARG* pvarargOut) {
    auto* server = ServerOf<CDocObjectServer::XOleCommandTarget>(pThis);
    CmdTargetModuleScope state(server->m_pModuleState);
    // The document may handle commands with arguments itself.
    const HRESULT result = impl__OnExecOleCmd_CDocObjectServer__IEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(
        server, pguidCmdGroup, nCmdID, nCmdExecOpt, pvarargIn, pvarargOut);
    if (result != E_NOTIMPL) return result;
    // These two results look exchanged, but they are what Microsoft's DLL returns.
    CFrameWnd* frame = impl__GetControllingFrame_CDocObjectServer__QEBAPEAVCOleDocIPFrameWnd__XZ(server);
    if (!frame) return OLECMDERR_E_NOHELP;
    if (nCmdExecOpt == OLECMDEXECOPT_SHOWHELP) return OLECMDERR_E_DISABLED;

    OLECMD status = {nCmdID, 0};
    COleCmdUI command(&status, 1, pguidCmdGroup);
    command.m_nCmdTextFlag = OLECMDTEXTF_NONE;
    command.m_nIndex = 0;
    command.m_nID = nCmdID;
    command.DoUpdate(frame, TRUE);   // replaces the number by that of the command map
    if (!(status.cmdf & OLECMDF_SUPPORTED)) return OLECMDERR_E_NOTSUPPORTED;
    if (!(status.cmdf & OLECMDF_ENABLED)) return OLECMDERR_E_DISABLED;
    return frame->OnCmdMsg(command.m_nID, CN_COMMAND, nullptr, nullptr) ? S_OK : E_FAIL;
}

//=============================================================================
// IPrint
//=============================================================================
// Symbol: ?SetInitialPageNum@XPrint@CDocObjectServer@@UEAAJJ@Z
extern "C" long MS_ABI impl__SetInitialPageNum_XPrint_CDocObjectServer__UEAAJJ_Z(void* pThis, LONG nFirstPage) {
    ServerOf<CDocObjectServer::XPrint>(pThis)->m_nFirstPage = nFirstPage;
    return S_OK;
}

// Symbol: ?GetPageInfo@XPrint@CDocObjectServer@@UEAAJPEAJ0@Z
extern "C" long MS_ABI impl__GetPageInfo_XPrint_CDocObjectServer__UEAAJPEAJ0_Z(
    void* pThis, long* pnFirstPage, long* pcPages) {
    auto* server = ServerOf<CDocObjectServer::XPrint>(pThis);
    CmdTargetModuleScope state(server->m_pModuleState);
    CView* view = PrintedView(server->m_pOwner);
    if (!view) return E_UNEXPECTED;
    CPrintInfo info;
    info.m_bDocObject = TRUE;
    info.m_dwFlags = PRINTFLAG_DONTACTUALLYPRINT;
    if (!impl__DoPreparePrinting_CDocObjectServer__IEAAHPEAVCView__PEAUCPrintInfo___Z(server, view, &info)) return E_UNEXPECTED;
    const PRINTDLGW& dialog = info.m_pPD->m_pd;
    if (pnFirstPage) *pnFirstPage = server->m_nFirstPage == kNoInitialPage ? dialog.nMinPage : server->m_nFirstPage;
    if (pcPages) *pcPages = dialog.nToPage == kLastPage ? PAGESET_TOLASTPAGE : dialog.nToPage - dialog.nFromPage + 1;
    return S_OK;
}

// Symbol: ?Print@XPrint@CDocObjectServer@@UEAAJKPEAPEAUtagDVTARGETDEVICE@@PEAPEAUtagPAGESET@@PEAUtagSTGMEDIUM@@PEAUIContinueCallback@@JPEAJ4@Z
extern "C" long MS_ABI impl__Print_XPrint_CDocObjectServer__UEAAJKPEAPEAUtagDVTARGETDEVICE__PEAPEAUtagPAGESET__PEAUtagSTGMEDIUM__PEAUIContinueCallback__JPEAJ4_Z(
    void* pThis, unsigned long grfFlags, DVTARGETDEVICE** pptd, PAGESET** ppPageSet,
    STGMEDIUM*, IContinueCallback* pcallback, long nFirstPage, long* pcPagesPrinted, long*) {
    if (!pptd || !ppPageSet || !pcPagesPrinted) return E_POINTER;
    if (!*pptd) return E_INVALIDARG;
    auto* server = ServerOf<CDocObjectServer::XPrint>(pThis);
    CmdTargetModuleScope state(server->m_pModuleState);
    *pcPagesPrinted = 0;
    server->m_nFirstPage = nFirstPage;

    CView* view = PrintedView(server->m_pOwner);
    if (!view) return E_UNEXPECTED;
    CPrintInfo info;
    info.m_bDocObject = TRUE;
    info.m_dwFlags = grfFlags;
    info.m_nOffsetPage = static_cast<UINT>(nFirstPage);
    info.m_pPD->m_pd.hDC = CreateDeviceContext(**pptd);   // the info deletes it
    if (!info.m_pPD->m_pd.hDC) return E_UNEXPECTED;
    if (!impl__DoPreparePrinting_CDocObjectServer__IEAAHPEAVCView__PEAUCPrintInfo___Z(server, view, &info)) return S_OK;
    const PRINTDLGW& dialog = info.m_pPD->m_pd;
    if (grfFlags & PRINTFLAG_PROMPTUSER) {
        // The choice of the user goes back to the container. The old device stays
        // the container's.
        if (grfFlags & PRINTFLAG_USERMAYCHANGEPRINTER) *pptd = openmfc::detail::storage::PrintTarget(&dialog).release();
        const HRESULT result = ReturnPages(*ppPageSet, dialog.nFromPage, dialog.nToPage);
        if (FAILED(result)) return result;
        if (!*pptd) return E_UNEXPECTED;
    }
    if (grfFlags & PRINTFLAG_DONTACTUALLYPRINT) return S_OK;

    PrintDC dc(dialog.hDC);
    impl__DoBeginPrinting_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(server, view, &dc, &info);
    constexpr int longestName = 31;   // the rest of the title is cut off
    const CString title = CString(server->m_pOwner->GetTitle()).Left(longestName);
    DOCINFOW document = {sizeof(document), title, DeviceText(**pptd, (*pptd)->tdPortNameOffset)};
    if (::StartDocW(dc.m_hDC, &document) == SP_ERROR) {
        impl__DoEndPrinting_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(server, view, &dc, &info);
        impl__AfxMessageBox__YAHIII_Z(kIdFailedToStartPrint, MB_OK, static_cast<UINT>(-1));
        return E_UNEXPECTED;
    }
    const bool complete = PrintPages(server, view, dc, info, *ppPageSet, pcallback, *pcPagesPrinted);
    if (complete) ::EndDoc(dc.m_hDC);
    else ::AbortDoc(dc.m_hDC);
    impl__DoEndPrinting_CDocObjectServer__IEAAXPEAVCView__PEAVCDC__PEAUCPrintInfo___Z(server, view, &dc, &info);
    return complete ? S_OK : kPrintCancelled;
}

//=============================================================================
// The interface parts that containers call
//=============================================================================
HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::SetClientSite(IOleClientSite* site) {
    return impl__SetClientSite_XOleObject_CDocObjectServer__UEAAJPEAUIOleClientSite___Z(this, site);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::GetClientSite(IOleClientSite** site) {
    return impl__GetClientSite_XOleObject_CDocObjectServer__UEAAJPEAPEAUIOleClientSite___Z(this, site);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::SetHostNames(LPCOLESTR app, LPCOLESTR object) {
    return impl__SetHostNames_XOleObject_CDocObjectServer__UEAAJPEB_W0_Z(this, app, object);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::Close(DWORD save) {
    return impl__Close_XOleObject_CDocObjectServer__UEAAJK_Z(this, save);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::SetMoniker(DWORD which, IMoniker* moniker) {
    return impl__SetMoniker_XOleObject_CDocObjectServer__UEAAJKPEAUIMoniker___Z(this, which, moniker);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::GetMoniker(DWORD assign, DWORD which, IMoniker** moniker) {
    return impl__GetMoniker_XOleObject_CDocObjectServer__UEAAJKKPEAPEAUIMoniker___Z(this, assign, which, moniker);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::InitFromData(IDataObject* data, BOOL creation, DWORD reserved) {
    return impl__InitFromData_XOleObject_CDocObjectServer__UEAAJPEAUIDataObject__HK_Z(this, data, creation, reserved);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::GetClipboardData(DWORD reserved, IDataObject** data) {
    return impl__GetClipboardData_XOleObject_CDocObjectServer__UEAAJKPEAPEAUIDataObject___Z(this, reserved, data);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::DoVerb(LONG verb, MSG* message, IOleClientSite* site, LONG index, HWND parent, LPCRECT position) {
    return impl__DoVerb_XOleObject_CDocObjectServer__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(this, verb, message, site, index, parent, position);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::EnumVerbs(IEnumOLEVERB** verbs) {
    return impl__EnumVerbs_XOleObject_CDocObjectServer__UEAAJPEAPEAUIEnumOLEVERB___Z(this, verbs);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::Update() {
    return impl__Update_XOleObject_CDocObjectServer__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::IsUpToDate() {
    return impl__IsUpToDate_XOleObject_CDocObjectServer__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::GetUserClassID(CLSID* clsid) {
    return impl__GetUserClassID_XOleObject_CDocObjectServer__UEAAJPEAU_GUID___Z(this, clsid);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::GetUserType(DWORD form, LPOLESTR* name) {
    return impl__GetUserType_XOleObject_CDocObjectServer__UEAAJKPEAPEA_W_Z(this, form, name);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::SetExtent(DWORD aspect, SIZEL* size) {
    return impl__SetExtent_XOleObject_CDocObjectServer__UEAAJKPEAUtagSIZE___Z(this, aspect, size);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::GetExtent(DWORD aspect, SIZEL* size) {
    return impl__GetExtent_XOleObject_CDocObjectServer__UEAAJKPEAUtagSIZE___Z(this, aspect, size);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::Advise(IAdviseSink* sink, DWORD* connection) {
    return impl__Advise_XOleObject_CDocObjectServer__UEAAJPEAUIAdviseSink__PEAK_Z(this, sink, connection);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::Unadvise(DWORD connection) {
    return impl__Unadvise_XOleObject_CDocObjectServer__UEAAJK_Z(this, connection);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::EnumAdvise(IEnumSTATDATA** advise) {
    return impl__EnumAdvise_XOleObject_CDocObjectServer__UEAAJPEAPEAUIEnumSTATDATA___Z(this, advise);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::GetMiscStatus(DWORD aspect, DWORD* status) {
    return impl__GetMiscStatus_XOleObject_CDocObjectServer__UEAAJKPEAK_Z(this, aspect, status);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleObject::SetColorScheme(LOGPALETTE* palette) {
    return impl__SetColorScheme_XOleObject_CDocObjectServer__UEAAJPEAUtagLOGPALETTE___Z(this, palette);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocument::CreateView(IOleInPlaceSite* site, IStream* stream, DWORD reserved, IOleDocumentView** view) {
    return impl__CreateView_XOleDocument_CDocObjectServer__UEAAJPEAUIOleInPlaceSite__PEAUIStream__KPEAPEAUIOleDocumentView___Z(this, site, stream, reserved, view);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocument::GetDocMiscStatus(DWORD* status) {
    return impl__GetDocMiscStatus_XOleDocument_CDocObjectServer__UEAAJPEAK_Z(this, status);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocument::EnumViews(IEnumOleDocumentViews** enumerator, IOleDocumentView** view) {
    return impl__EnumViews_XOleDocument_CDocObjectServer__UEAAJPEAPEAUIEnumOleDocumentViews__PEAPEAUIOleDocumentView___Z(this, reinterpret_cast<void**>(enumerator), view);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::SetInPlaceSite(IOleInPlaceSite* site) {
    return impl__SetInPlaceSite_XOleDocumentView_CDocObjectServer__UEAAJPEAUIOleInPlaceSite___Z(this, site);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::GetInPlaceSite(IOleInPlaceSite** site) {
    return impl__GetInPlaceSite_XOleDocumentView_CDocObjectServer__UEAAJPEAPEAUIOleInPlaceSite___Z(this, site);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::GetDocument(IUnknown** document) {
    return impl__GetDocument_XOleDocumentView_CDocObjectServer__UEAAJPEAPEAUIUnknown___Z(this, document);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::SetRect(RECT* rect) {
    return impl__SetRect_XOleDocumentView_CDocObjectServer__UEAAJPEAUtagRECT___Z(this, rect);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::GetRect(RECT* rect) {
    return impl__GetRect_XOleDocumentView_CDocObjectServer__UEAAJPEAUtagRECT___Z(this, rect);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::SetRectComplex(RECT* view, RECT* horizontal, RECT* vertical, RECT* sizeBox) {
    return impl__SetRectComplex_XOleDocumentView_CDocObjectServer__UEAAJPEAUtagRECT__000_Z(this, view, horizontal, vertical, sizeBox);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::Show(BOOL show) {
    return impl__Show_XOleDocumentView_CDocObjectServer__UEAAJH_Z(this, show);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::UIActivate(BOOL activate) {
    auto* server = Server();
    openmfc::detail::CmdTargetModuleScope module(server->m_pModuleState);
    if (activate) return server->OnActivateView();
    auto* owner = server->m_pOwner;
    return owner ? owner->m_retailTail.m_xOleInPlaceObject.UIDeactivate() : E_UNEXPECTED;
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::Open() {
    return impl__Open_XOleDocumentView_CDocObjectServer__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::CloseView(DWORD reserved) {
    return impl__CloseView_XOleDocumentView_CDocObjectServer__UEAAJK_Z(this, reserved);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::SaveViewState(IStream* stream) {
    return impl__SaveViewState_XOleDocumentView_CDocObjectServer__UEAAJPEAUIStream___Z(this, stream);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::ApplyViewState(IStream* stream) {
    return impl__ApplyViewState_XOleDocumentView_CDocObjectServer__UEAAJPEAUIStream___Z(this, stream);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleDocumentView::Clone(IOleInPlaceSite* site, IOleDocumentView** view) {
    return impl__Clone_XOleDocumentView_CDocObjectServer__UEAAJPEAUIOleInPlaceSite__PEAPEAUIOleDocumentView___Z(this, site, view);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleCommandTarget::QueryStatus(const GUID* group, ULONG count, OLECMD* commands, OLECMDTEXT* text) {
    return impl__QueryStatus_XOleCommandTarget_CDocObjectServer__UEAAJPEBU_GUID__KQEAU_tagOLECMD__PEAU_tagOLECMDTEXT___Z(this, group, count, commands, text);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XOleCommandTarget::Exec(const GUID* group, DWORD command, DWORD options, VARIANT* input, VARIANT* output) {
    return impl__Exec_XOleCommandTarget_CDocObjectServer__UEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(this, group, command, options, input, output);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XPrint::SetInitialPageNum(LONG page) {
    return impl__SetInitialPageNum_XPrint_CDocObjectServer__UEAAJJ_Z(this, page);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XPrint::GetPageInfo(LONG* first, LONG* pages) {
    return impl__GetPageInfo_XPrint_CDocObjectServer__UEAAJPEAJ0_Z(this, first, pages);
}

HRESULT STDMETHODCALLTYPE CDocObjectServer::XPrint::Print(DWORD flags, DVTARGETDEVICE** device, PAGESET** pageSet, STGMEDIUM* options, IContinueCallback* callback, LONG first, LONG* pages, LONG* last) {
    return impl__Print_XPrint_CDocObjectServer__UEAAJKPEAPEAUtagDVTARGETDEVICE__PEAPEAUtagPAGESET__PEAUtagSTGMEDIUM__PEAUIContinueCallback__JPEAJ4_Z(this, flags, device, pageSet, options, callback, first, pages, last);
}
