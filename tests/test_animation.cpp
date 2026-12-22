// Independent SDK client. Local COM objects give the controller a deterministic
// clock and storyboard, including when UIAnimation is unavailable under Wine.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxanimationcontroller.h>
#include <cstdio>

namespace {
int failures;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

template<class I> struct LocalService : I {
    ULONG refs = 1;
    STDMETHODIMP QueryInterface(REFIID iid, void** out) override {
        *out = nullptr;
        if (iid != __uuidof(IUnknown) && iid != __uuidof(I)) return E_NOINTERFACE;
        *out = static_cast<I*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs > 1); return --refs; }
};

struct Variable : LocalService<IUIAnimationVariable> {
    double current = 0;
    ATL::CComPtr<IUIAnimationVariableChangeHandler> changed;
    ATL::CComPtr<IUIAnimationVariableIntegerChangeHandler> integerChanged;
    STDMETHODIMP GetValue(double* out) override { *out = current; return S_OK; }
    STDMETHODIMP GetIntegerValue(INT32* out) override { *out = static_cast<int>(current); return S_OK; }
    STDMETHODIMP SetVariableChangeHandler(IUIAnimationVariableChangeHandler* value) override {
        changed = value;
        return S_OK;
    }
    STDMETHODIMP SetVariableIntegerChangeHandler(IUIAnimationVariableIntegerChangeHandler* value) override {
        integerChanged = value;
        return S_OK;
    }
    STDMETHODIMP GetFinalValue(double*) override { return E_NOTIMPL; }
    STDMETHODIMP GetPreviousValue(double*) override { return E_NOTIMPL; }
    STDMETHODIMP GetFinalIntegerValue(INT32*) override { return E_NOTIMPL; }
    STDMETHODIMP GetPreviousIntegerValue(INT32*) override { return E_NOTIMPL; }
    STDMETHODIMP GetCurrentStoryboard(IUIAnimationStoryboard**) override { return E_NOTIMPL; }
    STDMETHODIMP SetLowerBound(double) override { return E_NOTIMPL; }
    STDMETHODIMP SetUpperBound(double) override { return E_NOTIMPL; }
    STDMETHODIMP SetRoundingMode(UI_ANIMATION_ROUNDING_MODE) override { return E_NOTIMPL; }
    STDMETHODIMP SetTag(IUnknown*, UINT32) override { return E_NOTIMPL; }
    STDMETHODIMP GetTag(IUnknown**, UINT32*) override { return E_NOTIMPL; }
};

struct Clock : LocalService<IUIAnimationTimer> {
    double now = 12.5;
    STDMETHODIMP GetTime(double* seconds) override { *seconds = now; return S_OK; }
    STDMETHODIMP SetTimerUpdateHandler(IUIAnimationTimerUpdateHandler*, UI_ANIMATION_IDLE_BEHAVIOR) override {
        return E_NOTIMPL;
    }
    STDMETHODIMP SetTimerEventHandler(IUIAnimationTimerEventHandler*) override { return E_NOTIMPL; }
    STDMETHODIMP Enable() override { return E_NOTIMPL; }
    STDMETHODIMP Disable() override { return E_NOTIMPL; }
    STDMETHODIMP IsEnabled() override { return E_NOTIMPL; }
    STDMETHODIMP SetFrameRateThreshold(UINT32) override { return E_NOTIMPL; }
};

struct Transition : LocalService<IUIAnimationTransition> {
    STDMETHODIMP SetInitialValue(double) override { return E_NOTIMPL; }
    STDMETHODIMP SetInitialVelocity(double) override { return E_NOTIMPL; }
    STDMETHODIMP IsDurationKnown() override { return S_OK; }
    STDMETHODIMP GetDuration(double* time) override { *time = 3; return S_OK; }
};

struct Step : CBaseTransition {
    Transition& service;
    explicit Step(Transition& target) : service(target) {}
    BOOL Create(IUIAnimationTransitionLibrary*, IUIAnimationTransitionFactory*) override {
        m_transition = &service;
        return TRUE;
    }
};

