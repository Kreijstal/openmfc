// CDocTemplate — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"
#include "detail/DocManager.h"
#include "detail/MDIClientSupport.h"
#include "detail/WindowCreationSupport.h"
#include "detail/VirtualCall.h"
#include <shlwapi.h>

// Implementations this unit calls that are defined with their own class.
extern "C" int MS_ABI impl__AfxComparePath__YAHPEB_W0_Z(const wchar_t* first, const wchar_t* second);
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void MS_ABI impl__OnIdle_CDocument__UEAAXXZ(CDocument* pThis);
extern "C" int MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(CString&, LPCWSTR, int, wchar_t);

// Symbol: ??0CDocTemplate@@IEAA@IPEAUCRuntimeClass@@00@Z
extern "C" void* MS_ABI impl___0CDocTemplate__IEAA_IPEAUCRuntimeClass__00_Z(
    CDocTemplate* pThis, unsigned int nIDResource,
    CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass)
{
    impl___0CDocTemplate__QEAA_IPEAUCRuntimeClass__00_Z(
        pThis, nIDResource, pDocClass, pFrameClass, pViewClass);
    return pThis;
}
// Destructor
// Symbol: ??1CDocTemplate@@UEAA@XZ
extern "C" void MS_ABI impl___1CDocTemplate__UEAA_XZ(CDocTemplate* pThis) {
    if (pThis) pThis->CDocTemplate::~CDocTemplate();
}
// CreateNewDocument
// Symbol: ?CreateNewDocument@CDocTemplate@@UEAAPEAVCDocument@@XZ
extern "C" CDocument* MS_ABI impl__CreateNewDocument_CDocTemplate__UEAAPEAVCDocument__XZ(
    CDocTemplate* pThis)
{
    if (!pThis || !pThis->m_pDocClass) return nullptr;

    CObject* pObj = pThis->m_pDocClass->CreateObject();
    if (!pObj) return nullptr;

    CDocument* pDoc = static_cast<CDocument*>(pObj);
    pThis->AddDocument(pDoc);
    return pDoc;
}
CMDIFrameWnd*& openmfc::detail::mdi::DocumentFrameOverride() {
    static thread_local CMDIFrameWnd* frame = nullptr;
    return frame;
}


// CreateNewFrame
// Symbol: ?CreateNewFrame@CDocTemplate@@UEAAPEAVCFrameWnd@@PEAVCDocument@@PEAV2@@Z
extern "C" CFrameWnd* MS_ABI impl__CreateNewFrame_CDocTemplate__UEAAPEAVCFrameWnd__PEAVCDocument__PEAV2__Z(
    CDocTemplate* pThis, CDocument* pDoc, CFrameWnd* pOther)
{
    if (!pThis->m_pFrameClass) return nullptr;
    CCreateContext context{};
    context.m_pCurrentFrame = pOther;
    context.m_pCurrentDoc = pDoc;
    context.m_pNewViewClass = pThis->m_pViewClass;
    context.m_pNewDocTemplate = pThis;
    if (pOther) context.m_pLastView = pOther->GetActiveView();
    auto* frame = static_cast<CFrameWnd*>(pThis->m_pFrameClass->CreateObject());
    if (!frame) return nullptr;
    // The frame deletes itself when it cannot be created.
    return frame->LoadFrame(pThis->m_nIDResource, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE,
        openmfc::detail::mdi::DocumentFrameOverride(), &context) ? frame : nullptr;
}
// AddDocument
// Symbol: ?AddDocument@CDocTemplate@@UEAAXPEAVCDocument@@@Z
extern "C" void MS_ABI impl__AddDocument_CDocTemplate__UEAAXPEAVCDocument___Z(
    CDocTemplate* pThis, CDocument* pDoc)
{
    if (pThis) pThis->CDocTemplate::AddDocument(pDoc);
}

void CDocTemplate::AddDocument(CDocument* document) {
    if (!document || document->m_pDocTemplate == this) return;
    if (auto* previous = document->m_pDocTemplate)
        previous->CDocTemplate::RemoveDocument(document);
    auto& state = g_templateExtraStates[this];
    if (state.single) {
        if (auto* old = state.single->m_pOnlyDoc) old->m_pDocTemplate = nullptr;
        state.single->m_pOnlyDoc = document;
    } else {
        state.Documents().AddTail(document);
    }
    document->m_pDocTemplate = this;
}

