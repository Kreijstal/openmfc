// COleIPFrameWndEx — OpenMFC implementation.
// Sources: olecore.cpp
//
// Exports that cite an RVA below were decoded from the retail MFC exports; the
// others follow the SDK headers, the documentation and tests/test_ole_ip_frames.cpp.
// Legacy unqualified address references in the transcriptions below refer to
// mfc140.dll (ANSI twin), whose function bodies match mfc140u.dll; they are not
// mfc140u RVAs/addresses unless explicitly tagged as such.
//
// Retail layout facts established from ??0COleIPFrameWndEx@@IEAA@XZ (mfc140u
// RVA 0x95f50) and ?CreateObject@COleIPFrameWndEx@@SAPEAVCObject@@XZ (mfc140u
// RVA 0x95f00):
//   * operator new is called with 0x790 == 1936 bytes, which is exactly the
//     m_nObjectSize recorded for classCOleIPFrameWndEx in
//     phase4/src/core/ole/RuntimeClasses.cpp.
//   * the base COleIPFrameWnd constructor is called with %rcx unchanged, and
//     COleIPFrameWnd's own constructor (mfc140u RVA 0x25d010) in turn calls CFrameWnd's
//     with %rcx unchanged — so CFrameWnd, COleIPFrameWnd and COleIPFrameWndEx
//     all share offset 0.  That is what makes the base-class delegations below
//     legal: `this` may be handed straight to a CFrameWnd/CWnd impl_ thunk.
//
// The native object is FeaturePackInPlaceFrame (detail/OleFeaturePackSupport.h),
// shared with COleDocIPFrameWndEx.  Its virtual overrides and message handlers
// live in this file; the exports of both classes forward to them.  The members
// between the base and the CFrameImpl (context help flag, previous top-level
// frame) follow the SDK headers and are viewed through IPFrameMembers.

#define OPENMFC_APPCORE_IMPL

#include "detail/MenuTearOffSupport.h"
#include "detail/OleFeaturePackSupport.h"
#include "detail/MfccoreSupport.h"

#include "detail/OlecoreSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <new>
#include <vector>
#include "detail/CbarcoreSupport.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

// ---- Feature Pack sub-objects of the retail in-place frame -----------------
// Both retail frames construct a CFrameImpl at this+0x298 and a
// CDockingManager at this+0x428 (??0COleIPFrameWndEx@@ mfc140u 0x95f50:
// `lea 0x298(%rbx),%rcx; mov %rbx,%rdx; call ??0CFrameImpl (0x61ef0)` and
// `lea 0x428(%rbx),%rcx; call ??0CDockingManager (0x46ef0)`).  The dock
// manager is the real m_dockManager of FeaturePackInPlaceFrame; OpenMFC's
// CFrameImpl is an address-keyed token (core/frame/CFrameImpl.cpp), so the
// token is this+0x298, inside the frame's otherwise unused m_frameStorage.
extern "C" void MS_ABI impl__OnCloseFrame_CFrameImpl__IEAAXXZ(void*);
extern "C" void* MS_ABI impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(void* pThis, CFrameWnd* pFrame);
extern "C" void MS_ABI impl___1CFrameImpl__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__DeleteToolBar_CFrameImpl__IEAAHPEAVCMFCToolBar___Z(void* pThis, void* pToolBar);
extern "C" int MS_ABI impl__OnShowPopupMenu_CFrameImpl__IEAAHPEAVCMFCPopupMenu__PEAVCFrameWnd___Z(
    void* pThis, void* pPopupMenu, CFrameWnd* pWnd);
extern "C" void MS_ABI openmfc_CFrameImpl_SetDockManager(void* pFrameImpl, CDockingManager* pDockManager);
extern "C" int MS_ABI impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(
    CDockingManager* pThis, CPane* pBarToDock, CPane* pBar);
extern "C" int MS_ABI impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z(CDockingManager* pThis, CWnd* pFrame);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager* pThis, CBasePane* pPane, int bDestroy, int bAdjustLayout, int bAutoHide,
    CBasePane* pBarReplacement);
extern "C" LRESULT MS_ABI impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z(CWnd*, UINT, WPARAM, LPARAM);
extern "C" void MS_ABI impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z(
    CMFCMenuBar* pThis, HMENU hMenu, int bDefaultMenu, int bForceUpdate);
// ?m_pActivePopupMenu@CMFCPopupMenu@@ (mfc140u 0x3be288), the global retail's
// OnClosePopupMenu compares against; CFrameImpl::OnShowPopupMenu writes it.
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" IMAGE_DOS_HEADER __ImageBase;

// CFrameImpl operations (core/frame/CFrameImpl.cpp) and Feature Pack globals.
extern "C" void MS_ABI openmfc_CFrameImpl_SetDefaultResourceID(void* pFrameImpl, UINT nIDDefaultResource);
extern "C" int MS_ABI impl__LoadLargeIconsState_CFrameImpl__IEAAHXZ(void* pThis);
extern "C" void MS_ABI impl__DeactivateMenu_CFrameImpl__IEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__OnMenuChar_CFrameImpl__IEAAHI_Z(void* pThis, unsigned int nChar);
extern "C" int MS_ABI impl__IsHelpKey_CFrameImpl__KAHPEAUtagMSG___Z(MSG* lpMsg);
extern "C" int MS_ABI impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(void* pThis, int nKey, int* pbProcessAccel);
extern "C" int MS_ABI impl__ProcessMouseMove_CFrameImpl__IEAAHUtagPOINT___Z(void* pThis, long long pt);
extern "C" int MS_ABI impl__ProcessMouseClick_CFrameImpl__IEAAHIUtagPOINT__PEAUHWND_____Z(
    void* pThis, unsigned int uiMsg, long long pt, HWND hwnd);
extern "C" void* MS_ABI impl__CreateNewToolBar_CFrameImpl__IEAAPEBVCMFCToolBar__PEB_W_Z(void* pThis, const wchar_t* lpszName);
extern "C" int MS_ABI impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(
    CDockingManager* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam);
extern "C" void MS_ABI impl__OnIdleUpdateCmdUI_COleCntrFrameWndEx__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__RecalcLayout_COleDocIPFrameWnd__MEAAXH_Z(void* pThis, int bNotify);
extern "C" int MS_ABI impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(CFrameWnd* pThis);
extern "C" void MS_ABI impl__SetHelpMode_CMFCToolBar__SAXH_Z(int bHelpMode);
extern "C" void MS_ABI impl__AddCommandUsage_CMFCToolBar__SAXI_Z(UINT nID);
extern "C" int MS_ABI impl__InvokeTool_CUserToolsManager__QEAAHI_Z(void* pThis, UINT nID);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ();
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;