struct Board : LocalService<IUIAnimationStoryboard> {
    double scheduled = -1;
    UINT32 tag = 0;
    int plain = 0, keyed = 0, offsets = 0, after = 0;
    UI_ANIMATION_KEYFRAME first = reinterpret_cast<UI_ANIMATION_KEYFRAME>(1);
    UI_ANIMATION_KEYFRAME next = reinterpret_cast<UI_ANIMATION_KEYFRAME>(2);
    ATL::CComPtr<IUIAnimationStoryboardEventHandler> events;
    STDMETHODIMP AddTransition(IUIAnimationVariable* v, IUIAnimationTransition* t) override {
        CHECK(v && t);
        ++plain;
        return S_OK;
    }
    STDMETHODIMP AddKeyframeAtOffset(UI_ANIMATION_KEYFRAME from, double offset, UI_ANIMATION_KEYFRAME* key) override {
        CHECK(from == UI_ANIMATION_KEYFRAME_STORYBOARD_START && offset == 1.25);
        *key = first;
        ++offsets;
        return S_OK;
    }
    STDMETHODIMP AddKeyframeAfterTransition(IUIAnimationTransition* t, UI_ANIMATION_KEYFRAME* key) override {
        CHECK(t);
        *key = next;
        ++after;
        return S_OK;
    }
    STDMETHODIMP AddTransitionAtKeyframe(IUIAnimationVariable* v, IUIAnimationTransition* t,
                                        UI_ANIMATION_KEYFRAME key) override {
        CHECK(v && t && key == first);
        ++keyed;
        return S_OK;
    }
    STDMETHODIMP AddTransitionBetweenKeyframes(IUIAnimationVariable* v, IUIAnimationTransition* t,
            UI_ANIMATION_KEYFRAME start, UI_ANIMATION_KEYFRAME end) override {
        CHECK(v && t && start == first && end == next);
        ++keyed;
        return S_OK;
    }
    STDMETHODIMP Schedule(double time, UI_ANIMATION_SCHEDULING_RESULT*) override {
        scheduled = time;
        return S_OK;
    }
    STDMETHODIMP SetTag(IUnknown*, UINT32 id) override { tag = id; return S_OK; }
    STDMETHODIMP GetTag(IUnknown** object, UINT32* id) override {
        if (object) *object = nullptr;
        *id = tag;
        return S_OK;
    }
    STDMETHODIMP SetStoryboardEventHandler(IUIAnimationStoryboardEventHandler* handler) override {
        events = handler;
        return S_OK;
    }
    STDMETHODIMP RepeatBetweenKeyframes(UI_ANIMATION_KEYFRAME, UI_ANIMATION_KEYFRAME, INT32) override {
        return E_NOTIMPL;
    }
    STDMETHODIMP HoldVariable(IUIAnimationVariable*) override { return E_NOTIMPL; }
    STDMETHODIMP SetLongestAcceptableDelay(double) override { return E_NOTIMPL; }
    STDMETHODIMP Conclude() override { return E_NOTIMPL; }
    STDMETHODIMP Finish(double) override { return E_NOTIMPL; }
    STDMETHODIMP Abandon() override { return E_NOTIMPL; }
    STDMETHODIMP GetStatus(UI_ANIMATION_STORYBOARD_STATUS*) override { return E_NOTIMPL; }
    STDMETHODIMP GetElapsedTime(double*) override { return E_NOTIMPL; }
};

