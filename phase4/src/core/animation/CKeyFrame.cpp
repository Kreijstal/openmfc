#include "detail/AnimationObjects.h"

// Symbol: ??0CKeyFrame@@QEAA@PEAVCBaseKeyFrame@@N@Z
CKeyFrame::CKeyFrame(CBaseKeyFrame* predecessor, double delay)
    : offset(delay), existing(predecessor) {
    added = FALSE;
}

// Symbol: ??0CKeyFrame@@QEAA@PEAVCBaseTransition@@@Z
CKeyFrame::CKeyFrame(CBaseTransition* source) : transition(source) {
    atOffset = added = FALSE;
}

// Symbol: ?AddToStoryboard@CKeyFrame@@UEAAHPEAUIUIAnimationStoryboard@@H@Z
BOOL CKeyFrame::AddToStoryboard(IUIAnimationStoryboard* board, BOOL deep) {
    if (!board) return FALSE;
    // A circular dependency cannot be scheduled. Keep the recursion guard on
    // the stack so independently constructed graphs need no shared registry.
    struct Visit {
        const CKeyFrame* key;
        Visit* previous;
        Visit*& active;
        ~Visit() { active = previous; }
    };
    static thread_local Visit* active = nullptr;
    for (auto* visit = active; visit; visit = visit->previous)
        if (visit->key == this) return FALSE;
    Visit current{this, active, active};
    active = &current;
    return atOffset ? AddToStoryboardAtOffset(board, deep)
                    : AddToStoryboardAfterTransition(board, deep);
}

// Symbol: ?AddToStoryboardAfterTransition@CKeyFrame@@QEAAHPEAUIUIAnimationStoryboard@@H@Z
BOOL CKeyFrame::AddToStoryboardAfterTransition(IUIAnimationStoryboard* board, BOOL deep) {
    if (!board || !transition) return FALSE;
    if (!transition->added && (!deep || !transition->AddToStoryboardAtKeyframes(board))) return FALSE;
    if (!transition->transition) return FALSE;
    added = SUCCEEDED(board->AddKeyframeAfterTransition(transition->transition, &key));
    return added;
}

// Symbol: ?AddToStoryboardAtOffset@CKeyFrame@@UEAAHPEAUIUIAnimationStoryboard@@H@Z
BOOL CKeyFrame::AddToStoryboardAtOffset(IUIAnimationStoryboard* board, BOOL deep) {
    if (!board || !existing) return FALSE;
    if (!existing->added && (!deep || !existing->AddToStoryboard(board, TRUE))) return FALSE;
    added = SUCCEEDED(board->AddKeyframeAtOffset(existing->key, offset, &key));
    return added;
}
