// CFrameWnd — OpenMFC implementation.
// Sources: frame_font_exports.cpp, wincore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FrameFontExportsSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/MenuTearOffSupport.h"
#include "detail/ClassicDockingSupport.h"
#include "detail/WincoreSupport.h"
#include "detail/WindowCreationSupport.h"
#include "openmfc/afxole.h"
#include <algorithm>
#include <cstring>
#include <dde.h>
#include "detail/MessageMapEntries.h"

extern "C" void MS_ABI impl__OnLoadFrame_CFrameImpl__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnCloseFrame_CFrameImpl__IEAAXXZ(void*);

extern "C" BOOL MS_ABI impl__AfxIsDescendant__YAHPEAUHWND____0_Z(HWND ancestor, HWND window);
extern "C" void MS_ABI impl__AfxOleSetUserCtrl__YAXH_Z(int);
extern "C" int MS_ABI impl__AfxOleCanExitApp__YAHXZ();
extern "C" void MS_ABI impl__HideApplication_CWinApp__QEAAXXZ(CWinApp*);
extern "C" void MS_ABI impl__AfxPostQuitMessage__YAXH_Z(int);
extern "C" void MS_ABI impl__CloseAllDocuments_CWinApp__QEAAXH_Z(CWinApp*, int);

namespace {
// Names from the public headers: private messages, FS_* and WF_* flags.
constexpr UINT messageSetMessageString = 0x362, messageDisableModal = 0x36c, messageFloatStatus = 0x36d;
constexpr UINT floatActivate = 0x04, floatDeactivate = 0x08, floatEnable = 0x10, floatDisable = 0x20, floatSyncActive = 0x40;
constexpr UINT stayDisabled = 0x04, stayActive = 0x20, ignorePopMessage = 0x40, modalDisable = 0x80;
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
// Retail data is {CW_USEDEFAULT, CW_USEDEFAULT, 0, 0}; mfc140 RVA 0x3ab470
// contains bytes 00 00 00 80 00 00 00 80 00 00 00 00 00 00 00 00.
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
    (void)pContext;

    HINSTANCE hInst = AfxGetInstanceHandle();
    if (!hInst) {
        hInst = GetModuleHandle(nullptr);
    }

    // Use default class if none specified
    const wchar_t* className = lpszClassName;
    if (!className || className[0] == 0) {
        if (!g_atomOpenMFCClass) {
            g_atomOpenMFCClass = RegisterOpenMFCClass(hInst);
        }
        className = g_szOpenMFCClass;
    }

    // Default style for frame window
    if (dwStyle == 0) {
        dwStyle = WS_OVERLAPPEDWINDOW;
    }

    // Default rect
    RECT useRect = rect;
    if (rect.left == 0 && rect.top == 0 && rect.right == 0 && rect.bottom == 0) {
        useRect.left = CW_USEDEFAULT;
        useRect.top = CW_USEDEFAULT;
        useRect.right = CW_USEDEFAULT;
        useRect.bottom = CW_USEDEFAULT;
    }

    // Load menu if specified
    HMENU hMenu = nullptr;
    if (lpszMenuName) {
        hMenu = ::LoadMenuW(hInst, lpszMenuName);
    }

    // Set up CREATESTRUCT for PreCreateWindow
    CREATESTRUCTW cs = {};
    cs.lpszClass = className;
    cs.lpszName = lpszWindowName;
    cs.style = dwStyle;
    cs.x = useRect.left;
    cs.y = useRect.top;
    cs.cx = (useRect.right == CW_USEDEFAULT) ? CW_USEDEFAULT : (useRect.right - useRect.left);
    cs.cy = (useRect.bottom == CW_USEDEFAULT) ? CW_USEDEFAULT : (useRect.bottom - useRect.top);
    cs.hwndParent = pParentWnd ? pParentWnd->m_hWnd : nullptr;
    cs.hMenu = hMenu;
    cs.hInstance = hInst;
    cs.dwExStyle = dwExStyle;

