#include "client_framework_exception.h"
#pragma once
#include "openmfc/afxinet.h"
#include "openmfc/afxstat_.h"
#include "detail/WindowHandleMapSupport.h"
#include "detail/RegcoreSupport.h"
#include <cstdio>
#include <cstdlib>

// A test replaces what is outside its subject, and ends when that is used.
[[noreturn]] inline void UnexpectedCall(const char* function) {
    std::fprintf(stderr,"Unexpected call of %s\n",function);
    // Offsets for the map file of the linker.
    void* callers[12];
    const int count=::CaptureStackBackTrace(1,12,callers,nullptr);
    for(int i=0;i<count;++i)std::fprintf(stderr," +%llx",static_cast<BYTE*>(callers[i])-reinterpret_cast<BYTE*>(::GetModuleHandleW(nullptr)));
    std::fprintf(stderr,"\n");
    std::fflush(stderr);
    std::abort();
}

HINSTANCE g_d2dTestResourceModule = nullptr;
#define g_cmdTestCurrentModule (AfxGetThreadState()->m_pModuleState)
HINSTANCE g_typeCacheInstance=nullptr;
AFX_MODULE_STATE* g_typeCacheInstanceModule=nullptr;
bool g_typeCacheForceNoInstance=false;
HINSTANCE AFXAPI AfxGetInstanceHandle() {
    g_typeCacheInstanceModule=g_cmdTestCurrentModule;
    return g_typeCacheForceNoInstance ? nullptr : g_typeCacheInstance ? g_typeCacheInstance : GetModuleHandleW(nullptr);
}
HINSTANCE AFXAPI AfxGetResourceHandle() { return g_d2dTestResourceModule ? g_d2dTestResourceModule : GetModuleHandleW(nullptr); }
// List serialization is linked for its vtable but is outside these drawing tests.
// Command routing is outside these rendering tests.
int CCmdTarget::OnCmdMsg(unsigned int,int,void*,AFX_CMDHANDLERINFO*) { UnexpectedCall(__FUNCTION__); }
CRuntimeClass CCmdTarget::classCCmdTarget{};
CRuntimeClass CWinThread::classCWinThread{};
CRuntimeClass CWinApp::classCWinApp{};
CRuntimeClass CWnd::classCWnd{"CWnd",sizeof(CWnd),0xffff,nullptr,&CCmdTarget::GetThisClass,nullptr,nullptr};
CRuntimeClass CFileFind::classCFileFind{};
CRuntimeClass CDocument::classCDocument{};
CRuntimeClass CHtmlView::classCHtmlView{};
// CRecordView shares the recordset support unit; form-view creation is outside
// these database and rendering tests.
CRuntimeClass CFormView::classCFormView{};
CRuntimeClass CSplitterWnd::classCSplitterWnd{"CSplitterWnd",sizeof(CSplitterWnd),0xffff,nullptr,&CWnd::GetThisClass,nullptr,nullptr};


// Module switching is peripheral to rendering; these doubles model thread
// state so the command-target tests can verify capture and balanced restore.
thread_local AFX_MODULE_STATE* (*g_windowModuleStateHook)()=nullptr;
extern "C" AFX_MODULE_STATE* MS_ABI impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ() {
    if(g_windowModuleStateHook)return g_windowModuleStateHook();
    // Static serial class registration and resource lookup share the fallback.
    if(!g_cmdTestCurrentModule) {
        static AFX_MODULE_STATE resources;
#ifndef OPENMFC_TEST_WINDOW_HANDLES
        resources.m_hCurrentResourceHandle=AfxGetResourceHandle();
#endif
        return &resources;
    }
    return g_cmdTestCurrentModule;
}

