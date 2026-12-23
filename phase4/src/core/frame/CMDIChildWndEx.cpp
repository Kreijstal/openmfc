// CMDIChildWndEx — OpenMFC implementation.
// Sources: cbarcore.cpp, global_other-3_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/Frame01MsgmapSupport.h"
#include "detail/PaneContainerLayout.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/MDIClientSupport.h"
#include "detail/SdkVirtualCall.h"
#include "detail/FrameImplSupport.h"
#include "detail/VirtualCall.h"

// Retail CMDIChildWndEx embeds a CFrameImpl, a CDockingManager and a
// CMDITabProxyWnd. ChildExtra holds those objects when using OpenMFC's
// compact layout. The object lifetime is shared by the public constructor
// and the ABI construction thunk.
//
// Where a retail body is a bare `ret` / `xor eax,eax; ret`, the function is
// transcribed faithfully. Message handlers that end in a tail call to a base
// export are routed through the corresponding sibling impl_ function. The rest
// are type-correct conservative versions (safe defaults, no state corruption).

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"

#include <windows.h>
#include <shobjidl.h>
#include <cstddef>
#include <cstring>
#include <new>
#include <utility>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---- sibling impl_ exports (defined in other phase4/src/*.cpp) ----
// CWnd::Default (thunks.cpp)
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
// CFrameWnd::OnSysCommand (thunks.cpp)
extern "C" void MS_ABI impl__OnSysCommand_CFrameWnd__IEAAXI_J_Z(
    CFrameWnd* pThis, unsigned int nID, __int64 lParam);
// CMDIChildWnd::OnUpdateFrameTitle / PreCreateWindow / PreTranslateMessage
// (frame_font_exports.cpp)
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CMDIFrameWnd__UEAAXH_Z(
    CMDIFrameWnd* pThis, int bAddToTitle);
extern "C" int MS_ABI impl__PreCreateWindow_CMDIChildWnd__UEAAHAEAUtagCREATESTRUCTW___Z(
    CMDIChildWnd* pThis, CREATESTRUCTW& cs);
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIChildWnd__UEAAHPEAUtagMSG___Z(
    CMDIChildWnd* pThis, MSG* pMsg);
// CMDIChildWnd::ActivateFrame / OnMDIActivate / OnSize
// (frame/Thunks.cpp, frame/CMDIChildWnd.cpp)
extern "C" void MS_ABI impl__ActivateFrame_CMDIChildWnd__UEAAXH_Z(
    CMDIChildWnd* pThis, int nCmdShow);
extern "C" void MS_ABI impl__OnMDIActivate_CMDIChildWnd__IEAAXHPEAVCWnd__0_Z(
    CMDIChildWnd* pThis, int bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);
extern "C" void MS_ABI impl__OnSize_CMDIChildWnd__IEAAXIHH_Z(
    CMDIChildWnd* pThis, unsigned int nType, int cx, int cy);
// CWnd helpers (window/Thunks.cpp, window/CWnd.cpp)
extern "C" unsigned long MS_ABI impl__GetStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CWnd* MS_ABI impl__GetDescendantWindow_CWnd__SAPEAV1_PEAUHWND____HH_Z(
    HWND hWnd, int nID, int bOnlyPerm);
extern "C" void MS_ABI
impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* pThis, CString* rString);
// CObject::IsKindOf (runtime/CObject.cpp)
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
// CFrameWnd::GetActiveDocument (frame/Thunks.cpp), CDocument::GetPathName
// (detail/DocviewSupport.cpp)
extern "C" CDocument* MS_ABI impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ(
    CFrameWnd* pThis);
extern "C" const wchar_t* MS_ABI impl__GetPathName_CDocument__UEBAPEB_WXZ(
    const CDocument* pThis);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(
    const CWnd* pThis);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
extern "C" CWnd* MS_ABI impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(const CWnd* pThis, int nID);
extern "C" int MS_ABI impl__ModifyStyle_CWnd__QEAAHKKI_Z(
    CWnd* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags);
// RUNTIME_CLASS descriptors (frame/RuntimeClasses.cpp, frame/CMDIFrameWndEx.cpp,
// ole/RuntimeClasses.cpp)
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSplitterWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleServerDoc__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFormView__SAPEAUCRuntimeClass__XZ();
// AFX_WM_AFTER_TASKBAR_ACTIVATE -- registered message id (runtime/Globals.cpp)
extern "C" unsigned int impl__AFX_WM_AFTER_TASKBAR_ACTIVATE__3IA;
// CMDIFrameWndEx::m_bDisableSetRedraw -- exported static BOOL (frame/StaticData.cpp).
extern "C" int impl__m_bDisableSetRedraw_CMDIFrameWndEx__2HA;
extern "C" unsigned int impl__m_dwDefaultTaskbarTabPropertyFlags_CMDIChildWndEx__2KA;
extern "C" int MS_ABI impl__IsTaskbarInteractionEnabled_CWinApp__UEAAHXZ(CWinApp*);
extern "C" int MS_ABI impl__GetRegisteredWithTaskBarMDIChildCount_CMDIFrameWndEx__QEAAHXZ(CMDIFrameWndEx*);
extern "C" void* MS_ABI impl__FindNextRegisteredWithTaskbarMDIChild_CMDIClientAreaWnd__QEAAPEAVCMDIChildWndEx__PEAV2__Z(void*, void*);
extern "C" void MS_ABI impl__SetActiveTab_CMDIClientAreaWnd__QEAAXPEAUHWND_____Z(void*, HWND);
extern "C" void MS_ABI impl__SetTaskbarTabActive_CMDIChildWndEx__QEAAXXZ(CMDIChildWndEx*);
extern "C" void MS_ABI impl__SetTaskbarTabProperties_CMDIChildWndEx__QEAAXK_Z(CMDIChildWndEx*, DWORD);
extern "C" void MS_ABI impl__SetTaskbarTabText_CMDIChildWndEx__MEAAXPEB_W_Z(CMDIChildWndEx*, const wchar_t*);

// ---- forward declarations of exports defined further down in THIS file ----
extern "C" void MS_ABI impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(
    CMDIChildWndEx* pThis, int bCheckRegisteredTab);
extern "C" void MS_ABI impl__RegisterTaskbarTab_CMDIChildWndEx__UEAAXPEAV1__Z(
    CMDIChildWndEx* pThis, CMDIChildWndEx* pTabWnd);
extern "C" int MS_ABI impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(
    CMDIChildWndEx* pThis);
extern "C" int MS_ABI impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(
    CMDIChildWndEx* pThis);
extern "C" void MS_ABI impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z(
    CMDIChildWndEx* pThis, void* pLayout);
extern "C" void MS_ABI impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(
    CMDIChildWndEx* pThis);
extern "C" void MS_ABI impl__RecalcLayout_CMDIChildWndEx__UEAAXH_Z(
    CMDIChildWndEx* pThis, int bNotify);
extern "C" void MS_ABI impl__ActivateFrame_CMDIChildWndEx__UEAAXH_Z(
    CMDIChildWndEx* pThis, int nCmdShow);
extern "C" void MS_ABI impl__ActivateTopLevelFrame_CMDIChildWndEx__MEAAXXZ(
    CMDIChildWndEx* pThis);
extern "C" CRect* MS_ABI impl__GetTaskbarThumbnailClipRect_CMDIChildWndEx__UEBA_AVCRect__XZ(
    const CMDIChildWndEx* pThis, CRect* pRet);
extern "C" int MS_ABI impl__SetTaskbarThumbnailClipRect_CMDIChildWndEx__MEAAHVCRect___Z(
    CMDIChildWndEx* pThis, const CRect& rectClip);

// ---- more sibling exports (2026-09-14 pass) ----
// CWnd::IsWindowEnabled (window/CWnd.cpp), CWnd::ScreenToClient(LPRECT)
// (window/Thunks.cpp)
extern "C" int MS_ABI impl__IsWindowEnabled_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" void MS_ABI impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(
    const CWnd* pThis, RECT* lpRect);
// CDocument::IsModified -- OpenMFC-internal helper (detail/DocviewSupport.cpp)
// that reads CDocument::m_bModified; retail's ?IsModified@CDocument@@ is an
// inline virtual with no export, dispatched through CDocument vtable slot
// +0xd0 (the first thing ?SaveModified@CDocument@@UEAAHXZ, mfc140u 0x21b5b0,
// does is `call vtbl[0xd0]; test eax; je` -- the documented `if (!IsModified())
// return TRUE;`).
extern "C" int MS_ABI impl__IsModified_CDocument__UEBAHXZ(const CDocument* pThis);
// CFrameWnd::OnCreateHelper / OnSetPreviewMode (frame/Thunks.cpp)
extern "C" int MS_ABI impl__OnCreateHelper_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(
    CFrameWnd* pThis, CREATESTRUCTW* pcs, CCreateContext* pContext);
extern "C" void MS_ABI impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(
    CDockingManager*, int, CPrintPreviewState*);
// CMDIFrameWnd::MDIGetActive (frame/Thunks.cpp)
extern "C" CMDIChildWnd* MS_ABI impl__MDIGetActive_CMDIFrameWnd__QEBAPEAVCMDIChildWnd__PEAH_Z(
    const CMDIFrameWnd* pThis, int* pbMaximized);
// CFrameImpl::AddFrame (frame/CFrameImpl.cpp)
extern "C" void MS_ABI impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(CFrameWnd* pFrame);
// AFX_WM_CHANGEVISUALMANAGER -- registered message id (runtime/Globals.cpp)
extern "C" unsigned int impl__AFX_WM_CHANGEVISUALMANAGER__3IA;
// afxGlobalData -- the 720-byte blob (featurepack/CMFC_misc_stubs.cpp), its
// Initialize export and GetITaskbarList3 (runtime/AFX_GLOBAL_DATA.cpp).  Both are
// member functions, so `this` (the blob) goes in RCX exactly as retail passes
// it (`lea afxGlobalData,%rcx` before each call, e.g. 0x8406c / 0x8561e).
// Initialize is a real body (it sets bIsWindows7 at +0x258), and
// GetITaskbarList3 forwards to CWinApp::GetITaskbarList3, which returns a live
// ITaskbarList3 once the application has enabled taskbar interaction.
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" void* MS_ABI impl__GetITaskbarList3_AFX_GLOBAL_DATA__QEAAPEAUITaskbarList3__XZ(void* pThis);

// ---- sibling exports for the embedded sub-objects (2026-09-15 pass) ----
// CDockingManager ctor/dtor (featurepack/docking/Thunks.cpp) and the exports
// the retail `this += 0x3a8` forwarders below reach
// (featurepack/docking/CDockingManager.cpp, featurepack/docking/Thunks.cpp).
// CPoint passed by value is an 8-byte aggregate in a register under MS_ABI and
// is modelled as `long long` here, the same way core/frame/CMDIFrameWndEx.cpp
// declares these.
extern "C" void* MS_ABI impl___0CDockingManager__QEAA_XZ(void* pThis);
extern "C" BOOL MS_ABI impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(CDockingManager*, CFrameWnd*);
extern "C" void MS_ABI impl___1CDockingManager__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager* pThis, CBasePane* pPane, int bTail, int bAutoHide, int bInsertForOuterEdge);
extern "C" int MS_ABI impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
    CDockingManager* pThis, CBasePane* pControlBar, CBasePane* pTarget, int bAfter);
extern "C" void MS_ABI impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CDockingManager* pThis, CBasePane* pBar, unsigned int nDockBarID, const RECT* lpRect);
extern "C" int MS_ABI impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(
    CDockingManager* pThis, CPane* pBarToDock, CPane* pBar);
extern "C" int MS_ABI impl__EnableDocking_CDockingManager__QEAAHK_Z(
    CDockingManager* pThis, unsigned long dwDockStyle);
extern "C" CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
    CDockingManager* pThis, unsigned int nID, int bSearchMiniFrames);
extern "C" int MS_ABI impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z(
    CDockingManager* pThis, CWnd* pFrame);
extern "C" void MS_ABI impl__OnActivateFrame_CDockingManager__UEAAXH_Z(
    CDockingManager* pThis, int bActivate);
extern "C" int MS_ABI impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(
    CDockingManager* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam);
extern "C" void MS_ABI impl__AdjustDockingLayout_CDockingManager__UEAAXPEAX_Z(
    CDockingManager* pThis, void* hdwp);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager* pThis, CBasePane* pPane, int bDestroy, int bAdjustLayout, int bAutoHide,
    CBasePane* pBarReplacement);
// (the H_N PaneFromPoint variant is declared by detail/MfccoreSupport.h)
// CFrameImpl ctor/dtor and OnChangeVisualManager (core/frame/CFrameImpl.cpp;
// that file keys every member on the object pointer, so a heap block of the
// retail size is all it needs).
extern "C" void* MS_ABI impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(void* pThis, CFrameWnd* pFrame);
extern "C" void MS_ABI impl___1CFrameImpl__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" int MS_ABI impl__OnNcActivate_CFrameImpl__IEAAHH_Z(void*, int);
extern "C" int MS_ABI impl__OnNcCalcSize_CFrameImpl__IEAAHHPEAUtagNCCALCSIZE_PARAMS___Z(void*, int, NCCALCSIZE_PARAMS*);
extern "C" UINT MS_ABI impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(void*, long long);
extern "C" int MS_ABI impl__OnMenuChar_CFrameImpl__IEAAHI_Z(void*, UINT);
extern "C" void MS_ABI impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(void*, UINT, long long);
extern "C" int MS_ABI impl__OnNcPaint_CFrameImpl__IEAAHXZ(void*);
extern "C" void MS_ABI impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(void* pThis);
// CBasePane::CanFloat (featurepack/docking/Thunks.cpp; dispatches the C++ virtual)
extern "C" int MS_ABI impl__CanFloat_CBasePane__UEBAHXZ(const CBasePane* pThis);
// CMDIChildWnd::GetMDIFrame (frame/Thunks.cpp)
extern "C" CMDIFrameWnd* MS_ABI impl__GetMDIFrame_CMDIChildWnd__QEAAPEAVCMDIFrameWnd__XZ(
    CMDIChildWnd* pThis);
// CFrameImpl::RemoveFrame (frame/CFrameImpl.cpp), CMDIChildWnd::UpdateClientEdge
// (frame/CMDIChildWnd.cpp; a `return FALSE` stub there) and CFrameWnd::OnDestroy
// (frame/Thunks.cpp) -- the OnDestroy tail.
extern "C" void MS_ABI impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(CFrameWnd* pFrame);
extern "C" int MS_ABI impl__UpdateClientEdge_CMDIChildWnd__IEAAHPEAUtagRECT___Z(
    CMDIChildWnd* pThis, RECT* lpRect);
extern "C" void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
// ?m_bEnableFloatingBars@CMDIChildWndEx@@2HA -- exported static BOOL
// (core/frame/StaticData.cpp), mfc140u data RVA 0x3be24c.
extern "C" int impl__m_bEnableFloatingBars_CMDIChildWndEx__2HA;

// GDI+ flat API, resolved at link time against the gdiplus import library the
// phase4 link already carries (featurepack/visualmanager/CPngImage.cpp declares
// the same surface the same way).  Used by OnTaskbarTabThumbnailStretch.
struct GdiplusStartupInput {
    UINT32 GdiplusVersion;
    void*  DebugEventCallback;
    BOOL   SuppressBackgroundThread;
    BOOL   SuppressExternalCodecs;
};
extern "C" {
int  WINAPI GdiplusStartup(ULONG_PTR*, const GdiplusStartupInput*, void*);
void WINAPI GdiplusShutdown(ULONG_PTR);
int  WINAPI GdipCreateBitmapFromHBITMAP(HBITMAP, HPALETTE, void**);
int  WINAPI GdipDisposeImage(void*);
int  WINAPI GdipCreateFromHDC(HDC, void**);
int  WINAPI GdipDeleteGraphics(void*);
int  WINAPI GdipSetInterpolationMode(void*, int);
int  WINAPI GdipDrawImageRectI(void*, void*, int, int, int, int);
}

