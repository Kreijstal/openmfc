// CCmdTarget: command routing, wait cursors, aggregation and the arguments of automation calls.

#define OPENMFC_APPCORE_IMPL
#include "detail/CommandMessageDispatch.h"

#include "openmfc/afxole.h"
#include "detail/CCmdTargetDispatchSupport.h"
#include "detail/VirtualCall.h"

#include <cstddef>
#include <cstring>
#include <new>

struct AFX_EVENT;
class CTypeLibCache;

// Declared here because detail/MfcExceptionsSupport.h refers to more classes than this file can link.
extern "C" void MS_ABI impl__AfxThrowOleDispatchException__YAXGII_Z(WORD, UINT, UINT);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxLockGlobals__YAXH_Z(int);
extern "C" void MS_ABI impl__AfxUnlockGlobals__YAXH_Z(int);
extern "C" void MS_ABI impl__Lock_CTypeLibCache__QEAAXXZ(void*);
extern "C" int MS_ABI impl__OnEvent_COccManager__UEAAHPEAVCCmdTarget__IPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
    void*, CCmdTarget*, unsigned int, void*, void*);
extern "C" void* g4_g_pOccManager;

namespace {
// Codes of OnCmdMsg that are not notification codes (afxmsg_.h).
constexpr int kUpdateCommandUi = -1;
constexpr int kEvent = -2;
constexpr int kOleCommand = -3;

// Texts and codes of errors (afxres.h).
constexpr WORD kSetNotSupported = 0xf18d;
constexpr WORD kGetNotSupported = 0xf18c;

constexpr int kTypeLibCacheLock = 13; // CRIT_TYPELIBCACHE

// COleCmdUI (afxdocob.h) up to the group of the command.
struct OleCommand : CCmdUI {
    DWORD m_nCmdTextFlag;
    void* m_rgCmds;
    const GUID* m_pguidCmdGroup;
};
static_assert(offsetof(CCmdUI, m_nID) == 8 && sizeof(CCmdUI) == 0x40, "layout of CCmdUI");
static_assert(sizeof(OleCommand) == 0x58, "layout of COleCmdUI");
}

// Symbol: ?GetThisClass@CCmdTarget@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CCmdTarget__SAPEAUCRuntimeClass__XZ() {
    return &CCmdTarget::classCCmdTarget;
}
extern "C" void MS_ABI impl__DoWaitCursor_CWinApp__UEAAXH_Z(CWinApp*, int);
namespace {
void WaitCursor(int code) {
    if (auto* app = AfxGetApp()) openmfc::detail::Virtual<48>(impl__DoWaitCursor_CWinApp__UEAAXH_Z)(app, code);
}
}
// Symbol: ?BeginWaitCursor@CCmdTarget@@QEAAXXZ
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget*) { WaitCursor(1); }
// Symbol: ?EndWaitCursor@CCmdTarget@@QEAAXXZ
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget*) { WaitCursor(-1); }
// Symbol: ?RestoreWaitCursor@CCmdTarget@@QEAAXXZ
extern "C" void MS_ABI impl__RestoreWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget*) { WaitCursor(0); }
extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(CCmdTarget*,UINT,int,void*,void*);
int CCmdTarget::OnCmdMsg(unsigned int nID,int nCode,void* pExtra,AFX_CMDHANDLERINFO* pHandlerInfo) {
    return impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(this,nID,nCode,pExtra,pHandlerInfo);
}
int PASCAL CCmdTarget::DispatchCmdMsg(CCmdTarget* pTarget, unsigned int nID, int nCode,
                                      AFX_PMSG pfn, void* pExtra, unsigned int nSig, void* pHandlerInfo)
{
    (void)nCode;
    void* function=nullptr;std::memcpy(&function,&pfn,sizeof(function));
    return openmfc::detail::DispatchCommandMessage(pTarget,nID,function,pExtra,nSig,static_cast<AFX_CMDHANDLERINFO*>(pHandlerInfo));
}

namespace {
struct Maps : CCmdTarget {
    static const AFX_OLECMDMAP* Commands(const CCmdTarget* target) { return (target->*&Maps::GetCommandMap)(); }
    static const AFX_MSGMAP* Messages(const CCmdTarget* target) { return (target->*&Maps::GetMessageMap)(); }
};

// Replaces the number of a document command by the command id of the program.
BOOL MapOleCommand(CCmdTarget* target, UINT number, void* extra) {
    auto* command = static_cast<OleCommand*>(extra);
    if (!command) impl__AfxThrowInvalidArgException__YAXXZ();
    const GUID* group = command->m_pguidCmdGroup;
    for (const AFX_OLECMDMAP* map = Maps::Commands(target); map; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr) {
        for (const AFX_OLECMDMAP_ENTRY* entry = map->lpEntries; entry->cmdID || entry->nID; ++entry) {
            const bool sameGroup = entry->pguid && group ? *entry->pguid == *group : entry->pguid == group;
            if (entry->cmdID != number || !sameGroup) continue;
            command->m_nID = entry->nID;
            return TRUE;
        }
    }
    return FALSE;
}
} // namespace

