#pragma once

#include "detail/SdkVirtual.h"

#include <cstddef>

// Several feature pack classes declare fewer virtual functions here than the
// public headers do. An application class derived from one of them brings a
// vtable that its compiler laid out from those headers, so a virtual that has
// no native declaration can only be reached by its position in that vtable.
// Objects built by this DLL have the shorter native table and cannot override
// such a function; callers handle those with the built-in implementation.
namespace openmfc::detail::sdk {

inline bool HasClientVtable(const void* object) {
    const auto* image = reinterpret_cast<const BYTE*>(&__ImageBase);
    const auto* header = reinterpret_cast<const IMAGE_NT_HEADERS*>(image + __ImageBase.e_lfanew);
    const auto* table = *static_cast<const BYTE* const*>(object);
    return table < image || table >= image + header->OptionalHeader.SizeOfImage;
}

template<class Result, class... Args>
Result CallVirtual(const void* object, std::size_t slot, Args... args) {
    using Function = Result (*)(const void*, Args...);
    return reinterpret_cast<Function>((*static_cast<void* const* const*>(object))[slot])(object, args...);
}

// Positions in declaration order, as computed by the compiler from the public headers.
namespace child {
inline constexpr std::size_t AdjustDockingLayout = 117;
inline constexpr std::size_t ActivateTopLevelFrame = 138;
inline constexpr std::size_t SetTaskbarTabText = 139;
}
// CFrameWndEx, CMDIFrameWndEx, CMDIChildWndEx and the OLE frames each append
// these two to a different base.
struct FrameSlots {
    std::size_t onMoveMiniFrame;
    std::size_t onCloseMiniFrame;
};
inline constexpr FrameSlots frameEx{115, 127};
inline constexpr FrameSlots mdiFrameEx{117, 135};
inline constexpr FrameSlots mdiChildEx{118, 0};
inline constexpr FrameSlots oleFrameEx{124, 133};
namespace mdiFrame {
inline constexpr std::size_t OnEraseMDIClientBackground = 129;
}
namespace paneFrame {
inline constexpr std::size_t IsRollDown = 92;
inline constexpr std::size_t IsRollUp = 93;
inline constexpr std::size_t GetCaptionHeight = 94;
inline constexpr std::size_t GetPane = 108;
inline constexpr std::size_t GetFirstVisiblePane = 109;
inline constexpr std::size_t SizeToContent = 111;
inline constexpr std::size_t CalcBorderSize = 113;
inline constexpr std::size_t GetCaptionRect = 116;
inline constexpr std::size_t AdjustLayout = 118;
inline constexpr std::size_t HitTest = 125;
inline constexpr std::size_t OnCloseMiniFrame = 138;
inline constexpr std::size_t OnDockToRecentPos = 104;
inline constexpr std::size_t OnCapture = 133;
inline constexpr std::size_t EnterDragMode = 134;
inline constexpr std::size_t OnDrawBorder = 135;
inline constexpr std::size_t SaveRecentFloatingState = 137;
inline constexpr std::size_t CloseMiniFrame = 139;
inline constexpr std::size_t OnPressButtons = 140;
inline constexpr std::size_t OnTrackCaptionButtons = 143;
inline constexpr std::size_t CalcMinSize = 145;
inline constexpr std::size_t RecalcCaptionHeight = 147;
}
namespace pane {
inline constexpr std::size_t CanBeClosed = 116;
inline constexpr std::size_t CanFocus = 120;
inline constexpr std::size_t AdjustLayout = 133;
inline constexpr std::size_t LoadState = 141;
inline constexpr std::size_t SaveState = 142;
inline constexpr std::size_t OnPaneContextMenu = 148;
inline constexpr std::size_t CalcFixedLayout = 154;
inline constexpr std::size_t GetMinSize = 158;
inline constexpr std::size_t OnShowControlBarMenu = 187;
inline constexpr std::size_t GetPaneList = 252; // CBaseTabbedPane
}
namespace visualManager {
inline constexpr std::size_t GetCaptionButtonExtraBorder = 83;
inline constexpr std::size_t OnDrawMiniFrameBorder = 85;
inline constexpr std::size_t OnDrawFloatingToolbarBorder = 86;
inline constexpr std::size_t IsOwnerDrawCaption = 127;
inline constexpr std::size_t OnSetWindowRegion = 128;
inline constexpr std::size_t OnEraseMDIClientArea = 182;
}
}