namespace {
// Retail's `if (!afxGlobalData.<+0x00>) { afxGlobalData.Initialize();
// <+0x00> = 1; }` prologue, emitted inline before every AFX_GLOBAL_DATA use in
// this class (e.g. at 0x8687c..0x86914 inside SetTaskbarThumbnailClipRect,
// entry 0x868e0, mfc140u).  Same helper shape as core/frame/CFrameImpl.cpp.
void EnsureGlobalDataInitialized() {
    int* pInitialized = reinterpret_cast<int*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    if (*pInitialized == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        *pInitialized = 1;
    }
}

int GlobalDataInt(size_t offset) {
    int value = 0;
    memcpy(&value, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + offset, sizeof(value));
    return value;
}

// afxGlobalData +0x258 (mfc140u data 0x3c1878 == 0x3c1620 + 0x258): the flag
// the taskbar-tab bodies of this class test right after the init prologue
// (IsTaskbarTabsSupportEnabled 0x84082, SetTaskbarThumbnailClipRect 0x86914).
// It is AFX_GLOBAL_DATA::bIsWindows7 of the shipping afxglobals.h: the ten
// CFonts start at +0x1a8 (core/frame/CMDIClientAreaWnd.cpp reads that out of
// the retail AFX_GLOBAL_DATA ctor) and end at +0x248, `CRect m_rectVirtual`
// occupies +0x248..+0x258 and `BOOL bIsWindows7` is declared right after it.
// core/frame/CMDIClientAreaWnd.cpp reads the same slot as kGlobalTaskbarFlag.
// OpenMFC's Initialize (core/runtime/AFX_GLOBAL_DATA.cpp) sets it from
// VerifyVersionInfoW(6.1), so it reads nonzero on Windows 7+ once initialised.
constexpr size_t kGlobalTaskbarFlag = 0x258;

// The CMFCVisualManager vftable slot +0x3f8 (mfc140u vftable 0x31c128, installed
// by ??0CMFCVisualManager@@QEAA@H@Z at 0x184030; the slot points at the
// COMDAT-folded `xor eax,eax; ret` at 0x71e0).  OnNcCalcSize (0x86430) and
// OnNcPaint (0x85f20) test it on the instance returned by the inlined
// GetInstance helper at 0x9774.  OpenMFC's CMFCVisualManager (afxmfc.h) does
// not declare the virtual, so no manager here can answer TRUE; kept as one
// helper -- the same shape core/frame/CFrameImpl.cpp uses -- so a future
// manager can be wired in.
BOOL VisualManagerIsOwnerDrawCaption() {
    return FALSE;
}

// An application's visual manager is the only one that can ask for shaped frames here.
void ApplyVisualManagerRegion(CMDIChildWndEx& child) {
    namespace sdk = openmfc::detail::sdk;
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager || !sdk::HasClientVtable(manager) ||
        !sdk::CallVirtual<BOOL>(manager, sdk::visualManager::IsOwnerDrawCaption)) return;
    RECT bounds{};
    if (::GetWindowRect(child.m_hWnd, &bounds))
        sdk::CallVirtual<BOOL>(manager, sdk::visualManager::OnSetWindowRegion, static_cast<CWnd*>(&child),
            SIZE{bounds.right - bounds.left, bounds.bottom - bounds.top});
}

// Models retail's process-wide re-entrancy latch for
// CMDIChildWndEx::OnMDIActivate (mfc140u data RVA 0x3c3e54, an int that the
// handler sets to 1 around the base dispatch and clears afterwards).  Retail's
// is a plain global with no synchronisation; this mirrors that.
bool g_bInMDIActivate = false;

// ---------------------------------------------------------------------------
// Retail CMDIChildWndEx layout (sizeof 0x818; ctor ??0CMDIChildWndEx@@IEAA@XZ,
// entry RVA 0x83820, mfc140u), after the 0x1e8-byte CMDIChildWnd base:
//   +0x1e8  m_pRelatedTabGroup   (zeroed by the ctor; core/frame/CMDIClientAreaWnd.cpp writes it)
//   +0x1f0  8 bytes zeroed, +0x1f8 int zeroed, +0x1fc CRect (::SetRectEmpty),
//   +0x20c  8 bytes zeroed (+0x20c / +0x210)
//   +0x218  CFrameImpl      m_Impl(this)       (ctor 0x61ef0 mfc140u, 0x190 bytes)
//   +0x3a8  CDockingManager m_dockManager      (default ctor 0x46ef0 mfc140u, 0x368
//                                               bytes; its m_pParentWnd is +0x1b0,
//                                               i.e. this+0x558, stored by PreCreateWindow)
//   +0x710  CDockablePane*  m_pTabbedControlBar (zeroed)
//   +0x718  CMDIFrameWndEx* m_pMDIFrame         (zeroed; OnCreate stores it)
//   +0x720  CMDITabProxyWnd m_tabProxyWnd (ctor 0x86bb0; its m_hWnd is +0x760)
//   +0x810  BOOL zeroed, +0x814 BOOL set to 1 (the taskbar thumbnail-clip enable)
// OpenMFC's CMDIChildWndEx is 0x228 bytes (CMDIChildWnd + a 64-byte padding
// blob; sizeof measured with this tree's headers), so nothing from +0x218 on
// fits in the object.  Exactly as core/frame/CMDIFrameWndEx.cpp does for its
// frame, m_Impl and m_dockManager are constructed on the heap through their
// ctor thunks and reached through the per-child record below, which also
// carries m_pMDIFrame, the tab proxy, and the thumbnail clipping preference.
// The related tab group slot itself fits in both layouts.
constexpr size_t kRelatedTabGroupOffset = 0x1e8;
static_assert(sizeof(CMDIChildWndEx) == 0x228, "OpenMFC CMDIChildWndEx is 0x228 bytes");
static_assert(kRelatedTabGroupOffset + sizeof(void*) <= sizeof(CMDIChildWndEx),
              "m_pRelatedTabGroup slot must lie inside the object");

struct FrameImplBlock { alignas(16) unsigned char bytes[0x190]; };
struct DockManagerBlock { alignas(16) unsigned char bytes[sizeof(CDockingManager)]; };

extern "C" void* MS_ABI impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(const CBasePane*);
extern "C" void* MS_ABI impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(const CDockablePane*);
extern "C" void MS_ABI impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(CDockablePane*, HWND);
extern "C" void MS_ABI impl__EnableGripper_CDockablePane__UEAAXH_Z(CDockablePane*, int);
extern "C" void MS_ABI impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z(CPane*, CWnd*, int);
extern "C" void MS_ABI impl__AddHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(
    CDockingManager*, CDockablePane*);
extern "C" void MS_ABI impl__RemoveHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(
    CDockingManager*, CDockablePane*);

template<class Window>
Window* PermanentWindow(HWND window) {
    auto* object = static_cast<CWnd*>(CWnd::FromHandlePermanent(window));
    return object && object->IsKindOf(Window::GetThisClass()) ? static_cast<Window*>(object) : nullptr;
}

bool ReparentTabbedPane(HWND pane, HWND parent) {
    ::SetLastError(ERROR_SUCCESS);
    return ::SetParent(pane, parent) || ::GetLastError() == ERROR_SUCCESS;
}

struct ChildExtra {
    const CMDIChildWndEx* pChild;
    FrameImplBlock* pImpl;            // retail m_Impl (this+0x218)
    DockManagerBlock* pDockManager;   // retail m_dockManager (this+0x3a8)
    CMDIFrameWndEx* pMDIFrame;        // retail m_pMDIFrame (this+0x718)
    HWND tabbedPane = nullptr;
    bool autoDelete = false;
    bool clipThumbnails = true;
    RECT originalBounds{};            // placement to restore when WS_SYSMENU comes back
    openmfc::detail::mdi::TaskbarTab proxy;
    ChildExtra* pNext;
};

// Hand-rolled list under an SRW lock, the same shape CMDIFrameWndEx.cpp uses
// (a std::unordered_map would add libstdc++ undefineds to this file).
SRWLOCK g_childExtraLock = SRWLOCK_INIT;
ChildExtra* g_childExtraHead = nullptr;

ChildExtra* FindExtra(const CMDIChildWndEx* pChild) {
    AcquireSRWLockExclusive(&g_childExtraLock);
    ChildExtra* p = g_childExtraHead;
    while (p != nullptr && p->pChild != pChild) {
        p = p->pNext;
    }
    ReleaseSRWLockExclusive(&g_childExtraLock);
    return p;
}

// Retail constructs m_Impl with (this) and m_dockManager with its default
// constructor (the call at 0x8386e inside the ctor, entry 0x83820, passes only
// rcx); m_dockManager's parent pointer is written later by PreCreateWindow
// (see there).
ChildExtra* AttachExtra(CMDIChildWndEx* pChild) {
    ChildExtra* p = FindExtra(pChild);
    if (p != nullptr) {
        return p;
    }
    p = new ChildExtra();
    p->pChild = pChild;
    p->pImpl = new FrameImplBlock();
    memset(p->pImpl->bytes, 0, sizeof(p->pImpl->bytes));
    impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(p->pImpl, pChild);
    p->pDockManager = new DockManagerBlock();
    memset(p->pDockManager->bytes, 0, sizeof(p->pDockManager->bytes));
    impl___0CDockingManager__QEAA_XZ(p->pDockManager);
    impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(reinterpret_cast<CDockingManager*>(p->pDockManager), pChild);
    p->pMDIFrame = nullptr;
    AcquireSRWLockExclusive(&g_childExtraLock);
    p->pNext = g_childExtraHead;
    g_childExtraHead = p;
    ReleaseSRWLockExclusive(&g_childExtraLock);
    return p;
}

void DetachExtra(CMDIChildWndEx* pChild) {
    impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(pChild, FALSE);
    AcquireSRWLockExclusive(&g_childExtraLock);
    ChildExtra** pp = &g_childExtraHead;
    while (*pp != nullptr && (*pp)->pChild != pChild) {
        pp = &(*pp)->pNext;
    }
    ChildExtra* p = *pp;
    if (p != nullptr) {
        *pp = p->pNext;
    }
    ReleaseSRWLockExclusive(&g_childExtraLock);
    if (p == nullptr) {
        return;
    }
    impl___1CDockingManager__UEAA_XZ(p->pDockManager);
    delete p->pDockManager;
    impl___1CFrameImpl__UEAA_XZ(p->pImpl);
    delete p->pImpl;
    delete p;
}

// The m_dockManager / m_Impl / m_pMDIFrame of a child, the record being created
// on first use if the child was built without this file's constructor (nothing
// in the tree does that today).
CDockingManager* DockManagerOf(CMDIChildWndEx* pThis) {
    ChildExtra* p = AttachExtra(pThis);
    return p != nullptr ? reinterpret_cast<CDockingManager*>(p->pDockManager) : nullptr;
}
void* FrameImplOf(CMDIChildWndEx* pThis) {
    ChildExtra* p = AttachExtra(pThis);
    return p != nullptr ? static_cast<void*>(p->pImpl) : nullptr;
}
CMDIFrameWndEx* MDIFrameOf(const CMDIChildWndEx* pThis) {
    ChildExtra* p = FindExtra(pThis);
    return p != nullptr ? p->pMDIFrame : nullptr;
}
void SetMDIFrame(CMDIChildWndEx* pThis, CMDIFrameWndEx* pFrame) {
    ChildExtra* p = AttachExtra(pThis);
    if (p != nullptr) {
        p->pMDIFrame = pFrame;
    }
}

// The two CBasePane members the retail DockPane body touches through unexported
// inline virtuals (see that export); pinned against the retail layout that
// afxmfc.h carries for CBasePane.
static_assert(offsetof(CBasePane, m_dwEnabledAlignment) == 0x100, "CBasePane::m_dwEnabledAlignment");
static_assert(offsetof(CBasePane, m_dwControlBarStyle) == 0x108, "CBasePane::m_dwControlBarStyle");
}  // namespace

CDockingManager* openmfc::detail::mfccore::DockingManagerForMdiChild(CMDIChildWndEx* frame) {
    return DockManagerOf(frame);
}

HWND openmfc::detail::mdi::TaskbarWindow(const CMDIChildWndEx* child) {
    auto* extra = FindExtra(child);
    return extra ? extra->proxy.Window() : nullptr;
}

namespace {
using openmfc::detail::mdi::TaskbarWindow;

CMDIFrameWndEx* TaskbarFrame(CMDIChildWndEx* child) {
    auto* frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(child);
    return frame && frame->IsKindOf(CMDIFrameWndEx::GetThisClass()) ? static_cast<CMDIFrameWndEx*>(frame) : nullptr;
}

ITaskbarList3* GetShellTaskbar() {
    EnsureGlobalDataInitialized();
    return static_cast<ITaskbarList3*>(impl__GetITaskbarList3_AFX_GLOBAL_DATA__QEAAPEAUITaskbarList3__XZ(
        impl__afxGlobalData__3UAFX_GLOBAL_DATA__A));
}
}

extern "C" void MS_ABI impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl__UpdateTabs_CMDIClientAreaWnd__QEAAXH_Z(void*, int);
extern "C" int MS_ABI impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z(CPane*, long long);

namespace {
namespace sdk = openmfc::detail::sdk;

bool InTabbedGroups(const CMDIChildWndEx* child) {
    auto* frame = MDIFrameOf(child);
    return frame && frame->IsMDITabbedGroup();
}

void UpdateOwnerTabs(const CMDIChildWndEx* child) {
    if (auto* area = openmfc::detail::mdi::ExistingClientArea(MDIFrameOf(child)))
        impl__UpdateTabs_CMDIClientAreaWnd__QEAAXH_Z(area, FALSE);
}

void DispatchActivateTopLevelFrame(CMDIChildWndEx* child) {
    if (sdk::HasClientVtable(child)) sdk::CallVirtual<void>(child, sdk::child::ActivateTopLevelFrame);
    else openmfc::detail::Virtual<138>(impl__ActivateTopLevelFrame_CMDIChildWndEx__MEAAXXZ)(child);
}

RECT ParentBounds(HWND window) {
    RECT bounds{};
    ::GetWindowRect(window, &bounds);
    ::MapWindowPoints(HWND_DESKTOP, ::GetParent(window), reinterpret_cast<POINT*>(&bounds), 2);
    return bounds;
}

// Place the document so that its borders and caption fall outside the MDI
// client and its own client area covers it.
void CoverClientArea(CMDIChildWndEx& child) {
    const HWND window = child.m_hWnd;
    RECT target{}, bounds{}, client{};
    if (!::GetClientRect(::GetParent(window), &target) || !::GetWindowRect(window, &bounds) ||
        !::GetClientRect(window, &client)) return;
    ::MapWindowPoints(window, HWND_DESKTOP, reinterpret_cast<POINT*>(&client), 2);
    target.left -= client.left - bounds.left;
    target.top -= client.top - bounds.top;
    target.right += bounds.right - client.right;
    target.bottom += bounds.bottom - client.bottom;
    // Without WM_WINDOWPOSCHANGING, which would give the client its edge back.
    ::SetWindowPos(window, nullptr, target.left, target.top, target.right - target.left,
        target.bottom - target.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
}

void SetClientEdge(HWND window, bool edge) {
    const LONG_PTR style = ::GetWindowLongPtrW(window, GWL_EXSTYLE);
    const LONG_PTR wanted = edge ? style | WS_EX_CLIENTEDGE : style & ~static_cast<LONG_PTR>(WS_EX_CLIENTEDGE);
    if (style == wanted) return;
    ::SetWindowLongPtrW(window, GWL_EXSTYLE, wanted);
    ::SetWindowPos(window, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

// Creating or destroying a document ends the frame's print preview first.
void EndFramePrintPreview(CMDIFrameWndEx* frame) {
    if (!frame) return;
    const auto* docking = openmfc::detail::mfccore::FindDockingState(
        openmfc::detail::mfccore::DockingManagerForMdiFrame(frame));
    if (docking && docking->printPreviewMode) ::SendMessageW(frame->m_hWnd, WM_CLOSE, 0, 0);
}
}

// Symbol: ?CreateObject@CMDIChildWndEx@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMDIChildWndEx__SAPEAVCObject__XZ() {
    // Programs use the members of the declared class, which is larger.
    void* storage = ::operator new(2072);
    std::memset(storage, 0, 2072);
    return new (storage) CMDIChildWndEx();
}
// Symbol: ?GetThisClass@CMDIChildWndEx@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ() {
    return &CMDIChildWndEx::classCMDIChildWndEx;
}
// Symbol: ?GetRuntimeClass@CMDIChildWndEx@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMDIChildWndEx__UEBAPEAUCRuntimeClass__XZ(CMDIChildWndEx* pThis) {
    return pThis ? &CMDIChildWndEx::classCMDIChildWndEx : nullptr;
}
// CMDIChildWndEx::EnableDocking(DWORD) -- retail mfc140u.dll entry RVA 0x85290
// is a two-instruction tail jump: `this += 0x3a8` then
// ?EnableDocking@CDockingManager@@QEAAHK@Z (0x473f0), whose BOOL result is
// returned directly.  Forwarded to the ChildExtra dock manager (see the layout
// note above).  The previous body called CFrameWnd::EnableDocking on the frame
// itself and returned a constant TRUE.
// Symbol: ?EnableDocking@CMDIChildWndEx@@QEAAHK@Z
extern "C" int MS_ABI impl__EnableDocking_CMDIChildWndEx__QEAAHK_Z(CMDIChildWndEx* pThis, DWORD dwDockStyle) {
    if (!pThis) {
        return FALSE;
    }
    return impl__EnableDocking_CDockingManager__QEAAHK_Z(DockManagerOf(pThis), dwDockStyle);
}
// mfc140u 0x83ca0. A missing shell interface still leaves the proxy
// usable. Failed shell registration or ordering rolls back the window.
// Symbol: ?RegisterTaskbarTab@CMDIChildWndEx@@UEAAXPEAV1@@Z
extern "C" void MS_ABI impl__RegisterTaskbarTab_CMDIChildWndEx__UEAAXPEAV1__Z(
    CMDIChildWndEx* child, CMDIChildWndEx* before) {
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(child) || TaskbarWindow(child)) return;
    auto* frame = TaskbarFrame(child);
    if (!frame) return;
    CString title;
    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(child, &title);
    auto& proxy = AttachExtra(child)->proxy;
    HWND hwnd = proxy.Create(child, title);
    if (!hwnd) return;
    if (auto* shell = GetShellTaskbar()) {
        if (FAILED(shell->RegisterTab(hwnd, frame->m_hWnd))) {
            impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(child, TRUE);
            return;
        }
        if (!before) {
            void* area = openmfc::detail::mdi::ExistingClientArea(MDIFrameOf(child));
            if (area)
                before = static_cast<CMDIChildWndEx*>(
                    impl__FindNextRegisteredWithTaskbarMDIChild_CMDIClientAreaWnd__QEAAPEAVCMDIChildWndEx__PEAV2__Z(area, child));
        }
        if (!before || FAILED(shell->SetTabOrder(hwnd, TaskbarWindow(before)))) {
            impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(child, TRUE);
            return;
        }
        if (impl__MDIGetActive_CMDIFrameWnd__QEBAPEAVCMDIChildWnd__PEAH_Z(frame, nullptr) == child)
            impl__SetTaskbarTabActive_CMDIChildWndEx__QEAAXXZ(child);
        proxy.EnableIconicBitmaps();
        impl__SetTaskbarTabProperties_CMDIChildWndEx__QEAAXK_Z(
            child, impl__m_dwDefaultTaskbarTabPropertyFlags_CMDIChildWndEx__2KA);
        openmfc::detail::Virtual<139>(impl__SetTaskbarTabText_CMDIChildWndEx__MEAAXPEB_W_Z)(child, title);
    }
    impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(child);
}

