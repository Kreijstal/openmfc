#define OPENMFC_APPCORE_IMPL
#include "detail/WindowMessageSupport.h"
#include "openmfc/afxole.h"
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" LRESULT MS_ABI impl__AfxProcessWndProcException__YA_JPEAVCException__PEBUtagMSG___Z(CException*,const MSG*);
extern "C" void MS_ABI impl__CenterWindow_CWnd__QEAAXPEAV1__Z(CWnd*,CWnd*);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
namespace openmfc { namespace detail {
void SetSentMessage(MSG& record,HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam,bool refresh) {
    record.hwnd=hwnd;record.message=message;record.wParam=wparam;record.lParam=lparam;
    if(refresh) {
        record.time=static_cast<DWORD>(GetMessageTime());DWORD point=GetMessagePos();
        record.pt={static_cast<short>(LOWORD(point)),static_cast<short>(HIWORD(point))};
    }
}
}}
const MSG* CWnd::GetCurrentMessage() {
    auto* state=AfxGetThreadState();
    if(!state) { impl__AfxThrowInvalidArgException__YAXXZ();return nullptr; }
    MSG& message=state->m_lastSentMsg;
    openmfc::detail::SetSentMessage(message,message.hwnd,message.message,message.wParam,message.lParam,true);
    return &message;
}
int CWnd::SendChildNotifyLastMsg(LONGLONG* result) {
    auto* state=AfxGetThreadState();
    if(!state) { impl__AfxThrowInvalidArgException__YAXXZ();return FALSE; }
    const MSG& message=state->m_lastSentMsg;
    return OnChildNotify(message.message,message.wParam,message.lParam,result);
}
// Symbol: ?SendChildNotifyLastMsg@CWnd@@QEAAHPEA_J@Z
extern "C" BOOL MS_ABI impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(CWnd* self,LONGLONG* result) {return self->SendChildNotifyLastMsg(result);}
// Symbol: ?GetCurrentMessage@CWnd@@KAPEBUtagMSG@@XZ
extern "C" const MSG* MS_ABI impl__GetCurrentMessage_CWnd__KAPEBUtagMSG__XZ() { return CWnd::GetCurrentMessage(); }
namespace openmfc { namespace detail {
void PostInitializeWindow(CWnd* window,const RECT& before,DWORD originalStyle)
{
    const HWND hwnd=window->m_hWnd;
    const DWORD style=static_cast<DWORD>(::GetWindowLongPtrW(hwnd,GWL_STYLE));
    // Child windows are placed by their parent, visible ones by the program.
    if((originalStyle|style)&(WS_CHILD|WS_VISIBLE))return;
    RECT now{};
    if(!::GetWindowRect(hwnd,&now) || now.left!=before.left || now.top!=before.top)return;
    // A dialog that lets the user go on working in its owner stays where the template puts it.
    const HWND owner=::GetWindow(hwnd,GW_OWNER);
    if((owner && ::IsWindowEnabled(owner)) || !window->CheckAutoCenter())return;

    CWnd* reference=nullptr;
    // The user does not see such an owner, so the screen takes its place.
    if(owner && (!::IsWindowVisible(owner) || ::IsIconic(owner)))
        reference=impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetDesktopWindow());
    impl__CenterWindow_CWnd__QEAAXPEAV1__Z(window,reference);
}
} }
// Symbol: ?AfxCallWndProc@@YA_JPEAVCWnd@@PEAUHWND__@@I_K_J@Z
extern "C" LRESULT MS_ABI impl__AfxCallWndProc__YA_JPEAVCWnd__PEAUHWND____I_K_J_Z(
    CWnd* window,HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam)
{
    auto* state=AfxGetThreadState();
    if(!state) { impl__AfxThrowInvalidArgException__YAXXZ();return 0; }
    // An exception that leaves this function also leaves the message it interrupted.
    const MSG previous=state->m_lastSentMsg;
    LRESULT result=0;
    openmfc::detail::SetSentMessage(state->m_lastSentMsg,hwnd,message,wparam,lparam,false);
    try {
        if(message==WM_DESTROY && window->m_pCtrlCont)window->m_pCtrlCont->OnUIActivate(nullptr);
        RECT before{};
        DWORD style=0;
        if(message==WM_INITDIALOG) {
            ::GetWindowRect(hwnd,&before);
            style=static_cast<DWORD>(::GetWindowLongPtrW(hwnd,GWL_STYLE));
        }
        result=window->WindowProc(message,wparam,lparam);
        // The handler can destroy the dialog, and the object with it.
        if(message==WM_INITDIALOG && ::IsWindow(hwnd))openmfc::detail::PostInitializeWindow(window,before,style);
    } catch(CException* error) {
        result=impl__AfxProcessWndProcException__YA_JPEAVCException__PEBUtagMSG___Z(error,&state->m_lastSentMsg);
        error->Delete();
    }
    state->m_lastSentMsg=previous;
    return result;
}

LONGLONG CWnd::Default() {
    const MSG* message=GetCurrentMessage();
    using Procedure=LRESULT (MS_ABI*)(void*,UINT,WPARAM,LPARAM);
    return openmfc::detail::WindowSlot<Procedure>(this,73)(this,message->message,message->wParam,message->lParam);
}
// Symbol: ?Default@CWnd@@IEAA_JXZ
extern "C" LONGLONG MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* self) {return self->Default();}
