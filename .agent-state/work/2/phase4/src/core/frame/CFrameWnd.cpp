// CFrameWnd — OpenMFC implementation.
// Sources: frame_font_exports.cpp, wincore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FrameActivation.h"
#include "detail/FrameFontExportsSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/MenuTearOffSupport.h"
#include "detail/ClassicDockingSupport.h"
#include "detail/PrintPreviewState.h"
#include "detail/RecoveryHandler.h"
#include "detail/WincoreSupport.h"
#include "detail/WindowCreationSupport.h"
#include "openmfc/afxole.h"
#include <cwchar>
#include <algorithm>
#include <cstring>
#include <dde.h>
#include "detail/MessageMapEntries.h"
extern "C" int impl__AfxLoadString__YAHIPEA_WI_Z(UINT, wchar_t*, UINT);
extern "C" void MS_ABI impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(HWND, LPCWSTR);
extern "C" int MS_ABI impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(CWnd*, DWORD, DWORD, UINT);
extern "C" HINSTANCE AFXAPI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(LPCWSTR, LPCWSTR);
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long);
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(UINT, HCURSOR, HBRUSH, HICON);
extern "C" int MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(CString&, LPCWSTR, int, wchar_t);

extern "C" void MS_ABI impl__OnLoadFrame_CFrameImpl__IEAAXXZ(void*);

extern "C" BOOL MS_ABI impl__AfxIsDescendant__YAHPEAUHWND____0_Z(HWND ancestor, HWND window);
extern "C" void MS_ABI impl__AfxOleSetUserCtrl__YAXH_Z(int);
extern "C" int MS_ABI impl__AfxOleCanExitApp__YAHXZ();
extern "C" void MS_ABI impl__HideApplication_CWinApp__QEAAXXZ(CWinApp*);
extern "C" void MS_ABI impl__AfxPostQuitMessage__YAXH_Z(int);
extern "C" void MS_ABI impl__CloseAllDocuments_CWinApp__QEAAXH_Z(CWinApp*, int);

namespace {
using namespace openmfc::detail::frame;

// Names from the public headers: private messages and WF_* flags.
constexpr UINT messageSetMessageString = 0x362, messageDisableModal = 0x36c;
constexpr UINT messageCommandHelp = 0x365, messageHelpHitTest = 0x366, messageExitHelpMode = 0x367;
constexpr UINT idIdleMessage = 0xe001, idFirstMdiChild = 0xff00;
// The texts of the commands of the system menu, and the one of the MDI child windows.
constexpr UINT idSystemCommands = 0xef00, idMdiChildMessage = 0xef1f;
constexpr UINT SystemCommandId(UINT command) { return ((command - 0xf000) >> 4) + idSystemCommands; }
constexpr DWORD menuBarKeepVisible = 0x01, menuBarHidden = 0x02;   // AFX_MBV_ and AFX_MBS_
constexpr UINT messageKickIdle = 0x36a;
// The help commands, the text of the help mode and the cursor.
constexpr UINT idContextHelp = 0xe145, idHelp = 0xe146, idDefaultHelp = 0xe147, idHelpModeMessage = 0xe002, idHelpCursor = 30977;
constexpr DWORD helpBaseCommand = 0x10000, helpBaseResource = 0x20000, helpBaseNonClient = 0x40000, noHelpContext = DWORD(-1);
// States of m_bHelpMode.
constexpr BOOL helpInactive = 0, helpActive = 1, helpEntering = 2;
constexpr UINT idFirstControlBar = 0xe800, idSavedPane = 0xea21, idPreviewAccelerators = 30997;
constexpr UINT hiddenForNow = 0x02;   // WF_TEMPHIDE
constexpr UINT stayDisabled = 0x04, stayActive = 0x20, ignorePopMessage = 0x40, modalDisable = 0x80;

COleFrameHook* InPlaceHook(const CFrameWnd& frame) {
    COleFrameHook* hook = nullptr;
    std::memcpy(&hook, frame.m_retailMiddle.m_pNotifyHook, sizeof hook);
    return hook;
}
}

using openmfc::detail::frame::ControlBars;

