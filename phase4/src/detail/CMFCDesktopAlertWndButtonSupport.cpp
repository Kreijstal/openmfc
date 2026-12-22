#include "CMFCDesktopAlertWndButtonSupport.h"

namespace openmfc::detail::alert {
RECT WorkArea(POINT point) {
    MONITORINFO info{sizeof(info)};
    if (::GetMonitorInfoW(::MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST), &info)) return info.rcWork;
    RECT rect{};
    ::SystemParametersInfoW(SPI_GETWORKAREA, 0, &rect, 0);
    return rect;
}

void Draw(CWnd* wnd, CDC* dc, BOOL dialog) {
    if (!dc || !dc->GetSafeHdc()) return;
    if (dialog) static_cast<CMFCDesktopAlertDialog*>(wnd)->OnDraw(dc);
    else static_cast<CMFCDesktopAlertWnd*>(wnd)->OnDraw(dc);
}

void Paint(CWnd* wnd, BOOL dialog) {
    PAINTSTRUCT ps{};
    HWND hwnd = wnd->m_hWnd;
    HDC hdc = ::BeginPaint(hwnd, &ps);
    if (hdc) {
        CDC* dc = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(hdc);
        if (!dialog && !static_cast<CMFCDesktopAlertWnd*>(wnd)->m_bAnimationIsDone)
            static_cast<CMFCDesktopAlertWnd*>(wnd)->DrawAnimation(dc);
        else Draw(wnd, dc, dialog);
        ::EndPaint(hwnd, &ps);
    }
}

LRESULT Print(CWnd* wnd, WPARAM wp, LPARAM lp, BOOL dialog) {
    if (wp && (lp & PRF_CLIENT)) Draw(wnd, impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(reinterpret_cast<HDC>(wp)), dialog);
    return 0;
}
} // namespace openmfc::detail::alert