// Symbol: ?RemoveDocument@CDocTemplate@@UEAAXPEAVCDocument@@@Z
extern "C" void MS_ABI impl__RemoveDocument_CDocTemplate__UEAAXPEAVCDocument___Z(
    CDocTemplate* pThis, CDocument* pDoc)
{
    if (pThis) pThis->CDocTemplate::RemoveDocument(pDoc);
}

void CDocTemplate::RemoveDocument(CDocument* document) {
    if (!document || document->m_pDocTemplate != this) return;
    auto& state = g_templateExtraStates[this];
    if (state.single) {
        if (state.single->m_pOnlyDoc == document) state.single->m_pOnlyDoc = nullptr;
    } else {
        auto& documents = state.Documents();
        auto pos = documents.Find(document);
        if (pos.pNode) documents.RemoveAt(pos);
    }
    document->m_pDocTemplate = nullptr;
}
// InitialUpdateFrame
// Symbol: ?InitialUpdateFrame@CDocTemplate@@UEAAXPEAVCFrameWnd@@PEAVCDocument@@H@Z
extern "C" void MS_ABI impl__InitialUpdateFrame_CDocTemplate__UEAAXPEAVCFrameWnd__PEAVCDocument__H_Z(
    CDocTemplate*, CFrameWnd* pFrame, CDocument* pDoc, int bMakeVisible)
{
    if (pFrame) pFrame->InitialUpdateFrame(pDoc, bMakeVisible);
}
// Symbol: ?GetDocString@CDocTemplate@@UEBAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@W4DocStringIndex@1@@Z
extern "C" int MS_ABI impl__GetDocString_CDocTemplate__UEBAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__W4DocStringIndex_1__Z(
    const CDocTemplate* pThis, CString* rString, int nID)
{
    return pThis && rString ? pThis->CDocTemplate::GetDocString(*rString, nID) : FALSE;
}
// Symbol: ?MatchDocType@CDocTemplate@@UEAA?AW4Confidence@1@PEB_WAEAPEAVCDocument@@@Z
extern "C" int MS_ABI impl__MatchDocType_CDocTemplate__UEAA_AW4Confidence_1_PEB_WAEAPEAVCDocument___Z(
    CDocTemplate* pThis, const wchar_t* lpszPathName, CDocument*& rpDocMatch)
{
    return pThis ? pThis->CDocTemplate::MatchDocType(lpszPathName, rpDocMatch) : 0;
}
// Symbol: ?GetRuntimeClass@CDocTemplate@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CDocTemplate__UEBAPEAUCRuntimeClass__XZ(const CDocTemplate*) { return &CDocTemplate::classCDocTemplate; }
// Symbol: ?GetThisClass@CDocTemplate@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDocTemplate__SAPEAUCRuntimeClass__XZ() { return &CDocTemplate::classCDocTemplate; }
// CDocTemplate residuals.
// Symbol: ?LoadTemplate@CDocTemplate@@UEAAXXZ
extern "C" void MS_ABI impl__LoadTemplate_CDocTemplate__UEAAXXZ(CDocTemplate* pThis) { if (pThis && pThis->m_nIDResource) pThis->m_strDocStrings.LoadString(pThis->m_nIDResource); }
// Symbol: ?SaveAllModified@CDocTemplate@@UEAAHXZ
extern "C" int MS_ABI impl__SaveAllModified_CDocTemplate__UEAAHXZ(CDocTemplate* pThis) { if (!pThis) return FALSE; for (void* pos=pThis->GetFirstDocPosition(); pos;) { CDocument* d=pThis->GetNextDoc(pos); if (d && !d->SaveModified()) return FALSE; } return TRUE; }
// Symbol: ?CloseAllDocuments@CDocTemplate@@UEAAXH@Z
extern "C" void MS_ABI impl__CloseAllDocuments_CDocTemplate__UEAAXH_Z(CDocTemplate* pThis, int) { if (!pThis) return; std::vector<CDocument*> docs; for (void* pos=pThis->GetFirstDocPosition(); pos;) if (CDocument* d=pThis->GetNextDoc(pos)) docs.push_back(d); for (CDocument* d: docs) d->OnCloseDocument(); }
// Symbol: ?OnIdle@CDocTemplate@@UEAAXXZ
extern "C" void MS_ABI impl__OnIdle_CDocTemplate__UEAAXXZ(CDocTemplate* pThis) { if (!pThis) return; for (void* pos=pThis->GetFirstDocPosition(); pos;) if (CDocument* d=pThis->GetNextDoc(pos)) openmfc::detail::Virtual<63>(impl__OnIdle_CDocument__UEAAXXZ)(d); }
// Symbol: ?OnCmdMsg@CDocTemplate@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CDocTemplate__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(CDocTemplate* pThis, unsigned int id, int code, void* extra, AFX_CMDHANDLERINFO* info) { return pThis ? pThis->CCmdTarget::OnCmdMsg(id, code, extra, info) : FALSE; }
extern "C" HINSTANCE AFXAPI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t* name, const wchar_t* type);

