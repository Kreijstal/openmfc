#pragma once

#include "openmfc/afxmfc.h"

namespace openmfc::detail::mdi {
CMDIFrameWnd*& DocumentFrameOverride();
void* CreateClientArea();
void* ExistingClientArea(const CMDIFrameWndEx* frame);
HWND TaskbarWindow(const CMDIChildWndEx* child);
bool CanShowOnTaskbar(CMDIChildWndEx* child);
void SendChildPreview(HWND window, bool thumbnail);

struct TaskbarTab {
    TaskbarTab();
    ~TaskbarTab();
    TaskbarTab(const TaskbarTab&) = delete;
    TaskbarTab& operator=(const TaskbarTab&) = delete;
    HWND Create(CMDIChildWndEx* child, const wchar_t* text);
    HWND Window() const;
    void EnableIconicBitmaps();
    void Invalidate();
private:
    // The exported CMDITabProxyWnd constructor needs a CWnd and one pointer.
    alignas(void*) unsigned char storage[0xf0]{};
};

void DeleteClientArea(void* area);
bool AttachClientArea(void* area, HWND window);
int TabMode(void* area);
CMFCTabCtrl& Tabs(void* area);
const CObList& Groups(void* area);
void SetTabsVisible(void* area, bool visible);
}
