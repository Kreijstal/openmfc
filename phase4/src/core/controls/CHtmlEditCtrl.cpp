// Browser-backed HTML editor control.
#define OPENMFC_APPCORE_IMPL
#include "detail/ViewrichSupport.h"
#include "detail/OleStorage.h"
#include "detail/SdkVirtual.h"

extern "C" const void* MS_ABI impl__GetThisEventSinkMap_CCmdTarget__KAPEBUAFX_EVENTSINKMAP__XZ(); // core/runtime/CCmdTarget.cpp
extern "C" void      MS_ABI impl__AfxThrowMemoryException__YAXXZ();                            // detail/MfcExceptionsSupport.cpp

// Sibling defined below and called before its definition.
extern "C" int MS_ABI impl__GetDHtmlDocument_CHtmlEditCtrl__QEBAHPEAPEAUIHTMLDocument2___Z(
    const CWnd* pThis, IHTMLDocument2** ppDocument);

namespace {
enum EvDispFlags_ { evDispCustom_ = 0 };
struct EvDispMapEntry_ {
    const wchar_t*  lpszName;     // +0x00
    long            lDispID;      // +0x08
    const char*     lpszParams;   // +0x10
    unsigned short  vt;           // +0x18
    const void*     pfn;          // +0x20
    const void*     pfnSet;       // +0x28
    size_t          nPropOffset;  // +0x30
    EvDispFlags_    flags;        // +0x38
};
struct EvSinkMapEntry_ {
    EvDispMapEntry_ dispEntry;    // +0x00
    unsigned int    nCtrlIDFirst; // +0x40
    unsigned int    nCtrlIDLast;  // +0x44
};
struct EvSinkMap_ {
    const void* (MS_ABI* pfnGetBaseMap)();
    const EvSinkMapEntry_* lpEntries;
    unsigned int* lpEntryCount;
};
static_assert(sizeof(EvDispMapEntry_) == 0x40, "AFX_DISPMAP_ENTRY is 0x40 bytes");
static_assert(offsetof(EvDispMapEntry_, vt) == 0x18, "AFX_DISPMAP_ENTRY::vt at +0x18");
static_assert(offsetof(EvDispMapEntry_, pfn) == 0x20, "AFX_DISPMAP_ENTRY::pfn at +0x20");
static_assert(offsetof(EvDispMapEntry_, nPropOffset) == 0x30, "AFX_DISPMAP_ENTRY::nPropOffset at +0x30");
static_assert(sizeof(EvSinkMapEntry_) == 0x48, "AFX_EVENTSINKMAP_ENTRY stride is 0x48");
static_assert(offsetof(EvSinkMapEntry_, nCtrlIDFirst) == 0x40, "nCtrlIDFirst at +0x40");
static_assert(sizeof(EvSinkMap_) == 0x18, "AFX_EVENTSINKMAP is three pointers");

// CHtmlEditCtrl::_OnNavigateComplete2(LPDISPATCH, VARIANT*) -- protected, not
// exported; retail body at RVA 0x27d800 (mfc140u), reached only through the
// event-sink entry below.  It is the inlined CHtmlEditCtrlBase::SetDesignMode(TRUE);
// neither argument is read:
//     CComPtr<IHTMLDocument2> spDoc;  GetDHtmlDocument(&spDoc);   // direct call 0x27d8b0, result ignored
//     if (spDoc) {
//         CComBSTR bstr(L"On");          // 0x18034f068; SysAllocString (OLEAUT32 #2, IAT 0x1802c69c8)
//                                        // NULL -> AtlThrow(E_OUTOFMEMORY) (0x333c) -> AfxThrowMemoryException (0x2276c0)
//         spDoc->put_designMode(bstr);   // IHTMLDocument2 vslot 0x98/8 = 19
//     }                                  // SysFreeString (OLEAUT32 #6, IAT 0x1802c69d8), then Release
// Minor difference: the document is released before the out-of-memory throw
// (retail releases it during unwinding).
void MS_ABI OnNavigateComplete2_(void* pThis, IDispatch* pDisp, VARIANT* pURL) {
    (void)pDisp;
    (void)pURL;
    IHTMLDocument2* pDoc = nullptr;
    impl__GetDHtmlDocument_CHtmlEditCtrl__QEBAHPEAPEAUIHTMLDocument2___Z(static_cast<CWnd*>(pThis), &pDoc);
    if (pDoc == nullptr)
        return;
    BSTR bstr = ::SysAllocString(L"On");
    if (bstr == nullptr) {
        pDoc->Release();
        impl__AfxThrowMemoryException__YAXXZ();
        return;
    }
    pDoc->put_designMode(bstr);
    ::SysFreeString(bstr);
    pDoc->Release();
}

// Retail event-sink map, 0x180333ae0 (mfc140u) = { 0x1801de860, 0x180333b00, 0x1803b29d8 }:
//   pfnGetBaseMap 0x1801de860 = CCmdTarget::GetThisEventSinkMap (ordinal 7191,
//                 ICF-folded with CCmdTarget::GetEventSinkMap) -- CWnd declares
//                 no event-sink map of its own, so BEGIN_EVENTSINK_MAP(CHtmlEditCtrl, CWnd)
//                 resolves to CCmdTarget's.
//   entries at 0x180333b00, two 0x48-byte records:
//     [0] lpszName 0x18033d19c (L""), lDispID 252 (DISPID_NAVIGATECOMPLETE2),
//         lpszParams 0x18034c69c = "\x09\x4c" (VTS_DISPATCH VTS_PVARIANT),
//         vt VT_BOOL, pfn 0x18027d800 (_OnNavigateComplete2), pfnSet NULL,
//         nPropOffset 0, afxDispCustom, nCtrlIDFirst = nCtrlIDLast = 0xffffffff
//         -- the shape ON_EVENT_REFLECT(CHtmlEditCtrl, 252, _OnNavigateComplete2,
//         VTS_DISPATCH VTS_PVARIANT) (afxdisp.h:787)
//     [1] terminator: lpszName NULL, lDispID -1, vt VT_VOID (0x18),
//         nPropOffset (size_t)-1, nCtrlIDFirst 0xffffffff, nCtrlIDLast 0
//   entry count at 0x1803b29d8 (.data) holds 0xffffffff.
// OpenMFC's handler address stands in for retail's 0x18027d800.
const wchar_t kEvName_[] = L"";
const EvSinkMapEntry_ g_evsinkEntries_CHtmlEditCtrl[] = {
    { { kEvName_, 252 /*DISPID_NAVIGATECOMPLETE2*/, "\x09\x4c", VT_BOOL,
        reinterpret_cast<const void*>(&OnNavigateComplete2_), nullptr, 0, evDispCustom_ }, 0xffffffffu, 0xffffffffu },
    { { nullptr, -1 /*DISPID_UNKNOWN*/, nullptr, VT_VOID, nullptr, nullptr, (size_t)-1, evDispCustom_ }, 0xffffffffu, 0u },
};
unsigned int g_evsinkEntryCount_CHtmlEditCtrl = 0xffffffffu;
const EvSinkMap_ g_eventSinkMap_CHtmlEditCtrl = {
    &impl__GetThisEventSinkMap_CCmdTarget__KAPEBUAFX_EVENTSINKMAP__XZ,
    g_evsinkEntries_CHtmlEditCtrl,
    &g_evsinkEntryCount_CHtmlEditCtrl
};

} // namespace

