// CDocument — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"
#include "detail/OleDialogAbi.h"
#include "detail/InterfaceMapsSupport.h"
#include <shobjidl.h>

//=============================================================================
// Sibling entry points the nested-interface bodies at the end of this file
// call.  Each exists only as an extern "C" impl__ thunk; the C++ method would
// compile and then fail at link.
//=============================================================================
// core/doc/Thunks.cpp -- the exported non-virtual ?UpdateAllViews@CDocument@@QEAAXPEAVCView@@_JPEAVCObject@@@Z
extern "C" void MS_ABI impl__UpdateAllViews_CDocument__QEAAXPEAVCView___JPEAVCObject___Z(
    CDocument* pThis, CView* pSender, __int64 lHint, CObject* pHint);
// core/window/CWnd.cpp
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
    CWnd* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
// core/window/Thunks.cpp
extern "C" void* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
// featurepack/CMFC_misc_stubs.cpp
extern "C" void MS_ABI impl__AfxOleLockApp__YAXXZ();
extern "C" void MS_ABI impl__AfxOleUnlockApp__YAXXZ();
extern "C" AFX_MODULE_STATE* MS_ABI impl__AfxSetModuleState__YAPEAVAFX_MODULE_STATE__PEAV1__Z(AFX_MODULE_STATE*);

extern void* g_retailVft_CDocument[];
extern void* const g_retailVft_CDocument_XInitializeWithStream[];
extern void* const g_retailVft_CDocument_XPreviewHandler[];
extern void* const g_retailVft_CDocument_XPreviewHandlerVisuals[];
extern void* const g_retailVft_CDocument_XObjectWithSite[];
extern void* const g_retailVft_CDocument_XOleWindow[];
namespace {

//-----------------------------------------------------------------------------
// Retail members are declared directly in afxwin.h; no padding overlay.
using S_CDocumentRetailTail=CDocument;
S_CDocumentRetailTail* Tail(CDocument* doc) { return doc; }

// Constructed embedded COM parts, at their retail offsets.
const ptrdiff_t kXInitializeWithStreamOffset = 0x150;
const ptrdiff_t kXPreviewHandlerOffset       = 0x158;
const ptrdiff_t kXPreviewHandlerVisualsOffset = 0x160;
const ptrdiff_t kXObjectWithSiteOffset       = 0x168;
const ptrdiff_t kXOleWindowOffset            = 0x170;

CDocument* DocFromPart(void* pThisItf, ptrdiff_t partOffset) {
    return reinterpret_cast<CDocument*>(reinterpret_cast<char*>(pThisItf) - partOffset);
}

// IID_IPreviewHandlerFrame {fec87aaf-35f9-447a-adb7-20234491401a}: the 16 bytes
// XObjectWithSite::SetSite passes to QueryInterface (.rdata RVA 0x34ca50
// (mfc140u)).  Spelled out locally rather than pulled from libuuid.
const IID kIID_IPreviewHandlerFrame =
    { 0xfec87aaf, 0x35f9, 0x447a, { 0xad, 0xb7, 0x20, 0x23, 0x44, 0x91, 0x40, 0x1a } };

} // namespace

// Retail CDocumentAdapter: afxwin.h inline bodies, vftable RVA 0x2f1e58.
namespace {
using openmfc::ole_dialog_abi::Call;
struct DocumentAdapter {
    virtual ~DocumentAdapter() { if(parent) { auto* doc=parent;parent=nullptr;delete doc; } }
    virtual LONG AddRef() { return InterlockedIncrement(&refs); }
    virtual LONG Release() { LONG n=InterlockedDecrement(&refs);if(!n)delete this;return n; }
    virtual HRESULT LoadFromStream(IStream* stream,DWORD mode) {
        if(!parent)return E_POINTER;
        parent->m_bPreviewHandlerMode=TRUE;parent->m_bEmbedded=TRUE;
        Call<32,BOOL>(parent);return Call<45,HRESULT>(parent,stream,mode);
    }
    virtual void InitializeSearchContent() { if(parent)Call<47,void>(parent); }
    virtual void BeginReadChunks() { if(parent)Call<50,void>(parent); }
    virtual BOOL GetThumbnail(UINT width,HBITMAP* bitmap,int* alpha) { return parent?Call<46,BOOL>(parent,width,bitmap,alpha):FALSE; }
    virtual void ClearChunkList() { if(parent)Call<48,void>(parent); }
    virtual BOOL SetChunkValue(void* value) { return parent?Call<49,BOOL>(parent,value):FALSE; }
    virtual BOOL ReadNextChunkValue(void** value) { return parent?Call<51,BOOL>(parent,value):FALSE; }
    virtual void RemoveChunk(const GUID& guid,DWORD id) { if(parent)Call<52,void>(parent,&guid,id); }
    virtual void* FindChunk(const GUID& guid,DWORD id) { return parent?Call<53,void*>(parent,&guid,id):nullptr; }
    virtual void* GetContainer() const { return parent; }
    LONG refs=0;
    CDocument* parent;
    explicit DocumentAdapter(CDocument* doc):parent(doc) {}
};
static_assert(sizeof(DocumentAdapter)==0x18,"retail document adapter");
}
// NOT-A-STUB: inline CDocument::GetAdapter, retail RVA 0x96a60.
extern "C" void* impl__GetAdapter_CDocument__UEAAPEAUIDocument_ATL__XZ(CDocument* doc) {
    if(!doc->m_pDocumentAdapter)doc->m_pDocumentAdapter=new DocumentAdapter(doc);
    auto* adapter=static_cast<DocumentAdapter*>(doc->m_pDocumentAdapter);
    if(adapter)adapter->AddRef();
    return adapter;
}

static void ClearDocumentChunks(CDocument* doc) {
    doc->m_posReadChunk=nullptr;
    auto pos=doc->m_lstChunks.GetHeadPosition();
    while(pos!=nullptr)if(auto* value=doc->m_lstChunks.GetNext(pos))
        openmfc::ole_dialog_abi::Call<0,void>(value,1u);
    doc->m_lstChunks.RemoveAll();
}

// Default Constructor
// Symbol: ??0CDocument@@QEAA@XZ
// Retail 0x21a9c0; AFX_NOVTABLE preserves the caller's primary vfptr.
extern "C" void MS_ABI impl___0CDocument__QEAA_XZ(CDocument* pThis) {
    BYTE vptr[sizeof(void*)];std::memcpy(vptr,pThis,sizeof(vptr));
    new(pThis) CDocument;
    std::memcpy(pThis,vptr,sizeof(vptr));
}
// Destructor
// Symbol: ??1CDocument@@UEAA@XZ
extern "C" void MS_ABI impl___1CDocument__UEAA_XZ(CDocument* pThis) {
    if(pThis)openmfc::ole_dialog_abi::DestroyWithRetailVptr(pThis,[](void* object) {
        static_cast<CDocument*>(object)->CDocument::~CDocument();
    });
}
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" int MS_ABI impl__DoPromptFileName_CWinApp__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z(CWinApp*,CString*,UINT,DWORD,BOOL,CDocTemplate*);
extern "C" int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t*,UINT,UINT);
extern "C" void MS_ABI impl__AfxFormatString1__YAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IPEB_W_Z(CString*,UINT,const wchar_t*);
extern "C" int MS_ABI impl__DeleteObject_CGdiObject__QEAAHXZ(CGdiObject*);
extern "C" int MS_ABI impl__Attach_CGdiObject__QEAAHPEAX_Z(CGdiObject*,HGDIOBJ);
static void* DocumentRecoveryHandler() {
    auto* app=AfxGetApp();return app?openmfc::ole_dialog_abi::Call<65,void*>(app):nullptr;
}
static CString DocumentRecoveryName(void* handler,CDocument* document) {
    CString name;openmfc::ole_dialog_abi::Call<31,void>(handler,&name,document);return name;
}
static BOOL DocumentFileArchive(CDocument* document,const wchar_t* path,BOOL saving) {
    if(!path)AfxThrowInvalidArgException();
    auto* error=new CFileException;
    CFile* file=openmfc::ole_dialog_abi::Call<37,CFile*>(document,path,UINT(saving?0x1012:0x20),error);
    if(!file) {
        openmfc::ole_dialog_abi::Call<36,void>(document,path,error,saving,UINT(saving?0xf100:0xf101));error->Delete();return FALSE;
    }
    error->Delete();
    if(!saving){openmfc::ole_dialog_abi::Call<31,void>(document);openmfc::ole_dialog_abi::Call<27,void>(document,TRUE);}
    CArchive archive(file,saving?2:3);archive.m_pDocument=document;archive.m_bForceFlat=FALSE;
    try {
        if(saving || openmfc::ole_dialog_abi::Call<15,ULONGLONG>(file))openmfc::ole_dialog_abi::Call<2,void>(document,&archive);
        archive.Close();openmfc::ole_dialog_abi::Call<38,void>(document,file,FALSE);file=nullptr;
        openmfc::ole_dialog_abi::Call<27,void>(document,FALSE);return TRUE;
    } catch(CException* exception) {
        archive.Abort();
        if(file)openmfc::ole_dialog_abi::Call<38,void>(document,file,TRUE);
        openmfc::ole_dialog_abi::Call<36,void>(document,path,exception,saving,UINT(saving?0xf100:0xf101));
        exception->Delete();return FALSE;
    } // retail 0x21c0c0 / 0x21c2c0
}

