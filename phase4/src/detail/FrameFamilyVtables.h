#pragma once
#include <cstddef>
extern void* const g_retailVft_CFrameWndEx[];
extern void* const g_retailVft_CMDIFrameWndEx[];
extern void* const g_retailVft_CMDIChildWndEx[];
extern void* const g_retailVft_CDockingManager[];
extern void* const g_retailVft_CDockablePane[];
extern void* const g_retailVft_CWinAppEx[];
extern void* const g_retailVft_CContextMenuManager[];
extern void* const g_retailVft_CKeyboardManager[];
extern void* const g_retailVft_CUserToolsManager[];
extern void* const g_retailVft_CFrameImpl[];
extern void* const g_retailVft_CMFCMenuBar[];
extern void* const g_retailVft_CMFCPopupMenuBar[];
void* const* RetailColorBarVft();
void* const* RetailColorPopupVft();
extern void* const g_retailVft_CMFCPopupMenu[];
extern void* const g_retailVft_CMFCToolBarMenuButtonsButton[];
extern void* const g_retailVft_CGlobalUtils[];
namespace openmfc::detail {
inline void InstallRetailVft(void* object, void* const* table) {
    *static_cast<void* const**>(object) = table;
}
}

extern void* const g_retailVft_CMDIClientAreaWnd[];
extern void* const g_retailVft_CMDITabProxyWnd[];

extern void* const g_retailVft_CScrollBar[92];
extern void* const g_retailVft_CToolTipCtrl[93];

namespace openmfc::detail {
inline bool HasRetailFrameFamilyVft(const void* object) {
    if (!object) return false;
    auto* table = *static_cast<void* const* const*>(object);
    return table == g_retailVft_CFrameWndEx ||
           table == g_retailVft_CMDIFrameWndEx ||
           table == g_retailVft_CMDIChildWndEx ||
           table == g_retailVft_CDockingManager ||
           table == g_retailVft_CDockablePane ||
           table == g_retailVft_CWinAppEx ||
           table == g_retailVft_CContextMenuManager ||
           table == g_retailVft_CKeyboardManager ||
           table == g_retailVft_CUserToolsManager ||
           table == g_retailVft_CFrameImpl ||
           table == g_retailVft_CMFCMenuBar ||
           table == g_retailVft_CMFCPopupMenuBar ||
           table == RetailColorBarVft() ||
           table == g_retailVft_CMFCPopupMenu ||
           table == g_retailVft_CMFCToolBarMenuButtonsButton ||
           table == g_retailVft_CGlobalUtils ||
           table == g_retailVft_CMDIClientAreaWnd ||
           table == g_retailVft_CMDITabProxyWnd ||
           table == g_retailVft_CScrollBar ||
           table == g_retailVft_CToolTipCtrl;
}
}

extern void* const g_retailVft_CUserTool[9];
