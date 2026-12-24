#pragma once
// Connects the drag of a floating frame with the smart docking guides.

#include "detail/MfccoreSupport.h"
#include "detail/MultiPaneFrameSupport.h"

namespace openmfc::detail {

// The user drags a frame with panes in the smart mode: the guides follow the mouse, and the highlighted
// one names the place where the panes dock when the button is released. The frame does not move while a
// guide is highlighted: then the first function returns TRUE. The second one is for a frame that has moved.
bool FollowSmartGuide(CDockingManager& manager, CMultiPaneFrameWnd& frame, CPoint point);
void MoveSmartGuides(CDockingManager& manager, CMultiPaneFrameWnd& frame, CPoint point);
mfccore::DockingDrop SmartDockingDrop(const CDockingManager& manager, const CMultiPaneFrameWnd& frame, CPoint point);
void StopSmartDocking(CDockingManager& manager);
// The public member that keeps the guides of the manager.
CObject** SmartDockingSlot(const CDockingManager& manager);
// Docks the panes of a frame. The result is FALSE when the place does not accept them.
bool DockFrameAt(CMultiPaneFrameWnd& frame, const mfccore::DockingDrop& drop);

} // namespace openmfc::detail