namespace {
using IpfxFrame = openmfc::detail::olecore::FeaturePackInPlaceFrame;
constexpr std::size_t kIpfxOffFrameImpl = 0x298;
// OnClosePopupMenu (mfc140u 0x95514): `movl $0x0,0x770(%rcx)`, i.e. the
// retail dock manager's +0x348 (CFrameImpl::OnShowPopupMenu sets it to 1 after
// building the panes menu).  OpenMFC's CDockingManager is 0x90 bytes, so the
// dword lies in FeaturePackInPlaceFrame::m_managerPadding.
constexpr std::size_t kIpfxOffPanesMenuFlag = 0x770;
static_assert(offsetof(IpfxFrame, m_frameStorage) <= kIpfxOffFrameImpl &&
              kIpfxOffFrameImpl < offsetof(IpfxFrame, m_dockManager),
              "CFrameImpl token @+0x298 lies in the unused frame storage");
static_assert(offsetof(IpfxFrame, m_managerPadding) <= kIpfxOffPanesMenuFlag &&
              kIpfxOffPanesMenuFlag + sizeof(DWORD) <= offsetof(IpfxFrame, type_),
              "+0x770 lies in the dock manager padding");

void* IpfxFrameImpl(void* pThis) { return static_cast<unsigned char*>(pThis) + kIpfxOffFrameImpl; }
CDockingManager* IpfxDockManager(const void* pThis) {
    return &static_cast<IpfxFrame*>(const_cast<void*>(pThis))->m_dockManager;
}
void IpfxConstructFrameImpl(void* pThis) {
    impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(IpfxFrameImpl(pThis),
                                               static_cast<IpfxFrame*>(pThis));
}
// The vptr's home image tells an OpenMFC-built object (C++ vtable, retail slot
// indices do not apply) from a client-derived one (MSVC vtable laid out per the
// retail header) -- the test core/frame/CFrameImpl.cpp's IsOwnObject applies.
bool IpfxIsOwnObject(const void* pObject) {
    const void* vptr = *static_cast<const void* const*>(pObject);
    const unsigned char* base = reinterpret_cast<const unsigned char*>(&__ImageBase);
    const IMAGE_NT_HEADERS* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
        base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const unsigned char* p = static_cast<const unsigned char*>(vptr);
    return p >= base && p < base + nt->OptionalHeader.SizeOfImage;
}
template <typename Fn> Fn IpfxVSlot(const void* pObject, std::size_t byteOffset) {
    return reinterpret_cast<Fn>((*static_cast<void* const* const*>(pObject))[byteOffset / sizeof(void*)]);
}
CMFCMenuBar* IpfxMenuBar(void* pThis) {
    // CFrameImpl::m_pMenuBar (+0x110 of the impl == frame +0x3a8) lives in
    // FrameImplState::menuBar, written by CFrameImpl::SetMenuBar.
    using namespace openmfc::detail::cbarcore;
    std::lock_guard<std::mutex> lock(g_featurePackStateMutex);
    auto it = g_frameImplStates.find(reinterpret_cast<openmfc::detail::cbarcore::CFrameImpl*>(IpfxFrameImpl(pThis)));
    return it != g_frameImplStates.end() ? static_cast<CMFCMenuBar*>(it->second.menuBar) : nullptr;
}
}  // namespace

// Our own HMENU overload, called by the WPARAM/LPARAM handler (0x95260 -> 0x952a0).
extern "C" int MS_ABI impl__OnSetMenu_COleIPFrameWndEx__IEAAHPEAUHMENU_____Z(void* pThis, HMENU hMenu);

// The retail allocation for this class (0x790 bytes, see the header comment)
// must be able to hold the OpenMFC COleIPFrameWnd that the constructor below
// builds in it — impl___0COleIPFrameWndEx__IEAA_XZ forwards to
// impl___0COleIPFrameWnd__QEAA_XZ, which is a placement new at
// core/ole/Thunks.cpp:1158.
static_assert(sizeof(COleIPFrameWnd) <= 1936,
              "OpenMFC COleIPFrameWnd must fit the retail COleIPFrameWndEx allocation");

// ---- sibling impl_ exports we delegate to (defined in other phase4/src/*.cpp)
// COleIPFrameWnd (core/ole/Thunks.cpp, core/ole/COleIPFrameWnd.cpp)
extern "C" void* MS_ABI impl___0COleIPFrameWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__OnDestroy_COleIPFrameWnd__IEAAXXZ(void* pThis);
// CFrameWnd (core/frame/CFrameWnd.cpp, core/frame/Thunks.cpp)
extern "C" int MS_ABI impl__LoadFrame_CFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
    CFrameWnd* pThis, UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext);
extern "C" void MS_ABI impl__OnActivate_CFrameWnd__IEAAXIPEAVCWnd__H_Z(
    CFrameWnd* pThis, unsigned int nState, CWnd* pWndOther, int bMinimized);
extern "C" void MS_ABI impl__OnClose_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
extern "C" int MS_ABI impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CFrameWnd* pThis, UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
extern "C" int MS_ABI impl__OnCommand_CFrameWnd__MEAAH_K_J_Z(
    CFrameWnd* pThis, WPARAM wParam, LPARAM lParam);
extern "C" void MS_ABI impl__OnContextHelp_CFrameWnd__QEAAXXZ(CFrameWnd* pThis);
extern "C" __int64 MS_ABI impl__OnMenuChar_CFrameWnd__IEAA_JIIPEAVCMenu___Z(
    CFrameWnd* pThis, unsigned int nChar, unsigned int nFlags, CMenu* pMenu);
extern "C" void MS_ABI impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(
    CDockingManager*, int, CPrintPreviewState*);
extern "C" int MS_ABI impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(
    CFrameWnd* pThis, CREATESTRUCTW& cs);
extern "C" int MS_ABI impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(
    CFrameWnd* pThis, MSG* pMsg);
// CWnd (core/window/CWnd.cpp)
extern "C" void MS_ABI impl__HtmlHelpW_CWnd__UEAAX_KI_Z(
    CWnd* pThis, unsigned __int64 dwData, unsigned int nCmd);
extern "C" void MS_ABI impl__WinHelpW_CWnd__UEAAX_KI_Z(
    CWnd* pThis, unsigned __int64 dwData, unsigned int nCmd);
// MFC exception helper (phase4/src/detail/MfcExceptionsSupport.cpp:33; also
// declared in detail/MfcExceptionsSupport.h:842).
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
// CBasePane (featurepack/docking/CBasePane.cpp).  CBasePane is declared in
// openmfc/afxmfc.h, which this translation unit does not include; the pane is
// therefore carried as void* — ABI-identical for a pointer argument.  The same
// thunk (defined at featurepack/docking/CBasePane.cpp:29) is also forwarded to
// from featurepack/docking/CDockSite.cpp and CDockablePane.cpp, which declare
// it with a CBasePane* first parameter because they include afxmfc.h.
extern "C" void MS_ABI impl__ShowPane_CBasePane__UEAAXHHH_Z(
    void* pPane, int bShow, int bDelay, int bActivate);
// core/runtime/CObjectTypeChecks.cpp and core/ole/RuntimeClasses.cpp.
extern "C" BOOL MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleCntrFrameWndEx__SAPEAUCRuntimeClass__XZ();

namespace {
// GetContainerFrameWindow reads this slot directly (mfc140u shared-code entry
// RVA 0x95e70, disassembled as the COleDocIPFrameWndEx twin).  The matching
// m_pMainFrame offset is also pinned in COleIPFrameWnd.cpp's RetailIPFrameTail.
struct RetailCOleIPFrameWndExPrefix {
    unsigned char prefix[0x210];
    void* m_pMainFrame;
};
static_assert(offsetof(RetailCOleIPFrameWndExPrefix, m_pMainFrame) == 0x210,
              "retail COleIPFrameWnd::m_pMainFrame @+0x210");
static_assert(sizeof(RetailCOleIPFrameWndExPrefix) == 0x218,
              "retail COleIPFrameWnd prefix through m_pMainFrame");
}

extern "C" CBasePane* AFXAPI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
    CDockingManager*, UINT, int);

using openmfc::detail::olecore::FeaturePackInPlaceFrame;

namespace {
constexpr UINT viewToolbar = 0xe800;
constexpr UINT viewStatusBar = 0xe801;
constexpr UINT viewReBar = 0xe804;
}
extern "C" UINT impl__AFX_WM_CREATETOOLBAR__3IA;
extern "C" UINT impl__AFX_WM_DELETETOOLBAR__3IA;
extern "C" UINT impl__AFX_WM_TOOLBARMENU__3IA;
extern "C" __int64 MS_ABI impl__OnSetMenu_COleIPFrameWndEx__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnToolbarDelete_COleIPFrameWndEx__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);

