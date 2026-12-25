// CSingleDocTemplate — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"

// Constructor with parameters
// Symbol: ??0CSingleDocTemplate@@QEAA@IPEAUCRuntimeClass@@00@Z
extern "C" void* MS_ABI impl___0CSingleDocTemplate__QEAA_IPEAUCRuntimeClass__00_Z(
    CSingleDocTemplate* pThis, unsigned int nIDResource,
    CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass)
{
    if (pThis) new (pThis) CSingleDocTemplate(nIDResource, pDocClass, pFrameClass, pViewClass);
    return pThis;
}
// Destructor
// Symbol: ??1CSingleDocTemplate@@UEAA@XZ
extern "C" void MS_ABI impl___1CSingleDocTemplate__UEAA_XZ(CSingleDocTemplate* pThis) {
    if (pThis) pThis->CSingleDocTemplate::~CSingleDocTemplate();
}
// Symbol: ?OpenDocumentFile@CSingleDocTemplate@@UEAAPEAVCDocument@@PEB_WH@Z
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CSingleDocTemplate__UEAAPEAVCDocument__PEB_WH_Z(
    CSingleDocTemplate* pThis, const wchar_t* lpszPathName, int bMakeVisible)
{
    return pThis ? pThis->CSingleDocTemplate::OpenDocumentFile(lpszPathName, bMakeVisible) : nullptr;
}
// Symbol: ?OpenDocumentFile@CSingleDocTemplate@@UEAAPEAVCDocument@@PEB_WHH@Z
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CSingleDocTemplate__UEAAPEAVCDocument__PEB_WHH_Z(
    CSingleDocTemplate* pThis, const wchar_t* lpszPathName, int bAddToMRU, int bMakeVisible)
{
    return pThis ? pThis->CSingleDocTemplate::OpenDocumentFile(lpszPathName, bAddToMRU, bMakeVisible) : nullptr;
}
// AddDocument (CSingleDocTemplate override)
// Symbol: ?AddDocument@CSingleDocTemplate@@UEAAXPEAVCDocument@@@Z
extern "C" void MS_ABI impl__AddDocument_CSingleDocTemplate__UEAAXPEAVCDocument___Z(
    CSingleDocTemplate* pThis, CDocument* pDoc)
{
    if (!pThis || !pDoc) return;

    impl__AddDocument_CDocTemplate__UEAAXPEAVCDocument___Z(pThis, pDoc);
}
// RemoveDocument (CSingleDocTemplate override)
// Symbol: ?RemoveDocument@CSingleDocTemplate@@UEAAXPEAVCDocument@@@Z
extern "C" void MS_ABI impl__RemoveDocument_CSingleDocTemplate__UEAAXPEAVCDocument___Z(
    CSingleDocTemplate* pThis, CDocument* pDoc)
{
    if (!pThis || !pDoc) return;

    impl__RemoveDocument_CDocTemplate__UEAAXPEAVCDocument___Z(pThis, pDoc);
}
// Symbol: ?GetFirstDocPosition@CSingleDocTemplate@@UEBAPEAU__POSITION@@XZ
extern "C" void* MS_ABI impl__GetFirstDocPosition_CSingleDocTemplate__UEBAPEAU__POSITION__XZ(
    const CSingleDocTemplate* pThis)
{
    return impl__GetFirstDocPosition_CDocTemplate__UEBAPEAXXZ(pThis);
}
// Symbol: ?GetNextDoc@CSingleDocTemplate@@UEBAPEAVCDocument@@AEAPEAU__POSITION@@@Z
extern "C" CDocument* MS_ABI impl__GetNextDoc_CSingleDocTemplate__UEBAPEAVCDocument__AEAPEAU__POSITION___Z(
    const CSingleDocTemplate* pThis, void*& pos)
{
    return impl__GetNextDoc_CDocTemplate__UEBAPEAVCDocument__AEAPEAX_Z(pThis, pos);
}
// Symbol: ?SetDefaultTitle@CSingleDocTemplate@@UEAAXPEAVCDocument@@@Z
extern "C" void MS_ABI impl__SetDefaultTitle_CSingleDocTemplate__UEAAXPEAVCDocument___Z(
    CSingleDocTemplate* pThis, CDocument* pDoc)
{
    impl__SetDefaultTitle_CDocTemplate__UEAAXPEAVCDocument___Z(pThis, pDoc);
}
// Symbol: ?GetRuntimeClass@CSingleDocTemplate@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CSingleDocTemplate__UEBAPEAUCRuntimeClass__XZ(const CSingleDocTemplate*) { return &CSingleDocTemplate::classCSingleDocTemplate; }
// Symbol: ?GetThisClass@CSingleDocTemplate@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSingleDocTemplate__SAPEAUCRuntimeClass__XZ() { return &CSingleDocTemplate::classCSingleDocTemplate; }
static_assert(sizeof(CSingleDocTemplate) == 0xf8);
CSingleDocTemplate::CSingleDocTemplate() : CSingleDocTemplate(0, nullptr, nullptr, nullptr) {}
CSingleDocTemplate::CSingleDocTemplate(UINT id, CRuntimeClass* docClass, CRuntimeClass* frameClass,
                                       CRuntimeClass* viewClass)
    : CDocTemplate(id, docClass, frameClass, viewClass) {
    g_templateExtraStates[this].single = this;
}
CSingleDocTemplate::~CSingleDocTemplate() {
    if (m_pOnlyDoc) m_pOnlyDoc->m_pDocTemplate = nullptr;
}
CDocument* CSingleDocTemplate::OpenDocumentFile(LPCWSTR path, BOOL visible) { return OpenDocumentFile(path, TRUE, visible); }
void CSingleDocTemplate::AddDocument(CDocument* pDoc) { impl__AddDocument_CSingleDocTemplate__UEAAXPEAVCDocument___Z(this, pDoc); }
void CSingleDocTemplate::RemoveDocument(CDocument* pDoc) { impl__RemoveDocument_CSingleDocTemplate__UEAAXPEAVCDocument___Z(this, pDoc); }
void* CSingleDocTemplate::GetFirstDocPosition() const { return impl__GetFirstDocPosition_CSingleDocTemplate__UEBAPEAU__POSITION__XZ(this); }
CDocument* CSingleDocTemplate::GetNextDoc(void*& rPos) const { return impl__GetNextDoc_CSingleDocTemplate__UEBAPEAVCDocument__AEAPEAU__POSITION___Z(this, rPos); }
void CSingleDocTemplate::SetDefaultTitle(CDocument* pDoc) { impl__SetDefaultTitle_CSingleDocTemplate__UEAAXPEAVCDocument___Z(this, pDoc); }