extern "C" void impl__OnMenuChar_CFrameWnd__IEAA_JIIPEAVCMenu___Z();
extern "C" void impl__OnPopMessageString_CFrameWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnHelpPromptAddr_CFrameWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnEnterIdle_CFrameWnd__IEAAXIPEAVCWnd___Z();
extern "C" void impl__OnHScroll_CFrameWnd__IEAAXIIPEAVCScrollBar___Z();
extern "C" void impl__OnVScroll_CFrameWnd__IEAAXIIPEAVCScrollBar___Z();
extern "C" void impl__OnSetFocus_CFrameWnd__IEAAXPEAVCWnd___Z();
extern "C" void impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z();
extern "C" void impl__OnDestroy_CFrameWnd__IEAAXXZ();
extern "C" void impl__OnEraseBkgnd_CFrameWnd__IEAAHPEAVCDC___Z();
extern "C" void impl__OnActivate_CFrameWnd__IEAAXIPEAVCWnd__H_Z();
extern "C" void impl__OnNcActivate_CFrameWnd__IEAAHH_Z();
extern "C" void impl__OnSysCommand_CFrameWnd__IEAAXI_J_Z();
extern "C" void impl__OnDropFiles_CFrameWnd__IEAAXPEAUHDROP_____Z();
extern "C" void impl__OnQueryEndSession_CFrameWnd__IEAAHXZ();
extern "C" void impl__OnEndSession_CFrameWnd__IEAAXH_Z();
extern "C" void impl__OnSetCursor_CFrameWnd__IEAAHPEAVCWnd__II_Z();
extern "C" void impl__OnEnable_CFrameWnd__IEAAXH_Z();
extern "C" void impl__OnQueryNewPalette_CFrameWnd__IEAAHXZ();
extern "C" void impl__OnPaletteChanged_CFrameWnd__IEAAXPEAVCWnd___Z();
extern "C" void impl__OnCommandHelp_CFrameWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnHelpHitTest_CFrameWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnActivateTopLevel_CFrameWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnUpdateControlBarMenu_CFrameWnd__QEAAXPEAVCCmdUI___Z();
extern "C" void impl__OnBarCheck_CFrameWnd__QEAAHI_Z();
extern "C" void impl__OnUpdateKeyIndicator_CFrameWnd__IEAAXPEAVCCmdUI___Z();
extern "C" void impl__OnUpdateContextHelp_CFrameWnd__IEAAXPEAVCCmdUI___Z();
extern "C" void impl__OnToolTipText_CFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z();
extern "C" void impl__OnChevronPushed_CFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z();
extern "C" void impl__OnDDEInitiate_CFrameWnd__IEAAXPEAVCWnd__II_Z();
extern "C" void impl__OnDDEExecute_CFrameWnd__IEAAXPEAVCWnd__PEAX_Z();
extern "C" void impl__OnDDETerminate_CFrameWnd__IEAAXPEAVCWnd___Z();
OPENMFC_BEGIN_MESSAGE_MAP(CFrameWnd, CWnd)
    ON_WM_SIZE()
    ON_WM_CLOSE()
    OPENMFC_MAP_ENTRY(WM_INITMENU, 0, 0, 0, AfxSig_v_M_v, &ThisClass::OnInitMenu)
    OPENMFC_MAP_ENTRY(WM_INITMENUPOPUP, 0, 0, 0, AfxSig_v_M_ub, &ThisClass::OnInitMenuPopup)
    OPENMFC_MAP_ENTRY(WM_MENUSELECT, 0, 0, 0, AfxSig_v_uu_M, &ThisClass::OnMenuSelect)
    ON_MESSAGE(0x0363, &ThisClass::OnIdleUpdateCmdUIMessage)
    ON_MESSAGE(0x0362, &ThisClass::OnSetMessageString)
    OPENMFC_EXPORTED_HANDLER(WM_MENUCHAR, 0, 0, 0, AfxSig_l_uu_M, impl__OnMenuChar_CFrameWnd__IEAA_JIIPEAVCMenu___Z)
    OPENMFC_EXPORTED_HANDLER(0x375, 0, 0, 0, AfxSig_l_w_l, impl__OnPopMessageString_CFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x376, 0, 0, 0, AfxSig_l_w_l, impl__OnHelpPromptAddr_CFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_ENTERIDLE, 0, 0, 0, AfxSig_v_u_W, impl__OnEnterIdle_CFrameWnd__IEAAXIPEAVCWnd___Z)
    OPENMFC_EXPORTED_HANDLER(WM_HSCROLL, 0, 0, 0, AfxSig_SCROLL, impl__OnHScroll_CFrameWnd__IEAAXIIPEAVCScrollBar___Z)
    OPENMFC_EXPORTED_HANDLER(WM_VSCROLL, 0, 0, 0, AfxSig_SCROLL, impl__OnVScroll_CFrameWnd__IEAAXIIPEAVCScrollBar___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CFrameWnd__IEAAXPEAVCWnd___Z)
    OPENMFC_EXPORTED_HANDLER(WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z)
    OPENMFC_EXPORTED_HANDLER(WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CFrameWnd__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CFrameWnd__IEAAHPEAVCDC___Z)
    OPENMFC_EXPORTED_HANDLER(WM_ACTIVATE, 0, 0, 0, AfxSig_ACTIVATE, impl__OnActivate_CFrameWnd__IEAAXIPEAVCWnd__H_Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCACTIVATE, 0, 0, 0, AfxSig_b_b_v, impl__OnNcActivate_CFrameWnd__IEAAHH_Z)
    OPENMFC_EXPORTED_HANDLER(WM_SYSCOMMAND, 0, 0, 0, AfxSig_v_w_l, impl__OnSysCommand_CFrameWnd__IEAAXI_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_DROPFILES, 0, 0, 0, AfxSig_v_h_v, impl__OnDropFiles_CFrameWnd__IEAAXPEAUHDROP_____Z)
    OPENMFC_EXPORTED_HANDLER(WM_QUERYENDSESSION, 0, 0, 0, AfxSig_b_v_v, impl__OnQueryEndSession_CFrameWnd__IEAAHXZ)
    OPENMFC_EXPORTED_HANDLER(WM_ENDSESSION, 0, 0, 0, AfxSig_v_u_v, impl__OnEndSession_CFrameWnd__IEAAXH_Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CFrameWnd__IEAAHPEAVCWnd__II_Z)
    OPENMFC_EXPORTED_HANDLER(WM_ENABLE, 0, 0, 0, AfxSig_v_u_v, impl__OnEnable_CFrameWnd__IEAAXH_Z)
    OPENMFC_EXPORTED_HANDLER(WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_b_v_v, impl__OnQueryNewPalette_CFrameWnd__IEAAHXZ)
    OPENMFC_EXPORTED_HANDLER(WM_PALETTECHANGED, 0, 0, 0, AfxSig_v_W_v, impl__OnPaletteChanged_CFrameWnd__IEAAXPEAVCWnd___Z)
    OPENMFC_EXPORTED_HANDLER(0x365, 0, 0, 0, AfxSig_l_w_l, impl__OnCommandHelp_CFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x366, 0, 0, 0, AfxSig_l_w_l, impl__OnHelpHitTest_CFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x36e, 0, 0, 0, AfxSig_l_w_l, impl__OnActivateTopLevel_CFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe801, 0xe801, AfxSigCmdUI, impl__OnUpdateControlBarMenu_CFrameWnd__QEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, 0, 0xe801, 0xe801, AfxSigCmd_EX, impl__OnBarCheck_CFrameWnd__QEAAHI_Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe800, 0xe800, AfxSigCmdUI, impl__OnUpdateControlBarMenu_CFrameWnd__QEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, 0, 0xe800, 0xe800, AfxSigCmd_EX, impl__OnBarCheck_CFrameWnd__QEAAHI_Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe804, 0xe804, AfxSigCmdUI, impl__OnUpdateControlBarMenu_CFrameWnd__QEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, 0, 0xe804, 0xe804, AfxSigCmd_EX, impl__OnBarCheck_CFrameWnd__QEAAHI_Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe701, 0xe701, AfxSigCmdUI, impl__OnUpdateKeyIndicator_CFrameWnd__IEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe702, 0xe702, AfxSigCmdUI, impl__OnUpdateKeyIndicator_CFrameWnd__IEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe703, 0xe703, AfxSigCmdUI, impl__OnUpdateKeyIndicator_CFrameWnd__IEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe706, 0xe706, AfxSigCmdUI, impl__OnUpdateKeyIndicator_CFrameWnd__IEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe145, 0xe145, AfxSigCmdUI, impl__OnUpdateContextHelp_CFrameWnd__IEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_NOTIFY, 0xfdee, 0, 0xffff, AfxSigNotify_EX, impl__OnToolTipText_CFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_NOTIFY, 0xfdf8, 0, 0xffff, AfxSigNotify_EX, impl__OnToolTipText_CFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_NOTIFY, 0xfcb7, 0, 0xffff, AfxSigNotify_EX, impl__OnChevronPushed_CFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x3e0, 0, 0, 0, AfxSig_v_W_uu, impl__OnDDEInitiate_CFrameWnd__IEAAXPEAVCWnd__II_Z)
    OPENMFC_EXPORTED_HANDLER(0x3e8, 0, 0, 0, AfxSig_v_W_h, impl__OnDDEExecute_CFrameWnd__IEAAXPEAVCWnd__PEAX_Z)
    OPENMFC_EXPORTED_HANDLER(0x3e1, 0, 0, 0, AfxSig_v_W_v, impl__OnDDETerminate_CFrameWnd__IEAAXPEAVCWnd___Z)
END_MESSAGE_MAP()

// Symbol: ?CreateObject@CFrameWnd@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CFrameWnd__SAPEAVCObject__XZ() {
    return CFrameWnd::CreateObject();
}
// Symbol: ?GetMessageMap@CFrameWnd@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CFrameWnd__MEBAPEBUAFX_MSGMAP__XZ(
    const CFrameWnd* pThis) {
    (void)pThis;
    return CFrameWnd::GetThisMessageMap();
}
// Symbol: ?GetRuntimeClass@CFrameWnd@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFrameWnd__UEBAPEAUCRuntimeClass__XZ(
    const CFrameWnd* pThis) {
    return CFrameWnd::GetThisClass();
}
// Symbol: ?GetThisMessageMap@CFrameWnd@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CFrameWnd__KAPEBUAFX_MSGMAP__XZ() {
    return CFrameWnd::GetThisMessageMap();
}
// Native command routing lives in core/runtime/CommandRouting.cpp.
// Symbol: ?OnCommand@CFrameWnd@@MEAAH_K_J@Z
// CFrameWnd::OnCommand
extern "C" int MS_ABI impl__OnCommand_CFrameWnd__MEAAH_K_J_Z(CFrameWnd* pThis, WPARAM wParam, LPARAM lParam) {
    return pThis ? pThis->CFrameWnd::OnCommand(wParam, lParam) : FALSE;
}
// Symbol: ?rectDefault@CFrameWnd@@2VCRect@@B
extern "C" const CRect MS_ABI impl__rectDefault_CFrameWnd__2VCRect__B = {
    static_cast<int>(CW_USEDEFAULT), static_cast<int>(CW_USEDEFAULT), 0, 0};