// Module/thread-state lookup is a boundary in the large rendering fixtures.
// Keep an actual CHandleMap so windows assigned HWNDs directly by those
// fixtures meet the native DestroyWindow precondition. Focused window tests
// override this getter to exercise cold maps and module/thread isolation.
extern "C" void* AFXAPI impl___0CWnd__QEAA_XZ(void*);
extern "C" void AFXAPI impl___1CWnd__UEAA_XZ(CWnd*);
static void AFXAPI TestConstructWindow(CObject* self) {impl___0CWnd__QEAA_XZ(self);}
static void AFXAPI TestDestructWindow(CObject* self) {impl___1CWnd__UEAA_XZ(static_cast<CWnd*>(self));}
static int AFXAPI TestAllocationFailure(size_t) {throw std::bad_alloc();}
thread_local AFX_MODULE_THREAD_STATE* (*g_windowModuleThreadStateHook)()=nullptr;
#ifndef OPENMFC_TEST_REAL_MODULE_THREAD_STATE
extern "C" AFX_MODULE_THREAD_STATE* AFXAPI impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ() {
    if(g_windowModuleThreadStateHook)return g_windowModuleThreadStateHook();
    struct Fixture {
        alignas(8) BYTE bytes[sizeof(AFX_MODULE_THREAD_STATE)]{};
        CHandleMap map{&CWnd::classCWnd,TestConstructWindow,TestDestructWindow,64,1};
        Fixture() {auto* state=reinterpret_cast<AFX_MODULE_THREAD_STATE*>(bytes);state->m_pmapHWND=&map;state->m_pfnNewHandler=TestAllocationFailure;}
    };
    static thread_local Fixture fixture;
    return reinterpret_cast<AFX_MODULE_THREAD_STATE*>(fixture.bytes);
}
extern "C" AFX_MODULE_THREAD_STATE::NewHandler AFXAPI
impl__AfxSetNewHandler__YAP6AH_K_ZP6AH0_Z_Z(AFX_MODULE_THREAD_STATE::NewHandler handler) {
    auto* state=impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ();
    auto previous=state->m_pfnNewHandler;state->m_pfnNewHandler=handler;return previous;
}
#endif

// Invalid event arguments exercise the framework exception path.
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ() { throw 19; }

// Pointer-array serialization is unrelated to connection enumeration.
CArchive& CArchive::operator<<(const void*) { UnexpectedCall(__FUNCTION__); }
CArchive& CArchive::operator>>(void*&) { UnexpectedCall(__FUNCTION__); }

// Connection-array allocation failures use the framework memory exception.
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ() {
#ifdef OPENMFC_TEST_WINDOW_HANDLES
    static TestFrameworkException error(FALSE);throw &error;
#else
    throw std::bad_alloc();
#endif
}

// Exception diagnostics and application lookup are peripheral to automation.
CRuntimeClass CException::classCException{"CException",sizeof(CException),0xffff,nullptr,&CObject::GetThisClass,nullptr,nullptr};
int CException::GetErrorMessage(wchar_t*,UINT,UINT*) const { UnexpectedCall(__FUNCTION__); }
CWinThread* g_dialogHelpThread=nullptr;
CWinThread* AFXAPI AfxGetThread() { return g_dialogHelpThread; }
CRuntimeClass g_automationMemoryExceptionClass{"CMemoryException",sizeof(CMemoryException),0xffff,nullptr,&CSimpleException::GetThisClass,nullptr,nullptr};
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMemoryException__SAPEAUCRuntimeClass__XZ() { return &g_automationMemoryExceptionClass; }

// Model the recursive CRIT_TYPELIBCACHE lock used by the production lookup.
std::recursive_mutex g_typeCacheTestMutex;
thread_local int g_typeCacheLockDepth=0;
std::recursive_mutex g_messageCacheTestMutex;
thread_local int g_messageCacheLockDepth=0;
std::recursive_mutex g_databaseTestMutex;
thread_local int g_databaseLockDepth=0;
thread_local int g_resourceLockDepth=0;
#ifndef OPENMFC_TEST_REAL_GLOBAL_LOCKS
// The tests observe four of the locks. The library uses others as well.
struct TestGlobalLock {
    std::recursive_mutex* mutex;
    int* depth;
};
static TestGlobalLock FindGlobalLock(int id) {
    static std::recursive_mutex others[32];
    static thread_local int depths[32];
    switch(id) {
    case 0: return {&others[0],&g_resourceLockDepth};
    case 7: return {&g_messageCacheTestMutex,&g_messageCacheLockDepth};
    case 13: return {&g_typeCacheTestMutex,&g_typeCacheLockDepth};
    case 15: return {&g_databaseTestMutex,&g_databaseLockDepth};
    }
    if(id<0 || id>=32)UnexpectedCall(__FUNCTION__);
    return {&others[id],&depths[id]};
}
extern "C" void MS_ABI impl__AfxLockGlobals__YAXH_Z(int id) {
    const auto lock=FindGlobalLock(id);
    lock.mutex->lock();++*lock.depth;
}
extern "C" void MS_ABI impl__AfxUnlockGlobals__YAXH_Z(int id) {
    const auto lock=FindGlobalLock(id);
    if(*lock.depth<=0)UnexpectedCall(__FUNCTION__);
    --*lock.depth;lock.mutex->unlock();
}
#endif

