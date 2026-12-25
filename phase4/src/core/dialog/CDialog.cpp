// CDialog — OpenMFC implementation.
// Sources: dlgcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcoreSupport.h"
#include "detail/WindowMessageSupport.h"

// ---- sibling impl__ exports called by the bodies below ----------------------
// Each matches a definition that exists today; the defining file is named.
extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CCmdTarget* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo); // core/runtime/CCmdTarget.cpp
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);     // core/window/CWnd.cpp
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();            // core/app/Globals.cpp
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t* lpszResource, const wchar_t* lpszType);                            // core/runtime/Globals.cpp
extern "C" int MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();
extern "C" void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
extern "C" HWND MS_ABI impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(HWND, HWND*);
extern "C" HWND__* MS_ABI impl__Detach_CWnd__QEAAPEAUHWND____XZ(CWnd* pThis);        // core/window/Thunks.cpp
extern "C" void MS_ABI impl__DoEnableModeless_CWinApp__SAXH_Z(int bEnable);          // core/app/CWinApp.cpp

namespace {

// The template is in memory from GlobalAlloc or a resource from LoadResource. Unlocked memory stays
// where it is, Windows moves it only when its size changes.
const DLGTEMPLATE* TemplateIn(HGLOBAL data) {
    if (const void* memory = ::GlobalLock(data)) {
        ::GlobalUnlock(data);
        return static_cast<const DLGTEMPLATE*>(memory);
    }
    return static_cast<const DLGTEMPLATE*>(::LockResource(data));
}

const DLGTEMPLATE* IndirectTemplateOf(CDialog* dialog) {
    return dialog->m_hDialogTemplate
        ? TemplateIn(dialog->m_hDialogTemplate)
        : dialog->m_lpDialogTemplate;
}

const DLGTEMPLATE* LoadDialogTemplate(const wchar_t* name, HINSTANCE& module) {
    module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_DIALOG);
    const auto resource = ::FindResourceW(module, name, RT_DIALOG);
    const auto data = resource ? ::LoadResource(module, resource) : nullptr;
    return data ? static_cast<const DLGTEMPLATE*>(::LockResource(data)) : nullptr;
}

struct ExtendedTemplate {          // the documented DLGTEMPLATEEX up to the position
    WORD version, signature;
    DWORD helpId, exStyle, style;
    WORD itemCount;
    short x, y;
};

const ExtendedTemplate* ExtendedTemplateOf(const DLGTEMPLATE* data) {
    const auto* extended = reinterpret_cast<const ExtendedTemplate*>(data);
    return extended->signature == 0xFFFF ? extended : nullptr;
}

} // namespace

