// CMultiDocTemplate — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"


extern "C" HINSTANCE AFXAPI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t* name, const wchar_t* type);

namespace {
void LoadSharedResources(CMultiDocTemplate* type) {
    if (!type->m_nIDResource) return;
    const auto* name = MAKEINTRESOURCEW(type->m_nIDResource);
    if (!type->m_hMenuShared)
        type->m_hMenuShared = ::LoadMenuW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_MENU), name);
    if (!type->m_hAccelTable)
        type->m_hAccelTable = ::LoadAcceleratorsW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
            name, RT_ACCELERATOR), name);
}
}

// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl__LoadTemplate_CDocTemplate__UEAAXXZ(CDocTemplate* pThis);

// Constructor with parameters
// Symbol: ??0CMultiDocTemplate@@QEAA@IPEAUCRuntimeClass@@00@Z
extern "C" void* MS_ABI impl___0CMultiDocTemplate__QEAA_IPEAUCRuntimeClass__00_Z(
    CMultiDocTemplate* pThis, unsigned int nIDResource,
    CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass)
{
    if (pThis) new (pThis) CMultiDocTemplate(nIDResource, pDocClass, pFrameClass, pViewClass);
    return pThis;
}
// Destructor
// Symbol: ??1CMultiDocTemplate@@UEAA@XZ
extern "C" void MS_ABI impl___1CMultiDocTemplate__UEAA_XZ(CMultiDocTemplate* pThis) {
    if (pThis) pThis->CMultiDocTemplate::~CMultiDocTemplate();
}
// OpenDocumentFile (CMultiDocTemplate override)
// Symbol: ?OpenDocumentFile@CMultiDocTemplate@@UEAAPEAVCDocument@@PEB_WH@Z
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CMultiDocTemplate__UEAAPEAVCDocument__PEB_WH_Z(
    CMultiDocTemplate* pThis, const wchar_t* lpszPathName, int bMakeVisible)
{
    // MDI always creates a new document
    return impl__OpenDocumentFile_CDocTemplate__UEAAPEAVCDocument__PEB_WH_Z(
        pThis, lpszPathName, bMakeVisible);
}
// Symbol: ?OpenDocumentFile@CMultiDocTemplate@@UEAAPEAVCDocument@@PEB_WHH@Z
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CMultiDocTemplate__UEAAPEAVCDocument__PEB_WHH_Z(
    CMultiDocTemplate* pThis, const wchar_t* lpszPathName, int bMakeVisible, int bAddToMRU)
{
    (void)bAddToMRU;
    return impl__OpenDocumentFile_CMultiDocTemplate__UEAAPEAVCDocument__PEB_WH_Z(
        pThis, lpszPathName, bMakeVisible);
}
// Symbol: ?AddDocument@CMultiDocTemplate@@UEAAXPEAVCDocument@@@Z
extern "C" void MS_ABI impl__AddDocument_CMultiDocTemplate__UEAAXPEAVCDocument___Z(
    CMultiDocTemplate* pThis, CDocument* pDoc)
{
    impl__AddDocument_CDocTemplate__UEAAXPEAVCDocument___Z(pThis, pDoc);
}
// Symbol: ?RemoveDocument@CMultiDocTemplate@@UEAAXPEAVCDocument@@@Z
extern "C" void MS_ABI impl__RemoveDocument_CMultiDocTemplate__UEAAXPEAVCDocument___Z(
    CMultiDocTemplate* pThis, CDocument* pDoc)
{
    impl__RemoveDocument_CDocTemplate__UEAAXPEAVCDocument___Z(pThis, pDoc);
}
// Symbol: ?GetFirstDocPosition@CMultiDocTemplate@@UEBAPEAU__POSITION@@XZ
extern "C" void* MS_ABI impl__GetFirstDocPosition_CMultiDocTemplate__UEBAPEAU__POSITION__XZ(
    const CMultiDocTemplate* pThis)
{
    return impl__GetFirstDocPosition_CDocTemplate__UEBAPEAXXZ(pThis);
}
// Symbol: ?GetNextDoc@CMultiDocTemplate@@UEBAPEAVCDocument@@AEAPEAU__POSITION@@@Z
extern "C" CDocument* MS_ABI impl__GetNextDoc_CMultiDocTemplate__UEBAPEAVCDocument__AEAPEAU__POSITION___Z(
    const CMultiDocTemplate* pThis, void*& pos)
{
    return impl__GetNextDoc_CDocTemplate__UEBAPEAVCDocument__AEAPEAX_Z(pThis, pos);
}
// Symbol: ?SetDefaultTitle@CMultiDocTemplate@@UEAAXPEAVCDocument@@@Z
extern "C" void MS_ABI impl__SetDefaultTitle_CMultiDocTemplate__UEAAXPEAVCDocument___Z(
    CMultiDocTemplate* pThis, CDocument* pDoc)
{
    if (!pThis || !pDoc) return;
    // A type with a name numbers its documents.
    CString name, title;
    if (pThis->GetDocString(name, kDocName) && !name.IsEmpty()) {
        title.Format(L"%s%u", name.GetString(), ++pThis->m_nUntitledCount);
    } else if (!title.LoadString(0xf003)) {   // AFX_IDS_UNTITLED
        title = L"Untitled";
    }
    pDoc->SetTitle(title);
}
// Symbol: ?GetRuntimeClass@CMultiDocTemplate@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMultiDocTemplate__UEBAPEAUCRuntimeClass__XZ(const CMultiDocTemplate*) { return &CMultiDocTemplate::classCMultiDocTemplate; }
// Symbol: ?GetThisClass@CMultiDocTemplate@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiDocTemplate__SAPEAUCRuntimeClass__XZ() { return &CMultiDocTemplate::classCMultiDocTemplate; }
// Symbol: ?LoadTemplate@CMultiDocTemplate@@UEAAXXZ
extern "C" void MS_ABI impl__LoadTemplate_CMultiDocTemplate__UEAAXXZ(CMultiDocTemplate* pThis) {
    if (!pThis) return;
    impl__LoadTemplate_CDocTemplate__UEAAXXZ(pThis);
    LoadSharedResources(pThis);
}
static_assert(sizeof(CMultiDocTemplate) == 0x140);
static_assert(offsetof(CMultiDocTemplate, m_hAccelTable) == 0xf8);
static_assert(offsetof(CMultiDocTemplate, m_docList) == 0x100);