namespace {
openmfc::detail::olecore::MenuResource LoadOleMenu(UINT id) {
    if (!id) return {};
    const auto* name = MAKEINTRESOURCEW(id);
    const auto module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_MENU);
    if (HMENU menu = ::LoadMenuW(module, name))
        return {menu, &::DestroyMenu};
    return {};
}
}

// Symbol: ?SetContainerInfo@CDocTemplate@@QEAAXI@Z
extern "C" void MS_ABI impl__SetContainerInfo_CDocTemplate__QEAAXI_Z(CDocTemplate* pThis, UINT id) {
    if (pThis) pThis->SetContainerInfo(id);
}

void CDocTemplate::SetContainerInfo(UINT id) {
    auto menu = LoadOleMenu(id);
    auto& state = g_templateExtraStates[this];
    m_nIDContainerResource = id;
    m_hMenuInPlace = menu.get();
    m_hAccelInPlace = id ? ::LoadAcceleratorsW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
        MAKEINTRESOURCEW(id), RT_ACCELERATOR), MAKEINTRESOURCEW(id)) : nullptr;
    state.containerId = id;
    state.containerMenu = std::move(menu);
}

openmfc::detail::olecore::MenuResource openmfc::detail::olecore::GetOleMenuResource(
    const CDocument* document, bool server) {
    if (!document || !document->GetDocTemplate()) return {};
    const auto state = g_templateExtraStates.find(document->GetDocTemplate());
    if (state == g_templateExtraStates.end()) return {};
    return server ? state->second.serverMenu : state->second.containerMenu;
}
// Symbol: ?SetServerInfo@CDocTemplate@@QEAAXIIPEAUCRuntimeClass@@0@Z
extern "C" void MS_ABI impl__SetServerInfo_CDocTemplate__QEAAXIIPEAUCRuntimeClass__0_Z(
    CDocTemplate* pThis, UINT embeddingId, UINT inPlaceId, CRuntimeClass* frameClass, CRuntimeClass* viewClass) {
    if (pThis) pThis->SetServerInfo(embeddingId, inPlaceId, frameClass, viewClass);
}

void CDocTemplate::SetServerInfo(UINT embeddingId, UINT inPlaceId,
                                 CRuntimeClass* frameClass, CRuntimeClass* viewClass) {
    auto menu = LoadOleMenu(inPlaceId);
    auto& state = g_templateExtraStates[this];
    m_nIDEmbeddingResource = embeddingId;
    m_nIDServerResource = inPlaceId;
    m_pOleFrameClass = frameClass;
    m_pOleViewClass = viewClass;
    m_hMenuInPlaceServer = menu.get();
    m_hAccelInPlaceServer = inPlaceId ? ::LoadAcceleratorsW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
        MAKEINTRESOURCEW(inPlaceId), RT_ACCELERATOR), MAKEINTRESOURCEW(inPlaceId)) : nullptr;
    state.oleEmbeddingId = embeddingId;
    state.oleInPlaceServerId = inPlaceId;
    state.oleFrameClass = frameClass;
    state.oleViewClass = viewClass;
    state.serverMenu = std::move(menu);
}
// Symbol: ?SetPreviewInfo@CDocTemplate@@QEAAXIPEAUCRuntimeClass@@0@Z
extern "C" void MS_ABI impl__SetPreviewInfo_CDocTemplate__QEAAXIPEAUCRuntimeClass__0_Z(CDocTemplate* pThis, unsigned int id, CRuntimeClass* viewClass, CRuntimeClass* frameClass) { if (pThis) { pThis->m_nIDPreviewResource = id; pThis->m_pPreviewViewClass = viewClass; pThis->m_pPreviewFrameClass = frameClass; } }
// Symbol: ?CreatePreviewFrame@CDocTemplate@@QEAAPEAVCFrameWnd@@PEAVCWnd@@PEAVCDocument@@@Z
extern "C" CFrameWnd* MS_ABI impl__CreatePreviewFrame_CDocTemplate__QEAAPEAVCFrameWnd__PEAVCWnd__PEAVCDocument___Z(CDocTemplate* pThis, CWnd*, CDocument* doc) { return pThis ? pThis->CreateNewFrame(doc, nullptr) : nullptr; }
// Symbol: ?CreateOleFrame@CDocTemplate@@QEAAPEAVCFrameWnd@@PEAVCWnd@@PEAVCDocument@@H@Z
extern "C" CFrameWnd* MS_ABI impl__CreateOleFrame_CDocTemplate__QEAAPEAVCFrameWnd__PEAVCWnd__PEAVCDocument__H_Z(
    CDocTemplate* pThis, CWnd* parent, CDocument* document, BOOL createView) {
    return pThis ? pThis->CreateOleFrame(parent, document, createView) : nullptr;
}

