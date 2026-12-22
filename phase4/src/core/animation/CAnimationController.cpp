#include "detail/CAnimationControllerSupport.h"

extern CRuntimeClass classCAnimationController;

namespace {
using namespace openmfc::detail::animation;

// Some small builds link the runtime descriptors alone. Register the factory
// when the controller implementation is also linked.
struct RegisterController {
    RegisterController() {
        classCAnimationController.m_pfnCreateObject = &CAnimationController::CreateObject;
    }
} registerController;

template<class Service, class Interface>
Interface* GetService(BOOL& valid, Interface*& instance) {
    if (!valid) return nullptr;
    if (instance) return instance;
    const HRESULT hr = ::CoCreateInstance(__uuidof(Service), nullptr, CLSCTX_INPROC_SERVER,
                                          IID_PPV_ARGS(&instance));
    // COM may simply be uninitialized on this thread. Only cache permanent failures.
    if (hr == REGDB_E_CLASSNOTREG || hr == E_NOINTERFACE) valid = FALSE;
    return SUCCEEDED(hr) ? instance : nullptr;
}

struct ManagerEvents final : Handler<IUIAnimationManagerEventHandler> {
    using Handler::Handler;
    STDMETHODIMP OnManagerStatusChanged(UI_ANIMATION_MANAGER_STATUS current,
                                        UI_ANIMATION_MANAGER_STATUS previous) override {
        controller->OnAnimationManagerStatusChanged(current, previous);
        return S_OK;
    }
};

struct TimerEvents final : Handler<IUIAnimationTimerEventHandler> {
    using Handler::Handler;
    STDMETHODIMP OnPreUpdate() override {
        controller->OnAnimationTimerPreUpdate();
        return S_OK;
    }
    STDMETHODIMP OnPostUpdate() override {
        controller->OnAnimationTimerPostUpdate();
        return S_OK;
    }
    STDMETHODIMP OnRenderingTooSlow(UINT32 rate) override {
        controller->OnAnimationTimerRenderingTooSlow(rate);
        return S_OK;
    }
};

struct StoryboardEvents final : Handler<IUIAnimationStoryboardEventHandler> {
    using Handler::Handler;
    STDMETHODIMP OnStoryboardUpdated(IUIAnimationStoryboard* board) override {
        auto* group = controller->FindAnimationGroup(board);
        if (!group) return E_FAIL;
        controller->OnStoryboardUpdated(group);
        return S_OK;
    }
    STDMETHODIMP OnStoryboardStatusChanged(IUIAnimationStoryboard* board,
                                           UI_ANIMATION_STORYBOARD_STATUS current,
                                           UI_ANIMATION_STORYBOARD_STATUS previous) override {
        auto* group = controller->FindAnimationGroup(board);
        if (!group) return E_FAIL;
        controller->OnStoryboardStatusChanged(group, current, previous);
        return S_OK;
    }
};

template<auto Callback>
struct Priority final : Handler<IUIAnimationPriorityComparison> {
    using Handler::Handler;
    STDMETHODIMP HasPriority(IUIAnimationStoryboard* scheduled, IUIAnimationStoryboard* incoming,
                             UI_ANIMATION_PRIORITY_EFFECT effect) override {
        auto* first = controller->FindAnimationGroup(scheduled);
        auto* second = controller->FindAnimationGroup(incoming);
        if (!first || !second) return E_FAIL;
        return (controller->*Callback)(first, second, effect) ? S_OK : S_FALSE;
    }
};
}

// Symbol: ??0CAnimationController@@QEAA@XZ
CAnimationController::CAnimationController() = default;

// Symbol: ??1CAnimationController@@UEAA@XZ
CAnimationController::~CAnimationController() {
    RemoveAllAnimationGroups();
    if (factory) factory->Release();
    if (timer) timer->Release();
    if (library) library->Release();
    if (manager) manager->Release();
}

// Symbol: ?CreateObject@CAnimationController@@SAPEAVCObject@@XZ
CObject* CAnimationController::CreateObject() {
    return new CAnimationController;
}

// Symbol: ?GetUIAnimationManager@CAnimationController@@QEAAPEAUIUIAnimationManager@@XZ
IUIAnimationManager* CAnimationController::GetUIAnimationManager() {
    return GetService<UIAnimationManager>(valid, manager);
}

