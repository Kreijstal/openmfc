#define OPENMFC_APPCORE_IMPL
#include "detail/WindowInputSupport.h"
#include <cstdlib>
#include <cstring>
#include <memory>
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
static_assert(offsetof(CWnd,m_ptGestureFrom)==0x74,"native gesture origin");
static_assert(offsetof(CWnd,m_ulGestureArg)==0x80,"native gesture argument");
static_assert(offsetof(CWnd,m_pCurrentGestureInfo)==0x90,"native gesture buffer");
namespace {
LRESULT Default(CWnd* window)
{
    return window->Default();
}
struct Free { void operator()(void* memory) const { std::free(memory); } };

CPoint ToClient(const CWnd* window,LONG x,LONG y) {
    POINT point{x,y};
    ::ScreenToClient(window->m_hWnd,&point);
    return CPoint(point.x,point.y);
}

void ForgetGesture(CWnd* window) {
    window->m_ptGestureFrom={-1,-1};
    window->m_ulGestureArg=0;
    *window->m_pCurrentGestureInfo={};
}

// The arguments of zoom and pan messages are absolute; the handlers want the
// change since the previous message of the gesture.
BOOL CallGestureHandler(CWnd* window,const GESTUREINFO& info,CPoint from,CPoint point,ULONGLONG before) {
    switch(info.dwID) {
    case GID_ZOOM:
        return window->OnGestureZoom(point,static_cast<LONG>(info.ullArguments-before));
    case GID_PAN:
        return window->OnGesturePan(from,point);
    case GID_ROTATE:
        return window->OnGestureRotate(point,GID_ROTATE_ANGLE_FROM_ARGUMENT(info.ullArguments));
    case GID_TWOFINGERTAP:
        return window->OnGestureTwoFingerTap(point);
    case GID_PRESSANDTAP:
        return window->OnGesturePressAndTap(point,static_cast<LONG>(info.ullArguments));
    default:
        return FALSE;
    }
}
}
// Symbol: ?OnTouchInputs@CWnd@@MEAAHIPEAUtagTOUCHINPUT@@@Z
extern "C" BOOL MS_ABI impl__OnTouchInputs_CWnd__MEAAHIPEAUtagTOUCHINPUT___Z(CWnd* window,UINT count,TOUCHINPUT* inputs)
{
    if(count && !inputs)return FALSE;
    for(UINT index=0;index<count;++index) {
        const CPoint point=ToClient(window,TOUCH_COORD_TO_PIXEL(inputs[index].x),TOUCH_COORD_TO_PIXEL(inputs[index].y));
        if(!window->OnTouchInput(point,static_cast<int>(index),static_cast<int>(count),&inputs[index]))return FALSE;
    }
    return TRUE;
}
// Symbol: ?OnTouchMessage@CWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnTouchMessage_CWnd__IEAA_J_K_J_Z(CWnd* window,WPARAM wparam,LPARAM lparam)
{
    const UINT count=LOWORD(wparam);
    if(!count)return Default(window);
    std::unique_ptr<TOUCHINPUT,Free> inputs(static_cast<TOUCHINPUT*>(std::calloc(count,sizeof(TOUCHINPUT))));
    if(!inputs)impl__AfxThrowMemoryException__YAXXZ();
    const auto handle=reinterpret_cast<HTOUCHINPUT>(lparam);
    if(!::GetTouchInputInfo(handle,count,inputs.get(),sizeof(TOUCHINPUT)))return Default(window);
    const BOOL handled=window->OnTouchInputs(count,inputs.get());
    ::CloseTouchInputHandle(handle);
    return handled ? 0 : Default(window);
}
// Symbol: ?OnTabletQuerySystemGestureStatus@CWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnTabletQuerySystemGestureStatus_CWnd__IEAA_J_K_J_Z(CWnd* window,WPARAM,LPARAM lparam)
{
    const CPoint point=ToClient(window,static_cast<SHORT>(LOWORD(lparam)),static_cast<SHORT>(HIWORD(lparam)));
    return static_cast<LRESULT>(window->GetGestureStatus(point));
}
// Symbol: ?OnGesture@CWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnGesture_CWnd__IEAA_J_K_J_Z(CWnd* window,WPARAM,LPARAM lparam)
{
    if(!window->m_pCurrentGestureInfo) {
        window->m_pCurrentGestureInfo=static_cast<GESTUREINFO*>(std::malloc(sizeof(GESTUREINFO)));
        if(!window->m_pCurrentGestureInfo)impl__AfxThrowMemoryException__YAXXZ();
    }
    GESTUREINFO& info=*window->m_pCurrentGestureInfo;
    info={};
    info.cbSize=sizeof(info);
    const auto handle=reinterpret_cast<HGESTUREINFO>(lparam);
    if(!::GetGestureInfo(handle,&info) || info.hwndTarget!=window->m_hWnd || info.dwID==GID_END) {
        ForgetGesture(window);
        return Default(window);
    }
    const CPoint point=ToClient(window,info.ptsLocation.x,info.ptsLocation.y);
    // The first message of a gesture only sets the state that later ones refer to.
    if(info.dwID==GID_BEGIN || (info.dwFlags & GF_BEGIN)) {
        window->m_ptGestureFrom=point;
        window->m_ulGestureArg=info.ullArguments;
    }
    // Copied because a message loop in the handler can receive another gesture.
    const GESTUREINFO current=info;
    const BOOL handled=CallGestureHandler(window,current,window->m_ptGestureFrom,point,window->m_ulGestureArg);
    window->m_ptGestureFrom=point;
    window->m_ulGestureArg=current.ullArguments;
    // The default procedure closes the handle of a gesture that nobody handled.
    if(!handled)return Default(window);
    ::CloseGestureInfoHandle(handle);
    return 0;
}
LRESULT CWnd::OnGesture(WPARAM wparam,LPARAM lparam)
{
    return impl__OnGesture_CWnd__IEAA_J_K_J_Z(this,wparam,lparam);
}
LRESULT CWnd::OnTouchMessage(ULONGLONG wparam,LONGLONG lparam)
{
    return impl__OnTouchMessage_CWnd__IEAA_J_K_J_Z(this,wparam,lparam);
}
LRESULT CWnd::OnTabletQuerySystemGestureStatus(ULONGLONG wparam,LONGLONG lparam)
{
    return impl__OnTabletQuerySystemGestureStatus_CWnd__IEAA_J_K_J_Z(this,wparam,lparam);
}