CFrameWnd* CDocTemplate::CreateOleFrame(CWnd* parent, CDocument* document, BOOL createView) {
    if (!m_pOleFrameClass) return nullptr;
    auto* frame = static_cast<CFrameWnd*>(m_pOleFrameClass->CreateObject());
    if (!frame) return nullptr;
    CCreateContext context{};
    context.m_pCurrentDoc = document;
    context.m_pNewViewClass = createView ? m_pOleViewClass : nullptr;
    context.m_pNewDocTemplate = this;
    // A frame that fails to load deletes itself.
    return frame->LoadFrame(m_nIDServerResource, WS_CHILD | WS_CLIPSIBLINGS, parent, &context) ? frame : nullptr;
}
static_assert(sizeof(CDocTemplate) == 0xf0 && offsetof(CDocTemplate, m_nIDResource) == 0x98);
static_assert(offsetof(CDocTemplate, m_pDocClass) == 0xb0);
static_assert(offsetof(CDocTemplate, m_strDocStrings) == 0xe8);

CDocTemplate::CDocTemplate(unsigned int id, CRuntimeClass* docClass,
                           CRuntimeClass* frameClass, CRuntimeClass* viewClass)
    : m_nIDResource(id), m_pDocClass(docClass), m_pFrameClass(frameClass), m_pViewClass(viewClass) {
    if (!g_staticDocTemplates.collecting) return;
    m_bAutoDelete = FALSE;
    g_staticDocTemplates.types.push_back(this);
}
CDocTemplate::CDocTemplate() = default;
CDocTemplate::~CDocTemplate() {
    g_staticDocTemplates.Remove(this);
    auto entry = g_templateExtraStates.find(this);
    if (entry == g_templateExtraStates.end()) return;
    auto& documents = entry->second.baseDocuments;
    while (!documents.IsEmpty())
        static_cast<CDocument*>(documents.RemoveHead())->m_pDocTemplate = nullptr;
    g_templateExtraStates.erase(entry);
}
CDocument* CDocTemplate::CreateNewDocument() { return impl__CreateNewDocument_CDocTemplate__UEAAPEAVCDocument__XZ(this); }
CFrameWnd* CDocTemplate::CreateNewFrame(CDocument* pDoc, CFrameWnd* pOther) { return impl__CreateNewFrame_CDocTemplate__UEAAPEAVCFrameWnd__PEAVCDocument__PEAV2__Z(this, pDoc, pOther); }
int CDocTemplate::CreateAndReplaceFrame(CFrameWnd* pFrame, CDocument* pDoc) {
    if (!pFrame || !pDoc) return FALSE;

    // Create a new frame to replace the existing one
    CFrameWnd* pNewFrame = CreateNewFrame(pDoc, pFrame);
    if (!pNewFrame) return FALSE;

    // Copy window position from old frame
    if (pFrame->m_hWnd && pNewFrame->m_hWnd) {
        RECT rc;
        ::GetWindowRect(pFrame->m_hWnd, &rc);
        ::SetWindowPos(pNewFrame->m_hWnd, nullptr,
                       rc.left, rc.top,
                       rc.right - rc.left, rc.bottom - rc.top,
                       SWP_NOZORDER | SWP_NOACTIVATE);

        // Destroy the old frame
        ::DestroyWindow(pFrame->m_hWnd);
        pFrame->m_hWnd = nullptr;
    }

    // Initialize the new frame
    InitialUpdateFrame(pNewFrame, pDoc, TRUE);

    return TRUE;
}
CDocument* CDocTemplate::OpenDocumentFile(LPCWSTR path, BOOL visible) { return OpenDocumentFile(path, TRUE, visible); }
void CDocTemplate::InitialUpdateFrame(CFrameWnd* pFrame, CDocument* pDoc, int bMakeVisible) { impl__InitialUpdateFrame_CDocTemplate__UEAAXPEAVCFrameWnd__PEAVCDocument__H_Z(this, pFrame, pDoc, bMakeVisible); }
void CDocTemplate::SetDefaultTitle(CDocument* pDoc) { impl__SetDefaultTitle_CDocTemplate__UEAAXPEAVCDocument___Z(this, pDoc); }
// LoadTemplate read the texts; a derived class can have set others.
int CDocTemplate::GetDocString(CString& rString, int nID) const {
    return impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
        rString, m_strDocStrings.GetString(), nID, L'\n');
}
int CDocTemplate::MatchDocType(LPCWSTR path, CDocument*& match) {
    enum { YesAttemptForeign = 3, YesAttemptNative, YesAlreadyOpen };   // Confidence
    match = nullptr;
    if (!path) return YesAttemptForeign;
    for (void* position = GetFirstDocPosition(); position;) {
        CDocument* document = GetNextDoc(position);
        if (!document || !impl__AfxComparePath__YAHPEB_W0_Z(document->GetPathName(), path)) continue;
        match = document;
        return YesAlreadyOpen;
    }
    CString extension;
    if (GetDocString(extension, kFilterExt) && !extension.IsEmpty() &&
        !::lstrcmpiW(::PathFindExtensionW(path), extension.GetString())) return YesAttemptNative;
    return YesAttemptForeign;
}
void* CDocTemplate::GetFirstDocPosition() const { return impl__GetFirstDocPosition_CDocTemplate__UEBAPEAXXZ(this); }
CDocument* CDocTemplate::GetNextDoc(void*& rPos) const { return impl__GetNextDoc_CDocTemplate__UEBAPEAVCDocument__AEAPEAX_Z(this, rPos); }