// Symbol: ?GetUIAnimationTimer@CAnimationController@@QEAAPEAUIUIAnimationTimer@@XZ
IUIAnimationTimer* CAnimationController::GetUIAnimationTimer() {
    return GetService<UIAnimationTimer>(valid, timer);
}

// Symbol: ?GetUITransitionFactory@CAnimationController@@QEAAPEAUIUIAnimationTransitionFactory@@XZ
IUIAnimationTransitionFactory* CAnimationController::GetUITransitionFactory() {
    return GetService<UIAnimationTransitionFactory>(valid, factory);
}

// Symbol: ?GetUITransitionLibrary@CAnimationController@@QEAAPEAUIUIAnimationTransitionLibrary@@XZ
IUIAnimationTransitionLibrary* CAnimationController::GetUITransitionLibrary() {
    return GetService<UIAnimationTransitionLibrary>(valid, library);
}

// Symbol: ?EnableAnimationManagerEvent@CAnimationController@@UEAAHH@Z
BOOL CAnimationController::EnableAnimationManagerEvent(BOOL enable) {
    auto* service = GetUIAnimationManager();
    if (!service) return FALSE;
    return Install<ManagerEvents>(this, enable, [&](IUIAnimationManagerEventHandler* handler) {
        return service->SetManagerEventHandler(handler);
    });
}

// Symbol: ?EnableAnimationTimerEventHandler@CAnimationController@@UEAAHHW4__MIDL___MIDL_itf_UIAnimation_0000_0012_0001@@@Z
BOOL CAnimationController::EnableAnimationTimerEventHandler(BOOL enable, UI_ANIMATION_IDLE_BEHAVIOR idle) {
    auto* clock = GetUIAnimationTimer();
    auto* service = GetUIAnimationManager();
    IUIAnimationTimerUpdateHandler* update = nullptr;
    if (!clock || !service || FAILED(service->QueryInterface(IID_PPV_ARGS(&update)))) return FALSE;
    const BOOL success = Install<TimerEvents>(this, enable, [&](IUIAnimationTimerEventHandler* handler) {
        HRESULT hr = clock->SetTimerEventHandler(handler);
        if (SUCCEEDED(hr)) clock->SetTimerUpdateHandler(enable ? update : nullptr, idle);
        return hr;
    });
    update->Release();
    return success;
}

// Symbol: ?EnablePriorityComparisonHandler@CAnimationController@@UEAAH_K@Z
BOOL CAnimationController::EnablePriorityComparisonHandler(DWORD_PTR flags) {
    auto* service = GetUIAnimationManager();
    if (!service) return FALSE;
    // The low nibble selects callbacks, the high nibble explicitly removes them.
    flags &= 0xff;
    if (!flags) flags = 0xf0;
    if (flags & 0x10) service->SetCancelPriorityComparison(nullptr);
    if (flags & 0x40) service->SetCompressPriorityComparison(nullptr);
    if (flags & 0x20) service->SetConcludePriorityComparison(nullptr);
    if (flags & 0x80) service->SetTrimPriorityComparison(nullptr);
    using C = CAnimationController;
    using H = IUIAnimationPriorityComparison;
    if ((flags & 1) && !Install<Priority<&C::OnHasPriorityCancel>>(this, TRUE,
            [&](H* handler) { return service->SetCancelPriorityComparison(handler); })) return FALSE;
    if ((flags & 4) && !Install<Priority<&C::OnHasPriorityCompress>>(this, TRUE,
            [&](H* handler) { return service->SetCompressPriorityComparison(handler); })) return FALSE;
    if ((flags & 2) && !Install<Priority<&C::OnHasPriorityConclude>>(this, TRUE,
            [&](H* handler) { return service->SetConcludePriorityComparison(handler); })) return FALSE;
    if ((flags & 8) && !Install<Priority<&C::OnHasPriorityTrim>>(this, TRUE,
            [&](H* handler) { return service->SetTrimPriorityComparison(handler); })) return FALSE;
    return TRUE;
}

// Symbol: ?EnableStoryboardEventHandler@CAnimationController@@UEAAHIH@Z
BOOL CAnimationController::EnableStoryboardEventHandler(UINT id, BOOL enable) {
    auto* group = FindAnimationGroup(id);
    if (!group || !group->storyboard) return FALSE;
    return Install<StoryboardEvents>(this, enable, [&](IUIAnimationStoryboardEventHandler* handler) {
        return group->storyboard->SetStoryboardEventHandler(handler);
    });
}