// Symbol: ?OnNewDocument@CDocument@@UEAAHXZ
// Retail mfc140u RVA 0x21c060.
extern "C" int MS_ABI impl__OnNewDocument_CDocument__UEAAHXZ(CDocument* pThis) {
    openmfc::ole_dialog_abi::Call<31,void>(pThis);
    pThis->m_strPathName.Empty();
    openmfc::ole_dialog_abi::Call<27,void>(pThis,FALSE);
    openmfc::ole_dialog_abi::Call<54,void>(pThis,0);
    return TRUE; // retail 0x21c060
}

// Symbol: ?OnOpenDocument@CDocument@@UEAAHPEB_W@Z
// Retail mfc140u RVA 0x21c0c0.
extern "C" int MS_ABI impl__OnOpenDocument_CDocument__UEAAHPEB_W_Z(
    CDocument* pThis, const wchar_t* lpszPathName)
{
    return DocumentFileArchive(pThis,lpszPathName,FALSE);
}

// Symbol: ?OnSaveDocument@CDocument@@UEAAHPEB_W@Z
// Retail mfc140u RVA 0x21c2c0.
extern "C" int MS_ABI impl__OnSaveDocument_CDocument__UEAAHPEB_W_Z(
    CDocument* pThis, const wchar_t* lpszPathName)
{
    return DocumentFileArchive(pThis,lpszPathName,TRUE);
}

// Symbol: ?OnCloseDocument@CDocument@@UEAAXXZ
// Retail mfc140u RVA 0x21c480.
extern "C" void MS_ABI impl__OnCloseDocument_CDocument__UEAAXXZ(CDocument* pThis) {
    if((pThis->m_bSearchMode || pThis->m_bPreviewHandlerMode || pThis->m_bGetThumbnailMode) && !pThis->m_bFinalRelease)return;
    BOOL autoDelete=pThis->m_bAutoDelete;pThis->m_bAutoDelete=FALSE;
    while(!pThis->m_viewList.IsEmpty()) {
        auto* view=static_cast<CView*>(pThis->m_viewList.GetHead());
        auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(view);
        if(!frame)AfxThrowInvalidArgException();
        openmfc::ole_dialog_abi::Call<57,void>(pThis,frame);
        openmfc::ole_dialog_abi::Call<26,BOOL>(frame);
    }
    pThis->m_bAutoDelete=autoDelete;
    openmfc::ole_dialog_abi::Call<54,void>(pThis,3);
    openmfc::ole_dialog_abi::Call<31,void>(pThis);
    if(pThis->m_bAutoDelete)openmfc::ole_dialog_abi::Call<1,void>(pThis,1u); // retail 0x21c480
}

// Symbol: ?DeleteContents@CDocument@@UEAAXXZ
// Retail mfc140u RVA 0x27d0.
extern "C" void MS_ABI impl__DeleteContents_CDocument__UEAAXXZ(CDocument* pThis) {
    (void)pThis; // NOT-A-STUB: retail folds this default to the bare return at RVA 0x27d0.
}
// SetTitle
// Symbol: ?SetTitle@CDocument@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetTitle_CDocument__UEAAXPEB_W_Z(
    CDocument* pThis, const wchar_t* lpszTitle)
{
    if (pThis) {
        pThis->m_strTitle = lpszTitle ? lpszTitle : L"";
    }
}
extern "C" BOOL impl__AfxFullPath__YAHPEA_WPEB_W_Z(wchar_t*,const wchar_t*);
extern "C" UINT impl__AfxGetFileTitle__YAIPEB_WPEA_WI_Z(const wchar_t*,wchar_t*,UINT);

// Symbol: ?SetPathName@CDocument@@UEAAXPEB_WH@Z
// Retail mfc140u RVA 0x21afe0.
extern "C" void MS_ABI impl__SetPathName_CDocument__UEAAXPEB_WH_Z(
    CDocument* pThis, const wchar_t* lpszPathName, int bAddToMRU)
{
    // Retail 0x21afe0: normalize before storing; title/MRU remain virtual.
    if(!lpszPathName)AfxThrowInvalidArgException();
    wchar_t path[MAX_PATH],title[256];
    if(wcslen(lpszPathName)>=MAX_PATH || !impl__AfxFullPath__YAHPEA_WPEB_W_Z(path,lpszPathName))
        AfxThrowFileException(CFileException::badPath,-1,lpszPathName);
    pThis->m_strPathName=path;
    pThis->m_bEmbedded=FALSE;
    if(!impl__AfxGetFileTitle__YAIPEB_WPEA_WI_Z(path,title,256))
        openmfc::ole_dialog_abi::Call<23,void>(pThis,static_cast<const wchar_t*>(title));
    if(bAddToMRU)openmfc::ole_dialog_abi::Call<44,void>(AfxGetApp(),static_cast<const wchar_t*>(pThis->m_strPathName));
}

// Symbol: ?SaveModified@CDocument@@UEAAHXZ
// Retail mfc140u RVA 0x21b5b0.
extern "C" int MS_ABI impl__SaveModified_CDocument__UEAAHXZ(CDocument* pThis) {
    if(!openmfc::ole_dialog_abi::Call<26,BOOL>(pThis))return TRUE;
    void* handler=DocumentRecoveryHandler();
    if(handler && openmfc::ole_dialog_abi::Call<14,BOOL>(handler))return TRUE;
    CString name;
    if(pThis->m_strPathName.IsEmpty()) {
        name=pThis->m_strTitle;
        if(handler){CString recovered=DocumentRecoveryName(handler,pThis);if(!recovered.IsEmpty())name=recovered;}
        if(name.IsEmpty() && !name.LoadString(0xf003))AfxThrowInvalidArgException();
    } else {
        wchar_t title[MAX_PATH]={};::GetFileTitleW(pThis->m_strPathName,title,MAX_PATH);name=title;
    }
    CString prompt;impl__AfxFormatString1__YAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IPEB_W_Z(&prompt,0xf103,name);
    int answer=impl__AfxMessageBox__YAHPEB_WII_Z(prompt,MB_YESNOCANCEL,0xf103);
    if(answer==IDCANCEL)return FALSE;
    if(answer==IDYES)return openmfc::ole_dialog_abi::Call<59,BOOL>(pThis);
    return TRUE; // retail 0x21b5b0
}

// Symbol: ?DoSave@CDocument@@UEAAHPEB_WH@Z
// Retail mfc140u RVA 0x21b1f0.
extern "C" int MS_ABI impl__DoSave_CDocument__UEAAHPEB_WH_Z(
    CDocument* pThis, const wchar_t* lpszPathName, int bReplace)
{
    CString path(lpszPathName);
    if(path.IsEmpty()) {
        path=pThis->m_strPathName;
        if(bReplace && path.IsEmpty()) {
            path=pThis->m_strTitle;
            const wchar_t* invalid=wcspbrk(path,L":/\\");
            if(invalid)path=path.Left(static_cast<int>(invalid-static_cast<const wchar_t*>(path)));
            if(path.GetLength()>256)path=path.Left(256);
            if(auto* handler=DocumentRecoveryHandler()){CString recovered=DocumentRecoveryName(handler,pThis);if(!recovered.IsEmpty())path=recovered;}
            if(pThis->m_pDocTemplate) {
                CString extensions;
                if(openmfc::ole_dialog_abi::Call<27,BOOL>(pThis->m_pDocTemplate,&extensions,4) && !extensions.IsEmpty()) {
                    const wchar_t* semi=wcschr(extensions,L';');path+=semi?extensions.Left(static_cast<int>(semi-static_cast<const wchar_t*>(extensions))):extensions;
                }
            }
        }
        if(!impl__DoPromptFileName_CWinApp__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z(AfxGetApp(),&path,bReplace?0xf001:0xf004,0x804,FALSE,pThis->m_pDocTemplate))return FALSE;
    }
    if(!openmfc::ole_dialog_abi::Call<34,BOOL>(pThis,static_cast<const wchar_t*>(path))) {
        if(!lpszPathName)::DeleteFileW(path);
        return FALSE;
    }
    if(bReplace) {
        openmfc::ole_dialog_abi::Call<24,void>(pThis,static_cast<const wchar_t*>(path),TRUE);
        openmfc::ole_dialog_abi::Call<54,void>(pThis,2);
    }
    return TRUE; // retail 0x21b1f0
}