// Symbol: ?CheckAutoCenter@CDialog@@UEAAHXZ
extern "C" int MS_ABI impl__CheckAutoCenter_CDialog__UEAAHXZ(CDialog* pThis) {
    // Only a template without a position of its own is centered. A dialog of another origin always is.
    HINSTANCE module;
    const DLGTEMPLATE* data = pThis->m_lpszTemplateName
        ? LoadDialogTemplate(pThis->m_lpszTemplateName, module) : IndirectTemplateOf(pThis);
    if (!data) return TRUE;
    constexpr DWORD placed = DS_CENTER | DS_CENTERMOUSE | DS_ABSALIGN;
    if (const auto* extended = ExtendedTemplateOf(data))
        return !(extended->style & placed) && !extended->x && !extended->y;
    return !(data->style & placed) && !data->x && !data->y;
}
// Symbol: ?PreTranslateMessage@CDialog@@UEAAHPEAUtagMSG@@@Z
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CDialog__UEAAHPEAUtagMSG___Z(
    CDialog* dialog, MSG* message) {
    if (!dialog || !message) return FALSE;
    if (dialog->CWnd::PreTranslateMessage(message)) return TRUE;

    const auto* frame = dialog->GetTopLevelFrame();
    if (frame && frame->m_retailMiddle.m_bHelpMode) return FALSE;

    if (message->message == WM_KEYDOWN &&
        (message->wParam == VK_ESCAPE || message->wParam == VK_CANCEL) &&
        (::GetWindowLongW(message->hwnd, GWL_STYLE) & ES_MULTILINE)) {
        wchar_t className[32]{};
        if (::GetClassNameW(message->hwnd, className, _countof(className)) &&
            ::CompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE, className, -1, L"Edit", -1) == CSTR_EQUAL) {
            const HWND cancel = ::GetDlgItem(dialog->m_hWnd, IDCANCEL);
            if (!cancel || ::IsWindowEnabled(cancel)) {
                ::SendMessageW(dialog->m_hWnd, WM_COMMAND, IDCANCEL, 0);
                return TRUE;
            }
        }
    }
    return dialog->PreTranslateInput(message);
}
namespace {
BOOL CreateIndirectWindow(CDialog* self,const DLGTEMPLATE* data,CWnd* parent,HINSTANCE module) {
    if(!self || !data)return FALSE;
    return self->CreateDlgIndirect(data, parent ? parent : AfxGetMainWnd(), module);
}
}
// Symbol: ?Create@CDialog@@UEAAHPEB_WPEAVCWnd@@@Z
extern "C" BOOL MS_ABI impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z(
    CDialog* self, const wchar_t* name, CWnd* parent) {
    if (!self || !name) return FALSE;
    self->m_lpszTemplateName = name;
    if (!self->m_nIDHelp && IS_INTRESOURCE(name)) {
        self->m_nIDHelp = LOWORD(reinterpret_cast<UINT_PTR>(name));
    }
    HINSTANCE module;
    const auto* data = LoadDialogTemplate(name, module);
    if (!data) return FALSE;
    self->m_lpDialogInit = nullptr;
    return CreateIndirectWindow(self, data, parent, module);
}

// Symbol: ?Create@CDialog@@UEAAHIPEAVCWnd@@@Z
extern "C" BOOL MS_ABI impl__Create_CDialog__UEAAHIPEAVCWnd___Z(
    CDialog* self, UINT id, CWnd* parent) {
    return impl__Create_CDialog__UEAAHPEB_WPEAVCWnd___Z(self, MAKEINTRESOURCEW(id), parent);
}

// Symbol: ?CreateIndirect@CDialog@@IEAAHPEAXPEAVCWnd@@PEAUHINSTANCE__@@@Z
extern "C" BOOL MS_ABI impl__CreateIndirect_CDialog__IEAAHPEAXPEAVCWnd__PEAUHINSTANCE_____Z(CDialog* self,HGLOBAL data,CWnd* parent,HINSTANCE module) {
    self->m_lpDialogInit=nullptr;
    return CreateIndirectWindow(self,TemplateIn(data),parent,module);
}
// Symbol: ?CreateIndirect@CDialog@@IEAAHPEBUDLGTEMPLATE@@PEAVCWnd@@PEAXPEAUHINSTANCE__@@@Z
extern "C" BOOL MS_ABI impl__CreateIndirect_CDialog__IEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAXPEAUHINSTANCE_____Z(CDialog* self,const DLGTEMPLATE* data,CWnd* parent,void* init,HINSTANCE module) {
    self->m_lpDialogInit=init;return CreateIndirectWindow(self,data,parent,module);
}
// Symbol: ?CreateIndirect@CDialog@@UEAAHPEAXPEAVCWnd@@@Z
extern "C" int MS_ABI impl__CreateIndirect_CDialog__UEAAHPEAXPEAVCWnd___Z(
    CDialog* pThis, void* lpDialogTemplate, CWnd* pParentWnd) {
    return impl__CreateIndirect_CDialog__IEAAHPEAXPEAVCWnd__PEAUHINSTANCE_____Z(
        pThis, lpDialogTemplate, pParentWnd, nullptr);
}
// Symbol: ?CreateIndirect@CDialog@@UEAAHPEBUDLGTEMPLATE@@PEAVCWnd@@PEAX@Z
extern "C" int MS_ABI impl__CreateIndirect_CDialog__UEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAX_Z(
    CDialog* pThis, const DLGTEMPLATE* lpDialogTemplate, CWnd* pParentWnd, void* lpDialogInit) {
    return impl__CreateIndirect_CDialog__IEAAHPEBUDLGTEMPLATE__PEAVCWnd__PEAXPEAUHINSTANCE_____Z(
        pThis, lpDialogTemplate, pParentWnd, lpDialogInit, nullptr);
}
// Symbol: ?GetRuntimeClass@CDialog@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CDialog__UEBAPEAUCRuntimeClass__XZ(
    const CDialog* pThis) {
    return CDialog::GetThisClass();
}
// Symbol: ?GetThisClass@CDialog@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDialog__SAPEAUCRuntimeClass__XZ() {
    return CDialog::GetThisClass();
}
// Symbol: ?OnCmdMsg@CDialog@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CDialog__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CDialog* pThis, UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    if (impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(pThis, nID, nCode, pExtra, pHandlerInfo))
        return TRUE;
    // Commands of the program, but not those of controls and of the system, go on to the owner.
    const bool routed = (nCode == CN_COMMAND || nCode == CN_UPDATE_COMMAND_UI) && (nID & 0x8000) && nID < 0xF000;
    if (!routed) return FALSE;
    CWnd* owner = CWnd::FromHandle(::GetParent(pThis->m_hWnd));
    if (owner && owner->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) return TRUE;
    CWinThread* thread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    return thread && thread->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}