// Generic clone allocation uses the same malloc/free pair as MFC exports.
bool g_testGenericAllocationFailure=false;
#ifndef OPENMFC_TEST_WINDOW_HANDLES
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t bytes) { return g_testGenericAllocationFailure ? nullptr : std::malloc(bytes); }
#endif
int g_testGenericFrees=0;
#ifndef OPENMFC_TEST_WINDOW_HANDLES
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void* memory) { if(memory)++g_testGenericFrees;std::free(memory); }
#else
void (*g_windowHandleContainerAttach)(COleControlContainer*,CWnd*,UINT)=nullptr;
extern "C" void AFXAPI impl__AttachControlSite_COleControlContainer__QEAAXPEAVCWnd__I_Z(
    COleControlContainer* container,CWnd* window,UINT id) {
    if(g_windowHandleContainerAttach)g_windowHandleContainerAttach(container,window,id);
    else UnexpectedCall(__FUNCTION__);
}
#endif
// Generic clone virtuals retain peripheral runtime-class and command siblings.
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CCmdTarget__UEBAPEAUCRuntimeClass__XZ(const CCmdTarget*) { return &CCmdTarget::classCCmdTarget; }
// Command-map lookup is peripheral to the frame/view routing tests. Their
// callback records the real target, arguments and thread routing context.
int (*g_cmdRoutingMapHook)(CCmdTarget*,UINT,int,void*,void*)=nullptr;
extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CCmdTarget* target,UINT id,int code,void* extra,void* info) {
    if(g_cmdRoutingMapHook)return g_cmdRoutingMapHook(target,id,code,extra,info);
    UnexpectedCall(__FUNCTION__);
}

// Native CWnd virtuals outside drawing/message-context coverage abort on use.
extern "C" void MS_ABI impl__PreSubclassWindow_CWnd__UEAAXXZ(CWnd* pThis) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(
    CWnd* pThis, CREATESTRUCTW& cs) { UnexpectedCall(__FUNCTION__); }

extern "C" void MS_ABI impl__CalcWindowRect_CWnd__UEAAXPEAUtagRECT__I_Z(
    CWnd* pThis, RECT* lpClientRect, unsigned int nAdjustType) { UnexpectedCall(__FUNCTION__); }

extern "C" CMenu* MS_ABI impl__GetMenu_CWnd__UEBAPEAVCMenu__XZ(const CWnd* pThis) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__SetMenu_CWnd__UEAAHPEAVCMenu___Z(CWnd* pThis, CMenu* pMenu) { UnexpectedCall(__FUNCTION__); }

extern "C" LONGLONG MS_ABI impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const CWnd* pThis, CPoint point, TOOLINFOW* pTI) { UnexpectedCall(__FUNCTION__); }


extern "C" void MS_ABI impl__WinHelpW_CWnd__UEAAX_KI_Z(CWnd* pThis, unsigned long long dwData, unsigned int nCmd) { UnexpectedCall(__FUNCTION__); }

extern "C" void MS_ABI impl__HtmlHelpW_CWnd__UEAAX_KI_Z(
    CWnd* pThis, unsigned long long data, unsigned int command) { UnexpectedCall(__FUNCTION__); }

extern "C" void MS_ABI impl__WinHelpInternal_CWnd__UEAAX_KI_Z(CWnd* pThis, unsigned long long dwData, unsigned int nCmd) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__ContinueModal_CWnd__UEAAHXZ(CWnd* pThis) { UnexpectedCall(__FUNCTION__); }

extern "C" void MS_ABI impl__EndModalLoop_CWnd__UEAAXH_Z(
    CWnd* pThis, int nResult) { UnexpectedCall(__FUNCTION__); }