class CHtmlEditCtrl : public CWnd {
public:
    const AFX_EVENTSINKMAP* GetEventSinkMap() const override {
        return reinterpret_cast<const AFX_EVENTSINKMAP*>(&g_eventSinkMap_CHtmlEditCtrl);
    }

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL Create(LPCTSTR, DWORD, const RECT &, CWnd *, int, CCreateContext *);
    virtual LPCWSTR GetStartDocument() { return L"about:blank"; }
};
static_assert(sizeof(CHtmlEditCtrl) == sizeof(CWnd));

// Symbol: ??0CHtmlEditCtrl@@QEAA@XZ
extern "C" void* MS_ABI impl___0CHtmlEditCtrl__QEAA_XZ(void* pThis) {
    return ::new (pThis) CHtmlEditCtrl();
}

// Symbol: ??1CHtmlEditCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CHtmlEditCtrl__UEAA_XZ(void* pThis) {
    static_cast<CHtmlEditCtrl*>(pThis)->CHtmlEditCtrl::~CHtmlEditCtrl();
}

// Symbol: ?Create@CHtmlEditCtrl@@UEAAHPEB_WKAEBUtagRECT@@PEAVCWnd@@HPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CHtmlEditCtrl__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__HPEAUCCreateContext___Z(
    CHtmlEditCtrl* control, LPCWSTR title, DWORD, const RECT& bounds, CWnd* parent, int id, CCreateContext*) {
    using openmfc::detail::sdk::Callback;
    if (!control) return FALSE;
    if (control->CreateControl(CLSID_WebBrowser, title, WS_CHILD | WS_VISIBLE, bounds, parent, id)) {
        auto browser = openmfc::detail::storage::Query<IWebBrowser2>(control->GetControlUnknown());
        if (browser) {
            auto start = Callback(control, 0x2e0,
                +[](CHtmlEditCtrl* self) { return self->GetStartDocument(); });
            LPCWSTR document = start(control);
            if (!document) return TRUE;
            BSTR url = ::SysAllocString(document);
            if (!url) AfxThrowMemoryException();
            VARIANT empty{};
            HRESULT hr = browser->Navigate(url, &empty, &empty, &empty, &empty);
            ::SysFreeString(url);
            if (hr == S_OK) return TRUE;
        }
    }
    Callback(control, 0xd0, +[](CHtmlEditCtrl* self) { return self->DestroyWindow(); })(control);
    return FALSE;
}

