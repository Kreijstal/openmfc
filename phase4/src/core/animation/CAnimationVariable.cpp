// CAnimationVariable — OpenMFC implementation.
// Sources: gdicore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/GdicoreSupport.h"

#include "detail/RetailVisualVtables.h"
#include <uianimation.h>
#include <new>
#include <type_traits>
extern "C" void* MS_ABI impl__GetUIAnimationManager_CAnimationController__QEAAPEAUIUIAnimationManager__XZ(void*);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBaseTransition__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*, const CRuntimeClass*);
extern "C" int MS_ABI impl__AddToStoryboard_CBaseTransition__QEAAHPEAUIUIAnimationStoryboard___Z(void*,void*);
extern "C" int MS_ABI impl__AddToStoryboardAtKeyframes_CBaseTransition__QEAAHPEAUIUIAnimationStoryboard___Z(void*,void*);
extern "C" void* MS_ABI impl__FindAnimationGroup_CAnimationController__QEAAPEAVCAnimationGroup__PEAUIUIAnimationStoryboard___Z(void*,void*);
extern "C" int MS_ABI impl__FindAnimationObject_CAnimationController__QEAAHPEAUIUIAnimationVariable__PEAPEAVCAnimationBaseObject__PEAPEAVCAnimationGroup___Z(void*,void*,void**,void**);
extern "C" void* MS_ABI impl__FindAnimationObject_CAnimationGroup__QEAAPEAVCAnimationBaseObject__PEAUIUIAnimationVariable___Z(void*,void*);
namespace {
template<class F> F AnimationSlot(void* p, unsigned n) { return reinterpret_cast<F>((*static_cast<void***>(p))[n]); }
bool IsTransition(CObject* p) { return p && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(p,impl__GetThisClass_CBaseTransition__SAPEAUCRuntimeClass__XZ()); }
// Callback bodies are the inline handlers in afxanimationcontroller.h. The
// COM variable owns the installed handler; enabling an event adds no side state.
template<bool Integer> struct ChangeHandler : std::conditional_t<Integer,IUIAnimationVariableIntegerChangeHandler,IUIAnimationVariableChangeHandler> {
    void* controller;
    ULONG refs=1;
    explicit ChangeHandler(void* p) : controller(p) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out) return E_POINTER;
        using Interface=std::conditional_t<Integer,IUIAnimationVariableIntegerChangeHandler,IUIAnimationVariableChangeHandler>;
        if (iid==__uuidof(IUnknown) || iid==__uuidof(Interface)) { *out=this; AddRef(); return S_OK; }
        *out=nullptr; return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ::InterlockedIncrement(reinterpret_cast<LONG*>(&refs)); }
    ULONG STDMETHODCALLTYPE Release() override { ULONG n=::InterlockedDecrement(reinterpret_cast<LONG*>(&refs)); if (!n) delete this; return n; }
    HRESULT Notify(IUIAnimationStoryboard* storyboard,IUIAnimationVariable* variable,double value,double previous) {
        if (!controller) return E_FAIL;
        if (!storyboard && variable) variable->GetCurrentStoryboard(&storyboard);
        void* group=nullptr; void* object=nullptr;
        if (storyboard) {
            group=impl__FindAnimationGroup_CAnimationController__QEAAPEAVCAnimationGroup__PEAUIUIAnimationStoryboard___Z(controller,storyboard);
            if (!group) return E_FAIL;
            object=impl__FindAnimationObject_CAnimationGroup__QEAAPEAVCAnimationBaseObject__PEAUIUIAnimationVariable___Z(group,variable);
            if (!object) return E_FAIL;
        } else impl__FindAnimationObject_CAnimationController__QEAAHPEAUIUIAnimationVariable__PEAPEAVCAnimationBaseObject__PEAPEAVCAnimationGroup___Z(controller,variable,&object,&group);
        if constexpr(Integer)
            AnimationSlot<void (MS_ABI*)(void*,void*,void*,void*,int,int)>(controller,14)(controller,group,object,variable,(int)value,(int)previous);
        else AnimationSlot<void (MS_ABI*)(void*,void*,void*,void*,double,double)>(controller,13)(controller,group,object,variable,value,previous);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnValueChanged(IUIAnimationStoryboard* s,IUIAnimationVariable* v,double n,double p) { return Notify(s,v,n,p); }
    HRESULT STDMETHODCALLTYPE OnIntegerValueChanged(IUIAnimationStoryboard* s,IUIAnimationVariable* v,INT32 n,INT32 p) { return Notify(s,v,n,p); }
};
void EnableEvent(CAnimationVariable* p,void* controller,BOOL enable,bool integer) {
    if (!controller) return;
    if (!p->m_variable && !AnimationSlot<int (MS_ABI*)(void*,void*)>(p,1)(p,impl__GetUIAnimationManager_CAnimationController__QEAAPEAUIUIAnimationManager__XZ(controller))) return;
    auto* variable=static_cast<IUIAnimationVariable*>(p->m_variable);
    if (!variable) return;
    if (integer) {
        auto* h=enable?new(std::nothrow) ChangeHandler<true>(controller):nullptr;
        if (!enable || h) variable->SetVariableIntegerChangeHandler(h);
        if (h) h->Release();
    } else {
        auto* h=enable?new(std::nothrow) ChangeHandler<false>(controller):nullptr;
        if (!enable || h) variable->SetVariableChangeHandler(h);
        if (h) h->Release();
    }
}
}