extern "C" void MS_ABI impl__OnDrawIconicThumbnailOrLivePreview_CWnd__UEAAXAEAVCDC__VCRect__VCSize__HAEAH_Z(
    CWnd* pThis, CDC* pDC, CRect rc, CSize sz, int bDwmEnabled, int* bUpdateDwm) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__OnAmbientProperty_CWnd__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z(
    CWnd* pThis, COleControlSite* pSite, long dispid, VARIANT* pVar) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__CheckAutoCenter_CWnd__UEAAHXZ(CWnd* pThis) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__IsFrameWnd_CWnd__UEBAHXZ(const CWnd* pThis) { UnexpectedCall(__FUNCTION__); }


extern "C" int MS_ABI impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z(
    CWnd* pThis,
    COleControlContainer* pContainer,
    COleControlSite** ppSite,
    unsigned int nID,
    const GUID* pClsid) { UnexpectedCall(__FUNCTION__); }



extern "C" int MS_ABI impl__OnTouchInput_CWnd__MEAAHVCPoint__HHPEAUtagTOUCHINPUT___Z(
    CWnd* pThis, CPoint pt, int nInputNumber, int nTouchInputs, TOUCHINPUT* pInput) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__OnGestureZoom_CWnd__MEAAHVCPoint__J_Z(
    CWnd* pThis, CPoint pt, long dwFactor) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__OnGesturePan_CWnd__MEAAHVCPoint__0_Z(
    CWnd* pThis, CPoint pt, CPoint pt2) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__OnGestureRotate_CWnd__MEAAHVCPoint__N_Z(
    CWnd* pThis, CPoint pt, double dblRotate) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__OnGestureTwoFingerTap_CWnd__MEAAHVCPoint___Z(
    CWnd* pThis, CPoint pt) { UnexpectedCall(__FUNCTION__); }

extern "C" int MS_ABI impl__OnGesturePressAndTap_CWnd__MEAAHVCPoint__J_Z(
    CWnd* pThis, CPoint pt, long dwExtraInfo) { UnexpectedCall(__FUNCTION__); }


BOOL CWnd::CreateControlContainer(COleControlContainer**) { UnexpectedCall(__FUNCTION__); }
BOOL CWnd::SetOccDialogInfo(_AFX_OCC_DIALOG_INFO*) { UnexpectedCall(__FUNCTION__); }
_AFX_OCC_DIALOG_INFO* CWnd::GetOccDialogInfo() { UnexpectedCall(__FUNCTION__); }
BOOL CWnd::OnChildNotify(UINT,WPARAM,LPARAM,LRESULT*) { UnexpectedCall(__FUNCTION__); }
extern "C" LRESULT MS_ABI impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z(CWnd*,UINT,WPARAM,LPARAM);
LRESULT CWnd::DefWindowProcW(UINT message,WPARAM wparam,LPARAM lparam) {
    return impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z(this,message,wparam,lparam);
}
// Sent-message dispatch uses these peripheral framework siblings.
LRESULT (*g_wndExceptionHandler)(CException*,const MSG*)=nullptr;
extern "C" LRESULT MS_ABI impl__AfxProcessWndProcException__YA_JPEAVCException__PEBUtagMSG___Z(CException* error,const MSG* message) {
    if(g_wndExceptionHandler)return g_wndExceptionHandler(error,message);UnexpectedCall(__FUNCTION__);
}
extern "C" void MS_ABI impl__CenterWindow_CWnd__QEAAXPEAV1__Z(CWnd*,CWnd*) { UnexpectedCall(__FUNCTION__); }
#ifndef OPENMFC_TEST_WINDOW_HANDLES
extern "C" int MS_ABI impl__Attach_CWnd__QEAAHPEAUHWND_____Z(CWnd* window,HWND hwnd) { window->m_hWnd=hwnd;return TRUE; }
extern "C" HWND AFXAPI impl__Detach_CWnd__QEAAPEAUHWND____XZ(CWnd* window) {
    HWND previous=window->m_hWnd;window->m_hWnd=nullptr;window->m_pCtrlSite=nullptr;return previous;
}
#endif