// Symbol: ?OnCmdMsg@CCmdTarget@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(CCmdTarget* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo)
{
    if (nCode == kEvent) {
        void* manager = g4_g_pOccManager;
        if (!manager) impl__AfxThrowInvalidArgException__YAXXZ();
        return openmfc::detail::Virtual<1>(impl__OnEvent_COccManager__UEAAHPEAVCCmdTarget__IPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z)(
            manager, pThis, nID, pExtra, pHandlerInfo);
    }
    if (nCode == kOleCommand) return MapOleCommand(pThis, nID, pExtra);

    // The upper half names the message. Without one it is a command.
    UINT message = WM_COMMAND;
    UINT code = static_cast<UINT>(nCode);
    if (nCode != kUpdateCommandUi) {
        if (HIWORD(nCode)) message = HIWORD(nCode);
        code = LOWORD(nCode);
    }
    for (const AFX_MSGMAP* map = Maps::Messages(pThis); map; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr) {
        for (const AFX_MSGMAP_ENTRY* entry = map->lpEntries; entry->nSig != AfxSig_end; ++entry) {
            if (entry->nMessage != message || entry->nCode != code || nID < entry->nID || nID > entry->nLastID) continue;
            void* function = nullptr;
            std::memcpy(&function, &entry->pfn, sizeof(function));
            return openmfc::detail::DispatchCommandMessage(pThis, nID, function, pExtra, entry->nSig,
                                                           static_cast<AFX_CMDHANDLERINFO*>(pHandlerInfo));
        }
    }
    return FALSE;
}

namespace {
// The IUnknown that an aggregating object holds. It counts and answers for the
// target itself, never for the outer object. It lives in CCmdTarget::m_xInnerUnknown.
class InnerUnknown : public IUnknown {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override {
        if (!object) return E_POINTER;
        if (iid == IID_IUnknown) {
            AddRef();
            *object = this;
            return S_OK;
        }
        return static_cast<HRESULT>(impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Target(), &iid, object));
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(::InterlockedIncrement(&Target()->m_dwRef));
    }
    ULONG STDMETHODCALLTYPE Release() override {
        return impl__InternalRelease_CCmdTarget__QEAAKXZ(Target());
    }

private:
    CCmdTarget* Target() {
        return reinterpret_cast<CCmdTarget*>(reinterpret_cast<char*>(this) - offsetof(CCmdTarget, m_xInnerUnknown));
    }
};
static_assert(sizeof(InnerUnknown) == sizeof(CCmdTarget::m_xInnerUnknown), "fits into the place-holder");
} // namespace

// Symbol: ?EnableAggregation@CCmdTarget@@QEAAXXZ
extern "C" void MS_ABI impl__EnableAggregation_CCmdTarget__QEAAXXZ(CCmdTarget* pThis)
{
    if (!pThis->m_xInnerUnknown) ::new (static_cast<void*>(&pThis->m_xInnerUnknown)) InnerUnknown;
}

// Symbol: ?EnableTypeLib@CCmdTarget@@QEAAXXZ
extern "C" void MS_ABI impl__EnableTypeLib_CCmdTarget__QEAAXXZ(CCmdTarget* pThis)
{
    impl__AfxLockGlobals__YAXH_Z(kTypeLibCacheLock);
    if (CTypeLibCache* cache = pThis->GetTypeLibCache()) impl__Lock_CTypeLibCache__QEAAXXZ(cache);
    impl__AfxUnlockGlobals__YAXH_Z(kTypeLibCacheLock);
}

// Symbol: ?GetControllingUnknown@CCmdTarget@@QEAAPEAUIUnknown@@XZ
extern "C" IUnknown* MS_ABI impl__GetControllingUnknown_CCmdTarget__QEAAPEAUIUnknown__XZ(CCmdTarget* pThis)
{
    if (pThis->m_pOuterUnknown) return pThis->m_pOuterUnknown;
    return impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &IID_IUnknown);
}

// Symbol: ?GetNotSupported@CCmdTarget@@QEAAXXZ
extern "C" void MS_ABI impl__GetNotSupported_CCmdTarget__QEAAXXZ(CCmdTarget* pThis)
{
    impl__AfxThrowOleDispatchException__YAXGII_Z(kGetNotSupported, kGetNotSupported, static_cast<UINT>(-1));
}