void CDocTemplate::LoadTemplate() { impl__LoadTemplate_CDocTemplate__UEAAXXZ(this); }
BOOL CDocTemplate::SaveAllModified() { return impl__SaveAllModified_CDocTemplate__UEAAHXZ(this); }
void CDocTemplate::CloseAllDocuments(BOOL endSession) {
    impl__CloseAllDocuments_CDocTemplate__UEAAXH_Z(this, endSession);
}
CDocument* CDocTemplate::OpenDocumentFile(LPCWSTR path, BOOL addToMRU, BOOL visible) {
    CDocument* document = CreateNewDocument();
    if (!document) return nullptr;

    // Destroying a frame that could not be created must not delete the document.
    const BOOL autoDelete = std::exchange(document->m_bAutoDelete, FALSE);
    CFrameWnd* frame = CreateNewFrame(document, nullptr);
    document->m_bAutoDelete = autoDelete;
    if (!frame) {
        delete document;
        return nullptr;
    }

    // The first frame of a single document application is its main window.
    if (auto* app = AfxGetApp(); app && !app->m_pMainWnd && IsKindOf(RUNTIME_CLASS(CSingleDocTemplate)))
        app->m_pMainWnd = frame;

    // Closing the frame of a document that did not open deletes the document.
    if (!path) {
        SetDefaultTitle(document);
        if (!visible) document->m_bEmbedded = TRUE;
        if (!document->OnNewDocument()) {
            frame->DestroyWindow();
            return nullptr;
        }
    } else {
        impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(this);
        const BOOL opened = document->OnOpenDocument(path);
        impl__EndWaitCursor_CCmdTarget__QEAAXXZ(this);
        if (!opened) {
            frame->DestroyWindow();
            return nullptr;
        }
        document->SetPathName(path, addToMRU);
        document->OnDocumentEvent(1);   // CDocument::onAfterOpenDocument
    }
    InitialUpdateFrame(frame, document, visible);
    return document;
}
void CDocTemplate::OnIdle() { impl__OnIdle_CDocTemplate__UEAAXXZ(this); }