ULONG CWnd::GetGestureStatus(CPoint)
{
    // Waiting for press-and-hold would delay every click.
    return TABLET_DISABLE_PRESSANDHOLD;
}
// Symbol: ?GetGestureStatus@CWnd@@MEAAKVCPoint@@@Z
extern "C" ULONG MS_ABI impl__GetGestureStatus_CWnd__MEAAKVCPoint___Z(CWnd* window,CPoint point)
{
    return window->CWnd::GetGestureStatus(point);
}

// Symbol: ?RegisterTouchWindow@CWnd@@QEAAHHK@Z
extern "C" BOOL MS_ABI impl__RegisterTouchWindow_CWnd__QEAAHHK_Z(CWnd* window,BOOL enable,DWORD flags)
{
    return window->RegisterTouchWindow(enable,flags);
}
BOOL CWnd::RegisterTouchWindow(BOOL enable,DWORD flags)
{
    if(!enable) {
        m_bIsTouchWindowRegistered=FALSE;
        return ::UnregisterTouchWindow(m_hWnd);
    }
    m_bIsTouchWindowRegistered=::RegisterTouchWindow(m_hWnd,flags);
    return m_bIsTouchWindowRegistered;
}
int CWnd::IsTouchWindow() const
{
    return m_bIsTouchWindowRegistered;
}
// Symbol: ?IsTouchWindow@CWnd@@QEBAHXZ
extern "C" BOOL MS_ABI impl__IsTouchWindow_CWnd__QEBAHXZ(const CWnd* window)
{
    return window->IsTouchWindow();
}
