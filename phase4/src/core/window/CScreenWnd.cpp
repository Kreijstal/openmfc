// CScreenWnd: covers the screen while the color dialog picks a color from it.
#include "detail/ManualSmallStubImplementationsSupport.h"
#include <cstddef>
#include <new>

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CScreenWnd__KAPEBUAFX_MSGMAP__XZ();
extern "C" int MS_ABI impl__Create_CScreenWnd__UEAAHPEAVCMFCColorDialog___Z(void* pThis, void* pColorDlg);
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
    UINT, HCURSOR, HBRUSH, HICON);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);

namespace {
class ScreenWindow : public CWnd {
public:
    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetThisMessageMap_CScreenWnd__KAPEBUAFX_MSGMAP__XZ();
    }
    using CWnd::Create;
    virtual BOOL Create(CWnd* owner) {
        return impl__Create_CScreenWnd__UEAAHPEAVCMFCColorDialog___Z(this, owner);
    }
    CWnd* dialog = nullptr;
};
static_assert(offsetof(ScreenWindow, dialog) == 0xe8);

CWnd*& Dialog(void* screen) { return static_cast<ScreenWindow*>(screen)->dialog; }

// The dialog follows the mouse in its own coordinates.
void Forward(void* screen, UINT message, UINT flags, long long packed) {
    CWnd* dialog = Dialog(screen);
    if (!dialog || !dialog->m_hWnd) return;
    POINT point{static_cast<LONG>(packed), static_cast<LONG>(packed >> 32)};
    ::MapWindowPoints(static_cast<CWnd*>(screen)->m_hWnd, dialog->m_hWnd, &point, 1);
    ::SendMessageW(dialog->m_hWnd, message, flags, MAKELPARAM(point.x, point.y));
}
}

// Symbol: ??0CScreenWnd@@QEAA@XZ
extern "C" void* MS_ABI impl___0CScreenWnd__QEAA_XZ(void* pThis) {
    return new (pThis) ScreenWindow;
}

// Symbol: ??1CScreenWnd@@UEAA@XZ
extern "C" void MS_ABI impl___1CScreenWnd__UEAA_XZ(void* pThis) {
    static_cast<ScreenWindow*>(pThis)->ScreenWindow::~ScreenWindow();
}

// Symbol: ?Create@CScreenWnd@@UEAAHPEAVCMFCColorDialog@@@Z
extern "C" int MS_ABI impl__Create_CScreenWnd__UEAAHPEAVCMFCColorDialog___Z(void* pThis, void* pColorDlg) {
    Dialog(pThis) = static_cast<CWnd*>(pColorDlg);
    const wchar_t* picker = MAKEINTRESOURCEW(16145);   // IDC_AFXBARRES_COLOR
    const HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(picker, RT_GROUP_CURSOR);
    const wchar_t* type = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
        CS_SAVEBITS, ::LoadCursorW(module, picker), nullptr, nullptr);
    const RECT screen{0, 0, ::GetSystemMetrics(SM_CXSCREEN), ::GetSystemMetrics(SM_CYSCREEN)};
    return static_cast<CWnd*>(pThis)->CreateEx(WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW, type, L"",
        WS_VISIBLE | WS_POPUP, screen, Dialog(pThis), 0);
}

// Symbol: ?OnEraseBkgnd@CScreenWnd@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CScreenWnd__IEAAHPEAVCDC___Z(void*, CDC*) {
    return TRUE;   // the screen below stays visible
}

// Symbol: ?OnLButtonDown@CScreenWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CScreenWnd__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    Forward(pThis, WM_LBUTTONDOWN, nFlags, point);
}

// Symbol: ?OnMouseMove@CScreenWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CScreenWnd__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, long long point) {
    Forward(pThis, WM_MOUSEMOVE, nFlags, point);
}