LRESULT FeaturePackInPlaceFrame::OnSetMenuMessage(WPARAM menu, LPARAM windowMenu) {
    return impl__OnSetMenu_COleIPFrameWndEx__IEAA_J_K_J_Z(this, menu, windowMenu);
}
LRESULT FeaturePackInPlaceFrame::OnIdleUpdateMessage(WPARAM, LPARAM) { return HandleIdleUpdate(); }
LRESULT FeaturePackInPlaceFrame::OnCreateToolBarMessage(WPARAM, LPARAM name) {
    return HandleCreateToolBar(reinterpret_cast<LPCWSTR>(name));
}
LRESULT FeaturePackInPlaceFrame::OnDeleteToolBarMessage(WPARAM wParam, LPARAM toolBar) {
    return impl__OnToolbarDelete_COleIPFrameWndEx__IEAA_J_K_J_Z(this, wParam, toolBar);
}
LRESULT FeaturePackInPlaceFrame::OnToolBarMenuMessage(WPARAM, LPARAM) { return 1; }

BEGIN_MESSAGE_MAP(FeaturePackInPlaceFrame, COleIPFrameWnd)
    OPENMFC_MAP_ENTRY(WM_ACTIVATE, 0, 0, 0, AfxSig_ACTIVATE, &FeaturePackInPlaceFrame::HandleActivate)
    OPENMFC_MAP_ENTRY(WM_CLOSE, 0, 0, 0, AfxSig_v_v_v, &FeaturePackInPlaceFrame::HandleClose)
    OPENMFC_MAP_ENTRY(WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, &FeaturePackInPlaceFrame::HandleDestroy)
    OPENMFC_MAP_ENTRY(WM_MENUCHAR, 0, 0, 0, AfxSig_l_uu_M, &FeaturePackInPlaceFrame::HandleMenuChar)
    ON_MESSAGE(WM_MDISETMENU, &FeaturePackInPlaceFrame::OnSetMenuMessage)
    ON_MESSAGE(0x0363 /* WM_IDLEUPDATECMDUI */, &FeaturePackInPlaceFrame::OnIdleUpdateMessage)
    ON_REGISTERED_MESSAGE(impl__AFX_WM_CREATETOOLBAR__3IA, &FeaturePackInPlaceFrame::OnCreateToolBarMessage)
    ON_REGISTERED_MESSAGE(impl__AFX_WM_DELETETOOLBAR__3IA, &FeaturePackInPlaceFrame::OnDeleteToolBarMessage)
    ON_REGISTERED_MESSAGE(impl__AFX_WM_TOOLBARMENU__3IA, &FeaturePackInPlaceFrame::OnToolBarMenuMessage)
    ON_COMMAND_EX(viewToolbar, &FeaturePackInPlaceFrame::TogglePane)
    ON_UPDATE_COMMAND_UI(viewToolbar, &FeaturePackInPlaceFrame::UpdatePaneMenu)
    ON_COMMAND_EX(viewStatusBar, &FeaturePackInPlaceFrame::TogglePane)
    ON_UPDATE_COMMAND_UI(viewStatusBar, &FeaturePackInPlaceFrame::UpdatePaneMenu)
    ON_COMMAND_EX(viewReBar, &FeaturePackInPlaceFrame::TogglePane)
    ON_UPDATE_COMMAND_UI(viewReBar, &FeaturePackInPlaceFrame::UpdatePaneMenu)
END_MESSAGE_MAP()

CBasePane* openmfc::detail::olecore::FeaturePackInPlaceFrame::FindPane(UINT id) {
    return openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(&m_dockManager, id, TRUE);
}

BOOL openmfc::detail::olecore::FeaturePackInPlaceFrame::TogglePane(UINT id) {
    auto* pane = FindPane(id);
    if (!pane) return FALSE;
    const BOOL show = (::GetWindowLongW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE) == 0;
    openmfc::detail::Virtual<139>(impl__ShowPane_CBasePane__UEAAXHHH_Z)(pane, show, FALSE, FALSE);
    return TRUE;
}

void openmfc::detail::olecore::FeaturePackInPlaceFrame::UpdatePaneMenu(CCmdUI* command) {
    if (!command) return;
    if (auto* pane = FindPane(command->m_nID))
        command->SetCheck((::GetWindowLongW(pane->m_hWnd, GWL_STYLE) & WS_VISIBLE) != 0);
    else
        command->ContinueRouting();
}

extern "C" int AFXAPI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager*, CBasePane*, int, int, int);

// ---- behaviour shared by COleIPFrameWndEx and COleDocIPFrameWndEx ----------
// Member names and order come from afxoleipframewndex.h and
// afxoledocipframewndex.h.  The behaviour follows the documented CFrameWndEx
// handlers and was checked against the reference DLL with
// tests/test_ole_ip_frames.cpp.
namespace {
// Protected data that precedes m_Impl in a client's view of each class.
struct IPFrameMembers {          // COleIPFrameWndEx
    BOOL m_bIsTlbCustMode;
    BOOL m_bContextHelp;
    HMENU m_hmenuWindow;
    HWND m_hwndLastTopLevelFrame;
};
struct DocIPFrameMembers {       // COleDocIPFrameWndEx
    HMENU m_hmenuWindow;
    BOOL m_bContextHelp;
    HWND m_hwndLastTopLevelFrame;
};
static_assert(offsetof(IPFrameMembers, m_hwndLastTopLevelFrame) ==
              offsetof(DocIPFrameMembers, m_hwndLastTopLevelFrame));
static_assert(offsetof(IpfxFrame, m_frameStorage) + sizeof(IPFrameMembers) == kIpfxOffFrameImpl &&
              sizeof(DocIPFrameMembers) == sizeof(IPFrameMembers));

long long PackedPoint(POINT point) {
    long long value;
    static_assert(sizeof(value) == sizeof(point));
    std::memcpy(&value, &point, sizeof(value));
    return value;
}

CFrameWnd*& TopLevelFrame() {
    return reinterpret_cast<CFrameWnd*&>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
}
}  // namespace

FeaturePackInPlaceFrame::FeaturePackInPlaceFrame(CRuntimeClass* type) : m_dockManager(this), type_(type) {
    IpfxConstructFrameImpl(this);
    openmfc_CFrameImpl_SetDockManager(FrameImpl(), &m_dockManager);
}

FeaturePackInPlaceFrame::~FeaturePackInPlaceFrame() {
    // Never leave the global pointing at a frame that missed WM_DESTROY.
    RestoreTopLevelFrame();
    impl___1CFrameImpl__UEAA_XZ(FrameImpl());
}

void* FeaturePackInPlaceFrame::FrameImpl() { return IpfxFrameImpl(this); }

bool FeaturePackInPlaceFrame::IsDocFrame() const {
    return type_ == openmfc::detail::olecore::impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
}

BOOL& FeaturePackInPlaceFrame::ContextHelpFlag() {
    return IsDocFrame() ? reinterpret_cast<DocIPFrameMembers*>(m_frameStorage)->m_bContextHelp
                        : reinterpret_cast<IPFrameMembers*>(m_frameStorage)->m_bContextHelp;
}

HWND& FeaturePackInPlaceFrame::LastTopLevelFrame() {
    return reinterpret_cast<IPFrameMembers*>(m_frameStorage)->m_hwndLastTopLevelFrame;
}

void FeaturePackInPlaceFrame::RestoreTopLevelFrame() {
    if (TopLevelFrame() != this) return;
    auto* previous = static_cast<CWnd*>(CWnd::FromHandlePermanent(LastTopLevelFrame()));
    TopLevelFrame() = previous && previous != this && previous->IsKindOf(RUNTIME_CLASS(CFrameWnd))
        ? static_cast<CFrameWnd*>(previous) : nullptr;
}

void FeaturePackInPlaceFrame::CloseActivePopup() {
    if (auto* popup = CMFCPopupMenu::GetSafeActivePopupMenu())
        ::SendMessageW(popup->m_hWnd, WM_CLOSE, 0, 0);
}

