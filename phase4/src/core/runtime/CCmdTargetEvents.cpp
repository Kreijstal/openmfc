// Events and property notifications of controls: lookup in the event sink maps and calls.
#include "detail/CCmdTargetEventsSupport.h"
#include "detail/OleExceptionTranslationSupport.h"
#include <vector>
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
namespace {
enum EventKind { kEvent, kPropertyRequest, kPropertyChanged, kDataSourceNotification };
constexpr UINT kNoId = static_cast<UINT>(-1);

struct HandlerInfo {
    CCmdTarget* pTarget;
    void* pmf;
};

struct EventResult {
    VARIANT value{};
    ~EventResult() { VariantClear(&value); }
};


bool IsRange(const AFX_EVENTSINKMAP_ENTRY& entry) {
    return entry.nCtrlIDLast != kNoId;
}

bool IsForControl(const AFX_EVENTSINKMAP_ENTRY& entry, UINT id) {
    if (IsRange(entry)) return entry.nCtrlIDFirst <= id && id <= entry.nCtrlIDLast;
    // Reflected events have no id at all.
    return entry.nCtrlIDFirst == id || entry.nCtrlIDFirst == kNoId;
}

// The handlers of a range get the id of the control first.
template<class... Arguments>
BOOL CallHandler(CCmdTarget* target, void* function, const AFX_EVENTSINKMAP_ENTRY& entry, UINT id, Arguments... arguments) {
    if (IsRange(entry))
        return reinterpret_cast<BOOL (MS_ABI*)(CCmdTarget*, UINT, Arguments...)>(function)(target, id, arguments...);
    return reinterpret_cast<BOOL (MS_ABI*)(CCmdTarget*, Arguments...)>(function)(target, arguments...);
}

BOOL CallEvent(CCmdTarget* target, const AFX_EVENTSINKMAP_ENTRY& entry, UINT id, AFX_EVENT& event) {
    const DISPPARAMS none{};
    const auto* given = event.m_pDispParams ? static_cast<const DISPPARAMS*>(event.m_pDispParams) : &none;
    DISPPARAMS parameters = *given;
    std::vector<VARIANT> withId;
    if (IsRange(entry)) {
        // Arguments are stored from the last to the first. The copies own nothing.
        if (given->cArgs) withId.assign(given->rgvarg, given->rgvarg + given->cArgs);
        VARIANT first{};
        first.vt = VT_I4;
        first.lVal = static_cast<LONG>(id);
        withId.push_back(first);
        parameters.rgvarg = withId.data();
        parameters.cArgs = static_cast<UINT>(withId.size());
    }
    // Only events run in the module of the target, notifications in the one of the caller.
    openmfc::detail::CmdTargetModuleScope module(target->m_pModuleState);
    EventResult result;
    event.m_hResult = impl__CallMemberFunc_CCmdTarget__IEAAJPEBUAFX_DISPMAP_ENTRY__GPEAUtagVARIANT__PEAUtagDISPPARAMS__PEAI_Z(
        target, &entry.dispEntry, DISPATCH_METHOD, &result.value, &parameters, event.m_puArgError);
    return result.value.boolVal;
}

BOOL Dispatch(CCmdTarget* target, const AFX_EVENTSINKMAP_ENTRY& entry, UINT id, AFX_EVENT& event) {
    void* function = entry.dispEntry.pfn;
    BOOL allowed = TRUE;
    BOOL handled = FALSE;
    switch (event.m_eventKind) {
    case kEvent:
        return CallEvent(target, entry, id, event);
    case kPropertyChanged:
        handled = CallHandler(target, entry.dispEntry.pfnSet, entry, id);
        break;
    case kPropertyRequest:
        handled = CallHandler(target, function, entry, id, &allowed);
        break;
    case kDataSourceNotification:
        handled = CallHandler(target, function, entry, id, event.m_nDSCState, event.m_nDSCReason, &allowed);
        break;
    default:
        return FALSE;
    }
    event.m_hResult = allowed ? S_OK : S_FALSE;
    return handled;
}
}

// Symbol: ?GetEventSinkEntry@CCmdTarget@@IEAAPEBUAFX_EVENTSINKMAP_ENTRY@@IPEAUAFX_EVENT@@@Z
extern "C" const void* MS_ABI impl__GetEventSinkEntry_CCmdTarget__IEAAPEBUAFX_EVENTSINKMAP_ENTRY__IPEAUAFX_EVENT___Z(CCmdTarget* pThis, unsigned int idCtrl, void* pEventV)
{
    if (!pEventV) impl__AfxThrowInvalidArgException__YAXXZ();
    if (!pThis || !pEventV) return nullptr;
    const auto& event = *static_cast<const AFX_EVENT*>(pEventV);
    // The offset of an entry tells events (0) from all notifications (1).
    const size_t notification = event.m_eventKind != kEvent;
    for (const AFX_EVENTSINKMAP* map = pThis->GetEventSinkMap(); map; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr) {
        for (const auto* entry = map->lpEntries; entry->dispEntry.nPropOffset != static_cast<size_t>(-1); ++entry) {
            if (entry->dispEntry.lDispID == event.m_dispid && entry->dispEntry.nPropOffset == notification &&
                IsForControl(*entry, idCtrl))
                return entry;
        }
    }
    return nullptr;
}

// Symbol: ?OnEvent@CCmdTarget@@QEAAHIPEAUAFX_EVENT@@PEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnEvent_CCmdTarget__QEAAHIPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(CCmdTarget* pThis, unsigned int idCtrl, void* pEventV, void* pHandlerInfoV)
{
    if (!pEventV) impl__AfxThrowInvalidArgException__YAXXZ();
    auto& event = *static_cast<AFX_EVENT*>(pEventV);
    const auto* entry = static_cast<const AFX_EVENTSINKMAP_ENTRY*>(
        impl__GetEventSinkEntry_CCmdTarget__IEAAPEBUAFX_EVENTSINKMAP_ENTRY__IPEAUAFX_EVENT___Z(pThis, idCtrl, pEventV));
    if (!entry) return FALSE;
    if (auto* info = static_cast<HandlerInfo*>(pHandlerInfoV)) {
        info->pTarget = pThis;
        if (event.m_eventKind == kDataSourceNotification) return FALSE;
        info->pmf = event.m_eventKind == kPropertyChanged ? entry->dispEntry.pfnSet : entry->dispEntry.pfn;
        return TRUE;
    }
    try {
        return Dispatch(pThis, *entry, idCtrl, event);
    } catch (CException* error) {
        openmfc::detail::FrameworkExceptionCleanup cleanup{error};
        event.m_hResult = DISP_E_EXCEPTION;
        FillOleDispatchExceptionInfo(static_cast<EXCEPINFO*>(event.m_pExcepInfo), error);
    }
    return FALSE;
}