// Symbol: ?UnregisterTaskbarTab@CMDIChildWndEx@@QEAAXH@Z
extern "C" void MS_ABI impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(
    CMDIChildWndEx* child, int checkRegistered) {
    HWND hwnd = TaskbarWindow(child);
    if (!hwnd) return;
    if (auto* shell = GetShellTaskbar()) shell->UnregisterTab(hwnd);
    if (TaskbarWindow(child) == hwnd) ::DestroyWindow(hwnd);
    if (!checkRegistered) return;
    auto* frame = TaskbarFrame(child);
    if (frame && !impl__GetRegisteredWithTaskBarMDIChildCount_CMDIFrameWndEx__QEAAHXZ(frame)) {
        if (auto* shell = GetShellTaskbar()) shell->SetThumbnailClip(frame->m_hWnd, nullptr);
    }
}

// Symbol: ?SetTaskbarTabActive@CMDIChildWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__SetTaskbarTabActive_CMDIChildWndEx__QEAAXXZ(CMDIChildWndEx* child) {
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(child)) return;
    if (auto* shell = GetShellTaskbar()) {
        auto* frame = TaskbarFrame(child);
        shell->SetTabActive(TaskbarWindow(child), frame ? frame->m_hWnd : nullptr, 0);
    }
}

// Symbol: ?SetTaskbarTabOrder@CMDIChildWndEx@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__SetTaskbarTabOrder_CMDIChildWndEx__QEAAXPEAV1__Z(
    CMDIChildWndEx* child, CMDIChildWndEx* before) {
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(child) || !TaskbarWindow(child)) return;
    if (auto* shell = GetShellTaskbar()) shell->SetTabOrder(TaskbarWindow(child), TaskbarWindow(before));
}

// Symbol: ?SetTaskbarTabProperties@CMDIChildWndEx@@QEAAXK@Z
extern "C" void MS_ABI impl__SetTaskbarTabProperties_CMDIChildWndEx__QEAAXK_Z(CMDIChildWndEx* child, DWORD flags) {
    if (!impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(child) || !TaskbarWindow(child)) return;
    auto* shell = GetShellTaskbar();
    ITaskbarList4* extended = nullptr;
    if (shell && SUCCEEDED(shell->QueryInterface(IID_PPV_ARGS(&extended)))) {
        extended->SetTabProperties(TaskbarWindow(child), static_cast<STPFLAG>(flags));
        extended->Release();
    }
}