COleCntrFrameWndEx* FeaturePackInPlaceFrame::ContainerFrame() {
    auto* container = reinterpret_cast<CObject*>(reinterpret_cast<RetailCOleIPFrameWndExPrefix*>(this)->m_pMainFrame);
    return container && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
               container, impl__GetThisClass_COleCntrFrameWndEx__SAPEAUCRuntimeClass__XZ())
        ? static_cast<COleCntrFrameWndEx*>(container) : nullptr;
}

BOOL FeaturePackInPlaceFrame::LoadFrame(UINT resource, DWORD style, CWnd* parent, CCreateContext* context) {
    openmfc_CFrameImpl_SetDefaultResourceID(FrameImpl(), resource);
    impl__LoadLargeIconsState_CFrameImpl__IEAAHXZ(FrameImpl());
    return impl__LoadFrame_CFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(this, resource, style, parent, context);
}

// The previously active frame is remembered so that nested in-place frames
// hand the top-level role back when they are deactivated.
void FeaturePackInPlaceFrame::HandleClose() {
    if (auto* impl = openmfc::detail::FindTearOffFrameImpl(this)) impl__OnCloseFrame_CFrameImpl__IEAAXXZ(impl);
    impl__OnClose_CFrameWnd__IEAAXXZ(this);
}

void FeaturePackInPlaceFrame::HandleActivate(UINT state, CWnd* other, BOOL minimized) {
    impl__OnActivate_CFrameWnd__IEAAXIPEAVCWnd__H_Z(this, state, other, minimized);
    if (state != WA_INACTIVE) {
        if (state == WA_CLICKACTIVE) ::UpdateWindow(m_hWnd);
        auto* previous = TopLevelFrame();
        LastTopLevelFrame() = previous ? previous->m_hWnd : nullptr;
        TopLevelFrame() = this;
        return;
    }
    // DeactivateMenu does nothing to the menu while toolbars are customized.
    impl__DeactivateMenu_CFrameImpl__IEAAXXZ(FrameImpl());
    CloseActivePopup();
    if (TopLevelFrame() != this) return;
    // Two activations in a row leave the frame as its own predecessor.
    if (LastTopLevelFrame() != m_hWnd) RestoreTopLevelFrame();
}

int FeaturePackInPlaceFrame::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) {
    if (impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(this, id, code, extra, info)) return TRUE;
    // A pane menu item carries the pane's identifier and toggles the pane. The
    // docking manager's ProcessPaneContextMenuCommand also reacts to update
    // notifications and leaves docked toolbars on screen, so toggle it here.
    return code == CN_COMMAND && TogglePane(id);
}

BOOL FeaturePackInPlaceFrame::OnCommand(WPARAM wParam, LPARAM lParam) {
    if (HIWORD(wParam) == 1) {   // the command came from an accelerator
        const UINT id = LOWORD(wParam);
        impl__AddCommandUsage_CMFCToolBar__SAXI_Z(id);
        if (impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(FrameImpl(), VK_ESCAPE, nullptr)) return TRUE;
        auto* tools = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
        if (tools && impl__InvokeTool_CUserToolsManager__QEAAHI_Z(tools, id)) return TRUE;
        // Handlers receive CN_COMMAND, not the accelerator marker, as the code.
        if (!lParam) wParam = MAKEWPARAM(id, CN_COMMAND);
    }
    return !impl__m_bCustomizeMode_CMFCToolBar__1HA &&
        impl__OnCommand_CFrameWnd__MEAAH_K_J_Z(this, wParam, lParam);
}

void FeaturePackInPlaceFrame::HandleContextHelp() {
    BOOL& active = ContextHelpFlag();
    active = TRUE;
    if (!m_retailMiddle.m_bHelpMode && impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(this))
        impl__SetHelpMode_CMFCToolBar__SAXH_Z(TRUE);
    impl__OnContextHelp_CFrameWnd__QEAAXXZ(this);
    if (!m_retailMiddle.m_bHelpMode) impl__SetHelpMode_CMFCToolBar__SAXH_Z(FALSE);
    active = FALSE;
}

void FeaturePackInPlaceFrame::WinHelpW(ULONG_PTR data, UINT command) {
    if (!data && ContextHelpFlag()) HandleContextHelp();
    else impl__WinHelpW_CWnd__UEAAX_KI_Z(this, data, command);
}

void FeaturePackInPlaceFrame::HtmlHelpW(ULONG_PTR data, UINT command) {
    if (!data && ContextHelpFlag()) HandleContextHelp();
    else impl__HtmlHelpW_CWnd__UEAAX_KI_Z(this, data, command);
}

void FeaturePackInPlaceFrame::HandleDestroy() {
    CloseActivePopup();
    RestoreTopLevelFrame();
    impl__DeactivateMenu_CFrameImpl__IEAAXXZ(FrameImpl());
    if (m_hAccelTable) {
        ::DestroyAcceleratorTable(m_hAccelTable);
        m_hAccelTable = nullptr;
    }
    // Panes go away one by one below, so stop laying out the remaining ones
    // (clients see this as CDockingManager::m_bEnableAdjustLayout == FALSE).
    openmfc::detail::mfccore::EnsureDockingState(&m_dockManager).lockUpdate = true;
    std::vector<HWND> children;
    for (HWND child = ::GetTopWindow(m_hWnd); child; child = ::GetWindow(child, GW_HWNDNEXT))
        children.push_back(child);
    for (HWND child : children)
        if (::IsWindow(child) && ::GetParent(child) == m_hWnd) ::DestroyWindow(child);
    impl__OnDestroy_COleIPFrameWnd__IEAAXXZ(this);
}

LRESULT FeaturePackInPlaceFrame::HandleIdleUpdate() {
    impl__OnIdleUpdateCmdUI_COleIPFrameWnd__IEAAXXZ(this);
    impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(&m_dockManager, 0x0363 /* WM_IDLEUPDATECMDUI */, 0, 0);
    if (auto* container = ContainerFrame()) impl__OnIdleUpdateCmdUI_COleCntrFrameWndEx__IEAAXXZ(container);
    return 0;
}

LRESULT FeaturePackInPlaceFrame::HandleMenuChar(UINT character, UINT flags, CMenu* menu) {
    if (impl__OnMenuChar_CFrameImpl__IEAAHI_Z(FrameImpl(), character)) return static_cast<LRESULT>(0xffff0002u);
    return impl__OnMenuChar_CFrameWnd__IEAA_JIIPEAVCMenu___Z(this, character, flags, menu);
}

LRESULT FeaturePackInPlaceFrame::HandleCreateToolBar(LPCWSTR name) {
    if (!name) impl__AfxThrowInvalidArgException__YAXXZ();
    return reinterpret_cast<LRESULT>(
        impl__CreateNewToolBar_CFrameImpl__IEAAPEBVCMFCToolBar__PEB_W_Z(FrameImpl(), name));
}

BOOL FeaturePackInPlaceFrame::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    // Client-area messages carry coordinates relative to their own window.
    const auto screenPoint = [message]() {
        POINT point{static_cast<short>(LOWORD(message->lParam)), static_cast<short>(HIWORD(message->lParam))};
        if (message->message >= WM_MOUSEFIRST && message->message <= WM_MOUSELAST)
            ::ClientToScreen(message->hwnd, &point);
        return PackedPoint(point);
    };
    switch (message->message) {
    case WM_KEYDOWN:
        if (!impl__IsHelpKey_CFrameImpl__KAHPEAUtagMSG___Z(message) &&
            impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(FrameImpl(), static_cast<int>(message->wParam), nullptr))
            return TRUE;
        break;
    case WM_MOUSEMOVE:
        if (impl__ProcessMouseMove_CFrameImpl__IEAAHUtagPOINT___Z(FrameImpl(), screenPoint())) return TRUE;
        break;
    case WM_NCLBUTTONDOWN: case WM_NCLBUTTONUP:
    case WM_NCRBUTTONDOWN: case WM_NCRBUTTONUP:
    case WM_NCMBUTTONDOWN: case WM_NCMBUTTONUP:
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_RBUTTONDBLCLK:
    case WM_MBUTTONDOWN: case WM_MBUTTONUP: case WM_MBUTTONDBLCLK:
        if (impl__ProcessMouseClick_CFrameImpl__IEAAHIUtagPOINT__PEAUHWND_____Z(
                FrameImpl(), message->message, screenPoint(), message->hwnd)) return TRUE;
        // Closing a popup can destroy the window the click was meant for.
        if (!::IsWindow(message->hwnd)) return TRUE;
        break;
    }
    return impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(this, message);
}