// Symbol: ?DoFileSave@CDocument@@UEAAHXZ
// Retail mfc140u RVA 0x21b190.
extern "C" int MS_ABI impl__DoFileSave_CDocument__UEAAHXZ(CDocument* pThis) {
    DWORD attributes=::GetFileAttributesW(pThis->m_strPathName);
    const wchar_t* path=pThis->m_strPathName;
    if((attributes&FILE_ATTRIBUTE_READONLY))path=nullptr;
    return openmfc::ole_dialog_abi::Call<58,BOOL>(pThis,path,TRUE); // retail 0x21b190
}
// Symbol: ?GetRuntimeClass@CDocument@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CDocument__UEBAPEAUCRuntimeClass__XZ(const CDocument*) { return &CDocument::classCDocument; }
// Symbol: ?GetThisClass@CDocument@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDocument__SAPEAUCRuntimeClass__XZ() { return &CDocument::classCDocument; }
// Symbol: ?GetMessageMap@CDocument@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CDocument__MEBAPEBUAFX_MSGMAP__XZ(const CDocument*) { return &g_docviewEmptyMap; }
// Symbol: ?GetThisMessageMap@CDocument@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CDocument__KAPEBUAFX_MSGMAP__XZ() { return &g_docviewEmptyMap; }
namespace {
const AFX_INTERFACEMAP_ENTRY documentInterfaces[] = {
    {&__uuidof(IInitializeWithStream),0x150}, {&__uuidof(IPreviewHandler),0x158},
    {&__uuidof(IPreviewHandlerVisuals),0x160}, {&__uuidof(IObjectWithSite),0x168},
    {&IID_IOleWindow,0x170}, {nullptr,static_cast<size_t>(-1)}
};
const AFX_INTERFACEMAP documentInterfaceMap = {
    impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ, documentInterfaces
};
}
// Symbol: ?GetInterfaceMap@CDocument@@MEBAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetInterfaceMap_CDocument__MEBAPEBUAFX_INTERFACEMAP__XZ(const CDocument*) { return &documentInterfaceMap; }
// Symbol: ?GetThisInterfaceMap@CDocument@@KAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetThisInterfaceMap_CDocument__KAPEBUAFX_INTERFACEMAP__XZ() { return &documentInterfaceMap; }
// Symbol: ?GetFile@CDocument@@UEAAPEAVCFile@@PEB_WIPEAVCFileException@@@Z
extern "C" CFile* MS_ABI impl__GetFile_CDocument__UEAAPEAVCFile__PEB_WIPEAVCFileException___Z(CDocument*, const wchar_t* path, unsigned int openFlags, CFileException* exception) {
    CFile* file = new (std::nothrow) CFile();
    if (!file) return nullptr;
    if (!impl__Open_CFile__UEAAHPEB_WIPEAVCFileException___Z(file, path, openFlags, exception)) {
        delete file;
        return nullptr;
    }
    return file;
}

// Symbol: ?ReleaseFile@CDocument@@UEAAXPEAVCFile@@H@Z
// Retail mfc140u RVA 0x21c010.
extern "C" void MS_ABI impl__ReleaseFile_CDocument__UEAAXPEAVCFile__H_Z(CDocument*, CFile* file, int abort) {
    // Retail 0x21c010: abort and close are distinct virtual operations.
    if(abort)openmfc::ole_dialog_abi::Call<20,void>(file);
    else openmfc::ole_dialog_abi::Call<22,void>(file);
    openmfc::ole_dialog_abi::Call<1,void*>(file,1u);
}
// Symbol: ?ClearPathName@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__ClearPathName_CDocument__UEAAXXZ(CDocument* pThis) { if (pThis) pThis->m_strPathName.Empty(); }

// Symbol: ?CanCloseFrame@CDocument@@UEAAHPEAVCFrameWnd@@@Z
// Retail mfc140u RVA 0x21af60.
extern "C" int MS_ABI impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z(CDocument* pThis, CFrameWnd*) {
    void* pos=openmfc::ole_dialog_abi::Call<28,void*>(pThis);
    while(pos) {
        auto* view=openmfc::ole_dialog_abi::Call<29,CView*>(pThis,&pos);
        auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(view);
        if(frame && frame->m_retailPrefix.m_nWindow>0)return TRUE;
    }
    return openmfc::ole_dialog_abi::Call<56,BOOL>(pThis); // retail 0x21af60
}

// Symbol: ?PreCloseFrame@CDocument@@UEAAXPEAVCFrameWnd@@@Z
// Retail mfc140u RVA 0x27d0.
extern "C" void MS_ABI impl__PreCloseFrame_CDocument__UEAAXPEAVCFrameWnd___Z(CDocument* pThis, CFrameWnd*) {
    (void)pThis; // NOT-A-STUB: retail folds this default to the bare return at RVA 0x27d0.
}
// Symbol: ?DisconnectViews@CDocument@@QEAAXXZ
extern "C" void MS_ABI impl__DisconnectViews_CDocument__QEAAXXZ(CDocument* pThis) {
    if (!pThis) return;
    for (CView* view = (pThis->m_viewList.IsEmpty()?nullptr:static_cast<CView*>(pThis->m_viewList.GetHead())); view; ) {
        CView* next = NextView(view);
        view->m_pDocument = nullptr;
        view = next;
    }
    pThis->m_viewList.RemoveAll();
}

// Symbol: ?SendInitialUpdate@CDocument@@QEAAXXZ
// Retail mfc140u RVA 0x21c7e0.
extern "C" void MS_ABI impl__SendInitialUpdate_CDocument__QEAAXXZ(CDocument* pThis) {
    void* pos=openmfc::ole_dialog_abi::Call<28,void*>(pThis);
    while(pos) {
        auto* view=openmfc::ole_dialog_abi::Call<29,CView*>(pThis,&pos);
        openmfc::ole_dialog_abi::Call<101,void>(view);
    } // retail 0x21c7e0
}

// Symbol: ?UpdateFrameCounts@CDocument@@UEAAXXZ
// Retail mfc140u RVA 0x21ade0.
extern "C" void MS_ABI impl__UpdateFrameCounts_CDocument__UEAAXXZ(CDocument* pThis) {
    // Retail 0x21ade0 visits only visible views and numbers each parent once.
    auto walk=[&](auto operation) {
        void* pos=openmfc::ole_dialog_abi::Call<28,void*>(pThis);
        while(pos) {
            auto* view=openmfc::ole_dialog_abi::Call<29,CView*>(pThis,&pos);
            if(::IsWindowVisible(view->m_hWnd))if(auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(view))operation(frame);
        }
    };
    walk([](CFrameWnd* frame){frame->m_retailPrefix.m_nWindow=-1;});
    int count=0;
    walk([&](CFrameWnd* frame){if(frame->m_retailPrefix.m_nWindow==-1)frame->m_retailPrefix.m_nWindow=++count;});
    int current=1;
    walk([&](CFrameWnd* frame){if(frame->m_retailPrefix.m_nWindow==current){if(count==1)frame->m_retailPrefix.m_nWindow=0;openmfc::ole_dialog_abi::Call<107,void>(frame,TRUE);++current;}});
}

// Symbol: ?OnChangedViewList@CDocument@@UEAAXXZ
// Retail mfc140u RVA 0x21adb0.
extern "C" void MS_ABI impl__OnChangedViewList_CDocument__UEAAXXZ(CDocument* pThis) {
    if(pThis->m_viewList.IsEmpty() && pThis->m_bAutoDelete)
        openmfc::ole_dialog_abi::Call<35,void>(pThis);
    else openmfc::ole_dialog_abi::Call<60,void>(pThis); // 0x21adb0
}
// Symbol: ?OnCmdMsg@CDocument@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(CDocument* pThis, unsigned int id, int code, void* extra, AFX_CMDHANDLERINFO* info) { return pThis ? pThis->CCmdTarget::OnCmdMsg(id, code, extra, info) : FALSE; }
// Symbol: ?OnFileSave@CDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileSave_CDocument__IEAAXXZ(CDocument* pThis) { if (pThis) openmfc::ole_dialog_abi::Call<59,BOOL>(pThis); }