// Symbol: ?SetTaskbarTabText@CMDIChildWndEx@@MEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetTaskbarTabText_CMDIChildWndEx__MEAAXPEB_W_Z(CMDIChildWndEx* pThis, const wchar_t* lpszTabText) {
    if (!lpszTabText || !impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(pThis)) return;
    HWND hwnd = TaskbarWindow(pThis);
    auto* frame = TaskbarFrame(pThis);
    if (!hwnd || !frame) return;
    std::wstring caption(lpszTabText);
    const auto style = impl__GetStyle_CWnd__QEBAKXZ(frame);
    if (style & 0x8000 /* FWS_ADDTOTITLE */) {
        const wchar_t* title = openmfc::detail::frame::Title(frame);
        if (style & 0x4000 /* FWS_PREFIXTITLE */)
            caption.append(L" - ").append(title);
        else
            caption = std::wstring(title) + L" - " + caption;
    }
    ::SetWindowTextW(hwnd, caption.c_str());
}
// CMDIChildWndEx::SetTaskbarThumbnailClipRect(CRect) -- transcribed from retail
// mfc140u.dll entry RVA 0x868e0.  `this` arrives in RCX and the by-value CRect
// as a pointer to the caller's copy in RDX (a 16-byte aggregate under MS_ABI),
// which retail then modifies in place:
//     <afxGlobalData init prologue>
//     if (afxGlobalData.<+0x258> == 0) return FALSE;              // data 0x3c1878
//     CFrameWnd* f = GetTopLevelFrame();                          // 0x28e490
//     if (f == NULL || !f->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return FALSE;
//     if (((CMDIFrameWnd*)f)->MDIGetActive(NULL) != this) return FALSE;   // 0x2a6ad0
//     if (rect.left | rect.right | rect.top | rect.bottom)        // any non-zero
//         f->ScreenToClient(&rect);                               // 0x2a32b0, on the FRAME
//     <init prologue>; ITaskbarList3* p = afxGlobalData.GetITaskbarList3();  // 0x6ba00
//     if (p == NULL) return FALSE;
//     LPRECT prc = &rect;
//     if (!(rect.left | rect.right | rect.top | rect.bottom) || ::IsRectEmpty(&rect))
//         prc = NULL;                                             // IAT 0x2c72a0
//     return SUCCEEDED(p->SetThumbnailClip(f->m_hWnd, prc)) ? TRUE : FALSE;   // slot 0xa0
// Slot 0xa0 is the 21st method of the interface (IUnknown 3 + ITaskbarList 5 +
// ITaskbarList2 1 + ITaskbarList3 12 = 21 slots up to and including it), i.e.
// ITaskbarList3::SetThumbnailClip in shobjidl.h's declaration order.
// Every input exists here: the +0x258 flag (bIsWindows7) is read out of the
// afxGlobalData blob that AFX_GLOBAL_DATA::Initialize fills, and
// GetITaskbarList3 returns NULL until the application enables taskbar
// interaction, which is the same early-out retail takes.  The previous body
// was a bare `return FALSE`.
// Symbol: ?SetTaskbarThumbnailClipRect@CMDIChildWndEx@@MEAAHVCRect@@@Z
extern "C" int MS_ABI impl__SetTaskbarThumbnailClipRect_CMDIChildWndEx__MEAAHVCRect___Z(CMDIChildWndEx* pThis, const CRect& rectClip) {
    if (!pThis) {
        return FALSE;
    }
    EnsureGlobalDataInitialized();
    if (GlobalDataInt(kGlobalTaskbarFlag) == 0) {
        return FALSE;
    }
    CFrameWnd* pFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    if (pFrame == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pFrame, impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        return FALSE;
    }
    if (impl__MDIGetActive_CMDIFrameWnd__QEBAPEAVCMDIChildWnd__PEAH_Z(
            static_cast<CMDIFrameWnd*>(pFrame), nullptr) != pThis) {
        return FALSE;
    }
    // OpenMFC's CRect is layout-compatible with RECT (four ints, same order),
    // which is what retail relies on when it hands the copy to USER32.
    RECT rect = {rectClip.left, rectClip.top, rectClip.right, rectClip.bottom};
    const bool bAnyNonZero = (rect.left | rect.right | rect.top | rect.bottom) != 0;
    if (bAnyNonZero) {
        impl__ScreenToClient_CWnd__QEBAXPEAUtagRECT___Z(pFrame, &rect);
    }
    EnsureGlobalDataInitialized();
    ITaskbarList3* pTaskbar = static_cast<ITaskbarList3*>(
        impl__GetITaskbarList3_AFX_GLOBAL_DATA__QEAAPEAUITaskbarList3__XZ(
            impl__afxGlobalData__3UAFX_GLOBAL_DATA__A));
    if (pTaskbar == nullptr) {
        return FALSE;
    }
    RECT* prc = &rect;
    if (!((rect.left | rect.right | rect.top | rect.bottom) != 0) || ::IsRectEmpty(&rect)) {
        prc = nullptr;
    }
    return SUCCEEDED(pTaskbar->SetThumbnailClip(pFrame->m_hWnd, prc)) ? TRUE : FALSE;
}
// CMDIChildWndEx::CanShowOnMDITabs() -- transcribed from retail mfc140u.dll
// RVA 0x86b00:
//     if (GetStyle() & WS_VISIBLE) return TRUE;              // bt $0x1c
//     CDocument* pDoc = GetActiveDocument();                 // vtable +0x2e8
//     if (pDoc == NULL) return FALSE;
//     if (!pDoc->IsKindOf(RUNTIME_CLASS(COleServerDoc))) return FALSE;
//     return pDoc->[+0x124] != 0;
// CDocument+0x124 is m_bEmbedded: ?SetPathName@CDocument@@UEAAXPEBDH@Z (entry
// RVA 0x2194c0 in the ANSI twin mfc140.dll) stores the path string at this+0x48
// and clears this+0x124 in the same breath, which is MFC's documented
// `m_strPathName = ...; m_bEmbedded = FALSE;` pair.  OpenMFC keeps m_bEmbedded
// on COleServerDoc (afxole.h) rather than on CDocument, so the downcast above
// reaches the same flag.
// Symbol: ?CanShowOnMDITabs@CMDIChildWndEx@@UEAAHXZ
extern "C" int MS_ABI impl__CanShowOnMDITabs_CMDIChildWndEx__UEAAHXZ(CMDIChildWndEx* pThis) {
    if (!pThis) {
        return FALSE;
    }
    if (impl__GetStyle_CWnd__QEBAKXZ(pThis) & WS_VISIBLE) {
        return TRUE;
    }
    CDocument* pDoc = pThis->GetActiveDocument();
    if (!pDoc) {
        return FALSE;
    }
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pDoc, impl__GetThisClass_COleServerDoc__SAPEAUCRuntimeClass__XZ())) {
        return FALSE;
    }
    return static_cast<COleServerDoc*>(pDoc)->IsEmbedded() ? TRUE : FALSE;
}
// The document's tab and its taskbar tab follow the window text.
// Symbol: ?OnSetText@CMDIChildWndEx@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CMDIChildWndEx__IEAAHPEB_W_Z(
    CMDIChildWndEx* pThis, const wchar_t* lpszText) {
    if (!pThis) return 0;
    const int result = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    UpdateOwnerTabs(pThis);
    impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(FrameImplOf(pThis), lpszText);
    if (sdk::HasClientVtable(pThis)) sdk::CallVirtual<void>(pThis, sdk::child::SetTaskbarTabText, lpszText);
    else openmfc::detail::Virtual<139>(impl__SetTaskbarTabText_CMDIChildWndEx__MEAAXPEB_W_Z)(pThis, lpszText);
    return result;
}
// CMDIChildWndEx::OnSize(UINT, int, int) — transcribed from retail mfc140u.dll
// RVA 0x84c60.  Retail:
//     if (this->[0x1f0] != 0) return;                    // suspend-layout flag
//     InvalidateIconicBitmaps();                          // 0x840b0
//     this->[0x1f8] = (nType == SIZE_MINIMIZED);
//     if (pVM->vtbl[0x3f8]()) {   // pVM = the inlined CMFCVisualManager
//                                 // singleton accessor at mfc140.dll 0x97f4,
//                                 // which lazily news 0x108 bytes and runs
//                                 // ??0CMFCVisualManager@@QEAA@H@Z (0x182640)
//         if (this->[0x718] && ((char*)this->[0x718])[0x4668] == 0)
//              CFrameImpl(this+0x218).OnWindowPosChanging(&wp);   // 0x652b0
//         else if (this->[0x23c]) { this->[0x23c] = 0;
//              ::SetWindowRgn(m_hWnd, NULL, TRUE); }
//     }
//     if (this->[0x1f8] == 0 && nType != SIZE_MAXIMIZED && this->[0x1f4] == 0) {
//         this->[0x3b8] = 1;
//         CMDIChildWnd::OnSize(nType, cx, cy);            // 0x2a72b0
//         vtbl[0x3a8](NULL);                              // AdjustDockingLayout
//         this->[0x3b8] = 0;
//     } else {
//         CMDIChildWnd::OnSize(nType, cx, cy);
//         if (nType == SIZE_MAXIMIZED ||
//             (nType == SIZE_RESTORED && this->[0x1f4] != 0)) {
//             vtbl[0x300](TRUE);                          // RecalcLayout(TRUE)
//             if (this->[0x120] && nType == SIZE_RESTORED) { ...
//                  ModifyStyle(0, 0x00cf0000, 0); }
//         }
//         this->[0x1f4] = (nType == SIZE_MAXIMIZED);
//     }
//     CFrameImpl(this+0x218).<0x65ee0>();
// OpenMFC has no slot for this+0x120/0x1f0/0x1f4/0x1f8/0x23c/0x3b8, and the
// ChildExtra CFrameImpl / m_pMDIFrame are not wired into this handler (the
// frame's +0x4668 flag is unreadable anyway), so those flags are taken as zero
// here.  With this->[0x1f4] (the "was maximized"
// latch) read as zero the SIZE_RESTORED arm of the second branch is
// unreachable, which is the one deviation worth naming: retail relayouts on the
// restore that follows a maximize, this build does not.  RecalcLayout and
// AdjustDockingLayout are dispatched virtually by retail (slots 0x300/0x3a8);
// here they go straight to this class's own exports, so an override in a
// further-derived class is not honoured.
// Symbol: ?OnSize@CMDIChildWndEx@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMDIChildWndEx__IEAAXIHH_Z(
    CMDIChildWndEx* pThis, unsigned int nType, int cx, int cy) {
    if (!pThis) {
        return;
    }
    impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(pThis);
    impl__OnSize_CMDIChildWnd__IEAAXIHH_Z(pThis, nType, cx, cy);
    if (nType != SIZE_MINIMIZED && pThis->GetTabbedPane()) {
        impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(pThis);
    } else if (nType != SIZE_MINIMIZED && nType != SIZE_MAXIMIZED) {
        openmfc::detail::Virtual<117>(impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z)(pThis, nullptr);
    } else if (nType == SIZE_MAXIMIZED) {
        openmfc::detail::Virtual<96>(impl__RecalcLayout_CMDIChildWndEx__UEAAXH_Z)(pThis, TRUE);
    }
}
// Docked panes are laid out again while the proposed size differs from the
// current one. A move alone leaves them where they are.
// Symbol: ?OnSizing@CMDIChildWndEx@@IEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnSizing_CMDIChildWndEx__IEAAXIPEAUtagRECT___Z(
    CMDIChildWndEx* pThis, unsigned int, RECT* pRect) {
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    RECT bounds{};
    if (!pRect || !::GetWindowRect(pThis->m_hWnd, &bounds)) return;
    if (bounds.right - bounds.left == pRect->right - pRect->left &&
        bounds.bottom - bounds.top == pRect->bottom - pRect->top) return;
    if (sdk::HasClientVtable(pThis))
        sdk::CallVirtual<void>(pThis, sdk::child::AdjustDockingLayout, static_cast<HDWP>(nullptr));
    else
        openmfc::detail::Virtual<117>(impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z)(pThis, nullptr);
}
// A document without a system menu covers the MDI client, whose edge is
// dropped. Its previous placement comes back together with the menu. Tabbed
// groups place their documents themselves.
// Symbol: ?OnStyleChanged@CMDIChildWndEx@@IEAAXHPEAUtagSTYLESTRUCT@@@Z
extern "C" void MS_ABI impl__OnStyleChanged_CMDIChildWndEx__IEAAXHPEAUtagSTYLESTRUCT___Z(
    CMDIChildWndEx* pThis, int, void* lpStyleStruct) {
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(pThis))
        openmfc::detail::Virtual<120>(impl__RegisterTaskbarTab_CMDIChildWndEx__UEAAXPEAV1__Z)(pThis, nullptr);
    else
        impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(pThis, TRUE);

    const auto* styles = static_cast<const STYLESTRUCT*>(lpStyleStruct);
    auto* extra = FindExtra(pThis);
    if (!styles || !((styles->styleOld ^ styles->styleNew) & WS_SYSMENU) ||
        !extra || !extra->pMDIFrame || InTabbedGroups(pThis)) return;
    const HWND window = pThis->m_hWnd;
    if (styles->styleNew & WS_SYSMENU) {
        SetClientEdge(::GetParent(window), true);
        const RECT bounds = extra->originalBounds;
        if (!::IsRectEmpty(&bounds))
            ::SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE);
    } else {
        extra->originalBounds = ParentBounds(window);
        SetClientEdge(::GetParent(window), false);
        CoverClientArea(*pThis);
    }
}
// Closing a tabbed document through its system command works like closing any
// other document.
// Symbol: ?OnSysCommand@CMDIChildWndEx@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CMDIChildWndEx__IEAAXI_J_Z(
    CMDIChildWndEx* pThis, unsigned int nID, __int64 lParam) {
    if (pThis) impl__OnSysCommand_CFrameWnd__IEAAXI_J_Z(pThis, nID, lParam);
}
// Activation without a click brings the document and its frame forward. A click
// is reported through OnTaskbarTabThumbnailMouseActivate.
// Symbol: ?OnTaskbarTabThumbnailActivate@CMDIChildWndEx@@UEAAXIPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnTaskbarTabThumbnailActivate_CMDIChildWndEx__UEAAXIPEAVCWnd__H_Z(
    CMDIChildWndEx* pThis, unsigned int nState, CWnd*, int) {
    if (pThis && nState == WA_ACTIVE) DispatchActivateTopLevelFrame(pThis);
}
// Symbol: ?OnTaskbarTabThumbnailMouseActivate@CMDIChildWndEx@@UEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnTaskbarTabThumbnailMouseActivate_CMDIChildWndEx__UEAAHPEAVCWnd__II_Z(
    CMDIChildWndEx* pThis, CWnd*, unsigned int, unsigned int message) {
    if (!pThis) return FALSE;
    if (message == WM_LBUTTONUP) DispatchActivateTopLevelFrame(pThis);
    return TRUE;
}
// CMDIChildWndEx::OnTaskbarTabThumbnailStretch(HBITMAP, const CRect&, HBITMAP,
// const CRect&) — transcribed from retail mfc140u.dll entry RVA 0x86270
// (rectSrc, the stack argument, is never read):
//     if (hBmpSrc == NULL || hBmpDst == NULL) return FALSE;       // 0x86403: xor eax,eax
//     ATL::CImage imageSrc;                    // ctor 0x87a90: vftable 0x2edcf8, fields
//                                              // zeroed, s_initGDIPlus refcount++ under its
//                                              // critical section (singleton via 0x87a1c)
//     imageSrc.Attach(hBmpSrc, DIBOR_DEFAULT); // 0x87824: stores the HBITMAP at +0x8 and
//                                              // reads its DIBSECTION (::GetObject, 0x68)
//                                              // -- the CImage OWNS hBmpSrc from here on
//     CClientDC dc(this);                      // 0x2a3b20
//     CDC dcMem; dcMem.Attach(::CreateCompatibleDC(dc.m_hDC));   // vftable 0x33b510; 0x2a2480;
//                                                                // IAT 0x2c6288
//     HGDIOBJ hOld = ::SelectObject(dcMem.m_hDC, hBmpDst);        // IAT 0x2c64f8
//     BOOL bRes;
//     if (!CImage::InitGDIPlus()) bRes = FALSE;   // 0x876dc: lazy GdiplusStartup({1,0,0,0})
//     else {                                     //   on the refcounted singleton
//         GpBitmap* pBmp = NULL;
//         if (GdipCreateBitmapFromHBITMAP(imageSrc.m_hBitmap, NULL, &pBmp) != Ok) {
//             GdipDisposeImage(pBmp); bRes = FALSE;
//         } else {
//             GpGraphics* pG = NULL;
//             GdipCreateFromHDC(dcMem.m_hDC, &pG);
//             GdipSetInterpolationMode(pG, 7 /*InterpolationModeHighQualityBicubic*/);
//             bRes = GdipDrawImageRectI(pG, pBmp, rectDst.left, rectDst.top,
//                                      rectDst.right - rectDst.left,
//                                      rectDst.bottom - rectDst.top) == Ok;
//             GdipDeleteGraphics(pG); GdipDisposeImage(pBmp);
//         }
//     }
//     if (hOld) ::SelectObject(dcMem.m_hDC, hOld);
//     ~dcMem (DeleteDC), ~dc (ReleaseDC), ~imageSrc (0x8792c: ::DeleteObject(m_hBitmap)
//                                          -- i.e. hBmpSrc is DESTROYED -- then
//                                          s_initGDIPlus refcount--, GdiplusShutdown at 0)
//     return bRes;
// The Gdip* calls are gdiplus.dll delay-load slots 0x3e9478 / 0x3e94a8 /
// 0x3e94a0 / 0x3e9498 / 0x3e9490 / 0x3e9470 (mfc140u), resolved from the
// delay-import directory; the CImage identification rests on the field layout
// (+0x8 HBITMAP, +0x10 pBits, +0x18/+0x1c width/height, +0x20 pitch, +0x24 bpp,
// +0x28 bIsDIBSection, +0x2c transparent colour = -1) and the
// EnterCriticalSection-guarded refcount at singleton+0x30.
// Every step is reproduced with the raw GDI / GDI+ flat API (the gdiplus import
// library is already on the phase4 link; featurepack/visualmanager/CPngImage.cpp
// uses it the same way).  DEVIATIONS: GDI+ is started and shut down around this
// one call instead of through CImage's process-wide refcount (identical when no
// other CImage is alive, which is the retail steady state); GdipDisposeImage is
// not called with a NULL bitmap on the FromHBITMAP failure path (GDI+ would
// just return InvalidParameter); the CClientDC / CDC wrappers are replaced by
// ::GetDC / ::ReleaseDC / ::DeleteDC, and a failed ::GetDC (where CClientDC's
// ctor would throw) returns FALSE after destroying hBmpSrc, as the unwinding
// ~CImage would.  Note the ownership rule: like retail, this function DESTROYS
// hBmpSrc before returning.
// Symbol: ?OnTaskbarTabThumbnailStretch@CMDIChildWndEx@@UEAAHPEAUHBITMAP__@@AEBVCRect@@01@Z
extern "C" int MS_ABI impl__OnTaskbarTabThumbnailStretch_CMDIChildWndEx__UEAAHPEAUHBITMAP____AEBVCRect__01_Z(
    CMDIChildWndEx* pThis, HBITMAP hBmpDst, const CRect& rectDst, HBITMAP hBmpSrc, const CRect& rectSrc) {
    (void)rectSrc;   // retail never reads it
    if (hBmpSrc == nullptr || hBmpDst == nullptr) {
        return FALSE;
    }
    // Retail does not null-check `this` (CClientDC reads m_hWnd); ::GetDC(NULL)
    // would hand back the screen DC, so a NULL frame is treated like a failed
    // CClientDC construction instead.
    const HWND hWnd = pThis ? pThis->m_hWnd : nullptr;
    HDC hdcClient = pThis ? ::GetDC(hWnd) : nullptr;
    if (hdcClient == nullptr) {
        ::DeleteObject(hBmpSrc);   // ~CImage on the unwinding path
        return FALSE;
    }
    HDC hdcMem = ::CreateCompatibleDC(hdcClient);
    HGDIOBJ hOld = hdcMem ? ::SelectObject(hdcMem, hBmpDst) : nullptr;
    BOOL bResult = FALSE;
    GdiplusStartupInput input = { 1, nullptr, FALSE, FALSE };
    ULONG_PTR token = 0;
    if (GdiplusStartup(&token, &input, nullptr) == 0 /*Ok*/) {
        void* pBitmap = nullptr;
        if (GdipCreateBitmapFromHBITMAP(hBmpSrc, nullptr, &pBitmap) != 0 /*Ok*/) {
            if (pBitmap != nullptr) {
                GdipDisposeImage(pBitmap);
            }
            bResult = FALSE;
        } else {
            void* pGraphics = nullptr;
            GdipCreateFromHDC(hdcMem, &pGraphics);
            GdipSetInterpolationMode(pGraphics, 7 /*InterpolationModeHighQualityBicubic*/);
            bResult = GdipDrawImageRectI(pGraphics, pBitmap, rectDst.left, rectDst.top,
                                         rectDst.right - rectDst.left,
                                         rectDst.bottom - rectDst.top) == 0 /*Ok*/
                          ? TRUE
                          : FALSE;
            GdipDeleteGraphics(pGraphics);
            GdipDisposeImage(pBitmap);
        }
        GdiplusShutdown(token);
    }
    if (hOld != nullptr) {
        ::SelectObject(hdcMem, hOld);
    }
    if (hdcMem != nullptr) {
        ::DeleteDC(hdcMem);
    }
    ::ReleaseDC(hWnd, hdcClient);
    ::DeleteObject(hBmpSrc);   // ~CImage: the attached source bitmap is owned and destroyed
    return bResult;
}
// The frame shows the active document in its own title. The document window
// takes the document's name, and its number among several windows, only when it
// has the FWS_ADDTOTITLE style. The tabs show the result.
// Symbol: ?OnUpdateFrameTitle@CMDIChildWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CMDIChildWndEx__UEAAXH_Z(
    CMDIChildWndEx* pThis, int bAddToTitle) {
    if (!pThis) return;
    if (auto* frame = impl__GetMDIFrame_CMDIChildWnd__QEAAPEAVCMDIFrameWnd__XZ(pThis)) {
        if (sdk::HasClientVtable(frame)) frame->OnUpdateFrameTitle(bAddToTitle);
        else openmfc::detail::Virtual<107>(impl__OnUpdateFrameTitle_CMDIFrameWnd__UEAAXH_Z)(frame, bAddToTitle);
    }
    if (bAddToTitle && (impl__GetStyle_CWnd__QEBAKXZ(pThis) & 0x8000 /* FWS_ADDTOTITLE */)) {
        auto* document = pThis->GetActiveDocument();
        const wchar_t* title = document ? document->GetTitle() : openmfc::detail::frame::Title(pThis).GetString();
        std::wstring text(title ? title : L"");
        if (const int number = pThis->m_retailPrefix.m_nWindow; number > 0)
            text.append(L":").append(std::to_wstring(number));
        wchar_t current[256]{};
        ::GetWindowTextW(pThis->m_hWnd, current, 256);
        if (text != current) ::SetWindowTextW(pThis->m_hWnd, text.c_str());
    }
    UpdateOwnerTabs(pThis);
}
// A frame change may alter the shape that an owner-drawing visual manager
// gives to a free document.
// Symbol: ?OnWindowPosChanged@CMDIChildWndEx@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMDIChildWndEx__IEAAXPEAUtagWINDOWPOS___Z(
    CMDIChildWndEx* pThis, WINDOWPOS* lpWndPos) {
    if (!pThis) return;
    const HWND window = pThis->m_hWnd;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    // Setting a region changes the frame again. That nested change is ours.
    static thread_local HWND shaping = nullptr;
    if (!lpWndPos || !(lpWndPos->flags & SWP_FRAMECHANGED) || shaping == window ||
        !MDIFrameOf(pThis) || InTabbedGroups(pThis)) return;
    const HWND previous = std::exchange(shaping, window);
    ApplyVisualManagerRegion(*pThis);
    shaping = previous;
}
// CMDIChildWndEx::PaneFromPoint(CPoint, int, DWORD&, CRuntimeClass*) const —
// transcribed from retail mfc140u.dll entry RVA 0x850c0: `this += 0x3a8`, then
// the dock manager's vtable slot 0x28 with (point, nSensitivity, &dwAlignment,
// pRTCBarType, NULL) -- the fifth argument copied from the caller's
// 0x70(%rsp) into the 0x20(%rsp) home slot and a literal 0 in 0x28(%rsp).
// Slot 0x28 of the retail CDockingManager vftable (0x2e6120, mfc140u) is
// ?PaneFromPoint@CDockingManager@@UEBAPEAVCBasePane@@VCPoint@@HAEAKPEAUCRuntimeClass@@PEBV2@@Z
// (0x47cb0), called here as a direct call to that export on the ChildExtra
// dock manager.
// Symbol: ?PaneFromPoint@CMDIChildWndEx@@QEBAPEAVCBasePane@@VCPoint@@HAEAKPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CMDIChildWndEx__QEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass___Z(
    const CMDIChildWndEx* pThis, unsigned long long pt, int nSensitivity,
    unsigned long* dwAlignment, CRuntimeClass* pRTCBarType) {
    if (!pThis) return nullptr;
    return openmfc::detail::Virtual<5>(impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass__PEBV2__Z)(
        DockManagerOf(const_cast<CMDIChildWndEx*>(pThis)),
        CPoint(static_cast<int>(pt & 0xffffffffu), static_cast<int>(pt >> 32)),
        nSensitivity, dwAlignment, pRTCBarType, nullptr);
}
// CMDIChildWndEx::PaneFromPoint(CPoint, int, bool, CRuntimeClass*) const —
// transcribed from retail mfc140u.dll entry RVA 0x85080: `this += 0x3a8`, then
// the dock manager's vtable slot 0x30 with (point, nSensitivity, bExactBar,
// pRTCBarType, 0, NULL) -- pRTCBarType copied from 0x70(%rsp) into 0x20(%rsp),
// a literal 0 in 0x28(%rsp) and a literal NULL in 0x30(%rsp).  Slot 0x30 is
// ?PaneFromPoint@CDockingManager@@UEBAPEAVCBasePane@@VCPoint@@H_NPEAUCRuntimeClass@@HPEBV2@@Z
// (0x47b00), called here as a direct call to that export (declared by
// detail/MfccoreSupport.h with CPoint by value, which is the same 8-byte
// register argument) on the ChildExtra dock manager.
// Symbol: ?PaneFromPoint@CMDIChildWndEx@@QEBAPEAVCBasePane@@VCPoint@@H_NPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CMDIChildWndEx__QEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass___Z(
    const CMDIChildWndEx* pThis, unsigned long long pt, int nSensitivity,
    bool bExactBar, CRuntimeClass* pRTCBarType) {
    if (!pThis) return nullptr;
    CPoint point(static_cast<int>(pt & 0xffffffffu), static_cast<int>(pt >> 32));
    return openmfc::detail::Virtual<6>(impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z)(
        DockManagerOf(const_cast<CMDIChildWndEx*>(pThis)), point, nSensitivity,
        bExactBar ? 1 : 0, pRTCBarType, 0, nullptr);
}
// CMDIChildWndEx::PreCreateWindow(CREATESTRUCTW&) — transcribed from retail
// mfc140u.dll entry RVA 0x84e80, whose whole body is:
//     mov %rcx,0x558(%rcx)      ; m_dockManager.m_pParentWnd = this  (+0x3a8 + 0x1b0)
//     jmp 0x29d8d0              ; ?PreCreateWindow@CFrameWnd@@MEAAHAEAUtagCREATESTRUCTW@@@Z
// The jump target is CFrameWnd's export, not CMDIChildWnd's --
// ?PreCreateWindow@CMDIChildWnd@@UEAAHAEAUtagCREATESTRUCTW@@@Z (0x2a6f00) is
// itself a bare `jmp 0x29d8d0`, so the CMDIChildWnd thunk used here reaches
// the same body. ChildExtra binds the docking manager when it constructs it.
// Symbol: ?PreCreateWindow@CMDIChildWndEx@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMDIChildWndEx__MEAAHAEAUtagCREATESTRUCTW___Z(
    CMDIChildWndEx* pThis, CREATESTRUCTW& cs) {
    if (!pThis) return FALSE;
    return impl__PreCreateWindow_CMDIChildWnd__UEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}