void FeaturePackInPlaceFrame::RecalcLayout(BOOL notify) {
    if (!m_hWnd) return;
    if (IsDocFrame()) impl__RecalcLayout_COleDocIPFrameWnd__MEAAXH_Z(this, notify);
    else COleIPFrameWnd::RecalcLayout(notify);
    if (m_retailTail.m_bInRecalcLayout) return;
    m_retailTail.m_bInRecalcLayout = TRUE;
    struct Reset {
        BOOL& flag;
        ~Reset() { flag = FALSE; }
    } reset{m_retailTail.m_bInRecalcLayout};

    m_dockManager.RecalcLayout();
    const auto& docking = openmfc::detail::mfccore::EnsureDockingState(&m_dockManager);
    if (docking.printPreviewMode && m_pViewActive &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            m_pViewActive, impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ())) {
        const RECT& bounds = docking.clientAreaBounds;
        ::SetWindowPos(m_pViewActive->m_hWnd, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                       bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

// Symbol: ?OnUpdatePaneMenu@COleIPFrameWndEx@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePaneMenu_COleIPFrameWndEx__IEAAXPEAVCCmdUI___Z(void* frame, CCmdUI* command) {
    if (frame) static_cast<FeaturePackInPlaceFrame*>(frame)->UpdatePaneMenu(command);
}

// Symbol: ??0COleIPFrameWndEx@@IEAA@XZ
extern "C" void* MS_ABI impl___0COleIPFrameWndEx__IEAA_XZ(void* storage) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::COleIPFrameWndEx);
    using namespace openmfc::detail::olecore;
    if (!storage) return nullptr;
    ::new (storage) FeaturePackInPlaceFrame(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ());
    return storage;
}

// Symbol: ??1COleIPFrameWndEx@@MEAA@XZ
extern "C" void* MS_ABI impl___1COleIPFrameWndEx__MEAA_XZ(void* pThis) {
    using openmfc::detail::olecore::FeaturePackInPlaceFrame;
    // The frame destructor releases the CFrameImpl before the dock manager.
    if (pThis) static_cast<FeaturePackInPlaceFrame*>(pThis)->FeaturePackInPlaceFrame::~FeaturePackInPlaceFrame();
    return pThis;
}

// COleIPFrameWndEx::AddDockSite() — ordinal 1842 resolves to mfc140u RVA
// 0x27d0 even though the name is absent from the RVA symbol map.  The ordinal
// entry disassembles to `ret $0` (the map labels the shared address as the
// similarly named CFrameWndEx entry), so retail's behavior is a no-op; keep
// this explicitly stub-shaped body rather than claiming a nontrivial method.
// Symbol: ?AddDockSite@COleIPFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__AddDockSite_COleIPFrameWndEx__QEAAXXZ(void* pThis) {
    (void)pThis;
}

// Symbol: ?AddPane@COleIPFrameWndEx@@QEAAHPEAVCBasePane@@H@Z
extern "C" int MS_ABI impl__AddPane_COleIPFrameWndEx__QEAAHPEAVCBasePane__H_Z(void* frame, CBasePane* pane, int select) {
    return frame && pane && impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
        &static_cast<FeaturePackInPlaceFrame*>(frame)->m_dockManager, pane, select, FALSE, FALSE);
}

// Symbol: ?AdjustDockingLayout@COleIPFrameWndEx@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__AdjustDockingLayout_COleIPFrameWndEx__UEAAXPEAX_Z(void* frame, void*) {
    if (frame) static_cast<FeaturePackInPlaceFrame*>(frame)->m_dockManager.RecalcLayout();
}

// Symbol: ?CreateObject@COleIPFrameWndEx@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_COleIPFrameWndEx__SAPEAVCObject__XZ() {
    using namespace openmfc::detail::olecore;
    return static_cast<CObject*>(impl___0COleIPFrameWndEx__IEAA_XZ(::operator new(sizeof(FeaturePackInPlaceFrame))));
}

// Symbol: ?DockPane@COleIPFrameWndEx@@QEAAXPEAVCBasePane@@IPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockPane_COleIPFrameWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(void* frame, CBasePane* pane, UINT id, LPCRECT bounds) {
    if (frame) static_cast<FeaturePackInPlaceFrame*>(frame)->m_dockManager.DockPane(pane, id, bounds);
}

// COleIPFrameWndEx::DockPaneLeftOf(CPane*, CPane*) -- mfc140u RVA 0x95be0 (one body shared
// by both in-place frame classes):
//     add $0x428,%rcx; jmp ?DockPaneLeftOf@CDockingManager@@ (0x48430)
// Symbol: ?DockPaneLeftOf@COleIPFrameWndEx@@QEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__DockPaneLeftOf_COleIPFrameWndEx__QEAAHPEAVCPane__0_Z(
    void* pThis, void* pBarToDock, void* pBar) {
    return impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(
        IpfxDockManager(pThis), static_cast<CPane*>(pBarToDock), static_cast<CPane*>(pBar));
}

// Symbol: ?EnableAutoHidePanes@COleIPFrameWndEx@@QEAAHK@Z
extern "C" BOOL MS_ABI impl__EnableAutoHidePanes_COleIPFrameWndEx__QEAAHK_Z(FeaturePackInPlaceFrame* frame, DWORD sides) {
    return frame && impl__EnableAutoHidePanes_CDockingManager__QEAAHK_Z(&frame->m_dockManager, sides);
}

// Symbol: ?EnableDocking@COleIPFrameWndEx@@QEAAHK@Z
extern "C" int MS_ABI impl__EnableDocking_COleIPFrameWndEx__QEAAHK_Z(void* frame, DWORD style) {
    return frame && static_cast<FeaturePackInPlaceFrame*>(frame)->m_dockManager.EnableDocking(style);
}

// COleIPFrameWndEx::GetContainerFrameWindow() — the exact export is at mfc140u
// RVA 0x95e70 (ordinal 5094; its code-folded map label is the
// COleDocIPFrameWndEx twin).  The ANSI exact-symbol entry is RVA 0x96430.
// Disassembly: p = this->[0x210]; return (p &&
// p->IsKindOf(&classCOleCntrFrameWndEx)) ? p : nullptr.
// The local overlay above pins +0x210, and both the IsKindOf call and runtime
// class getter are invoked through their verified impl__ thunks.
// Symbol: ?GetContainerFrameWindow@COleIPFrameWndEx@@QEAAPEAVCOleCntrFrameWndEx@@XZ
extern "C" void* MS_ABI impl__GetContainerFrameWindow_COleIPFrameWndEx__QEAAPEAVCOleCntrFrameWndEx__XZ(void* pThis) {
    void* pContainer = reinterpret_cast<RetailCOleIPFrameWndExPrefix*>(pThis)->m_pMainFrame;
    if (pContainer == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(pContainer),
            impl__GetThisClass_COleCntrFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        return nullptr;
    }
    return pContainer;
}