// Symbol: ?OnFileSaveAs@CDocument@@IEAAXXZ
// Retail mfc140u RVA 0x21b170.
extern "C" void MS_ABI impl__OnFileSaveAs_CDocument__IEAAXXZ(CDocument* pThis) {
    openmfc::ole_dialog_abi::Call<58,BOOL>(pThis,static_cast<const wchar_t*>(nullptr),TRUE); // 0x21b160
}
// Symbol: ?OnFileClose@CDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileClose_CDocument__IEAAXXZ(CDocument* pThis) { if (pThis && openmfc::ole_dialog_abi::Call<56,BOOL>(pThis)) openmfc::ole_dialog_abi::Call<35,void>(pThis); }
// Symbol: ?ReportSaveLoadException@CDocument@@UEAAXPEB_WPEAVCException@@HI@Z
extern "C" void MS_ABI impl__ReportSaveLoadException_CDocument__UEAAXPEB_WPEAVCException__HI_Z(CDocument*, const wchar_t*, CException* ex, int, unsigned int) { if (ex) impl__ReportError_CException__UEAAHII_Z(ex, MB_OK | MB_ICONEXCLAMATION, 0); }
// Chunk/read-preview state.
// Symbol: ?ClearChunkList@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__ClearChunkList_CDocument__UEAAXXZ(CDocument* pThis) { if (pThis) ClearDocumentChunks(pThis); }
// Symbol: ?BeginReadChunks@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__BeginReadChunks_CDocument__UEAAXXZ(CDocument* pThis) { if (pThis) pThis->m_posReadChunk = pThis->m_lstChunks.GetHeadPosition().pNode; }
// Symbol: ?SetChunkValue@CDocument@@UEAAHPEAUIFilterChunkValue@ATL@@@Z
extern "C" int MS_ABI impl__SetChunkValue_CDocument__UEAAHPEAUIFilterChunkValue_ATL___Z(CDocument* pThis, void* value) {
    if (!pThis || !value) return FALSE;
    // Retail 0x21dd50: reject invalid chunks, find by GUID/PID, append if absent.
    if(!openmfc::ole_dialog_abi::Call<2,BOOL>(value))return FALSE;
    const auto* guid=openmfc::ole_dialog_abi::Call<8,const GUID*>(value);
    DWORD id=openmfc::ole_dialog_abi::Call<9,DWORD>(value);
    auto* found=openmfc::ole_dialog_abi::Call<53,void*>(pThis,guid,id);
    if(!found)pThis->m_lstChunks.AddTail(value);
    return TRUE;
}
// Symbol: ?ReadNextChunkValue@CDocument@@UEAAHPEAPEAUIFilterChunkValue@ATL@@@Z
extern "C" int MS_ABI impl__ReadNextChunkValue_CDocument__UEAAHPEAPEAUIFilterChunkValue_ATL___Z(CDocument* pThis, void** value) {
    if (value) *value = nullptr;
    if (!pThis || !value) return FALSE;
    if(!pThis->m_posReadChunk)return FALSE;
    auto pos=pThis->m_lstChunks.GetHeadPosition();
    pos.pNode=static_cast<decltype(pos.pNode)>(pThis->m_posReadChunk);
    *value=pThis->m_lstChunks.GetNext(pos);
    pThis->m_posReadChunk=pos.pNode;
    return TRUE;
}
// Symbol: ?FindChunk@CDocument@@UEAAPEAU__POSITION@@AEBU_GUID@@K@Z
extern "C" void* MS_ABI impl__FindChunk_CDocument__UEAAPEAU__POSITION__AEBU_GUID__K_Z(CDocument* pThis, const GUID* guid, unsigned long id) {
    if (!pThis || !guid) return nullptr;
    auto pos=pThis->m_lstChunks.GetHeadPosition();
    while(pos!=nullptr) {
        auto current=pos;
        auto* chunk=pThis->m_lstChunks.GetNext(pos);
        const auto* chunkGuid=openmfc::ole_dialog_abi::Call<8,const GUID*>(chunk);
        if(IsEqualGUID(*chunkGuid,*guid) && openmfc::ole_dialog_abi::Call<9,DWORD>(chunk)==id)
            return current.pNode;
    }
    return nullptr;
}

// Symbol: ?RemoveChunk@CDocument@@UEAAXAEBU_GUID@@K@Z
// Retail mfc140u RVA 0x21de20.
extern "C" void MS_ABI impl__RemoveChunk_CDocument__UEAAXAEBU_GUID__K_Z(CDocument* pThis, const GUID* guid, unsigned long id) {
    if (!pThis || !guid) return;
    void* found=openmfc::ole_dialog_abi::Call<53,void*>(pThis,guid,id);
    if(!found)return;
    auto pos=pThis->m_lstChunks.GetHeadPosition();
    pos.pNode=static_cast<decltype(pos.pNode)>(found);
    ::operator delete(pThis->m_lstChunks.GetAt(pos)); // retail 0x21de4b directly deallocates
    pThis->m_lstChunks.RemoveAt(pos);
}

// Symbol: ?LoadDocumentFromStream@CDocument@@UEAAJPEAUIStream@@K@Z
// Retail mfc140u RVA 0x21c8b0.
extern "C" long MS_ABI impl__LoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z(CDocument* pThis, void* stream, unsigned long mode) {
    return openmfc::ole_dialog_abi::Call<64,long>(pThis,stream,mode); // retail 0x21c8b0
}

extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException*);
// Symbol: ?OnLoadDocumentFromStream@CDocument@@UEAAJPEAUIStream@@K@Z
// Retail mfc140u RVA 0x21c8d0.
extern "C" long MS_ABI impl__OnLoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z(CDocument* pThis, void* stream, unsigned long mode) {
    (void)mode;
    if(!stream)return E_INVALIDARG;
    COleStreamFile file;file.Attach(static_cast<IStream*>(stream));
    CArchive archive(&file,3);archive.m_pDocument=pThis;archive.m_bForceFlat=FALSE;
    HRESULT result=S_OK;
    try {openmfc::ole_dialog_abi::Call<2,void>(pThis,&archive);archive.Close();}
    catch(CException* exception){result=impl__Process_COleException__SAJPEBVCException___Z(exception);exception->Delete();}
    return result; // retail 0x21c8d0
}
// Symbol: ?GetThumbnail@CDocument@@UEAAHIPEAPEAUHBITMAP__@@PEAW4WTS_ALPHATYPE@@@Z
extern "C" void MS_ABI impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z(CDocument*, CDC* dc, RECT* rect);
// Symbol: ?OnDrawThumbnail@CDocument@@UEAAXAEAVCDC@@PEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z(CDocument*, CDC* dc, RECT* rect) { if (dc && rect && dc->m_hDC) ::DrawTextW(dc->m_hDC, L"OpenMFC", -1, rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }

// Symbol: ?OnPreviewHandlerQueryFocus@CDocument@@UEAAJPEAPEAUHWND__@@@Z
// Retail mfc140u RVA 0x21c9a0.
extern "C" long MS_ABI impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z(CDocument* pThis, HWND* hwnd) {
    (void)pThis;
    if(!hwnd)return E_INVALIDARG;
    *hwnd=::GetFocus();
    return *hwnd?S_OK:HRESULT_FROM_WIN32(::GetLastError()); // retail 0x21c9a0
}

// Symbol: ?OnPreviewHandlerTranslateAccelerator@CDocument@@UEAAJPEAUtagMSG@@@Z
// Retail mfc140u RVA 0x21c9f0.
extern "C" long MS_ABI impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z(CDocument* pThis, MSG* pMsg) {
    return pThis->m_pPreviewHandlerSite
        ? openmfc::ole_dialog_abi::Call<4,long>(pThis->m_pPreviewHandlerSite,pMsg)
        : S_FALSE; // retail 0x21c9f0
}
// Symbol: ?IsSearchAndOrganizeHandler@CDocument@@QEBAHXZ
// NOT-A-STUB: retail RVA 0x21cdf0 tests the three actual handler-mode BOOLs.
extern "C" int MS_ABI impl__IsSearchAndOrganizeHandler_CDocument__QEBAHXZ(const CDocument* pThis) { return pThis && (pThis->m_bSearchMode || pThis->m_bPreviewHandlerMode || pThis->m_bGetThumbnailMode); }
// Symbol: ?GetDefaultMenu@CDocument@@UEAAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__GetDefaultMenu_CDocument__UEAAPEAUHMENU____XZ(CDocument* pThis) { return pThis ? g_documentExtraStates[pThis].defaultMenu : nullptr; }
// Symbol: ?GetDefaultAccelerator@CDocument@@UEAAPEAUHACCEL__@@XZ
extern "C" HACCEL MS_ABI impl__GetDefaultAccelerator_CDocument__UEAAPEAUHACCEL____XZ(CDocument* pThis) { return pThis ? g_documentExtraStates[pThis].defaultAccel : nullptr; }
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" CFrameWnd* MS_ABI impl__CreatePreviewFrame_CDocTemplate__QEAAPEAVCFrameWnd__PEAVCWnd__PEAVCDocument___Z(CDocTemplate*,CWnd*,CDocument*);
extern "C" int MS_ABI impl__ModifyStyle_CWnd__QEAAHKKI_Z(CWnd*,DWORD,DWORD,UINT);
extern "C" int MS_ABI impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(CWnd*,DWORD,DWORD,UINT);

// Symbol: ?OnCreatePreviewFrame@CDocument@@UEAAHXZ
// Retail mfc140u RVA 0x21ca20.
extern "C" int MS_ABI impl__OnCreatePreviewFrame_CDocument__UEAAHXZ(CDocument* pThis) {
    auto* app=AfxGetApp();
    void* manager=app?app->m_pDocManager:nullptr;
    if(manager) {
        void* pos=openmfc::ole_dialog_abi::Call<6,void*>(manager);
        while(pos) {
            auto* docTemplate=openmfc::ole_dialog_abi::Call<7,CDocTemplate*>(manager,&pos);
            auto* documentClass=*reinterpret_cast<CRuntimeClass**>(reinterpret_cast<BYTE*>(docTemplate)+0xb0);
            if(documentClass==openmfc::ole_dialog_abi::Call<0,CRuntimeClass*>(pThis)) {
                pThis->m_pPreviewFrame=impl__CreatePreviewFrame_CDocTemplate__QEAAPEAVCFrameWnd__PEAVCWnd__PEAVCDocument___Z(docTemplate,impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(pThis->m_hWndHost),pThis);
                break;
            }
        }
    }
    if(!pThis->m_pPreviewFrame)return FALSE;
    auto* view=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetDlgItem(pThis->m_pPreviewFrame->m_hWnd,0xe900));
    auto found=pThis->m_viewList.Find(view);
    if(found!=nullptr){pThis->m_viewList.RemoveAt(found);pThis->m_viewList.AddHead(view);}
    impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(pThis->m_pPreviewFrame,0x200,0,0);
    void* pos=openmfc::ole_dialog_abi::Call<28,void*>(pThis);
    while(pos) {
        auto* current=openmfc::ole_dialog_abi::Call<29,CView*>(pThis,&pos);
        impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(current,0x200,0,0);
        if(!pThis->m_pPreviewFrame->m_pViewActive && ::IsChild(pThis->m_pPreviewFrame->m_hWnd,current?current->m_hWnd:nullptr))pThis->m_pPreviewFrame->m_pViewActive=current;
    }
    return TRUE; // retail 0x21ca20
}