extern "C" int MS_ABI impl__OnCommand_CWnd__MEAAH_K_J_Z(CWnd*, WPARAM, LPARAM) { UnexpectedCall(__FUNCTION__); }
extern "C" int MS_ABI impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(CWnd*, WPARAM, LPARAM,LRESULT*) { UnexpectedCall(__FUNCTION__); }

// Runtime descriptors and handle lookup are peripheral to dynamic layout.
// The layout storage, resource parser and all positioning remain production.
CRuntimeClass& g_layoutDialog=CDialog::classCDialog;
CRuntimeClass g_layoutSheet{"CPropertySheet",sizeof(CWnd),0xffff,nullptr,&CWnd::GetThisClass,nullptr,nullptr};
CRuntimeClass g_layoutPage{"CPropertyPage",sizeof(CWnd),0xffff,nullptr,&CWnd::GetThisClass,nullptr,nullptr};
CRuntimeClass g_layoutMfcPage{"CMFCPropertyPage",sizeof(CWnd),0xffff,nullptr,nullptr,nullptr,nullptr};
CRuntimeClass g_layoutMfcSheet{"CMFCPropertySheet",0x71e0,0xffff,nullptr,nullptr,nullptr,nullptr};
CRuntimeClass g_layoutForm{"CFormView",sizeof(CWnd),0xffff,nullptr,&CWnd::GetThisClass,nullptr,nullptr};
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDialog__SAPEAUCRuntimeClass__XZ() { return CDialog::GetThisClass(); }
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPropertySheet__SAPEAUCRuntimeClass__XZ() { return &g_layoutSheet; }
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPropertyPage__SAPEAUCRuntimeClass__XZ() { return &g_layoutPage; }
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPropertyPage__SAPEAUCRuntimeClass__XZ() { return &g_layoutMfcPage; }
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPropertySheet__SAPEAUCRuntimeClass__XZ() { return &g_layoutMfcSheet; }
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFormView__SAPEAUCRuntimeClass__XZ() { return &g_layoutForm; }
CWnd* g_layoutParent=nullptr;
CWnd* (*g_messageWindowLookup)(HWND)=nullptr;
CWnd* (*g_messagePermanentWindowLookup)(HWND)=nullptr;
#ifndef OPENMFC_TEST_WINDOW_HANDLES
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND handle) {
    if(g_messageWindowLookup)return g_messageWindowLookup(handle);
    if(!handle)return nullptr;
    if(g_layoutParent && g_layoutParent->m_hWnd==handle)return g_layoutParent;
    // Other windows get a temporary wrapper, as in the library.
    return static_cast<CWnd*>(impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ()->m_pmapHWND->FromHandle(handle));
}
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND handle) {
    if(g_messagePermanentWindowLookup)return g_messagePermanentWindowLookup(handle);
    return g_messageWindowLookup ? g_messageWindowLookup(handle) : nullptr;
}
#endif
// Menu/GDI map ownership is peripheral to window argument decoding.
CMenu* g_messageMenu=nullptr;
CRuntimeClass CMenu::classCMenu{};
extern "C" CMenu* MS_ABI impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(HMENU handle) {
    if(!handle)return nullptr;
    if(g_messageMenu && g_messageMenu->m_hMenu==handle)return g_messageMenu;
    UnexpectedCall(__FUNCTION__);
}

// Toolbar get/set siblings are peripheral to CToolCmdUI's state translation.
UINT g_toolCommandStyle=0;int g_toolCommandIndex=-1;
extern "C" UINT MS_ABI impl__GetButtonStyle_CToolBar__QEBAIH_Z(const void*,int index) { g_toolCommandIndex=index;return g_toolCommandStyle; }
extern "C" void MS_ABI impl__SetButtonStyle_CToolBar__QEAAXHI_Z(void*,int index,UINT style) { g_toolCommandIndex=index;g_toolCommandStyle=style; }