// Symbol: ?UpdateAnimationManager@CAnimationController@@UEAAXXZ
void CAnimationController::UpdateAnimationManager() {
    auto* service = GetUIAnimationManager();
    auto* clock = GetUIAnimationTimer();
    double now = 0;
    if (service && clock && SUCCEEDED(clock->GetTime(&now))) service->Update(now, nullptr);
}

// Symbol: ?IsAnimationInProgress@CAnimationController@@UEAAHXZ
BOOL CAnimationController::IsAnimationInProgress() {
    auto* service = GetUIAnimationManager();
    UI_ANIMATION_MANAGER_STATUS status;
    return service && SUCCEEDED(service->GetStatus(&status)) && status == UI_ANIMATION_MANAGER_BUSY;
}

// Symbol: ?FindAnimationGroup@CAnimationController@@QEAAPEAVCAnimationGroup@@I@Z
CAnimationGroup* CAnimationController::FindAnimationGroup(UINT groupId) {
    auto pos = groups.GetHeadPosition();
    while (pos.pNode) {
        auto* group = groups.GetNext(pos);
        if (group->id == groupId) return group;
    }
    return nullptr;
}

// Symbol: ?FindAnimationGroup@CAnimationController@@QEAAPEAVCAnimationGroup@@PEAUIUIAnimationStoryboard@@@Z
CAnimationGroup* CAnimationController::FindAnimationGroup(IUIAnimationStoryboard* board) {
    if (!board || groups.IsEmpty()) return nullptr;
    IUnknown* tag = nullptr;
    UINT32 id;
    const HRESULT result = board->GetTag(&tag, &id);
    if (tag) tag->Release();
    if (result == UI_E_VALUE_NOT_SET) id = 0;
    auto pos = groups.GetHeadPosition();
    while (pos.pNode) {
        auto* group = groups.GetNext(pos);
        if (((SUCCEEDED(result) || result == UI_E_VALUE_NOT_SET) && group->id == id)
            || group->storyboard == board) return group;
    }
    return nullptr;
}

// Symbol: ?FindAnimationObject@CAnimationController@@QEAAHPEAUIUIAnimationVariable@@PEAPEAVCAnimationBaseObject@@PEAPEAVCAnimationGroup@@@Z
BOOL CAnimationController::FindAnimationObject(IUIAnimationVariable* variable,
                                               CAnimationBaseObject** found,
                                               CAnimationGroup** foundGroup) {
    if (!variable) return FALSE;
    auto pos = groups.GetHeadPosition();
    while (pos.pNode) {
        auto* group = groups.GetNext(pos);
        if (auto* object = group->FindAnimationObject(variable)) {
            if (found) *found = object;
            if (foundGroup) *foundGroup = group;
            return TRUE;
        }
    }
    return FALSE;
}

CAnimationGroup* CAnimationController::GetOrCreateGroup(UINT id) {
    if (auto* group = FindAnimationGroup(id)) return group;
    auto* group = new CAnimationGroup(this, id);
    try {
        groups.AddTail(group);
    } catch (...) {
        delete group;
        throw;
    }
    return group;
}

// Symbol: ?AddAnimationObject@CAnimationController@@QEAAPEAVCAnimationGroup@@PEAVCAnimationBaseObject@@@Z
CAnimationGroup* CAnimationController::AddAnimationObject(CAnimationBaseObject* object) {
    if (!object) return nullptr;
    if (object->controller)
        return object->controller == this ? FindAnimationGroup(object->group) : nullptr;
    auto* group = GetOrCreateGroup(object->group);
    group->objects.AddTail(object);
    object->controller = this;
    return group;
}

// Symbol: ?RemoveAnimationObject@CAnimationController@@QEAAXPEAVCAnimationBaseObject@@H@Z
void CAnimationController::RemoveAnimationObject(CAnimationBaseObject* object, BOOL keep) {
    if (!object) return;
    auto* group = FindAnimationGroup(object->group);
    if (!group) return;
    auto pos = group->objects.Find(object);
    if (!pos.pNode) return;
    group->objects.RemoveAt(pos);
    object->controller = nullptr;
    if (group->destroyObjects && !keep) delete object;
}