CDocument* CSingleDocTemplate::OpenDocumentFile(LPCWSTR path, BOOL addToMRU, BOOL visible) {
    CDocument* document = m_pOnlyDoc;
    if (!document) return CDocTemplate::OpenDocumentFile(path, addToMRU, visible);

    // The program has one document, which shows the new contents in its frame.
    if (!document->SaveModified()) return nullptr;
    void* position = document->GetFirstViewPosition();
    CView* view = position ? document->GetNextView(position) : nullptr;
    CFrameWnd* frame = view ? view->GetParentFrame() : static_cast<CFrameWnd*>(AfxGetMainWnd());

    if (!path) {
        SetDefaultTitle(document);
        if (!visible) document->m_bEmbedded = TRUE;
        if (!document->OnNewDocument()) return nullptr;
    } else {
        const BOOL wasModified = document->IsModified();
        document->SetModifiedFlag(FALSE);
        CWinApp* app = AfxGetApp();
        if (app) app->DoWaitCursor(1);
        const BOOL opened = document->OnOpenDocument(path);
        if (app) app->DoWaitCursor(-1);
        if (!opened) {
            if (document->IsModified()) {
                // Some of the contents are gone, so the user goes on with an empty document.
                SetDefaultTitle(document);
                document->OnNewDocument();
            } else {
                document->SetModifiedFlag(wasModified);
            }
            return nullptr;
        }
        document->SetPathName(path, addToMRU);
        document->OnDocumentEvent(1);   // CDocument::onAfterOpenDocument
    }
    if (frame) InitialUpdateFrame(frame, document, visible);
    return document;
}