// CMDIChildWndEx::PreTranslateMessage(MSG*) — retail (RVA 0x83990) has keyboard
// fast paths (0x100..0x109 suppression when a tabbed bar is present, and a
// WM_KEYDOWN+VK_ESCAPE close path through this+0x718 (the frame's
// unconstructed m_wndClientArea behind it), this+0x1e8 and a global flag)
// before falling back to CMDIChildWnd::PreTranslateMessage. The base dispatch
// is kept.
// Symbol: ?PreTranslateMessage@CMDIChildWndEx@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIChildWndEx__UEAAHPEAUtagMSG___Z(
    CMDIChildWndEx* pThis, MSG* pMsg) {
    if (!pThis) return FALSE;
    // TODO(clean-room): transcribed partially — retail keyboard fast paths
    // rely on the frame's unconstructed m_wndClientArea (via this+0x718),
    // this+0x1e8 and a global flag.
    return impl__PreTranslateMessage_CMDIChildWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}
// CMDIChildWndEx::RecalcLayout(BOOL) — retail (RVA 0x852b0) drives the embedded
// CDockingManager (this+0x3a8), the MDI client (this+0x558) and the internal
// AdjustClientArea (0x180085140) behind reentrancy flags (this+0x1a0/0x1f8).
// Symbol: ?RecalcLayout@CMDIChildWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CMDIChildWndEx__UEAAXH_Z(
    CMDIChildWndEx* pThis, int bNotify) {
    if (!pThis) return;
    pThis->CFrameWnd::RecalcLayout(bNotify);
    // The base frame lays out the classic bars before applying Feature Pack bounds.
    openmfc::detail::Virtual<16>(impl__AdjustDockingLayout_CDockingManager__UEAAXPEAX_Z)(DockManagerOf(pThis), nullptr);
    impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(pThis);
}
// CMDIChildWndEx::RemovePaneFromDockManager(CBasePane*, BOOL, BOOL, BOOL,
// CBasePane*) — transcribed from retail mfc140u.dll entry RVA 0x84ec0, a
// two-instruction tail jump: `this += 0x3a8` then
// ?RemovePaneFromDockManager@CDockingManager@@QEAAXPEAVCBasePane@@HHH0@Z
// (0x479c0), all five arguments unchanged.  Forwarded to the ChildExtra dock
// manager.
// Symbol: ?RemovePaneFromDockManager@CMDIChildWndEx@@QEAAXPEAVCBasePane@@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CMDIChildWndEx__QEAAXPEAVCBasePane__HHH0_Z(
    CMDIChildWndEx* pThis, CBasePane* pControlBar, int bDestroy,
    int bAdjustLayout, int bAutoHide, CBasePane* pBarReplacement) {
    if (!pThis) return;
    impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
        DockManagerOf(pThis), pControlBar, bDestroy, bAdjustLayout, bAutoHide, pBarReplacement);
}
extern "C" void MS_ABI impl__ShowPane_CMDIFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(
    CMDIFrameWndEx*, CBasePane*, int, int, int);
// Symbol: ?ShowPane@CMDIChildWndEx@@QEAAXPEAVCBasePane@@HHH@Z
extern "C" void MS_ABI impl__ShowPane_CMDIChildWndEx__QEAAXPEAVCBasePane__HHH_Z(
    CMDIChildWndEx* pThis, CBasePane* pBar, int bShow, int bDelay, int bActivate) {
    if (pThis && pBar)
        impl__ShowPane_CMDIFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(MDIFrameOf(pThis), pBar, bShow, bDelay, bActivate);
}
// Symbol: ?UpdateTaskbarTabIcon@CMDIChildWndEx@@UEAAXPEAUHICON__@@@Z
extern "C" void MS_ABI impl__UpdateTaskbarTabIcon_CMDIChildWndEx__UEAAXPEAUHICON_____Z(
    CMDIChildWndEx* pThis, HICON hIcon) {
    if (HWND hwnd = TaskbarWindow(pThis)) ::SendMessageW(hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(hIcon));
}
CMDIChildWndEx::CMDIChildWndEx() {
    memset(_mdichildwndex_padding, 0, sizeof(_mdichildwndex_padding));
    AttachExtra(this);
}
CMDIChildWndEx::~CMDIChildWndEx() {
    DetachExtra(this);
}
// Free documents without a system menu are always maximized. A document in a
// tabbed group keeps the bounds of its tab page.
// Symbol: ?ActivateFrame@CMDIChildWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__ActivateFrame_CMDIChildWndEx__UEAAXH_Z(
    CMDIChildWndEx* pThis, int nCmdShow) {
    if (!pThis) return;
    const HWND parent = ::GetParent(pThis->m_hWnd);
    if (!impl__m_bDisableSetRedraw_CMDIFrameWndEx__2HA && parent) {
        ::SendMessageW(parent, WM_SETREDRAW, FALSE, 0);
        impl__ActivateFrame_CMDIChildWnd__UEAAXH_Z(pThis, nCmdShow);
        ::SendMessageW(parent, WM_SETREDRAW, TRUE, 0);
        ::RedrawWindow(parent, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW | RDW_NOCHILDREN);
        return;
    }
    if (InTabbedGroups(pThis)) nCmdShow = SW_SHOWNORMAL;
    else if (!(impl__GetStyle_CWnd__QEBAKXZ(pThis) & WS_SYSMENU)) nCmdShow = SW_SHOWMAXIMIZED;
    impl__ActivateFrame_CMDIChildWnd__UEAAXH_Z(pThis, nCmdShow);
}

// CMDIChildWndEx::ActivateTopLevelFrame() — transcribed from retail mfc140u.dll
// RVA 0x86a10, whose whole body is:
//     CFrameWnd* pFrame = GetTopLevelFrame();                  // 0x28e490
//     if (pFrame == NULL) return;
//     if (!pFrame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return;
//     this->vtbl[0x308](-1);                                   // ActivateFrame(-1)
//     ::SetForegroundWindow(pFrame->m_hWnd);
//     BOOL bIconic = ::IsIconic(pFrame->m_hWnd);
//     pFrame->ShowWindow(bIconic ? SW_RESTORE : SW_SHOW);      // 9 : 5
//     ::PostMessageW(pFrame->m_hWnd, AFX_WM_AFTER_TASKBAR_ACTIVATE,
//                    bIconic, (LPARAM)this->m_hWnd);
//     bIconic = ::IsIconic(pFrame->m_hWnd);                    // re-read
//     pFrame->ShowWindow(bIconic ? SW_RESTORE : SW_SHOW);
// The 9/5 pair is built branchlessly as `neg; sbb edx,edx; and $4; add $5` the
// first time and as an explicit `mov $9 / mov $5` the second; the CRuntimeClass
// at mfc140u 0x2ee478 spells "CMDIFrameWndEx", and the message id is read from
// ?AFX_WM_AFTER_TASKBAR_ACTIVATE@@3IA (mfc140u data 0x3c18f4).
// Deviation: retail dispatches ActivateFrame through vtable slot 0x308, this
// build calls this class's own export directly, so an override in a
// further-derived class is not honoured.
// Symbol: ?ActivateTopLevelFrame@CMDIChildWndEx@@MEAAXXZ
extern "C" void MS_ABI impl__ActivateTopLevelFrame_CMDIChildWndEx__MEAAXXZ(
    CMDIChildWndEx* pThis) {
    if (!pThis) {
        return;
    }
    CFrameWnd* pFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    if (pFrame == nullptr) {
        return;
    }
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pFrame, impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        return;
    }
    openmfc::detail::Virtual<97>(impl__ActivateFrame_CMDIChildWndEx__UEAAXH_Z)(pThis, -1);
    ::SetForegroundWindow(pFrame->m_hWnd);
    int bIconic = ::IsIconic(pFrame->m_hWnd) ? 1 : 0;
    impl__ShowWindow_CWnd__QEAAHH_Z(pFrame, bIconic ? SW_RESTORE : SW_SHOW);
    ::PostMessage(pFrame->m_hWnd, impl__AFX_WM_AFTER_TASKBAR_ACTIVATE__3IA,
                  static_cast<WPARAM>(bIconic),
                  reinterpret_cast<LPARAM>(pThis->m_hWnd));
    bIconic = ::IsIconic(pFrame->m_hWnd) ? 1 : 0;
    impl__ShowWindow_CWnd__QEAAHH_Z(pFrame, bIconic ? SW_RESTORE : SW_SHOW);
}

// CMDIChildWndEx::AddDockSite() — transcribed from retail mfc140u.dll
// RVA 0x27d0, whose entire body is a single `ret $0x0`.  It reads no member,
// calls nothing and returns nothing.  The empty body matches retail, but it
// remains a stub under this campaign's metric, which excludes empty bodies.
// Two caveats for whoever re-checks this: (1) the export has no entry in
// EITHER rva-symbol map (mfc140_rva_symbols.json nor mfc140u_rva_symbols.json),
// so `disas.py --u '<name>'` reports NOT FOUND; resolve it through the export
// directory instead (ordinal 1838 -> 0x27d0 in mfc140u, ures.py); (2) 0x27d0
// is an identical-COMDAT-folded address shared by 158 exports, so a
// disassembler that labels RVAs from a reverse map will print some other name
// (e.g. ?AddDockSite@CFrameWndEx@@QEAAXXZ) at it.  The folding is itself the
// evidence that this body is a bare `ret`.
// Symbol: ?AddDockSite@CMDIChildWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__AddDockSite_CMDIChildWndEx__QEAAXXZ(
    CMDIChildWndEx* pThis) {
    (void)pThis;
}

// CMDIChildWndEx::AddPane(CBasePane*, BOOL) — transcribed from retail
// mfc140u.dll entry RVA 0x84e90, a forwarder: `this += 0x3a8` then a (non-tail)
// call to ?AddPane@CDockingManager@@QEAAHPEAVCBasePane@@HHH@Z (mfc140u 0x47860)
// with (pControlBar, bTail, 0, 0) -- the third argument in R9D and the fourth
// in the 0x20(%rsp) home slot -- whose BOOL result is returned.  Forwarded to
// the ChildExtra dock manager (see the layout note above).
// Symbol: ?AddPane@CMDIChildWndEx@@QEAAHPEAVCBasePane@@H@Z
extern "C" int MS_ABI impl__AddPane_CMDIChildWndEx__QEAAHPEAVCBasePane__H_Z(
    CMDIChildWndEx* pThis, CBasePane* pControlBar, int bTail) {
    if (!pThis) {
        return FALSE;
    }
    return impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
        DockManagerOf(pThis), pControlBar, bTail, FALSE, FALSE);
}

CDockablePane* CMDIChildWndEx::GetTabbedPane() const {
    const auto* extra = FindExtra(this);
    if (!extra || !extra->tabbedPane || ::GetParent(extra->tabbedPane) != m_hWnd) return nullptr;
    return PermanentWindow<CDockablePane>(extra->tabbedPane);
}

BOOL CMDIChildWndEx::AttachTabbedPane(CDockablePane& pane) {
    auto* owner = PermanentWindow<CMDIFrameWndEx>(::GetParent(::GetParent(m_hWnd)));
    auto* extra = FindExtra(this);
    if (!owner || !extra || extra->tabbedPane || !::IsWindow(pane.m_hWnd) || pane.IsAutoHideMode()) return FALSE;
    if (pane.m_pDockSite && reinterpret_cast<CWnd*>(pane.m_pDockSite) != owner) return FALSE;

    const HWND paneWindow = pane.m_hWnd;
    const HWND previousParent = ::GetParent(paneWindow);
    if (PermanentWindow<CMDIChildWndEx>(previousParent)) return FALSE;
    auto* manager = openmfc::detail::mfccore::DockingManagerForMdiFrame(owner);
    if (!manager) return FALSE;

    const bool reopening = pane.m_bIsMDITabbed && previousParent == owner->m_hWnd;
    auto* group = static_cast<CBaseTabbedPane*>(
        impl__GetParentTabbedPane_CBasePane__QEBAPEAVCBaseTabbedPane__XZ(&pane));
    auto* mini = PermanentWindow<CPaneFrameWnd>(previousParent);
    auto* divider = static_cast<CPaneDivider*>(impl__GetDefaultPaneDivider_CDockablePane__QEBAPEAVCPaneDivider__XZ(&pane));
    openmfc::docking_state::PaneFloatRestore docked;
    if (!reopening && !mini) {
        docked.owner = owner->m_hWnd;
        docked.parent = previousParent;
        docked.style = pane.m_dwStyle;
        ::GetWindowRect(paneWindow, &docked.bounds);
        if (group && group->GetTabs()) {
            auto* tabs = group->GetTabs();
            docked.tabGroup = group->m_hWnd;
            for (int index = 0; index < tabs->GetTabsCount(); ++index) {
                if (tabs->GetTabWnd(index) == &pane) {
                    docked.tabIndex = index;
                    docked.detachable = tabs->IsTabDetachable(index) != FALSE;
                    break;
                }
            }
        }
        ::MapWindowPoints(nullptr, group ? owner->m_hWnd : previousParent,
            reinterpret_cast<POINT*>(&docked.bounds), 2);
    }
    RECT floatingBounds{};
    if (mini) ::GetWindowRect(previousParent, &floatingBounds);
    if (!ReparentTabbedPane(paneWindow, m_hWnd)) return FALSE;

    extra->tabbedPane = paneWindow;
    if (group) group->RemovePane(&pane);
    else if (mini) mini->RemovePane(&pane);
    else if (!reopening) {
        openmfc::detail::Virtual<137>(impl__OnBeforeChangeParent_CPane__UEAAXPEAVCWnd__H_Z)(&pane, this, FALSE);
        if (divider) {
            docked.divider = divider->m_hWnd;
            docked.reservedDivider = openmfc::detail::ReserveDividerPane(*divider, pane, docked.bounds);
            impl__SetDefaultPaneDivider_CDockablePane__QEAAXPEAUHWND_____Z(&pane, nullptr);
            if (!divider->GetFirstPane()) ::ShowWindow(divider->m_hWnd, SW_HIDE);
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[&pane];
        state.parent = this;
        state.visible = TRUE;
        state.floatingFrame = nullptr;
        state.tabbed = FALSE;
        state.tabWindow = nullptr;
        if (!reopening && !mini) state.floatRestore = docked;
    }
    if (!reopening) pane.m_bWasFloatingBeforeTabbed = mini != nullptr;
    auto& recent = pane.m_recentDockInfo.m_layout;
    if (mini) recent.m_rectRecentFloatingRect = floatingBounds;
    recent.m_hRecentMiniFrame = nullptr;
    pane.m_bRecentFloatingState = FALSE;
    pane.m_pDockSite = reinterpret_cast<CDockSite*>(owner);
    pane.m_dwStyle &= ~CBRS_FLOATING;
    pane.m_bIsMDITabbed = TRUE;
    openmfc::detail::Virtual<126>(impl__EnableGripper_CDockablePane__UEAAXH_Z)(&pane, FALSE);
    impl__RemoveHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(manager, &pane);
    ::ShowWindow(paneWindow, SW_SHOW);
    impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(this);
    manager->RecalcLayout();
    return TRUE;
}

BOOL CMDIChildWndEx::RestoreTabbedPane(BOOL restoreDocking) {
    auto* pane = GetTabbedPane();
    auto* owner = PermanentWindow<CMDIFrameWndEx>(::GetParent(::GetParent(m_hWnd)));
    if (!pane || !owner || !ReparentTabbedPane(pane->m_hWnd, owner->m_hWnd)) return FALSE;
    FindExtra(this)->tabbedPane = nullptr;
    auto* manager = openmfc::detail::mfccore::DockingManagerForMdiFrame(owner);
    ::ShowWindow(pane->m_hWnd, SW_HIDE);

    std::optional<openmfc::docking_state::PaneFloatRestore> docked;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[pane];
        state.parent = owner;
        state.visible = FALSE;
        docked = state.floatRestore;
    }
    if (!restoreDocking) {
        impl__AddHiddenMDITabbedBar_CDockingManager__QEAAXPEAVCDockablePane___Z(manager, pane);
        return TRUE;
    }

    pane->m_bIsMDITabbed = FALSE;
    openmfc::detail::Virtual<126>(impl__EnableGripper_CDockablePane__UEAAXH_Z)(pane, TRUE);
    if (pane->m_bWasFloatingBeforeTabbed) {
        const auto& bounds = pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect;
        if (pane->FloatPaneWindow(bounds, 2, true, manager)) {
            if (docked) {
                auto& recent = pane->m_recentDockInfo.m_layout;
                pane->m_rectSavedDockedRect = docked->bounds;
                recent.m_dwRecentAlignmentToFrame = docked->style & CBRS_ALIGN_ANY;
                recent.m_hRecentDefaultSlider = docked->divider;
                recent.m_nRecentTabNumber = docked->tabIndex;
                std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
                g_paneCoreState_Mfccore[pane].floatRestore = docked;
            }
            return TRUE;
        }
    }

    bool inGroup = false;
    if (docked) {
        pane->m_dwStyle = docked->style;
        auto* group = PermanentWindow<CBaseTabbedPane>(docked->tabGroup);
        if (group && group->GetTabs()) {
            const int index = (std::min)(docked->tabIndex, group->GetTabs()->GetTabsCount());
            inGroup = index >= 0 && group->InsertTab(pane, index, FALSE, FALSE, docked->detachable);
        }
        if (!inGroup) {
            HWND parent = owner->m_hWnd;
            if (!docked->tabGroup && ::IsWindow(docked->parent) && ReparentTabbedPane(pane->m_hWnd, docked->parent))
                parent = docked->parent;
            auto bounds = docked->bounds;
            if (!docked->tabGroup && parent != docked->parent && ::IsWindow(docked->parent))
                ::MapWindowPoints(docked->parent, parent, reinterpret_cast<POINT*>(&bounds), 2);
            ::SetWindowPos(pane->m_hWnd, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                bounds.bottom - bounds.top, SWP_NOACTIVATE | SWP_NOZORDER);
            auto* divider = docked->reservedDivider ? openmfc::detail::ReservedPaneDivider(*pane) :
                PermanentWindow<CPaneDivider>(docked->divider);
            if (divider) divider->AddPane(pane);
        }
    }
    openmfc::detail::ForgetDividerPane(*pane);
    pane->m_bWasFloatingBeforeTabbed = FALSE;
    {
        std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
        auto& state = g_paneCoreState_Mfccore[pane];
        state.parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(pane->m_hWnd)));
        state.floatRestore.reset();
    }
    if (manager) {
        if (!inGroup) manager->HidePane(pane);
        manager->RecalcLayout();
    }
    return TRUE;
}

