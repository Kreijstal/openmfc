#include "detail/CAnimationControllerSupport.h"

namespace {
template<class T>
T* Next(CObList& list, CObList::POSITION& pos) {
    auto* entry = list.GetNext(pos);
    if (!entry || !entry->IsKindOf(T::GetThisClass())) return nullptr;
    return static_cast<T*>(entry);
}
}

// Symbol: ??0CAnimationGroup@@QEAA@PEAVCAnimationController@@I@Z
CAnimationGroup::CAnimationGroup(CAnimationController* controller, UINT groupId)
    : id(groupId), owner(controller) {}

// Symbol: ??1CAnimationGroup@@QEAA@XZ
CAnimationGroup::~CAnimationGroup() {
    RemoveKeyframes();
    RemoveTransitions();
    while (!objects.IsEmpty()) {
        auto* object = static_cast<CAnimationBaseObject*>(objects.RemoveTail());
        if (!object) continue;
        object->controller = nullptr;
        if (destroyObjects) delete object;
    }
    if (storyboard) storyboard->Release();
}

// Symbol: ?RemoveKeyframes@CAnimationGroup@@QEAAXXZ
void CAnimationGroup::RemoveKeyframes() {
    if (!destroyKeys) {
        keys.RemoveAll();
        return;
    }
    while (!keys.IsEmpty()) {
        auto* frame = keys.RemoveTail();
        if (frame != CAnimationController::GetKeyframeStoryboardStart()) delete frame;
    }
}

// Symbol: ?RemoveTransitions@CAnimationGroup@@QEAAXXZ
void CAnimationGroup::RemoveTransitions() {
    if (!clearTransitions) return;
    auto pos = objects.GetHeadPosition();
    while (pos.pNode) {
        if (auto* object = Next<CAnimationBaseObject>(objects, pos)) object->ClearTransitions(FALSE);
    }
}

// Symbol: ?SetAutodestroyTransitions@CAnimationGroup@@QEAAXH@Z
void CAnimationGroup::SetAutodestroyTransitions(BOOL destroy) {
    auto pos = objects.GetHeadPosition();
    while (pos.pNode) {
        if (auto* object = Next<CAnimationBaseObject>(objects, pos)) object->destroyTransitions = destroy;
    }
}

// Symbol: ?FindAnimationObject@CAnimationGroup@@QEAAPEAVCAnimationBaseObject@@PEAUIUIAnimationVariable@@@Z
CAnimationBaseObject* CAnimationGroup::FindAnimationObject(IUIAnimationVariable* variable) {
    auto pos = objects.GetHeadPosition();
    while (pos.pNode) {
        auto* object = Next<CAnimationBaseObject>(objects, pos);
        if (object && object->ContainsVariable(variable)) return object;
    }
    return nullptr;
}

// Symbol: ?CreateTransitions@CAnimationGroup@@IEAAHXZ
BOOL CAnimationGroup::CreateTransitions() {
    auto pos = objects.GetHeadPosition();
    while (pos.pNode) {
        auto* object = Next<CAnimationBaseObject>(objects, pos);
        if (object && !object->CreateTransitions()) return FALSE;
    }
    return TRUE;
}

// Symbol: ?AddTransitions@CAnimationGroup@@IEAAXPEAUIUIAnimationStoryboard@@H@Z
void CAnimationGroup::AddTransitions(IUIAnimationStoryboard* board, BOOL keyed) {
    auto pos = objects.GetHeadPosition();
    while (pos.pNode) {
        if (auto* object = Next<CAnimationBaseObject>(objects, pos))
            object->ApplyTransitions(board, keyed);
    }
}

// Symbol: ?AddKeyframes@CAnimationGroup@@IEAAXPEAUIUIAnimationStoryboard@@H@Z
void CAnimationGroup::AddKeyframes(IUIAnimationStoryboard* board, BOOL deep) {
    auto pos = keys.GetHeadPosition();
    while (pos.pNode) {
        auto* frame = Next<CBaseKeyFrame>(keys, pos);
        if (frame && (deep || frame->atOffset)) frame->AddToStoryboard(board, deep);
    }
}

// Symbol: ?ApplyTransitions@CAnimationGroup@@QEAAXXZ
void CAnimationGroup::ApplyTransitions() {
    if (!storyboard || !CreateTransitions()) return;
    // The second pass resolves keyframes whose times depend on transitions.
    AddKeyframes(storyboard, FALSE);
    AddTransitions(storyboard, FALSE);
    AddKeyframes(storyboard, TRUE);
    AddTransitions(storyboard, TRUE);
}

// Symbol: ?Animate@CAnimationGroup@@QEAAHPEAUIUIAnimationManager@@PEAUIUIAnimationTimer@@H@Z
BOOL CAnimationGroup::Animate(IUIAnimationManager* manager, IUIAnimationTimer* timer, BOOL scheduleNow) {
    auto* old = storyboard;
    storyboard = nullptr;
    if (old) old->Release();
    if (!manager || !timer || FAILED(manager->CreateStoryboard(&storyboard)) || !storyboard)
        return FALSE;
    if (FAILED(storyboard->SetTag(nullptr, id))) return FALSE;
    ApplyTransitions();
    if (!scheduleNow) return TRUE;
    double time = 0;
    return SUCCEEDED(timer->GetTime(&time)) && Schedule(timer, time);
}

// Symbol: ?Schedule@CAnimationGroup@@QEAAHPEAUIUIAnimationTimer@@N@Z
BOOL CAnimationGroup::Schedule(IUIAnimationTimer* timer, double time) {
    if (!timer || !owner || !storyboard) return FALSE;
    if (!time) timer->GetTime(&time);
    owner->OnBeforeAnimationStart(this);
    return SUCCEEDED(storyboard->Schedule(time, nullptr));
}