// Symbol: ?GetThisClass@CFrameWnd@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWnd__SAPEAUCRuntimeClass__XZ() {
    return &CFrameWnd::classCFrameWnd;
}
// Symbol: ?Create@CFrameWnd@@UEAAHPEB_W0KAEBUtagRECT@@PEAVCWnd@@0KPEAUCCreateContext@@@Z
// CFrameWnd::Create
// Ordinal: 3091
extern "C" int MS_ABI impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z(
    CFrameWnd* pThis,
    const wchar_t* lpszClassName,
    const wchar_t* lpszWindowName,
    DWORD dwStyle,
    const RECT& rect,
    CWnd* pParentWnd,
    const wchar_t* lpszMenuName,
    DWORD dwExStyle,
    CCreateContext* pContext)
{
    HMENU menu = nullptr;
    if (lpszMenuName) {
        menu = ::LoadMenuW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(lpszMenuName, RT_MENU), lpszMenuName);
        if (!menu) {
            pThis->PostNcDestroy();   // may delete the frame
            return FALSE;
        }
    }
    *reinterpret_cast<CString*>(pThis->m_retailTail.m_titleStorage) = lpszWindowName;
    // The frame is attached before its first message, so it sees WM_CREATE.
    const BOOL created = pThis->CreateEx(dwExStyle, lpszClassName, lpszWindowName, dwStyle, rect.left, rect.top,
        static_cast<int>(static_cast<UINT>(rect.right) - static_cast<UINT>(rect.left)),
        static_cast<int>(static_cast<UINT>(rect.bottom) - static_cast<UINT>(rect.top)),
        pParentWnd ? pParentWnd->m_hWnd : nullptr, menu, pContext);
    if (!created && menu) ::DestroyMenu(menu);
    return created;
}
// Symbol: ?PreCreateWindow@CFrameWnd@@MEAAHAEAUtagCREATESTRUCTW@@@Z
// CFrameWnd::PreCreateWindow
// Ordinal: 11791
extern "C" int MS_ABI impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(
    CFrameWnd*, CREATESTRUCTW& cs)
{
    if (!cs.lpszClass) {
        impl__AfxEndDeferRegisterClass__YAHJ_Z(8);
        cs.lpszClass = L"AfxFrameOrView140u";
    }
    if (cs.style & FWS_ADDTOTITLE) cs.style |= FWS_PREFIXTITLE;
    cs.dwExStyle |= WS_EX_CLIENTEDGE;
    return TRUE;
}
// Symbol: ?LoadFrame@CFrameWnd@@UEAAHIKPEAVCWnd@@PEAUCCreateContext@@@Z
// CFrameWnd::LoadFrame
// Ordinal: 8105
extern "C" int MS_ABI impl__LoadFrame_CFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
    CFrameWnd* pThis,
    UINT nIDResource,
    DWORD dwDefaultStyle,
    CWnd* pParentWnd,
    CCreateContext* pContext)
{
    pThis->m_nIDHelp = nIDResource;

    // The title is the first part of the document string.
    CString text, title;
    if (text.LoadStringW(nIDResource))
        impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
            title, text.GetString(), 0, L'\n');

    impl__AfxEndDeferRegisterClass__YAHJ_Z(8);
    const wchar_t* className = pThis->GetIconWndClass(dwDefaultStyle, nIDResource);
    if (!pThis->Create(className, title.GetString(), dwDefaultStyle,
            RECT{CW_USEDEFAULT, CW_USEDEFAULT, 0, 0}, pParentWnd,
            MAKEINTRESOURCEW(nIDResource), 0, pContext)) return FALSE;   // may have deleted the frame

    pThis->m_retailPrefix.m_hMenuDefault = ::GetMenu(pThis->m_hWnd);
    pThis->LoadAccelTable(MAKEINTRESOURCEW(nIDResource));
    if (auto* impl = openmfc::detail::FindTearOffFrameImpl(pThis))
        impl__OnLoadFrame_CFrameImpl__IEAAXXZ(impl);
    // Without a context the views get their first update here.
    if (!pContext) CWnd::SendMessageToDescendants(pThis->m_hWnd, 0x364, 0, 0, TRUE, TRUE);
    return TRUE;
}
// Symbol: ?GetMessageString@CFrameWnd@@UEBAXIAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CFrameWnd* pThis, unsigned int nID, CString* rMessage) {
    if (!rMessage) {
        return;
    }
    rMessage->Empty();
    if (pThis) {
        pThis->CFrameWnd::GetMessageString(nID, *rMessage);
    }
}

int CFrameWnd::Create(const wchar_t* lpszClassName, const wchar_t* lpszWindowName,
                      DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                      const wchar_t* lpszMenuName, DWORD dwExStyle, CCreateContext* pContext) {
    return impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z(
        this, lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, lpszMenuName, dwExStyle, pContext);
}
int CFrameWnd::PreCreateWindow(CREATESTRUCTW& cs) {
    return impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(this, cs);
}
int CFrameWnd::LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) {
    return impl__LoadFrame_CFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
        this, nIDResource, dwDefaultStyle, pParentWnd, pContext);
}
void CFrameWnd::ActivateFrame(int nCmdShow) {
    if (nCmdShow == -1) {
        if (!IsWindowVisible()) nCmdShow = SW_SHOWNORMAL;
        else if (::IsIconic(m_hWnd)) nCmdShow = SW_RESTORE;
    }
    BringToTop(nCmdShow);
    if (nCmdShow != -1) {
        ShowWindow(nCmdShow);
        BringToTop(nCmdShow);
    }
}
int CFrameWnd::OnCreate(CREATESTRUCTW* lpcs) {
    if (!m_hWnd) {
        return -1;
    }

    CCreateContext* pContext = nullptr;
    if (lpcs) {
        pContext = reinterpret_cast<CCreateContext*>(lpcs->lpCreateParams);
    }

    return OnCreateHelper(lpcs, pContext);
}
const CRect CFrameWnd::rectDefault(CW_USEDEFAULT, CW_USEDEFAULT, 0, 0);

// While a dialog is modal, the enabled top-level windows of this frame stay
// disabled. A window that answers WM_DISABLEMODAL is left alone.
void CFrameWnd::BeginModalState() {
    if (++m_retailTail.m_cModalStack > 1) return;
    CWnd* parent = GetTopLevelParent();
    std::vector<HWND> disabled;
    for (HWND window = ::GetWindow(::GetDesktopWindow(), GW_CHILD); window && parent; window = ::GetWindow(window, GW_HWNDNEXT)) {
        if (::IsWindowEnabled(window) && CWnd::FromHandlePermanent(window) &&
            impl__AfxIsDescendant__YAHPEAUHWND____0_Z(parent->m_hWnd, window) &&
            !::SendMessageW(window, messageDisableModal, 0, 0)) disabled.push_back(window);
    }
    for (HWND window : disabled) ::EnableWindow(window, FALSE);
    if (disabled.empty()) return;
    m_retailTail.m_phWndDisable = new HWND[disabled.size() + 1];
    std::copy(disabled.begin(), disabled.end(), m_retailTail.m_phWndDisable);
    m_retailTail.m_phWndDisable[disabled.size()] = nullptr;
}
void CFrameWnd::BringToTop(int nCmdShow) {
    switch (nCmdShow) {
    case SW_HIDE:   // these leave the order of the windows alone
    case SW_SHOWNOACTIVATE:
    case SW_SHOWNA:
    case SW_MINIMIZE:
    case SW_SHOWMINNOACTIVE:
        return;
    default:
        ::BringWindowToTop(::GetLastActivePopup(m_hWnd));
    }
}
// The cursor of the application for the help mode, or that of Windows.
static HCURSOR HelpCursor() {
    static const HCURSOR cursor = [] {
        const wchar_t* name = MAKEINTRESOURCEW(idHelpCursor);
        const HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_GROUP_CURSOR);
        const HCURSOR own = ::LoadCursorW(module, name);
        return own ? own : ::LoadCursorW(nullptr, IDC_HELP);
    }();
    return cursor;
}

int CFrameWnd::CanEnterHelpMode() {
    // Only a program that handles the command has help for its windows.
    AFX_CMDHANDLERINFO info{};
    return HelpCursor() && OnCmdMsg(idContextHelp, CN_COMMAND, nullptr, &info);
}

CWnd* CFrameWnd::CreateView(CCreateContext* pContext, unsigned int nID) {
    if (!m_hWnd || !pContext || !pContext->m_pNewViewClass) return nullptr;
    CObject* object = pContext->m_pNewViewClass->CreateObject();
    if (!object) return nullptr;
    if (!object->IsKindOf(RUNTIME_CLASS(CWnd))) {
        delete object;
        return nullptr;
    }
    // A view deletes itself when it cannot be created.
    auto* view = static_cast<CWnd*>(object);
    if (!view->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE | WS_BORDER, RECT{}, this, nID, pContext)) return nullptr;
    if (view->IsKindOf(RUNTIME_CLASS(CView))) static_cast<CView*>(view)->m_bFrameOwnsView = TRUE;
    // The view brings its own edge.
    if (view->GetExStyle() & WS_EX_CLIENTEDGE)
        impl__ModifyStyleEx_CWnd__QEAAHKKI_Z(this, WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
    return view;
}


void CFrameWnd::EndModalState() {
    if (!m_retailTail.m_cModalStack || --m_retailTail.m_cModalStack || !m_retailTail.m_phWndDisable) return;
    const std::unique_ptr<HWND[]> disabled(std::exchange(m_retailTail.m_phWndDisable, nullptr));
    for (HWND* window = disabled.get(); *window; ++window)
        if (::IsWindow(*window)) ::EnableWindow(*window, TRUE);
}
void CFrameWnd::ExitHelpMode() {
    if (!m_retailMiddle.m_bHelpMode) return;
    m_retailMiddle.m_bHelpMode = helpInactive;
    if (::GetCapture() == m_hWnd) ::ReleaseCapture();
    PostMessage(messageExitHelpMode);   // wakes the loop in OnContextHelp
    PostMessage(messageKickIdle);
}


const wchar_t* CFrameWnd::GetIconWndClass(DWORD dwDefaultStyle, unsigned int nIDResource) {
    const wchar_t* name = MAKEINTRESOURCEW(nIDResource);
    const HICON icon = ::LoadIconW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_GROUP_ICON), name);
    if (!icon) return nullptr;
    // The frame names its usual class, which is registered again with the icon.
    CREATESTRUCTW cs{};
    cs.style = static_cast<LONG>(dwDefaultStyle);
    PreCreateWindow(cs);
    WNDCLASSW info{};
    if (cs.lpszClass && ::GetClassInfoW(AfxGetInstanceHandle(), cs.lpszClass, &info) && info.hIcon != icon)
        return impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
            info.style, info.hCursor, info.hbrBackground, icon);
    return nullptr;
}