namespace {
// Every argument takes one cell of the stack: first the object, then the place
// for a result that no register can hold, then the parameters.
constexpr UINT kCell = 8;

// Marks in a parameter list (afxdisp.h).
constexpr BYTE kByReference = 0x40;
constexpr BYTE kNamedArguments = 0xff;

bool HasHiddenResult(VARTYPE result) {
    return result == VT_CY || result == VT_VARIANT;
}

template<class T>
void Put(BYTE* cell, T value) {
    std::memcpy(cell, &value, sizeof(value));
}

// Small integers fill the cell according to their sign. Parameters of types that
// have no VTS_ macro get no cell.
bool PutValue(BYTE* cell, const VARIANT& value, VARTYPE type) {
    switch (type) {
    case VT_I1: Put(cell, static_cast<LONGLONG>(static_cast<signed char>(value.cVal))); break;
    case VT_UI1: Put(cell, static_cast<ULONGLONG>(value.bVal)); break;
    case VT_I2: Put(cell, static_cast<LONGLONG>(value.iVal)); break;
    case VT_UI2: Put(cell, static_cast<ULONGLONG>(value.uiVal)); break;
    case VT_I4: case VT_ERROR: Put(cell, static_cast<LONGLONG>(value.lVal)); break;
    case VT_UI4: Put(cell, static_cast<ULONGLONG>(value.ulVal)); break;
    case VT_BOOL: Put(cell, static_cast<LONGLONG>(value.boolVal != VARIANT_FALSE)); break;
    case VT_R4: Put(cell, value.fltVal); break;
    case VT_R8: case VT_CY: case VT_DATE: case VT_BSTR: case VT_DISPATCH: case VT_UNKNOWN: case VT_I8: case VT_UI8:
        Put(cell, value.llVal);
        break;
    default: return false;
    }
    return true;
}
}

// Symbol: ?GetStackSize@CCmdTarget@@KAIPEBEG@Z
extern "C" unsigned int MS_ABI impl__GetStackSize_CCmdTarget__KAIPEBEG_Z(const unsigned char* pbParams, unsigned short vtResult)
{
    UINT cells = HasHiddenResult(vtResult) ? 2 : 1;
    if (pbParams)
        for (; *pbParams; ++pbParams) cells += *pbParams != kNamedArguments;
    return cells * kCell;
}

// Symbol: ?PushStackArgs@CCmdTarget@@IEAAJPEAEPEBEPEAXGPEAUtagDISPPARAMS@@PEAIPEAUtagVARIANT@@PEAVCVariantBoolConverter@@@Z
extern "C" long MS_ABI impl__PushStackArgs_CCmdTarget__IEAAJPEAEPEBEPEAXGPEAUtagDISPPARAMS__PEAIPEAUtagVARIANT__PEAVCVariantBoolConverter___Z(CCmdTarget* pThis, unsigned char* pStack, const unsigned char* pbParams, void* pResult, unsigned short vtResult, DISPPARAMS* pDispParams, unsigned int* puArgErr, VARIANT* rgTempVars, void* pTempStackArgs)
{
    static VARIANT omitted = [] {
        VARIANT value{};
        value.vt = VT_ERROR;
        value.scode = DISP_E_PARAMNOTFOUND;
        return value;
    }();

    Put(pStack, pThis);
    pStack += kCell;
    if (HasHiddenResult(vtResult)) {
        Put(pStack, pResult);
        pStack += kCell;
    }

    // Arguments are stored from the last to the first, and named ones before all others.
    int index = static_cast<int>(pDispParams->cArgs);
    const int named = static_cast<int>(pDispParams->cNamedArgs);
    int last = named;
    bool positional = true;
    bool complete = true;
    for (; pbParams && *pbParams; ++pbParams) {
        --index;
        if (*pbParams == kNamedArguments) {
            if (index >= last) {
                complete = false;
                break;
            }
            index = named;
            last = 0;
            positional = false;
            continue;
        }

        VARTYPE type = *pbParams;
        if (index < last) {
            // Only a VARIANT can tell the program that it was not given.
            if (!positional || type != VT_VARIANT) {
                complete = false;
                break;
            }
            Put(pStack, &omitted);
        } else {
            VARIANT* argument = &pDispParams->rgvarg[index];
            if (type & kByReference) {
                type = static_cast<VARTYPE>((type & ~kByReference) | VT_BYREF);
                if (argument->vt != type) {
                    *puArgErr = static_cast<UINT>(index);
                    return DISP_E_TYPEMISMATCH;
                }
                Put(pStack, argument->byref);
            } else if (type == VT_VARIANT) {
                Put(pStack, argument);
            } else {
                if (argument->vt != type) {
                    VARIANT* converted = &rgTempVars[index];
                    const HRESULT result = ::VariantChangeType(converted, argument, 0, type);
                    if (FAILED(result)) {
                        *puArgErr = static_cast<UINT>(index);
                        return result;
                    }
                    argument = converted;
                }
                if (!PutValue(pStack, *argument, type)) continue;
            }
        }
        pStack += kCell;
    }

    if (index > 0) {
        *puArgErr = static_cast<UINT>(index);
        return DISP_E_BADPARAMCOUNT;
    }
    if (!complete) {
        *puArgErr = pDispParams->cArgs;
        return DISP_E_PARAMNOTOPTIONAL;
    }
    return S_OK;
}

// Symbol: ?SetNotSupported@CCmdTarget@@QEAAXXZ
extern "C" void MS_ABI impl__SetNotSupported_CCmdTarget__QEAAXXZ(CCmdTarget* pThis)
{
    impl__AfxThrowOleDispatchException__YAXGII_Z(kSetNotSupported, kSetNotSupported, static_cast<UINT>(-1));
}

