#pragma once

#include "openmfc/afxmfc.h"

#include <cstddef>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace openmfc::docking_state {

// Keep button addresses stable across array growth and hold them alive during
// drawing, which may reenter the pane and replace the button list.
using CaptionButtons = std::vector<std::shared_ptr<CMFCCaptionButton>>;

struct DockingTooltipState {
    HWND target = nullptr;
    UINT id = 0;
    RECT rect{};
    std::wstring text;
};

struct PaneAutoHideRestore {
    CDockingManager* manager = nullptr;
    HWND parent = nullptr;
    HWND frame = nullptr;
    HWND divider = nullptr;
    HWND previousDivider = nullptr;
    RECT bounds{};
    DWORD alignment = 0;
    BOOL hasGripper = FALSE;
    BOOL visible = FALSE;
    BOOL dividerVisible = FALSE;
    bool registered = false;
    bool hidden = false;
    bool floating = false;
    bool tabVisible = false;
    bool tabActive = false;
    bool reservedDivider = false;
};

struct PaneFloatRestore {
    HWND parent = nullptr;
    HWND owner = nullptr;
    HWND divider = nullptr;
    HWND tabGroup = nullptr;
    CDockingPanesRow* row = nullptr;
    RECT bounds{};
    DWORD style = 0;
    int tabIndex = -1;
    bool detachable = true;
    bool dividerVisible = false;
    bool reservedDivider = false;
};

// pThis-keyed fallback state for members that the compact public pane classes
// cannot hold. Retail offsets are recorded beside each value; these fields are
// not overlays and must be accessed through this map, never by adding the
// retail offset to a local CBasePane/CDockablePane allocation.
struct PaneCoreState {
    CWnd* parent = nullptr;
    HWND tabWindow = nullptr;
    HWND floatingFrame = nullptr;
    std::optional<PaneFloatRestore> floatRestore;
    CSize minSize = CSize(0, 0);
    CRect recentRect = CRect(0, 0, 0, 0);
    BOOL visible = FALSE;
    DWORD alignment = 0;
    DWORD enabledDocking = 0;
    DWORD autoHideAlignment = 0;
    BOOL canFloat = TRUE;
    BOOL canAutoHide = FALSE;
    BOOL hasGripper = FALSE;
    BOOL autoHideMode = FALSE;
    BOOL tabbed = FALSE;
    void* autoHideBar = nullptr;                  // retail CMFCAutoHideBar* m_pAutoHideBar +0x480
    CMFCAutoHideButton* autoHideButton = nullptr; // m_pAutoHideButton +0x478
    std::optional<PaneAutoHideRestore> autoHideRestore;

    CaptionButtons captionButtons;                 // CDockablePane m_arrButtons +0x488
    CRuntimeClass* tabbedControlBarRTC = nullptr;   // CDockablePane m_pTabbedControlBarRTC +0x4b0
    CToolTipCtrl* toolTip = nullptr;                // CDockablePane m_pToolTip +0x4b8
    HWND defaultSliderHwnd = nullptr;               // CDockablePane m_hDefaultSlider +0x4c0
    HWND restoredDefaultSliderHwnd = nullptr;       // CDockablePane m_hRestoredDefaultSlider +0x4c8
    UINT hotCaptionButtonID = 0;                    // CDockablePane m_nHot +0x4d0
    UINT hitCaptionButtonID = 0;                    // CDockablePane m_nHit +0x4d4
    BOOL captionButtonsCaptured = FALSE;            // CDockablePane m_bCaptionButtonsCaptured +0x4d8
    DockingTooltipState* toolTips = nullptr;         // semantic tooltip registrations, side storage
    std::size_t toolTipCount = 0;
    std::size_t toolTipCapacity = 0;

    // CBaseTabbedPane is 0x4d8 locally. Its CArray member starts at +0x4f0;
    // these side-table values model the CArray payload, not retail in-object
    // fields. Offsets are established by FillDefaultTabsOrderArray (entry RVA
    // 0x14b10, mfc140u) and the CBaseTabbedPane shipping header.
    CMFCTabCtrl* tabWnd = nullptr;                  // m_pTabWnd +0x4e8
    UINT* defaultTabOrder = nullptr;                // m_arDefaultTabsOrder.m_pData +0x4f8
    INT_PTR defaultTabOrderCount = 0;               // m_nSize +0x500
    INT_PTR defaultTabOrderCapacity = 0;             // m_nMaxSize +0x508
    INT_PTR defaultTabOrderGrowBy = 0;               // m_nGrowBy +0x510
    UINT* siblingPaneIDs = nullptr;
    INT_PTR siblingPaneIDCount = 0;
};

inline std::mutex& PaneCoreStateMutex() {
    static std::mutex mutex;
    return mutex;
}

inline std::unordered_map<const void*, PaneCoreState>& PaneCoreStates() {
    static std::unordered_map<const void*, PaneCoreState> states;
    return states;
}

// CBaseTabbedPane uses the scalar/pointer fields in PaneCoreState above; no
// second map or in-object extension is introduced.
// CDockingManager::SetDockingMode has process-global smart-docking theme state.
// This accessor lets other TUs share the value without changing the ABI class.
inline int& DockingSmartTheme() {
    static int theme = 0;
    return theme;
}

} // namespace openmfc::docking_state

namespace openmfc::detail::mfccore {
// The manager arranges the pane from now on. The pane is docked already.
void RegisterDockedPane(CDockingManager& manager, CBasePane& pane);
// The rectangle where the panes at the edges of the frame dock.
RECT OuterEdges(const CDockingManager& manager);
// Floats a tab. The last pane that remains takes the place of the group. A tab that has to stay is no failure.
// With DM_MOUSE the user goes on dragging the new frame.
BOOL DetachGroupTab(CBaseTabbedPane& group, int index, int method, BOOL hide);
// The pane was hidden automatically together with the other tabs of the group. One of them brings back all.
void RememberHiddenTab(const CDockablePane& pane, HWND group, int order, bool active);
}
