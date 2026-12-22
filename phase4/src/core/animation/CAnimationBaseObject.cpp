#include "detail/CAnimationControllerSupport.h"

// Symbol: ??0CAnimationBaseObject@@QEAA@XZ
CAnimationBaseObject::CAnimationBaseObject() = default;

// Symbol: ??0CAnimationBaseObject@@QEAA@II_K@Z
CAnimationBaseObject::CAnimationBaseObject(UINT groupId, UINT objectId, DWORD_PTR userData)
    : group(groupId), object(objectId), data(userData) {}

// Symbol: ??1CAnimationBaseObject@@UEAA@XZ
CAnimationBaseObject::~CAnimationBaseObject() {
    if (controller) controller->RemoveAnimationObject(this, TRUE);
}

// Symbol: ?SetID@CAnimationBaseObject@@QEAAXII@Z
void CAnimationBaseObject::SetID(UINT objectId, UINT groupId) {
    object = objectId;
    if (groupId == group) return;
    auto* owner = controller;
    if (owner) owner->RemoveAnimationObject(this, TRUE);
    group = groupId;
    if (owner) owner->AddAnimationObject(this);
}

// Symbol: ?CreateTransitions@CAnimationBaseObject@@QEAAHXZ
BOOL CAnimationBaseObject::CreateTransitions() {
    if (!controller) return FALSE;
    AnimationVariables variables;
    GetAnimationVariableList(variables);
    auto pos = variables.GetHeadPosition();
    while (pos.pNode) {
        auto* variable = variables.GetNext(pos);
        if (!variable || !variable->CreateTransitions(controller->GetUITransitionLibrary(),
                                                       controller->GetUITransitionFactory()))
            return FALSE;
    }
    return TRUE;
}

// Symbol: ?ApplyTransitions@CAnimationBaseObject@@UEAAHPEAUIUIAnimationStoryboard@@H@Z
BOOL CAnimationBaseObject::ApplyTransitions(IUIAnimationStoryboard* board, BOOL keyed) {
    if (!controller) return FALSE;
    AnimationVariables variables;
    GetAnimationVariableList(variables);
    auto pos = variables.GetHeadPosition();
    while (pos.pNode) {
        if (auto* variable = variables.GetNext(pos)) {
            variable->m_pParentObject = this;
            variable->ApplyTransitions(controller, board, keyed);
        }
    }
    return TRUE;
}

// Symbol: ?ClearTransitions@CAnimationBaseObject@@UEAAXH@Z
void CAnimationBaseObject::ClearTransitions(BOOL destroy) {
    AnimationVariables variables;
    GetAnimationVariableList(variables);
    auto pos = variables.GetHeadPosition();
    while (pos.pNode) {
        if (auto* variable = variables.GetNext(pos))
            variable->ClearTransitions(destroy || destroyTransitions);
    }
}

// Symbol: ?ContainsVariable@CAnimationBaseObject@@UEAAHPEAUIUIAnimationVariable@@@Z
BOOL CAnimationBaseObject::ContainsVariable(IUIAnimationVariable* value) {
    if (!value) return FALSE;
    AnimationVariables variables;
    GetAnimationVariableList(variables);
    auto pos = variables.GetHeadPosition();
    while (pos.pNode) {
        auto* variable = variables.GetNext(pos);
        if (variable && variable->GetVariable() == value) return TRUE;
    }
    return FALSE;
}

// Symbol: ?EnableValueChangedEvent@CAnimationBaseObject@@UEAAXPEAVCAnimationController@@H@Z
void CAnimationBaseObject::EnableValueChangedEvent(CAnimationController* owner, BOOL enable) {
    AnimationVariables variables;
    GetAnimationVariableList(variables);
    auto pos = variables.GetHeadPosition();
    while (pos.pNode) {
        if (auto* variable = variables.GetNext(pos)) variable->EnableValueChangedEvent(owner, enable);
    }
}

// Symbol: ?EnableIntegerValueChangedEvent@CAnimationBaseObject@@UEAAXPEAVCAnimationController@@H@Z
void CAnimationBaseObject::EnableIntegerValueChangedEvent(CAnimationController* owner, BOOL enable) {
    AnimationVariables variables;
    GetAnimationVariableList(variables);
    auto pos = variables.GetHeadPosition();
    while (pos.pNode) {
        if (auto* variable = variables.GetNext(pos))
            variable->EnableIntegerValueChangedEvent(owner, enable);
    }
}

// Symbol: ?SetParentAnimationObjects@CAnimationBaseObject@@MEAAXXZ
void CAnimationBaseObject::SetParentAnimationObjects() {
    AnimationVariables variables;
    GetAnimationVariableList(variables);
    auto pos = variables.GetHeadPosition();
    while (pos.pNode) {
        if (auto* variable = variables.GetNext(pos)) variable->m_pParentObject = this;
    }
}