    // Call PreCreateWindow (virtual)
    // Avoid virtual dispatch: see note in CWnd::Create.
    if (!impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs)) {
        return FALSE;
    }

    // Create the window
    HWND hWnd = CreateWindowExW(
        cs.dwExStyle,
        cs.lpszClass,
        cs.lpszName,
        cs.style,
        cs.x, cs.y, cs.cx, cs.cy,
        cs.hwndParent,
        cs.hMenu,
        cs.hInstance,
        pThis
    );

    if (!hWnd) {
        return FALSE;
    }

    pThis->Attach(hWnd);

    return TRUE;
}
// Symbol: ?PreCreateWindow@CFrameWnd@@MEAAHAEAUtagCREATESTRUCTW@@@Z
// CFrameWnd::PreCreateWindow
// Ordinal: 11791
extern "C" int MS_ABI impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(
    CFrameWnd* pThis, CREATESTRUCTW& cs)
{
    if (!pThis) {
        return FALSE;
    }
    if (cs.style == 0) {
        cs.style = WS_OVERLAPPEDWINDOW;
    }
    if (!cs.lpszClass || cs.lpszClass[0] == 0) {
        if (!g_atomOpenMFCClass) {
            HINSTANCE hInst = AfxGetInstanceHandle();
            if (!hInst) {
                hInst = GetModuleHandle(nullptr);
            }
            if (hInst) {
                g_atomOpenMFCClass = RegisterOpenMFCClass(hInst);
            }
        }
        cs.lpszClass = g_szOpenMFCClass;
    }

    // Reuse the base behavior so any default window checks remain consistent.
    if (!impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs)) {
        return FALSE;
    }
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
    HINSTANCE hInst = AfxGetInstanceHandle();
    if (!hInst) {
        hInst = ::GetModuleHandleW(nullptr);
    }

    // Try to load window title from string table
    wchar_t szTitle[256] = L"OpenMFC Window";
    ::LoadStringW(hInst, nIDResource, szTitle, 256);

    // Try to load menu from resource
    HMENU hMenu = ::LoadMenuW(hInst, MAKEINTRESOURCEW(nIDResource));

    // Try to load icon from resource
    HICON hIcon = ::LoadIconW(hInst, MAKEINTRESOURCEW(nIDResource));
    if (!hIcon) {
        hIcon = ::LoadIconW(nullptr, MAKEINTRESOURCEW(IDI_APPLICATION));
    }

    // Try to load accelerator table
    HACCEL hAccel = ::LoadAcceleratorsW(hInst, MAKEINTRESOURCEW(nIDResource));
    if (hAccel) {
        pThis->m_hAccelTable = hAccel;
    }

    // Store menu resource ID
    pThis->m_nIDHelp = nIDResource;

    RECT rect = {CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT};

    // Create the window with the loaded menu
    int result = impl__Create_CFrameWnd__UEAAHPEB_W0KAEBUtagRECT__PEAVCWnd__0KPEAUCCreateContext___Z(
        pThis,
        nullptr,           // Default class
        szTitle,           // Title from resource
        dwDefaultStyle ? dwDefaultStyle : WS_OVERLAPPEDWINDOW,
        rect,
        pParentWnd,
        MAKEINTRESOURCEW(nIDResource),  // Menu resource ID
        0,                 // No extended style
        pContext
    );

    // Set the menu if window was created successfully
    if (result && pThis->m_hWnd) {
        if (hMenu) {
            ::SetMenu(pThis->m_hWnd, hMenu);
        }
        // Set icon
        if (hIcon) {
            ::SendMessageW(pThis->m_hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
            ::SendMessageW(pThis->m_hWnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);
        }
        if (auto* impl = openmfc::detail::FindTearOffFrameImpl(pThis))
            impl__OnLoadFrame_CFrameImpl__IEAAXXZ(impl);
    }

    return result;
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
    if (!m_hWnd) {
        return;
    }
    int cmd = (nCmdShow == -1) ? SW_SHOW : nCmdShow;
    ::ShowWindow(m_hWnd, cmd);
    ::UpdateWindow(m_hWnd);
}
int CFrameWnd::OnCreate(CREATESTRUCTW* lpcs) {
    if (!m_hWnd) {
        return -1;
    }

    CCreateContext* pContext = nullptr;
    if (lpcs) {
        pContext = reinterpret_cast<CCreateContext*>(lpcs->lpCreateParams);
    }

    return OnCreateHelper(lpcs, pContext) ? 0 : -1;
}
const CRect CFrameWnd::rectDefault = {};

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
    if (!m_hWnd) {
        return;
    }

    int showCmd = nCmdShow > 0 ? nCmdShow : SW_SHOW;
    ::ShowWindow(m_hWnd, showCmd);
    ::BringWindowToTop(m_hWnd);
}
int CFrameWnd::CanEnterHelpMode() {
    return m_hWnd ? TRUE : FALSE;
}