CMenu* CFrameWnd::GetMenu() const {
    if (!m_hWnd) return nullptr;
    return CMenu::FromHandle(m_retailTail.m_dwMenuBarState == menuBarHidden ? m_retailTail.m_hMenu : ::GetMenu(m_hWnd));
}
int CFrameWnd::GetMenuBarInfo(long id, long item, MENUBARINFO* pmbi) const {
    return ::GetMenuBarInfo(m_hWnd, id, item, pmbi);
}

CWnd* CFrameWnd::GetMessageBar() {
    const HWND bar = m_hWnd ? ::GetDlgItem(m_hWnd, AFX_IDW_STATUS_BAR) : nullptr;
    return bar ? CWnd::FromHandle(bar) : nullptr;
}
void CFrameWnd::GetMessageString(unsigned int nID, CString& rMessage) const {
    rMessage.Empty();
    if (!nID) {
        return;
    }
    wchar_t buffer[1024];
    const int len = impl__AfxLoadString__YAHIPEA_WI_Z(nID, buffer, 1024);
    if (len > 0) {
        // The text after a line break is the tooltip.
        if (wchar_t* tip = std::wcschr(buffer, L'\n')) *tip = 0;
        rMessage = buffer;
    }
}
void CFrameWnd::InitialUpdateFrame(CDocument* pDoc, int bMakeVisible) {
    // The first view becomes active unless the frame has chosen one.
    CView* view = nullptr;
    if (!GetActiveView()) {
        CWnd* pane = static_cast<CWnd*>(GetDescendantWindow(m_hWnd, AFX_IDW_PANE_FIRST, TRUE));
        if (pane && pane->IsKindOf(RUNTIME_CLASS(CView))) {
            view = static_cast<CView*>(pane);
            SetActiveView(view, FALSE);
        }
    }
    if (bMakeVisible) {
        SendMessageToDescendants(m_hWnd, 0x364, 0, 0, TRUE, TRUE);   // WM_INITIALUPDATE
        if (view) view->OnActivateFrame(WA_INACTIVE, this);
        int show = -1;
        if (auto* app = AfxGetApp(); app && app->m_pMainWnd == this) {
            show = app->m_nCmdShow;
            app->m_nCmdShow = -1;
        }
        ActivateFrame(show);
        if (view) view->OnActivateView(TRUE, view, view);
    }
    if (pDoc) pDoc->UpdateFrameCounts();
    OnUpdateFrameTitle(TRUE);
}

BOOL CFrameWnd::LoadAccelTable(const wchar_t* lpszAccelTable) {
    m_hAccelTable = nullptr;
    if (!lpszAccelTable) {
        return FALSE;
    }
    m_hAccelTable = ::LoadAcceleratorsW(AfxGetResourceHandle(), lpszAccelTable);
    return m_hAccelTable != nullptr;
}

int CFrameWnd::NegotiateBorderSpace(unsigned int nBorderCmd, RECT* lpRectBorder) {
    RECT& border = m_retailMiddle.m_rectBorder;
    switch (nBorderCmd) {
    case borderGet:   // the area that the control bars leave
        RepositionBars(0, 0xffff, AFX_IDW_PANE_FIRST, reposQuery, lpRectBorder);
        return TRUE;
    case borderSet: {
        const RECT wanted = lpRectBorder ? *lpRectBorder : RECT{};
        if (::EqualRect(&border, &wanted)) return FALSE;   // no new layout is needed
        border = wanted;
        return TRUE;
    }
    default:   // any request is granted
        return TRUE;
    }
}
// Tells the frame and the tool windows that it owns about a new state.
void CFrameWnd::NotifyFloatingWindows(DWORD flags) {
    CWnd* parent = (GetStyle() & WS_CHILD) ? this : GetTopLevelParent();
    if (!parent) return;
    if (flags & (floatActivate | floatDeactivate)) {
        // OnNcActivate draws the caption of an active frame as active in any case.
        const bool activeOwner = parent != this && (flags & (floatActivate | floatDeactivate)) == floatActivate;
        parent->SendMessage(WM_NCACTIVATE, activeOwner);
    }
    std::vector<HWND> windows;
    for (HWND window = ::GetWindow(::GetDesktopWindow(), GW_CHILD); window; window = ::GetWindow(window, GW_HWNDNEXT))
        if (impl__AfxIsDescendant__YAHPEAUHWND____0_Z(parent->m_hWnd, window)) windows.push_back(window);
    for (HWND window : windows)
        if (::IsWindow(window)) ::SendMessageW(window, messageFloatStatus, flags, 0);
}

// The active view, which may be in the active child frame.
static CView* FrameView(CFrameWnd& frame) {
    if (auto* view = frame.GetActiveView()) return view;
    auto* child = frame.GetActiveFrame();
    return child ? child->GetActiveView() : nullptr;
}

void CFrameWnd::OnActivate(unsigned int nState, CWnd* pWndOther, int bMinimized) {
    Default();
    if (nState == WA_INACTIVE && !(m_retailTail.m_dwMenuBarVisibility & menuBarKeepVisible)) SetMenuBarState(menuBarHidden);
    CView* view = FrameView(*this);
    // The frame looks active while one of its own tool windows is.
    CWnd* top = (GetStyle() & WS_CHILD) ? this : GetTopLevelParent();
    CWnd* active = nState == WA_INACTIVE ? pWndOther : this;
    const bool stay = active && KeepsFrameActive(top, active->m_hWnd);
    if (top) {
        if (stay) top->m_nFlags |= stayActive;
        else top->m_nFlags &= ~stayActive;
    }
    NotifyFloatingWindows(stay ? floatActivate : floatDeactivate);
    if (!view) return;
    if (nState != WA_INACTIVE && !bMinimized) view->OnActivateView(TRUE, view, view);
    view->OnActivateFrame(nState, this);
}
__int64 CFrameWnd::OnActivateTopLevel(unsigned __int64 wParam, __int64 lParam) {
    CWnd::OnActivateTopLevel(wParam, lParam);
    ExitHelpMode();
    if (auto* hook = InPlaceHook(*this)) hook->OnActivate(LOWORD(wParam) != WA_INACTIVE);
    auto* thread = AfxGetThread();
    if (thread && thread->m_pMainWnd == this)
        if (CView* view = FrameView(*this)) view->OnActivateView(FALSE, view, view);
    PostMessage(messageKickIdle);   // the commands of the window may have a new state
    return 0;
}
// Shows a hidden control bar and hides a visible one.
int CFrameWnd::OnBarCheck(unsigned int nID) {
    CControlBar* pBar = GetControlBar(nID);
    if (!pBar) return FALSE;
    ShowControlBar(pBar, !pBar->IsVisible(), FALSE);
    return TRUE;
}
BOOL CFrameWnd::OnChevronPushed(unsigned int, NMHDR*, __int64*) {
    return FALSE;   // only frames with their own toolbars show a menu of the hidden buttons
}
namespace {
// Whether another frame window shows the document.
bool HasOtherFrame(CDocument* document, const CFrameWnd* frame) {
    for (auto position = document->GetFirstViewPosition(); position;) {
        auto* view = document->GetNextView(position);
        auto* other = view ? view->GetParentFrame() : nullptr;
        if (other && other != frame) return true;
    }
    return false;
}
}