// Symbol: ?PostModal@CDialog@@IEAAXXZ
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog* pThis) {
    impl__AfxUnhookWindowCreate__YAHXZ();
    pThis->Detach();
    if (::IsWindow(pThis->m_hWndTop)) ::EnableWindow(pThis->m_hWndTop, TRUE);
    pThis->m_hWndTop = nullptr;
    if (AfxGetApp()) impl__DoEnableModeless_CWinApp__SAXH_Z(TRUE);
}
// Symbol: ?PreModal@CDialog@@IEAAPEAUHWND__@@XZ
extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog* pThis) {
    if (AfxGetApp()) impl__DoEnableModeless_CWinApp__SAXH_Z(FALSE);
    const HWND owner = impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(
        pThis->m_pParentWnd ? pThis->m_pParentWnd->GetSafeHwnd() : nullptr, &pThis->m_hWndTop);
    impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(pThis);
    return owner;
}

// Symbol: ?DoModal@CDialog@@UEAA_JXZ
extern "C" INT_PTR MS_ABI impl__DoModal_CDialog__UEAA_JXZ(CDialog* dialog) {
    if (!dialog || dialog->m_hWnd) return -1;

    HINSTANCE module = AfxGetResourceHandle();
    const DLGTEMPLATE* data = dialog->m_lpszTemplateName
        ? LoadDialogTemplate(dialog->m_lpszTemplateName, module) : IndirectTemplateOf(dialog);
    if (!data) return -1;

    HWND owner = nullptr;
    CWnd* disabledFrame = nullptr;
    bool restoreOwner = false;
    auto finish = [&] {
        if (disabledFrame) disabledFrame->EnableWindow(TRUE);
        if (restoreOwner) ::EnableWindow(owner, TRUE);
        if (owner && ::GetActiveWindow() == dialog->m_hWnd) ::SetActiveWindow(owner);
        dialog->DestroyWindow();
        impl__PostModal_CDialog__IEAAXXZ(dialog);
    };

    try {
        owner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(dialog);
        impl__AfxUnhookWindowCreate__YAHXZ();
        if (owner && owner != ::GetDesktopWindow() && ::IsWindowEnabled(owner)) {
            ::EnableWindow(owner, FALSE);
            restoreOwner = true;
            CWnd* frame = AfxGetMainWnd();
            if (frame && frame->IsFrameWnd() && frame->IsWindowEnabled()) {
                frame->EnableWindow(FALSE);
                disabledFrame = frame;
            }
        }

        auto* parent = CWnd::FromHandle(owner);
        impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(dialog);
        if (!dialog->CreateRunDlgIndirect(data, parent, module) && !dialog->m_bClosedByEndDialog) {
            dialog->CreateRunDlgIndirect(data, CWnd::FromHandle(owner), AfxGetInstanceHandle());
        }
    } catch (CException* error) {
        if (error) error->Delete();
    } catch (...) {
        dialog->m_bClosedByEndDialog = FALSE;
        finish();
        throw;
    }
    dialog->m_bClosedByEndDialog = FALSE;
    finish();
    return dialog->m_nModalResult;
}
