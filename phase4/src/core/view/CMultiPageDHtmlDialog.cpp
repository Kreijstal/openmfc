// CMultiPageDHtmlDialog — retail mfc140u implementation.
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/OleDialogAbi.h"
#include <array>
#include <cwchar>

extern void* const g_retailVft_DHtmlEventSink[10];
extern "C" void* MS_ABI impl___0CDHtmlDialog__QEAA_XZ(CDHtmlDialog*);
extern "C" void* MS_ABI impl___0CDHtmlDialog__QEAA_IIPEAVCWnd___Z(CDHtmlDialog*, unsigned int, unsigned int, CWnd*);
extern "C" void* MS_ABI impl___0CDHtmlDialog__QEAA_PEB_W0PEAVCWnd___Z(CDHtmlDialog*, const wchar_t*, const wchar_t*, CWnd*);
extern "C" void MS_ABI impl___1CDHtmlDialog__UEAA_XZ(CDHtmlDialog*);
extern "C" void MS_ABI impl__OnNavigateComplete_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z(CDHtmlDialog*, IDispatch*, const wchar_t*);
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMultiPageDHtmlDialog__UEBAPEAUCRuntimeClass__XZ(const void*);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
extern "C" void MS_ABI impl___1CMultiPageDHtmlDialog__UEAA_XZ(void*);
extern "C" const void* MS_ABI impl__GetDHtmlEventMap_CMultiPageDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__XZ(void*);
extern "C" const void* MS_ABI impl__GetEventMapForUrl_CMultiPageDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__PEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl__OnNavigateComplete_CMultiPageDHtmlDialog__MEAAXPEAUIDispatch__PEB_W_Z(void*, IDispatch*, const wchar_t*);

namespace {
// Retail constructors 0x2152b0/0x215350/0x215390: CDHtmlDialog is 0x298,
// followed by the sole additional member. The sink base is at +0x130.
struct MultiPageLayout {
    unsigned char base[0x298];
    const void* currentMap;
};
static_assert(sizeof(CDHtmlDialog) == offsetof(MultiPageLayout, currentMap), "retail base size");
static_assert(sizeof(MultiPageLayout) == 0x2a0, "retail multipage size");
static_assert(offsetof(CDHtmlDialog, m_dhtmlEventSink) == 0x130, "retail sink base");
const void** CurrentMapSlot(void* object) {
    return &static_cast<MultiPageLayout*>(object)->currentMap;
}

// Retail deleting destructor 0x2152f0: destroy, then free for flag 1
// unless flag 4 selects the folded no-op sized-deallocation helper 0x27d0.
void* MS_ABI DeleteMultiPage(void* object, unsigned int flags) {
    impl___1CMultiPageDHtmlDialog__UEAA_XZ(object);
    if ((flags & 1) && !(flags & 4)) impl___3_YAXPEAX_Z(object);
    return object;
}

void InstallMultiPageTables(void* object) {
    // Retail tables 0x326a58 (122 primary slots) and 0x326a00 (10 sink
    // slots). All inherited entries equal CDHtmlDialog's; these four differ.
    static auto primary = [] {
        std::array<void*, 123> table{}; // complete-object locator, then slots
        std::copy_n(g_retailVft_CDHtmlDialog, 122, table.begin());
        table[1] = reinterpret_cast<void*>(&impl__GetRuntimeClass_CMultiPageDHtmlDialog__UEBAPEAUCRuntimeClass__XZ);
        table[2] = reinterpret_cast<void*>(&DeleteMultiPage);
        table[104] = reinterpret_cast<void*>(&impl__OnNavigateComplete_CMultiPageDHtmlDialog__MEAAXPEAUIDispatch__PEB_W_Z);
        table[122] = reinterpret_cast<void*>(&impl__GetEventMapForUrl_CMultiPageDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__PEB_W_Z);
        return table;
    }();
    static auto sink = [] {
        std::array<void*, 10> table{};
        std::copy_n(g_retailVft_DHtmlEventSink, 10, table.begin());
        table[7] = reinterpret_cast<void*>(&impl__GetDHtmlEventMap_CMultiPageDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__XZ);
        return table;
    }();
    openmfc::ole_dialog_abi::Install(object, primary.data());
    static_cast<CDHtmlDialog*>(object)->m_dhtmlEventSink.table = sink.data();
}
} // namespace