void CFrameWnd::OnClose() {
    if (!m_hWnd) return;
    // Only the active document is asked here; it may refuse.
    CDocument* document = GetActiveDocument();
    if (document && !document->CanCloseFrame(this)) return;
    auto* app = AfxGetApp();
    if (app && app->m_pMainWnd == this) {
        if (!document && !app->SaveAllModified()) return;
        impl__HideApplication_CWinApp__QEAAXXZ(app);
        impl__CloseAllDocuments_CWinApp__QEAAXH_Z(app, FALSE);
        if (!impl__AfxOleCanExitApp__YAHXZ()) {
            impl__AfxOleSetUserCtrl__YAXH_Z(FALSE);
            return;
        }
        if (!app->m_pMainWnd) {   // closing the documents closed this frame
            impl__AfxPostQuitMessage__YAXH_Z(0);
            return;
        }
        document = GetActiveDocument();
    }
    if (document && document->m_bAutoDelete) {
        if (!HasOtherFrame(document, this)) {
            document->OnCloseDocument();
            return;
        }
        document->PreCloseFrame(this);
    }
    DestroyWindow();
}
// Asks for the help of a command; the application may have a general topic.
static void ShowCommandHelp(CFrameWnd& frame, UINT id) {
    if (!frame.SendMessage(messageCommandHelp, 0, helpBaseCommand + id)) frame.SendMessage(WM_COMMAND, idDefaultHelp);
}
int CFrameWnd::OnCommand(unsigned __int64 wParam, __int64 lParam) {
    const UINT id = LOWORD(wParam);
    if (m_retailMiddle.m_bHelpMode && !lParam &&
        id != idContextHelp && id != idHelp && id != idDefaultHelp) {
        ShowCommandHelp(*this, id);   // instead of the command itself
        return TRUE;
    }
    return CWnd::OnCommand(static_cast<uintptr_t>(wParam), static_cast<intptr_t>(lParam));
}
extern "C" void MS_ABI impl__WinHelpInternal_CWinApp__UEAAX_KI_Z(CWinApp*, ULONG_PTR, UINT);
__int64 CFrameWnd::OnCommandHelp(unsigned __int64, __int64 context) {
    if (!context)
        context = IsTracking() ? helpBaseCommand + GetTrackingID() : helpBaseResource + m_nIDHelp;
    if (!context) return FALSE;
    if (auto* app = AfxGetApp())
        app->WinHelpInternal(static_cast<ULONG_PTR>(context), HELP_CONTEXT);
    return TRUE;
}
// Shift+F1: the user clicks the window or command that needs an explanation.
void CFrameWnd::OnContextHelp() {
    BOOL& mode = m_retailMiddle.m_bHelpMode;
    if (mode == helpActive || !CanEnterHelpMode()) return;
    if (mode != helpEntering) {
        // The loop starts with a message of its own, after the menu or the key is done.
        mode = helpEntering;
        PostMessage(WM_COMMAND, idContextHelp);
        return;
    }
    mode = helpActive;
    if (auto* hook = InPlaceHook(*this)) hook->OnContextHelp(TRUE);
    POINT cursor;
    if (::GetCursorPos(&cursor)) SetHelpCapture(cursor, nullptr);
    SendMessage(messageSetMessageString, idHelpModeMessage);

    const HWND window = m_hWnd;
    CWinThread* thread = AfxGetThread();
    DWORD context = 0;
    for (LONG idle = 0; mode;) {
        MSG message;
        if (::PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE)) {
            if (message.message == WM_QUIT) break;   // for the loop of the application
            const bool more = ProcessHelpMsg(message, &context) != 0;
            if (!::IsWindow(window)) return;
            if (!more) break;
            idle = 0;
        } else if (!thread || !thread->OnIdle(idle++)) {
            ::WaitMessage();
            if (!::IsWindow(window)) return;
        }
    }
    mode = helpInactive;
    ::SetCapture(m_hWnd);   // Windows sends WM_SETCURSOR again
    ::ReleaseCapture();
    PostMessage(messageKickIdle);
    if (auto* hook = InPlaceHook(*this)) hook->OnContextHelp(FALSE);
    SendMessage(messageSetMessageString, idIdleMessage);

    if (context == noHelpContext) SendMessage(WM_COMMAND, idDefaultHelp);
    else if (context) {
        if (auto* app = AfxGetApp()) app->WinHelpInternal(context, HELP_CONTEXT);
    }
}
int CFrameWnd::OnCreateClient(CREATESTRUCTW*, CCreateContext* pContext) {
    return !pContext || !pContext->m_pNewViewClass || CreateView(pContext, AFX_IDW_PANE_FIRST);
}
// Returns 0, or -1 to stop the creation.
int CFrameWnd::OnCreateHelper(CREATESTRUCTW* lpcs, CCreateContext* pContext) {
    if (Default() == -1) return -1;
    if (!OnCreateClient(lpcs, pContext)) return -1;
    ::PostMessageW(m_hWnd, 0x362 /* WM_SETMESSAGESTRING */, 0xe001 /* AFX_IDS_IDLEMESSAGE */, 0);
    RecalcLayout(TRUE);
    return 0;
}
void CFrameWnd::OnDDEExecute(CWnd* pWnd, void* pData) {
    CString command;
    if (const auto* text = static_cast<const wchar_t*>(::GlobalLock(pData))) {
        command = text;
        ::GlobalUnlock(pData);
    }
    // The acknowledgement comes first, because the command may take a while.
    if (pWnd && pWnd->m_hWnd) {
        const LPARAM data = ::ReuseDDElParam(::PackDDElParam(WM_DDE_EXECUTE, 0, reinterpret_cast<UINT_PTR>(pData)),
                                             WM_DDE_EXECUTE, WM_DDE_ACK, 0x8000, reinterpret_cast<UINT_PTR>(pData));
        ::PostMessageW(pWnd->m_hWnd, WM_DDE_ACK, reinterpret_cast<WPARAM>(m_hWnd), data);
    }
    if (!IsWindowEnabled()) return;
    if (auto* app = AfxGetApp()) app->OnDDECommand(command.GetBuffer());
}
void CFrameWnd::OnDDEInitiate(CWnd* pWnd, unsigned int nAtomApp, unsigned int nAtomTopic) {
    const auto* app = AfxGetApp();
    if (!app || !pWnd || !nAtomApp || !nAtomTopic || nAtomApp != app->m_atomApp || nAtomTopic != app->m_atomSystemTopic) return;
    wchar_t name[MAX_PATH];
    ::GlobalGetAtomNameW(app->m_atomApp, name, static_cast<int>(std::size(name)));
    ::GlobalAddAtomW(name);
    ::GlobalGetAtomNameW(app->m_atomSystemTopic, name, static_cast<int>(std::size(name)));
    ::GlobalAddAtomW(name);
    pWnd->SendMessage(WM_DDE_ACK, reinterpret_cast<WPARAM>(m_hWnd), MAKELPARAM(app->m_atomApp, app->m_atomSystemTopic));
}
void CFrameWnd::OnDDETerminate(CWnd* pWnd) {
    // Complete the DDE conversation teardown by echoing WM_DDE_TERMINATE back to
    // the partner, as the protocol requires.
    if (pWnd && pWnd->m_hWnd && m_hWnd) {
        ::PostMessageW(pWnd->m_hWnd, WM_DDE_TERMINATE,
                       reinterpret_cast<WPARAM>(m_hWnd), 0);
    }
}
void CFrameWnd::OnDestroy() {
    // Windows destroys the menu that the window shows. The default menu stays
    // with the frame, so it is put back first.
    if (m_retailPrefix.m_hMenuDefault && ::GetMenu(m_hWnd) != m_retailPrefix.m_hMenuDefault)
        ::SetMenu(m_hWnd, m_retailPrefix.m_hMenuDefault);

    auto* app = AfxGetApp();
    if (app && app->m_pMainWnd == this) ::WinHelpW(m_hWnd, nullptr, HELP_QUIT, 0);
    // CWnd::OnNcDestroy ends the application together with its main window.
    CWnd::OnDestroy();
}
void CFrameWnd::OnDropFiles(HDROP hDropInfo) {
    ::SetActiveWindow(m_hWnd);
    const UINT count = ::DragQueryFileW(hDropInfo, static_cast<UINT>(-1), nullptr, 0);
    auto* app = AfxGetApp();
    for (UINT i = 0; i < count; ++i) {
        wchar_t path[MAX_PATH] = {};
        if (::DragQueryFileW(hDropInfo, i, path, MAX_PATH) && app) app->OpenDocumentFile(path);
    }
    ::DragFinish(hDropInfo);
}
// A frame that is disabled for another window disables its tool windows too.
void CFrameWnd::OnEnable(int bEnable) {
    if (bEnable && (m_nFlags & stayDisabled)) {
        EnableWindow(FALSE);
        ::SetFocus(nullptr);
        return;
    }
    if (GetParent()) return;
    if (!bEnable && !m_retailTail.m_cModalStack) {
        m_nFlags |= modalDisable;
        BeginModalState();
    } else if (bEnable && (m_nFlags & modalDisable)) {
        m_nFlags &= ~modalDisable;
        EndModalState();
        if (::GetActiveWindow() == m_hWnd) SendMessage(WM_ACTIVATE, WA_ACTIVE);
    }
    if (bEnable && (m_nFlags & stayActive)) SendMessage(WM_NCACTIVATE, TRUE);
    NotifyFloatingWindows(bEnable ? floatEnable : floatDisable);
}
void CFrameWnd::OnEndSession(int bEnding) {
    auto* app = AfxGetApp();
    if (!bEnding || !app || app->m_pMainWnd != this) return;
    if (IsRestart()) {
        if (CDataRecoveryHandler* handler = app->GetDataRecoveryHandler())
            openmfc::detail::recovery::SetShutdownByRestartManager(handler, TRUE);
    }
    impl__AfxOleSetUserCtrl__YAXH_Z(TRUE);
    impl__CloseAllDocuments_CWinApp__QEAAXH_Z(app, TRUE);
    if (!impl__AfxOleCanExitApp__YAHXZ()) impl__AfxOleSetUserCtrl__YAXH_Z(FALSE);
}
// Shows the help text of the menu item under the cursor.
void CFrameWnd::OnEnterIdle(unsigned int nWhy, CWnd* pWho) {
    CWnd::OnEnterIdle(nWhy, pWho);
    if (nWhy != MSGF_MENU || m_nIDTracking == m_nIDLastMessage) return;
    SetMessageText(m_nIDTracking);
}
int CFrameWnd::OnEraseBkgnd(CDC*) { return static_cast<int>(Default()); }
// F1: the first window from `window` upwards that knows an answer shows it.
static bool AskForHelp(HWND window) {
    for (; window; window = ::GetParent(window))
        if (::SendMessageW(window, messageCommandHelp, 0, 0)) return true;
    return false;
}
void CFrameWnd::OnHelp() {
    CWnd* top = GetTopLevelParent();
    if (AskForHelp(::GetFocus()) || (top && AskForHelp(::GetLastActivePopup(top->m_hWnd)))) return;
    SendMessage(WM_COMMAND, idDefaultHelp);
}
__int64 CFrameWnd::OnHelpHitTest(unsigned __int64, __int64) {
    return m_nIDHelp ? helpBaseResource + m_nIDHelp : 0;
}
__int64 CFrameWnd::OnHelpPromptAddr(unsigned __int64, __int64) {
    return reinterpret_cast<__int64>(&m_retailMiddle.m_dwPromptContext);
}