struct Manager : LocalService<IUIAnimationManager> {
    Board board;
    Variable variable;
    bool busy = true;
    double updated = -1;
    ATL::CComPtr<IUIAnimationManagerEventHandler> events;
    ATL::CComPtr<IUIAnimationPriorityComparison> cancel;
    STDMETHODIMP CreateAnimationVariable(double initial, IUIAnimationVariable** out) override {
        variable.current = initial;
        variable.AddRef();
        *out = &variable;
        return S_OK;
    }
    STDMETHODIMP CreateStoryboard(IUIAnimationStoryboard** out) override {
        board.AddRef();
        *out = &board;
        return S_OK;
    }
    STDMETHODIMP Update(double time, UI_ANIMATION_UPDATE_RESULT*) override { updated = time; return S_OK; }
    STDMETHODIMP GetStatus(UI_ANIMATION_MANAGER_STATUS* out) override {
        *out = busy ? UI_ANIMATION_MANAGER_BUSY : UI_ANIMATION_MANAGER_IDLE;
        return S_OK;
    }
    STDMETHODIMP SetManagerEventHandler(IUIAnimationManagerEventHandler* h) override {
        events = h;
        return S_OK;
    }
    STDMETHODIMP SetCancelPriorityComparison(IUIAnimationPriorityComparison* h) override {
        cancel = h;
        return S_OK;
    }
    STDMETHODIMP SetTrimPriorityComparison(IUIAnimationPriorityComparison*) override { return S_OK; }
    STDMETHODIMP SetCompressPriorityComparison(IUIAnimationPriorityComparison*) override { return S_OK; }
    STDMETHODIMP SetConcludePriorityComparison(IUIAnimationPriorityComparison*) override { return S_OK; }
    STDMETHODIMP ScheduleTransition(IUIAnimationVariable*, IUIAnimationTransition*, double) override { return E_NOTIMPL; }
    STDMETHODIMP FinishAllStoryboards(double) override { return E_NOTIMPL; }
    STDMETHODIMP AbandonAllStoryboards() override { return E_NOTIMPL; }
    STDMETHODIMP GetVariableFromTag(IUnknown*, UINT32, IUIAnimationVariable**) override { return E_NOTIMPL; }
    STDMETHODIMP GetStoryboardFromTag(IUnknown*, UINT32, IUIAnimationStoryboard**) override { return E_NOTIMPL; }
    STDMETHODIMP SetAnimationMode(UI_ANIMATION_MODE) override { return E_NOTIMPL; }
    STDMETHODIMP Pause() override { return E_NOTIMPL; }
    STDMETHODIMP Resume() override { return E_NOTIMPL; }
    STDMETHODIMP SetDefaultLongestAcceptableDelay(double) override { return E_NOTIMPL; }
    STDMETHODIMP Shutdown() override { return E_NOTIMPL; }
};

struct Controller : CAnimationController {
    int starts = 0, ends = 0, updates = 0, changes = 0;
    CAnimationBaseObject* source = nullptr;
    Controller(Manager& manager, Clock& clock) {
        m_pAnimationManager = &manager;
        m_pAnimationTimer = &clock;
    }
    void OnBeforeAnimationStart(CAnimationGroup*) override { ++starts; }
    void OnAfterSchedule(CAnimationGroup* g) override { ++ends; CAnimationController::OnAfterSchedule(g); }
    void OnStoryboardUpdated(CAnimationGroup*) override { ++updates; }
    void OnAnimationValueChanged(CAnimationGroup* g, CAnimationBaseObject* obj, IUIAnimationVariable*,
                                 double current, double previous) override {
        CHECK(g && g->GetGroupID() == 77 && current == 8.5 && previous == 6);
        source = obj;
        ++changes;
    }
    BOOL OnHasPriorityCancel(CAnimationGroup* a, CAnimationGroup* b, UI_ANIMATION_PRIORITY_EFFECT) override {
        return a == b;
    }
};