// Retail constructors 0x2152b0/0x215350/0x215390 construct the base before
// clearing m_pCurrentMap and installing the two derived vtables.
// Symbol: ??0CMultiPageDHtmlDialog@@QEAA@IIPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CMultiPageDHtmlDialog__QEAA_IIPEAVCWnd___Z(
    void* pThis, unsigned int nIDTemplate, unsigned int nHtmlResID, void* pParentWnd) {
    impl___0CDHtmlDialog__QEAA_IIPEAVCWnd___Z(static_cast<CDHtmlDialog*>(pThis), nIDTemplate, nHtmlResID, static_cast<CWnd*>(pParentWnd));
    *CurrentMapSlot(pThis) = nullptr;
    InstallMultiPageTables(pThis);
    return pThis;
}
// Symbol: ??0CMultiPageDHtmlDialog@@QEAA@PEB_W0PEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CMultiPageDHtmlDialog__QEAA_PEB_W0PEAVCWnd___Z(
    void* pThis, const wchar_t* lpszTemplateName, const wchar_t* szHtmlResID, void* pParentWnd) {
    impl___0CDHtmlDialog__QEAA_PEB_W0PEAVCWnd___Z(static_cast<CDHtmlDialog*>(pThis), lpszTemplateName, szHtmlResID, static_cast<CWnd*>(pParentWnd));
    *CurrentMapSlot(pThis) = nullptr;
    InstallMultiPageTables(pThis);
    return pThis;
}
// Symbol: ??0CMultiPageDHtmlDialog@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMultiPageDHtmlDialog__QEAA_XZ(void* pThis) {
    impl___0CDHtmlDialog__QEAA_XZ(static_cast<CDHtmlDialog*>(pThis));
    *CurrentMapSlot(pThis) = nullptr;
    InstallMultiPageTables(pThis);
    return pThis;
}

// CMultiPageDHtmlDialog::~CMultiPageDHtmlDialog() -- mfc140u 0x2153d0.  Retail:
//     vptr (+0)       = CMultiPageDHtmlDialog::`vftable'           ; 0x180326a58
//     vptr (+0x130)   = CMultiPageDHtmlDialog::`vftable'{for CDHtmlEventSink} ; 0x180326a00
//     jmp CDHtmlDialog::~CDHtmlDialog                             ; 0x2113e0 (tail call)
// Symbol: ??1CMultiPageDHtmlDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMultiPageDHtmlDialog__UEAA_XZ(void* pThis) {
    InstallMultiPageTables(pThis);
    impl___1CDHtmlDialog__UEAA_XZ(static_cast<CDHtmlDialog*>(pThis));
}

// CMultiPageDHtmlDialog::GetDHtmlEventMap() -- mfc140u 0x2153f0, complete body:
//     mov 0x168(%rcx),%rax ; ret
// GetDHtmlEventMap is a CDHtmlEventSink virtual, so under the MSVC ABI it is
// entered with `this` already adjusted to the CDHtmlEventSink subobject: the
// CDHtmlEventSink vftable (mfc140u 0x180326a00) holds 0x2153f0 directly in
// slot 7 (+0x38), with no adjustor thunk.  pThis here is therefore
// (full object + 0x130), and +0x168 from it is m_pCurrentMap (+0x298).
// Callers inside OpenMFC must pass the sink-subobject pointer, not the
// full-object pointer.
// Symbol: ?GetDHtmlEventMap@CMultiPageDHtmlDialog@@MEAAPEBUDHtmlEventMapEntry@@XZ
extern "C" const void* MS_ABI impl__GetDHtmlEventMap_CMultiPageDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__XZ(
    void* pThis) {
    return *CurrentMapSlot(static_cast<unsigned char*>(pThis) - 0x130);
}

