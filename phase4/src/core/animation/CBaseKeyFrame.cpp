#include "detail/AnimationObjects.h"

// The base object represents the storyboard start and has no dependency.
// Symbol: ?AddToStoryboard@CBaseKeyFrame@@UEAAHPEAUIUIAnimationStoryboard@@H@Z
BOOL CBaseKeyFrame::AddToStoryboard(IUIAnimationStoryboard*, BOOL) {
    return added;
}
