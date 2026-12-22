#pragma once

#include "openmfc/afxmfc.h"

namespace openmfc::detail::frame {

// These accessors bridge registered CFrameImpl instances, including those
// belonging to OLE and MDI frames, and toolbar-created menu bars.
CFrameWnd* GetOwner(const void* impl);
CMFCRibbonBar* GetRibbon(const void* impl);
CMFCMenuBar* GetMenuBar(const void* impl);
UINT GetPaneMenuID(const void* impl);
HMENU DefaultMenu(const CMFCMenuBar* bar);
BOOL WindowsDialogCommand(CFrameWnd* frame, UINT& id, CString& text);
bool IsFullScreen(const void* impl);
bool HasVisibleMenuBar(const void* impl);
bool HasOwnerDrawnCaption(const void* impl);
void SetBorder(void* impl, BOOL border);
void ApplyFullScreenBounds(void* impl, MINMAXINFO* bounds);
void AttachMenuBar(CWnd* parent, CMFCMenuBar* bar);
void DetachMenuBar(CMFCMenuBar* bar);
void ReplaceDefaultMenu(CMFCMenuBar* bar, HMENU menu);
void SetMenuBarContents(CMFCMenuBar* bar, HMENU menu, BOOL isDefault, BOOL forceUpdate);
BOOL SetMenu(void* impl, HMENU menu, bool removeFrameMenu);
// Handles the keys and mouse messages that belong to an open menu, the menu bar or the ribbon.
bool HandleFrameInput(void* impl, const MSG& message);
}