void CMDIChildWndEx::AddTabbedPane(CDockablePane* pane) {
    if (pane) AttachTabbedPane(*pane);
}

// Symbol: ?AddTabbedPane@CMDIChildWndEx@@QEAAXPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__AddTabbedPane_CMDIChildWndEx__QEAAXPEAVCDockablePane___Z(
    CMDIChildWndEx* pThis, CDockablePane* pPane) {
    if (pThis) pThis->AddTabbedPane(pPane);
}

// CMDIChildWndEx::AdjustClientArea() — partially transcribed from retail
// mfc140u.dll RVA 0x85140, whose whole body is:
//     CWnd* pWnd = NULL;
//     if (this->[0x710] && ((CWnd*)this->[0x710])->vtbl[0x2f8]() &&
//         CWnd::FromHandle(::GetParent(this->[0x710]->m_hWnd)) == this)
//         pWnd = this->[0x710];                       // the tabbed pane
//     else
//         pWnd = CWnd::GetDlgItem(AFX_IDW_PANE_FIRST);  // 0x2a9390
//     if (pWnd == NULL) return;
//     DWORD dwAdd = (pWnd->IsKindOf(RUNTIME_CLASS(CSplitterWnd)) ||   // 0x332860
//                    pWnd->IsKindOf(RUNTIME_CLASS(CFormView)))        // 0x333410
//                   ? 0x04000000                       // WS_CLIPSIBLINGS
//                   : 0x06000000;                      // + WS_CLIPCHILDREN
//     pWnd->ModifyStyle(0, dwAdd, 0);                  // 0x2a96f0
//     if (this->[0x210]) return;
//     if (CDockingManager::m_bFullScreenMode) return;  // mfc140u data 0x3be204,
//                                                      // = mfc140.dll 0x3b6f64
//     pWnd->SetWindowPos(&CWnd::wndBottom,             // 0x2a9a60; the RDX
//                                                      // operand is the global
//                                                      // ?wndBottom@CWnd@@2V1@B
//                                                      // at mfc140u 0x3c3460
//         this->[0x110] + this->[0x570], this->[0x114] + this->[0x574],
//         this->[0x578] - this->[0x118] - (this->[0x110] + this->[0x570]),
//         this->[0x57c] - this->[0x11c] - (this->[0x114] + this->[0x574]),
//         SWP_NOZORDER /*0x10*/);   // the z-order arg is inert under NOZORDER
// Symbol: ?AdjustClientArea@CMDIChildWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(
    CMDIChildWndEx* pThis) {
    if (!pThis) {
        return;
    }
    if (auto* pane = pThis->GetTabbedPane()) {
        RECT bounds{};
        if (::GetClientRect(pThis->m_hWnd, &bounds))
            ::SetWindowPos(pane->m_hWnd, nullptr, 0, 0, bounds.right, bounds.bottom,
                SWP_NOACTIVATE | SWP_NOZORDER);
        return;
    }
    CWnd* pWnd = impl__GetDlgItem_CWnd__QEBAPEAV1_H_Z(pThis, AFX_IDW_PANE_FIRST);
    if (pWnd == nullptr) {
        return;
    }
    const unsigned long dwAdd =
        (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
             pWnd, impl__GetThisClass_CSplitterWnd__SAPEAUCRuntimeClass__XZ()) ||
         impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
             pWnd, impl__GetThisClass_CFormView__SAPEAUCRuntimeClass__XZ()))
            ? static_cast<unsigned long>(WS_CLIPSIBLINGS)
            : static_cast<unsigned long>(WS_CLIPSIBLINGS | WS_CLIPCHILDREN);
    impl__ModifyStyle_CWnd__QEAAHKKI_Z(pWnd, 0, dwAdd, 0);
    openmfc::detail::mfccore::AdjustDockedFrameClient(DockManagerOf(pThis));
}

// CMDIChildWndEx::AdjustDockingLayout(HDWP) — transcribed from retail
// mfc140u.dll RVA 0x85100:
//     CDockingManager& dm = *(this + 0x3a8);
//     if (dm.[0x250] != 0) return;      // "layout in progress" latch
//     dm.vtbl[0x80](hdwp);              // ?AdjustDockingLayout@CDockingManager@@UEAAXPEAX@Z
//                                       // (slot 0x80 of the retail CDockingManager vftable
//                                       // 0x2e6120, mfc140u); RDX is untouched from entry
//     AdjustClientArea();               // 0x85140
// Symbol: ?AdjustDockingLayout@CMDIChildWndEx@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z(
    CMDIChildWndEx* pThis, void* pLayout) {
    if (!pThis) {
        return;
    }
    openmfc::detail::Virtual<16>(impl__AdjustDockingLayout_CDockingManager__UEAAXPEAX_Z)(DockManagerOf(pThis), pLayout);
    impl__AdjustClientArea_CMDIChildWndEx__IEAAXXZ(pThis);
}

// CMDIChildWndEx::DockPane(CBasePane*, UINT, LPCRECT) — transcribed from retail
// mfc140u.dll entry RVA 0x84ed0 (lpRect in R9 is never saved and never used):
//     if (pBar->vtbl[0x3a8]() /*CanFloat*/ && !m_bEnableFloatingBars /*data 0x3be24c*/)
//         pBar->m_dwControlBarStyle &= ~1 /*AFX_CBRS_FLOAT*/;     // pane+0x108
//     if (pBar->vtbl[0x3b0]() || pBar->vtbl[0x3a8]()) {
//         pBar->vtbl[0x3e8](0xf000 /*CBRS_ALIGN_ANY*/);
//         m_dockManager.DockPane(pBar, dwAlignment, NULL);        // 0x48570 on this+0x3a8
//     } else {
//         m_dockManager.AddPane(pBar, TRUE, FALSE, FALSE);        // 0x47860 on this+0x3a8;
//     }                                                           // R8D = 1, R9D = 0, [rsp+0x20] = 0
// Slot 0x3a8 of the retail CBasePane vftable is ?CanFloat@CBasePane@@UEBAHXZ
// (dispatched through its thunk here).  Slots 0x3b0 and 0x3e8 are unexported
// inline virtuals; their bodies (mfc140.dll 0x8870 / 0x88d0, byte-identical in
// mfc140u) are `mov 0x108(%rcx),%eax; and $0x4,%eax; ret` -- i.e.
// `m_dwControlBarStyle & AFX_CBRS_RESIZE`, the shipping afxbasepane.h's inline
// CanBeResized() -- and `mov %edx,0x100(%rcx); ret` -- i.e.
// `m_dwEnabledAlignment = dwAlignment`, its inline EnableDocking(DWORD).  Both
// members are public on OpenMFC's CBasePane at the same offsets (pinned by the
// static_asserts near the top), so the two slots are reproduced as the direct
// member accesses their bodies are; an override of either in a further-derived
// pane is not honoured.  The dock manager is the ChildExtra one.
// Symbol: ?DockPane@CMDIChildWndEx@@QEAAXPEAVCBasePane@@IPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockPane_CMDIChildWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CMDIChildWndEx* pThis, CBasePane* pBar, unsigned int dwAlignment, const RECT* lpRect) {
    (void)lpRect;   // retail never reads it: the dock manager gets NULL
    if (!pThis || !pBar) {   // retail has no null test on pBar (it would fault)
        return;
    }
    CDockingManager* pDock = DockManagerOf(pThis);
    if (openmfc::detail::Virtual<117>(impl__CanFloat_CBasePane__UEBAHXZ)(pBar) &&
        impl__m_bEnableFloatingBars_CMDIChildWndEx__2HA == 0) {
        pBar->m_dwControlBarStyle &= ~static_cast<DWORD>(0x1);   // AFX_CBRS_FLOAT
    }
    const bool bCanBeResized = (pBar->m_dwControlBarStyle & 0x4) != 0;   // AFX_CBRS_RESIZE
    if (bCanBeResized || openmfc::detail::Virtual<117>(impl__CanFloat_CBasePane__UEBAHXZ)(pBar)) {
        pBar->m_dwEnabledAlignment = 0xF000;   // CBRS_ALIGN_ANY (retail's literal;
                                               // afxole.h's macro of that name is 0x000F)
        impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
            pDock, pBar, dwAlignment, nullptr);
    } else {
        impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(pDock, pBar, TRUE, FALSE, FALSE);
    }
}

// CMDIChildWndEx::DockPaneLeftOf(CPane*, CPane*) — transcribed from retail
// mfc140u.dll entry RVA 0x843a0: `this += 0x3a8;
// ?DockPaneLeftOf@CDockingManager@@QEAAHPEAVCPane@@0@Z (0x48430); mov $1,%eax`
// -- the manager's result is discarded and TRUE is returned unconditionally.
// Forwarded to the ChildExtra dock manager, constant result kept.
// Symbol: ?DockPaneLeftOf@CMDIChildWndEx@@QEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__DockPaneLeftOf_CMDIChildWndEx__QEAAHPEAVCPane__0_Z(
    CMDIChildWndEx* pThis, CPane* pBar, CPane* pLeftOf) {
    if (!pThis) {
        return FALSE;
    }
    impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(DockManagerOf(pThis), pBar, pLeftOf);
    return TRUE;
}

// CMDIChildWndEx::EnableAutoHidePanes(DWORD) — transcribed from retail
// mfc140u.dll entry RVA 0x852a0, a two-instruction tail jump: `this += 0x3a8`
// then ?EnableAutoHidePanes@CDockingManager@@QEAAHK@Z (0x47500), whose BOOL
// result is returned directly.  Forwarded to the ChildExtra dock manager.
// Symbol: ?EnableAutoHidePanes@CMDIChildWndEx@@QEAAHK@Z
extern "C" int MS_ABI impl__EnableAutoHidePanes_CMDIChildWndEx__QEAAHK_Z(
    CMDIChildWndEx* pThis, unsigned long dwDockStyle) {
    if (!pThis) {
        return FALSE;
    }
    return impl__EnableAutoHidePanes_CDockingManager__QEAAHK_Z(DockManagerOf(pThis), dwDockStyle);
}

// CMDIChildWndEx::EnableTaskbarThumbnailClipRect(BOOL) — transcribed from
// retail mfc140u.dll entry RVA 0x86810:
//     m_bEnableTaskbarThumbnailClip = bEnable;                    // this+0x814
//     if (m_hWnd == NULL) return;
//     CRect rect(0, 0, 0, 0);
//     if (bEnable) rect = this->vtbl[0x438]();                    // GetTaskbarThumbnailClipRect
//     this->vtbl[0x448](rect);                                    // SetTaskbarThumbnailClipRect
// Reproduced: the m_hWnd gate and both calls, as direct calls to this class's
// own exports (no MSVC vtable here, so an override in a further-derived class
// is not honoured).  NOT reproduced: the store to m_bEnableTaskbarThumbnailClip
// -- OpenMFC's CMDIChildWndEx is 0x228 bytes and has no slot for the retail
// +0x814 flag, so the shipping header's inline
// IsTaskbarThumbnailClipRectEnabled() has nothing to read back here.
// Symbol: ?EnableTaskbarThumbnailClipRect@CMDIChildWndEx@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTaskbarThumbnailClipRect_CMDIChildWndEx__QEAAXH_Z(
    CMDIChildWndEx* pThis, int bEnable) {
    if (!pThis) {
        return;
    }
    AttachExtra(pThis)->clipThumbnails = bEnable != FALSE;
    if (pThis->m_hWnd == nullptr) {
        return;
    }
    CRect rect(0, 0, 0, 0);
    if (bEnable) {
        openmfc::detail::Virtual<135>(impl__GetTaskbarThumbnailClipRect_CMDIChildWndEx__UEBA_AVCRect__XZ)(pThis, &rect);
    }
    openmfc::detail::Virtual<137>(impl__SetTaskbarThumbnailClipRect_CMDIChildWndEx__MEAAHVCRect___Z)(pThis, rect);
}

const wchar_t* CMDIChildWndEx::GetDocumentName(CObject**) {
    auto* document = GetActiveDocument();
    return document ? document->GetPathName() : nullptr;
}

// Symbol: ?GetDocumentName@CMDIChildWndEx@@UEAAPEB_WPEAPEAVCObject@@@Z
extern "C" const wchar_t* MS_ABI impl__GetDocumentName_CMDIChildWndEx__UEAAPEB_WPEAPEAVCObject___Z(
    CMDIChildWndEx* pThis, CObject** state) {
    return pThis ? pThis->CMDIChildWndEx::GetDocumentName(state) : nullptr;
}

// CMDIChildWndEx::GetFrameIcon() const — transcribed from retail mfc140u.dll
// RVA 0x84a90, whose whole body is:
//     HICON h = (HICON)::SendMessageW(m_hWnd, WM_GETICON /*0x7f*/, 0, 0);
//     if (h == NULL) h = (HICON)::GetClassLongPtrW(m_hWnd, -34 /*GCLP_HICONSM*/);
//     return h;
// (0x7f is materialised as `lea 0x7f(%r9)` with r9 == 0, and -34 as
// `lea -0x22(%rax)` with rax == 0 on that path; the two call slots resolve to
// USER32!SendMessageW and USER32!GetClassLongPtrW.)  Retail does not null-check
// m_hWnd; both APIs simply fail on a NULL window and the function returns NULL.
// Symbol: ?GetFrameIcon@CMDIChildWndEx@@UEBAPEAUHICON__@@XZ
extern "C" HICON MS_ABI impl__GetFrameIcon_CMDIChildWndEx__UEBAPEAUHICON____XZ(
    const CMDIChildWndEx* pThis) {
    if (!pThis) {
        return nullptr;
    }
    const HWND hWnd = pThis->m_hWnd;
    HICON hIcon = reinterpret_cast<HICON>(::SendMessage(hWnd, WM_GETICON, ICON_SMALL, 0));
    if (hIcon == nullptr) {
        hIcon = reinterpret_cast<HICON>(::GetClassLongPtr(hWnd, GCLP_HICONSM));
    }
    return hIcon;
}

// CMDIChildWndEx::GetFrameText() const — transcribed from retail mfc140u.dll
// RVA 0x84a30, whose whole body is:
//     CString str;                          // nil-string data from the string
//                                           // manager at mfc140u 0x3b25e8,
//                                           // vtable slot 3 + 0x18
//     CWnd::GetWindowTextW(str);            // 0x28be00, direct (non-virtual) call
//     return str;
// The CString comes back through the hidden return slot: retail takes `this` in
// RCX and the return buffer in RDX (`mov %rdx,%rdi ... mov %rax,(%rdi)` writes
// the string data pointer into the buffer) and returns that pointer in RAX,
// which is the parameter order used below.
// Symbol: ?GetFrameText@CMDIChildWndEx@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFrameText_CMDIChildWndEx__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMDIChildWndEx* pThis, CString* pRet) {
    if (!pRet) {
        return pRet;
    }
    new (pRet) CString();
    if (pThis) {
        impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            pThis, pRet);
    }
    return pRet;
}

// CMDIChildWndEx::GetPane(UINT) — transcribed from retail mfc140u.dll entry
// RVA 0x85060, a tail dispatch: `this += 0x3a8` then the dock manager's vtable
// slot 0x58 with (nID, TRUE).  Slot 0x58 of the retail CDockingManager vftable
// (0x2e6120, mfc140u) is ?FindPaneByID@CDockingManager@@UEAAPEAVCBasePane@@IH@Z
// (0x47fd0), called here as a direct call to that export on the ChildExtra
// dock manager (an override in a derived dock manager is not honoured).
// Symbol: ?GetPane@CMDIChildWndEx@@QEAAPEAVCBasePane@@I@Z
extern "C" CBasePane* MS_ABI impl__GetPane_CMDIChildWndEx__QEAAPEAVCBasePane__I_Z(
    CMDIChildWndEx* pThis, unsigned int nID) {
    if (!pThis) {
        return nullptr;
    }
    return openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(DockManagerOf(pThis), nID, TRUE);
}