// Symbol: ?GetPane@COleIPFrameWndEx@@QEAAPEAVCBasePane@@I@Z
extern "C" void* MS_ABI impl__GetPane_COleIPFrameWndEx__QEAAPEAVCBasePane__I_Z(void* frame, UINT id) {
    return frame ? static_cast<FeaturePackInPlaceFrame*>(frame)->FindPane(id) : nullptr;
}

// HtmlHelp with no data while OnContextHelp is running continues context help;
// every other request goes to CWnd::HtmlHelp.
// Symbol: ?HtmlHelpW@COleIPFrameWndEx@@MEAAX_KI@Z
extern "C" void MS_ABI impl__HtmlHelpW_COleIPFrameWndEx__MEAAX_KI_Z(
    FeaturePackInPlaceFrame* pThis, unsigned __int64 dwData, unsigned int nCmd) {
    if (pThis) pThis->FeaturePackInPlaceFrame::HtmlHelpW(dwData, nCmd);
}

// Symbol: ?InsertPane@COleIPFrameWndEx@@QEAAHPEAVCBasePane@@0H@Z
extern "C" int MS_ABI impl__InsertPane_COleIPFrameWndEx__QEAAHPEAVCBasePane__0H_Z(
    FeaturePackInPlaceFrame* frame, CBasePane* pane, CBasePane* target, BOOL after) {
    return frame && openmfc::detail::olecore::impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
        &frame->m_dockManager, pane, target, after);
}

// Symbol: ?IsPointNearDockSite@COleIPFrameWndEx@@QEBAHVCPoint@@AEAKAEAH@Z
extern "C" BOOL MS_ABI impl__IsPointNearDockSite_COleIPFrameWndEx__QEBAHVCPoint__AEAKAEAH_Z(
    const FeaturePackInPlaceFrame* frame, CPoint point, DWORD* alignment, BOOL* outerEdge) {
    return impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(
        frame ? &frame->m_dockManager : nullptr, point, alignment, outerEdge);
}

// Records the default resource, restores the toolbar icon size and loads the
// frame as CFrameWnd does.
// Symbol: ?LoadFrame@COleIPFrameWndEx@@UEAAHIKPEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__LoadFrame_COleIPFrameWndEx__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
    FeaturePackInPlaceFrame* pThis, unsigned int nIDResource, unsigned long dwDefaultStyle,
    CWnd* pParentWnd, CCreateContext* pContext) {
    return pThis && pThis->FeaturePackInPlaceFrame::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext);
}

// Activation makes the frame the Feature Pack top-level frame. Deactivation
// closes an open menu and restores the previous one.
// Symbol: ?OnActivate@COleIPFrameWndEx@@IEAAXIPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnActivate_COleIPFrameWndEx__IEAAXIPEAVCWnd__H_Z(
    FeaturePackInPlaceFrame* pThis, unsigned int nState, CWnd* pWndOther, int bMinimized) {
    if (pThis) pThis->HandleActivate(nState, pWndOther, bMinimized);
}

// Symbol: ?OnClose@COleIPFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_COleIPFrameWndEx__IEAAXXZ(
    FeaturePackInPlaceFrame* pThis) {
    if (pThis) pThis->HandleClose();
}

// COleIPFrameWndEx::OnClosePopupMenu(CMFCPopupMenu*) -- mfc140u RVA 0x95500 (shared body),
// transcribed in full:
//     if (CMFCPopupMenu::m_pActivePopupMenu == pMenuPopup)       // 0x3be288
//         CMFCPopupMenu::m_pActivePopupMenu = NULL;
//     this->[0x770] = 0;                     // dock manager +0x348, see the helper notes
// Symbol: ?OnClosePopupMenu@COleIPFrameWndEx@@UEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__OnClosePopupMenu_COleIPFrameWndEx__UEAAXPEAVCMFCPopupMenu___Z(
    void* pThis, void* pMenuPopup) {
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA == pMenuPopup)
        impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA = nullptr;
    *reinterpret_cast<DWORD*>(static_cast<unsigned char*>(pThis) + kIpfxOffPanesMenuFlag) = 0;
}

// Commands the frame does not handle go to the pane context menu.
// Symbol: ?OnCmdMsg@COleIPFrameWndEx@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_COleIPFrameWndEx__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    FeaturePackInPlaceFrame* pThis, unsigned int nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    return pThis && pThis->FeaturePackInPlaceFrame::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

// An accelerator first dismisses an open popup menu and may name a user tool.
// Commands are not dispatched while toolbars are being customized.
// Symbol: ?OnCommand@COleIPFrameWndEx@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_COleIPFrameWndEx__MEAAH_K_J_Z(
    FeaturePackInPlaceFrame* pThis, unsigned __int64 wParam, __int64 lParam) {
    return pThis && pThis->FeaturePackInPlaceFrame::OnCommand(wParam, lParam);
}

// Runs the frame help loop with toolbar help mode enabled.
// Symbol: ?OnContextHelp@COleIPFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnContextHelp_COleIPFrameWndEx__IEAAXXZ(
    FeaturePackInPlaceFrame* pThis) {
    if (pThis) pThis->HandleContextHelp();
}

// Server activation installs the extended container frame before invoking this callback.
// Symbol: ?OnCreateControlBars@COleIPFrameWndEx@@MEAAHPEAVCFrameWnd@@0@Z
extern "C" int MS_ABI impl__OnCreateControlBars_COleIPFrameWndEx__MEAAHPEAVCFrameWnd__0_Z(
    void* pThis, void* pWndFrame, void* pWndDoc) {
    return pThis && static_cast<COleIPFrameWnd*>(pThis)->COleIPFrameWnd::OnCreateControlBars(
        static_cast<CFrameWnd*>(pWndFrame), static_cast<CFrameWnd*>(pWndDoc));
}

// Closes an open menu, gives up the top-level role, frees the accelerator table
// and destroys the child windows before the base teardown.
// Symbol: ?OnDestroy@COleIPFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_COleIPFrameWndEx__IEAAXXZ(
    void* pThis) {
    if (pThis) static_cast<FeaturePackInPlaceFrame*>(pThis)->HandleDestroy();
}

// Updates this frame, its floating panes and an extended container frame.
// Symbol: ?OnIdleUpdateCmdUI@COleIPFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_COleIPFrameWndEx__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64, __int64) {
    return pThis ? static_cast<FeaturePackInPlaceFrame*>(pThis)->HandleIdleUpdate() : 0;
}

// Toolbars and the menu bar get the character first. A handled one gives
// the same result as CFrameWndEx::OnMenuChar does.
// Symbol: ?OnMenuChar@COleIPFrameWndEx@@IEAA_JIIPEAVCMenu@@@Z
extern "C" __int64 MS_ABI impl__OnMenuChar_COleIPFrameWndEx__IEAA_JIIPEAVCMenu___Z(
    FeaturePackInPlaceFrame* pThis, unsigned int nChar, unsigned int nFlags, CMenu* pMenu) {
    return pThis ? pThis->HandleMenuChar(nChar, nFlags, pMenu) : 0;
}

// COleIPFrameWndEx::OnMoveMiniFrame(CWnd*) -- mfc140u RVA 0x95a90 (shared body):
//     add $0x428,%rcx; jmp *vtable[+0x88]
// Slot +0x88 of the CDockingManager vftable (0x2e6120, planted by its ctor
// 0x46ef0) is ?OnMoveMiniFrame@CDockingManager@@ (0x492a0).  The manager is the
// embedded m_dockManager, whose dynamic type is always exactly CDockingManager,
// so the direct thunk call reaches the same function.
// Symbol: ?OnMoveMiniFrame@COleIPFrameWndEx@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OnMoveMiniFrame_COleIPFrameWndEx__UEAAHPEAVCWnd___Z(void* pThis, void* pFrame) {
    return openmfc::detail::Virtual<17>(impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z)(
        IpfxDockManager(pThis), static_cast<CWnd*>(pFrame));
}