// CMultiPageDHtmlDialog::GetEventMapForUrl(LPCTSTR) -- the export (ordinal
// 5337) resolves in mfc140u's export table to RVA 0x71e0, the shared
// ICF-folded `xor %eax,%eax ; ret`; the RVA symbol map keeps one name per RVA
// and files 0x71e0 under another symbol, so the export has no map entry.
// Cross-checked against the vftable:
// GetEventMapForUrl is the only virtual CMultiPageDHtmlDialog introduces
// (afxdhtml.h), CDHtmlDialog's primary vftable (mfc140u 0x180326e88) has 121
// slots (0..120), so it lands in slot 121 (+0x3c8) of
// CMultiPageDHtmlDialog's primary vftable (mfc140u 0x180326a58) -- which holds
// 0x71e0.  OnNavigateComplete (below) calls exactly vtable +0x3c8 with the URL
// and stores the result to m_pCurrentMap, confirming the slot.  The base
// implementation returns NULL; DECLARE_DHTML_URL_EVENT_MAP overrides it.
// This is the complete retail body.
// Symbol: ?GetEventMapForUrl@CMultiPageDHtmlDialog@@MEAAPEBUDHtmlEventMapEntry@@PEB_W@Z
extern "C" const void* MS_ABI impl__GetEventMapForUrl_CMultiPageDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__PEB_W_Z(
    void* pThis, const wchar_t* szUrl) {
    (void)pThis;
    (void)szUrl;
    return nullptr;
}

// CMultiPageDHtmlDialog::OnNavigateComplete(LPDISPATCH, LPCTSTR) -- not in
// the RVA symbol map, but its export (ordinal 10540) resolves in mfc140u's
// export table to 0x215400, which is also slot 103 (+0x338) of the primary vftable
// (mfc140u 0x180326a58), the slot CDHtmlDialog's vftable fills with its own
// OnNavigateComplete (0x211700, between OnBeforeNavigate and
// OnDocumentComplete).  Body at mfc140u 0x215400, transcribed:
//     if (pDisp != m_pBrowserApp /* +0x158 */) return;
//     CString strUrl(szUrl);                                  ; 0xdcb0
//     if (_wcsicmp(strUrl.Left(4), L"res:") == 0) {          ; Left 0x128f0, IAT 0x1802c7788, literal 0x34c768
//         LPCWSTR p = wcsrchr(strUrl, L'/');                 ; IAT 0x1802c73e8 (inline ReverseFind)
//         if (p && (p - strUrl) >= 0) {
//             int n = p - strUrl;
//             strUrl = strUrl.Mid(n + 1, strUrl.GetLength() - (n + 1));   ; Mid 0x12a80, assign 0xde30
//         }
//     }
//     m_pCurrentMap /* +0x298 */ = this->GetEventMapForUrl(strUrl);  ; virtual, vtable +0x3c8 (slot 121)
//     CDHtmlDialog::OnNavigateComplete(pDisp, szUrl);         ; 0x211700, direct call, ORIGINAL szUrl
// Symbol: ?OnNavigateComplete@CMultiPageDHtmlDialog@@MEAAXPEAUIDispatch@@PEB_W@Z
extern "C" void MS_ABI impl__OnNavigateComplete_CMultiPageDHtmlDialog__MEAAXPEAUIDispatch__PEB_W_Z(
    void* pThis, IDispatch* pDisp, const wchar_t* szUrl) {
    auto* dialog = static_cast<CDHtmlDialog*>(pThis);
    if (pDisp != dialog->m_pBrowserApp) return;
    CString url(szUrl);
    if (_wcsicmp(url.Left(4).GetString(), L"res:") == 0) {
        const wchar_t* slash = wcsrchr(url.GetString(), L'/');
        if (slash) {
            int index = static_cast<int>(slash - url.GetString());
            if (index >= 0) url = url.Mid(index + 1, url.GetLength() - index - 1);
        }
    }
    *CurrentMapSlot(pThis) = openmfc::ole_dialog_abi::Call<121, const void*>(pThis, url.GetString());
    impl__OnNavigateComplete_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z(dialog, pDisp, szUrl);
}
