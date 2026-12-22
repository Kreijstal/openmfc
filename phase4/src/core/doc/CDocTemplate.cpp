// CDocTemplate — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"
#include "detail/MDIClientSupport.h"
#include "detail/WindowCreationSupport.h"

// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl__OnIdle_CDocument__UEAAXXZ(CDocument* pThis);

// Symbol: ??0CDocTemplate@@IEAA@IPEAUCRuntimeClass@@00@Z
extern "C" void MS_ABI impl___0CDocTemplate__IEAA_IPEAUCRuntimeClass__00_Z(
    CDocTemplate* pThis, unsigned int nIDResource,
    CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass)
{
    impl___0CDocTemplate__QEAA_IPEAUCRuntimeClass__00_Z(
        pThis, nIDResource, pDocClass, pFrameClass, pViewClass);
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

namespace {
CMDIFrameWnd* MDIParent(CFrameWnd* other) {
    if (auto* parent = openmfc::detail::mdi::DocumentFrameOverride()) return parent;
    if (other && other->IsKindOf(RUNTIME_CLASS(CMDIChildWnd)))
        return static_cast<CMDIChildWnd*>(other)->GetMDIFrame();
    auto* app = AfxGetApp();
    CWnd* window = app ? app->m_pMainWnd : nullptr;
    return window && window->IsKindOf(RUNTIME_CLASS(CMDIFrameWnd)) ? static_cast<CMDIFrameWnd*>(window) : nullptr;
}
}

// CreateNewFrame
// Symbol: ?CreateNewFrame@CDocTemplate@@UEAAPEAVCFrameWnd@@PEAVCDocument@@PEAV2@@Z
extern "C" CFrameWnd* MS_ABI impl__CreateNewFrame_CDocTemplate__UEAAPEAVCFrameWnd__PEAVCDocument__PEAV2__Z(
    CDocTemplate* pThis, CDocument* pDoc, CFrameWnd* pOther)
{
    if (!pThis || !pThis->m_pFrameClass) return nullptr;

    CObject* pObj = pThis->m_pFrameClass->CreateObject();
    if (!pObj) return nullptr;

    CFrameWnd* pFrame = static_cast<CFrameWnd*>(pObj);

    if (!pFrame->m_hWnd && pFrame->IsKindOf(RUNTIME_CLASS(CMDIChildWnd))) {
        auto* child = static_cast<CMDIChildWnd*>(pFrame);
        CCreateContext context{};
        context.m_pCurrentDoc = pDoc;
        context.m_pNewDocTemplate = pThis;
        context.m_pNewViewClass = pThis->m_pViewClass;
        context.m_pCurrentFrame = pOther;
        context.m_pLastView = pOther ? pOther->GetActiveView() : nullptr;
        const wchar_t* title = pDoc ? pDoc->GetTitle() : nullptr;
        if (!child->Create(nullptr, title, WS_CHILD | WS_OVERLAPPEDWINDOW | WS_CLIPSIBLINGS,
                RECT{}, MDIParent(pOther), &context)) {
            delete child;
            return nullptr;
        }
        auto* view = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetDlgItem(child->m_hWnd, AFX_IDW_PANE_FIRST)));
        if (view && view->IsKindOf(RUNTIME_CLASS(CView))) child->SetActiveView(static_cast<CView*>(view), FALSE);
        if (child->IsKindOf(RUNTIME_CLASS(CMDIChildWndEx))) static_cast<CMDIChildWndEx*>(child)->AutoDestroyWithWindow();
        return child;
    }

    if (!pFrame->m_hWnd) {
        int frameCreated = FALSE;
        if (pThis->m_nIDResource != 0) {
            frameCreated = pFrame->CFrameWnd::LoadFrame(
                pThis->m_nIDResource, WS_OVERLAPPEDWINDOW, nullptr, nullptr);
        }

        if (!frameCreated) {
            RECT rect = { CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT };
            const wchar_t* title = (pDoc && pDoc->GetTitle() && pDoc->GetTitle()[0])
                ? pDoc->GetTitle()
                : L"OpenMFC Document";
            frameCreated = pFrame->CFrameWnd::Create(
                nullptr, title, WS_OVERLAPPEDWINDOW, rect, nullptr, nullptr, 0, nullptr);
        }

        if (!frameCreated) {
            return nullptr;
        }
    }

    if (pThis->m_pViewClass && pDoc) {
        CObject* pViewObj = pThis->m_pViewClass->CreateObject();
        if (pViewObj) {
            CView* pView = static_cast<CView*>(pViewObj);
            pDoc->AddView(pView);

            if (!pView->m_hWnd && pFrame->m_hWnd) {
                RECT rcClient = {};
                ::GetClientRect(pFrame->m_hWnd, &rcClient);
                pView->CWnd::Create(
                    nullptr,
                    nullptr,
                    WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
                    rcClient,
                    pFrame,
                    AFX_IDW_PANE_FIRST,
                    nullptr);
            }

            pFrame->m_pViewActive = pView;
        }
    }

    return pFrame;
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
    CDocTemplate* pThis, CFrameWnd* pFrame, CDocument* pDoc, int bMakeVisible)
{
    (void)pThis;
    const bool mdi = pFrame && pFrame->IsKindOf(RUNTIME_CLASS(CMDIChildWnd));

    if (pDoc) {
        void* pos = impl__GetFirstViewPosition_CDocument__UEBAPEAXXZ(pDoc);
        while (pos) {
            CView* pView = impl__GetNextView_CDocument__UEBAPEAVCView__AEAPEAX_Z(pDoc, pos);
            if (pView && (!mdi || pView->GetParentFrame() == pFrame)) {
                pView->OnInitialUpdate();
            }
        }
    }

    if (pFrame && pFrame->m_hWnd) {
        pFrame->CFrameWnd::RecalcLayout(TRUE);
        if (bMakeVisible) {
            if (mdi) static_cast<CMDIChildWnd*>(pFrame)->ActivateFrame(SW_SHOW);
            else pFrame->CFrameWnd::ActivateFrame(SW_SHOW);
        }
    }
}
// Symbol: ?GetDocString@CDocTemplate@@UEBAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@W4DocStringIndex@1@@Z
extern "C" int MS_ABI impl__GetDocString_CDocTemplate__UEBAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__W4DocStringIndex_1__Z(
    const CDocTemplate* pThis, CString* rString, int nID)
{
    return impl__GetDocString_CDocTemplate__UEBAHAEAVCString__H_Z(pThis, rString, nID);
}
// Symbol: ?MatchDocType@CDocTemplate@@UEAA?AW4Confidence@1@PEB_WAEAPEAVCDocument@@@Z
extern "C" int MS_ABI impl__MatchDocType_CDocTemplate__UEAA_AW4Confidence_1_PEB_WAEAPEAVCDocument___Z(
    CDocTemplate* pThis, const wchar_t* lpszPathName, CDocument*& rpDocMatch)
{
    return impl__MatchDocType_CDocTemplate__UEAAHPEB_WAEAPEAVCDocument___Z(
        pThis, lpszPathName, rpDocMatch);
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
extern "C" void MS_ABI impl__OnIdle_CDocTemplate__UEAAXXZ(CDocTemplate* pThis) { if (!pThis) return; for (void* pos=pThis->GetFirstDocPosition(); pos;) if (CDocument* d=pThis->GetNextDoc(pos)) impl__OnIdle_CDocument__UEAAXXZ(d); }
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

// Retail mfc140u RVA 0x226730 loads the registered server frame as a child and
// passes the server's view class in the creation context only when requested.
CFrameWnd* CDocTemplate::CreateOleFrame(CWnd* parent, CDocument* document, BOOL createView) {
    auto state = g_templateExtraStates.find(this);
    if (state == g_templateExtraStates.end() || !state->second.oleFrameClass) return nullptr;
    const auto& server = state->second;
    if (!server.oleFrameClass->IsDerivedFrom(RUNTIME_CLASS(CFrameWnd))) return nullptr;

    const UINT frameId = server.oleInPlaceServerId;
    CCreateContext context{};
    context.m_pCurrentDoc = document;
    context.m_pNewDocTemplate = this;
    if (createView) context.m_pNewViewClass = server.oleViewClass;
    auto* frame = static_cast<CFrameWnd*>(server.oleFrameClass->CreateObject());
    if (!frame) return nullptr;
    openmfc::detail::WindowCreationOwner owner(frame);
    if (!frame->LoadFrame(frameId, WS_CHILD | WS_CLIPSIBLINGS, parent, &context)) return nullptr;
    return static_cast<CFrameWnd*>(owner.Release());
}
static_assert(sizeof(CDocTemplate) == 0xf0 && offsetof(CDocTemplate, m_nIDResource) == 0x98);
static_assert(offsetof(CDocTemplate, m_pDocClass) == 0xb0);
static_assert(offsetof(CDocTemplate, m_strDocStrings) == 0xe8);

CDocTemplate::CDocTemplate(unsigned int id, CRuntimeClass* docClass,
                           CRuntimeClass* frameClass, CRuntimeClass* viewClass)
    : m_nIDResource(id), m_pDocClass(docClass), m_pFrameClass(frameClass), m_pViewClass(viewClass) {
    if (id) m_strDocStrings.LoadString(id);
}
CDocTemplate::CDocTemplate() = default;
CDocTemplate::~CDocTemplate() {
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
CDocument* CDocTemplate::OpenDocumentFile(const wchar_t* lpszPathName, int bMakeVisible) { return impl__OpenDocumentFile_CDocTemplate__UEAAPEAVCDocument__PEB_WH_Z(this, lpszPathName, bMakeVisible); }
void CDocTemplate::InitialUpdateFrame(CFrameWnd* pFrame, CDocument* pDoc, int bMakeVisible) { impl__InitialUpdateFrame_CDocTemplate__UEAAXPEAVCFrameWnd__PEAVCDocument__H_Z(this, pFrame, pDoc, bMakeVisible); }
void CDocTemplate::SetDefaultTitle(CDocument* pDoc) { impl__SetDefaultTitle_CDocTemplate__UEAAXPEAVCDocument___Z(this, pDoc); }
int CDocTemplate::GetDocString(CString& rString, int nID) const { return impl__GetDocString_CDocTemplate__UEBAHAEAVCString__H_Z(this, &rString, nID); }
int CDocTemplate::MatchDocType(const wchar_t* lpszPathName, CDocument*& rpDocMatch) { return impl__MatchDocType_CDocTemplate__UEAAHPEB_WAEAPEAVCDocument___Z(this, lpszPathName, rpDocMatch); }
void* CDocTemplate::GetFirstDocPosition() const { return impl__GetFirstDocPosition_CDocTemplate__UEBAPEAXXZ(this); }
CDocument* CDocTemplate::GetNextDoc(void*& rPos) const { return impl__GetNextDoc_CDocTemplate__UEBAPEAVCDocument__AEAPEAX_Z(this, rPos); }

void CDocTemplate::LoadTemplate() { impl__LoadTemplate_CDocTemplate__UEAAXXZ(this); }
BOOL CDocTemplate::SaveAllModified() { return impl__SaveAllModified_CDocTemplate__UEAAHXZ(this); }
void CDocTemplate::CloseAllDocuments(BOOL endSession) {
    impl__CloseAllDocuments_CDocTemplate__UEAAXH_Z(this, endSession);
}
CDocument* CDocTemplate::OpenDocumentFile(LPCWSTR path, BOOL addToMRU, BOOL visible) {
    auto* document = OpenDocumentFile(path, visible);
    if (document && path && *path) document->SetPathName(path, addToMRU);
    return document;
}
void CDocTemplate::OnIdle() { impl__OnIdle_CDocTemplate__UEAAXXZ(this); }