// Symbol: ?OnDocumentEvent@CDocument@@UEAAXW4DocumentEvent@1@@Z
// Retail mfc140u RVA 0x21c580.
extern "C" void MS_ABI impl__OnDocumentEvent_CDocument__UEAAXW4DocumentEvent_1__Z(CDocument* pThis, int eventId) {
    auto* handler=DocumentRecoveryHandler();if(!handler)return;
    if(eventId==0 || eventId==1)openmfc::ole_dialog_abi::Call<20,void>(handler,pThis);
    else if(eventId==2)openmfc::ole_dialog_abi::Call<21,void>(handler,pThis);
    else if(eventId==3 && !openmfc::ole_dialog_abi::Call<14,BOOL>(handler))openmfc::ole_dialog_abi::Call<22,void>(handler,pThis); // 0x21c580
}
// Symbol: ?OnFinalRelease@CDocument@@UEAAXXZ
// Retail RVA 0x21acb0: preview documents relinquish the OLE lock, then close virtually.
extern "C" void MS_ABI impl__OnFinalRelease_CDocument__UEAAXXZ(CDocument* pThis) {
    if (pThis->m_bPreviewHandlerMode) {
        if (pThis->m_bOLELocked) {
            impl__AfxOleUnlockApp__YAXXZ();
            pThis->m_bOLELocked = FALSE;
        }
        pThis->m_bAutoDelete = TRUE;
    }
    pThis->m_bFinalRelease = TRUE;
    openmfc::ole_dialog_abi::Call<35,void>(pThis);
}

// Symbol: ?OnIdle@CDocument@@UEAAXXZ
// Retail mfc140u RVA 0x21c620.
extern "C" void MS_ABI impl__OnIdle_CDocument__UEAAXXZ(CDocument* pThis) {
    auto* handler=DocumentRecoveryHandler();
    if(handler && openmfc::ole_dialog_abi::Call<12,BOOL>(handler))openmfc::ole_dialog_abi::Call<18,void>(handler,pThis,TRUE); // retail 0x21c620
}
// Symbol: ?OnRichPreviewUnload@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnRichPreviewUnload_CDocument__UEAAXXZ(CDocument* pThis) { impl__ClearChunkList_CDocument__UEAAXXZ(pThis); }
// Symbol: ?OnUnloadHandler@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnUnloadHandler_CDocument__UEAAXXZ(CDocument* pThis) { impl__OnRichPreviewUnload_CDocument__UEAAXXZ(pThis); }
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT,UINT,UINT);
extern "C" HWND MS_ABI impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(HWND,HWND*);
extern "C" void MS_ABI impl__DoEnableModeless_CWinApp__SAXH_Z(int);
// Simple MAPI's Win64 records, matching retail's 0x28 / 0x60 stack allocations.
struct DocumentMailFile { ULONG reserved,flags,position; char* path;char* name;void* type; };
struct DocumentMailMessage { ULONG reserved;char *subject,*text,*type,*date,*conversation;ULONG flags;void* originator;ULONG recipients;void* recipientList;ULONG files;DocumentMailFile* fileList; };
static_assert(sizeof(DocumentMailFile)==0x28 && sizeof(DocumentMailMessage)==0x60,"Simple MAPI ABI");

// Symbol: ?OnFileSendMail@CDocument@@IEAAXXZ
// Retail mfc140u RVA 0x2220c0.
extern "C" void MS_ABI impl__OnFileSendMail_CDocument__IEAAXXZ(CDocument* pThis) {
    // Retail 0x2220c0 uses Simple MAPI, saving a temporary attachment when needed.
    static HMODULE module=nullptr;
    if(!module)module=::LoadLibraryW(L"MAPI32.DLL");
    if(!module){impl__AfxMessageBox__YAHIII_Z(0xf190,0,UINT(-1));return;}
    using SendMail=ULONG (WINAPI*)(ULONG_PTR,ULONG_PTR,DocumentMailMessage*,ULONG,ULONG);
    auto send=reinterpret_cast<SendMail>(::GetProcAddress(module,"MAPISendMail"));
    if(!send){impl__AfxMessageBox__YAHIII_Z(0xf191,0,UINT(-1));return;}
    wchar_t attachment[MAX_PATH]={};bool temporary=false;
    if(!pThis->m_strPathName.IsEmpty() && !openmfc::ole_dialog_abi::Call<26,BOOL>(pThis)) {
        wcsncpy(attachment,pThis->m_strPathName,MAX_PATH-1);
    } else {
        wchar_t directory[MAX_PATH];::GetTempPathW(MAX_PATH,directory);
        if(!::GetTempFileNameW(directory,L"afx",0,attachment))AfxThrowFileException(CFileException::genericException,::GetLastError(),directory);
        BOOL modified=openmfc::ole_dialog_abi::Call<26,BOOL>(pThis);
        BOOL saved=openmfc::ole_dialog_abi::Call<58,BOOL>(pThis,static_cast<const wchar_t*>(attachment),FALSE);
        openmfc::ole_dialog_abi::Call<27,void>(pThis,modified);
        if(!saved)return;
        temporary=true;
    }
    wchar_t filename[MAX_PATH]={};
    if(!pThis->m_strPathName.IsEmpty())::GetFileTitleW(pThis->m_strPathName,filename,MAX_PATH);
    else {
        wcsncpy(filename,pThis->m_strTitle,MAX_PATH-1);
        const wchar_t* extension=wcsrchr(filename,L'.');
        if(!extension && pThis->m_pDocTemplate) {
            CString ext;openmfc::ole_dialog_abi::Call<27,BOOL>(pThis->m_pDocTemplate,&ext,4);
            if(wcslen(filename)+ext.GetLength()<MAX_PATH)wcscat(filename,ext);
        }
    }
    char path[MAX_PATH]={},name[MAX_PATH]={};
    ::WideCharToMultiByte(CP_THREAD_ACP,0,attachment,-1,path,MAX_PATH,nullptr,nullptr);
    ::WideCharToMultiByte(CP_THREAD_ACP,0,filename,-1,name,MAX_PATH,nullptr,nullptr);
    DocumentMailFile file={};file.position=ULONG(-1);file.path=path;file.name=name;
    DocumentMailMessage message={};message.files=1;message.fileList=&file;
    impl__DoEnableModeless_CWinApp__SAXH_Z(FALSE);
    HWND top=nullptr;HWND owner=impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(nullptr,&top);
    auto* window=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(owner);
    ::SetCapture(owner);::SetFocus(nullptr);
    if(window)window->m_nFlags|=4;
    ULONG result=send(0,reinterpret_cast<ULONG_PTR>(owner),&message,9,0);
    ::ReleaseCapture();if(window)window->m_nFlags&=~4;
    ::EnableWindow(owner,TRUE);::SetActiveWindow(nullptr);::SetActiveWindow(owner);::SetFocus(owner);
    if(top)::EnableWindow(top,TRUE);
    impl__DoEnableModeless_CWinApp__SAXH_Z(TRUE);
    if(result!=0 && result!=1 && result!=3)impl__AfxMessageBox__YAHIII_Z(0xf192,0,UINT(-1));
    if(temporary && !::DeleteFileW(attachment))AfxThrowFileException(CFileException::genericException,::GetLastError(),attachment);
}