// Symbol: ?OnPaneCheck@COleIPFrameWndEx@@IEAAHI@Z
extern "C" int MS_ABI impl__OnPaneCheck_COleIPFrameWndEx__IEAAHI_Z(FeaturePackInPlaceFrame* frame, UINT id) {
    return frame && frame->TogglePane(id);
}

// COleIPFrameWndEx::OnSetMenu(WPARAM, LPARAM) -- mfc140u RVA 0x95260 (shared body):
//     OnSetMenu((HMENU)wParam);                              // direct call, 0x952a0
//     return this->vtable[+0x248](WM_MDISETMENU /*0x230*/, 0, lParam);   // DefWindowProc
// For an OpenMFC-built frame slot +0x248 is CWnd::DefWindowProc (no override);
// a client-derived frame's MSVC vtable is dispatched, as retail does.
// Symbol: ?OnSetMenu@COleIPFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnSetMenu_COleIPFrameWndEx__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam) {
    impl__OnSetMenu_COleIPFrameWndEx__IEAAHPEAUHMENU_____Z(
        pThis, reinterpret_cast<HMENU>(static_cast<std::uintptr_t>(wParam)));
    if (IpfxIsOwnObject(pThis))
        return static_cast<__int64>(openmfc::detail::Virtual<73>(impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z)(
            static_cast<IpfxFrame*>(pThis), 0x0230, 0, static_cast<LPARAM>(lParam)));
    typedef LRESULT (MS_ABI* Fn_DefWindowProc)(void*, UINT, WPARAM, LPARAM);
    return static_cast<__int64>(IpfxVSlot<Fn_DefWindowProc>(pThis, 0x248)(
        pThis, 0x0230, 0, static_cast<LPARAM>(lParam)));
}

// COleIPFrameWndEx::OnSetMenu(HMENU) -- mfc140u RVA 0x952a0 (shared body):
//     CMFCMenuBar* bar = this->[0x3a8];          // m_Impl.m_pMenuBar (impl +0x110)
//     if (!bar) return FALSE;
//     bar->vtable[+0x878](hMenu ? hMenu : this->[0x2e0], FALSE, FALSE);   // CreateFromMenu
//     return TRUE;                               // this+0x2e0 = m_Impl +0x48
// The menu bar is read from the CFrameImpl token's FrameImplState (what
// CFrameImpl::SetMenuBar writes).  Slot +0x878 is CreateFromMenu (CMFCMenuBar
// vtable slot 271); it is dispatched through the vtable for a client-built bar
// and through the CMFCMenuBar thunk for an OpenMFC-built one.
// DEVIATION: OpenMFC's CFrameImpl::SetMenuBar does not cache the frame's
// default HMENU (retail impl +0x48), so with hMenu == NULL there is no menu to
// rebuild from and the CreateFromMenu call is skipped (TRUE is still returned,
// as retail does once a menu bar exists).
// Symbol: ?OnSetMenu@COleIPFrameWndEx@@IEAAHPEAUHMENU__@@@Z
extern "C" int MS_ABI impl__OnSetMenu_COleIPFrameWndEx__IEAAHPEAUHMENU_____Z(void* pThis, HMENU hMenu) {
    CMFCMenuBar* pMenuBar = IpfxMenuBar(pThis);
    if (pMenuBar == nullptr)
        return FALSE;
    if (hMenu != nullptr) {
        if (IpfxIsOwnObject(pMenuBar)) {
            openmfc::detail::Virtual<271>(impl__CreateFromMenu_CMFCMenuBar__UEAAXPEAUHMENU____HH_Z)(pMenuBar, hMenu, FALSE, FALSE);
        } else {
            typedef void (MS_ABI* Fn_CreateFromMenu)(void*, HMENU, int, int);
            IpfxVSlot<Fn_CreateFromMenu>(pMenuBar, 0x878)(pMenuBar, hMenu, FALSE, FALSE);
        }
    }
    return TRUE;
}

// Symbol: ?OnSetPreviewMode@COleIPFrameWndEx@@UEAAXHPEAUCPrintPreviewState@@@Z
extern "C" void MS_ABI impl__OnSetPreviewMode_COleIPFrameWndEx__UEAAXHPEAUCPrintPreviewState___Z(
    FeaturePackInPlaceFrame* frame, int preview, CPrintPreviewState* state) {
    if (frame) frame->FeaturePackInPlaceFrame::OnSetPreviewMode(preview, state);
}

void openmfc::detail::olecore::FeaturePackInPlaceFrame::OnSetPreviewMode(BOOL preview, CPrintPreviewState* state) {
    impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(&m_dockManager, preview, state);
    CFrameWnd::OnSetPreviewMode(preview, state);
    RecalcLayout(TRUE);
}

// Symbol: ?OnShowPanes@COleIPFrameWndEx@@UEAAHH@Z
extern "C" int MS_ABI impl__OnShowPanes_COleIPFrameWndEx__UEAAHH_Z(FeaturePackInPlaceFrame* frame, BOOL show) {
    return frame && openmfc::detail::Virtual<22>(impl__ShowPanes_CDockingManager__UEAAHH_Z)(&frame->m_dockManager, show);
}

// COleIPFrameWndEx::OnToolbarContextMenu(WPARAM, LPARAM) — export ordinal
// 11373 maps to mfc140u RVA 0x3a60; the code-folded entry is `mov $1,%eax; ret`
// (disas.py --u --at 0x3a60).  The two arguments are ignored and retail returns 1.
// Symbol: ?OnToolbarContextMenu@COleIPFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarContextMenu_COleIPFrameWndEx__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)pThis; (void)wParam; (void)lParam;
    return 1;
}

// lParam names the new user toolbar. The result is the CMFCToolBar pointer.
// Symbol: ?OnToolbarCreateNew@COleIPFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarCreateNew_COleIPFrameWndEx__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64, __int64 lParam) {
    return static_cast<FeaturePackInPlaceFrame*>(pThis)->HandleCreateToolBar(reinterpret_cast<LPCWSTR>(lParam));
}

// COleIPFrameWndEx::OnToolbarDelete(WPARAM, LPARAM) -- mfc140u RVA 0x956d0 (shared body):
//     return (LRESULT)(int)CFrameImpl::DeleteToolBar(this+0x298, (CMFCToolBar*)lParam);
//                                                   // 0x63520, `cltq` sign-extends
// Unlike CFrameWndEx's handler there is no lParam==0 guard.
// Symbol: ?OnToolbarDelete@COleIPFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarDelete_COleIPFrameWndEx__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    return static_cast<__int64>(impl__DeleteToolBar_CFrameImpl__IEAAHPEAVCMFCToolBar___Z(
        IpfxFrameImpl(pThis), reinterpret_cast<void*>(static_cast<std::uintptr_t>(lParam))));
}

// COleIPFrameWndEx::PaneFromPoint(CPoint, int, bool, CRuntimeClass*) const -- mfc140u RVA
// 0x959a0 (shared body): this+0x428, then vtable[+0x30] with the two extra
// stack arguments (BOOL 0, const CBasePane* nullptr) appended.  Slot +0x30 of
// the CDockingManager vftable (0x2e6120) is the six-argument
// ?PaneFromPoint@CDockingManager@@...H_N... (0x47b00); called directly for the
// same exact-type reason as OnMoveMiniFrame.
// Symbol: ?PaneFromPoint@COleIPFrameWndEx@@QEBAPEAVCBasePane@@VCPoint@@H_NPEAUCRuntimeClass@@@Z
extern "C" void* MS_ABI impl__PaneFromPoint_COleIPFrameWndEx__QEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass___Z(
    const void* pThis, unsigned long long pt, int nSensitivity, bool bExactBar, void* pRTCBarType) {
    const CPoint point(static_cast<int>(static_cast<unsigned int>(pt & 0xffffffffULL)),
                       static_cast<int>(static_cast<unsigned int>(pt >> 32)));
    return openmfc::detail::Virtual<6>(impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z)(
        IpfxDockManager(pThis), point, nSensitivity, bExactBar,
        static_cast<CRuntimeClass*>(pRTCBarType), FALSE, nullptr);
}

