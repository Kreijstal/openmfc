#include "detail/AnimationObjects.h"

// Symbol: ?GetTransition@CBaseTransition@@QEAAPEAUIUIAnimationTransition@@PEAUIUIAnimationTransitionLibrary@@PEAUIUIAnimationTransitionFactory@@@Z
IUIAnimationTransition* CBaseTransition::GetTransition(IUIAnimationTransitionLibrary* library,
                                                        IUIAnimationTransitionFactory* factory) {
    if (!transition && !Create(library, factory)) return nullptr;
    return transition;
}

// Symbol: ?AddToStoryboard@CBaseTransition@@QEAAHPEAUIUIAnimationStoryboard@@@Z
BOOL CBaseTransition::AddToStoryboard(IUIAnimationStoryboard* board) {
    if (!board) return FALSE;
    if (added) return TRUE;
    if (!variable || !variable->GetVariable() || !transition) return FALSE;
    added = SUCCEEDED(board->AddTransition(variable->GetVariable(), transition));
    return added;
}

// Symbol: ?AddToStoryboardAtKeyframes@CBaseTransition@@QEAAHPEAUIUIAnimationStoryboard@@@Z
BOOL CBaseTransition::AddToStoryboardAtKeyframes(IUIAnimationStoryboard* board) {
    if (!board) return FALSE;
    if (added) return TRUE;
    if (!variable) return FALSE;
    if (!start && !end) return AddToStoryboard(board);
    if (!start || !variable->GetVariable() || !transition) return FALSE;
    if (!start->added && !start->AddToStoryboard(board, TRUE)) return FALSE;
    if (end && !end->added && !end->AddToStoryboard(board, TRUE)) return FALSE;
    auto* target = variable->GetVariable();
    HRESULT result = end
        ? board->AddTransitionBetweenKeyframes(target, transition, start->key, end->key)
        : board->AddTransitionAtKeyframe(target, transition, start->key);
    added = SUCCEEDED(result);
    return added;
}