// Symbol: ??0CAnimationVariable@@QEAA@N@Z
extern "C" CAnimationVariable* MS_ABI impl___0CAnimationVariable__QEAA_N_Z(CAnimationVariable* pThis, double defaultValue) {
    return new(pThis) CAnimationVariable(defaultValue);
}
// Symbol: ??1CAnimationVariable@@UEAA@XZ
extern "C" void MS_ABI impl___1CAnimationVariable__UEAA_XZ(CAnimationVariable* pThis) {
    pThis->CAnimationVariable::~CAnimationVariable();
}
// Symbol: ?Create@CAnimationVariable@@UEAAHPEAUIUIAnimationManager@@@Z
extern "C" int MS_ABI impl__Create_CAnimationVariable__UEAAHPEAUIUIAnimationManager___Z(CAnimationVariable* pThis, void* manager) {
    // Retail RVA 0x3d10.
    if (!manager) return FALSE;
    if (pThis->m_variable) { auto* old=static_cast<IUnknown*>(pThis->m_variable); pThis->m_variable=nullptr; old->Release(); }
    return SUCCEEDED(static_cast<IUIAnimationManager*>(manager)->CreateAnimationVariable(pThis->m_dblDefaultValue,reinterpret_cast<IUIAnimationVariable**>(&pThis->m_variable)));
}
// Symbol: ?CreateTransitions@CAnimationVariable@@QEAAHPEAUIUIAnimationTransitionLibrary@@PEAUIUIAnimationTransitionFactory@@@Z
extern "C" int MS_ABI impl__CreateTransitions_CAnimationVariable__QEAAHPEAUIUIAnimationTransitionLibrary__PEAUIUIAnimationTransitionFactory___Z(
    CAnimationVariable* pThis, void* library, void* factory) {
    // Retail RVA 0x3d80: an empty transition list succeeds even with NULL arguments.
    auto pos=pThis->m_lstTransitions.GetHeadPosition();
    while (pos!=CObList::POSITION(nullptr)) {
        CObject* transition=pThis->m_lstTransitions.GetNext(pos);
        if (!IsTransition(transition) || !AnimationSlot<int (MS_ABI*)(void*,void*,void*)>(transition,5)(transition,library,factory)) return FALSE;
    }
    return TRUE;
}
// Symbol: ?AddTransition@CAnimationVariable@@QEAAXPEAVCBaseTransition@@@Z
extern "C" void MS_ABI impl__AddTransition_CAnimationVariable__QEAAXPEAVCBaseTransition___Z(CAnimationVariable* pThis, void* transition) {
    // Retail RVA 0x3e80: a transition belongs to only one variable.
    if (!transition) return;
    void** related=reinterpret_cast<void**>(static_cast<char*>(transition)+0x28);
    if (*related) return;
    *related=pThis;
    pThis->m_lstTransitions.AddTail(static_cast<CObject*>(transition));
}
// Symbol: ?ClearTransitions@CAnimationVariable@@QEAAXH@Z
extern "C" void MS_ABI impl__ClearTransitions_CAnimationVariable__QEAAXH_Z(CAnimationVariable* pThis, int autodestroy) {
    // Retail RVA 0x3eb0.
    if (!autodestroy && !pThis->m_bAutodestroyTransitions) { pThis->m_lstTransitions.RemoveAll(); return; }
    while (!pThis->m_lstTransitions.IsEmpty()) {
        CObject* object=pThis->m_lstTransitions.RemoveHead();
        if (object) AnimationSlot<void* (MS_ABI*)(void*,UINT)>(object,1)(object,1);
    }
}
// Symbol: ?EnableValueChangedEvent@CAnimationVariable@@QEAAXPEAVCAnimationController@@H@Z
extern "C" void MS_ABI impl__EnableValueChangedEvent_CAnimationVariable__QEAAXPEAVCAnimationController__H_Z(CAnimationVariable* pThis,void* controller,int enable) {
    // Retail RVA 0x3fd0.
    EnableEvent(pThis,controller,enable,false);
}
// Symbol: ?EnableIntegerValueChangedEvent@CAnimationVariable@@QEAAXPEAVCAnimationController@@H@Z
extern "C" void MS_ABI impl__EnableIntegerValueChangedEvent_CAnimationVariable__QEAAXPEAVCAnimationController__H_Z(CAnimationVariable* pThis,void* controller,int enable) {
    // Retail RVA 0x40e0.
    EnableEvent(pThis,controller,enable,true);
}
// Symbol: ?ApplyTransitions@CAnimationVariable@@QEAAXPEAVCAnimationController@@PEAUIUIAnimationStoryboard@@H@Z
extern "C" void MS_ABI impl__ApplyTransitions_CAnimationVariable__QEAAXPEAVCAnimationController__PEAUIUIAnimationStoryboard__H_Z(CAnimationVariable* pThis,void* controller,void* storyboard,int afterKeyframes) {
    // Retail RVA 0x3f20. The last argument selects the keyframe pass; it does
    // not clear the transition list or set its destruction policy.
    if (!controller) return;
    if (!pThis->m_variable && !AnimationSlot<int (MS_ABI*)(void*,void*)>(pThis,1)(pThis,impl__GetUIAnimationManager_CAnimationController__QEAAPEAUIUIAnimationManager__XZ(controller))) return;
    auto pos=pThis->m_lstTransitions.GetHeadPosition();
    while (pos!=CObList::POSITION(nullptr)) {
        CObject* transition=pThis->m_lstTransitions.GetNext(pos);
        if (!IsTransition(transition)) continue;
        auto* bytes=reinterpret_cast<char*>(transition);
        if (!*reinterpret_cast<void**>(bytes+0x18) && !*reinterpret_cast<void**>(bytes+0x20) && !afterKeyframes)
            impl__AddToStoryboard_CBaseTransition__QEAAHPEAUIUIAnimationStoryboard___Z(transition,storyboard);
        else if (!*reinterpret_cast<BOOL*>(bytes+0x30) && afterKeyframes)
            impl__AddToStoryboardAtKeyframes_CBaseTransition__QEAAHPEAUIUIAnimationStoryboard___Z(transition,storyboard);
    }
}
// Symbol: ?SetDefaultValue@CAnimationVariable@@QEAAXN@Z
extern "C" void MS_ABI impl__SetDefaultValue_CAnimationVariable__QEAAXN_Z(CAnimationVariable* pThis,double value) {
    // Retail RVA 0x3df0.
    pThis->m_dblDefaultValue=value;
    if (pThis->m_variable) { auto* old=static_cast<IUnknown*>(pThis->m_variable); pThis->m_variable=nullptr; old->Release(); }
}
// Symbol: ?GetValue@CAnimationVariable@@QEAAJAEAN@Z
extern "C" long MS_ABI impl__GetValue_CAnimationVariable__QEAAJAEAN_Z(CAnimationVariable* pThis,double* value) {
    // Retail RVA 0x3e20.
    if (pThis->m_variable) return static_cast<IUIAnimationVariable*>(pThis->m_variable)->GetValue(value);
    *value=pThis->m_dblDefaultValue; return S_OK;
}
// Symbol: ?GetValue@CAnimationVariable@@QEAAJAEAH@Z
extern "C" long MS_ABI impl__GetValue_CAnimationVariable__QEAAJAEAH_Z(CAnimationVariable* pThis,int* value) {
    // Retail RVA 0x3e50.
    if (pThis->m_variable) return static_cast<IUIAnimationVariable*>(pThis->m_variable)->GetIntegerValue(value);
    *value=static_cast<int>(pThis->m_dblDefaultValue); return S_OK;
}
CAnimationVariable::CAnimationVariable(double value) : m_variable(nullptr),m_dblDefaultValue(value),m_pParentObject(nullptr),m_bAutodestroyTransitions(FALSE) {
    // Retail RVA 0x3c30. The CObList constructor sets block size 10.
    InstallVisualVtable(this,g_retailVft_CAnimationVariable);
}
CAnimationVariable::~CAnimationVariable() {
    // Retail RVA 0x3cc0.
    InstallVisualVtable(this,g_retailVft_CAnimationVariable);
    ClearTransitions(m_bAutodestroyTransitions);
    if (m_variable) static_cast<IUnknown*>(m_variable)->Release();
}
int CAnimationVariable::Create(void* manager) { return impl__Create_CAnimationVariable__UEAAHPEAUIUIAnimationManager___Z(this,manager); }
int CAnimationVariable::CreateTransitions(void* library,void* factory) { return impl__CreateTransitions_CAnimationVariable__QEAAHPEAUIUIAnimationTransitionLibrary__PEAUIUIAnimationTransitionFactory___Z(this,library,factory); }
void CAnimationVariable::AddTransition(void* transition) { impl__AddTransition_CAnimationVariable__QEAAXPEAVCBaseTransition___Z(this,transition); }
void CAnimationVariable::ClearTransitions(int destroy) { impl__ClearTransitions_CAnimationVariable__QEAAXH_Z(this,destroy); }
void CAnimationVariable::EnableValueChangedEvent(void* c,int enable) { impl__EnableValueChangedEvent_CAnimationVariable__QEAAXPEAVCAnimationController__H_Z(this,c,enable); }
void CAnimationVariable::EnableIntegerValueChangedEvent(void* c,int enable) { impl__EnableIntegerValueChangedEvent_CAnimationVariable__QEAAXPEAVCAnimationController__H_Z(this,c,enable); }
void CAnimationVariable::ApplyTransitions(void* c,void* s,int after) { impl__ApplyTransitions_CAnimationVariable__QEAAXPEAVCAnimationController__PEAUIUIAnimationStoryboard__H_Z(this,c,s,after); }
void CAnimationVariable::SetDefaultValue(double v) { impl__SetDefaultValue_CAnimationVariable__QEAAXN_Z(this,v); }
long CAnimationVariable::GetValue(double& v) { return impl__GetValue_CAnimationVariable__QEAAJAEAN_Z(this,&v); }
long CAnimationVariable::GetValue(int& v) { return impl__GetValue_CAnimationVariable__QEAAJAEAH_Z(this,&v); }