// Symbol: ?GetDHtmlDocument@CHtmlEditCtrl@@QEBAHPEAPEAUIHTMLDocument2@@@Z
extern "C" int MS_ABI impl__GetDHtmlDocument_CHtmlEditCtrl__QEBAHPEAPEAUIHTMLDocument2___Z(
    const CWnd* control, IHTMLDocument2** result) {
    if (!control || !result) return FALSE;
    *result = nullptr;
    auto browser = openmfc::detail::storage::Query<IWebBrowser2>(const_cast<CWnd*>(control)->GetControlUnknown());
    if (!browser) return FALSE;
    IDispatch* dispatch = nullptr;
    auto hr = browser->get_Document(&dispatch);
    openmfc::detail::storage::Owner<IDispatch> document(dispatch);
    return SUCCEEDED(hr) && document && document->QueryInterface(IID_PPV_ARGS(result)) == S_OK;
}

// Retail GetEventSinkMap (entry RVA 0x27d7f0, mfc140u): `lea 0x180333ae0,%rax ; ret`.
// Symbol: ?GetEventSinkMap@CHtmlEditCtrl@@MEBAPEBUAFX_EVENTSINKMAP@@XZ
extern "C" const void* MS_ABI impl__GetEventSinkMap_CHtmlEditCtrl__MEBAPEBUAFX_EVENTSINKMAP__XZ(const void* pThis) {
    (void)pThis;
    return &g_eventSinkMap_CHtmlEditCtrl;
}

// Symbol: ?GetStartDocument@CHtmlEditCtrl@@UEAAPEB_WXZ
extern "C" const wchar_t* MS_ABI impl__GetStartDocument_CHtmlEditCtrl__UEAAPEB_WXZ(void* pThis) {
    return static_cast<CHtmlEditCtrl*>(pThis)->CHtmlEditCtrl::GetStartDocument();
}

// Retail GetThisEventSinkMap: export ordinal 7193 resolves to the same RVA
// 0x27d7f0 (mfc140u) as GetEventSinkMap (identical-code folding).
// Symbol: ?GetThisEventSinkMap@CHtmlEditCtrl@@KAPEBUAFX_EVENTSINKMAP@@XZ
extern "C" const void* MS_ABI impl__GetThisEventSinkMap_CHtmlEditCtrl__KAPEBUAFX_EVENTSINKMAP__XZ() {
    return &g_eventSinkMap_CHtmlEditCtrl;
}