// Symbol: ?RemoveAnimationGroup@CAnimationController@@QEAAXI@Z
void CAnimationController::RemoveAnimationGroup(UINT id) {
    auto pos = groups.GetHeadPosition();
    while (pos.pNode) {
        auto here = pos;
        auto* group = groups.GetNext(pos);
        if (group->id == id) {
            groups.RemoveAt(here);
            delete group;
            return;
        }
    }
}

// Symbol: ?RemoveAllAnimationGroups@CAnimationController@@QEAAXXZ
void CAnimationController::RemoveAllAnimationGroups() {
    while (!groups.IsEmpty()) delete groups.RemoveTail();
}

// Symbol: ?GetKeyframeStoryboardStart@CAnimationController@@SAPEAVCBaseKeyFrame@@XZ
CBaseKeyFrame* CAnimationController::GetKeyframeStoryboardStart() {
    static CBaseKeyFrame start;
    return &start;
}

// Symbol: ?AddKeyframeToGroup@CAnimationController@@QEAAHIPEAVCBaseKeyFrame@@@Z
BOOL CAnimationController::AddKeyframeToGroup(UINT id, CBaseKeyFrame* frame) {
    if (!frame) return FALSE;
    auto* group = GetOrCreateGroup(id);
    if (!group->keys.Find(frame).pNode) group->keys.AddTail(frame);
    return TRUE;
}

// Symbol: ?CreateKeyframe@CAnimationController@@QEAAPEAVCKeyFrame@@IPEAVCBaseKeyFrame@@N@Z
CKeyFrame* CAnimationController::CreateKeyframe(UINT id, CBaseKeyFrame* initial, double offset) {
    if (!initial) return nullptr;
    auto* frame = new CKeyFrame(initial, offset);
    AddKeyframeToGroup(id, frame);
    return frame;
}

// Symbol: ?CreateKeyframe@CAnimationController@@QEAAPEAVCKeyFrame@@IPEAVCBaseTransition@@@Z
CKeyFrame* CAnimationController::CreateKeyframe(UINT id, CBaseTransition* transition) {
    if (!transition) return nullptr;
    auto* frame = new CKeyFrame(transition);
    AddKeyframeToGroup(id, frame);
    return frame;
}

// Symbol: ?RemoveTransitions@CAnimationController@@QEAAXI@Z
void CAnimationController::RemoveTransitions(UINT id) {
    if (auto* group = FindAnimationGroup(id)) group->RemoveTransitions();
}

// Symbol: ?AnimateGroup@CAnimationController@@QEAAHIH@Z
BOOL CAnimationController::AnimateGroup(UINT id, BOOL scheduleNow) {
    if (!valid) return FALSE;
    auto* group = FindAnimationGroup(id);
    auto* service = GetUIAnimationManager();
    auto* clock = GetUIAnimationTimer();
    if (!group || !group->Animate(service, clock, scheduleNow)) return FALSE;
    if (scheduleNow) OnAfterSchedule(group);
    return TRUE;
}

// Symbol: ?ScheduleGroup@CAnimationController@@QEAAHIN@Z
BOOL CAnimationController::ScheduleGroup(UINT id, double time) {
    auto* group = FindAnimationGroup(id);
    if (!group || !group->Schedule(GetUIAnimationTimer(), time)) return FALSE;
    OnAfterSchedule(group);
    return TRUE;
}

// Symbol: ?CleanUpGroup@CAnimationController@@IEAAXPEAVCAnimationGroup@@@Z
void CAnimationController::CleanUpGroup(CAnimationGroup* group) {
    if (!group) return;
    group->RemoveKeyframes();
    group->RemoveTransitions();
}

// Symbol: ?CleanUpGroup@CAnimationController@@QEAAXI@Z
void CAnimationController::CleanUpGroup(UINT id) {
    CleanUpGroup(FindAnimationGroup(id));
}

// Symbol: ?OnAfterSchedule@CAnimationController@@MEAAXPEAVCAnimationGroup@@@Z
void CAnimationController::OnAfterSchedule(CAnimationGroup* group) {
    CleanUpGroup(group);
}

// Symbol: ?OnAnimationManagerStatusChanged@CAnimationController@@UEAAXW4__MIDL___MIDL_itf_UIAnimation_0000_0000_0002@@0@Z
void CAnimationController::OnAnimationManagerStatusChanged(UI_ANIMATION_MANAGER_STATUS current,
                                                           UI_ANIMATION_MANAGER_STATUS) {
    if (current == UI_ANIMATION_MANAGER_BUSY && related && ::IsWindow(related->m_hWnd))
        ::RedrawWindow(related->m_hWnd, nullptr, nullptr, RDW_INVALIDATE);
}