CWnd* CFrameWnd::CreateView(CCreateContext* pContext, unsigned int nID) {
    if (!m_hWnd) return nullptr;
    if (!pContext || !pContext->m_pNewViewClass) {
        HWND existing = nID ? ::GetDlgItem(m_hWnd, static_cast<int>(nID)) : nullptr;
        return existing ? CWnd::FromHandle(existing) : nullptr;
    }

    auto* viewClass = pContext->m_pNewViewClass;
    if (!viewClass->IsDerivedFrom(RUNTIME_CLASS(CView))) return nullptr;
    auto* view = static_cast<CView*>(viewClass->CreateObject());
    if (!view) return nullptr;

    openmfc::detail::WindowCreationOwner owner(view);
    if (auto* document = pContext->m_pCurrentDoc) document->AddView(view);
    view->m_bFrameOwnsView = TRUE;
    RECT bounds{};
    ::GetClientRect(m_hWnd, &bounds);
    if (!view->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE | WS_BORDER,
                      bounds, this, nID, pContext)) return nullptr;
    return owner.Release();
}


void CFrameWnd::EndModalState() {
    if (!m_retailTail.m_cModalStack || --m_retailTail.m_cModalStack || !m_retailTail.m_phWndDisable) return;
    const std::unique_ptr<HWND[]> disabled(std::exchange(m_retailTail.m_phWndDisable, nullptr));
    for (HWND* window = disabled.get(); *window; ++window)
        if (::IsWindow(*window)) ::EnableWindow(*window, TRUE);
}
void CFrameWnd::ExitHelpMode() {
    if (!m_retailMiddle.m_bHelpMode) return;
    m_retailMiddle.m_bHelpMode = FALSE;
    if (m_hWnd && ::GetCapture() == m_hWnd) ::ReleaseCapture();
    ::SetCursor(::LoadCursorW(nullptr, MAKEINTRESOURCEW(IDC_ARROW)));
}


const wchar_t* CFrameWnd::GetIconWndClass(DWORD dwDefaultStyle, unsigned int nIDResource) {
    (void)dwDefaultStyle;
    (void)nIDResource;
    return g_szOpenMFCClass;
}

CMenu* CFrameWnd::GetMenu() const {
    if (!m_hWnd) {
        return nullptr;
    }
    return CMenu::FromHandle(::GetMenu(m_hWnd));
}
int CFrameWnd::GetMenuBarInfo(long id, long lParam, MENUBARINFO* pmbi) const {
    if (!m_hWnd || !pmbi) {
        return FALSE;
    }
    pmbi->cbSize = sizeof(*pmbi);
    return ::GetMenuBarInfo(m_hWnd, id, lParam, pmbi) ? TRUE : FALSE;
}