CMultiDocTemplate::CMultiDocTemplate() : CMultiDocTemplate(0, nullptr, nullptr, nullptr) {}
CMultiDocTemplate::CMultiDocTemplate(UINT id, CRuntimeClass* docClass, CRuntimeClass* frameClass,
                                     CRuntimeClass* viewClass)
    : CDocTemplate(id, docClass, frameClass, viewClass) {
    g_templateExtraStates[this].multi = this;
    LoadSharedResources(this);
}
CMultiDocTemplate::~CMultiDocTemplate() {
    while (!m_docList.IsEmpty())
        static_cast<CDocument*>(m_docList.RemoveHead())->m_pDocTemplate = nullptr;
    if (m_hMenuShared) ::DestroyMenu(m_hMenuShared);
    if (m_hAccelTable) ::DestroyAcceleratorTable(m_hAccelTable);
}
CDocument* CMultiDocTemplate::OpenDocumentFile(const wchar_t* lpszPathName, int bMakeVisible) { return impl__OpenDocumentFile_CMultiDocTemplate__UEAAPEAVCDocument__PEB_WH_Z(this, lpszPathName, bMakeVisible); }
void CMultiDocTemplate::AddDocument(CDocument* pDoc) { impl__AddDocument_CMultiDocTemplate__UEAAXPEAVCDocument___Z(this, pDoc); }
void CMultiDocTemplate::RemoveDocument(CDocument* pDoc) { impl__RemoveDocument_CMultiDocTemplate__UEAAXPEAVCDocument___Z(this, pDoc); }
void* CMultiDocTemplate::GetFirstDocPosition() const { return impl__GetFirstDocPosition_CMultiDocTemplate__UEBAPEAU__POSITION__XZ(this); }
CDocument* CMultiDocTemplate::GetNextDoc(void*& rPos) const { return impl__GetNextDoc_CMultiDocTemplate__UEBAPEAVCDocument__AEAPEAU__POSITION___Z(this, rPos); }
void CMultiDocTemplate::SetDefaultTitle(CDocument* pDoc) { impl__SetDefaultTitle_CMultiDocTemplate__UEAAXPEAVCDocument___Z(this, pDoc); }

CDocument* CMultiDocTemplate::OpenDocumentFile(LPCWSTR path, BOOL addToMRU, BOOL visible) {
    return CDocTemplate::OpenDocumentFile(path, addToMRU, visible);
}
void CMultiDocTemplate::LoadTemplate() { impl__LoadTemplate_CMultiDocTemplate__UEAAXXZ(this); }
