#pragma once
// Drawing of the smart docking guides that Windows blends with the desktop.

#include "openmfc/afxmfc.h"

namespace openmfc::detail {

inline void DrawGuideBitmap(HDC dc, HBITMAP bitmap, const RECT& client) {
    if (!bitmap) return;
    const HDC source = ::CreateCompatibleDC(dc);
    const HGDIOBJ old = ::SelectObject(source, bitmap);
    ::BitBlt(dc, client.left, client.top, client.right - client.left, client.bottom - client.top, source, 0, 0, SRCCOPY);
    ::SelectObject(source, old);
    ::DeleteDC(source);
}

// Gives the window the picture that "draw" makes, with its alpha channel.
template<class Draw>
void UpdateLayeredGuide(CWnd& window, BYTE opacity, Draw draw) {
    RECT client{};
    ::GetClientRect(window.m_hWnd, &client);
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), client.right, client.bottom, 1, 32, BI_RGB};
    void* bits = nullptr;
    const HBITMAP picture = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!picture) return;   // an empty window
    const HDC dc = ::CreateCompatibleDC(nullptr);
    const HGDIOBJ old = ::SelectObject(dc, picture);
    draw(dc, client);
    ::GdiFlush();
    SIZE size{client.right, client.bottom};
    POINT origin{};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, opacity, AC_SRC_ALPHA};
    ::UpdateLayeredWindow(window.m_hWnd, nullptr, nullptr, &size, dc, &origin, 0, &blend, ULW_ALPHA);
    ::SelectObject(dc, old);
    ::DeleteDC(dc);
    ::DeleteObject(picture);
}
}