CWnd* CFrameWnd::GetMessageBar() {
    if (!m_hWnd) {
        return nullptr;
    }
    HWND hWndStatus = ::GetDlgItem(m_hWnd, AFX_IDW_STATUS_BAR);
    return hWndStatus ? CWnd::FromHandle(hWndStatus) : nullptr;
}
void CFrameWnd::GetMessageString(unsigned int nID, CString& rMessage) const {
    rMessage.Empty();
    if (!nID) {
        return;
    }
    wchar_t buffer[1024];
    int len = ::LoadStringW(AfxGetResourceHandle(), nID, buffer, 1024);
    if (len > 0) {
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
    // mfc140u 0x2a03a0. The pending border is applied when the frame lays out its pane.
    if (nBorderCmd == borderGet) {
        if (!m_hWnd || !lpRectBorder) return FALSE;
        RepositionBars(0, 0xffff, AFX_IDW_PANE_FIRST, reposQuery, lpRectBorder);
    } else if (nBorderCmd == borderSet) {
        const RECT border = lpRectBorder ? *lpRectBorder : RECT{};
        auto& current = m_retailMiddle.m_rectBorder;
        if (::EqualRect(&border, &current)) return FALSE;
        current = border;
    }
    return TRUE;
}
// Tells the frame and the tool windows that it owns about a new state. The
// frame draws its caption as active for as long as WF_STAYACTIVE is set.
void CFrameWnd::NotifyFloatingWindows(DWORD flags) {
    CWnd* parent = (GetStyle() & WS_CHILD) ? this : GetTopLevelParent();
    if (!parent) return;
    if (flags & (floatActivate | floatDeactivate)) {
        if (flags & floatActivate) m_nFlags |= stayActive;
        else m_nFlags &= ~stayActive;
        parent->SendMessage(WM_NCACTIVATE, FALSE);
    }
    std::vector<HWND> windows;
    for (HWND window = ::GetWindow(::GetDesktopWindow(), GW_CHILD); window; window = ::GetWindow(window, GW_HWNDNEXT))
        if (impl__AfxIsDescendant__YAHPEAUHWND____0_Z(parent->m_hWnd, window)) windows.push_back(window);
    for (HWND window : windows)
        if (::IsWindow(window)) ::SendMessageW(window, messageFloatStatus, flags, 0);
}
void CFrameWnd::OnActivate(unsigned int nState, CWnd* pWndOther, int bMinimized) {
    Default();
    auto* view = static_cast<CView*>(GetActiveView());
    if (!view) {
        if (auto* frame = GetActiveFrame()) view = static_cast<CView*>(frame->GetActiveView());
    }
    // The frame stays active while one of its own tool windows is.
    CWnd* top = GetTopLevelParent();
    CWnd* active = nState == WA_INACTIVE ? pWndOther : this;
    const bool stay = top && active && (top == active ||
        (top == active->GetTopLevelParent() &&
         (active->m_hWnd == ::GetDesktopWindow() || active->SendMessage(messageFloatStatus, floatSyncActive) != 0)));
    NotifyFloatingWindows(stay ? floatActivate : floatDeactivate);
    if (view && nState != WA_INACTIVE && !bMinimized) view->OnActivateView(TRUE, view, view);
}
__int64 CFrameWnd::OnActivateTopLevel(unsigned __int64 wParam, __int64 lParam) {
    CWnd::OnActivateTopLevel(wParam, lParam);
    ExitHelpMode();
    if (AfxGetMainWnd() == this) {
        auto* view = static_cast<CView*>(GetActiveView());
        if (!view) {
            if (auto* frame = GetActiveFrame()) view = static_cast<CView*>(frame->GetActiveView());
        }
        if (view) view->OnActivateView(FALSE, view, view);
    }
    return 0;
}
// Shows a hidden control bar and hides a visible one.
int CFrameWnd::OnBarCheck(unsigned int nID) {
    CControlBar* pBar = GetControlBar(nID);
    if (!pBar) return FALSE;
    ShowControlBar(pBar, !pBar->IsVisible(), FALSE);
    return TRUE;
}
BOOL CFrameWnd::OnChevronPushed(unsigned int nIndex, NMHDR* pNMHDR, __int64* lResult) {
    (void)nIndex;
    (void)pNMHDR;
    // Base frame has no rebar chevron popup to expand; report "not handled" so
    // the notification falls through to default processing.
    if (lResult) {
        *lResult = 0;
    }
    return FALSE;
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
    const HWND window = m_hWnd;
    if (!window) return;
    if (auto* impl = openmfc::detail::FindTearOffFrameImpl(this)) {
        impl__OnCloseFrame_CFrameImpl__IEAAXXZ(impl);
        if (!::IsWindow(window)) return;
    }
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
int CFrameWnd::OnCommand(unsigned __int64 wParam, __int64 lParam) {
    (void)lParam;
    unsigned int nID = static_cast<unsigned int>(LOWORD(static_cast<WPARAM>(wParam)));
    int nCode = static_cast<int>(HIWORD(static_cast<WPARAM>(wParam)));
    if (OnCmdMsg(nID, nCode, nullptr, nullptr)) {
        return TRUE;
    }
    return CWnd::OnCommand(static_cast<uintptr_t>(wParam), static_cast<intptr_t>(lParam));
}
// WM_COMMANDHELP carries a numeric help context in LPARAM (0x29d240).
// The application slot at 0x320d58 + 0x1a0 is WinHelpInternal.
extern "C" void MS_ABI impl__WinHelpInternal_CWinApp__UEAAX_KI_Z(CWinApp*, ULONG_PTR, UINT);
__int64 CFrameWnd::OnCommandHelp(unsigned __int64, __int64 context) {
    if (!context)
        context = IsTracking() ? 0x10000u + GetTrackingID() : 0x20000u + m_nIDHelp;
    if (!context) return FALSE;
    if (auto* app = AfxGetApp())
        app->WinHelpInternal(static_cast<ULONG_PTR>(context), HELP_CONTEXT);
    return TRUE;
}
void CFrameWnd::OnContextHelp() {
    OnHelp();
}
int CFrameWnd::OnCreateClient(CREATESTRUCTW* lpcs, CCreateContext* pContext) {
    (void)lpcs;
    if (!m_hWnd) {
        return FALSE;
    }

    CWnd* pClient = CreateView(pContext, AFX_IDW_PANE_FIRST);
    if (pClient && pClient->m_hWnd) {
        ::ShowWindow(pClient->m_hWnd, SW_SHOW);
    }

    return pClient || !pContext || !pContext->m_pNewViewClass;
}
int CFrameWnd::OnCreateHelper(CREATESTRUCTW* lpcs, CCreateContext* pContext) {
    ::DragAcceptFiles(m_hWnd, TRUE);
    return OnCreateClient(lpcs, pContext);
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
    auto* pApp = AfxGetApp();
    if (pApp && pApp->m_pMainWnd == this) {
        pApp->m_pMainWnd = nullptr;
    }
    RemoveFrameWnd();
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
void CFrameWnd::OnHelp() {
    SetMessageText(L"Help requested");
    if (m_nIDHelp) {
        CString message;
        message.Format(L"Help topic id: %u", m_nIDHelp);
        SetMessageText(message.GetString());
    }
}
__int64 CFrameWnd::OnHelpHitTest(unsigned __int64, __int64) {
    return m_nIDHelp ? 0x20000 + m_nIDHelp : 0;   // HID_BASE_RESOURCE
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

namespace {
COleFrameHook* FrameMenuHook(const CFrameWnd& frame) {
    COleFrameHook* hook = nullptr;
    std::memcpy(&hook, frame.m_retailMiddle.m_pNotifyHook, sizeof(hook));
    return hook;
}
}

void CFrameWnd::OnInitMenu(CMenu* pMenu) {
    if (auto* hook = FrameMenuHook(*this)) hook->OnInitMenu(pMenu);
}
void CFrameWnd::OnInitMenuPopup(CMenu* pPopupMenu, unsigned int nIndex, int bSysMenu) {
    if (!pPopupMenu || !pPopupMenu->m_hMenu || bSysMenu) return;
    if (auto* hook = FrameMenuHook(*this); hook && hook->OnInitMenuPopup(pPopupMenu, nIndex, bSysMenu))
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
// mfc140u 0x2a1010 clears the temporary menu before default handling.
__int64 CFrameWnd::OnMenuChar(unsigned int, unsigned int, CMenu*) {
    if (m_retailTail.m_bTempShowMenu) {
        m_retailTail.m_bTempShowMenu = FALSE;
        if (!(m_retailTail.m_dwMenuBarVisibility & 1)) SetMenuBarState(2);
    }
    return Default();
}
void CFrameWnd::OnMenuSelect(unsigned int nItemID, unsigned int nFlags, HMENU hSysMenu) {
    if (!m_hWnd) {
        return;
    }
    if (auto* hook = FrameMenuHook(*this); hook && hook->OnMenuSelect(nItemID, nFlags, hSysMenu))
        return;
    if (nItemID == 0 || nItemID == 0xFFFF) {
        SetMessageText(L"");
        return;
    }
    CString text;
    GetMessageString(nItemID, text);
    SetMessageText(text.GetString());
}
int CFrameWnd::OnNcActivate(int bActive) {
    if (m_nFlags & stayActive) bActive = TRUE;
    if (!IsWindowEnabled()) bActive = FALSE;
    return static_cast<int>(DefWindowProcW(WM_NCACTIVATE, bActive, 0));
}
void CFrameWnd::OnPaletteChanged(CWnd*) { Default(); }
__int64 CFrameWnd::OnPopMessageString(unsigned __int64 wParam, __int64 lParam) {
    if (m_nFlags & ignorePopMessage) return 0;
    return SendMessage(messageSetMessageString, wParam, lParam);
}
int CFrameWnd::OnQueryEndSession() {
    auto* app = AfxGetApp();
    return !app || app->m_pMainWnd != this || app->SaveAllModified();
}
int CFrameWnd::OnQueryNewPalette() { return static_cast<int>(Default()); }
int CFrameWnd::OnSetCursor(CWnd*, unsigned int, unsigned int) {
    if (m_retailMiddle.m_bHelpMode) {
        ::SetCursor(::LoadCursorW(nullptr, MAKEINTRESOURCEW(IDC_HELP)));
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
void CFrameWnd::OnSetPreviewMode(int bPreview, CPrintPreviewState* pState) {
    // Entering print preview hides the frame's control bars so the preview view
    // owns the client area; leaving it restores them. This is the real,
    // observable frame behavior for WM print-preview mode.
    (void)pState;
    if (!m_hWnd) {
        return;
    }
    for (auto* node = ControlBars(this).m_pNodeHead; node; node = node->pNext) {
        auto* pBar = static_cast<CControlBar*>(node->data);
        if (pBar) {
            ShowControlBar(pBar, bPreview ? FALSE : TRUE, FALSE);
        }
    }
}

void CFrameWnd::OnSize(unsigned int nType, int cx, int cy) {
    (void)cx;
    (void)cy;
    Default();
    if (nType != SIZE_MINIMIZED) RecalcLayout(TRUE);
}
void CFrameWnd::OnSysCommand(unsigned int, __int64) { Default(); }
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
    // Install the frame's menu (MDI passes the active child's menu as hMenuAlt;
    // SDI passes null to keep the current one). Set and redraw the menu bar so
    // the change is visible.
    if (!m_hWnd) {
        return;
    }
    HMENU hMenu = hMenuAlt ? hMenuAlt : ::GetMenu(m_hWnd);
    if (hMenu) {
        ::SetMenu(m_hWnd, hMenu);
        ::DrawMenuBar(m_hWnd);
    }
}
void CFrameWnd::OnUpdateFrameTitle(int bAddToTitle) {
    // Compose the caption bar text: "<document> - <app>" when the frame adds the
    // active document's title, otherwise just the app name. This updates the
    // window title (SetWindowText) — never the status/message line.
    CDocument* pDoc = bAddToTitle ? GetActiveDocument() : nullptr;
    UpdateFrameTitleForDocument(pDoc ? pDoc->GetTitle() : nullptr);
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
int CFrameWnd::ProcessHelpMsg(MSG& msg, DWORD* pContext) {
    (void)pContext;
    if (!m_hWnd) {
        return 0;
    }
    if (msg.message == WM_HELP) {
        OnHelp();
        return 1;
    }
    return 0;
}



HWND CFrameWnd::SetHelpCapture(POINT pt, int* pHit) {
    if (!m_hWnd) {
        if (pHit) {
            *pHit = HTNOWHERE;
        }
        return nullptr;
    }

    if (pHit) {
        *pHit = HTCLIENT;
    }
    return m_hWnd;
}
int CFrameWnd::SetMenu(CMenu* pMenu) {
    if (!m_hWnd) {
        return FALSE;
    }
    HMENU hMenu = pMenu ? pMenu->m_hMenu : nullptr;
    ::SetMenu(m_hWnd, hMenu);
    ::DrawMenuBar(m_hWnd);
    return TRUE;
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
void CFrameWnd::ShowOwnedWindows(int bShow) {
    if (!m_hWnd) {
        return;
    }

    for (HWND hWndChild = ::GetTopWindow(nullptr); hWndChild; hWndChild = ::GetWindow(hWndChild, GW_HWNDNEXT)) {
        HWND hOwner = ::GetWindow(hWndChild, GW_OWNER);
        while (hOwner) {
            if (hOwner == m_hWnd) {
                ::ShowWindow(hWndChild, bShow ? SW_SHOW : SW_HIDE);
                break;
            }
            hOwner = ::GetWindow(hOwner, GW_OWNER);
        }
    }
}
void CFrameWnd::UpdateFrameTitleForDocument(const wchar_t* lpszDocName) {
    const wchar_t* baseName = L"OpenMFC";
    if (AfxGetApp() && AfxGetApp()->m_pszAppName && AfxGetApp()->m_pszAppName[0] != L'\0') {
        baseName = AfxGetApp()->m_pszAppName;
    }

    std::wstring text = baseName;
    if (lpszDocName && lpszDocName[0] != L'\0') {
        text = std::wstring(lpszDocName) + L" - " + text;
    }

    if (m_hWnd) {
        ::SetWindowTextW(m_hWnd, text.c_str());
    }
}