void CFrameWnd::OnHScroll(unsigned int, unsigned int, CScrollBar*) {
    const MSG* message = GetCurrentMessage();
    if (auto* view = GetActiveView(); view && message) view->SendMessage(WM_HSCROLL, message->wParam, message->lParam);
}
void CFrameWnd::OnIdleUpdateCmdUI() {
    using namespace openmfc::detail::dock;
    constexpr DWORD idleMenu = 0x01;
    constexpr DWORD idleTitle = 0x02;
    auto& flags = m_retailTail.m_dwBorderFlags;
    if (flags & idleMenu) {
        flags &= ~idleMenu;
        OnUpdateFrameMenu(m_retailTail.m_hMenuAlt);
    }
    if (flags & idleTitle) OnUpdateFrameTitle(TRUE);
    if (flags & idleLayout) {
        RecalcLayout((flags & idleNotify) != 0);
        ::UpdateWindow(m_hWnd);
    }
    if (m_nIDTracking != m_nIDLastMessage) ::SendMessageW(m_hWnd, 0x0362, m_nIDTracking, 0);
    flags = 0;
}
LRESULT CFrameWnd::OnIdleUpdateCmdUIMessage(WPARAM, LPARAM) {
    OnIdleUpdateCmdUI();
    return 0;
}

void CFrameWnd::OnInitMenu(CMenu* pMenu) {
    if (auto* hook = InPlaceHook(*this)) hook->OnInitMenu(pMenu);
    Default();
}
void CFrameWnd::OnInitMenuPopup(CMenu* pPopupMenu, unsigned int nIndex, int bSysMenu) {
    if (!pPopupMenu || !pPopupMenu->m_hMenu || bSysMenu) return;
    if (auto* hook = InPlaceHook(*this); hook && hook->OnInitMenuPopup(pPopupMenu, nIndex, bSysMenu))
        return;

    CCmdUI command;
    command.m_pMenu = pPopupMenu;
    int index = 0;
    while (index < ::GetMenuItemCount(pPopupMenu->m_hMenu)) {
        const auto count = ::GetMenuItemCount(pPopupMenu->m_hMenu);
        command.m_nIndex = index;
        command.m_nIndexMax = count;
        command.m_nID = ::GetMenuItemID(pPopupMenu->m_hMenu, index);
        const bool submenu = command.m_nID == UINT(-1);
        const HMENU popup = submenu ? ::GetSubMenu(pPopupMenu->m_hMenu, index) : nullptr;
        command.m_pSubMenu = popup ? CMenu::FromHandle(popup) : nullptr;
        if (popup) command.m_nID = ::GetMenuItemID(popup, 0);
        if (command.m_nID && command.m_nID != UINT(-1)) {
            const BOOL autoDisable = !submenu && m_retailPrefix.m_bAutoMenuEnable && command.m_nID < 0xf000;
            command.DoUpdate(this, autoDisable);
        }
        const auto remaining = ::GetMenuItemCount(pPopupMenu->m_hMenu);
        index = remaining < count ? (std::max)(0, index + 1 - (count - remaining)) : index + 1;
    }
}
__int64 CFrameWnd::OnMenuChar(unsigned int, unsigned int, CMenu*) {
    // The letter was not one of the menu bar that came up for it.
    if (std::exchange(m_retailTail.m_bTempShowMenu, FALSE) && !(m_retailTail.m_dwMenuBarVisibility & menuBarKeepVisible))
        SetMenuBarState(menuBarHidden);
    return Default();
}
void CFrameWnd::OnMenuSelect(unsigned int nItemID, unsigned int nFlags, HMENU hSysMenu) {
    if (auto* hook = InPlaceHook(*this); hook && hook->OnMenuSelect(nItemID, nFlags, hSysMenu)) return;
    if (nFlags == 0xffff) {   // the menu has been closed
        m_nIDTracking = idIdleMessage;
        SendMessage(messageSetMessageString, m_nIDTracking);
        if (CWnd* bar = GetMessageBar()) ::UpdateWindow(bar->m_hWnd);
        // A menu bar that only shows for the menu hides again, but not under the mouse.
        if (!(m_retailTail.m_dwMenuBarVisibility & menuBarKeepVisible) && !m_retailTail.m_bMouseHitMenu)
            SetMenuBarState(menuBarHidden);
        return;
    }
    m_retailTail.m_bTempShowMenu = FALSE;
    // OnEnterIdle shows the text when the menu rests.
    if (!nItemID || (nFlags & (MF_SEPARATOR | MF_POPUP))) m_nIDTracking = 0;
    else if (nItemID >= 0xf000 && nItemID < 0xf1f0) m_nIDTracking = SystemCommandId(nItemID);
    else if (nItemID >= idFirstMdiChild) m_nIDTracking = idMdiChildMessage;
    else m_nIDTracking = nItemID;
}
int CFrameWnd::OnNcActivate(int bActive) {
    if (m_nFlags & stayActive) bActive = TRUE;
    if (!IsWindowEnabled()) bActive = FALSE;
    return static_cast<int>(DefWindowProcW(WM_NCACTIVATE, bActive, 0));
}
void CFrameWnd::OnPaletteChanged(CWnd* pFocusWnd) {
    Default();
    if (auto* hook = InPlaceHook(*this)) hook->OnPaletteChanged(pFocusWnd);
}
__int64 CFrameWnd::OnPopMessageString(unsigned __int64 wParam, __int64 lParam) {
    if (m_nFlags & ignorePopMessage) return 0;
    return SendMessage(messageSetMessageString, wParam, lParam);
}
// Whether the restart manager ends the program, for example to replace its files.
static bool IsRestart() {
    const MSG* message = CWnd::GetCurrentMessage();
    return message && message->lParam == ENDSESSION_CLOSEAPP;
}
int CFrameWnd::OnQueryEndSession() {
    auto* app = AfxGetApp();
    if (!app || app->m_pMainWnd != this) return TRUE;
    // The recovery handler keeps the changes, so the user is not asked.
    return IsRestart() ? app->SupportsRestartManager() : app->SaveAllModified();
}
int CFrameWnd::OnQueryNewPalette() {
    auto* hook = InPlaceHook(*this);
    if (hook && hook->OnQueryNewPalette()) return TRUE;
    return static_cast<int>(Default());
}
int CFrameWnd::OnSetCursor(CWnd*, unsigned int, unsigned int) {
    if (m_retailMiddle.m_bHelpMode) {
        ::SetCursor(HelpCursor());
        return TRUE;
    }
    return static_cast<int>(Default());
}
void CFrameWnd::OnSetFocus(CWnd* pOldWnd) {
    if (m_pViewActive) m_pViewActive->SetFocus();
    else CWnd::OnSetFocus(pOldWnd);
}
__int64 CFrameWnd::OnSetMessageString(unsigned __int64 wParam, __int64 lParam) {
    const UINT previous = m_nIDLastMessage;
    UINT id = static_cast<UINT>(wParam);
    m_nFlags &= ~0x40;
    if (auto* messageBar = GetMessageBar()) {
        CString message;
        auto* text = reinterpret_cast<const wchar_t*>(lParam);
        if (!text && id) {
            if (id == 0xef06 && m_retailTail.m_lpfnCloseProc) id += 0xff;
            GetMessageString(id, message);
            text = message.GetString();
        }
        ::SetWindowTextW(messageBar->m_hWnd, text);
        if (auto* frame = messageBar->GetParentFrame()) {
            frame->m_nIDTracking = id;
            frame->m_nIDLastMessage = id;
        }
    }
    m_nIDTracking = id;
    m_nIDLastMessage = id;
    return previous;
}
// Print preview replaces the main pane, the menu, the accelerators and the
// standard control bars. pState keeps what it needs to bring them back.
void CFrameWnd::OnSetPreviewMode(int bPreview, CPrintPreviewState* pState) {
    if (!pState) return;
    // The bars are swapped: the state gets the visible ones and names those to show.
    const DWORD show = bPreview ? 0 : pState->dwStates;
    pState->dwStates = 0;
    for (UINT i = 0; i < 32; ++i) {
        CControlBar* bar = GetControlBar(idFirstControlBar + i);
        if (!bar) continue;
        const DWORD bit = 1u << i;
        if (bar->IsVisible()) pState->dwStates |= bit;
        ShowControlBar(bar, (show & bit) != 0, TRUE);
    }

    if (bPreview) {
        if (const HWND pane = ::GetDlgItem(m_hWnd, pState->nIDMainPane)) ::ShowWindow(pane, SW_HIDE);
        CMenu* menu = GetMenu();
        pState->hMenu = menu ? menu->m_hMenu : nullptr;
        SetMenu(nullptr);
        pState->hAccelTable = m_hAccelTable;
        LoadAccelTable(MAKEINTRESOURCEW(idPreviewAccelerators));
        m_retailTail.m_lpfnCloseProc = reinterpret_cast<void*>(pState->lpfnCloseProc);
        // The preview window takes the place of the main pane.
        if (const HWND pane = ::GetDlgItem(m_hWnd, AFX_IDW_PANE_FIRST)) ::SetWindowLongPtrW(pane, GWLP_ID, idSavedPane);
        return;
    }
    m_retailTail.m_lpfnCloseProc = nullptr;
    m_hAccelTable = pState->hAccelTable;
    SetMenu(CMenu::FromHandle(pState->hMenu));
    if (const HWND pane = ::GetDlgItem(m_hWnd, idSavedPane)) ::SetWindowLongPtrW(pane, GWLP_ID, AFX_IDW_PANE_FIRST);
    RecalcLayout(TRUE);
    if (const HWND pane = ::GetDlgItem(m_hWnd, pState->nIDMainPane)) ::ShowWindow(pane, SW_SHOW);
}