void testValues() {
    CAnimationPoint origin;
    CHECK(origin.GetObjectID() == 0 && origin.GetGroupID() == 0);
    CAnimationPoint point(CPoint(9, -12), 17);
    CHECK(point.GetGroupID() == 17 && point.GetObjectID() == UINT_MAX);
    CHECK(point.GetX().GetDefaultValue() == 9 && point.GetY().GetDefaultValue() == -12);
    CPoint p;
    CHECK(point.GetValue(p) && p == CPoint(9, -12));
    point.SetDefaultValue(CPoint(-3, 5));
    CHECK(point.GetDefaultValue() == CPoint(-3, 5));
    CAnimationSize size(CSize(10, 20), 17);
    CSize s;
    CHECK(size.GetValue(s) && s == CSize(10, 20));
    size.SetDefaultValue(CSize(30, 40));
    CHECK(size.GetDefaultValue() == CSize(30, 40));
    CAnimationRect rectangle(CPoint(2, 3), CSize(10, 20), 26, 28, 0x1234567887654321ULL);
    CHECK(rectangle.GetUserData() == 0x1234567887654321ULL);
    CHECK(rectangle.GetDefaultValue() == CRect(2, 3, 12, 23));
    rectangle.SetDefaultValue(CRect(-2, -3, 25, 16));
    rectangle.m_bFixedSize = TRUE;
    rectangle.GetLeft().SetDefaultValue(7);
    CRect rect;
    CHECK(rectangle.GetValue(rect) && rect == CRect(7, -3, 34, 16));
    CAnimationColor color(RGB(0, 100, 240), 7);
    CHECK(color.GetR().GetDefaultValue() == 0 && color.GetB().GetDefaultValue() == 240);
    color.SetDefaultValue(RGB(255, 67, 2));
    COLORREF rgb;
    CHECK(color.GetValue(rgb) && rgb == RGB(255, 67, 2));
    CAnimationValue value(-3.85, 22);
    int integer;
    double real;
    CHECK(value.GetValue(integer) && integer == -3);
    CHECK(value.GetValue(real) && real == -3.85);
    CHECK(value.GetVariable().GetParentAnimationObject() == nullptr);
    CHECK(value.GetAutodestroyTransitions() && !value.GetVariable().m_bAutodestroyTransitions);
}

void testGroups() {
    CAnimationController a, b;
    auto* runtime = a.GetRuntimeClass();
    CHECK(runtime && runtime->m_nObjectSize == sizeof(a) && runtime->m_pfnCreateObject);
    if (runtime && runtime->m_pfnCreateObject) {
        CObject* clone = runtime->m_pfnCreateObject();
        CHECK(clone && clone->GetRuntimeClass() == runtime);
        delete clone;
    }
    CAnimationValue x(1.75, 0), y(9.25, 0);
    auto* g = a.AddAnimationObject(&x);
    CHECK(g && g->GetGroupID() == 0 && !g->m_bAutodestroyAnimationObjects);
    CHECK(g && a.AddAnimationObject(&x) == g && !b.AddAnimationObject(&x));
    CHECK(a.AddAnimationObject(&y) == g && g->m_lstAnimationObjects.GetCount() == 2);
    y.SetID(123, 456);
    auto* other = a.FindAnimationGroup(456);
    CHECK(y.GetObjectID() == 123 && y.GetGroupID() == 456);
    CHECK(other && other != g && other->m_lstAnimationObjects.GetCount() == 1);
    CHECK(g->m_lstAnimationObjects.GetCount() == 1);
    g->SetAutodestroyTransitions(FALSE);
    CHECK(!x.GetAutodestroyTransitions() && y.GetAutodestroyTransitions());
    a.RemoveAnimationObject(&x);
    CHECK(g->m_lstAnimationObjects.IsEmpty());
    auto* peer = b.AddAnimationObject(&x);
    CHECK(peer && peer != g && b.FindAnimationGroup(0U) == peer);
    auto* start = a.GetKeyframeStoryboardStart();
    CHECK(start && start == b.GetKeyframeStoryboardStart() && start->IsAdded());
    CHECK(start && start->GetAnimationKeyframe() == UI_ANIMATION_KEYFRAME_STORYBOARD_START);
    auto* key = a.CreateKeyframe(123, start, 1.25);
    CHECK(key && !key->IsAdded() && key->GetExistingKeyframe() == start && key->GetOffset() == 1.25);
    auto* group = a.FindAnimationGroup(123);
    CHECK(group && a.AddKeyframeToGroup(123, key) && group->m_lstKeyFrames.GetCount() == 1);
    a.CleanUpGroup(123);
    CHECK(group && group->m_lstKeyFrames.IsEmpty());
    a.RemoveAnimationGroup(123);
    CHECK(!a.FindAnimationGroup(123));
    a.RemoveAllAnimationGroups();
    CHECK(!a.FindAnimationGroup(0U) && b.FindAnimationGroup(0U) == peer);
}