// Symbol: ?OnUpdateFileSendMail@CDocument@@IEAAXPEAVCCmdUI@@@Z
// Retail mfc140u RVA 0x2225c0.
extern "C" void MS_ABI impl__OnUpdateFileSendMail_CDocument__IEAAXPEAVCCmdUI___Z(CDocument* pThis, CCmdUI* ui) {
    (void)pThis;
    static int available=-1;
    if(available==-1)available=::GetProfileIntW(L"MAIL",L"MAPI",0) && ::SearchPathW(nullptr,L"MAPI32.DLL",nullptr,0,nullptr,nullptr);
    if(!ui)return;
    openmfc::ole_dialog_abi::Call<0,void>(ui,available);
    if(!available && ui->m_pMenu) {
        HMENU menu=ui->m_pMenu->m_hMenu;
        UINT before=::GetMenuState(menu,ui->m_nIndex-1,MF_BYPOSITION),after=::GetMenuState(menu,ui->m_nIndex+1,MF_BYPOSITION);
        ::RemoveMenu(menu,ui->m_nIndex,MF_BYPOSITION);
        if(before&after&MF_SEPARATOR) {
            if(before!=UINT(-1))::RemoveMenu(menu,ui->m_nIndex-1,MF_BYPOSITION);
            else if(after!=UINT(-1))::RemoveMenu(menu,ui->m_nIndex,MF_BYPOSITION);
        }
    } // retail 0x2225c0
}
CDocument::CDocument() {
    auto* pThis=this;
    // Initialize members
    pThis->m_bModified = FALSE;
    pThis->m_bAutoDelete = TRUE;
    pThis->m_viewList.RemoveAll();
    pThis->LegacyNextDocument() = nullptr;
    pThis->m_pDocTemplate = nullptr;

    S_CDocumentRetailTail* t = Tail(pThis);
    t->m_bFinalRelease = FALSE;
    t->m_bOLELocked = FALSE;
    t->m_hWndHost = nullptr;
    ::SetRectEmpty(reinterpret_cast<RECT*>(&t->m_rectHost));
    t->m_pStream = nullptr;
    t->m_grfMode = 0;
    t->m_pPreviewFrame = nullptr;
    t->m_spUnkSite = nullptr;
    t->m_bEmbedded = FALSE;
    t->m_bGetThumbnailMode = FALSE;
    t->m_bPreviewHandlerMode = FALSE;
    t->m_bSearchMode = FALSE;
    t->m_clrRichPreviewBackColor = 0x00ffffff;
    t->m_clrRichPreviewTextColor = 0;
    t->m_lfRichPreviewFont.m_hObject = nullptr;
    t->m_pPreviewHandlerSite = nullptr;

    m_posReadChunk=nullptr;m_pDocumentAdapter=nullptr;
    m_xInitializeWithStreamVftable=const_cast<void**>(g_retailVft_CDocument_XInitializeWithStream);
    m_xPreviewHandlerVftable=const_cast<void**>(g_retailVft_CDocument_XPreviewHandler);
    m_xPreviewHandlerVisualsVftable=const_cast<void**>(g_retailVft_CDocument_XPreviewHandlerVisuals);
    m_xObjectWithSiteVftable=const_cast<void**>(g_retailVft_CDocument_XObjectWithSite);
    m_xOleWindowVftable=const_cast<void**>(g_retailVft_CDocument_XOleWindow);
    openmfc::ole_dialog_abi::Install(this,g_retailVft_CDocument);

}
CDocument::~CDocument() {
    if(!openmfc::ole_dialog_abi::RestoreDestructorVptr(this))
        openmfc::ole_dialog_abi::Install(this,g_retailVft_CDocument);
    auto* pThis=this;
    if (auto* documentTemplate = pThis->GetDocTemplate()) openmfc::ole_dialog_abi::Call<26,void>(documentTemplate,pThis);
    // Disconnect all views
    CView* pView = (pThis->m_viewList.IsEmpty()?nullptr:static_cast<CView*>(pThis->m_viewList.GetHead()));
    while (pView) {
        CView* pNext = NextView(pView);
        pView->m_pDocument = nullptr;
        pView = pNext;
    }
    pThis->m_viewList.RemoveAll();
    g_documentExtraStates.erase(pThis);

    if(m_pStream) { m_pStream->Release();m_pStream=nullptr; }
    if(m_pPreviewHandlerSite) { m_pPreviewHandlerSite->Release();m_pPreviewHandlerSite=nullptr; }
    if(m_spUnkSite) { m_spUnkSite->Release();m_spUnkSite=nullptr; }
    if(m_pDocumentAdapter)static_cast<DocumentAdapter*>(m_pDocumentAdapter)->parent=nullptr;
    ClearDocumentChunks(this);
}
int CDocument::OnNewDocument() { return impl__OnNewDocument_CDocument__UEAAHXZ(this); }
int CDocument::OnOpenDocument(const wchar_t* lpszPathName) { return impl__OnOpenDocument_CDocument__UEAAHPEB_W_Z(this, lpszPathName); }
int CDocument::OnSaveDocument(const wchar_t* lpszPathName) { return impl__OnSaveDocument_CDocument__UEAAHPEB_W_Z(this, lpszPathName); }
void CDocument::OnCloseDocument() { impl__OnCloseDocument_CDocument__UEAAXXZ(this); }
void CDocument::DeleteContents() { impl__DeleteContents_CDocument__UEAAXXZ(this); }
void CDocument::SetModifiedFlag(int bModified) { impl__SetModifiedFlag_CDocument__UEAAXH_Z(this, bModified); }
int CDocument::IsModified() const { return impl__IsModified_CDocument__UEBAHXZ(this); }
void CDocument::SetTitle(const wchar_t* lpszTitle) { impl__SetTitle_CDocument__UEAAXPEB_W_Z(this, lpszTitle); }
const wchar_t* CDocument::GetTitle() const { return impl__GetTitle_CDocument__UEBAPEB_WXZ(this); }
void CDocument::SetPathName(const wchar_t* lpszPathName, int bAddToMRU) { impl__SetPathName_CDocument__UEAAXPEB_WH_Z(this, lpszPathName, bAddToMRU); }
const wchar_t* CDocument::GetPathName() const { return impl__GetPathName_CDocument__UEBAPEB_WXZ(this); }
void CDocument::AddView(CView* pView) { impl__AddView_CDocument__UEAAXPEAVCView___Z(this, pView); }
void CDocument::RemoveView(CView* pView) { impl__RemoveView_CDocument__UEAAXPEAVCView___Z(this, pView); }
void* CDocument::GetFirstViewPosition() const { return impl__GetFirstViewPosition_CDocument__UEBAPEAXXZ(this); }
CView* CDocument::GetNextView(void*& pos) const { return impl__GetNextView_CDocument__UEBAPEAVCView__AEAPEAX_Z(this, pos); }
void CDocument::UpdateAllViews(CView* pSender, unsigned long lHint, CObject* pHint) { impl__UpdateAllViews_CDocument__UEAAXPEAVCView__KPEAVCObject___Z(this, pSender, lHint, pHint); }
int CDocument::SaveModified() { return impl__SaveModified_CDocument__UEAAHXZ(this); }
int CDocument::DoSave(const wchar_t* lpszPathName, int bReplace) { return impl__DoSave_CDocument__UEAAHPEB_WH_Z(this, lpszPathName, bReplace); }
int CDocument::DoFileSave() { return impl__DoFileSave_CDocument__UEAAHXZ(this); }
void CDocument::Serialize(CArchive& ar) { impl__Serialize_CDocument__UEAAXAEAVCArchive___Z(this, &ar); }

//=============================================================================
// CDocument's nested interface parts (rich-preview / search handler support).
//
// Every method below is transcribed from the retail body in mfc140u.dll.  Only
// XInitializeWithStream::Initialize, XPreviewHandler::DoPreview,
// XObjectWithSite::GetSite and the two XOleWindow methods resolve by name in
// mfc140u_rva_symbols.json; the others were located through the part
// vftables the retail constructor (RVA 0x21a9c0 (mfc140u)) parks at +0x150..
// +0x170 (vftables at 0x180328ec8/0x180328e70/0x180328e38/0x180328e08/
// 0x180328dd8 (mfc140u)), in IUnknown-then-interface-declaration slot order.
//
// Every retail body opens with METHOD_PROLOGUE_EX_(CDocument, <Part>): the
// part-to-document this-adjustment plus an AFX_MAINTAIN_STATE2 built from
// CCmdTarget::m_pModuleState (doc+0x38) and popped on exit. ContextSensitiveHelp
// reproduces this switch below; the other parts retain their existing handling.
//
// Retail virtual calls go through CDocument's vftable; the byte offsets named
// below were identified from a CDocument-derived vftable in the ANSI twin
// (RVA 0x2efe28 (mfc140), whose slot 0 resolves to COleServerDocEx and whose
// slots 0x208/0x210/0x218 are CDocument's own bodies): 0x100 OnNewDocument,
// 0x160 OnRichPreviewUnload, 0x168 LoadDocumentFromStream,
// 0x208 OnPreviewHandlerQueryFocus, 0x210 OnPreviewHandlerTranslateAccelerator,
// 0x218 OnCreatePreviewFrame.  Slots 0x138..0x158 all point at one shared bare
// `ret` (0x2820 (mfc140)); by declaration order between ReleaseFile (0x130)
// and OnRichPreviewUnload (0x160) they are OnBeforeRichPreviewFontChanged,
// OnRichPreviewFontChanged, OnRichPreviewTextColorChanged,
// OnRichPreviewBackColorChanged and OnRichPreviewSiteChanged -- the empty
// inline notifications of afxwin.h, which are not exported.
//
// DEVIATION, stated once for the whole block: OpenMFC's CDocument declares
// OnNewDocument as a virtual, so that call is a C++ virtual call -- but through
// OpenMFC's OWN g++ vtable layout, where OnNewDocument sits at byte offset 0x40
// (measured: &CDocument::OnNewDocument encodes 0x41 under the Itanium ABI), not
// at retail's 0x100.  It is correct for a document whose vptr is an OpenMFC-
// compiled vtable; for an object carrying a retail-layout MSVC vtable it would
// reach a different slot.  OpenMFC declares none of OnCreatePreviewFrame,
// LoadDocumentFromStream, OnRichPreviewUnload, OnPreviewHandlerQueryFocus or
// OnPreviewHandlerTranslateAccelerator, so those sites call this file's
// CDocument base thunk directly and a derived override is NOT picked up.  Note
// that several of those OpenMFC base thunks do not match their retail bodies
// (see the notes on Unload and QueryFocus).  The five empty notifications are
// omitted: with no OpenMFC declaration no override can exist, and the base
// body is a no-op.
//
// All fifteen entry points are also present in mfc140u.dll's own export table
// (mfc_complete_ordinal_mapping.json ordinals), at exactly the RVAs the part
// vftable slots give; they are merely missing from mfc140u_rva_symbols.json.
//=============================================================================