// Dialog tests exercise exchange/exception behavior; the user-facing message box
// is captured so framework failures cannot open a blocking modal UI.
int g_exchangeMessageBoxes=0;
UINT g_exchangeMessageID=0,g_exchangeMessageFlags=0;
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT id,UINT flags,UINT) { ++g_exchangeMessageBoxes;g_exchangeMessageID=id;g_exchangeMessageFlags=flags;return IDOK; }
#ifndef OPENMFC_TEST_REAL_NOTSUPPORTED_EXCEPTION
extern "C" void MS_ABI impl__AfxThrowNotSupportedException__YAXXZ() { throw new TestFrameworkException; }
#endif
extern "C" int MS_ABI impl__ReportError_CException__UEAAHII_Z(CException*,UINT flags,UINT id) { ++g_exchangeMessageBoxes;g_exchangeMessageID=id;g_exchangeMessageFlags=flags;return IDOK; }
int CException::ReportError(UINT type,UINT message) {return impl__ReportError_CException__UEAAHII_Z(this,type,message);}

// Primitive collection operators are peripheral to DLGINIT storage tests.
// Archive buffering and count methods use their real production owner.
// Control subclassing is modeled at its attachment boundary; container ownership,
// map storage and Win32 DLGINIT message delivery are all production code.
BOOL g_containerSubclassResult=TRUE;
extern "C" int MS_ABI impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(CWnd* control,HWND window) {if(g_containerSubclassResult)control->m_hWnd=window;return g_containerSubclassResult;}
extern "C" HWND MS_ABI impl__UnsubclassWindow_CWnd__QEAAPEAUHWND____XZ(CWnd* control) {HWND window=control->m_hWnd;control->m_hWnd=nullptr;return window;}
CRuntimeClass g_containerShellClass{"CMFCShellListCtrl",sizeof(CWnd),0xffff,nullptr,&CWnd::GetThisClass,nullptr,nullptr};
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCShellListCtrl__SAPEAUCRuntimeClass__XZ() {return &g_containerShellClass;}