// COleIPFrameWndEx::PaneFromPoint(CPoint, int, DWORD&, CRuntimeClass*) const -- mfc140u
// RVA 0x959e0 (shared body): this+0x428, then vtable[+0x28] with a trailing
// const CBasePane* nullptr.  Slot +0x28 is ?PaneFromPoint@CDockingManager@@
// ...HAEAK... (0x47cb0); called directly (exact embedded type).
// Symbol: ?PaneFromPoint@COleIPFrameWndEx@@QEBAPEAVCBasePane@@VCPoint@@HAEAKPEAUCRuntimeClass@@@Z
extern "C" void* MS_ABI impl__PaneFromPoint_COleIPFrameWndEx__QEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass___Z(
    const void* pThis, unsigned long long pt, int nSensitivity, unsigned long* dwAlignment, void* pRTCBarType) {
    const CPoint point(static_cast<int>(static_cast<unsigned int>(pt & 0xffffffffULL)),
                       static_cast<int>(static_cast<unsigned int>(pt >> 32)));
    return openmfc::detail::Virtual<5>(impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass__PEBV2__Z)(
        IpfxDockManager(pThis), point, nSensitivity, dwAlignment,
        static_cast<CRuntimeClass*>(pRTCBarType), nullptr);
}

// COleIPFrameWndEx::PreCreateWindow(CREATESTRUCT&) — retail mfc140.dll (ANSI) RVA 0x96090:
//     this->[0x3b8] = this + 0x428;             // cache the docking manager
//     jmp CFrameWnd::PreCreateWindow(this, cs);
// The CFrameImpl keeps the docking manager pointer, then the base runs.  (The RVA map spells this export with the
// tagCREATESTRUCTA suffix; the Unicode DLL's exported name is the W one aliased
// here.)
// Symbol: ?PreCreateWindow@COleIPFrameWndEx@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_COleIPFrameWndEx__MEAAHAEAUtagCREATESTRUCTW___Z(
    CFrameWnd* pThis, CREATESTRUCTW* pcs) {
    if (!pThis || !pcs) return FALSE;
    // this+0x3b8 is m_Impl.m_pDockManager (CFrameImpl +0x120).
    openmfc_CFrameImpl_SetDockManager(IpfxFrameImpl(pThis), IpfxDockManager(pThis));
    return impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(pThis, *pcs);
}

// Keyboard and mouse input reaches an open popup menu before normal frame
// translation.
// Symbol: ?PreTranslateMessage@COleIPFrameWndEx@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_COleIPFrameWndEx__UEAAHPEAUtagMSG___Z(
    FeaturePackInPlaceFrame* pThis, MSG* pMsg) {
    return pThis && pThis->FeaturePackInPlaceFrame::PreTranslateMessage(pMsg);
}

// Lays out the in-place frame and its docked panes. A print preview view fills
// the area the panes leave free.
// Symbol: ?RecalcLayout@COleIPFrameWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_COleIPFrameWndEx__UEAAXH_Z(
    void* pThis, int bNotify) {
    if (pThis) static_cast<FeaturePackInPlaceFrame*>(pThis)->FeaturePackInPlaceFrame::RecalcLayout(bNotify);
}

// COleIPFrameWndEx::RemovePaneFromDockManager(CBasePane*, BOOL, BOOL, BOOL, CBasePane*) --
// mfc140u RVA 0x95980 (shared body):
//     add $0x428,%rcx; jmp ?RemovePaneFromDockManager@CDockingManager@@ (0x479c0)
// Symbol: ?RemovePaneFromDockManager@COleIPFrameWndEx@@QEAAXPEAVCBasePane@@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_COleIPFrameWndEx__QEAAXPEAVCBasePane__HHH0_Z(
    void* pThis, void* pPane, int bDestroy, int bAdjustLayout, int bAutoHide, void* pBarReplacement) {
    impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
        IpfxDockManager(pThis), static_cast<CBasePane*>(pPane), bDestroy, bAdjustLayout, bAutoHide,
        static_cast<CBasePane*>(pBarReplacement));
}

// COleIPFrameWndEx::ShowPane(CBasePane*, BOOL, BOOL, BOOL) — retail
// (mfc140.dll ANSI RVA 0x67e80):
//     pBar->vtable[0x458](pBar, bShow, bDelay, bActivate);
// `this` (RCX on entry) is never read: the whole body is a forward to the
// pane's own virtual ShowPane(BOOL, BOOL, BOOL) at vtable byte offset 0x458.
// Reproduced here as a direct call to CBasePane::ShowPane — the same call
// featurepack/docking/CDockSite.cpp and CDockablePane.cpp make.  That is a
// non-virtual call, so a pane class that overrides ShowPane gets the base
// behaviour instead; retail dispatches through the pane's own vtable.
// Symbol: ?ShowPane@COleIPFrameWndEx@@QEAAXPEAVCBasePane@@HHH@Z
extern "C" void MS_ABI impl__ShowPane_COleIPFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(
    void* pThis, void* pPane, int bShow, int bDelay, int bActivate) {
    (void)pThis;
    if (!pPane) return;
    openmfc::detail::Virtual<139>(impl__ShowPane_CBasePane__UEAAXHHH_Z)(pPane, bShow, bDelay, bActivate);
}

// COleIPFrameWndEx::ShowPopupMenu(CMFCPopupMenu*) -- mfc140u RVA 0x954a0 (shared body):
//     if (!CFrameImpl::OnShowPopupMenu(this+0x298, pMenuPopup, this)) return FALSE;  // 0x64300
//     if (pMenuPopup && pMenuPopup->[+0x1670]) return TRUE;
//     return this->vtable[+0x3e8](pMenuPopup);   // virtual OnShowPopupMenu
// Slot +0x3e8 is the inline virtual OnShowPopupMenu (afxoleipframewndex.h:153,
// default `return TRUE`).  A client-derived frame carries an MSVC vtable, so the
// slot is dispatched; an OpenMFC-built frame has no override, so the inline
// default's TRUE is returned.
// DEVIATION: the popup +0x1670 gate is omitted, as in CFrameWndEx::ShowPopupMenu:
// OpenMFC's own CMFCPopupMenu allocation is 0x238 bytes, so that read would be
// out of bounds and nothing in OpenMFC maintains the field.
// Symbol: ?ShowPopupMenu@COleIPFrameWndEx@@IEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__ShowPopupMenu_COleIPFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z(
    void* pThis, void* pMenuPopup) {
    if (!impl__OnShowPopupMenu_CFrameImpl__IEAAHPEAVCMFCPopupMenu__PEAVCFrameWnd___Z(
            IpfxFrameImpl(pThis), pMenuPopup, static_cast<IpfxFrame*>(pThis)))
        return FALSE;
    if (IpfxIsOwnObject(pThis))
        return TRUE;
    typedef int (MS_ABI* Fn_OnShowPopupMenu)(void*, void*);
    return IpfxVSlot<Fn_OnShowPopupMenu>(pThis, 0x3e8)(pThis, pMenuPopup);
}

// WinHelp with no data while OnContextHelp is running continues context help;
// every other request goes to CWnd::WinHelp.
// Symbol: ?WinHelpW@COleIPFrameWndEx@@UEAAX_KI@Z
extern "C" void MS_ABI impl__WinHelpW_COleIPFrameWndEx__UEAAX_KI_Z(
    FeaturePackInPlaceFrame* pThis, unsigned __int64 dwData, unsigned int nCmd) {
    if (pThis) pThis->FeaturePackInPlaceFrame::WinHelpW(dwData, nCmd);
}
