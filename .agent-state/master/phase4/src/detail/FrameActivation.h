#pragma once
#include "openmfc/afxwin.h"

namespace openmfc::detail::frame {
// The frame whose destructor destroys its window.
inline thread_local const CFrameWnd* inDestructor = nullptr;

// WM_FLOATSTATUS and its FS_ flags.
constexpr UINT messageFloatStatus = 0x036d;
constexpr WPARAM floatShow = 0x01, floatHide = 0x02, floatActivate = 0x04, floatDeactivate = 0x08,
                 floatEnable = 0x10, floatDisable = 0x20, floatSyncActive = 0x40;

// Whether the windows of the top-level frame look active while `active` is the
// active window: for the frame itself and for its tool windows that ask for it.
inline bool KeepsFrameActive(CWnd* top, HWND active) {
    if (!top || !top->m_hWnd || !active) return false;
    if (active == top->m_hWnd) return true;
    CWnd* window = CWnd::FromHandle(active);
    CWnd* owner = window ? window->GetTopLevelParent() : nullptr;
    return owner && owner->m_hWnd == top->m_hWnd && ::SendMessageW(active, messageFloatStatus, floatSyncActive, 0) != 0;
}
}