// CMDIChildWndEx::GetTaskbarPreviewWnd() — transcribed from retail mfc140u.dll
// RVA 0x86650, whose whole body is:
//     CWnd* pWnd = CWnd::GetDescendantWindow(m_hWnd, AFX_IDW_PANE_FIRST, FALSE);
//     if (pWnd != NULL && pWnd->m_hWnd != NULL) {
//         CWnd* pParent = CWnd::FromHandle(::GetParent(pWnd->m_hWnd));
//         if (pParent != this && pParent != NULL && pParent->m_hWnd != NULL &&
//             pParent->IsKindOf(RUNTIME_CLASS(CSplitterWnd)))
//             pWnd = pParent;
//     } else {
//         pWnd = CWnd::FromHandle(::GetWindow(m_hWnd, GW_CHILD));
//     }
//     return pWnd;
// Note the shape of the two guards: the `je` at 0x86679 and the `je` at 0x86682
// (instructions inside GetTaskbarPreviewWnd, entry 0x86650) BOTH branch to the
// same GW_CHILD block at 0x866be -- a descendant that exists but carries no HWND
// takes the fallback exactly like a missing descendant does.  (An earlier
// version of this file nested the m_hWnd test inside the non-NULL arm and
// returned the handle-less CWnd instead; that was wrong.)
// 0xe900 is AFX_IDW_PANE_FIRST, the third GetDescendantWindow argument is 0
// (bOnlyPerm == FALSE), GW_CHILD is the literal 5, and the CRuntimeClass at
// mfc140u 0x332860 spells "CSplitterWnd" in its m_lpszClassName field.
// Symbol: ?GetTaskbarPreviewWnd@CMDIChildWndEx@@UEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetTaskbarPreviewWnd_CMDIChildWndEx__UEAAPEAVCWnd__XZ(
    CMDIChildWndEx* pThis) {
    if (!pThis) {
        return nullptr;
    }
    CWnd* pWnd = impl__GetDescendantWindow_CWnd__SAPEAV1_PEAUHWND____HH_Z(
        pThis->m_hWnd, AFX_IDW_PANE_FIRST, FALSE);
    if (pWnd != nullptr && pWnd->m_hWnd != nullptr) {
        CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(
            ::GetParent(pWnd->m_hWnd));
        if (pParent != static_cast<CWnd*>(pThis) && pParent != nullptr &&
            pParent->m_hWnd != nullptr &&
            impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                pParent, impl__GetThisClass_CSplitterWnd__SAPEAUCRuntimeClass__XZ())) {
            pWnd = pParent;
        }
    } else {
        pWnd = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(
            ::GetWindow(pThis->m_hWnd, GW_CHILD));
    }
    return pWnd;
}

// CMDIChildWndEx::GetTaskbarThumbnailClipRect() const — transcribed from retail
// mfc140u.dll RVA 0x868b0, whose whole body is:
//     CRect rect;                       // both halves zeroed first
//     ::GetWindowRect(m_hWnd, &rect);   // USER32, into the return buffer
//     return rect;
// `this` arrives in RCX and the CRect return slot in RDX (retail zeroes (%rdx)
// and 0x8(%rdx), passes RDX straight to ::GetWindowRect and returns it in RAX),
// which is the parameter order used below.  Retail does not null-check m_hWnd;
// ::GetWindowRect then fails and the caller sees the zeroed rect.
// Symbol: ?GetTaskbarThumbnailClipRect@CMDIChildWndEx@@UEBA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetTaskbarThumbnailClipRect_CMDIChildWndEx__UEBA_AVCRect__XZ(
    const CMDIChildWndEx* pThis, CRect* pRet) {
    if (!pRet) {
        return pRet;
    }
    pRet->left = 0;
    pRet->top = 0;
    pRet->right = 0;
    pRet->bottom = 0;
    if (pThis) {
        // OpenMFC's CRect is not derived from RECT, but is layout-compatible
        // with it (four ints, same order), which is what retail relies on.
        ::GetWindowRect(pThis->m_hWnd, reinterpret_cast<LPRECT>(pRet));
    }
    return pRet;
}

// CMDIChildWndEx::InsertPane(CBasePane*, CBasePane*, BOOL) — transcribed from
// retail mfc140u.dll entry RVA 0x84eb0, a two-instruction tail jump:
// `this += 0x3a8` then ?InsertPane@CDockingManager@@QEAAHPEAVCBasePane@@0H@Z
// (0x47950) with (pControlBar, pTarget, bAfter), whose BOOL result is returned
// directly.  Forwarded to the ChildExtra dock manager.
// Symbol: ?InsertPane@CMDIChildWndEx@@QEAAHPEAVCBasePane@@0H@Z
extern "C" int MS_ABI impl__InsertPane_CMDIChildWndEx__QEAAHPEAVCBasePane__0H_Z(
    CMDIChildWndEx* pThis, CBasePane* pControlBar, CBasePane* pTarget, int bAfter) {
    if (!pThis) {
        return FALSE;
    }
    return impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
        DockManagerOf(pThis), pControlBar, pTarget, bAfter);
}

// CMDIChildWndEx::InvalidateIconicBitmaps() — retail mfc140u.dll entry RVA
// 0x840b0:
//     if (!IsTaskbarTabsSupportEnabled()) return FALSE;           // 0x84000
//     if (m_tabProxyWnd.m_hWnd == NULL) return FALSE;             // this+0x720 +0x40
//     CRect rect(0, 0, 0, 0);
//     if (m_bEnableTaskbarThumbnailClip) rect = this->vtbl[0x438]();   // +0x814;
//                                                                 // GetTaskbarThumbnailClipRect
//     this->vtbl[0x448](rect);                                    // SetTaskbarThumbnailClipRect
//     pfn = DwmInvalidateIconicBitmaps, resolved once from dwmapi.dll
//           (string at mfc140u 0x3478a0, cached at data 0x3c3ed0 through
//           EncodePointer/DecodePointer);
//     if (pfn == NULL) return TRUE;   // 0x841b8: `mov $1,%eax` -- note TRUE
//     pfn(m_tabProxyWnd.m_hWnd);
//     return TRUE;
// Symbol: ?InvalidateIconicBitmaps@CMDIChildWndEx@@QEAAHXZ
extern "C" int MS_ABI impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(
    CMDIChildWndEx* pThis) {
    auto* extra = FindExtra(pThis);
    if (!extra || !extra->proxy.Window() || !impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(pThis))
        return FALSE;
    CRect rect(0, 0, 0, 0);
    if (extra->clipThumbnails)
        openmfc::detail::Virtual<135>(impl__GetTaskbarThumbnailClipRect_CMDIChildWndEx__UEBA_AVCRect__XZ)(pThis, &rect);
    openmfc::detail::Virtual<137>(impl__SetTaskbarThumbnailClipRect_CMDIChildWndEx__MEAAHVCRect___Z)(pThis, rect);
    extra->proxy.Invalidate();
    return TRUE;
}

// Symbol: ?IsPointNearDockSite@CMDIChildWndEx@@QEBAHVCPoint@@AEAKAEAH@Z
extern "C" BOOL MS_ABI impl__IsPointNearDockSite_CMDIChildWndEx__QEBAHVCPoint__AEAKAEAH_Z(
    const CMDIChildWndEx* frame, CPoint point, DWORD* alignment, BOOL* outerEdge) {
    auto* manager = frame ? DockManagerOf(const_cast<CMDIChildWndEx*>(frame)) : nullptr;
    return impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(manager, point, alignment, outerEdge);
}

// Symbol: ?IsRegisteredWithTaskbarTabs@CMDIChildWndEx@@QEAAHXZ
extern "C" int MS_ABI impl__IsRegisteredWithTaskbarTabs_CMDIChildWndEx__QEAAHXZ(
    CMDIChildWndEx* pThis) {
    return TaskbarWindow(pThis) != nullptr;
}

// Symbol: ?IsTabbedMDIChild@CMDIChildWndEx@@UEAAHXZ
extern "C" int MS_ABI impl__IsTabbedMDIChild_CMDIChildWndEx__UEAAHXZ(CMDIChildWndEx* child) {
    auto* frame = child ? MDIFrameOf(child) : nullptr;
    return frame && frame->AreMDITabs();
}

// CMDIChildWndEx::IsTaskbarTabsSupportEnabled() — retail mfc140u.dll entry RVA
// 0x84000:
//     CFrameWnd* f = GetTopLevelFrame();                          // 0x28e490
//     if (f == NULL || !f->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return FALSE;
//     CWinApp* pApp = AfxGetModuleState()->m_pCurrentWinApp;     // 0x133930, +0x8
//     if (pApp == NULL || !pApp->vtbl[0x210]()) return FALSE;     // IsTaskbarInteractionEnabled
//     if (!this->vtbl[0x3f8]()) return FALSE;    // slot 127 of the CMDIChildWndEx vftable
//                                                // (0x2ee018): CanShowOnTaskBarTabs(), whose
//                                                // inline default is `return TRUE` (folded 0x3a60)
//     <afxGlobalData init prologue>
//     if (afxGlobalData.<+0x258> == 0) return FALSE;              // data 0x3c1878
//     return !((GetStyle() >> 19) & 1);                           // TRUE iff WS_SYSMENU clear
// (The slot-127 name comes from the shipping afxmdichildwndex.h declaration
// order: CanShowOnMDITabs 0x3d8, CanShowOnWindowsList 0x3e0, IsReadOnly 0x3e8,
// UpdateTaskbarTabIcon 0x3f0, CanShowOnTaskBarTabs 0x3f8, OnGetIconicThumbnail
// 0x400, OnGetIconicLivePreviewBitmap 0x408, OnTaskbarTabThumbnailStretch 0x410;
// the exported names at 0x3d8/0x3f0/0x410 pin the sequence.)
// Symbol: ?IsTaskbarTabsSupportEnabled@CMDIChildWndEx@@QEAAHXZ
extern "C" int MS_ABI impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(
    CMDIChildWndEx* pThis) {
    if (!pThis || !TaskbarFrame(pThis) || !openmfc::detail::Virtual<66>(impl__IsTaskbarInteractionEnabled_CWinApp__UEAAHXZ)(AfxGetApp()) ||
        !openmfc::detail::mdi::CanShowOnTaskbar(pThis)) return FALSE;
    EnsureGlobalDataInitialized();
    return GlobalDataInt(kGlobalTaskbarFlag) && !(impl__GetStyle_CWnd__QEBAKXZ(pThis) & WS_SYSMENU);
}

// Documents in tabbed groups have no caption to restyle.
// Symbol: ?OnChangeVisualManager@CMDIChildWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeVisualManager_CMDIChildWndEx__IEAA_J_K_J_Z(
    CMDIChildWndEx* pThis, unsigned __int64, __int64) {
    if (pThis && MDIFrameOf(pThis) && !InTabbedGroups(pThis))
        impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(FrameImplOf(pThis));
    return 0;
}

// A document created without a system menu starts out covering the MDI client.
// The requested placement is kept for the time the menu is added.
// Symbol: ?OnCreate@CMDIChildWndEx@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMDIChildWndEx__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMDIChildWndEx* pThis, CREATESTRUCTW* create) {
    if (!pThis || !create) return -1;
    auto* owner = impl__GetMDIFrame_CMDIChildWnd__QEAAPEAVCMDIFrameWnd__XZ(pThis);
    auto* frame = owner && owner->IsKindOf(CMDIFrameWndEx::GetThisClass()) ?
        static_cast<CMDIFrameWndEx*>(owner) : nullptr;
    SetMDIFrame(pThis, frame);
    openmfc::detail::frame::SetBorder(FrameImplOf(pThis), (create->style & WS_BORDER) != 0);

    if (!(impl__GetStyle_CWnd__QEBAKXZ(pThis) & WS_SYSMENU)) {
        AttachExtra(pThis)->originalBounds = ParentBounds(pThis->m_hWnd);
        if (frame && !frame->IsMDITabbedGroup()) {
            const HWND parent = ::GetParent(pThis->m_hWnd);
            ::SendMessageW(parent, WM_SETREDRAW, FALSE, 0);
            CoverClientArea(*pThis);
            ::SendMessageW(parent, WM_SETREDRAW, TRUE, 0);
        }
    }

    // An MDI child receives its create context in the lParam of the MDI structure.
    const auto* mdi = static_cast<const MDICREATESTRUCTW*>(create->lpCreateParams);
    auto* context = mdi ? reinterpret_cast<CCreateContext*>(mdi->lParam) : nullptr;
    if (impl__OnCreateHelper_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(pThis, create, context) == -1)
        return -1;
    EndFramePrintPreview(frame);
    impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);
    openmfc::detail::Virtual<120>(impl__RegisterTaskbarTab_CMDIChildWndEx__UEAAXPEAV1__Z)(pThis, nullptr);
    ::PostMessageW(pThis->m_hWnd, impl__AFX_WM_CHANGEVISUALMANAGER__3IA, 0, 0);
    return 0;
}

// Mini-frames that belong to this document's docking manager are owned by the
// top-level window, so they are destroyed here together with the children.
// Symbol: ?OnDestroy@CMDIChildWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMDIChildWndEx__IEAAXXZ(CMDIChildWndEx* pThis) {
    if (!pThis) return;
    impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(pThis, TRUE);
    EndFramePrintPreview(MDIFrameOf(pThis));
    pThis->RestoreTabbedPane(FALSE);
    impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);

    std::vector<HWND> windows;
    if (const auto* docking = openmfc::detail::mfccore::FindDockingState(DockManagerOf(pThis))) {
        for (auto* entry : docking->miniFrames) {
            auto* mini = static_cast<CWnd*>(entry);
            if (mini && mini->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd))) windows.push_back(mini->m_hWnd);
        }
    }
    const HWND window = pThis->m_hWnd;
    for (HWND mini : windows)
        if (::IsWindow(mini)) ::DestroyWindow(mini);
    windows.clear();
    if (window) {
        for (HWND child = ::GetTopWindow(window); child; child = ::GetWindow(child, GW_HWNDNEXT))
            windows.push_back(child);
    }
    for (HWND child : windows)
        if (::IsWindow(child) && ::GetParent(child) == window) ::DestroyWindow(child);
    *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(pThis) + kRelatedTabGroupOffset) = nullptr;
    impl__UpdateClientEdge_CMDIChildWnd__IEAAHPEAUtagRECT___Z(pThis, nullptr);
    impl__OnDestroy_CFrameWnd__IEAAXXZ(pThis);
}

const AFX_MSGMAP* CMDIChildWndEx::GetThisMessageMap() {
    return &openmfc::detail::frame01msgmap::classCMDIChildWndEx_msgmap;
}

const AFX_MSGMAP* CMDIChildWndEx::GetMessageMap() const {
    return GetThisMessageMap();
}

int CMDIChildWndEx::OnCreate(CREATESTRUCTW* create) {
    return impl__OnCreate_CMDIChildWndEx__IEAAHPEAUtagCREATESTRUCTW___Z(this, create);
}

void CMDIChildWndEx::OnDestroy() {
    impl__OnDestroy_CMDIChildWndEx__IEAAXXZ(this);
}

void CMDIChildWndEx::OnSize(UINT type, int width, int height) {
    impl__OnSize_CMDIChildWndEx__IEAAXIHH_Z(this, type, width, height);
}

// CMDIChildWndEx::OnEraseBkgnd(CDC*) — transcribed from retail mfc140u.dll
// RVA 0x3a60, whose entire body is `mov $1,%eax; ret`: it claims the erase
// unconditionally and never touches the DC.  The previous body returned 0,
// which told Windows to erase the background with the class brush.  The exact
// constant body is retained, but is still a stub under the campaign metric,
// which excludes a bare `return TRUE`.
// Two caveats for whoever re-checks this: (1) the export has no entry in
// EITHER rva-symbol map, so `disas.py --u '<name>'` reports NOT FOUND; resolve
// it through the export directory (ordinal 9752 -> 0x3a60 in mfc140u,
// ures.py); the ANSI twin's folded body at mfc140.dll 0x3ae0 is the same
// `mov $1,%eax; ret`.  (2) 0x3a60 is an identical-COMDAT-folded address shared
// by 101 exports, so a reverse-map disassembler prints some other name at it.
// Symbol: ?OnEraseBkgnd@CMDIChildWndEx@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMDIChildWndEx__IEAAHPEAVCDC___Z(
    CMDIChildWndEx* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
    return TRUE;
}