void CFrameWnd::OnSize(unsigned int nType, int cx, int cy) {
    (void)cx;
    (void)cy;
    Default();
    if (nType != SIZE_MINIMIZED) RecalcLayout(TRUE);
}
void CFrameWnd::OnSysCommand(unsigned int nID, __int64) {
    if (m_retailMiddle.m_bHelpMode) {
        switch (nID & 0xfff0) {   // the commands of the system menu
        case SC_SIZE:
        case SC_MOVE:
        case SC_MINIMIZE:
        case SC_MAXIMIZE:
        case SC_NEXTWINDOW:
        case SC_PREVWINDOW:
        case SC_CLOSE:
        case SC_RESTORE:
        case SC_TASKLIST:
            ShowCommandHelp(*this, SystemCommandId(nID));
            return;
        }
    }
    Default();
}
// The text of a tooltip follows the line break in the string of the command.
BOOL CFrameWnd::OnToolTipText(unsigned int, NMHDR* pNMHDR, __int64* lResult) {
    auto* wide = reinterpret_cast<TOOLTIPTEXTW*>(pNMHDR);
    auto* narrow = reinterpret_cast<TOOLTIPTEXTA*>(pNMHDR);
    UINT_PTR id = pNMHDR->idFrom;
    const bool ansi = pNMHDR->code == TTN_NEEDTEXTA;
    if ((ansi ? narrow->uFlags : wide->uFlags) & TTF_IDISHWND)
        id = static_cast<UINT>(::GetDlgCtrlID(reinterpret_cast<HWND>(id)));
    CString tip;
    if (id) {
        CString full;
        if (!full.LoadString(static_cast<UINT>(id))) return FALSE;
        const int separator = full.Find(L'\n');
        if (separator >= 0) tip = full.Mid(separator + 1).SpanExcluding(L"\n");
    }
    if (ansi) ::WideCharToMultiByte(CP_ACP, 0, tip.GetString(), -1, narrow->szText, static_cast<int>(std::size(narrow->szText)), nullptr, nullptr);
    else lstrcpynW(wide->szText, tip.GetString(), static_cast<int>(std::size(wide->szText)));
    if (lResult) *lResult = 0;
    // The tooltip must appear above the other popups of this application.
    ::SetWindowPos(pNMHDR->hwndFrom, HWND_TOP, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOMOVE | SWP_NOOWNERZORDER);
    return TRUE;
}
void CFrameWnd::OnUpdateContextHelp(CCmdUI* pCmdUI) { pCmdUI->SetCheck(m_retailMiddle.m_bHelpMode ? 1 : 0); }
void CFrameWnd::OnUpdateControlBarMenu(CCmdUI* pCmdUI) {
    if (auto* pBar = GetControlBar(pCmdUI->m_nID)) pCmdUI->SetCheck(pBar->IsVisible() ? 1 : 0);
    else pCmdUI->ContinueRouting();
}
void CFrameWnd::OnUpdateFrameMenu(HMENU hMenuAlt) {
    if (!hMenuAlt) {
        // The active document may bring a menu of its own.
        if (CDocument* document = GetActiveDocument()) hMenuAlt = document->GetDefaultMenu();
        if (!hMenuAlt) hMenuAlt = m_retailPrefix.m_hMenuDefault;
    }
    ::SetMenu(m_hWnd, hMenuAlt);
}
void CFrameWnd::OnUpdateFrameTitle(int bAddToTitle) {
    if (!(GetStyle() & FWS_ADDTOTITLE)) return;   // the application sets the title itself
    if (auto* hook = InPlaceHook(*this); hook && hook->OnUpdateFrameTitle()) return;
    CDocument* document = bAddToTitle ? GetActiveDocument() : nullptr;
    UpdateFrameTitleForDocument(document ? document->GetTitle() : nullptr);
}
void CFrameWnd::OnUpdateKeyIndicator(CCmdUI* pCmdUI) {
    int key;
    switch (pCmdUI->m_nID) {
    case 0xe701: key = VK_CAPITAL; break;
    case 0xe702: key = VK_NUMLOCK; break;
    case 0xe703: key = VK_SCROLL; break;
    case 0xe706: key = VK_KANA; break;
    default:
        pCmdUI->ContinueRouting();
        return;
    }
    pCmdUI->Enable(::GetKeyState(key) & 1);
}
void CFrameWnd::OnVScroll(unsigned int, unsigned int, CScrollBar*) {
    const MSG* message = GetCurrentMessage();
    if (auto* view = GetActiveView(); view && message) view->SendMessage(WM_VSCROLL, message->wParam, message->lParam);
}
// Frame windows are created with new and end with their window.
void CFrameWnd::PostNcDestroy() {
    if (!m_hWnd) delete this;
}
static DWORD HelpContextAt(HWND window, POINT screen, LRESULT hit) {
    if (hit != HTCLIENT) return static_cast<DWORD>(helpBaseNonClient + hit);
    // The innermost child window with a topic decides.
    for (;;) {
        POINT point = screen;
        ::ScreenToClient(window, &point);
        if (const auto context = static_cast<DWORD>(::SendMessageW(window, messageHelpHitTest, 0, MAKELPARAM(point.x, point.y))))
            return context;
        if (!(::GetWindowLongW(window, GWL_STYLE) & WS_CHILD)) return noHelpContext;
        window = ::GetParent(window);
        if (!window) return noHelpContext;
    }
}

