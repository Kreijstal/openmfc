#include "detail/CAnimationControllerSupport.h"

namespace {
using namespace openmfc::detail::animation;
struct ValueChange final : Handler<IUIAnimationVariableChangeHandler> {
    using Handler::Handler;
    STDMETHODIMP OnValueChanged(IUIAnimationStoryboard*, IUIAnimationVariable* variable,
                                double current, double previous) override {
        CAnimationBaseObject* object;
        CAnimationGroup* group;
        if (!controller->FindAnimationObject(variable, &object, &group)) return E_FAIL;
        controller->OnAnimationValueChanged(group, object, variable, current, previous);
        return S_OK;
    }
};
struct IntegerChange final : Handler<IUIAnimationVariableIntegerChangeHandler> {
    using Handler::Handler;
    STDMETHODIMP OnIntegerValueChanged(IUIAnimationStoryboard*, IUIAnimationVariable* variable,
                                       INT32 current, INT32 previous) override {
        CAnimationBaseObject* object;
        CAnimationGroup* group;
        if (!controller->FindAnimationObject(variable, &object, &group)) return E_FAIL;
        controller->OnAnimationIntegerValueChanged(group, object, variable, current, previous);
        return S_OK;
    }
};
}

// Symbol: ??0CAnimationVariable@@QEAA@N@Z
CAnimationVariable::CAnimationVariable(double initial) : m_dblDefaultValue(initial) {}

// Symbol: ??1CAnimationVariable@@UEAA@XZ
CAnimationVariable::~CAnimationVariable() {
    ClearTransitions(FALSE);
    if (m_variable) m_variable->Release();
}

// Symbol: ?SetDefaultValue@CAnimationVariable@@QEAAXN@Z
void CAnimationVariable::SetDefaultValue(double value) {
    m_dblDefaultValue = value;
    auto* previous = m_variable;
    m_variable = nullptr;
    if (previous) previous->Release();
}

// Symbol: ?Create@CAnimationVariable@@UEAAHPEAUIUIAnimationManager@@@Z
BOOL CAnimationVariable::Create(IUIAnimationManager* manager) {
    if (!manager) return FALSE;
    SetDefaultValue(m_dblDefaultValue);
    return SUCCEEDED(manager->CreateAnimationVariable(m_dblDefaultValue, &m_variable));
}

// Symbol: ?GetValue@CAnimationVariable@@QEAAJAEAN@Z
HRESULT CAnimationVariable::GetValue(double& result) {
    if (m_variable) return m_variable->GetValue(&result);
    result = m_dblDefaultValue;
    return S_OK;
}

// Symbol: ?GetValue@CAnimationVariable@@QEAAJAEAH@Z
HRESULT CAnimationVariable::GetValue(int& result) {
    if (m_variable) return m_variable->GetIntegerValue(&result);
    result = static_cast<int>(m_dblDefaultValue);
    return S_OK;
}

// Symbol: ?AddTransition@CAnimationVariable@@QEAAXPEAVCBaseTransition@@@Z
void CAnimationVariable::AddTransition(CBaseTransition* transition) {
    if (!transition || transition->variable) return;
    m_lstTransitions.AddTail(transition);
    transition->variable = this;
}

// Symbol: ?ClearTransitions@CAnimationVariable@@QEAAXH@Z
void CAnimationVariable::ClearTransitions(BOOL destroy) {
    while (!m_lstTransitions.IsEmpty()) {
        auto* transition = static_cast<CBaseTransition*>(m_lstTransitions.RemoveTail());
        if (destroy || m_bAutodestroyTransitions) delete transition;
    }
}

// Symbol: ?CreateTransitions@CAnimationVariable@@QEAAHPEAUIUIAnimationTransitionLibrary@@PEAUIUIAnimationTransitionFactory@@@Z
BOOL CAnimationVariable::CreateTransitions(IUIAnimationTransitionLibrary* library,
                                             IUIAnimationTransitionFactory* factory) {
    auto pos = m_lstTransitions.GetHeadPosition();
    while (pos.pNode) {
        auto* transition = static_cast<CBaseTransition*>(m_lstTransitions.GetNext(pos));
        if (!transition || !transition->Create(library, factory)) return FALSE;
    }
    return TRUE;
}

// Symbol: ?ApplyTransitions@CAnimationVariable@@QEAAXPEAVCAnimationController@@PEAUIUIAnimationStoryboard@@H@Z
void CAnimationVariable::ApplyTransitions(CAnimationController* owner, IUIAnimationStoryboard* board,
                                           BOOL keyed) {
    if (!owner || !board || (!m_variable && !Create(owner->GetUIAnimationManager()))) return;
    auto pos = m_lstTransitions.GetHeadPosition();
    while (pos.pNode) {
        auto* transition = static_cast<CBaseTransition*>(m_lstTransitions.GetNext(pos));
        if (!transition || transition->added) continue;
        if (!transition->start && !transition->end) {
            if (!keyed) transition->AddToStoryboard(board);
        } else if (keyed) {
            transition->AddToStoryboardAtKeyframes(board);
        }
    }
}

// Symbol: ?EnableValueChangedEvent@CAnimationVariable@@QEAAXPEAVCAnimationController@@H@Z
void CAnimationVariable::EnableValueChangedEvent(CAnimationController* owner, BOOL enable) {
    if (!m_variable && (!owner || !Create(owner->GetUIAnimationManager()))) return;
    openmfc::detail::animation::Install<ValueChange>(owner, enable && owner,
        [&](IUIAnimationVariableChangeHandler* handler) {
            return m_variable->SetVariableChangeHandler(handler);
        });
}
// Symbol: ?EnableIntegerValueChangedEvent@CAnimationVariable@@QEAAXPEAVCAnimationController@@H@Z
void CAnimationVariable::EnableIntegerValueChangedEvent(CAnimationController* owner, BOOL enable) {
    if (!m_variable && (!owner || !Create(owner->GetUIAnimationManager()))) return;
    openmfc::detail::animation::Install<IntegerChange>(owner, enable && owner,
        [&](IUIAnimationVariableIntegerChangeHandler* handler) {
            return m_variable->SetVariableIntegerChangeHandler(handler);
        });
}