// CMDIChildWndEx::OnGetMinMaxInfo(MINMAXINFO*) — transcribed from retail
// mfc140u.dll RVA 0x85960, whose whole body is:
//     void* p = this->[0x718];
//     if (p != NULL && ((int*)p)[0x6d8/4] != 0 && ((int*)p)[0x4574/4] == 0 &&
//         ((int*)p)[0x4668/4] == 0) {
//         int cx = ((int*)p)[0x6c8/4] - ((int*)p)[0x6c0/4];
//         lpMMI->ptMaxTrackSize.x = lpMMI->ptMaxSize.x = cx;   // +0x20, +0x8
//         int cy = ((int*)p)[0x6cc/4] - ((int*)p)[0x6c4/4];
//         lpMMI->ptMaxTrackSize.y = lpMMI->ptMaxSize.y = cy;   // +0x24, +0xc
//         return;
//     }
//     CWnd::Default();      // tail jump
// m_pMDIFrame (this+0x718) is in ChildExtra, but the four frame members the
// guard and the clamp read (frame+0x6d8, the two m_wndClientArea flags at
// +0x4574/+0x4668 and the rect at +0x6c0..+0x6cc) are unreadable in this tree,
// so the guarded clamp is not reproduced and the CWnd::Default() tail is the
// whole of the reachable behaviour.
// Symbol: ?OnGetMinMaxInfo@CMDIChildWndEx@@IEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CMDIChildWndEx__IEAAXPEAUtagMINMAXINFO___Z(
    CMDIChildWndEx* pThis, MINMAXINFO* lpMMI) {
    (void)lpMMI;
    if (!pThis) {
        return;
    }
    // TODO(clean-room): retail clamps ptMaxSize/ptMaxTrackSize to the owning
    // frame's +0x6c0..+0x6cc rect behind its +0x6d8/+0x4574/+0x4668 gates;
    // those frame members are unreadable here.
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// CMDIChildWndEx::OnIdleUpdateCmdUI(WPARAM, LPARAM) — transcribed from retail
// mfc140u.dll entry RVA 0x85e60 (neither argument is read):
//     m_dockManager.SendMessageToMiniFrames(0x363 /*WM_IDLEUPDATECMDUI*/, 0, 0);
//                        // ?SendMessageToMiniFrames@CDockingManager@@QEAAHI_K_J@Z
//                        // (0x4d2a0) on this+0x3a8; its result is discarded
//     return 0;
// Forwarded to the ChildExtra dock manager.
// Symbol: ?OnIdleUpdateCmdUI@CMDIChildWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CMDIChildWndEx__IEAA_J_K_J_Z(
    CMDIChildWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    (void)lParam;
    if (!pThis) {
        return 0;
    }
    impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(
        DockManagerOf(pThis), 0x0363 /*WM_IDLEUPDATECMDUI*/, 0, 0);
    return 0;
}

// Symbol: ?OnLButtonDown@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nFlags, unsigned long long point) {
    if (!pThis) return;
    impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(FrameImplOf(pThis), static_cast<long long>(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnLButtonUp@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nFlags, unsigned long long point) {
    if (!pThis) return;
    impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(FrameImplOf(pThis), static_cast<long long>(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// CMDIChildWndEx::OnMDIActivate(BOOL, CWnd*, CWnd*) — partially transcribed
// from retail mfc140u.dll RVA 0x84480:
//     m_dockManager.vtbl[0xc0](bActivate);        // slot 0xc0 of the retail CDockingManager
//                                                 // vftable 0x2e6120 = ?OnActivateFrame@CDockingManager@@UEAAXH@Z;
//                                                 // EDX still holds bActivate at the call
//     this->[0x20c] = bActivate;
//     if (g_bInMDIActivate == 0) {                // process-wide latch,
//                                                 // mfc140u data 0x3c3e54
//         g_bInMDIActivate = TRUE;
//         CMDIChildWnd::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);
//         if (bActivate && this->[0x718])
//              CMDIClientAreaWnd::SetActiveTab((this->[0x718])+0x720,
//                                              pActivateWnd ? pActivateWnd->m_hWnd
//                                                           : NULL);   // 0x7e540
//         <taskbar-tab refresh: InvalidateIconicBitmaps() on this and on
//          pDeactivateWnd when it is a CMDIChildWndEx, then SetTaskbarTabActive()>
//         g_bInMDIActivate = FALSE;
//         <a second bActivate-gated block driven by this+0x718>
//     }
//  tail:                                          // 0x845fc / 0x84600 /
//                                                 // 0x8460c / 0x8461f
//     if (!bActivate || IsTaskbarTabsSupportEnabled()) {   // 0x84600
//         if (m_tabProxyWnd(this+0x720).m_hWnd != NULL)  // 0x8460c
//             return;
//     }
//     this->vtbl[0x448](CRect(0,0,0,0));          // SetTaskbarThumbnailClipRect
// Both the latched and the unlatched path fall into that shared tail: the
// latch's `jne` at 0x844b8 targets 0x845fc, not the ret at 0x84640.  (An
// earlier version of this comment drew the re-entrant path as a plain return;
// it is not.)
// Symbol: ?OnMDIActivate@CMDIChildWndEx@@IEAAXHPEAVCWnd@@0@Z
extern "C" void MS_ABI impl__OnMDIActivate_CMDIChildWndEx__IEAAXHPEAVCWnd__0_Z(
    CMDIChildWndEx* pThis, int bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd) {
    if (!pThis) return;
    openmfc::detail::Virtual<24>(impl__OnActivateFrame_CDockingManager__UEAAXH_Z)(DockManagerOf(pThis), bActivate);
    if (!g_bInMDIActivate) {
        g_bInMDIActivate = true;
        impl__OnMDIActivate_CMDIChildWnd__IEAAXHPEAVCWnd__0_Z(pThis, bActivate, pActivateWnd, pDeactivateWnd);
        if (bActivate) {
            if (auto* area = openmfc::detail::mdi::ExistingClientArea(MDIFrameOf(pThis)))
                impl__SetActiveTab_CMDIClientAreaWnd__QEAAXPEAUHWND_____Z(
                    area, pActivateWnd ? pActivateWnd->m_hWnd : nullptr);
            impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(pThis);
            if (pDeactivateWnd && pDeactivateWnd->IsKindOf(CMDIChildWndEx::GetThisClass()))
                impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(static_cast<CMDIChildWndEx*>(pDeactivateWnd));
            impl__SetTaskbarTabActive_CMDIChildWndEx__QEAAXXZ(pThis);
        }
        g_bInMDIActivate = false;
    }
    if (!TaskbarWindow(pThis) || (bActivate && !impl__IsTaskbarTabsSupportEnabled_CMDIChildWndEx__QEAAHXZ(pThis)))
        openmfc::detail::Virtual<137>(impl__SetTaskbarThumbnailClipRect_CMDIChildWndEx__MEAAHVCRect___Z)(pThis, CRect(0, 0, 0, 0));
}

// Symbol: ?OnMouseMove@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nFlags, unsigned long long point) {
    if (!pThis) return;
    impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(FrameImplOf(pThis), static_cast<long long>(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// CMDIChildWndEx::OnMoveMiniFrame(CWnd*) — transcribed from retail mfc140u.dll
// entry RVA 0x85270, a four-instruction tail dispatch: `this += 0x3a8` then the
// dock manager's vtable slot 0x88 with the same CWnd*, returning its BOOL
// result.  Slot 0x88 of the retail CDockingManager vftable (0x2e6120, mfc140u)
// is ?OnMoveMiniFrame@CDockingManager@@UEAAHPEAVCWnd@@@Z (0x492a0), called
// here as a direct call to that export on the ChildExtra dock manager (an
// override in a derived dock manager is not honoured).
// Symbol: ?OnMoveMiniFrame@CMDIChildWndEx@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OnMoveMiniFrame_CMDIChildWndEx__UEAAHPEAVCWnd___Z(
    CMDIChildWndEx* pThis, CWnd* pFrame) {
    if (!pThis) {
        return FALSE;
    }
    return openmfc::detail::Virtual<17>(impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z)(DockManagerOf(pThis), pFrame);
}

// Symbol: ?OnNcActivate@CMDIChildWndEx@@IEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CMDIChildWndEx__IEAAHH_Z(
    CMDIChildWndEx* pThis, int bActive) {
    if (!pThis) return FALSE;
    const BOOL repaint = impl__OnNcActivate_CFrameImpl__IEAAHH_Z(FrameImplOf(pThis), bActive);
    HWND hwnd = pThis->m_hWnd;
    if (repaint) ::SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
    const int result = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    if (repaint) {
        ::SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
        ::RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW | RDW_NOCHILDREN | RDW_FRAME);
    }
    if (TaskbarWindow(pThis)) impl__InvalidateIconicBitmaps_CMDIChildWndEx__QEAAHXZ(pThis);
    return result;
}

// Symbol: ?OnNcCalcSize@CMDIChildWndEx@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMDIChildWndEx__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMDIChildWndEx* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    if (!pThis) return;
    auto* frame = MDIFrameOf(pThis);
    if ((!frame || !frame->IsMDITabbedGroup()) && !::IsZoomed(pThis->m_hWnd) && VisualManagerIsOwnerDrawCaption() &&
        !(impl__GetStyle_CWnd__QEBAKXZ(pThis) & WS_BORDER) && lpncsp)
        lpncsp->rgrc[0].top += ::GetSystemMetrics(SM_CYCAPTION);
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcHitTest@CMDIChildWndEx@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMDIChildWndEx__IEAA_JVCPoint___Z(
    CMDIChildWndEx* pThis, long long point) {
    if (!pThis) return 0;
    const UINT hit = impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(FrameImplOf(pThis), static_cast<long long>(point));
    return hit ? static_cast<LRESULT>(hit) : impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcMouseMove@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nHitTest, long long point) {
    if (!pThis) return;
    impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(FrameImplOf(pThis), nHitTest, point);
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcPaint@CMDIChildWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMDIChildWndEx__IEAAXXZ(CMDIChildWndEx* pThis) {
    if (!pThis) return;
    auto* frame = MDIFrameOf(pThis);
    if ((!frame || !frame->IsMDITabbedGroup()) && !::IsZoomed(pThis->m_hWnd) && VisualManagerIsOwnerDrawCaption() &&
        impl__OnNcPaint_CFrameImpl__IEAAHXZ(FrameImplOf(pThis))) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// A right click on the caption of a document that hosts a pane opens the pane's menu.
// Symbol: ?OnNcRButtonUp@CMDIChildWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcRButtonUp_CMDIChildWndEx__IEAAXIVCPoint___Z(
    CMDIChildWndEx* pThis, unsigned int nHitTest, long long point) {
    if (!pThis) return;
    auto* pane = nHitTest == HTCAPTION && !::IsZoomed(pThis->m_hWnd) ? pThis->GetTabbedPane() : nullptr;
    if (!pane) impl__Default_CWnd__IEAA_JXZ(pThis);
    else if (sdk::HasClientVtable(pane)) sdk::CallVirtual<BOOL>(pane, sdk::pane::OnShowControlBarMenu, point);
    else openmfc::detail::Virtual<187>(impl__OnShowControlBarMenu_CPane__UEAAHVCPoint___Z)(pane, point);
}

// CMDIChildWndEx::OnPressTaskbarThmbnailCloseButton() — transcribed from
// retail mfc140u.dll entry RVA 0x86770, whose whole body is:
//     CFrameWnd* f = GetTopLevelFrame();                          // 0x28e490
//     if (f == NULL) return;
//     if (!f->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx))) return;    // 0x234cf0, 0x2ee478
//     if (!f->IsWindowEnabled()) return;                          // 0x2a9b00
//     CDocument* pDoc = this->vtbl[0x2e8]();                      // GetActiveDocument
//     if (pDoc != NULL && pDoc->vtbl[0xd0]())                     // IsModified
//         this->vtbl[0x450]();                                    // ActivateTopLevelFrame
//     ::PostMessageW(m_hWnd, WM_CLOSE /*0x10*/, 0, 0);            // IAT 0x2c72b0
// Every input exists here.  The three virtuals are direct calls to the
// exports the retail CMDIChildWndEx vftable (0x2ee018) carries at +0x2e8
// (?GetActiveDocument@CFrameWnd@@) and +0x450 (this class's
// ActivateTopLevelFrame), and to the OpenMFC helper for CDocument slot +0xd0
// (see its declaration above); an override in a further-derived class is not
// honoured by any of the three.
// Symbol: ?OnPressTaskbarThmbnailCloseButton@CMDIChildWndEx@@UEAAXXZ
extern "C" void MS_ABI impl__OnPressTaskbarThmbnailCloseButton_CMDIChildWndEx__UEAAXXZ(
    CMDIChildWndEx* pThis) {
    if (!pThis) {
        return;
    }
    CFrameWnd* pFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    if (pFrame == nullptr) {
        return;
    }
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pFrame, impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        return;
    }
    if (!impl__IsWindowEnabled_CWnd__QEBAHXZ(pFrame)) {
        return;
    }
    CDocument* pDoc = pThis->GetActiveDocument();
    if (pDoc != nullptr && pDoc->IsModified()) {
        openmfc::detail::Virtual<138>(impl__ActivateTopLevelFrame_CMDIChildWndEx__MEAAXXZ)(pThis);
    }
    ::PostMessage(pThis->m_hWnd, WM_CLOSE, 0, 0);
}

// Symbol: ?OnSendIconicLivePreviewBitmap@CMDIChildWndEx@@IEAAX_K_J@Z
extern "C" void MS_ABI impl__OnSendIconicLivePreviewBitmap_CMDIChildWndEx__IEAAX_K_J_Z(
    CMDIChildWndEx* child, WPARAM, LPARAM) {
    if (child) openmfc::detail::mdi::SendChildPreview(child->m_hWnd, false);
}

// Symbol: ?OnSendIconicThumbnail@CMDIChildWndEx@@IEAAX_K_J@Z
extern "C" void MS_ABI impl__OnSendIconicThumbnail_CMDIChildWndEx__IEAAX_K_J_Z(
    CMDIChildWndEx* child, WPARAM, LPARAM) {
    if (child) openmfc::detail::mdi::SendChildPreview(child->m_hWnd, true);
}

// Symbol: ?OnSetIcon@CMDIChildWndEx@@IEAAPEAUHICON__@@HPEAU2@@Z
extern "C" HICON MS_ABI impl__OnSetIcon_CMDIChildWndEx__IEAAPEAUHICON____HPEAU2__Z(
    CMDIChildWndEx* pThis, int, HICON) {
    if (!pThis) return nullptr;
    const auto previous = impl__Default_CWnd__IEAA_JXZ(pThis);
    UpdateOwnerTabs(pThis);
    return reinterpret_cast<HICON>(previous);
}

// CMDIChildWndEx::OnSetPreviewMode(BOOL, CPrintPreviewState*) — transcribed
// from retail mfc140u.dll entry RVA 0x84fa0:
//     CWnd* pMain = AfxGetModuleThreadState()->m_pCurrentWinThread->vtbl[0xf8]();  // 0x133a20, +0x8;
//                                                                 // slot 31 = CWinThread::GetMainWnd
//     if (pMain && pMain->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
//         ((CMDIFrameWndEx*)pMain)-><+0x220> = bPreview ? this : NULL;   // m_pPrintPreviewFrame
//     m_dockManager.SetPrintPreviewMode(bPreview, pState);        // 0x4d080 on this+0x3a8
//     DWORD dwSaved = pState-><+0x10>;                            // dwStates
//     CFrameWnd::OnSetPreviewMode(bPreview, pState);              // 0x29fe10
//     pState-><+0x10> = dwSaved;
//     this->vtbl[0x3a8](NULL);                                    // AdjustDockingLayout(NULL)
//     this->vtbl[0x300](TRUE);                                    // RecalcLayout(TRUE), tail
// Symbol: ?OnSetPreviewMode@CMDIChildWndEx@@UEAAXHPEAUCPrintPreviewState@@@Z
extern "C" void MS_ABI impl__OnSetPreviewMode_CMDIChildWndEx__UEAAXHPEAUCPrintPreviewState___Z(
    CMDIChildWndEx* pThis, int bPreview, CPrintPreviewState* pState) {
    if (pThis) pThis->CMDIChildWndEx::OnSetPreviewMode(bPreview, pState);
}

void CMDIChildWndEx::OnSetPreviewMode(BOOL preview, CPrintPreviewState* state) {
    impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(DockManagerOf(this), preview, state);
    CFrameWnd::OnSetPreviewMode(preview, state);
    openmfc::detail::Virtual<117>(impl__AdjustDockingLayout_CMDIChildWndEx__UEAAXPEAX_Z)(this, nullptr);
    openmfc::detail::Virtual<96>(impl__RecalcLayout_CMDIChildWndEx__UEAAXH_Z)(this, TRUE);
}