// Symbol: ?OnAnimationTimerPostUpdate@CAnimationController@@UEAAXXZ
void CAnimationController::OnAnimationTimerPostUpdate() {
    if (related && ::IsWindow(related->m_hWnd)) ::InvalidateRect(related->m_hWnd, nullptr, TRUE);
}

// Overridable notification hooks. The base controller leaves scheduling conflicts
// to the current storyboard and does not consume any variable events.
// Symbol: ?OnBeforeAnimationStart@CAnimationController@@UEAAXPEAVCAnimationGroup@@@Z
void CAnimationController::OnBeforeAnimationStart(CAnimationGroup*) {}
// Symbol: ?OnAnimationTimerPreUpdate@CAnimationController@@UEAAXXZ
void CAnimationController::OnAnimationTimerPreUpdate() {}
// Symbol: ?OnAnimationTimerRenderingTooSlow@CAnimationController@@UEAAXI@Z
void CAnimationController::OnAnimationTimerRenderingTooSlow(UINT) {}
// Symbol: ?OnAnimationValueChanged@CAnimationController@@UEAAXPEAVCAnimationGroup@@PEAVCAnimationBaseObject@@PEAUIUIAnimationVariable@@NN@Z
void CAnimationController::OnAnimationValueChanged(CAnimationGroup*, CAnimationBaseObject*,
                                                    IUIAnimationVariable*, double, double) {}
// Symbol: ?OnAnimationIntegerValueChanged@CAnimationController@@UEAAXPEAVCAnimationGroup@@PEAVCAnimationBaseObject@@PEAUIUIAnimationVariable@@HH@Z
void CAnimationController::OnAnimationIntegerValueChanged(CAnimationGroup*, CAnimationBaseObject*,
                                                           IUIAnimationVariable*, int, int) {}
// Symbol: ?OnStoryboardStatusChanged@CAnimationController@@UEAAXPEAVCAnimationGroup@@W4__MIDL___MIDL_itf_UIAnimation_0000_0002_0001@@1@Z
void CAnimationController::OnStoryboardStatusChanged(CAnimationGroup*, UI_ANIMATION_STORYBOARD_STATUS,
                                                      UI_ANIMATION_STORYBOARD_STATUS) {}
// Symbol: ?OnStoryboardUpdated@CAnimationController@@UEAAXPEAVCAnimationGroup@@@Z
void CAnimationController::OnStoryboardUpdated(CAnimationGroup*) {}
// Symbol: ?OnHasPriorityCancel@CAnimationController@@UEAAHPEAVCAnimationGroup@@0W4__MIDL___MIDL_itf_UIAnimation_0000_0008_0001@@@Z
BOOL CAnimationController::OnHasPriorityCancel(CAnimationGroup*, CAnimationGroup*, UI_ANIMATION_PRIORITY_EFFECT) {
    return FALSE;
}
// Symbol: ?OnHasPriorityCompress@CAnimationController@@UEAAHPEAVCAnimationGroup@@0W4__MIDL___MIDL_itf_UIAnimation_0000_0008_0001@@@Z
BOOL CAnimationController::OnHasPriorityCompress(CAnimationGroup*, CAnimationGroup*, UI_ANIMATION_PRIORITY_EFFECT) {
    return FALSE;
}
// Symbol: ?OnHasPriorityConclude@CAnimationController@@UEAAHPEAVCAnimationGroup@@0W4__MIDL___MIDL_itf_UIAnimation_0000_0008_0001@@@Z
BOOL CAnimationController::OnHasPriorityConclude(CAnimationGroup*, CAnimationGroup*, UI_ANIMATION_PRIORITY_EFFECT) {
    return FALSE;
}
// Symbol: ?OnHasPriorityTrim@CAnimationController@@UEAAHPEAVCAnimationGroup@@0W4__MIDL___MIDL_itf_UIAnimation_0000_0008_0001@@@Z
BOOL CAnimationController::OnHasPriorityTrim(CAnimationGroup*, CAnimationGroup*, UI_ANIMATION_PRIORITY_EFFECT) {
    return FALSE;
}
