#pragma once
#include "AnimationObjects.h"
#include <new>

// In-place objects are shared with clients compiled with the MFC SDK. Keep
// their owned COM references and collection heads in the public ABI layout.
class CAnimationGroup {
    friend class CAnimationController;
    UINT id;
    CAnimationController* owner;
protected:
    void AddKeyframes(IUIAnimationStoryboard*, BOOL deep);
    void AddTransitions(IUIAnimationStoryboard*, BOOL keyed);
    BOOL CreateTransitions();
public:
    CAnimationGroup(CAnimationController*, UINT id);
    ~CAnimationGroup();
    void ApplyTransitions();
    void RemoveTransitions();
    void RemoveKeyframes();
    CAnimationBaseObject* FindAnimationObject(IUIAnimationVariable*);
    BOOL Animate(IUIAnimationManager*, IUIAnimationTimer*, BOOL scheduleNow);
    BOOL Schedule(IUIAnimationTimer*, double time);
    void SetAutodestroyTransitions(BOOL destroy);

    CObList objects;
    CObList keys;
    IUIAnimationStoryboard* storyboard = nullptr;
    BOOL destroyKeys = TRUE;
    BOOL clearTransitions = TRUE;
    BOOL destroyObjects = FALSE;
};
static_assert(sizeof(CAnimationGroup) == 152 && offsetof(CAnimationGroup, storyboard) == 0x80);

class CAnimationController : public CObject {
public:
    CAnimationController();
    ~CAnimationController() override;
    static CObject* CreateObject();
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CAnimationController__SAPEAUCRuntimeClass__XZ();
    }
    IUIAnimationManager* GetUIAnimationManager();
    IUIAnimationTimer* GetUIAnimationTimer();
    IUIAnimationTransitionFactory* GetUITransitionFactory();
    IUIAnimationTransitionLibrary* GetUITransitionLibrary();
    static CBaseKeyFrame* GetKeyframeStoryboardStart();
    virtual BOOL EnableAnimationManagerEvent(BOOL);
    virtual BOOL EnablePriorityComparisonHandler(DWORD_PTR);
    virtual BOOL EnableStoryboardEventHandler(UINT, BOOL);
    virtual BOOL EnableAnimationTimerEventHandler(BOOL, UI_ANIMATION_IDLE_BEHAVIOR);
    virtual void UpdateAnimationManager();
    virtual BOOL IsAnimationInProgress();
    CAnimationGroup* AddAnimationObject(CAnimationBaseObject*);
    void RemoveAnimationObject(CAnimationBaseObject*, BOOL keep);
    void RemoveAnimationGroup(UINT group);
    void RemoveAllAnimationGroups();
    void RemoveTransitions(UINT group);
    CKeyFrame* CreateKeyframe(UINT group, CBaseTransition*);
    CKeyFrame* CreateKeyframe(UINT group, CBaseKeyFrame*, double);
    BOOL AddKeyframeToGroup(UINT, CBaseKeyFrame*);
    CAnimationGroup* FindAnimationGroup(UINT);
    CAnimationGroup* FindAnimationGroup(IUIAnimationStoryboard*);
    BOOL FindAnimationObject(IUIAnimationVariable*, CAnimationBaseObject**, CAnimationGroup**);
    BOOL AnimateGroup(UINT, BOOL scheduleNow);
    BOOL ScheduleGroup(UINT, double time);
    void CleanUpGroup(UINT);

    virtual void OnBeforeAnimationStart(CAnimationGroup*);
    virtual void OnAnimationManagerStatusChanged(UI_ANIMATION_MANAGER_STATUS, UI_ANIMATION_MANAGER_STATUS);
    virtual void OnAnimationValueChanged(CAnimationGroup*, CAnimationBaseObject*,
                                         IUIAnimationVariable*, double, double);
    virtual void OnAnimationIntegerValueChanged(CAnimationGroup*, CAnimationBaseObject*,
                                                IUIAnimationVariable*, int, int);
    virtual void OnStoryboardStatusChanged(CAnimationGroup*, UI_ANIMATION_STORYBOARD_STATUS,
                                           UI_ANIMATION_STORYBOARD_STATUS);
    virtual void OnStoryboardUpdated(CAnimationGroup*);
    virtual BOOL OnHasPriorityCancel(CAnimationGroup*, CAnimationGroup*, UI_ANIMATION_PRIORITY_EFFECT);
    virtual BOOL OnHasPriorityConclude(CAnimationGroup*, CAnimationGroup*, UI_ANIMATION_PRIORITY_EFFECT);
    virtual BOOL OnHasPriorityTrim(CAnimationGroup*, CAnimationGroup*, UI_ANIMATION_PRIORITY_EFFECT);
    virtual BOOL OnHasPriorityCompress(CAnimationGroup*, CAnimationGroup*, UI_ANIMATION_PRIORITY_EFFECT);
    virtual void OnAnimationTimerPreUpdate();
    virtual void OnAnimationTimerPostUpdate();
    virtual void OnAnimationTimerRenderingTooSlow(UINT);

protected:
    virtual void OnAfterSchedule(CAnimationGroup*);
    void CleanUpGroup(CAnimationGroup*);
    CAnimationGroup* GetOrCreateGroup(UINT id);

    BOOL valid = TRUE;
    IUIAnimationManager* manager = nullptr;
    IUIAnimationTransitionLibrary* library = nullptr;
    IUIAnimationTimer* timer = nullptr;
    IUIAnimationTransitionFactory* factory = nullptr;
    CWnd* related = nullptr;
    CList<CAnimationGroup*, CAnimationGroup*> groups;
};
static_assert(sizeof(CAnimationController) == 112);

namespace openmfc::detail::animation {
template<class Interface>
class Handler : public Interface {
public:
    explicit Handler(CAnimationController* owner) : controller(owner) {}
    STDMETHODIMP QueryInterface(REFIID iid, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (iid != __uuidof(Interface) && iid != __uuidof(IUnknown)) return E_NOINTERFACE;
        *out = static_cast<Interface*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&refs); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG count = InterlockedDecrement(&refs);
        if (!count) delete this;
        return count;
    }
protected:
    virtual ~Handler() = default;
    CAnimationController* controller;
private:
    LONG refs = 1;
};

template<class Event, class Setter>
BOOL Install(CAnimationController* controller, BOOL enable, Setter set) {
    if (!enable) return SUCCEEDED(set(nullptr));
    auto* handler = new (std::nothrow) Event(controller);
    if (!handler) return FALSE;
    HRESULT result = set(handler);
    handler->Release();
    return SUCCEEDED(result);
}
}