void testStoryboard() {
    Manager manager;
    Clock clock;
    Transition transition1, transition2;
    {
        Controller controller(manager, clock);
        CHECK(controller.IsValid() && controller.IsAnimationInProgress());
        manager.busy = false;
        CHECK(!controller.IsAnimationInProgress());
        controller.UpdateAnimationManager();
        CHECK(manager.updated == clock.now);
        CHECK(controller.EnableAnimationManagerEvent() && manager.events);
        CHECK(controller.EnableAnimationManagerEvent(FALSE) && !manager.events);
        Step regular(transition1), keyed(transition2);
        CAnimationValue x(6, 77);
        auto* group = controller.AddAnimationObject(&x);
        group->SetAutodestroyTransitions(FALSE);
        auto& variable = x.GetVariable();
        CHECK(variable.Create(&manager) && variable.GetVariable() == &manager.variable);
        CHECK(manager.variable.current == 6);
        manager.variable.current = 8.5;
        double value;
        CHECK(x.GetValue(value) && value == 8.5);
        CAnimationBaseObject* found = nullptr;
        CAnimationGroup* container = nullptr;
        CHECK(controller.FindAnimationObject(&manager.variable, &found, &container));
        CHECK(found == &x && container == group && group->FindAnimationObject(&manager.variable) == &x);
        auto* frame = controller.CreateKeyframe(77, controller.GetKeyframeStoryboardStart(), 1.25);
        auto* after = controller.CreateKeyframe(77, &regular);
        CHECK(after && after->GetTransition() == &regular && !after->IsKeyframeAtOffset());
        keyed.SetKeyframes(frame, after);
        x.AddTransition(&regular);
        x.AddTransition(&keyed);
        CHECK(regular.GetRelatedVariable() == &variable);
        CHECK(controller.AnimateGroup(77, FALSE));
        Board& board = manager.board;
        CHECK(board.tag == 77 && board.scheduled == -1 && controller.FindAnimationGroup(&board) == group);
        // Offset frames are submitted in both the initial and dependency passes.
        CHECK(board.offsets == 2 && board.after == 1 && board.plain == 1 && board.keyed == 1);
        CHECK(regular.IsAdded() && keyed.IsAdded() && frame->IsAdded() && after->IsAdded());
        CHECK(controller.EnableStoryboardEventHandler(77) && board.events);
        if (board.events) CHECK(SUCCEEDED(board.events->OnStoryboardUpdated(&board)) && controller.updates == 1);
        CHECK(controller.EnableStoryboardEventHandler(77, FALSE) && !board.events);
        CHECK(controller.EnablePriorityComparisonHandler(1) && manager.cancel);
        if (manager.cancel)
            CHECK(manager.cancel->HasPriority(&board, &board, UI_ANIMATION_PRIORITY_EFFECT_FAILURE) == S_OK);
        CHECK(controller.EnablePriorityComparisonHandler(0) && !manager.cancel);
        x.EnableValueChangedEvent(&controller, TRUE);
        CHECK(manager.variable.changed);
        if (manager.variable.changed) {
            CHECK(SUCCEEDED(manager.variable.changed->OnValueChanged(&board, &manager.variable, 8.5, 6)));
            CHECK(controller.source == &x && controller.changes == 1);
        }
        x.EnableValueChangedEvent(&controller, FALSE);
        CHECK(!manager.variable.changed);
        CHECK(controller.ScheduleGroup(77, 42.0) && board.scheduled == 42.0);
        CHECK(controller.starts == 1 && controller.ends == 1 && group->m_lstKeyFrames.IsEmpty());
        CHECK(controller.ScheduleGroup(77) && board.scheduled == clock.now);
        CHECK(controller.starts == 2 && controller.ends == 2);
        x.SetDefaultValue(4.5);
        CHECK(!variable.GetVariable() && x.GetValue(value) && value == 4.5);
        controller.RemoveAllAnimationGroups();
    }
    CHECK(clock.refs == 1 && manager.refs == 1 && manager.board.refs == 1 && manager.variable.refs == 1);
    CHECK(transition1.refs == 1 && transition2.refs == 1);
}
}

int main() {
    testValues();
    testGroups();
    testStoryboard();
    std::printf("Animation tests %s\n", failures ? "failed" : "passed");
    return failures ? 1 : 0;
}