// Handles a message that is still in the queue while the help mode is active.
// Returns 0 at its end, with the topic that the user has chosen.
int CFrameWnd::ProcessHelpMsg(MSG& msg, DWORD* pContext) {
    const UINT type = msg.message;
    MSG taken;
    const auto take = [&taken, type] { return ::PeekMessageW(&taken, nullptr, type, type, PM_REMOVE) != 0; };

    if (type == messageExitHelpMode || (type == WM_KEYDOWN && msg.wParam == VK_ESCAPE)) {
        take();
        return FALSE;
    }
    if ((type >= WM_MOUSEFIRST && type <= WM_MOUSELAST) || (type >= WM_NCMOUSEMOVE && type <= WM_NCMBUTTONDBLCLK)) {
        BOOL own = FALSE;
        const HWND window = SetHelpCapture(msg.pt, &own);
        if (!window) {
            if (m_retailMiddle.m_bHelpMode) take();   // it would come back forever
            return TRUE;
        }
        const LPARAM point = MAKELPARAM(msg.pt.x, msg.pt.y);
        const bool click = own && type == WM_LBUTTONDOWN;
        const LRESULT hit = click ? ::SendMessageW(window, WM_NCHITTEST, 0, point) : HTNOWHERE;
        if (hit == HTMENU) {
            // The menu opens and gives help for the chosen command. Without the
            // capture Windows turns the click into one on the menu.
            ::ReleaseCapture();
            if (!::PeekMessageW(&taken, nullptr, WM_NCLBUTTONDOWN, WM_NCLBUTTONDOWN, PM_REMOVE)) {
                take();
                taken = msg;
                taken.hwnd = window;
                taken.message = WM_NCLBUTTONDOWN;
                taken.wParam = HTMENU;
                taken.lParam = point;
            }
            ::DispatchMessageW(&taken);
            return TRUE;
        }
        take();
        if (!own) {
            ::DispatchMessageW(&msg);   // other windows of the application work as usual
            return TRUE;
        }
        if (!click) return TRUE;
        *pContext = HelpContextAt(window, msg.pt, hit);
        return FALSE;
    }
    // Keys do nothing, apart from those for the menu.
    if (take() && !(type >= WM_KEYDOWN && type <= WM_DEADCHAR)) ::DispatchMessageW(&taken);
    return TRUE;
}



// The window at the point. The mouse belongs to the frame while it is above its
// own windows; pOwn tells about that.
HWND CFrameWnd::SetHelpCapture(POINT pt, int* pOwn) {
    if (!m_retailMiddle.m_bHelpMode) return nullptr;
    HWND window = ::WindowFromPoint(pt);
    const HWND desktop = ::GetDesktopWindow();
    if (!window) window = desktop;
    const bool foreign = window != desktop && ::GetWindowThreadProcessId(window, nullptr) != ::GetCurrentThreadId();
    const bool own = !foreign && window != desktop && impl__AfxIsDescendant__YAHPEAUHWND____0_Z(m_hWnd, window);
    if (pOwn) *pOwn = own;
    if (own) {
        // Not while the user works in another frame.
        if (!impl__AfxIsDescendant__YAHPEAUHWND____0_Z(m_hWnd, ::GetActiveWindow())) return nullptr;
        if (::GetCapture() != m_hWnd) ::SetCapture(m_hWnd);
        ::SetCursor(HelpCursor());
    } else {
        if (window == desktop) ::SetCursor(::LoadCursorW(nullptr, IDC_ARROW));
        if (::GetCapture() == m_hWnd) ::ReleaseCapture();
    }
    return foreign ? nullptr : window;
}
int CFrameWnd::SetMenu(CMenu* pMenu) {
    const HMENU menu = pMenu ? pMenu->m_hMenu : nullptr;
    if (m_retailTail.m_dwMenuBarState == menuBarHidden) {
        m_retailTail.m_hMenu = menu;   // for the time when the menu bar shows
        return TRUE;
    }
    return ::SetMenu(m_hWnd, menu);
}

void CFrameWnd::SetMessageText(unsigned int nStringID) { SendMessage(messageSetMessageString, nStringID); }
void CFrameWnd::SetMessageText(const wchar_t* lpszText) {
    SendMessage(messageSetMessageString, 0, reinterpret_cast<LPARAM>(lpszText));
}
void CFrameWnd::SetProgressBarPosition(int nPos) {
    if (!m_hWnd) {
        return;
    }

    auto& state = GetFrameRuntimeState(this);
    int minPos = state.progressMin;
    int maxPos = state.progressMax;
    if (maxPos < minPos) {
        int tmp = minPos;
        minPos = maxPos;
        maxPos = tmp;
    }
    if (nPos < minPos) {
        nPos = minPos;
    } else if (nPos > maxPos) {
        nPos = maxPos;
    }
    state.progressPos = nPos;

    ITaskbarList3* taskbar = AcquireTaskbarList3ForWindow(m_hWnd);
    if (!taskbar) {
        return;
    }
    ULONGLONG total = (maxPos > minPos) ? static_cast<ULONGLONG>(maxPos - minPos) : 1;
    ULONGLONG completed = static_cast<ULONGLONG>(nPos - minPos);
    taskbar->SetProgressValue(m_hWnd, completed, total);
    taskbar->Release();
}
void CFrameWnd::SetProgressBarRange(int nLower, int nUpper) {
    auto& state = GetFrameRuntimeState(this);
    if (nLower <= nUpper) {
        state.progressMin = nLower;
        state.progressMax = nUpper;
    } else {
        state.progressMin = nUpper;
        state.progressMax = nLower;
    }

    if (!m_hWnd) {
        return;
    }
    ITaskbarList3* taskbar = AcquireTaskbarList3ForWindow(m_hWnd);
    if (!taskbar) {
        return;
    }
    ULONGLONG total = (state.progressMax > state.progressMin)
        ? static_cast<ULONGLONG>(state.progressMax - state.progressMin)
        : 1ULL;
    taskbar->SetProgressValue(m_hWnd,
                              static_cast<ULONGLONG>(state.progressPos - state.progressMin),
                              total);
    taskbar->Release();
}
void CFrameWnd::SetProgressBarState(TBPFLAG tbpFlags) {
    if (!m_hWnd) {
        return;
    }
    ITaskbarList3* taskbar = AcquireTaskbarList3ForWindow(m_hWnd);
    if (!taskbar) {
        return;
    }
    taskbar->SetProgressState(m_hWnd, tbpFlags);
    taskbar->Release();
}
int CFrameWnd::SetTaskbarOverlayIcon(unsigned int nTaskbarButtonCreatedMsg, const wchar_t* lpszDescription) {
    if (!m_hWnd) {
        return FALSE;
    }
    if (nTaskbarButtonCreatedMsg) {
        UINT taskbarMsg = ::RegisterWindowMessageW(L"TaskbarButtonCreated");
        if (nTaskbarButtonCreatedMsg != taskbarMsg) {
            return TRUE;
        }
    }

    HICON hIcon = reinterpret_cast<HICON>(::SendMessageW(m_hWnd, WM_GETICON, ICON_SMALL, 0));
    if (!hIcon) {
        hIcon = reinterpret_cast<HICON>(::GetClassLongPtrW(m_hWnd, GCLP_HICON));
    }
    return SetTaskbarOverlayIcon(hIcon, lpszDescription);
}
int CFrameWnd::SetTaskbarOverlayIcon(HICON hIcon, const wchar_t* lpszDescription) {
    if (!m_hWnd) {
        return FALSE;
    }
    ITaskbarList3* taskbar = AcquireTaskbarList3ForWindow(m_hWnd);
    if (!taskbar) {
        return FALSE;
    }
    HRESULT hr = taskbar->SetOverlayIcon(m_hWnd, hIcon, lpszDescription);
    taskbar->Release();
    return SUCCEEDED(hr) ? TRUE : FALSE;
}
// Hides the visible windows that belong to the frame, and shows them again.
void CFrameWnd::ShowOwnedWindows(int bShow) {
    std::vector<HWND> windows;
    for (HWND window = ::GetWindow(::GetDesktopWindow(), GW_CHILD); window; window = ::GetWindow(window, GW_HWNDNEXT))
        if (window != m_hWnd && impl__AfxIsDescendant__YAHPEAUHWND____0_Z(m_hWnd, window)) windows.push_back(window);
    for (HWND handle : windows) {
        auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(handle));
        if (!window) continue;
        if (bShow) {
            if (!(window->m_nFlags & hiddenForNow)) continue;
            window->m_nFlags &= ~hiddenForNow;
            ::ShowWindow(handle, SW_SHOWNOACTIVATE);
        } else if (::IsWindowVisible(handle)) {
            window->m_nFlags |= hiddenForNow;
            ::ShowWindow(handle, SW_HIDE);
        }
    }
}
void CFrameWnd::UpdateFrameTitleForDocument(const wchar_t* lpszDocName) {
    const CString& title = *reinterpret_cast<const CString*>(m_retailTail.m_titleStorage);
    CString document;
    if (lpszDocName) {
        document = lpszDocName;
        // Several windows on one document are numbered.
        if (m_retailPrefix.m_nWindow > 0) document.Format(L"%s:%d", lpszDocName, m_retailPrefix.m_nWindow);
    }
    CString text;
    if (!lpszDocName) text = title;
    else if (GetStyle() & FWS_PREFIXTITLE) text.Format(L"%s - %s", document.GetString(), title.GetString());
    else text.Format(L"%s - %s", title.GetString(), document.GetString());
    impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(m_hWnd, text.GetString());
}