// Symbol: ?ContextSensitiveHelp@XOleWindow@CDocument@@UEAAJH@Z
// XOleWindow::ContextSensitiveHelp(BOOL) -- RVA 0x21dcb0 (mfc140u): only the
// module-state push/pop, then `mov $0x80004001,%eax`: always E_NOTIMPL, the
// argument is never read.
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleWindow_CDocument__UEAAJH_Z(void* pThisItf, int fEnterMode) {
    (void)fEnterMode;
    auto* document = DocFromPart(pThisItf, kXOleWindowOffset);
    // METHOD_PROLOGUE's state switch uses document+0x38 (retail RVA 0x21dcb0).
    auto* previous = impl__AfxSetModuleState__YAPEAVAFX_MODULE_STATE__PEAV1__Z(document->m_pModuleState);
    impl__AfxSetModuleState__YAPEAVAFX_MODULE_STATE__PEAV1__Z(previous);
    return E_NOTIMPL;
}

// Symbol: ?DoPreview@XPreviewHandler@CDocument@@UEAAJXZ
// Retail mfc140u RVA 0x21d330.
extern "C" long MS_ABI impl__DoPreview_XPreviewHandler_CDocument__UEAAJXZ(void* pThisItf) {
    CDocument* pThis = DocFromPart(pThisItf, kXPreviewHandlerOffset);
    S_CDocumentRetailTail* t = Tail(pThis);
    if (t->m_pStream == nullptr) return E_FAIL;
    t->m_bEmbedded = TRUE;
    openmfc::ole_dialog_abi::Call<32,BOOL>(pThis);
    if (!openmfc::ole_dialog_abi::Call<67,BOOL>(pThis)) return E_FAIL;

    const long hr = openmfc::ole_dialog_abi::Call<45,long>(pThis,t->m_pStream,t->m_grfMode);
    t->m_pStream->Release();
    t->m_pStream = nullptr;
    if (hr != S_OK) return hr;

    if (t->m_pPreviewFrame != nullptr) {
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(t->m_pPreviewFrame, nullptr,
            t->m_rectHost.left, t->m_rectHost.top,
            t->m_rectHost.right - t->m_rectHost.left, t->m_rectHost.bottom - t->m_rectHost.top,
            SWP_NOZORDER | SWP_NOACTIVATE);
        impl__ShowWindow_CWnd__QEAAHH_Z(t->m_pPreviewFrame, SW_SHOW);
    }
    impl__SendInitialUpdate_CDocument__QEAAXXZ(pThis);
    return S_OK;
}

// Symbol: ?GetSite@XObjectWithSite@CDocument@@UEAAJAEBU_GUID@@PEAPEAX@Z
// XObjectWithSite::GetSite(REFIID riid, void** ppvSite) -- RVA 0x21daa0 (mfc140u):
//     if (ppvSite == NULL) return E_POINTER;
//     if (pThis->m_spUnkSite != NULL)                     // -0x98 == doc+0xd0
//         return pThis->m_spUnkSite->QueryInterface(riid, ppvSite);
//     *ppvSite = NULL;
//     return E_FAIL;
extern "C" long MS_ABI impl__GetSite_XObjectWithSite_CDocument__UEAAJAEBU_GUID__PEAPEAX_Z(
        void* pThisItf, const GUID* riid, void** ppvSite) {
    if (ppvSite == nullptr) return E_POINTER;
    S_CDocumentRetailTail* t = Tail(DocFromPart(pThisItf, kXObjectWithSiteOffset));
    if (t->m_spUnkSite != nullptr) return t->m_spUnkSite->QueryInterface(*riid, ppvSite);
    *ppvSite = nullptr;
    return E_FAIL;
}

// Symbol: ?GetWindow@XOleWindow@CDocument@@UEAAJPEAPEAUHWND__@@@Z
// XOleWindow::GetWindow(HWND* phwnd) -- RVA 0x21dc50 (mfc140u):
//     if (phwnd == NULL) return E_INVALIDARG;
//     *phwnd = pThis->m_hWndHost;                         // -0xd0 == doc+0xa0
//     return S_OK;
extern "C" long MS_ABI impl__GetWindow_XOleWindow_CDocument__UEAAJPEAPEAUHWND_____Z(void* pThisItf, HWND* phwnd) {
    if (phwnd == nullptr) return E_INVALIDARG;
    *phwnd = Tail(DocFromPart(pThisItf, kXOleWindowOffset))->m_hWndHost;
    return S_OK;
}

// Symbol: ?Initialize@XInitializeWithStream@CDocument@@UEAAJPEAUIStream@@K@Z
// XInitializeWithStream::Initialize(IStream* pStream, DWORD grfMode) --
// RVA 0x21d030 (mfc140u):
//     if (pStream == NULL) return E_INVALIDARG;
//     pThis->m_bPreviewHandlerMode = TRUE;                // -0x24 == doc+0x12c
//     pThis->m_bAutoDelete = FALSE;                       // -0x30 == doc+0x120
//     pStream->AddRef();
//     pThis->m_pStream = pStream;                         // doc+0xb8
//     pThis->m_grfMode = grfMode;                         // doc+0xc0
//     if (!pThis->m_bOLELocked) {                         // doc+0x98
//         AfxOleLockApp();  // inlined: AfxGetModuleState() then lock incl 0x60
//         pThis->m_bOLELocked = TRUE;
//     }
//     return S_OK;
// A stream already held in m_pStream is overwritten without a Release, as in
// retail.  m_bAutoDelete is OpenMFC's declared member (+0x34), not the
// overlay.  The inlined lock sequence is exactly the body of AfxOleLockApp
// (RVA 0x25f240 (mfc140u)), so that thunk is called.  OpenMFC's AfxOleLockApp
// (detail/OlecoreSupport.cpp) is not a byte copy of retail's: besides counting
// the lock it also calls ::CoAddRefServerProcess.
// Not mirrored: OpenMFC's IsSearchAndOrganizeHandler reads its own side-table
// flag, not the overlay's m_bPreviewHandlerMode set here.
extern "C" long MS_ABI impl__Initialize_XInitializeWithStream_CDocument__UEAAJPEAUIStream__K_Z(
        void* pThisItf, IStream* pStream, unsigned long grfMode) {
    if (pStream == nullptr) return E_INVALIDARG;
    CDocument* pThis = DocFromPart(pThisItf, kXInitializeWithStreamOffset);
    S_CDocumentRetailTail* t = Tail(pThis);
    t->m_bPreviewHandlerMode = TRUE;
    pThis->m_bAutoDelete = FALSE;
    pStream->AddRef();
    t->m_pStream = pStream;
    t->m_grfMode = grfMode;
    if (!t->m_bOLELocked) {
        impl__AfxOleLockApp__YAXXZ();
        t->m_bOLELocked = TRUE;
    }
    return S_OK;
}

// Symbol: ?QueryFocus@XPreviewHandler@CDocument@@UEAAJPEAPEAUHWND__@@@Z
// XPreviewHandler::QueryFocus(HWND* phwnd) -- RVA 0x21d550 (mfc140u):
//     return pThis->OnPreviewHandlerQueryFocus(phwnd);    // vftable 0x208
// The dispatch is transcribed faithfully, but OpenMFC's base thunk returns the
// first view's HWND; retail's base (RVA 0x21c9a0 (mfc140u)) stores ::GetFocus()
// and returns HRESULT_FROM_WIN32(GetLastError()) when that is NULL.
extern "C" long MS_ABI impl__QueryFocus_XPreviewHandler_CDocument__UEAAJPEAPEAUHWND_____Z(void* pThisItf, HWND* phwnd) {
    return impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z(
        DocFromPart(pThisItf, kXPreviewHandlerOffset), phwnd);
}

// Symbol: ?SetBackgroundColor@XPreviewHandlerVisuals@CDocument@@UEAAJK@Z
// Retail mfc140u RVA 0x21d730.
extern "C" long MS_ABI impl__SetBackgroundColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z(void* pThisItf, unsigned long color) {
    auto* document=DocFromPart(pThisItf,kXPreviewHandlerVisualsOffset);
    document->m_clrRichPreviewBackColor=color;openmfc::ole_dialog_abi::Call<42,void>(document);
    return S_OK;
}