// Dialog creation/routing helpers are outside the focused initialization tests.
extern "C" INT_PTR MS_ABI impl__DoModal_CDialog__UEAA_JXZ(CDialog*) {UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z(CDialog*,const wchar_t*,CWnd*) {UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__Create_CDialog__UEAAHIPEAVCWnd___Z(CDialog*,UINT,CWnd*) {UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z(CDialog*,HGLOBAL,CWnd*) {UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z(CDialog*,const DLGTEMPLATE*,CWnd*,void*) {UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z(CDialog*,MSG*) {UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(CDialog*,UINT,int,void*,AFX_CMDHANDLERINFO*) {UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__CheckAutoCenter_CDialog__UEAAHXZ(CDialog*) {UnexpectedCall(__FUNCTION__);}

extern "C" void MS_ABI impl__Delete_CWinThread__UEAAXXZ(CWinThread*) {UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__ProcessMessageFilter_CWinThread__UEAAHHPEAUtagMSG___Z(CWinThread*,int,MSG*) {UnexpectedCall(__FUNCTION__);}
extern "C" LRESULT MS_ABI impl__ProcessWndProcException_CWinThread__UEAA_JPEAVCException__PEBUtagMSG___Z(CWinThread*,CException*,const MSG*) {UnexpectedCall(__FUNCTION__);}

// Font picker tests use real font enumeration and item storage. These unrelated
// frame, application printer and global appearance boundaries remain explicit.
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ(){return nullptr;}
extern "C" BOOL MS_ABI impl__GetPrinterDeviceDefaults_CWinApp__QEAAHPEAUtagPDW___Z(CWinApp*,PRINTDLGW*){UnexpectedCall(__FUNCTION__);}
extern "C" HDC MS_ABI impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(void*,void*){UnexpectedCall(__FUNCTION__);}
extern "C" CFrameWnd* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA=nullptr;
extern "C" BOOL MS_ABI impl__OnChildNotify_CWnd__MEAAHI_K_JPEA_J_Z(CWnd*,UINT,WPARAM,LPARAM,LRESULT*){UnexpectedCall(__FUNCTION__);}
CRuntimeClass g_fontTestToolbarClass{"CMFCToolBar",sizeof(CWnd),0xffff,nullptr,&CWnd::GetThisClass,nullptr,nullptr};
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ(){return &g_fontTestToolbarClass;}
extern "C" BYTE impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720]{};
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*){UnexpectedCall(__FUNCTION__);}

extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ(const CObject*){return CObject::GetThisClass();}
extern "C" BOOL MS_ABI impl__Create_CComboBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(CComboBox*,DWORD,const RECT*,CWnd*,UINT){UnexpectedCall(__FUNCTION__);}
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(const CWnd*,CString*){UnexpectedCall(__FUNCTION__);}
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd*,const wchar_t*){UnexpectedCall(__FUNCTION__);}
extern "C" int MS_ABI impl__GetRowHeight_CMFCToolBar__UEBAHXZ(const void*){UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd*,int){UnexpectedCall(__FUNCTION__);}
extern "C" DWORD MS_ABI impl__GetHotTextColor_CMFCToolBar__SAKXZ(){UnexpectedCall(__FUNCTION__);}
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA=nullptr;
extern "C" void MS_ABI impl__OnDrawComboBorder_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z(void*,CDC*,CRect,BOOL,BOOL,BOOL,void*){UnexpectedCall(__FUNCTION__);}
extern "C" void MS_ABI impl__OnDrawComboDropButton_CMFCVisualManager__UEAAXPEAVCDC__VCRect__HHHPEAVCMFCToolBarComboBoxButton___Z(void*,CDC*,CRect,BOOL,BOOL,BOOL,void*){UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(UINT,CObList*){UnexpectedCall(__FUNCTION__);}
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBarComboBoxButton__SAPEAUCRuntimeClass__XZ(){return CMFCToolBarComboBoxButton::GetThisClass();}
extern "C" BOOL MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(void*,CWnd*,const wchar_t*,const RECT*,UINT_PTR){UnexpectedCall(__FUNCTION__);}
// Tag-manager toolbar-image/style parsing is outside the font property path.
CMFCControlRendererInfo::CMFCControlRendererInfo(){UnexpectedCall(__FUNCTION__);}
CMFCControlRendererInfo::~CMFCControlRendererInfo(){UnexpectedCall(__FUNCTION__);}
BOOL CMFCToolBarImages::Load(UINT,HINSTANCE,BOOL){UnexpectedCall(__FUNCTION__);}
BOOL CMFCToolBarImages::Load(const wchar_t*,DWORD){UnexpectedCall(__FUNCTION__);}
BOOL CMFCToolBarImages::LoadStr(const wchar_t*,HINSTANCE,BOOL){UnexpectedCall(__FUNCTION__);}

extern "C" void MS_ABI impl__Serialize_CMFCToolBarButton__UEAAXAEAVCArchive___Z(void*,CArchive*){UnexpectedCall(__FUNCTION__);}
extern "C" CSize MS_ABI impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(void*,CDC*,const CSize*,BOOL){UnexpectedCall(__FUNCTION__);}
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(void*,CWnd*){UnexpectedCall(__FUNCTION__);}
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(void*,CDC*,const CRect*,void*,BOOL,BOOL,BOOL,BOOL,BOOL){UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(void*,CDC*,const CRect*,BOOL){UnexpectedCall(__FUNCTION__);}
extern "C" BOOL MS_ABI impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(void*,CWnd*,void*){UnexpectedCall(__FUNCTION__);}
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(void*,const void*){UnexpectedCall(__FUNCTION__);}

// Form-view creation and print-client wrappers retain separate base-view tests.
int (*g_formViewCreateHook)(CView*,CREATESTRUCTW*)=nullptr;
extern "C" int MS_ABI impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(CView* self,CREATESTRUCTW* create) {
    if(g_formViewCreateHook)return g_formViewCreateHook(self,create);UnexpectedCall(__FUNCTION__);
}
// Form metadata teardown tests keep the inherited scroll/view lifetime separate.
bool g_formViewBaseDestructorExpected=false;
extern "C" void MS_ABI impl___1CScrollView__UEAA_XZ(CScrollView*) {
    if(!g_formViewBaseDestructorExpected)UnexpectedCall(__FUNCTION__);
}

int (*g_formViewMessageBoxHook)(const wchar_t*,UINT,UINT)=nullptr;
extern "C" int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t* text,UINT type,UINT help) {
    if(g_formViewMessageBoxHook)return g_formViewMessageBoxHook(text,type,help);UnexpectedCall(__FUNCTION__);
}

// Resource allocation failure remains peripheral to painting ownership tests.
extern "C" void MS_ABI impl__AfxThrowResourceException__YAXXZ() {throw 92;}