// Symbol: ?SetFocus@XPreviewHandler@CDocument@@UEAAJXZ
// XPreviewHandler::SetFocus() -- RVA 0x21d4f0 (mfc140u):
//     if (pThis->m_pPreviewFrame != NULL                  // -0x90 == doc+0xc8
//         && ::IsWindow(pThis->m_pPreviewFrame->m_hWnd))  // IAT 0x1802c7138 (mfc140u) = IsWindow
//         pThis->m_pPreviewFrame->SetFocus();             // CWnd::SetFocus (0x2a7a70 (mfc140))
//     return S_OK;
extern "C" long MS_ABI impl__SetFocus_XPreviewHandler_CDocument__UEAAJXZ(void* pThisItf) {
    S_CDocumentRetailTail* t = Tail(DocFromPart(pThisItf, kXPreviewHandlerOffset));
    if (t->m_pPreviewFrame != nullptr && ::IsWindow(t->m_pPreviewFrame->m_hWnd))
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(t->m_pPreviewFrame);
    return S_OK;
}

// Symbol: ?SetFont@XPreviewHandlerVisuals@CDocument@@UEAAJPEBUtagLOGFONTW@@@Z
// Retail mfc140u RVA 0x21d790.
extern "C" long MS_ABI impl__SetFont_XPreviewHandlerVisuals_CDocument__UEAAJPEBUtagLOGFONTW___Z(void* pThisItf, const LOGFONTW* plf) {
    if(!plf)return E_POINTER;
    auto* document=DocFromPart(pThisItf,kXPreviewHandlerVisualsOffset);
    openmfc::ole_dialog_abi::Call<39,void>(document);
    impl__DeleteObject_CGdiObject__QEAAHXZ(&document->m_lfRichPreviewFont);
    impl__Attach_CGdiObject__QEAAHPEAX_Z(&document->m_lfRichPreviewFont,::CreateFontIndirectW(plf));
    openmfc::ole_dialog_abi::Call<40,void>(document);return S_OK; // 0x21d790
}

// Symbol: ?SetRect@XPreviewHandler@CDocument@@UEAAJPEBUtagRECT@@@Z
// XPreviewHandler::SetRect(const RECT* prc) -- RVA 0x21d270 (mfc140u):
//     if (prc == NULL) return E_INVALIDARG;
//     ::CopyRect(&pThis->m_rectHost, prc);      // IAT 0x1802c7218 (mfc140u) = CopyRect
//     if (pThis->m_pPreviewFrame != NULL) {
//         pThis->m_pPreviewFrame->SetWindowPos(NULL, 0, 0,
//             m_rectHost.right - m_rectHost.left, m_rectHost.bottom - m_rectHost.top,
//             SWP_NOZORDER | SWP_NOACTIVATE);   // CWnd::SetWindowPos
//         pThis->CDocument::UpdateAllViews(NULL, 0, NULL); // the exported non-virtual,
//                                               // 0x21ac40 (mfc140)
//     }
//     return S_OK;
extern "C" long MS_ABI impl__SetRect_XPreviewHandler_CDocument__UEAAJPEBUtagRECT___Z(void* pThisItf, const RECT* prc) {
    if (prc == nullptr) return E_INVALIDARG;
    CDocument* pThis = DocFromPart(pThisItf, kXPreviewHandlerOffset);
    S_CDocumentRetailTail* t = Tail(pThis);
    ::CopyRect(reinterpret_cast<RECT*>(&t->m_rectHost), prc);
    if (t->m_pPreviewFrame != nullptr) {
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(t->m_pPreviewFrame, nullptr, 0, 0,
            t->m_rectHost.right - t->m_rectHost.left, t->m_rectHost.bottom - t->m_rectHost.top,
            SWP_NOZORDER | SWP_NOACTIVATE);
        impl__UpdateAllViews_CDocument__QEAAXPEAVCView___JPEAVCObject___Z(pThis, nullptr, 0, nullptr);
    }
    return S_OK;
}

// Symbol: ?SetSite@XObjectWithSite@CDocument@@UEAAJPEAUIUnknown@@@Z
// Retail mfc140u RVA 0x21d9c0.
extern "C" long MS_ABI impl__SetSite_XObjectWithSite_CDocument__UEAAJPEAUIUnknown___Z(void* pThisItf, IUnknown* punkSite) {
    S_CDocumentRetailTail* t = Tail(DocFromPart(pThisItf, kXObjectWithSiteOffset));
    if (t->m_spUnkSite != punkSite) {
        if (punkSite != nullptr) punkSite->AddRef();
        IUnknown* pOld = t->m_spUnkSite;
        t->m_spUnkSite = punkSite;
        if (pOld != nullptr) pOld->Release();
    }
    if (t->m_pPreviewHandlerSite != nullptr) {
        t->m_pPreviewHandlerSite->Release();
        t->m_pPreviewHandlerSite = nullptr;
    }
    if (t->m_spUnkSite != nullptr)
        t->m_spUnkSite->QueryInterface(kIID_IPreviewHandlerFrame, reinterpret_cast<void**>(&t->m_pPreviewHandlerSite));
    openmfc::ole_dialog_abi::Call<43,void>(DocFromPart(pThisItf,kXObjectWithSiteOffset));
    return S_OK;
}

// Symbol: ?SetTextColor@XPreviewHandlerVisuals@CDocument@@UEAAJK@Z
// Retail mfc140u RVA 0x21d840.
extern "C" long MS_ABI impl__SetTextColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z(void* pThisItf, unsigned long color) {
    auto* document=DocFromPart(pThisItf,kXPreviewHandlerVisualsOffset);
    document->m_clrRichPreviewTextColor=color;openmfc::ole_dialog_abi::Call<41,void>(document);
    return S_OK;
}

// Symbol: ?SetWindow@XPreviewHandler@CDocument@@UEAAJPEAUHWND__@@PEBUtagRECT@@@Z
// XPreviewHandler::SetWindow(HWND hwnd, const RECT* prc) -- RVA 0x21d200 (mfc140u):
//     pThis->m_hWndHost = hwnd;                           // -0xb8 == doc+0xa0
//     if (prc != NULL)
//         ::CopyRect(&pThis->m_rectHost, prc);  // IAT 0x1802c7218 (mfc140u) = CopyRect
//     return S_OK;
// hwnd is stored unvalidated and nothing is re-parented or resized here.
extern "C" long MS_ABI impl__SetWindow_XPreviewHandler_CDocument__UEAAJPEAUHWND____PEBUtagRECT___Z(
        void* pThisItf, HWND hwnd, const RECT* prc) {
    S_CDocumentRetailTail* t = Tail(DocFromPart(pThisItf, kXPreviewHandlerOffset));
    t->m_hWndHost = hwnd;
    if (prc != nullptr) ::CopyRect(reinterpret_cast<RECT*>(&t->m_rectHost), prc);
    return S_OK;
}

// Symbol: ?TranslateAcceleratorW@XPreviewHandler@CDocument@@UEAAJPEAUtagMSG@@@Z
// XPreviewHandler::TranslateAccelerator(MSG* pmsg) -- missing from
// mfc140u_rva_symbols.json, but mfc140u's export table resolves this symbol to
// RVA 0x21d5b0 (mfc140u), which is also slot 9 of the XPreviewHandler vftable
// (0x180328e70 (mfc140u)); identical in shape to the ANSI twin's
// ?TranslateAcceleratorA@... at 0x21ba90 (mfc140):
//     return pThis->OnPreviewHandlerTranslateAccelerator(pmsg); // vftable 0x210
extern "C" long MS_ABI impl__TranslateAcceleratorW_XPreviewHandler_CDocument__UEAAJPEAUtagMSG___Z(void* pThisItf, MSG* pmsg) {
    return impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z(
        DocFromPart(pThisItf, kXPreviewHandlerOffset), pmsg);
}

// Symbol: ?Unload@XPreviewHandler@CDocument@@UEAAJXZ
// XPreviewHandler::Unload() -- RVA 0x21d4a0 (mfc140u):
//     pThis->OnRichPreviewUnload();                       // vftable 0x160
//     return S_OK;
// The dispatch is transcribed faithfully, but OpenMFC's base thunk only clears
// the chunk list; retail's base (RVA 0x21ce10 (mfc140u)) also clears
// m_bModified, calls vftable 0x220 and DeleteContents, releases
// m_pPreviewHandlerSite, calls ::DestroyWindow on m_pPreviewFrame's HWND (when
// ::IsWindow) and clears the pointer, releases m_pStream and
// resets m_hWndHost/m_rectHost/m_grfMode.
extern "C" long MS_ABI impl__Unload_XPreviewHandler_CDocument__UEAAJXZ(void* pThisItf) {
    impl__OnRichPreviewUnload_CDocument__UEAAXXZ(DocFromPart(pThisItf, kXPreviewHandlerOffset));
    return S_OK;
}
