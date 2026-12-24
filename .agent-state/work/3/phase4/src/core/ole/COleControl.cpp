// COleControl: the base class of ActiveX controls (afxctl.h).
//
// The exported functions follow the documentation of the class. The embedded
// interface parts at the end of the file forward to the exported functions of
// the same name.

#define OPENMFC_APPCORE_IMPL

#include "detail/ClassTables.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/COleControlSupport.h"
#include "detail/Ole6ImplSupport.h"
#include "detail/OlecoreSupport.h"
#include "detail/ViewMessageMap.h"
#include "detail/VirtualCall.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxole.h"
#include "openmfc/afxstat_.h"
#include "PropExchange.h"
#include <olectl.h>
#include <algorithm>
#include <new>
#include <utility>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// The event map as declared in afxctl.h.
struct AFX_EVENTMAP_ENTRY {
    int flags;
    DISPID dispid;
    LPCWSTR pszName;
    LPCSTR lpszParams;
};
struct AFX_EVENTMAP {
    const AFX_EVENTMAP* (AFXAPI* pfnGetBaseMap)();
    const AFX_EVENTMAP_ENTRY* lpEntries;
    DWORD* lpStockEventMask;
};

// ---- exported functions of other files ----
extern "C" {
void* MS_ABI impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(void*, AFX_MODULE_STATE*);
void MS_ABI impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(void*);
int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(unsigned int, wchar_t*, unsigned int);
int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long);
void MS_ABI impl__AfxCancelModes__YAXPEAUHWND_____Z(HWND);
void MS_ABI impl__AfxLockTempMaps__YAXXZ();
int MS_ABI impl__AfxUnlockTempMaps__YAHH_Z(int);
HMENU MS_ABI impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(HMENU, HMENU, LONG*, int, BOOL);
void MS_ABI impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(HMENU, HMENU, HMENU);
long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException*);
COleDispatchException* MS_ABI impl___0COleDispatchException__QEAA_PEB_WIG_Z(COleDispatchException*, const wchar_t*, UINT, WORD);

IUnknown* MS_ABI impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(CCmdTarget*, const void*);
IUnknown* MS_ABI impl__GetControllingUnknown_CCmdTarget__QEAAPEAUIUnknown__XZ(CCmdTarget*);
unsigned long MS_ABI impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(CCmdTarget*, const void*, void**);
unsigned long MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget*);
unsigned long MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget*);
unsigned long MS_ABI impl__ExternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget*);
unsigned long MS_ABI impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(CCmdTarget*, const void*, void**);
void MS_ABI impl__EnableAutomation_CCmdTarget__QEAAXXZ(CCmdTarget*);
void MS_ABI impl__EnableConnections_CCmdTarget__QEAAXXZ(CCmdTarget*);
void MS_ABI impl__EnableAggregation_CCmdTarget__QEAAXXZ(CCmdTarget*);
void MS_ABI impl__EnableTypeLib_CCmdTarget__QEAAXXZ(CCmdTarget*);
long MS_ABI impl__GetTypeInfoOfGuid_CCmdTarget__QEAAJKAEBU_GUID__PEAPEAUITypeInfo___Z(CCmdTarget*, unsigned long, const void*, void**);
const void* MS_ABI impl__GetThisConnectionMap_CCmdTarget__KAPEBUAFX_CONNECTIONMAP__XZ();

BOOL MS_ABI impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z(CWnd*, DWORD, const wchar_t*, const wchar_t*, DWORD, int, int, int, int, HWND, HMENU, void*);
BOOL AFXAPI impl__DestroyWindow_CWnd__UEAAHXZ(CWnd*);
LRESULT MS_ABI impl__WindowProc_CWnd__MEAA_JI_K_J_Z(CWnd*, UINT, WPARAM, LPARAM);
int MS_ABI impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z(CWnd*, UINT, WPARAM, LPARAM, LRESULT*);
__int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd*);
CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
CMenu* MS_ABI impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(HMENU);
int MS_ABI impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(CCmdUI*, CCmdTarget*, int);
CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
int MS_ABI impl__Attach_CDC__QEAAHPEAUHDC_____Z(CDC*, HDC);
HDC MS_ABI impl__Detach_CDC__QEAAPEAUHDC____XZ(CDC*);
CRuntimeClass* MS_ABI impl__GetThisClass_CWindowlessDC__SAPEAUCRuntimeClass__XZ();
int MS_ABI impl__Create_CReflectorWnd__QEAAHAEBVCRect__PEAUHWND_____Z(void*, const CRect&, HWND);
void MS_ABI impl__SetControl_CReflectorWnd__QEAAXPEAVCOleControl___Z(void*, void*);

void* MS_ABI impl___0CRectTracker__QEAA_PEBUtagRECT__I_Z(void*, const RECT*, unsigned int);
void MS_ABI impl___1CRectTracker__UEAA_XZ(void*);
int MS_ABI impl__HitTest_CRectTracker__QEBAHVCPoint___Z(const void*, unsigned long long);
void MS_ABI impl__Draw_CRectTracker__QEBAXPEAVCDC___Z(const void*, void*);
int MS_ABI impl__SetCursor_CRectTracker__QEBAHPEAVCWnd__I_Z(const void*, void*, unsigned int);
int MS_ABI impl__Track_CRectTracker__QEAAHPEAVCWnd__VCPoint__H0_Z(void*, void*, unsigned long long, int, void*);

void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd*, void*);
void MS_ABI impl__ScrollWindow_CWnd__QEAAXHHPEBUtagRECT__0_Z(CWnd*, int, int, const RECT*, const RECT*);
int MS_ABI impl__Open_CDataPathProperty__UEAAHPEB_WPEAVCFileException___Z(void*, const wchar_t*, CFileException*);
void* MS_ABI impl___0CConnectionPoint__QEAA_XZ(void*);
void MS_ABI impl___1CConnectionPoint__UEAA_XZ(void*);
IConnectionPointContainer* MS_ABI impl__GetContainer_CConnectionPoint__UEAAPEAUIConnectionPointContainer__XZ(void*);
int MS_ABI impl__GetMaxConnections_CConnectionPoint__UEAAHXZ(void*);
void MS_ABI impl__OnAdvise_CConnectionPoint__UEAAXH_Z(void*, int);
long MS_ABI impl__QuerySinkInterface_CConnectionPoint__UEAAJPEAUIUnknown__PEAPEAX_Z(void*, IUnknown*, void**);
void* MS_ABI impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(const void*);
void* MS_ABI impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(const void*, void**);

void* MS_ABI impl___0CFontHolder__QEAA_PEAUIPropertyNotifySink___Z(void*, void*);
void MS_ABI impl___1CFontHolder__QEAA_XZ(void*);
void MS_ABI impl__ReleaseFont_CFontHolder__QEAAXXZ(void*);
void MS_ABI impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(void*, const void*, void*);
void* MS_ABI impl__GetFontDispatch_CFontHolder__QEAAPEAUIFontDisp__XZ(void*);
void MS_ABI impl__QueryTextMetrics_CFontHolder__QEAAXPEAUtagTEXTMETRICW___Z(void*, TEXTMETRICW*);
CFont* MS_ABI impl__Select_CFontHolder__QEAAPEAVCFont__PEAVCDC__JJ_Z(void*, CDC*, long, long);
int MS_ABI impl__GetDisplayString_CFontHolder__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void*, CString*);

int MS_ABI impl__PX_Long__YAHPEAVCPropExchange__PEB_WAEAJ_Z(void*, const wchar_t*, long*);
int MS_ABI impl__PX_ULong__YAHPEAVCPropExchange__PEB_WAEAK_Z(void*, const wchar_t*, unsigned long*);
int MS_ABI impl__PX_Color__YAHPEAVCPropExchange__PEB_WAEAKK_Z(void*, const wchar_t*, unsigned long*, unsigned long);
int MS_ABI impl__PX_Short__YAHPEAVCPropExchange__PEB_WAEAFF_Z(void*, const wchar_t*, short*, short);
int MS_ABI impl__PX_Bool__YAHPEAVCPropExchange__PEB_WAEAHH_Z(void*, const wchar_t*, int*, int);
int MS_ABI impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__1_Z(void*, const wchar_t*, CString*, const wchar_t*);
int MS_ABI impl__PX_Font__YAHPEAVCPropExchange__PEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(void*, const wchar_t*, void*, const FONTDESC*, IFontDisp*);
void* MS_ABI impl___0CArchivePropExchange__QEAA_AEAVCArchive___Z(void*, CArchive*);
void* MS_ABI impl___0CResetPropExchange__QEAA_XZ(void*);
void* MS_ABI impl___0CPropbagPropExchange__QEAA_PEAUIPropertyBag__PEAUIErrorLog__HH_Z(void*, IPropertyBag*, IErrorLog*, int, int);
void MS_ABI impl___1CPropbagPropExchange__UEAA_XZ(void*);
void* MS_ABI impl___0CPropsetPropExchange__QEAA_AEAVCPropertySection__PEAUIStorage__H_Z(void*, void*, void*, int);
void* MS_ABI impl___0CPropertySet__QEAA_U_GUID___Z(void*, const GUID*);
void MS_ABI impl___1CPropertySet__QEAA_XZ(void*);
void* MS_ABI impl__AddSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(void*, const GUID*);
void* MS_ABI impl__GetSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(void*, const GUID*);
int MS_ABI impl__SetSectionName_CPropertySection__QEAAHPEB_W_Z(void*, const wchar_t*);
int MS_ABI impl__ReadFromStream_CPropertySet__QEAAHPEAUIStream___Z(void*, IStream*);
int MS_ABI impl__WriteToStream_CPropertySet__QEAAHPEAUIStream___Z(void*, IStream*);
void* MS_ABI impl___0CArchiveStream__QEAA_PEAVCArchive___Z(void*, CArchive*);

void impl__DelayRenderData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(COleDataSource*, CLIPFORMAT, FORMATETC*);
void impl__DelaySetData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(COleDataSource*, CLIPFORMAT, FORMATETC*);
BOOL impl__OnRenderData_COleDataSource__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(COleDataSource*, FORMATETC*, STGMEDIUM*);
int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer*, CWnd*, const GUID*, const wchar_t*, DWORD, const RECT*, UINT, CFile*, int, wchar_t*, COleControlSite**);

// ---- exported functions of this file that are used before their definition ----
BOOL MS_ABI impl__AmbientUIDead_COleControl__QEAAHXZ(COleControl*);
void MS_ABI impl__CreateWindowForSubclassedControl_COleControl__IEAAXXZ(COleControl*);
void MS_ABI impl__CreateTracker_COleControl__IEAAXHHPEBUtagRECT___Z(COleControl*, int, int, const RECT*);
void MS_ABI impl__DestroyTracker_COleControl__IEAAXXZ(COleControl*);
void MS_ABI impl__DrawContent_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(COleControl*, CDC*, CRect&);
void MS_ABI impl__DrawMetafile_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(COleControl*, CDC*, CRect&);
int MS_ABI impl__ExchangeExtent_COleControl__QEAAHPEAVCPropExchange___Z(COleControl*, CPropExchange*);
void MS_ABI impl__ExchangeStockProps_COleControl__QEAAXPEAVCPropExchange___Z(COleControl*, CPropExchange*);
void MS_ABI impl__ForwardActivationMsg_COleControl__IEAAXPEAUtagMSG___Z(COleControl*, MSG*);
COleDispatchDriver* MS_ABI impl__GetAmbientDispatchDriver_COleControl__IEAAPEAVCOleDispatchDriver__XZ(COleControl*);
CWnd* MS_ABI impl__GetCapture_COleControl__QEAAPEAVCWnd__XZ(COleControl*);
CWnd* MS_ABI impl__GetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl*);
CWnd* MS_ABI impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl*);
CWnd* MS_ABI impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(const COleControl*);
COleControl::CControlDataSource* MS_ABI impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(COleControl*);
int MS_ABI impl__GetMetafileData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(COleControl*, FORMATETC*, STGMEDIUM*);
int MS_ABI impl__GetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(COleControl*, FORMATETC*, STGMEDIUM*, const GUID*);
int MS_ABI impl__SetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(COleControl*, FORMATETC*, STGMEDIUM*, const GUID*);
void MS_ABI impl__GetUserType_COleControl__IEAAXPEA_W_Z(COleControl*, wchar_t*);
int MS_ABI impl__IgnoreWindowMessage_COleControl__IEAAHI_K_JPEA_J_Z(COleControl*, unsigned int, unsigned long long, long long, long long*);
void MS_ABI impl__InitStockEventMask_COleControl__IEAAXXZ(COleControl*);
void MS_ABI impl__InitStockPropMask_COleControl__IEAAXXZ(COleControl*);
void MS_ABI impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(COleControl*, const RECT*, int);
void MS_ABI impl__KeyDown_COleControl__IEAAXPEAG_Z(COleControl*, unsigned short*);
void MS_ABI impl__KeyUp_COleControl__IEAAXPEAG_Z(COleControl*, unsigned short*);
long MS_ABI impl__LoadState_COleControl__IEAAJPEAUIStream___Z(COleControl*, IStream*);
long MS_ABI impl__SaveState_COleControl__IEAAJPEAUIStream___Z(COleControl*, IStream*);
int MS_ABI impl__OnSetText_COleControl__IEAAHPEB_W_Z(COleControl*, const wchar_t*);
void MS_ABI impl__PostModalDialog_COleControl__QEAAXPEAUHWND_____Z(COleControl*, HWND);
void MS_ABI impl__PreModalDialog_COleControl__QEAAXPEAUHWND_____Z(COleControl*, HWND);
void* MS_ABI impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(COleControl*, const GUID&);
void MS_ABI impl__ReleaseCaches_COleControl__IEAAXXZ(COleControl*);
void MS_ABI impl__ResizeOpenControl_COleControl__IEAAXHH_Z(COleControl*, int, int);
void MS_ABI impl__SendAdvise_COleControl__IEAAXI_Z(COleControl*, unsigned int);
void MS_ABI impl__SetNotPermitted_COleControl__QEAAXXZ(COleControl*);
void MS_ABI impl__SetText_COleControl__QEAAXPEB_W_Z(COleControl*, const wchar_t*);
void MS_ABI impl__ThrowError_COleControl__QEAAXJII_Z(COleControl*, long, unsigned int, unsigned int);
void MS_ABI impl__ThrowError_COleControl__QEAAXJPEB_WI_Z(COleControl*, long, const wchar_t*, unsigned int);
void MS_ABI impl__ButtonDown_COleControl__IEAAXGIVCPoint___Z(COleControl*, unsigned short, unsigned int, unsigned long long);
void MS_ABI impl__ButtonUp_COleControl__IEAAXGIVCPoint___Z(COleControl*, unsigned short, unsigned int, unsigned long long);
void MS_ABI impl__ButtonDblClk_COleControl__IEAAXGIVCPoint___Z(COleControl*, unsigned short, unsigned int, unsigned long long);
void MS_ABI impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(COleControl*, unsigned short, unsigned int, unsigned long long);
void MS_ABI impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(COleControl*, unsigned short, unsigned int, unsigned long long);
void MS_ABI impl__OnButtonDblClk_COleControl__IEAAXGIVCPoint___Z(COleControl*, unsigned short, unsigned int, unsigned long long);
const GUID* MS_ABI impl__GetIID_XEventConnPt_COleControl__UEAAAEBU_GUID__XZ(void*);
void MS_ABI impl__OnAdvise_XEventConnPt_COleControl__UEAAXH_Z(void*, int);
long MS_ABI impl__QuerySinkInterface_XEventConnPt_COleControl__UEAAJPEAUIUnknown__PEAPEAX_Z(void*, IUnknown*, void**);
}

CWnd* OpenMfcCreateControlFrame(COleControl* control);   // core/frame/CControlFrameWnd.cpp
void CtlConstructReflector(void*);                       // core/window/CReflectorWnd.cpp

static void CtlInstallInterfaceParts(COleControl* control);

namespace {
// ---- strings and error texts of afxres.h ----
constexpr UINT kIdleMessage = 0xE001;                 // AFX_IDS_IDLEMESSAGE
constexpr UINT kInvalidPropertyValue = 0xFEB9;        // AFX_IDP_E_INVALIDPROPERTYVALUE
constexpr UINT kSetNotSupported = 0xFEBC;             // AFX_IDP_E_SETNOTSUPPORTED
constexpr UINT kSetNotPermitted = 0xFEBE;             // AFX_IDP_E_SETNOTPERMITTED
constexpr UINT kGetNotSupported = 0xFEC0;             // AFX_IDP_E_GETNOTSUPPORTED
constexpr UINT kSetMessageString = 0x0362;            // WM_SETMESSAGESTRING

// COleControl::ControlFlags
enum : DWORD {
    kFastBeginPaint = 0x01, kClipPaintDC = 0x02, kPointerInactive = 0x04,
    kNoFlickerActivate = 0x08, kWindowlessActivate = 0x10, kCanOptimizeDraw = 0x20,
};

// CRectTracker::StyleFlags
enum : UINT { kHatchedBorder = 0x04, kResizeOutside = 0x10 };

// Stock events and properties, one bit each in the masks of the maps.
enum StockEvent : DWORD {
    kClick = 0x001, kDblClick = 0x002, kKeyDown = 0x004, kKeyPress = 0x008, kKeyUp = 0x010,
    kMouseDown = 0x020, kMouseMove = 0x040, kMouseUp = 0x080, kErrorEvent = 0x100, kReadyStateChange = 0x200,
    kButtonEvents = kClick | kDblClick | kMouseDown | kMouseUp,
};
enum StockProperty : DWORD {
    kBackColor = 0x01, kCaption = 0x02, kFont = 0x04, kForeColor = 0x08,
    kText = 0x10, kBorderStyle = 0x20, kEnabled = 0x40, kAppearance = 0x80,
};
struct StockBit { DISPID id; DWORD bit; };
constexpr StockBit kStockEvents[] = {
    {DISPID_CLICK, kClick}, {DISPID_DBLCLICK, kDblClick}, {DISPID_KEYDOWN, kKeyDown}, {DISPID_KEYPRESS, kKeyPress},
    {DISPID_KEYUP, kKeyUp}, {DISPID_MOUSEDOWN, kMouseDown}, {DISPID_MOUSEMOVE, kMouseMove}, {DISPID_MOUSEUP, kMouseUp},
    {DISPID_ERROREVENT, kErrorEvent}, {DISPID_READYSTATECHANGE, kReadyStateChange},
};
constexpr StockBit kStockProperties[] = {
    {DISPID_BACKCOLOR, kBackColor}, {DISPID_CAPTION, kCaption}, {DISPID_FONT, kFont}, {DISPID_FORECOLOR, kForeColor},
    {DISPID_TEXT, kText}, {DISPID_BORDERSTYLE, kBorderStyle}, {DISPID_ENABLED, kEnabled}, {DISPID_APPEARANCE, kAppearance},
};
template<size_t Count>
DWORD FindStockBit(const StockBit (&table)[Count], DISPID id) {
    for (const StockBit& entry : table)
        if (entry.id == id) return entry.bit;
    return 0;
}
DWORD StockEvents(const COleControl* control) {
    const AFX_EVENTMAP* map = control->GetEventMap();
    return map && map->lpStockEventMask ? *map->lpStockEventMask : 0;
}
DWORD StockProperties(const COleControl* control) {
    const AFX_DISPMAP* map = control->GetDispatchMap();
    return map && map->lpStockPropMask ? *map->lpStockPropMask : 0;
}

// Additions of afxdisp.h to the types in VTS_ strings.
constexpr BYTE kByReference = 0x40;   // VT_MFCBYREF
constexpr BYTE kAnsiText = 14;        // VT_BSTRA

// ---- the interfaces that the class keeps in untyped members ----
IOleInPlaceSite* InPlaceSite(const COleControl* c) { return static_cast<IOleInPlaceSite*>(c->m_pInPlaceSite); }
IOleInPlaceSiteEx* InPlaceSiteEx(const COleControl* c) {
    return c->m_bInPlaceSiteEx ? static_cast<IOleInPlaceSiteEx*>(c->m_pInPlaceSiteEx) : nullptr;
}
// The windowless site of a control that is active without a window.
IOleInPlaceSiteWindowless* WindowlessSite(const COleControl* c) {
    return c->m_bInPlaceSiteWndless && c->m_bInPlaceActive
        ? static_cast<IOleInPlaceSiteWindowless*>(c->m_pInPlaceSiteWndless) : nullptr;
}
IOleControlSite* ControlSite(const COleControl* c) { return static_cast<IOleControlSite*>(c->m_pControlSite); }
ISimpleFrameSite* SimpleFrameSite(const COleControl* c) { return static_cast<ISimpleFrameSite*>(c->m_pSimpleFrameSite); }
IOleInPlaceFrame* InPlaceFrame(const COleControl* c) { return static_cast<IOleInPlaceFrame*>(c->m_pInPlaceFrame); }
IOleInPlaceUIWindow* InPlaceDocument(const COleControl* c) { return static_cast<IOleInPlaceUIWindow*>(c->m_pInPlaceDoc); }
IFont* ControlFont(const COleControl* c) { return reinterpret_cast<IFont*>(c->m_font.m_pFont); }

// Holds a reference for the length of a scope.
template<class Interface>
class Ref {
public:
    Ref() = default;
    explicit Ref(Interface* object) : object_(object) {}   // takes over the reference
    ~Ref() { if (object_) object_->Release(); }
    Ref(const Ref&) = delete;
    Ref& operator=(const Ref&) = delete;
    Interface* operator->() const { return object_; }
    Interface** operator&() { return &object_; }
    Interface* Get() const { return object_; }
    Interface* Detach() { return std::exchange(object_, nullptr); }
    explicit operator bool() const { return object_ != nullptr; }
private:
    Interface* object_ = nullptr;
};
template<class Interface>
Interface* Query(IUnknown* object, REFIID id) {
    void* result = nullptr;
    return object && SUCCEEDED(object->QueryInterface(id, &result)) ? static_cast<Interface*>(result) : nullptr;
}

template<class Interface>
void ReleaseMember(void*& member) {
    if (auto* object = static_cast<Interface*>(std::exchange(member, nullptr))) object->Release();
}
template<class Interface>
void ReleaseMember(Interface*& member) {
    if (Interface* object = std::exchange(member, nullptr)) object->Release();
}

template<class Interface> Interface* Part(void*& member) { return reinterpret_cast<Interface*>(&member); }
IOleObject* OleObjectPart(COleControl* c) { return Part<IOleObject>(c->m_xOleObject); }
IOleInPlaceObjectWindowless* InPlaceObjectPart(COleControl* c) { return Part<IOleInPlaceObjectWindowless>(c->m_xOleInPlaceObject); }
IOleInPlaceActiveObject* ActiveObjectPart(COleControl* c) { return Part<IOleInPlaceActiveObject>(c->m_xOleInPlaceActiveObject); }

// The control that an interface part belongs to.
#define CONTROL_OF(part, member) \
    reinterpret_cast<COleControl*>(static_cast<BYTE*>(part) - offsetof(COleControl, member))

// Runs a call from a container with the module state of the control.
class ModuleScope {
public:
    explicit ModuleScope(COleControl* control) {
        impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(state_, control->m_pModuleState);
    }
    ~ModuleScope() { impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(state_); }
    ModuleScope(const ModuleScope&) = delete;
    ModuleScope& operator=(const ModuleScope&) = delete;
private:
    void* state_[4];
};

// A message can make the program release the control. It lives until the
// message is done.
class KeepAlive {
public:
    explicit KeepAlive(COleControl* control) : m_control(control) { impl__ExternalAddRef_CCmdTarget__QEAAKXZ(control); }
    ~KeepAlive() { impl__ExternalRelease_CCmdTarget__QEAAKXZ(m_control); }
    KeepAlive(const KeepAlive&) = delete;
    KeepAlive& operator=(const KeepAlive&) = delete;
private:
    COleControl* m_control;
};

// ---- coordinates ----
CSize ScreenDpi() {
    HDC screen = ::GetDC(nullptr);
    const CSize dpi(::GetDeviceCaps(screen, LOGPIXELSX), ::GetDeviceCaps(screen, LOGPIXELSY));
    ::ReleaseDC(nullptr, screen);
    return dpi;
}
constexpr int kHimetricPerInch = 2540;
SIZE HimetricToPixel(long cx, long cy) {
    const CSize dpi = ScreenDpi();
    return {::MulDiv(cx, dpi.cx, kHimetricPerInch), ::MulDiv(cy, dpi.cy, kHimetricPerInch)};
}
SIZE PixelToHimetric(long cx, long cy) {
    const CSize dpi = ScreenDpi();
    return {::MulDiv(cx, kHimetricPerInch, dpi.cx), ::MulDiv(cy, kHimetricPerInch, dpi.cy)};
}
CPoint UnpackPoint(unsigned long long point) { return CPoint(PtX(point), PtY(point)); }
unsigned long long PackPoint(POINT point) {
    return static_cast<DWORD>(point.x) | static_cast<unsigned long long>(static_cast<DWORD>(point.y)) << 32;
}

// ---- the rectangle tracker of a UI active control (CControlRectTracker in afxctl.h) ----
struct RectTracker {
    void* table;
    UINT style;
    CRect rect;
    CSize minimum;
    int handleSize;
    BOOL allowInvert;
    CRect last;
    CSize lastSize;
    BOOL erase, finalErase;
};
struct ControlTracker {
    RectTracker base;
    CRect clip;   // what the container clipped to when the tracker was created
};
ControlTracker* Tracker(const COleControl* control) {
    return control->m_bOpen ? nullptr : static_cast<ControlTracker*>(control->m_pRectTracker);
}
int TrackerBorder(const COleControl* control) {
    const ControlTracker* tracker = Tracker(control);
    return tracker ? tracker->base.handleSize - 1 : 0;
}

// ---- menus of a UI active control ----
struct UIActiveInfo {
    OLEMENUGROUPWIDTHS widths{};
    HMENU menu = nullptr;
    HOLEMENU descriptor = nullptr;
};
UIActiveInfo* MenuInfo(const COleControl* control) { return static_cast<UIActiveInfo*>(control->m_pUIActiveInfo); }

// ---- IViewObject::SetAdvise ----
struct AdviseInfo {
    DWORD aspects;
    DWORD flags;
    IAdviseSink* sink;
};
AdviseInfo* ViewAdvise(const COleControl* control) { return static_cast<AdviseInfo*>(control->m_pAdviseInfo); }

// The rectangle classes of the library have no conversion to RECT&.
RECT ToRect(const CRect& rect) { return {rect.left, rect.top, rect.right, rect.bottom}; }
RECT Intersection(const RECT& a, const RECT& b) {
    RECT result;
    ::IntersectRect(&result, &a, &b);
    return result;
}

// The changes that SendAdvise reports.
enum AdviseCode : UINT { kSaved = 0, kClosed = 1, kRenamed = 2, kSaveObject = 3, kDataChanged = 4, kShowWindow = 5, kHideWindow = 6, kShowObject = 7, kViewChanged = 8 };

// ---- events ----
// The arguments of an event in the order of DISPPARAMS. A BOOL* of the control
// is a VARIANT_BOOL* for the sinks.
class EventArguments {
public:
    ~EventArguments() {
        for (VARIANTARG& value : values_)
            if (value.vt == VT_BSTR) ::SysFreeString(value.bstrVal);
    }
    void Read(const BYTE* types, va_list arguments) {
        const size_t count = types ? ::strlen(reinterpret_cast<const char*>(types)) : 0;
        values_.resize(count);
        flags_.reserve(count);
        for (size_t i = 0; i < count; ++i) ReadOne(types[i], values_[count - 1 - i], arguments);
    }
    HRESULT Fire(IDispatch* sink, DISPID id) {
        DISPPARAMS parameters{values_.data(), nullptr, static_cast<UINT>(values_.size()), 0};
        EXCEPINFO error{};
        UINT argument = 0;
        const HRESULT result = sink->Invoke(id, IID_NULL, 0, DISPATCH_METHOD, &parameters, nullptr, &error, &argument);
        if (error.pfnDeferredFillIn) error.pfnDeferredFillIn(&error);
        ::SysFreeString(error.bstrSource);
        ::SysFreeString(error.bstrDescription);
        ::SysFreeString(error.bstrHelpFile);
        for (const Flag& flag : flags_) *flag.target = flag.value != VARIANT_FALSE;
        return result;
    }

private:
    struct Flag { BOOL* target; VARIANT_BOOL value; };
    std::vector<VARIANTARG> values_;
    std::vector<Flag> flags_;   // never grows beyond its reserve, the values point into it

    void ReadOne(BYTE type, VARIANTARG& value, va_list& arguments) {
        ::VariantInit(&value);
        if (type & kByReference) {
            value.vt = static_cast<VARTYPE>(VT_BYREF | (type & ~kByReference));
            if (value.vt == (VT_BYREF | VT_BOOL)) {
                BOOL* target = va_arg(arguments, BOOL*);
                flags_.push_back({target, static_cast<VARIANT_BOOL>(*target ? VARIANT_TRUE : VARIANT_FALSE)});
                value.pboolVal = &flags_.back().value;
            } else {
                value.byref = va_arg(arguments, void*);
            }
            return;
        }
        value.vt = type;
        switch (type) {
        case VT_UI1: case VT_I1: value.bVal = static_cast<BYTE>(va_arg(arguments, int)); break;
        case VT_I2: case VT_UI2: value.iVal = static_cast<short>(va_arg(arguments, int)); break;
        case VT_I4: case VT_UI4: case VT_INT: case VT_UINT: case VT_ERROR: value.lVal = va_arg(arguments, long); break;
        case VT_I8: case VT_UI8: value.llVal = va_arg(arguments, LONGLONG); break;
        case VT_R4: value.fltVal = static_cast<float>(va_arg(arguments, double)); break;
        case VT_R8: case VT_DATE: value.dblVal = va_arg(arguments, double); break;
        case VT_CY: value.cyVal = *va_arg(arguments, CY*); break;
        case VT_BOOL: value.boolVal = va_arg(arguments, BOOL) ? VARIANT_TRUE : VARIANT_FALSE; break;
        case VT_DISPATCH: value.pdispVal = va_arg(arguments, IDispatch*); break;
        case VT_UNKNOWN: value.punkVal = va_arg(arguments, IUnknown*); break;
        case VT_VARIANT: value = *va_arg(arguments, VARIANT*); break;
        case VT_BSTR: value.bstrVal = ::SysAllocString(va_arg(arguments, const wchar_t*)); break;
        case kAnsiText: value.vt = VT_BSTR; value.bstrVal = CString(va_arg(arguments, const char*)).AllocSysString(); break;
        }
    }
};

// ---- connection points ----
// Calls a function for every connection. A sink may disconnect itself or
// others meanwhile.
template<class Function>
void ForEachConnection(const void* point, Function call) {
    void* position = impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(point);
    while (position) {
        auto* next = static_cast<IUnknown*>(
            impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(point, &position));
        if (!next) continue;
        next->AddRef();
        const Ref<IUnknown> sink(next);
        if (!call(next)) return;
    }
}
IConnectionPoint* Interface(COleControl::ConnectionPointStorage& point) {
    return reinterpret_cast<IConnectionPoint*>(&point.m_xConnPtVftable);
}

const GUID* MS_ABI PropertyConnectionId(void*) { return &IID_IPropertyNotifySink; }
void* DeleteConnectionPoint(void* object, unsigned) {
    // Both points are members of a control and never deleted alone.
    impl___1CConnectionPoint__UEAA_XZ(object);
    return object;
}
namespace tables = openmfc::detail::tables;
constexpr unsigned kTargetSlots = 22, kPointSlots = 27;   // CCmdTarget and CConnectionPoint in afxdisp.h
template<class Function> tables::Function Slot(Function* function) { return reinterpret_cast<tables::Function>(function); }
const tables::Override* EventPointOverrides() {
    static const tables::Override overrides[] = {
        {22, Slot(&impl__GetContainer_CConnectionPoint__UEAAPEAUIConnectionPointContainer__XZ)},
        {23, Slot(&impl__GetIID_XEventConnPt_COleControl__UEAAAEBU_GUID__XZ)},
        {24, Slot(&impl__OnAdvise_XEventConnPt_COleControl__UEAAXH_Z)},
        {25, Slot(&impl__GetMaxConnections_CConnectionPoint__UEAAHXZ)},
        {26, Slot(&impl__QuerySinkInterface_XEventConnPt_COleControl__UEAAJPEAUIUnknown__PEAPEAX_Z)},
    };
    return overrides;
}
const tables::Override* PropertyPointOverrides() {
    static const tables::Override overrides[] = {
        {22, Slot(&impl__GetContainer_CConnectionPoint__UEAAPEAUIConnectionPointContainer__XZ)},
        {23, Slot(&PropertyConnectionId)},
        {24, Slot(&impl__OnAdvise_CConnectionPoint__UEAAXH_Z)},
        {25, Slot(&impl__GetMaxConnections_CConnectionPoint__UEAAHXZ)},
        {26, Slot(&impl__QuerySinkInterface_CConnectionPoint__UEAAJPEAUIUnknown__PEAPEAX_Z)},
    };
    return overrides;
}
const tables::Class& EventPointClass() {
    static const tables::Class type{".?AVXEventConnPt@COleControl@@", nullptr, &tables::of::CCmdTarget,
        kTargetSlots, kPointSlots, EventPointOverrides(), 5, 1, &DeleteConnectionPoint, nullptr};
    return type;
}
const tables::Class& PropertyPointClass() {
    static const tables::Class type{".?AVXPropConnPt@COleControl@@", nullptr, &tables::of::CCmdTarget,
        kTargetSlots, kPointSlots, PropertyPointOverrides(), 5, 1, &DeleteConnectionPoint, nullptr};
    return type;
}
void ConstructConnectionPoint(COleControl* control, COleControl::ConnectionPointStorage& point, const tables::Class& type) {
    const tables::InstallOnReturn table(&point, type);
    impl___0CConnectionPoint__QEAA_XZ(&point);
    point.m_nOffset = reinterpret_cast<BYTE*>(&point) - reinterpret_cast<BYTE*>(control);
}

const AFX_CONNECTIONMAP_ENTRY kConnectionEntries[] = {
    {&IID_IPropertyNotifySink, offsetof(COleControl, m_xPropConnPt)},
    {nullptr, static_cast<size_t>(-1)},
};
const AFX_CONNECTIONMAP* AFXAPI BaseConnectionMap() {
    return static_cast<const AFX_CONNECTIONMAP*>(impl__GetThisConnectionMap_CCmdTarget__KAPEBUAFX_CONNECTIONMAP__XZ());
}
const AFX_CONNECTIONMAP kConnectionMap = {&BaseConnectionMap, kConnectionEntries};
const AFX_EVENTMAP kEventMap = {nullptr, nullptr, nullptr};

// ---- interfaces ----
struct InterfaceEntry { const IID* id; size_t offset; };
const InterfaceEntry kInterfaces[] = {
    {&IID_IQuickActivate, offsetof(COleControl, m_xQuickActivate)},
    {&IID_IOleObject, offsetof(COleControl, m_xOleObject)},
    {&IID_IViewObjectEx, offsetof(COleControl, m_xViewObject)},
    {&IID_IPersistMemory, offsetof(COleControl, m_xPersistMemory)},
    {&IID_IPersistStreamInit, offsetof(COleControl, m_xPersistStreamInit)},
    {&IID_IProvideClassInfo2, offsetof(COleControl, m_xProvideClassInfo)},
    {&IID_IConnectionPointContainer, offsetof(COleControl, m_xConnPtContainer)},
    {&IID_IOleControl, offsetof(COleControl, m_xOleControl)},
    {&IID_IOleInPlaceObject, offsetof(COleControl, m_xOleInPlaceObject)},
    {&IID_IOleInPlaceObjectWindowless, offsetof(COleControl, m_xOleInPlaceObject)},
    {&IID_IOleInPlaceActiveObject, offsetof(COleControl, m_xOleInPlaceActiveObject)},
    {&IID_IDispatch, offsetof(COleControl, m_xDispatch)},
    {&IID_IOleCache, offsetof(COleControl, m_xOleCache)},
    {&IID_IViewObject, offsetof(COleControl, m_xViewObject)},
    {&IID_IViewObject2, offsetof(COleControl, m_xViewObject)},
    {&IID_IDataObject, offsetof(COleControl, m_xDataObject)},
    {&IID_IPersistPropertyBag, offsetof(COleControl, m_xPersistPropertyBag)},
    {&IID_ISpecifyPropertyPages, offsetof(COleControl, m_xSpecifyPropertyPages)},
    {&IID_IPerPropertyBrowsing, offsetof(COleControl, m_xPerPropertyBrowsing)},
    {&IID_IProvideClassInfo, offsetof(COleControl, m_xProvideClassInfo)},
    {&IID_IPersist, offsetof(COleControl, m_xPersistStorage)},
    {&IID_IPersistStorage, offsetof(COleControl, m_xPersistStorage)},
};
bool IsInMap(const AFX_INTERFACEMAP* map, const IID& id) {
    for (const AFX_INTERFACEMAP_ENTRY* entry = map->pEntries; entry && entry->piid; ++entry)
        if (*static_cast<const IID*>(entry->piid) == id) return true;
    return false;
}
// The interface map of the class (core/ole/InterfaceMaps.cpp) is empty, so its
// entries are looked up here, after those of the derived classes.
IUnknown* FindOwnInterface(COleControl* control, const IID& id) {
    for (const AFX_INTERFACEMAP* map = control->GetInterfaceMap(); map; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr)
        if (IsInMap(map, id)) return nullptr;
    const bool any = id == IID_IUnknown;   // the first part stands for the object
    for (const InterfaceEntry& entry : kInterfaces)
        if (any || *entry.id == id) return reinterpret_cast<IUnknown*>(reinterpret_cast<BYTE*>(control) + entry.offset);
    return nullptr;
}

// ---- drawing ----
// The CWindowlessDC of afxctl.h: a DC lent by the site, with its origin moved
// to the client area of the control until it is given back.
class ControlDC : public CDC {
public:
    ControlDC(HDC dc, POINT origin) {
        impl__Attach_CDC__QEAAHPEAUHDC_____Z(this, dc);
        ::OffsetViewportOrgEx(dc, origin.x, origin.y, &origin_);
    }
    ~ControlDC() override { if (m_hDC) Return(); }
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CWindowlessDC__SAPEAUCRuntimeClass__XZ(); }
    HDC Return() {
        HDC dc = impl__Detach_CDC__QEAAPEAUHDC____XZ(this);
        ::SetViewportOrgEx(dc, origin_.x, origin_.y, nullptr);
        return dc;
    }
private:
    POINT origin_{};
};
static_assert(sizeof(ControlDC) == 40, "size of CWindowlessDC");

// ---- in-place activation ----
void Deactivate(COleControl* control) { InPlaceObjectPart(control)->InPlaceDeactivate(); }

constexpr wchar_t kControlWindowClass[] = L"AfxOleControl140u";
constexpr long kRegisterControlClass = 0x20;     // AFX_WNDOLECONTROL_REG

// ---- parking window ----
// Controls that need a window before they have a container are children of a
// hidden window of their thread.
thread_local HWND parkingWindow;
HWND ParkingWindow() {
    if (!parkingWindow) {
        // Outside of the screen, because the controls in it count as visible.
        impl__AfxEndDeferRegisterClass__YAHJ_Z(kRegisterControlClass);
        parkingWindow = ::CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOPARENTNOTIFY, kControlWindowClass, nullptr, WS_CHILD | WS_VISIBLE,
                                          -1000, -1000, 1, 1, ::GetDesktopWindow(), nullptr, ::GetModuleHandleW(nullptr), nullptr);
    }
    return parkingWindow;
}
bool IsParked(HWND window) { return parkingWindow && window && ::GetAncestor(window, GA_PARENT) == parkingWindow; }
// The window goes with its last control.
void CloseEmptyParkingWindow() {
    if (parkingWindow && !::GetWindow(parkingWindow, GW_CHILD)) ::DestroyWindow(std::exchange(parkingWindow, nullptr));
}

// ---- persistence ----
// Storage for the private property exchange classes, which are only known by
// their constructors.
template<size_t Size>
struct ExchangeStorage {
    alignas(16) BYTE storage[Size]{};
    CPropExchange* operator&() { return reinterpret_cast<CPropExchange*>(storage); }
    CPropExchange& operator*() { return *reinterpret_cast<CPropExchange*>(storage); }
};
struct ArchiveExchange : ExchangeStorage<128> {
    explicit ArchiveExchange(CArchive& archive) { impl___0CArchivePropExchange__QEAA_AEAVCArchive___Z(storage, &archive); }
};
struct ResetExchange : ExchangeStorage<128> {
    ResetExchange() { impl___0CResetPropExchange__QEAA_XZ(storage); }
};
struct BagExchange : ExchangeStorage<256> {
    BagExchange(IPropertyBag* bag, IErrorLog* log, BOOL loading, BOOL saveAll) {
        impl___0CPropbagPropExchange__QEAA_PEAUIPropertyBag__PEAUIErrorLog__HH_Z(storage, bag, log, loading, saveAll);
    }
    ~BagExchange() { impl___1CPropbagPropExchange__UEAA_XZ(storage); }
};
struct SectionExchange : ExchangeStorage<128> {
    SectionExchange(void* section, IStorage* storage_, BOOL loading) {
        impl___0CPropsetPropExchange__QEAA_AEAVCPropertySection__PEAUIStorage__H_Z(storage, section, storage_, loading);
    }
};
struct PropertySet {
    alignas(16) BYTE storage[128]{};
    explicit PropertySet(const GUID& classId) {
        GUID copy = classId;   // passed by value
        impl___0CPropertySet__QEAA_U_GUID___Z(storage, &copy);
    }
    ~PropertySet() { impl___1CPropertySet__QEAA_XZ(storage); }
};

// The archive reads and writes through the file; closing it flushes, which can
// throw and must happen inside the try block of the caller.
template<class Function>
void UseArchive(IStream* stream, UINT mode, Function use) {
    COleStreamFile file(stream);
    CArchive archive(&file, mode);
    try {
        use(archive);
        archive.Close();
    } catch (...) {
        archive.Abort();
        file.Detach();
        throw;
    }
    file.Detach();
}

constexpr wchar_t kContents[] = L"Contents";   // stream of the control in its storage

// The two property sets that carry the state of a control through
// IDataObject. The name of the clipboard format is the id as text.
const GUID kPersistPropertySet = {0xfb8f0821, 0x0164, 0x101b, {0x84, 0xed, 0x08, 0x00, 0x2b, 0x2e, 0xc7, 0x13}};
const GUID kStockPropertySet = {0xfb8f0822, 0x0164, 0x101b, {0x84, 0xed, 0x08, 0x00, 0x2b, 0x2e, 0xc7, 0x13}};
CLIPFORMAT FormatOf(const GUID& set) {
    wchar_t name[40];
    ::StringFromGUID2(set, name, static_cast<int>(std::size(name)));
    return static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(name));
}
}

namespace {
constexpr unsigned short kMiddleButton = 0x04;   // MIDDLE_BUTTON of afxctl.h
constexpr VARTYPE kColor = VT_I4 | 0x8000;       // VT_COLOR of afxdisp.h

// CDataPathProperty as declared in afxctl.h; its base class is only known by size.
struct DataPathProperty {
    BYTE monikerFile[96];
    COleControl* control;
    CString path;
};
constexpr unsigned kOpenPathSlot = 28;           // Open(LPCTSTR, CFileException*)

// The ambient properties that IQuickActivate hands over in advance. Until the
// control has loaded its state they stand in for the dispatch interface of the
// site. One set is enough: controls of a thread are created one after another.
struct AmbientCache {
    bool valid = false;
    DWORD flags = 0;
    OLE_COLOR fore = 0, back = 0;
    DWORD appearance = 0;
    IFont* font = nullptr;

    void Clear() {
        valid = false;
        if (IFont* old = std::exchange(font, nullptr)) old->Release();
    }
    void Set(const QACONTAINER& container) {
        Clear();
        valid = true;
        flags = container.dwAmbientFlags;
        fore = container.colorFore;
        back = container.colorBack;
        appearance = container.dwAppearance;
        font = container.pFont;
        if (font) font->AddRef();
    }
    // False for a property that is not in the cache.
    bool Get(DISPID id, VARIANT& value) const {
        if (!valid) return false;
        DWORD flag = 0;
        switch (id) {
        case DISPID_AMBIENT_FORECOLOR: value.vt = VT_I4; value.lVal = static_cast<long>(fore); return true;
        case DISPID_AMBIENT_BACKCOLOR: value.vt = VT_I4; value.lVal = static_cast<long>(back); return true;
        case DISPID_AMBIENT_APPEARANCE: value.vt = VT_I2; value.iVal = static_cast<short>(appearance); return true;
        case DISPID_AMBIENT_FONT:
            if (!font) return false;
            value.vt = VT_DISPATCH;
            value.pdispVal = Query<IDispatch>(font, IID_IFontDisp);
            return true;
        case DISPID_AMBIENT_SHOWHATCHING: flag = QACONTAINER_SHOWHATCHING; break;
        case DISPID_AMBIENT_SHOWGRABHANDLES: flag = QACONTAINER_SHOWGRABHANDLES; break;
        case DISPID_AMBIENT_USERMODE: flag = QACONTAINER_USERMODE; break;
        case DISPID_AMBIENT_UIDEAD: flag = QACONTAINER_UIDEAD; break;
        case DISPID_AMBIENT_AUTOCLIP: flag = QACONTAINER_AUTOCLIP; break;
        case DISPID_AMBIENT_MESSAGEREFLECT: flag = QACONTAINER_MESSAGEREFLECT; break;
        default: return false;
        }
        value.vt = VT_BOOL;
        value.boolVal = flags & flag ? VARIANT_TRUE : VARIANT_FALSE;
        return true;
    }
};
thread_local AmbientCache ambientCache;

// Copies a property value to the variable of the C++ type that belongs to it.
bool ConvertProperty(const VARIANT& value, VARTYPE type, void* result) {
    if (type == VT_VARIANT) return SUCCEEDED(::VariantCopy(static_cast<VARIANT*>(result), &value));
    VARIANT converted;
    ::VariantInit(&converted);
    if (FAILED(::VariantChangeType(&converted, &value, 0, type & ~0x8000))) return false;
    switch (type) {
    case VT_I1: case VT_UI1: *static_cast<BYTE*>(result) = converted.bVal; break;
    case VT_I2: case VT_UI2: *static_cast<short*>(result) = converted.iVal; break;
    case VT_I4: case VT_UI4: case VT_INT: case VT_UINT: case VT_ERROR: case kColor:
        *static_cast<long*>(result) = converted.lVal; break;
    case VT_I8: case VT_UI8: *static_cast<LONGLONG*>(result) = converted.llVal; break;
    case VT_R4: *static_cast<float*>(result) = converted.fltVal; break;
    case VT_R8: case VT_DATE: *static_cast<double*>(result) = converted.dblVal; break;
    case VT_CY: *static_cast<CY*>(result) = converted.cyVal; break;
    case VT_BOOL: *static_cast<BOOL*>(result) = converted.boolVal != VARIANT_FALSE; break;
    case VT_BSTR: *static_cast<CString*>(result) = converted.bstrVal ? converted.bstrVal : L""; break;
    case VT_DISPATCH: case VT_UNKNOWN: *static_cast<IUnknown**>(result) = converted.punkVal; return true;   // hands over the reference
    default: ::VariantClear(&converted); return false;
    }
    ::VariantClear(&converted);
    return true;
}

// Where the client area of a windowless control lies in the window of its site.
CPoint ClientOrigin(const COleControl* control) {
    long dx = 0, dy = 0;
    control->GetClientOffset(&dx, &dy);
    return CPoint(control->m_rcPos.left + dx, control->m_rcPos.top + dy);
}

// Draws the border and the sunken edge and leaves the area inside.
void DrawFrame(const COleControl* control, HDC dc, CRect& rect) {
    const bool sunken = control->m_sAppearance == 1;
    if (control->m_sBorderStyle == 1) {
        ::DrawEdge(dc, rect, sunken ? BDR_RAISEDINNER : BDR_SUNKENOUTER, BF_RECT | (sunken ? BF_FLAT : BF_MONO));
        ::InflateRect(rect, -::GetSystemMetrics(SM_CXBORDER), -::GetSystemMetrics(SM_CYBORDER));
    }
    if (sunken) ::DrawEdge(dc, rect, EDGE_SUNKEN, BF_RECT | BF_ADJUST);
}

// Changes one of the frame styles of the window, if necessary, and has the
// frame calculated again.
void ToggleFrameStyle(HWND window, int index, LONG style) {
    ::SetWindowLongW(window, index, ::GetWindowLongW(window, index) ^ style);
    ::SetWindowPos(window, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

// Gives the window the properties that a load has changed.
class LoadedWindowState {
public:
    explicit LoadedWindowState(COleControl* control)
        : m_control(control), m_border(control->m_sBorderStyle), m_appearance(control->m_sAppearance), m_enabled(control->m_bEnabled) {}
    void Apply() const {
        HWND window = m_control->m_hWnd;
        if (!window) return;
        if (m_control->m_sBorderStyle != m_border) ToggleFrameStyle(window, GWL_STYLE, WS_BORDER);
        if (m_control->m_sAppearance != m_appearance) ToggleFrameStyle(window, GWL_EXSTYLE, WS_EX_CLIENTEDGE);
        if (m_control->m_bEnabled != m_enabled) ::EnableWindow(window, m_control->m_bEnabled);
    }
private:
    COleControl* m_control;
    short m_border, m_appearance;
    BOOL m_enabled;
};

// The part of a control that the container hides at the left and at the top.
CPoint HiddenPart(const RECT& rect, const RECT& clip) {
    return CPoint(std::min(0L, rect.left - clip.left), std::min(0L, rect.top - clip.top));
}

// The tracker works in client coordinates of the control.
void PlaceTracker(COleControl* control, int dx, int dy) {
    if (ControlTracker* tracker = Tracker(control))
        ::SetRect(tracker->base.rect, -dx, -dy, control->m_rcPos.Width() - dx, control->m_rcPos.Height() - dy);
}
void PlaceFramedTracker(COleControl* control) {
    int dx = 0, dy = 0;
    if (::GetWindowLongW(control->m_hWnd, GWL_STYLE) & WS_BORDER) {
        dx += ::GetSystemMetrics(SM_CXBORDER);
        dy += ::GetSystemMetrics(SM_CYBORDER);
    }
    if (::GetWindowLongW(control->m_hWnd, GWL_EXSTYLE) & WS_EX_CLIENTEDGE) {
        dx += ::GetSystemMetrics(SM_CXEDGE);
        dy += ::GetSystemMetrics(SM_CYEDGE);
    }
    PlaceTracker(control, dx, dy);
}

// The text of a subclassed control can change without the control.
const CString& CurrentText(COleControl* control) {
    if (control->m_hWnd && control->IsSubclassedControl()) {
        const int length = ::GetWindowTextLengthW(control->m_hWnd);
        ::GetWindowTextW(control->m_hWnd, control->m_strText.GetBuffer(length + 1), length + 1);
        control->m_strText.ReleaseBuffer();
    }
    return control->m_strText;
}

void ShowIn(HWND window, HWND parent) {
    if (::GetAncestor(window, GA_PARENT) != parent) {
        ::SetParent(window, parent);
        CloseEmptyParkingWindow();
    }
    ::SetWindowPos(window, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

// Creates the window of a control that is not active.
void CreateIdleWindow(COleControl* control) {
    const SIZE size = HimetricToPixel(control->m_cxExtent, control->m_cyExtent);
    if (HWND parent = ParkingWindow()) control->CreateControlWindow(parent, CRect(0, 0, size.cx, size.cy), nullptr);
    CloseEmptyParkingWindow();
}

// Loaded extents change the control only if they are new.
void LoadExtent(COleControl* control, long cx, long cy) {
    if (cx == control->m_cxExtent && cy == control->m_cyExtent) return;
    SIZEL size{cx, cy};
    OleObjectPart(control)->SetExtent(DVASPECT_CONTENT, &size);
}

HRESULT ErrorOf(CException* error) {
    const HRESULT result = impl__Process_COleException__SAJPEBVCException___Z(error);
    error->Delete();
    return result;
}

IPersistStorage* DefaultStorage(COleControl* control) {
    if (!control->m_pDefIPersistStorage)
        control->m_pDefIPersistStorage = impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(control, IID_IPersistStorage);
    return static_cast<IPersistStorage*>(control->m_pDefIPersistStorage);
}
IOleCache* DefaultCache(COleControl* control) {
    if (!control->m_pDefIOleCache)
        control->m_pDefIOleCache = impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(control, IID_IOleCache);
    return static_cast<IOleCache*>(control->m_pDefIOleCache);
}

// Lets go of everything outside of the control.
void ReleaseInterfaces(COleControl* control) {
    ReleaseMember(control->m_pClientSite);
    ReleaseMember<IOleInPlaceSite>(control->m_pInPlaceSite);
    ReleaseMember<IOleControlSite>(control->m_pControlSite);
    ReleaseMember<ISimpleFrameSite>(control->m_pSimpleFrameSite);
    ReleaseMember<IOleInPlaceFrame>(control->m_pInPlaceFrame);
    ReleaseMember<IOleInPlaceUIWindow>(control->m_pInPlaceDoc);
    ReleaseMember(control->m_pOleAdviseHolder);
    ReleaseMember(control->m_pDataAdviseHolder);
    if (AdviseInfo* info = ViewAdvise(control)) {
        control->m_pAdviseInfo = nullptr;
        if (info->sink) info->sink->Release();
        delete info;
    }
    control->m_ambientDispDriver.ReleaseDispatch();
    impl__ReleaseCaches_COleControl__IEAAXXZ(control);
}

// What every way of loading or resetting the state ends with.
void StateReady(COleControl* control) {
    control->m_bInitialized = TRUE;
    control->m_bCountOnAmbients = TRUE;
    ambientCache.Clear();
}
void ResetState(COleControl* control) {
    control->OnResetState();
    StateReady(control);
}
// Loads the state with a function that may throw. A control that cannot be
// loaded gets its default state.
template<class Function>
HRESULT LoadWith(COleControl* control, Function load) {
    HRESULT result = S_OK;
    try {
        load();
    } catch (CException* error) {
        error->Delete();
        control->OnResetState();
        result = E_FAIL;
    }
    StateReady(control);
    control->BoundPropertyChanged(DISPID_UNKNOWN);
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(control, nullptr, TRUE);
    control->m_bModified = FALSE;
    return result;
}

// Chooses the richest in-place site that the control asks for and the
// container has.
bool FindInPlaceSite(COleControl* control) {
    if (control->m_pInPlaceSite) return true;
    IOleClientSite* site = control->m_pClientSite;
    const DWORD flags = control->GetControlFlags();
    control->m_bInPlaceSiteEx = control->m_bInPlaceSiteWndless = FALSE;
    if (flags & kWindowlessActivate) {
        control->m_pInPlaceSite = Query<IOleInPlaceSiteWindowless>(site, IID_IOleInPlaceSiteWindowless);
        if (control->m_pInPlaceSite) control->m_bInPlaceSiteEx = control->m_bInPlaceSiteWndless = TRUE;
    }
    if (!control->m_pInPlaceSite && (flags & kNoFlickerActivate)) {
        control->m_pInPlaceSite = Query<IOleInPlaceSiteEx>(site, IID_IOleInPlaceSiteEx);
        if (control->m_pInPlaceSite) control->m_bInPlaceSiteEx = TRUE;
    }
    if (!control->m_pInPlaceSite) control->m_pInPlaceSite = Query<IOleInPlaceSite>(site, IID_IOleInPlaceSite);
    return control->m_pInPlaceSite != nullptr;
}

// Moves a window unless it is already there.
void PlaceWindow(HWND window, const RECT& rect) {
    RECT current;
    ::GetWindowRect(window, &current);
    ::MapWindowPoints(nullptr, ::GetAncestor(window, GA_PARENT), reinterpret_cast<POINT*>(&current), 2);
    if (!::EqualRect(&current, &rect))
        ::MoveWindow(window, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);
}

// Turns an in-place active control into the UI active one.
void ActivateUI(COleControl* control, const RECT& clip) {
    control->m_bUIActive = TRUE;
    control->BuildSharedMenu();
    IOleInPlaceActiveObject* object = ActiveObjectPart(control);
    if (InPlaceFrame(control)) InPlaceFrame(control)->SetActiveObject(object, nullptr);
    if (InPlaceDocument(control)) InPlaceDocument(control)->SetActiveObject(object, nullptr);
    if (control->m_hWnd) {
        const BOOL handles = control->AmbientShowGrabHandles(), hatching = control->AmbientShowHatching();
        if (handles || hatching) impl__CreateTracker_COleControl__IEAAXHHPEBUtagRECT___Z(control, handles, hatching, &clip);
    }
    control->AddFrameLevelUI();
}

// A stock property is only changed if the new value differs and no container
// objects.
template<class Value>
void ChangeProperty(COleControl* control, DISPID id, Value& member, Value value, void (COleControl::*changed)()) {
    if (member == value) return;
    if (!control->BoundPropertyRequestEdit(id)) impl__SetNotPermitted_COleControl__QEAAXXZ(control);
    member = value;
    control->m_bModified = TRUE;
    (control->*changed)();
    control->BoundPropertyChanged(id);
}

[[noreturn]] void ThrowControlError(SCODE code, const wchar_t* text, UINT helpId) {
    auto* error = new COleDispatchException(text, helpId, 0);
    error->m_scError = code;
    throw error;
}

LPOLESTR CopyForTask(const wchar_t* text) {
    const size_t bytes = (::wcslen(text) + 1) * sizeof(wchar_t);
    void* copy = ::CoTaskMemAlloc(bytes);
    return static_cast<LPOLESTR>(copy ? ::memcpy(copy, text, bytes) : nullptr);
}

constexpr UINT kBorderNone = 0xFE31, kBorderSingle = 0xFE32;   // AFX_IDS_BORDERSTYLE_0 and _1
BOOL LoadDisplayText(UINT id, CString& text) { return text.LoadString(id); }
}

// Symbol: ?AmbientScaleUnits@COleControl@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI
impl__AmbientScaleUnits_COleControl__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    COleControl* pThis, void* pRet)
{
    new (pRet) CString(pThis->AmbientScaleUnits());
    return pRet;
}
// COleControl::DoClick simulates a click of the left button through the
// OnClick override point.
// Symbol: ?DoClick@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__DoClick_COleControl__QEAAXXZ(COleControl* pThis)
{
    if (pThis) pThis->OnClick(MK_LBUTTON);
}
// COleControl::FireError fires the stock Error event (Number, Description,
// SCode, Source, HelpFile, HelpContext, CancelDisplay). The container may
// rewrite the description, and unless it sets CancelDisplay the error is then
// shown through DisplayError.
// Symbol: ?FireError@COleControl@@QEAAXJPEB_WI@Z
extern "C" void MS_ABI impl__FireError_COleControl__QEAAXJPEB_WI_Z(
    COleControl* pThis, long scode, const wchar_t* lpszDescription, unsigned int nHelpID)
{
    CWinApp* app = AfxGetApp();
    const wchar_t* source = app && app->m_pszAppName ? app->m_pszAppName : L"";
    const wchar_t* helpFile = nHelpID && app && app->m_pszHelpFilePath ? app->m_pszHelpFilePath : L"";
    BSTR description = ::SysAllocString(lpszDescription);
    BOOL cancel = FALSE;
    BYTE params[] = {VT_I2, kByReference | VT_BSTR, VT_ERROR, VT_BSTR, VT_BSTR, VT_I4, kByReference | VT_BOOL, 0};
    pThis->FireEvent(DISPID_ERROREVENT, params, LOWORD(scode), &description, scode, source, helpFile,
                     static_cast<long>(nHelpID), &cancel);
    if (!cancel) pThis->DisplayError(scode, description ? description : L"", source, helpFile, nHelpID);
    ::SysFreeString(description);
}
// The stock mouse helpers only run for controls whose event map asks for one
// of the stock mouse button events (or, for ButtonDown, while a click is
// about to UI-activate the control). m_iButtonState collects the buttons that
// are down and owns the capture; m_iDblClkState marks the ones whose release
// belongs to a double click and so must not raise Click.
// Symbol: ?ButtonDown@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__ButtonDown_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int /*nShiftState*/,
    unsigned long long pt)
{
    if (!(StockEvents(pThis) & kButtonEvents) && !pThis->m_bPendingUIActivation) return;
    if (!pThis->m_iButtonState) pThis->SetCapture();
    pThis->m_iButtonState |= nButton;
    pThis->m_iDblClkState &= ~nButton;
    if (StockEvents(pThis) & kMouseDown)
        pThis->FireMouseDown(nButton, GetShiftState(), PtX(pt), PtY(pt));
}
// Symbol: ?ButtonDblClk@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__ButtonDblClk_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int /*nShiftState*/,
    unsigned long long /*pt*/)
{
    if (!(StockEvents(pThis) & kButtonEvents)) return;
    pThis->SetCapture();
    pThis->m_iButtonState |= nButton;
    if (StockEvents(pThis) & kDblClick) {
        pThis->m_iDblClkState |= nButton;
        pThis->FireDblClick();
    }
}
// Symbol: ?ButtonUp@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__ButtonUp_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int /*nShiftState*/,
    unsigned long long pt)
{
    if (!(pThis->m_iButtonState & nButton)) return;
    pThis->m_iButtonState &= ~nButton;
    if (!pThis->m_iButtonState) pThis->ReleaseCapture();
    const DWORD events = StockEvents(pThis);
    const CPoint point = UnpackPoint(pt);
    if (events & kMouseUp) pThis->FireMouseUp(nButton, GetShiftState(), point.x, point.y);
    if (!(pThis->m_iDblClkState & nButton) && (events & kClick)) {
        CRect client;
        pThis->GetClientRect(client);
        if (client.PtInRect(point)) pThis->OnClick(nButton);
    }
    pThis->m_iDblClkState &= ~nButton;
}
// Symbol: ?GetClientOffset@COleControl@@UEBAXPEAJ0@Z
extern "C" void MS_ABI impl__GetClientOffset_COleControl__UEBAXPEAJ0_Z(
    const COleControl* pThis, long* pDx, long* pDy)
{
    *pDx = *pDy = 0;
    if (pThis->m_sBorderStyle == 1) {
        *pDx += ::GetSystemMetrics(SM_CXBORDER);
        *pDy += ::GetSystemMetrics(SM_CYBORDER);
    }
    if (pThis->m_sAppearance == 1) {
        *pDx += ::GetSystemMetrics(SM_CXEDGE);
        *pDy += ::GetSystemMetrics(SM_CYEDGE);
    }
}
// Symbol: ?ClientToParent@COleControl@@UEBAXPEBUtagRECT@@PEAUtagPOINT@@@Z
extern "C" void MS_ABI impl__ClientToParent_COleControl__UEBAXPEBUtagRECT__PEAUtagPOINT___Z(
    const COleControl* pThis, const RECT* lpRect, POINT* lpPoint)
{
    long dx = 0, dy = 0;
    pThis->GetClientOffset(&dx, &dy);
    lpPoint->x += lpRect->left + dx;
    lpPoint->y += lpRect->top + dy;
}
// Symbol: ?GetClientRect@COleControl@@UEBAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetClientRect_COleControl__UEBAXPEAUtagRECT___Z(
    const COleControl* pThis, RECT* lpRect)
{
    if (!pThis->m_bInPlaceSiteWndless || !pThis->m_bInPlaceActive) {
        if (pThis->m_hWnd) ::GetClientRect(pThis->m_hWnd, lpRect);
        else ::SetRectEmpty(lpRect);
        return;
    }
    long dx = 0, dy = 0;
    pThis->GetClientOffset(&dx, &dy);
    ::SetRect(lpRect, 0, 0, pThis->m_rcPos.Width() - 2 * dx, pThis->m_rcPos.Height() - 2 * dy);
}
// Symbol: ?ClipCaretRect@COleControl@@QEAAHPEAUtagRECT@@@Z
extern "C" int MS_ABI impl__ClipCaretRect_COleControl__QEAAHPEAUtagRECT___Z(COleControl* pThis, RECT* lpRect)
{
    IOleInPlaceSiteWindowless* site = WindowlessSite(pThis);
    if (!site) return FALSE;
    // The answer counts; the rectangle of the caller stays as it is.
    const CPoint origin = ClientOrigin(pThis);
    RECT rect = *lpRect;
    ::OffsetRect(&rect, origin.x, origin.y);
    return site->AdjustRect(&rect) == S_OK;
}
// Symbol: ?GetCapture@COleControl@@QEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetCapture_COleControl__QEAAPEAVCWnd__XZ(COleControl* pThis)
{
    if (IOleInPlaceSiteWindowless* site = WindowlessSite(pThis)) return site->GetCapture() == S_OK ? pThis : nullptr;
    return CWnd::FromHandle(::GetCapture());
}
// Symbol: ?DefWindowProcW@COleControl@@MEAA_JI_K_J@Z
extern "C" LRESULT MS_ABI impl__DefWindowProcW_COleControl__MEAA_JI_K_J_Z(
    COleControl* pThis, UINT message, WPARAM wParam, LPARAM lParam)
{
    // Without a window there is no default; the container is not asked.
    if (!pThis->m_hWnd) return 0;
    return impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z(pThis, message, wParam, lParam);
}
// COleControl::ForwardActivationMsg replays the message that activated the
// control. Mouse positions are taken from MSG::pt and made relative to the
// window that receives them: the site's window for a windowless control
// (OnWindowlessMessage moves them into the control), the control otherwise.
// Symbol: ?ForwardActivationMsg@COleControl@@IEAAXPEAUtagMSG@@@Z
extern "C" void MS_ABI impl__ForwardActivationMsg_COleControl__IEAAXPEAUtagMSG___Z(
    COleControl* pThis, MSG* pMsg)
{
    // The message carries the position on the screen in MSG::pt. A windowless
    // control gets its messages in coordinates of the window of the site.
    HWND window = pThis->m_hWnd;
    if (pThis->m_bInPlaceSiteWndless && FAILED(InPlaceSite(pThis)->GetWindow(&window))) return;
    WPARAM wParam = pMsg->wParam;
    LPARAM lParam = pMsg->lParam;
    if (pMsg->message >= WM_MOUSEFIRST && pMsg->message <= WM_MOUSELAST) {
        POINT point = pMsg->pt;
        ::ScreenToClient(window, &point);
        lParam = MAKELPARAM(point.x, point.y);
    }
    if (pThis->m_bInPlaceSiteWndless) {
        LRESULT result = 0;
        pThis->OnWindowlessMessage(pMsg->message, wParam, lParam, &result);
    } else {
        ::SendMessageW(window, pMsg->message, wParam, lParam);
    }
}

// Symbol: ?CreateWindowForSubclassedControl@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__CreateWindowForSubclassedControl_COleControl__IEAAXXZ(COleControl* pThis)
{
    // Its superclass can only paint through a window.
    if (pThis->m_hWnd || !pThis->IsSubclassedControl()) return;
    CreateIdleWindow(pThis);
}
// COleControl::DoSuperclassPaint has the subclassed Windows control paint
// itself into pDC at rcBounds, scaling when the bounds and the window differ
// in size. The request goes straight to the superclass window procedure, so
// it is safe to call from OnDraw.
// Symbol: ?DoSuperclassPaint@COleControl@@QEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__DoSuperclassPaint_COleControl__QEAAXPEAVCDC__AEBVCRect___Z(
    COleControl* pThis, CDC* pDC, const CRect& rcBounds)
{
    impl__CreateWindowForSubclassedControl_COleControl__IEAAXXZ(pThis);
    if (!pThis->m_hWnd) return;
    CRect window;
    ::GetWindowRect(pThis->m_hWnd, window);
    if (window.Width() != rcBounds.Width() || window.Height() != rcBounds.Height()) {
        pDC->SetMapMode(MM_ANISOTROPIC);
        pDC->SetWindowExt(window.Width(), window.Height());
        pDC->SetViewportExt(rcBounds.Width(), rcBounds.Height());
    }
    pDC->SetWindowOrg(0, 0);
    pDC->SetViewportOrg(rcBounds.left, rcBounds.top);
    // Straight to the superclass: the control may be painting itself right now.
    WNDPROC* super = pThis->GetSuperWndProcAddr();
    const WNDPROC procedure = super && *super ? *super : pThis->m_pfnSuper;
    if (procedure)
        ::CallWindowProcW(procedure, pThis->m_hWnd, WM_PRINT, reinterpret_cast<WPARAM>(pDC->m_hDC), PRF_CLIENT | PRF_CHILDREN);
}
// The private window class and its 0xf0-byte allocation live in CControlFrameWnd.cpp.
CWnd* OpenMfcCreateControlFrame(COleControl* control);
// Symbol: ?CreateFrameWindow@COleControl@@MEAAPEAVCControlFrameWnd@@XZ
extern "C" void* MS_ABI impl__CreateFrameWindow_COleControl__MEAAPEAVCControlFrameWnd__XZ(COleControl* pThis)
{
    return OpenMfcCreateControlFrame(pThis);
}
// Symbol: ?CreateControlWindow@COleControl@@MEAAHPEAUHWND__@@AEBVCRect@@PEBUtagRECT@@@Z
extern "C" int MS_ABI impl__CreateControlWindow_COleControl__MEAAHPEAUHWND____AEBVCRect__PEBUtagRECT___Z(COleControl* pThis, HWND parent, const CRect& pos, const RECT* clip)
{
    if (pThis->m_hWnd) {
        HWND outer = impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(pThis)->m_hWnd;
        if (::GetAncestor(outer, GA_PARENT) != parent) {
            pThis->ReparentControlWindow(outer, parent);
            CloseEmptyParkingWindow();
        }
        ShowIn(outer, parent);
        pThis->OnSetObjectRects(pos, clip);
        return TRUE;
    }

    DWORD style = WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    DWORD extended = WS_EX_NOPARENTNOTIFY;
    if (pThis->m_sBorderStyle == 1) style |= WS_BORDER;
    if (pThis->m_sAppearance == 1) extended |= WS_EX_CLIENTEDGE;
    if (!pThis->m_bEnabled) style |= WS_DISABLED;

    // A container that neither clips nor reflects messages gets a window in
    // between which does.
    CRect rect(pos);
    HWND owner = parent;
    const bool reflect = !pThis->m_bAutoClip || (pThis->IsSubclassedControl() && !pThis->m_bMsgReflect);
    LPCWSTR windowClass = nullptr;
    if (reflect) {
        if (!pThis->m_pReflect) {
            void* storage = ::operator new(sizeof(CWnd) + sizeof(COleControl*));
            CtlConstructReflector(storage);
            pThis->m_pReflect = static_cast<CWnd*>(storage);
            CRect visible(clip ? *clip : ToRect(pos));
            if (!impl__Create_CReflectorWnd__QEAAHAEBVCRect__PEAUHWND_____Z(storage, visible, parent)) {
                pThis->m_pReflect = nullptr;
                return FALSE;
            }
            impl__SetControl_CReflectorWnd__QEAAXPEAVCOleControl___Z(storage, pThis);
        } else {
            ShowIn(pThis->m_pReflect->m_hWnd, parent);
        }
        owner = pThis->m_pReflect->m_hWnd;
        rect.OffsetRect(pThis->m_ptOffset.x - rect.left, pThis->m_ptOffset.y - rect.top);
    } else {
        impl__AfxEndDeferRegisterClass__YAHJ_Z(kRegisterControlClass);
        windowClass = kControlWindowClass;
    }
    // The handle of a child window is its identifier, unique in the container.
    if (!pThis->CreateEx(extended, windowClass, pThis->m_strText, style, rect.left, rect.top, rect.Width(), rect.Height(),
                           owner, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(static_cast<UINT>(reinterpret_cast<UINT_PTR>(pThis)))), nullptr)) return FALSE;
    pThis->OnFontChanged();
    return TRUE;
}
// Symbol: ?DrawContent@COleControl@@IEAAXPEAVCDC@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__DrawContent_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(
    COleControl* pThis, CDC* pDC, CRect& rc)
{
    DrawFrame(pThis, pDC->m_hDC, rc);
    pThis->OnDraw(pDC, rc, rc);
}
// Symbol: ?DrawMetafile@COleControl@@IEAAXPEAVCDC@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__DrawMetafile_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(
    COleControl* pThis, CDC* pDC, CRect& rc)
{
    DrawFrame(pThis, pDC->m_hDC, rc);
    pThis->OnDrawMetafile(pDC, rc);
}
// Symbol: ?ExchangeExtent@COleControl@@QEAAHPEAVCPropExchange@@@Z
extern "C" int MS_ABI impl__ExchangeExtent_COleControl__QEAAHPEAVCPropExchange___Z(COleControl* pThis, CPropExchange* pPX)
{
    long cx = pThis->m_cxExtent, cy = pThis->m_cyExtent;
    if (!impl__PX_Long__YAHPEAVCPropExchange__PEB_WAEAJ_Z(pPX, L"_ExtentX", &cx) ||
        !impl__PX_Long__YAHPEAVCPropExchange__PEB_WAEAJ_Z(pPX, L"_ExtentY", &cy))
        return FALSE;
    if (pPX->IsLoading()) LoadExtent(pThis, cx, cy);
    return TRUE;
}

// Symbol: ?ExchangeStockProps@COleControl@@QEAAXPEAVCPropExchange@@@Z
extern "C" void MS_ABI impl__ExchangeStockProps_COleControl__QEAAXPEAVCPropExchange___Z(
    COleControl* pThis, CPropExchange* pPX)
{
    const bool loading = pPX->IsLoading();
    const LoadedWindowState state(pThis);
    const DWORD own = StockProperties(pThis);
    DWORD stored = own;
    impl__PX_ULong__YAHPEAVCPropExchange__PEB_WAEAK_Z(pPX, L"_StockProps", &stored);
    // A property that is not stored gets its default value.
    if (own & (kCaption | kText)) {
        CString text = CurrentText(pThis);
        if (stored & (kCaption | kText)) {
            if (own & kCaption)
                impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__1_Z(pPX, L"Caption", &text, L"");
            if (own & kText)
                impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__1_Z(pPX, L"Text", &text, L"");
        } else {
            text.Empty();
        }
        if (loading) pThis->SetText(text);
    }
    if (own & kForeColor) {
        const OLE_COLOR ambient = pThis->AmbientForeColor();
        if (stored & kForeColor)
            impl__PX_Color__YAHPEAVCPropExchange__PEB_WAEAKK_Z(pPX, L"ForeColor", &pThis->m_clrForeColor, ambient);
        else if (loading)
            pThis->m_clrForeColor = ambient;
    }
    if (own & kBackColor) {
        const OLE_COLOR ambient = pThis->AmbientBackColor();
        if (stored & kBackColor)
            impl__PX_Color__YAHPEAVCPropExchange__PEB_WAEAKK_Z(pPX, L"BackColor", &pThis->m_clrBackColor, ambient);
        else if (loading)
            pThis->m_clrBackColor = ambient;
    }
    if (own & kFont) {
        const Ref<IFontDisp> ambient(pThis->AmbientFont());
        bool changed = loading;
        if (stored & kFont) {
            if (!impl__PX_Font__YAHPEAVCPropExchange__PEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(pPX, L"Font", &pThis->m_font, nullptr, ambient.Get()))
                changed = false;
        } else if (loading) {
            impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&pThis->m_font, nullptr, ambient.Get());
        }
        if (changed) pThis->OnFontChanged();
    }
    if (own & kBorderStyle) {
        if (stored & kBorderStyle)
            impl__PX_Short__YAHPEAVCPropExchange__PEB_WAEAFF_Z(pPX, L"BorderStyle", &pThis->m_sBorderStyle, 0);
        else if (loading)
            pThis->m_sBorderStyle = 0;
    }
    if (own & kEnabled) {
        if (stored & kEnabled)
            impl__PX_Bool__YAHPEAVCPropExchange__PEB_WAEAHH_Z(pPX, L"Enabled", &pThis->m_bEnabled, TRUE);
        else if (loading)
            pThis->m_bEnabled = TRUE;
    }
    if (own & kAppearance) {
        if (stored & kAppearance)
            impl__PX_Short__YAHPEAVCPropExchange__PEB_WAEAFF_Z(pPX, L"Appearance", &pThis->m_sAppearance, 0);
        else if (loading)
            pThis->m_sAppearance = 0;
    }
    if (loading) state.Apply();
}
// Symbol: ?BuildSharedMenu@COleControl@@MEAAHXZ
extern "C" int MS_ABI impl__BuildSharedMenu_COleControl__MEAAHXZ(COleControl* pThis)
{
    HMENU own = pThis->m_bUIDead ? nullptr : pThis->OnGetInPlaceMenu();
    if (!own) return FALSE;
    auto* info = new UIActiveInfo;
    info->menu = ::CreateMenu();
    if (!info->menu || InPlaceFrame(pThis)->InsertMenus(info->menu, &info->widths) != S_OK) {
        if (info->menu) ::DestroyMenu(info->menu);
        delete info;
        return FALSE;
    }
    impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(info->menu, own, info->widths.width, 1, FALSE);
    info->descriptor = ::OleCreateMenuDescriptor(info->menu, &info->widths);
    pThis->m_pUIActiveInfo = info;
    return info->descriptor != nullptr;
}
// Symbol: ?DestroySharedMenu@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__DestroySharedMenu_COleControl__MEAAXXZ(COleControl* pThis)
{
    UIActiveInfo* info = MenuInfo(pThis);
    if (!info) return;
    pThis->m_pUIActiveInfo = nullptr;
    if (HMENU own = pThis->OnGetInPlaceMenu()) impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(info->menu, own, nullptr);
    if (InPlaceFrame(pThis)) InPlaceFrame(pThis)->RemoveMenus(info->menu);
    if (info->descriptor) ::OleDestroyMenuDescriptor(info->descriptor);
    ::DestroyMenu(info->menu);
    delete info;
}
// Symbol: ?ControlInfoChanged@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__ControlInfoChanged_COleControl__QEAAXXZ(COleControl* pThis)
{
    if (IOleControlSite* site = ControlSite(pThis)) site->OnControlInfoChanged();
}

// Symbol: ?DisplayError@COleControl@@UEAAXJPEB_W00I@Z
extern "C" void MS_ABI impl__DisplayError_COleControl__UEAAXJPEB_W00I_Z(
    COleControl* pThis, long /*scode*/, const wchar_t* lpszDescription,
    const wchar_t* lpszSource, const wchar_t* /*lpszHelpFile*/,
    unsigned int /*nHelpID*/)
{
    impl__PreModalDialog_COleControl__QEAAXPEAUHWND_____Z(pThis, nullptr);
    ::MessageBoxW(pThis->m_hWnd, lpszDescription, lpszSource, MB_OK | MB_ICONEXCLAMATION);
    impl__PostModalDialog_COleControl__QEAAXPEAUHWND_____Z(pThis, nullptr);
}
// Symbol: ?CreateTracker@COleControl@@IEAAXHH@Z
extern "C" void MS_ABI impl__CreateTracker_COleControl__IEAAXHH_Z(
    COleControl* pThis, int nSize, int bEnableResize)
{
    impl__CreateTracker_COleControl__IEAAXHHPEBUtagRECT___Z(pThis, nSize, bEnableResize, nullptr);
}
// COleControl::CreateTracker draws the UI-active border: grab handles outside
// the control and/or a hatched border. The control's clip rectangle is kept
// next to the tracker so that DestroyTracker can restore it. Both change the
// window's size, hence the OnSetObjectRects calls.
// Symbol: ?CreateTracker@COleControl@@IEAAXHHPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__CreateTracker_COleControl__IEAAXHHPEBUtagRECT___Z(
    COleControl* pThis, int bHandles, int bHatching, const RECT* lpRect)
{
    if (pThis->m_pRectTracker) return;
    CRect rect;
    ::SetRect(rect, 0, 0, pThis->m_rcPos.Width(), pThis->m_rcPos.Height());
    const UINT style = (bHandles ? kResizeOutside : 0) | (bHatching ? kHatchedBorder : 0);
    auto* tracker = static_cast<ControlTracker*>(::operator new(sizeof(ControlTracker)));
    impl___0CRectTracker__QEAA_PEBUtagRECT__I_Z(tracker, rect, style);
    tracker->clip = lpRect ? CRect(*lpRect) : CRect(0, 0, 0, 0);
    pThis->m_pRectTracker = tracker;
    const CRect clip(lpRect ? *lpRect : ToRect(pThis->m_rcPos));
    pThis->OnSetObjectRects(pThis->m_rcPos, clip);
}
// Symbol: ?DestroyTracker@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__DestroyTracker_COleControl__IEAAXXZ(COleControl* pThis)
{
    ControlTracker* tracker = Tracker(pThis);
    if (!tracker) return;
    const CRect clip(tracker->clip);
    pThis->m_pRectTracker = nullptr;
    impl___1CRectTracker__UEAA_XZ(tracker);
    ::operator delete(tracker);
    pThis->OnSetObjectRects(pThis->m_rcPos, clip);
}

// Symbol: ?GetConnectionMap@COleControl@@MEBAPEBUAFX_CONNECTIONMAP@@XZ
extern "C" const void* MS_ABI impl__GetConnectionMap_COleControl__MEBAPEBUAFX_CONNECTIONMAP__XZ(
    const COleControl* /*pThis*/)
{
    return &kConnectionMap;
}
// Symbol: ?GetConnectionHook@COleControl@@MEAAPEAUIConnectionPoint@@AEBU_GUID@@@Z
extern "C" IConnectionPoint* MS_ABI
impl__GetConnectionHook_COleControl__MEAAPEAUIConnectionPoint__AEBU_GUID___Z(
    COleControl* pThis, const GUID& iid)
{
    return pThis->m_piidEvents && iid == *pThis->m_piidEvents ? Interface(pThis->m_xEventConnPt) : nullptr;
}
// COleControl::KeyDown and KeyUp fire the stock event when the control's event
// map has it. The container may change or clear the character; whatever is left
// is reported to OnKeyDownEvent / OnKeyUpEvent.
// Symbol: ?KeyDown@COleControl@@IEAAXPEAG@Z
extern "C" void MS_ABI impl__KeyDown_COleControl__IEAAXPEAG_Z(
    COleControl* pThis, unsigned short* pnChar)
{
    if (!(StockEvents(pThis) & kKeyDown)) return;
    const short shift = GetShiftState();
    pThis->FireKeyDown(pnChar, shift);
    if (*pnChar) pThis->OnKeyDownEvent(*pnChar, shift);
}
// Symbol: ?KeyUp@COleControl@@IEAAXPEAG@Z
extern "C" void MS_ABI impl__KeyUp_COleControl__IEAAXPEAG_Z(
    COleControl* pThis, unsigned short* pnChar)
{
    if (!(StockEvents(pThis) & kKeyUp)) return;
    const short shift = GetShiftState();
    pThis->FireKeyUp(pnChar, shift);
    if (*pnChar) pThis->OnKeyUpEvent(*pnChar, shift);
}
// COleControl::OnChar fires KeyPress, reports the resulting character to
// OnKeyPressEvent and passes it on to the default window procedure. A
// character the container cleared goes no further.
// Symbol: ?OnChar@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnChar_COleControl__IEAAXIII_Z(
    COleControl* pThis, unsigned int nChar, unsigned int nRepCnt,
    unsigned int nFlags)
{
    USHORT character = static_cast<USHORT>(nChar);
    if (StockEvents(pThis) & kKeyPress) {
        pThis->FireKeyPress(&character);
        if (character) pThis->OnKeyPressEvent(character);
    }
    if (character) pThis->DefWindowProcW(WM_CHAR, character, MAKELONG(nRepCnt, nFlags));
}
// COleControl::OnClick fires the Click event if the control has it.
// Symbol: ?OnClick@COleControl@@UEAAXG@Z
extern "C" void MS_ABI impl__OnClick_COleControl__UEAAXG_Z(
    COleControl* pThis, unsigned short /*nButton*/)
{
    if (pThis && (StockEvents(pThis) & kClick)) pThis->FireClick();
}
// Shared WM_xBUTTONDOWN handling: the left button takes the focus, the stock
// events are fired, and the message continues to the default handler unless an
// event handler destroyed or replaced the window.
// Symbol: ?OnButtonDown@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int nShiftState,
    unsigned long long pt)
{
    if (nButton == MK_LBUTTON)
        impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(pThis);
    HWND window = pThis->m_hWnd;
    impl__ButtonDown_COleControl__IEAAXGIVCPoint___Z(pThis, nButton, nShiftState, pt);
    if (window == pThis->m_hWnd) impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnButtonDblClk@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__OnButtonDblClk_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int nShiftState,
    unsigned long long pt)
{
    HWND window = pThis->m_hWnd;
    impl__ButtonDblClk_COleControl__IEAAXGIVCPoint___Z(pThis, nButton, nShiftState, pt);
    if (window == pThis->m_hWnd) impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Shared WM_xBUTTONUP handling. The default handler runs first; the release
// that ends a click on an inactive control then completes its UI activation,
// provided the focus is still inside the control.
// Symbol: ?OnButtonUp@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int nShiftState,
    unsigned long long pt)
{
    HWND window = pThis->m_hWnd;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (window != pThis->m_hWnd) return;
    impl__ButtonUp_COleControl__IEAAXGIVCPoint___Z(pThis, nButton, nShiftState, pt);
    if (!pThis->m_bPendingUIActivation || pThis->m_bUIActive) return;
    pThis->m_bPendingUIActivation = FALSE;
    HWND focus = ::GetFocus();
    const bool focused = pThis->m_bInPlaceSiteWndless ? impl__GetFocus_COleControl__QEAAPEAVCWnd__XZ(pThis) == pThis
        : focus && (focus == pThis->m_hWnd || ::IsChild(pThis->m_hWnd, focus));
    if (focused && pThis->m_bInPlaceActive) pThis->OnActivateInPlace(TRUE, nullptr);
}
// Symbol: ?OnCancelMode@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_COleControl__IEAAXXZ(COleControl* pThis)
{
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (pThis->m_iButtonState) {
        pThis->m_iButtonState = 0;
        pThis->m_iDblClkState = 0;
        pThis->ReleaseCapture();
    }
}
// Symbol: ?OnAppearanceChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnAppearanceChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (pThis->m_hWnd) ToggleFrameStyle(pThis->m_hWnd, GWL_EXSTYLE, WS_EX_CLIENTEDGE);
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
}
// Symbol: ?OnBackColorChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnBackColorChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
}
// Symbol: ?OnBorderStyleChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnBorderStyleChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (pThis->m_hWnd) ToggleFrameStyle(pThis->m_hWnd, GWL_STYLE, WS_BORDER);
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
}
// Symbol: ?OnEnabledChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnEnabledChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
}
// Symbol: ?OnForeColorChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnForeColorChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
}
// COleControl::OnFontChanged. A subclassed control whose dispatch map has the
// stock Font property is given the new font with WM_SETFONT. The control locks
// the HFONT it hands out (m_hFontPrev) until it is replaced.
// Symbol: ?OnFontChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnFontChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (pThis->m_hWnd && pThis->IsSubclassedControl() && (StockProperties(pThis) & kFont)) {
        // The window keeps using the font, so it stays locked until it is replaced.
        IFont* font = ControlFont(pThis);
        HFONT handle = nullptr;
        if (font && SUCCEEDED(font->get_hFont(&handle))) font->AddRefHfont(handle);
        ::SendMessageW(pThis->m_hWnd, WM_SETFONT, reinterpret_cast<WPARAM>(handle), TRUE);
        if (pThis->m_hFontPrev && font) font->ReleaseHfont(pThis->m_hFontPrev);
        pThis->m_hFontPrev = handle;
    }
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
}
// COleControl::OnDoVerb runs the ON_OLEVERB / ON_STDOLEVERB handlers in the
// control's message map; FALSE leaves the verb to the standard handling.
// Symbol: ?OnDoVerb@COleControl@@UEAAHJPEAUtagMSG@@PEAUHWND__@@PEBUtagRECT@@@Z
extern "C" int MS_ABI impl__OnDoVerb_COleControl__UEAAHJPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z(
    COleControl* pThis, long iVerb, MSG* lpmsg, HWND hwndParent, const RECT* lpRect)
{
    return pThis && pThis->DoOleVerb(iVerb, lpmsg, hwndParent, lpRect);
}
// Symbol: ?OnEnumVerbs@COleControl@@UEAAHPEAPEAUIEnumOLEVERB@@@Z
extern "C" int MS_ABI impl__OnEnumVerbs_COleControl__UEAAHPEAPEAUIEnumOLEVERB___Z(
    COleControl* pThis, void** ppEnumOleVerb)
{
    return pThis && pThis->EnumOleVerbs(reinterpret_cast<IEnumOLEVERB**>(ppEnumOleVerb));
}
// COleControl::OnEdit UI-activates the control at lpRect.
// Symbol: ?OnEdit@COleControl@@UEAAHPEAUtagMSG@@PEAUHWND__@@PEBUtagRECT@@@Z
extern "C" int MS_ABI impl__OnEdit_COleControl__UEAAHPEAUtagMSG__PEAUHWND____PEBUtagRECT___Z(
    COleControl* pThis, MSG* lpmsg, HWND /*hwndParent*/, const RECT* lpRect)
{
    pThis->m_rcPos = lpRect ? CRect(*lpRect) : CRect(0, 0, 0, 0);
    return SUCCEEDED(pThis->OnActivateInPlace(TRUE, lpmsg));
}
// Symbol: ?OnDrawMetafile@COleControl@@UEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawMetafile_COleControl__UEAAXPEAVCDC__AEBVCRect___Z(
    COleControl* pThis, CDC* pDC, const CRect& rcBounds)
{
    pThis->OnDraw(pDC, rcBounds, rcBounds);
}
// Symbol: ?OnEraseBkgnd@COleControl@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_COleControl__IEAAHPEAVCDC___Z(COleControl* pThis, CDC*)
{
    return pThis->IsSubclassedControl() ? static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis)) : TRUE;
}
// Symbol: ?OnCreate@COleControl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_COleControl__IEAAHPEAUtagCREATESTRUCTW___Z(COleControl* pThis, CREATESTRUCTW*)
{
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}
// COleControl::OnDestroy takes the stock font back from a subclassed control
// and unlocks it, then lets CWnd finish.
// Symbol: ?OnDestroy@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_COleControl__IEAAXXZ(COleControl* pThis)
{
    if (pThis->m_hFontPrev) {
        ::SendMessageW(pThis->m_hWnd, WM_SETFONT, 0, FALSE);
        if (IFont* font = ControlFont(pThis)) font->ReleaseHfont(pThis->m_hFontPrev);
        pThis->m_hFontPrev = nullptr;
    }
    impl__OnDestroy_CWnd__IEAAXXZ(pThis);
}
// COleControl::OnFinalRelease destroys the window, drops every interface the
// control still holds and deletes it. The flag stops the releases made here
// from ending up in a second call.
// Symbol: ?OnFinalRelease@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__OnFinalRelease_COleControl__MEAAXXZ(COleControl* pThis)
{
    // Releasing the interfaces below must not end up here again.
    if (pThis->m_bFinalReleaseCalled) return;
    pThis->m_bFinalReleaseCalled = TRUE;
    ReleaseInterfaces(pThis);
    pThis->DestroyWindow();
    delete pThis;
}
// COleControl::OnFrameClose, called while the open (not in-place) frame window
// closes. The control's window is hidden and taken out of the dying frame so
// that it can be shown again later; the object is then closed, which saves it
// if it is dirty, and the container is told.
// Symbol: ?OnFrameClose@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__OnFrameClose_COleControl__MEAAXXZ(COleControl* pThis)
{
    // The window of the control survives the frame.
    if (HWND window = impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(pThis)->m_hWnd) {
        ::ShowWindow(window, SW_HIDE);
        ::SetParent(window, nullptr);
    }
    pThis->m_pWndOpenFrame = nullptr;
    pThis->m_bOpen = FALSE;
    OleObjectPart(pThis)->Close(OLECLOSE_SAVEIFDIRTY);
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kHideWindow);
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kClosed);
}
// Symbol: ?OnEnterIdle@COleControl@@IEAAXIPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnEnterIdle_COleControl__IEAAXIPEAVCWnd___Z(
    COleControl* pThis, unsigned int nIdle, CWnd* /*pWnd*/)
{
    if (nIdle != MSGF_MENU || pThis->m_nIDTracking == pThis->m_nIDLastMessage) return;
    pThis->SendMessageW(kSetMessageString, pThis->m_nIDTracking, 0);
}
// COleControl::OnActivateInPlace — the in-place activation handshake of the OLE
// documentation, with the extended and windowless sites used when
// GetControlFlags asks for them (noFlickerActivate / windowlessActivate) and
// the container supports them.
// Symbol: ?OnActivateInPlace@COleControl@@MEAAJHPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__OnActivateInPlace_COleControl__MEAAJHPEAUtagMSG___Z(
    COleControl* pThis, int bUIActivate, MSG* pMsg)
{
    if (pThis->m_bOpen) {
        if (pThis->m_pWndOpenFrame) ::SetActiveWindow(pThis->m_pWndOpenFrame->m_hWnd);
        impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kShowWindow);
        return S_OK;
    }
    if (!pThis->m_pClientSite) return E_UNEXPECTED;
    const bool found = FindInPlaceSite(pThis);
    if (pThis->m_bInPlaceActive && (!bUIActivate || pThis->m_bUIActive)) {
        HWND window = impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(pThis)->m_hWnd;
        if (window && !pThis->m_bInPlaceSiteWndless) ::ShowWindow(window, SW_SHOWNA);
        pThis->OnSetObjectRects(pThis->m_rcPos, nullptr);
        return S_OK;
    }
    if (!found) return E_FAIL;
    // The answers of the container are only valid for this activation.
    if (pThis->m_bInPlaceSiteWndless &&
        static_cast<IOleInPlaceSiteWindowless*>(pThis->m_pInPlaceSiteWndless)->CanWindowlessActivate() != S_OK)
        pThis->m_bInPlaceSiteWndless = FALSE;
    IOleInPlaceSite* site = InPlaceSite(pThis);
    if (site->CanInPlaceActivate() != S_OK) return pThis->OnOpen(FALSE, pMsg);

    if (!pThis->m_bInPlaceActive) {
        if (pThis->m_bInPlaceSiteEx) {
            BOOL noRedraw = FALSE;
            InPlaceSiteEx(pThis)->OnInPlaceActivateEx(&noRedraw, pThis->m_bInPlaceSiteWndless ? ACTIVATE_WINDOWLESS : 0);
            if (pThis->GetControlFlags() & kNoFlickerActivate) pThis->m_bNoRedraw = noRedraw != FALSE;
        } else {
            site->OnInPlaceActivate();
        }
    }

    HWND parent = nullptr;
    RECT clip{};
    ReleaseMember<IOleInPlaceFrame>(pThis->m_pInPlaceFrame);
    ReleaseMember<IOleInPlaceUIWindow>(pThis->m_pInPlaceDoc);
    pThis->m_frameInfo.cb = sizeof(OLEINPLACEFRAMEINFO);
    IOleInPlaceFrame* frame = nullptr;
    IOleInPlaceUIWindow* document = nullptr;
    HRESULT result = site->GetWindow(&parent);
    if (SUCCEEDED(result)) result = site->GetWindowContext(&frame, &document, pThis->m_rcPos, &clip, &pThis->m_frameInfo);
    pThis->m_pInPlaceFrame = frame;
    pThis->m_pInPlaceDoc = document;
    const RECT visible = Intersection(ToRect(pThis->m_rcPos), clip);
    if (!pThis->m_bInPlaceSiteWndless) pThis->m_ptOffset = HiddenPart(ToRect(pThis->m_rcPos), visible);
    if (SUCCEEDED(result) && !pThis->m_bInPlaceSiteWndless &&
        !pThis->CreateControlWindow(parent, CRect(pThis->m_rcPos), &visible))
        result = E_FAIL;
    if (FAILED(result)) {
        ReleaseMember<IOleInPlaceFrame>(pThis->m_pInPlaceFrame);
        ReleaseMember<IOleInPlaceUIWindow>(pThis->m_pInPlaceDoc);
        return result;
    }
    pThis->m_bInPlaceActive = TRUE;

    if (bUIActivate && !pThis->m_bUIActive) {
        // The container may refuse; it is then told that the attempt is over.
        if (IOleInPlaceSiteEx* extended = InPlaceSiteEx(pThis); extended && extended->RequestUIActivate() != S_OK)
            site->OnUIDeactivate(FALSE);
        if (SUCCEEDED(site->OnUIActivate())) {
            ActivateUI(pThis, clip);
            if (bUIActivate != OLEIVERB_SHOW) impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(pThis);   // see IOleObject::DoVerb
        }
    }
    if (pMsg) impl__ForwardActivationMsg_COleControl__IEAAXPEAUtagMSG___Z(pThis, pMsg);
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kShowObject);
    return S_OK;
}
// Symbol: ?OnEventAdvise@COleControl@@UEAAXH@Z
extern "C" void MS_ABI impl__OnEventAdvise_COleControl__UEAAXH_Z(
    COleControl* /*pThis*/, int /*fAdvise*/)
{
}
// Symbol: ?OnFreezeEvents@COleControl@@UEAAXH@Z
extern "C" void MS_ABI impl__OnFreezeEvents_COleControl__UEAAXH_Z(
    COleControl* /*pThis*/, int /*bFreeze*/)
{
}
// CDataPathProperty as declared in afxctl.h: m_pControl is its first member.
namespace {
struct CtlDataPathProperty {
    BYTE asyncMonikerFile[0x60];
    COleControl* control;
    CString path;
};
}
// COleControl::Load resets a data path property to a new path and starts
// loading it on behalf of this control.
// Symbol: ?Load@COleControl@@QEAAXPEB_WAEAVCDataPathProperty@@@Z
extern "C" void MS_ABI impl__Load_COleControl__QEAAXPEB_WAEAVCDataPathProperty___Z(
    COleControl* pThis, const wchar_t* lpszPath, void* pProp)
{
    auto* property = reinterpret_cast<DataPathProperty*>(pProp);
    property->control = pThis;
    openmfc::detail::Virtual<kOpenPathSlot>(impl__Open_CDataPathProperty__UEAAHPEB_WPEAVCFileException___Z)(pProp, lpszPath, nullptr);
}

namespace {
IPersistStorage* CtlDefPersistStorage(COleControl* control)
{ REWRITE; }
void CtlResetPersistence(COleControl* control)
{ REWRITE; }
void CtlFinishLoad(COleControl* control)
{ REWRITE; }
HRESULT CtlExceptionResult(CException* error)
{ REWRITE; }
// CArchive's native destructor flushes. Keep that flush inside the persistence
// exception boundary even though our C++ CArchive destructor is noexcept.
class CtlPersistenceArchive : public CArchive {
public:
    CtlPersistenceArchive(CFile* file, UINT mode) : CArchive(file, mode) {}
    ~CtlPersistenceArchive() noexcept(false)
    {
        try { if (GetFile()) Close(); }
        catch (...) { Abort(); throw; }
    }
};
struct CtlArchiveStream {
    void* vptr;
    CArchive* archive;
    explicit CtlArchiveStream(CArchive* ar) { impl___0CArchiveStream__QEAA_PEAVCArchive___Z(this, ar); }
    IStream* Get(CArchive* ar)
    { REWRITE; }
};
static_assert(sizeof(CtlArchiveStream) == 0x10, "retail CArchiveStream");
struct CtlBagExchange {
    alignas(void*) BYTE storage[0x30];
    CtlBagExchange(IPropertyBag* bag, IErrorLog* log, BOOL loading, BOOL saveAll)
    { impl___0CPropbagPropExchange__QEAA_PEAUIPropertyBag__PEAUIErrorLog__HH_Z(storage, bag, log, loading, saveAll); }
    ~CtlBagExchange() { impl___1CPropbagPropExchange__UEAA_XZ(storage); }
    CPropExchange* Get() { return reinterpret_cast<CPropExchange*>(storage); }
};
}

// Symbol: ?LoadState@COleControl@@IEAAJPEAUIStream@@@Z
extern "C" long MS_ABI impl__LoadState_COleControl__IEAAJPEAUIStream___Z(COleControl* pThis, IStream* stream)
{
    return LoadWith(pThis, [=] {
        UseArchive(stream, CArchive::load, [=](CArchive& archive) { pThis->Serialize(archive); });
    });
}
// Symbol: ?LockInPlaceActive@COleControl@@QEAAHH@Z
extern "C" int MS_ABI impl__LockInPlaceActive_COleControl__QEAAHH_Z(
    COleControl* pThis, int bLock)
{
    IOleControlSite* site = ControlSite(pThis);
    return site && SUCCEEDED(site->LockInPlaceActive(bLock));
}
// Symbol: ?GetClientSite@COleControl@@QEAAPEAUIOleClientSite@@XZ
extern "C" IOleClientSite* MS_ABI impl__GetClientSite_COleControl__QEAAPEAUIOleClientSite__XZ(
    COleControl* pThis)
{
    return pThis->m_pClientSite;
}
// Symbol: ?IsModified@COleControl@@QEAAHXZ
extern "C" int MS_ABI impl__IsModified_COleControl__QEAAHXZ(COleControl* pThis)
{
    return pThis->m_bModified;
}
// Symbol: ?GetActivationPolicy@COleControl@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetActivationPolicy_COleControl__UEAAKXZ(
    COleControl* /*pThis*/)
{
    return 0;
}
// Symbol: ?GetRectInContainer@COleControl@@QEAAHPEAUtagRECT@@@Z
extern "C" int MS_ABI impl__GetRectInContainer_COleControl__QEAAHPEAUtagRECT___Z(
    COleControl* pThis, RECT* lpRect)
{
    if (!pThis->m_bInPlaceActive) return FALSE;
    ::CopyRect(lpRect, pThis->m_rcPos);
    return TRUE;
}
// Symbol: ?GetAmbientDispatchDriver@COleControl@@IEAAPEAVCOleDispatchDriver@@XZ
extern "C" COleDispatchDriver* MS_ABI
impl__GetAmbientDispatchDriver_COleControl__IEAAPEAVCOleDispatchDriver__XZ(COleControl* pThis)
{
    return &pThis->m_ambientDispDriver;
}
// Symbol: ?EnableSimpleFrame@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__EnableSimpleFrame_COleControl__QEAAXXZ(COleControl* pThis)
{
    pThis->m_bSimpleFrame = TRUE;
}
// Symbol: ?IsInvokeAllowed@COleControl@@MEAAHJ@Z
extern "C" int MS_ABI impl__IsInvokeAllowed_COleControl__MEAAHJ_Z(
    COleControl* pThis, long /*dispid*/)
{
    return pThis->m_bInitialized;
}
// Symbol: ?GetOuterWindow@COleControl@@IEBAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(
    const COleControl* pThis)
{
    return pThis->m_pReflect ? pThis->m_pReflect : const_cast<COleControl*>(pThis);
}
// Symbol: ?InternalGetFont@COleControl@@QEAAAEAVCFontHolder@@XZ
extern "C" CFontHolder* MS_ABI impl__InternalGetFont_COleControl__QEAAAEAVCFontHolder__XZ(
    COleControl* pThis)
{
    return &pThis->m_font;
}
// Symbol: ?GetWindowlessDropTarget@COleControl@@UEAAPEAUIDropTarget@@XZ
extern "C" void* MS_ABI impl__GetWindowlessDropTarget_COleControl__UEAAPEAUIDropTarget__XZ(
    COleControl* /*pThis*/)
{
    return nullptr;
}
// Symbol: ?OnCreateAggregates@COleControl@@MEAAHXZ
extern "C" int MS_ABI impl__OnCreateAggregates_COleControl__MEAAHXZ(COleControl* /*pThis*/)
{
    return TRUE;
}
// Symbol: ?GetPropPageIDs@COleControl@@MEAAPEAU_GUID@@AEAK@Z
extern "C" GUID* MS_ABI impl__GetPropPageIDs_COleControl__MEAAPEAU_GUID__AEAK_Z(
    COleControl* /*pThis*/, DWORD* pcPages)
{
    *pcPages = 0;
    return nullptr;
}
namespace {
const GUID kCtlPropertySets[2] = {
    {0xfb8f0821,0x0164,0x101b,{0x84,0xed,0x08,0x00,0x2b,0x2e,0xc7,0x13}},
    {0xfb8f0822,0x0164,0x101b,{0x84,0xed,0x08,0x00,0x2b,0x2e,0xc7,0x13}}
};
CLIPFORMAT CtlPropertySetFormat(unsigned index)
{ REWRITE; }
BOOL CtlPropertySetId(CLIPFORMAT format, GUID* id)
{ REWRITE; }
}
// Symbol: ??0CControlDataSource@COleControl@@QEAA@PEAV1@@Z
extern "C" void* MS_ABI impl___0CControlDataSource_COleControl__QEAA_PEAV1__Z(void* pThis, void* pContainer)
{
    return new (pThis) COleControl::CControlDataSource(static_cast<COleControl*>(pContainer));
}
// Symbol: ?GetDataSource@COleControl@@IEAAPEAVCControlDataSource@1@XZ
extern "C" COleControl::CControlDataSource* MS_ABI impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(COleControl* control)
{
    if (!control->m_pDataSource) {
        control->m_pDataSource = new COleControl::CControlDataSource(control);
        control->SetInitialDataFormats();
    }
    return static_cast<COleControl::CControlDataSource*>(control->m_pDataSource);
}
// Symbol: ?OnRenderData@CControlDataSource@COleControl@@MEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__OnRenderData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void* pThis, FORMATETC* format, STGMEDIUM* medium)
{
    auto* source = static_cast<COleControl::CControlDataSource*>(pThis);
    return source->m_pCtrl->OnRenderData(format, medium) ||
           impl__OnRenderData_COleDataSource__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(source, format, medium);
}
// Symbol: ?OnRenderFileData@CControlDataSource@COleControl@@MEAAHPEAUtagFORMATETC@@PEAVCFile@@@Z
extern "C" int MS_ABI impl__OnRenderFileData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAVCFile___Z(void* pThis, FORMATETC* format, CFile* file)
{
    return static_cast<COleControl::CControlDataSource*>(pThis)->m_pCtrl->OnRenderFileData(format, file);
}
// Symbol: ?OnRenderGlobalData@CControlDataSource@COleControl@@MEAAHPEAUtagFORMATETC@@PEAPEAX@Z
extern "C" int MS_ABI impl__OnRenderGlobalData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAPEAX_Z(void* pThis, FORMATETC* format, void** global)
{
    return static_cast<COleControl::CControlDataSource*>(pThis)->m_pCtrl->OnRenderGlobalData(format, global);
}
// Symbol: ?OnSetData@CControlDataSource@COleControl@@MEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" int MS_ABI impl__OnSetData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(void* pThis, FORMATETC* format, STGMEDIUM* medium, int release)
{
    return static_cast<COleControl::CControlDataSource*>(pThis)->m_pCtrl->OnSetData(format, medium, release);
}
static_assert(sizeof(COleControl::CControlDataSource) == 0x68, "retail control data source size");
static_assert(offsetof(COleControl::CControlDataSource, m_pCtrl) == 0x60, "retail data source owner");
COleControl::CControlDataSource::CControlDataSource(COleControl* control) : m_pCtrl(control)
{
}
BOOL COleControl::CControlDataSource::OnRenderGlobalData(FORMATETC* f, HGLOBAL* g)
{
    return impl__OnRenderGlobalData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAPEAX_Z(this, f, g);
}
BOOL COleControl::CControlDataSource::OnRenderFileData(FORMATETC* f, CFile* file)
{
    return impl__OnRenderFileData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAVCFile___Z(this, f, file);
}
BOOL COleControl::CControlDataSource::OnRenderData(FORMATETC* f, STGMEDIUM* medium)
{
    return impl__OnRenderData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, f, medium);
}
BOOL COleControl::CControlDataSource::OnSetData(FORMATETC* f, STGMEDIUM* medium, BOOL release)
{
    return impl__OnSetData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(this, f, medium, release);
}
static void CtlInstallInterfaceParts(COleControl* control);
COleControl::COleControl() {
    m_piidPrimary = &IID_IDispatch;
    m_piidEvents = &IID_IDispatch;
    m_dwVersionLoaded = 0;
    m_cEventsFrozen = 0;
    m_pWndOpenFrame = nullptr;
    m_rcPos = m_rcBounds = CRect(0, 0, 0, 0);
    m_ptOffset = CPoint(0, 0);
    // Until the container or the state says something else.
    const SIZE extent = PixelToHimetric(100, 50);
    m_cxExtent = extent.cx;
    m_cyExtent = extent.cy;
    m_pReflect = nullptr;
    m_nIDTracking = m_nIDLastMessage = 0;

    m_bAutoMenuEnable = TRUE;
    m_bFinalReleaseCalled = FALSE;
    m_bModified = TRUE;
    m_bCountOnAmbients = FALSE;
    m_iButtonState = m_iDblClkState = 0;
    m_bInPlaceActive = m_bUIActive = m_bPendingUIActivation = m_bOpen = FALSE;
    m_bChangingExtent = m_bConvertVBX = m_bSimpleFrame = m_bUIDead = m_bInitialized = FALSE;
    m_bAutoClip = m_bMsgReflect = FALSE;
    m_bInPlaceSiteEx = m_bInPlaceSiteWndless = FALSE;
    m_bNoRedraw = m_bOptimizedDraw = FALSE;

    m_clrBackColor = m_clrForeColor = 0;
    m_hFontPrev = nullptr;
    m_sAppearance = m_sBorderStyle = 0;
    m_bEnabled = TRUE;
    m_lReadyState = READYSTATE_COMPLETE;

    m_pUIActiveInfo = nullptr;
    m_pDefIUnknown = nullptr;
    m_pAdviseInfo = nullptr;
    m_pDefIPersistStorage = m_pDefIViewObject = m_pDefIOleCache = nullptr;
    m_pClientSite = nullptr;
    m_pInPlaceSite = nullptr;
    m_pControlSite = nullptr;
    m_pOleAdviseHolder = nullptr;
    m_pDataAdviseHolder = nullptr;
    m_pSimpleFrameSite = nullptr;
    m_pInPlaceFrame = nullptr;
    m_frameInfo = {};
    m_pInPlaceDoc = nullptr;
    m_pDataSource = nullptr;
    m_bDataPathPropertiesLoaded = TRUE;
    m_dwDataPathVersionToReport = 0;

    CtlInstallInterfaceParts(this);
    ConstructConnectionPoint(this, m_xEventConnPt, EventPointClass());
    ConstructConnectionPoint(this, m_xPropConnPt, PropertyPointClass());
    impl___0CFontHolder__QEAA_PEAUIPropertyNotifySink___Z(&m_font, Part<IPropertyNotifySink>(m_xFontNotification));
    impl__EnableAutomation_CCmdTarget__QEAAXXZ(this);
    impl__EnableConnections_CCmdTarget__QEAAXXZ(this);
    impl__EnableAggregation_CCmdTarget__QEAAXXZ(this);
}
COleControl::~COleControl() {
    if (m_hWnd) DestroyWindow();
    if (CWnd* reflector = m_pReflect) {
        reflector->DestroyWindow();   // deletes itself and reports back
        m_pReflect = nullptr;
    }
    CloseEmptyParkingWindow();
    if (m_bOpen) {
        if (CWnd* frame = m_pWndOpenFrame) {
            m_pWndOpenFrame = nullptr;
            m_bOpen = FALSE;
            frame->DestroyWindow();
        }
    } else if (ControlTracker* tracker = Tracker(this)) {
        impl___1CRectTracker__UEAA_XZ(tracker);
        ::operator delete(tracker);
        m_pRectTracker = nullptr;
    }
    if (UIActiveInfo* info = MenuInfo(this)) {
        if (info->descriptor) ::OleDestroyMenuDescriptor(info->descriptor);
        if (info->menu) ::DestroyMenu(info->menu);
        delete info;
        m_pUIActiveInfo = nullptr;
    }
    ReleaseInterfaces(this);
    delete static_cast<CControlDataSource*>(std::exchange(m_pDataSource, nullptr));
    impl___1CFontHolder__QEAA_XZ(&m_font);
    impl___1CConnectionPoint__UEAA_XZ(&m_xPropConnPt);
    impl___1CConnectionPoint__UEAA_XZ(&m_xEventConnPt);
}
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(COleControlContainer*,CWnd*,const GUID*,const wchar_t*,DWORD,const RECT*,UINT,CFile*,int,wchar_t*,COleControlSite**);
BOOL COleControl::CreateControl(REFCLSID clsid, const wchar_t* lpszWindowName,
                                 DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                                 UINT nID, CFile* pPersist, BOOL bStorage, BSTR bstrLicKey) {
    if (!pParentWnd || !pParentWnd->InitControlContainer(FALSE)) return FALSE;
    return impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
        pParentWnd->m_pCtrlCont, this, &clsid, lpszWindowName, dwStyle, &rect, nID, pPersist, bStorage, bstrLicKey, nullptr);
}
BOOL COleControl::CreateControl(const wchar_t* lpszProgID, const wchar_t* lpszWindowName,
                                 DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                                 UINT nID, CFile* pPersist, BOOL bStorage, BSTR bstrLicKey) {
    CLSID clsid;
    return lpszProgID &&
           SUCCEEDED(*lpszProgID == L'{' ? ::CLSIDFromString(lpszProgID, &clsid) : ::CLSIDFromProgID(lpszProgID, &clsid)) &&
           CreateControl(clsid, lpszWindowName, dwStyle, rect, pParentWnd, nID, pPersist, bStorage, bstrLicKey);
}
BOOL COleControl::GetLicenseKey(DWORD dwReserved, BSTR* pbstrKey) {
    if (!pbstrKey) return FALSE;
    CLSID clsid = CLSID_NULL;
    *pbstrKey = SUCCEEDED(GetClassID(&clsid)) ? GetLicenseKey(clsid) : nullptr;
    return *pbstrKey != nullptr;
}
BSTR COleControl::GetLicenseKey(REFCLSID clsid) {
    return AllocateLicenseBstr(FindFactoryLicense(clsid));
}
void COleControl::Serialize(CArchive& ar) {
    CWnd::Serialize(ar);
    ArchiveExchange exchange(ar);
    DoPropExchange(&exchange);
}
BOOL COleControl::DoPropExchange(CPropExchange* pPX) {
    impl__ExchangeExtent_COleControl__QEAAHPEAVCPropExchange___Z(this, pPX);
    impl__ExchangeStockProps_COleControl__QEAAXPEAVCPropExchange___Z(this, pPX);
    return TRUE;
}
BOOL COleControl::GetAmbientProperty(DISPID dwDispid, VARTYPE vtProp, void* pvProp) {
    VARIANT value;
    ::VariantInit(&value);
    if (!ambientCache.Get(dwDispid, value)) {
        IDispatch* site = m_ambientDispDriver.GetIDispatch();
        if (!site) return FALSE;
        DISPPARAMS none{};
        EXCEPINFO error{};
        UINT argument = 0;
        const HRESULT result = site->Invoke(dwDispid, IID_NULL, 0, DISPATCH_PROPERTYGET, &none, &value, &error, &argument);
        if (FAILED(result)) {
            if (error.pfnDeferredFillIn) error.pfnDeferredFillIn(&error);
            ::SysFreeString(error.bstrSource);
            ::SysFreeString(error.bstrDescription);
            ::SysFreeString(error.bstrHelpFile);
            return FALSE;
        }
    }
    const bool converted = ConvertProperty(value, vtProp, pvProp);
    ::VariantClear(&value);
    return converted;
}
void COleControl::FireEvent(DISPID dispId, BYTE* pbParams, ...) {
    va_list arguments;
    va_start(arguments, pbParams);
    FireEventV(dispId, pbParams, arguments);
    va_end(arguments);
}
// Fires an event at every sink connected to the control's event connection
// point. pbParams uses the VTS_ codes of afxdisp.h.
void COleControl::FireEventV(DISPID dispId, BYTE* pbParams, va_list argList) {
    ForEachConnection(&m_xEventConnPt, [&](IUnknown* sink) {
        // Read again for every sink, because a sink can change what a pointer
        // argument points to.
        va_list list;
        va_copy(list, argList);
        EventArguments arguments;
        arguments.Read(pbParams, list);
        va_end(list);
        arguments.Fire(static_cast<IDispatch*>(sink), dispId);
        return true;
    });
}
BOOL COleControl::IsOptimizedDraw() const {
    return m_bOptimizedDraw;
}
void COleControl::SetInitialSize(int cx, int cy) {
    const SIZE extent = PixelToHimetric(cx, cy);
    m_cxExtent = extent.cx;
    m_cyExtent = extent.cy;
}
void COleControl::OnDraw(CDC* pDC, const CRect& rcBounds, const CRect& rcInvalid) {
    ::FillRect(pDC->m_hDC, rcBounds, static_cast<HBRUSH>(::GetStockObject(WHITE_BRUSH)));
    (void)rcInvalid;
}
BOOL COleControl::VerifyUserLicense() { return TRUE; }
BOOL COleControl::VerifyLicenseKey(BSTR bstrKey) {
    BSTR own = nullptr;
    if (!GetLicenseKey(0, &own)) return FALSE;
    const bool same = bstrKey && !::wcscmp(own, bstrKey);
    ::SysFreeString(own);
    return same;
}
BOOL COleControl::SetLicenseKey(const wchar_t* lpszLicenseKey) {
    BSTR key = ::SysAllocString(lpszLicenseKey);
    const BOOL valid = VerifyLicenseKey(key);
    ::SysFreeString(key);
    return valid;
}
void COleControl::DoDataExchange(CDataExchange* pDX) { (void)pDX; }
void COleControl::OnResetState() {
    ResetExchange exchange;
    DoPropExchange(&exchange);
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(this, nullptr, TRUE);
}
DWORD COleControl::GetControlFlags() {
    return 0x00000002;   // clipPaintDC
}
BOOL COleControl::OnSetExtent(DVASPECT dwDrawAspect, const SIZE& size) {
    SIZEL extent = size;
    return dwDrawAspect == DVASPECT_CONTENT && OnSetExtent(&extent);
}
BOOL COleControl::OnGetExtent(DVASPECT dwDrawAspect, SIZE& size) {
    if (dwDrawAspect != DVASPECT_CONTENT) return FALSE;
    size = {m_cxExtent, m_cyExtent};
    return TRUE;
}
BOOL COleControl::OnMapPropertyToPage(DISPID dispid, CLSID* pclsid, BOOL* pbPageOptional) {
    // The stock pages of the class.
    static const CLSID fontPage = {0x7ebdaae0, 0x8120, 0x11cf, {0x89, 0x9f, 0x00, 0xaa, 0x00, 0x68, 0x8b, 0x10}};
    static const CLSID colorPage = {0x7ebdaae1, 0x8120, 0x11cf, {0x89, 0x9f, 0x00, 0xaa, 0x00, 0x68, 0x8b, 0x10}};
    switch (dispid) {
    case DISPID_FONT: *pclsid = fontPage; break;
    case DISPID_BACKCOLOR: case DISPID_FORECOLOR: *pclsid = colorPage; break;
    default: return FALSE;
    }
    *pbPageOptional = TRUE;
    return TRUE;
}
COLORREF COleControl::AmbientBackColor() { COLORREF cr = RGB(255,255,255); GetAmbientProperty(DISPID_AMBIENT_BACKCOLOR, VT_COLOR, &cr); return cr; }
COLORREF COleControl::AmbientForeColor() { COLORREF cr = RGB(0,0,0); GetAmbientProperty(DISPID_AMBIENT_FORECOLOR, VT_COLOR, &cr); return cr; }
COLORREF COleControl::AmbientAppearance() { short appearance = 0; GetAmbientProperty(DISPID_AMBIENT_APPEARANCE, VT_I2, &appearance); return static_cast<COLORREF>(appearance); }
OLE_COLOR COleControl::AmbientBackColorOle() { return (OLE_COLOR)AmbientBackColor(); }
OLE_COLOR COleControl::AmbientForeColorOle() { return (OLE_COLOR)AmbientForeColor(); }
IFontDisp* COleControl::AmbientFont() { IDispatch* p = nullptr; GetAmbientProperty(DISPID_AMBIENT_FONT, VT_DISPATCH, &p); return (IFontDisp*)p; }
IDispatch* COleControl::AmbientFontDisp() { IDispatch* p = nullptr; GetAmbientProperty(DISPID_AMBIENT_FONT, VT_DISPATCH, &p); return p; }
short COleControl::AmbientTextAlign() {
    short align = 0;
    GetAmbientProperty(DISPID_AMBIENT_TEXTALIGN, VT_I2, &align);
    return align;
}
BOOL COleControl::AmbientUserMode() { BOOL b = TRUE; GetAmbientProperty(DISPID_AMBIENT_USERMODE, VT_BOOL, &b); return b; }
BOOL COleControl::AmbientUIDead() { BOOL b = FALSE; GetAmbientProperty(DISPID_AMBIENT_UIDEAD, VT_BOOL, &b); return b; }
BOOL COleControl::AmbientShowGrabHandles() { BOOL b = TRUE; GetAmbientProperty(DISPID_AMBIENT_SHOWGRABHANDLES, VT_BOOL, &b); return b; }
BOOL COleControl::AmbientShowHatching() { BOOL b = TRUE; GetAmbientProperty(DISPID_AMBIENT_SHOWHATCHING, VT_BOOL, &b); return b; }
CString COleControl::AmbientDisplayName() {
    CString name;
    GetAmbientProperty(DISPID_AMBIENT_DISPLAYNAME, VT_BSTR, &name);
    return name;
}
BOOL COleControl::AmbientDisplayAsDefault() { BOOL b = FALSE; GetAmbientProperty(DISPID_AMBIENT_DISPLAYASDEFAULT, VT_BOOL, &b); return b; }
BOOL COleControl::AmbientAutoClip() { return TRUE; }
BOOL COleControl::AmbientSupportsMnemonics() { BOOL b = TRUE; GetAmbientProperty(DISPID_AMBIENT_SUPPORTSMNEMONICS, VT_BOOL, &b); return b; }
CString COleControl::AmbientScaleUnits() {
    CString units;
    GetAmbientProperty(DISPID_AMBIENT_SCALEUNITS, VT_BSTR, &units);
    return units;
}
unsigned long COleControl::AmbientLocaleID() {
    unsigned long locale = 0;
    GetAmbientProperty(DISPID_AMBIENT_LOCALEID, VT_I4, &locale);
    return locale;
}
void COleControl::FireClick() {
    BYTE noParams[1] = { 0 };
    FireEvent(DISPID_CLICK, noParams);
}
void COleControl::FireDblClick() {
    BYTE noParams[1] = { 0 };
    FireEvent(DISPID_DBLCLICK, noParams);
}
void COleControl::FireKeyDown(USHORT* pnChar, short nShiftState) {
    BYTE params[] = { kByReference | VT_I2, VT_I2, 0 };
    FireEvent(DISPID_KEYDOWN, params, pnChar, nShiftState);
}
void COleControl::FireKeyPress(USHORT* pnChar) {
    BYTE params[] = { kByReference | VT_I2, 0 };
    FireEvent(DISPID_KEYPRESS, params, pnChar);
}
void COleControl::FireKeyUp(USHORT* pnChar, short nShiftState) {
    BYTE params[] = { kByReference | VT_I2, VT_I2, 0 };
    FireEvent(DISPID_KEYUP, params, pnChar, nShiftState);
}
void COleControl::FireMouseDown(short nButton, short nShiftState, long x, long y) {
    BYTE params[5] = { VT_I2, VT_I2, VT_I4, VT_I4, 0 };
    FireEvent(DISPID_MOUSEDOWN, params, nButton, nShiftState, x, y);
}
void COleControl::FireMouseMove(short nButton, short nShiftState, long x, long y) {
    BYTE params[5] = { VT_I2, VT_I2, VT_I4, VT_I4, 0 };
    FireEvent(DISPID_MOUSEMOVE, params, nButton, nShiftState, x, y);
}
void COleControl::FireMouseUp(short nButton, short nShiftState, long x, long y) {
    BYTE params[5] = { VT_I2, VT_I2, VT_I4, VT_I4, 0 };
    FireEvent(DISPID_MOUSEUP, params, nButton, nShiftState, x, y);
}
void COleControl::FireReadyStateChange() {
    BYTE params[] = { VT_I4, 0 };
    FireEvent(DISPID_READYSTATECHANGE, params, m_lReadyState);
}
COLORREF COleControl::GetBackColor() const {
    return static_cast<COLORREF>(m_clrBackColor);
}
void COleControl::SetBackColor(COLORREF clr) {
    ChangeProperty(this, DISPID_BACKCOLOR, m_clrBackColor, static_cast<OLE_COLOR>(clr), &COleControl::OnBackColorChanged);
}
COLORREF COleControl::GetForeColor() const {
    return static_cast<COLORREF>(m_clrForeColor);
}
void COleControl::SetForeColor(COLORREF clr) {
    ChangeProperty(this, DISPID_FORECOLOR, m_clrForeColor, static_cast<OLE_COLOR>(clr), &COleControl::OnForeColorChanged);
}
BOOL COleControl::GetEnabled() const {
    return m_bEnabled;
}
void COleControl::SetEnabled(BOOL bEnabled) {
    if (m_bEnabled == bEnabled) return;
    if (!BoundPropertyRequestEdit(DISPID_ENABLED)) impl__SetNotPermitted_COleControl__QEAAXXZ(this);
    m_bEnabled = bEnabled;
    m_bModified = TRUE;
    if (m_hWnd) ::EnableWindow(m_hWnd, bEnabled);
    if (!bEnabled && m_bUIActive) InPlaceObjectPart(this)->UIDeactivate();
    OnEnabledChanged();
    BoundPropertyChanged(DISPID_ENABLED);
}
// The stock Font property keeps its own copy of the font that is passed in.
void COleControl::SetFont(LPFONTDISP pFontDisp) {
    impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&m_font, nullptr, pFontDisp);
    m_bModified = TRUE;
    OnFontChanged();
    BoundPropertyChanged(DISPID_FONT);
}
void COleControl::SetFont(CFont* pFont) {
    LOGFONTW description;
    if (!pFont || !::GetObjectW(pFont->m_hObject, sizeof(description), &description)) return;
    const CSize dpi = ScreenDpi();
    FONTDESC font{sizeof(font), description.lfFaceName};
    font.cySize.int64 = ::MulDiv(::abs(description.lfHeight), 72 * 10000, dpi.cy);
    font.sWeight = static_cast<SHORT>(description.lfWeight);
    font.sCharset = description.lfCharSet;
    font.fItalic = description.lfItalic;
    font.fUnderline = description.lfUnderline;
    font.fStrikethrough = description.lfStrikeOut;
    impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&m_font, &font, nullptr);
    m_bModified = TRUE;
    OnFontChanged();
    BoundPropertyChanged(DISPID_FONT);
}
unsigned int COleControl::GetHwnd() {
    if (!m_bInPlaceActive && !m_bOpen) return 0;
    return (unsigned int)(uintptr_t)m_hWnd;
}
void COleControl::SetHwnd(HWND hWnd) { m_hWnd = hWnd; }
OLE_COLOR COleControl::GetBackColorOle() const { return (OLE_COLOR)GetBackColor(); }
OLE_COLOR COleControl::GetForeColorOle() const { return (OLE_COLOR)GetForeColor(); }
void COleControl::SetBackColorOle(OLE_COLOR clr) { SetBackColor((COLORREF)clr); }
void COleControl::SetForeColorOle(OLE_COLOR clr) { SetForeColor((COLORREF)clr); }
short COleControl::GetAppearance() const {
    return m_sAppearance;
}
void COleControl::SetAppearance(short nAppearance) {
    if (nAppearance != 0 && nAppearance != 1)
        impl__ThrowError_COleControl__QEAAXJII_Z(this, CTL_E_INVALIDPROPERTYVALUE, kInvalidPropertyValue, static_cast<UINT>(-1));
    ChangeProperty(this, DISPID_APPEARANCE, m_sAppearance, nAppearance, &COleControl::OnAppearanceChanged);
}
short COleControl::GetBorderStyle() const {
    return m_sBorderStyle;
}
void COleControl::SetBorderStyle(short nBorderStyle) {
    if (nBorderStyle != 0 && nBorderStyle != 1)
        impl__ThrowError_COleControl__QEAAXJII_Z(this, CTL_E_INVALIDPROPERTYVALUE, kInvalidPropertyValue, static_cast<UINT>(-1));
    ChangeProperty(this, DISPID_BORDERSTYLE, m_sBorderStyle, nBorderStyle, &COleControl::OnBorderStyleChanged);
}
wchar_t* COleControl::GetText() {
    // A copy that the caller frees with SysFreeString.
    const CString& text = CurrentText(this);
    return ::SysAllocStringLen(text, text.GetLength());
}
const CString& COleControl::InternalGetText() {
    return CurrentText(this);
}
extern "C" int MS_ABI impl__OnSetText_COleControl__IEAAHPEB_W_Z(COleControl*, const wchar_t*);
extern "C" void MS_ABI impl__SetNotPermitted_COleControl__QEAAXXZ(COleControl*);
void COleControl::SetText(const wchar_t* lpszText) {
    if (impl__OnSetText_COleControl__IEAAHPEB_W_Z(this, lpszText) == -1) impl__SetNotPermitted_COleControl__QEAAXXZ(this);
}
void COleControl::GetText(CString& strText) const { strText = m_strText; }
long COleControl::GetReadyState() const {
    return m_lReadyState;
}
// Controls that subclass a Windows control override this.
BOOL COleControl::IsSubclassedControl() {
    return FALSE;
}
void COleControl::SetModifiedFlag(BOOL bModified) {
    m_bModified = bModified;
}
BOOL COleControl::GetModifiedFlag() const {
    return m_bModified;
}
ULONG COleControl::InternalAddRef() { return 1; }
ULONG COleControl::InternalRelease() { return 1; }
ULONG COleControl::InternalQueryInterface(REFIID riid, void** ppv) {
    return impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(this, &riid, ppv);
}
void COleControl::GetControlSize(int* pCX, int* pCY) {
    const SIZE size = HimetricToPixel(m_cxExtent, m_cyExtent);
    if (pCX) *pCX = size.cx;
    if (pCY) *pCY = size.cy;
}
BOOL COleControl::SetControlSize(int cx, int cy) {
    SIZEL size = PixelToHimetric(cx, cy);
    return SUCCEEDED(OleObjectPart(this)->SetExtent(DVASPECT_CONTENT, &size));
}
void COleControl::OnSetClientSite() {
}
void COleControl::OnGetControlInfo(LPCONTROLINFO pControlInfo) {
    pControlInfo->hAccel = nullptr;
    pControlInfo->cAccel = 0;
    pControlInfo->dwFlags = 0;
}
BOOL COleControl::OnMnemonic(LPMSG pMsg) {
    (void)pMsg;
    return FALSE;
}
void COleControl::OnAmbientPropertyChange(DISPID dispid) {
    (void)dispid;
}
extern "C" void* MS_ABI impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(const void*);
extern "C" void* MS_ABI impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(const void*, void**);
void COleControl::BoundPropertyChanged(DISPID dispid) {
    ForEachConnection(&m_xPropConnPt, [=](IUnknown* sink) {
        static_cast<IPropertyNotifySink*>(sink)->OnChanged(dispid);
        return true;
    });
}
BOOL COleControl::BoundPropertyRequestEdit(DISPID dispid) {
    BOOL allowed = TRUE;
    ForEachConnection(&m_xPropConnPt, [&](IUnknown* sink) {
        allowed = static_cast<IPropertyNotifySink*>(sink)->OnRequestEdit(dispid) == S_OK;
        return allowed != FALSE;
    });
    return allowed;
}
void COleControl::InvalidateControl(LPCRECT lpRect, BOOL bErase) {
    if (m_hWnd) ::InvalidateRect(m_hWnd, lpRect, bErase);
}
int COleControl::OnProperties(MSG* pMsg, HWND hWnd, const RECT* lpRect) {
    IOleControlSite* site = ControlSite(this);
    if (site && site->ShowPropertyFrame() == S_OK) return TRUE;
    ULONG count = 0;
    CLSID* pages = GetPropPageIDs(count);
    if (!count) return TRUE;
    // The dialog is modal for the window of the container.
    RECT position{};
    if (hWnd && lpRect) {
        position = *lpRect;
        ::ClientToScreen(hWnd, reinterpret_cast<POINT*>(&position));
    }
    wchar_t caption[256] = L"";
    impl__GetUserType_COleControl__IEAAXPEA_W_Z(this, caption);
    LCID locale = LOCALE_USER_DEFAULT;
    GetAmbientProperty(DISPID_AMBIENT_LOCALEID, VT_I4, &locale);
    IUnknown* object = impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(this, &IID_IDispatch);
    impl__PreModalDialog_COleControl__QEAAXPEAUHWND_____Z(this, hWnd);
    const HRESULT result = ::OleCreatePropertyFrame(hWnd, position.left, position.top, caption, 1, &object, count, pages, locale, 0, nullptr);
    impl__PostModalDialog_COleControl__QEAAXPEAUHWND_____Z(this, hWnd);
    (void)pMsg;
    return SUCCEEDED(result);
}
void COleControl::ShowPropertyPages() {
    OnProperties(nullptr, m_hWnd, nullptr);
}
int COleControl::GetPropertyPageCount() const {
    ULONG count = 0;
    const_cast<COleControl*>(this)->GetPropPageIDs(count);
    return static_cast<int>(count);
}
BOOL COleControl::IsPropertyPage(LPUNKNOWN lpUnk) {
    Ref<IPropertyPage> page(Query<IPropertyPage>(lpUnk, IID_IPropertyPage));
    return static_cast<bool>(page);
}
BOOL COleControl::CanCreateConnectionPoints() { return TRUE; }
void COleControl::EnableConnectionPoints() {
    impl__EnableConnections_CCmdTarget__QEAAXXZ(this);
}
BOOL COleControl::IsConnectionPointEnabled(REFIID riid) {
    return riid == IID_IPropertyNotifySink || GetConnectionHook(riid) != nullptr;
}
void COleControl::FirePropChanged(DISPID dispid) {
    BoundPropertyChanged(dispid);
}
BOOL COleControl::PreTranslateMessage(MSG* pMsg) {
    return CWnd::PreTranslateMessage(pMsg);
}
LONG COleControl::OnPosRectChange(LPCRECT lprcPosRect) {
    if (m_bOpen) {
        impl__ResizeOpenControl_COleControl__IEAAXHH_Z(this, lprcPosRect->right - lprcPosRect->left, lprcPosRect->bottom - lprcPosRect->top);
        return S_OK;
    }
    return m_bInPlaceActive && m_pInPlaceSite ? InPlaceSite(this)->OnPosRectChange(lprcPosRect) : E_FAIL;
}
// Moves the control to lprcPosRect (container coordinates), leaving room for
// the UI-active border, and records how far its origin lies outside the clip
// rectangle in m_ptOffset.
BOOL COleControl::OnSetObjectRects(LPCRECT lprcPosRect, LPCRECT lprcClipRect) {
    m_rcPos = *lprcPosRect;
    PlaceTracker(this, 0, 0);   // OnNcCalcSize adds the frame of the window
    CRect window(m_rcPos);
    const int border = TrackerBorder(this);
    window.InflateRect(border, border);
    const bool clipped = lprcClipRect && !::IsRectEmpty(lprcClipRect);
    const RECT clip = clipped ? *lprcClipRect : RECT{};
    m_ptOffset = HiddenPart(ToRect(window), clip);

    CWnd* outer = impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(this);
    if (!outer->m_hWnd || m_bInPlaceSiteWndless) return TRUE;
    // Not every container clips, so the window gets the visible part as region.
    RECT visible = clipped ? Intersection(ToRect(window), clip) : ToRect(window);
    ::OffsetRect(&visible, -window.left, -window.top);
    ::SetWindowRgn(outer->m_hWnd, ::CreateRectRgnIndirect(&visible), TRUE);
    PlaceWindow(outer->m_hWnd, ToRect(window));
    if (outer != this && m_hWnd) PlaceWindow(m_hWnd, {0, 0, window.Width(), window.Height()});
    return TRUE;
}
// Deactivates the control and, unless told not to, has the container save it
// if it is dirty.
void COleControl::OnClose(DWORD dwSaveOption) {
    if (m_bInPlaceActive) Deactivate(this);
    if (dwSaveOption != OLECLOSE_NOSAVE && m_bModified) {
        impl__SendAdvise_COleControl__IEAAXI_Z(this, kSaveObject);
        if (m_pOleAdviseHolder) impl__SendAdvise_COleControl__IEAAXI_Z(this, kSaved);
    }
}
CWnd* COleControl::SetCapture() {
    IOleInPlaceSiteWindowless* site = WindowlessSite(this);
    if (!site) return m_hWnd ? CWnd::FromHandle(::SetCapture(m_hWnd)) : nullptr;
    CWnd* previous = impl__GetCapture_COleControl__QEAAPEAVCWnd__XZ(this);
    site->SetCapture(TRUE);
    return previous;
}
BOOL COleControl::ReleaseCapture() {
    if (IOleInPlaceSiteWindowless* site = WindowlessSite(this)) return site->SetCapture(FALSE) == S_OK;
    return ::ReleaseCapture();
}
void COleControl::BringWindowToTop() { if(m_hWnd) ::BringWindowToTop(m_hWnd); }
void COleControl::MoveWindow(int X, int Y, int nWidth, int nHeight, BOOL bRepaint) { if(m_hWnd) ::MoveWindow(m_hWnd, X, Y, nWidth, nHeight, bRepaint); }
void COleControl::MoveWindow(LPCRECT lpRect, BOOL bRepaint) { if(m_hWnd && lpRect) ::MoveWindow(m_hWnd, lpRect->left, lpRect->top, lpRect->right-lpRect->left, lpRect->bottom-lpRect->top, bRepaint); }

// Symbol: ?InvalidateControl@COleControl@@QEAAXPEBUtagRECT@@H@Z
extern "C" void MS_ABI impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(
    COleControl* pThis, const RECT* lpRect, int bErase)
{
    if (IOleInPlaceSiteWindowless* site = WindowlessSite(pThis)) {
        CRect rect;
        if (lpRect) {
            const CPoint origin = ClientOrigin(pThis);
            rect = *lpRect;
            rect.OffsetRect(origin);
        }
        site->InvalidateRect(lpRect ? static_cast<const RECT*>(rect) : nullptr, bErase);
        return;
    }
    if (pThis->m_hWnd && (pThis->m_bInPlaceActive || pThis->m_bOpen)) {
        ::InvalidateRect(pThis->m_hWnd, lpRect, bErase);
        return;
    }
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kViewChanged);
    if (pThis->m_bModified) impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kDataChanged);
}

// Symbol: ?OnSetExtent@COleControl@@UEAAHPEAUtagSIZE@@@Z
extern "C" int MS_ABI impl__OnSetExtent_COleControl__UEAAHPEAUtagSIZE___Z(COleControl* pThis, SIZE* pSize)
{
    return !pThis->IsSubclassedControl() || pSize != nullptr;
}

// Symbol: ?AddFrameLevelUI@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__AddFrameLevelUI_COleControl__MEAAXXZ(COleControl* pThis)
{
    const UIActiveInfo* info = MenuInfo(pThis);
    if (InPlaceFrame(pThis))
        InPlaceFrame(pThis)->SetMenu(info ? info->menu : nullptr, info ? info->descriptor : nullptr, pThis->m_hWnd);
    pThis->OnShowToolBars();
}

// Symbol: ?AmbientDisplayName@COleControl@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__AmbientDisplayName_COleControl__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    COleControl* pThis, void* pRet)
{
    new (pRet) CString(pThis->AmbientDisplayName());
    return pRet;
}

// COleControl::GetDC. A windowless control draws on a DC lent by its site; the
// returned CWindowlessDC has its origin at the control's client area.
// Symbol: ?GetDC@COleControl@@QEAAPEAVCDC@@PEBUtagRECT@@K@Z
extern "C" CDC* MS_ABI impl__GetDC_COleControl__QEAAPEAVCDC__PEBUtagRECT__K_Z(
    COleControl* pThis, const RECT* lprcRect, unsigned long dwFlags)
{
    IOleInPlaceSiteWindowless* site = WindowlessSite(pThis);
    if (!site) return impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(::GetDC(pThis->m_hWnd));
    const CPoint origin = ClientOrigin(pThis);
    CRect rect;
    if (lprcRect) {
        rect = *lprcRect;
        rect.OffsetRect(origin);
    }
    HDC dc = nullptr;
    if (site->GetDC(lprcRect ? static_cast<const RECT*>(rect) : nullptr, dwFlags, &dc) != S_OK || !dc) return nullptr;
    return new ControlDC(dc, origin);
}

// Symbol: ?GetDispatchIID@COleControl@@MEAAHPEAU_GUID@@@Z
extern "C" int MS_ABI impl__GetDispatchIID_COleControl__MEAAHPEAU_GUID___Z(
    COleControl* pThis, GUID* pIID)
{
    *pIID = *pThis->m_piidPrimary;
    return TRUE;
}

// Symbol: ?GetEventMap@COleControl@@MEBAPEBUAFX_EVENTMAP@@XZ
extern "C" const void* MS_ABI impl__GetEventMap_COleControl__MEBAPEBUAFX_EVENTMAP__XZ(
    const COleControl* /*pThis*/)
{
    return &kEventMap;
}

// Symbol: ?GetEventMapEntry@COleControl@@IEBAPEBUAFX_EVENTMAP_ENTRY@@PEB_WPEAJ@Z
extern "C" const void* MS_ABI impl__GetEventMapEntry_COleControl__IEBAPEBUAFX_EVENTMAP_ENTRY__PEB_WPEAJ_Z(
    const COleControl* pThis, const wchar_t* lpszName, long* pDispid)
{
    for (const AFX_EVENTMAP* map = pThis->GetEventMap(); map; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr)
        for (const AFX_EVENTMAP_ENTRY* entry = map->lpEntries; entry && entry->pszName; ++entry)
            if (!::lstrcmpW(entry->pszName, lpszName)) {
                *pDispid = entry->dispid;
                return entry;
            }
    return nullptr;
}

// Symbol: ?GetExtendedControl@COleControl@@QEAAPEAUIDispatch@@XZ
extern "C" IDispatch* MS_ABI impl__GetExtendedControl_COleControl__QEAAPEAUIDispatch__XZ(
    COleControl* pThis)
{
    IDispatch* extended = nullptr;
    if (IOleControlSite* site = ControlSite(pThis)) site->GetExtendedControl(&extended);
    return extended;
}

// Symbol: ?GetExtraConnectionPoints@COleControl@@MEAAHPEAVCPtrArray@@@Z
extern "C" int MS_ABI impl__GetExtraConnectionPoints_COleControl__MEAAHPEAVCPtrArray___Z(COleControl* pThis, CPtrArray* pConnPoints)
{
    pConnPoints->Add(Interface(pThis->m_xEventConnPt));
    return TRUE;
}

// Symbol: ?GetFocus@COleControl@@QEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl* pThis)
{
    if (IOleInPlaceSiteWindowless* site = WindowlessSite(pThis)) return site->GetFocus() == S_OK ? pThis : nullptr;
    return CWnd::FromHandle(::GetFocus());
}

// Symbol: ?GetFont@COleControl@@QEAAPEAUIFontDisp@@XZ
extern "C" void* MS_ABI impl__GetFont_COleControl__QEAAPEAUIFontDisp__XZ(
    COleControl* pThis)
{
    return impl__GetFontDispatch_CFontHolder__QEAAPEAUIFontDisp__XZ(&pThis->m_font);
}

// Symbol: ?GetFontTextMetrics@COleControl@@QEAAXPEAUtagTEXTMETRICW@@AEAVCFontHolder@@@Z
extern "C" void MS_ABI impl__GetFontTextMetrics_COleControl__QEAAXPEAUtagTEXTMETRICW__AEAVCFontHolder___Z(
    COleControl* /*pThis*/, TEXTMETRICW* lptm, CFontHolder* pFontHolder)
{
    impl__QueryTextMetrics_CFontHolder__QEAAXPEAUtagTEXTMETRICW___Z(pFontHolder, lptm);
}

// Symbol: ?GetInterfaceHook@COleControl@@MEAAPEAUIUnknown@@PEBX@Z
extern "C" IUnknown* MS_ABI impl__GetInterfaceHook_COleControl__MEAAPEAUIUnknown__PEBX_Z(
    COleControl* pThis, const void* pv)
{
    const IID& id = *static_cast<const IID*>(pv);
    // The primary dispatch interface is the automation interface of the object.
    if (pThis->m_piidPrimary && id == *pThis->m_piidPrimary)
        return impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &IID_IDispatch);
    if (id == IID_IPointerInactive)
        return pThis->GetControlFlags() & kPointerInactive ? Part<IUnknown>(pThis->m_xPointerInactive) : nullptr;
    return FindOwnInterface(pThis, id);
}

// Symbol: ?GetMessageString@COleControl@@UEBAXIAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetMessageString_COleControl__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const COleControl* /*pThis*/, unsigned int nID, CString* pMessage)
{
    if (!pMessage->LoadString(nID)) pMessage->Empty();
}

// Symbol: ?GetMetafileData@COleControl@@IEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__GetMetafileData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(COleControl* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium)
{
    (void)lpFormatEtc;
    CMetaFileDC dc;
    if (!dc.Create()) return FALSE;
    HDC screen = ::GetDC(nullptr);
    dc.SetAttribDC(screen);
    const SIZE size = HimetricToPixel(pThis->m_cxExtent, pThis->m_cyExtent);
    CRect rect(0, 0, size.cx, size.cy);
    dc.SetMapMode(MM_ANISOTROPIC);
    dc.SetWindowOrg(0, 0);
    dc.SetWindowExt(size.cx, size.cy);
    dc.SaveDC();
    impl__DrawMetafile_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(pThis, &dc, rect);
    dc.RestoreDC(-1);
    dc.ReleaseAttribDC();
    ::ReleaseDC(nullptr, screen);
    HMETAFILE metafile = static_cast<HMETAFILE>(dc.Close());
    if (!metafile) return FALSE;

    HGLOBAL picture = ::GlobalAlloc(GMEM_SHARE | GMEM_MOVEABLE, sizeof(METAFILEPICT));
    if (!picture) {
        ::DeleteMetaFile(metafile);
        return FALSE;
    }
    auto* data = static_cast<METAFILEPICT*>(::GlobalLock(picture));
    data->mm = MM_ANISOTROPIC;
    data->xExt = pThis->m_cxExtent;
    data->yExt = pThis->m_cyExtent;
    data->hMF = metafile;
    ::GlobalUnlock(picture);
    lpStgMedium->tymed = TYMED_MFPICT;
    lpStgMedium->hMetaFilePict = picture;
    lpStgMedium->pUnkForRelease = nullptr;
    return TRUE;
}

// Symbol: ?GetNotSupported@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__GetNotSupported_COleControl__QEAAXXZ(COleControl* pThis)
{
    impl__ThrowError_COleControl__QEAAXJII_Z(pThis, CTL_E_GETNOTSUPPORTED, kGetNotSupported, static_cast<UINT>(-1));
}

// Symbol: ?GetPropsetData@COleControl@@IEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@AEBU_GUID@@@Z
extern "C" int MS_ABI impl__GetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(COleControl* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium, const GUID* pFmtid)
{
    Ref<IStorage> newStorage;
    Ref<IStream> newStream;
    IStorage* storage = nullptr;
    IStream* stream = nullptr;
    // GetDataHere passes a medium, GetData leaves the choice to the control.
    const bool given = lpStgMedium->tymed != TYMED_NULL;
    const DWORD wanted = given ? lpStgMedium->tymed : lpFormatEtc->tymed;
    if (wanted & TYMED_ISTORAGE) {
        if (given) {
            storage = lpStgMedium->pstg;
        } else {
            Ref<ILockBytes> bytes;
            if (FAILED(::CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes)) ||
                FAILED(::StgCreateDocfileOnILockBytes(bytes.Get(), STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &newStorage)))
                return FALSE;
            storage = newStorage.Get();
        }
        if (FAILED(storage->CreateStream(kContents, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &newStream))) return FALSE;
        stream = newStream.Get();
    } else if (wanted & TYMED_ISTREAM) {
        if (!given && FAILED(::CreateStreamOnHGlobal(nullptr, TRUE, &newStream))) return FALSE;
        stream = given ? lpStgMedium->pstm : newStream.Get();
    } else {
        return FALSE;
    }

    CLSID classId = CLSID_NULL;
    pThis->GetClassID(&classId);
    PropertySet set(classId);
    GUID id = *pFmtid;
    void* section = impl__AddSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(set.storage, &id);
    wchar_t name[256] = L"";
    impl__GetUserType_COleControl__IEAAXPEA_W_Z(pThis, name);
    impl__SetSectionName_CPropertySection__QEAAHPEB_W_Z(section, name);
    SectionExchange exchange(section, storage, FALSE);
    pThis->DoPropExchange(&exchange);
    if (!impl__WriteToStream_CPropertySet__QEAAHPEAUIStream___Z(set.storage, stream)) return FALSE;

    if (!given) {
        lpStgMedium->pUnkForRelease = nullptr;
        if (storage) {
            lpStgMedium->tymed = TYMED_ISTORAGE;
            lpStgMedium->pstg = newStorage.Detach();
        } else {
            lpStgMedium->tymed = TYMED_ISTREAM;
            lpStgMedium->pstm = newStream.Detach();
        }
    }
    return TRUE;
}

// Symbol: ?GetStockTextMetrics@COleControl@@QEAAXPEAUtagTEXTMETRICW@@@Z
extern "C" void MS_ABI impl__GetStockTextMetrics_COleControl__QEAAXPEAUtagTEXTMETRICW___Z(
    COleControl* pThis, TEXTMETRICW* lptm)
{
    impl__QueryTextMetrics_CFontHolder__QEAAXPEAUtagTEXTMETRICW___Z(&pThis->m_font, lptm);
}

// Symbol: ?GetThisConnectionMap@COleControl@@KAPEBUAFX_CONNECTIONMAP@@XZ
extern "C" const void* MS_ABI impl__GetThisConnectionMap_COleControl__KAPEBUAFX_CONNECTIONMAP__XZ()
{
    return &kConnectionMap;
}

// Symbol: ?GetThisEventMap@COleControl@@KAPEBUAFX_EVENTMAP@@XZ
extern "C" const void* MS_ABI impl__GetThisEventMap_COleControl__KAPEBUAFX_EVENTMAP__XZ()
{
    return &kEventMap;
}

// Symbol: ?GetUserType@COleControl@@IEAAXPEA_W@Z
extern "C" void MS_ABI impl__GetUserType_COleControl__IEAAXPEA_W_Z(
    COleControl* pThis, wchar_t* lpszUserType)
{
    lpszUserType[0] = L'\0';
    impl__AfxLoadString__YAHIPEA_WI_Z(pThis->GetUserTypeNameID(), lpszUserType, 256);
}

// Symbol: ?IgnoreWindowMessage@COleControl@@IEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__IgnoreWindowMessage_COleControl__IEAAHI_K_JPEA_J_Z(
    COleControl* pThis, unsigned int message, unsigned long long wParam,
    long long lParam, long long* plResult)
{
    // While the container is in a break mode the control takes no input
    // (ambient property UIDead).
    (void)wParam;
    (void)lParam;
    const bool input = (message >= WM_KEYFIRST && message <= WM_KEYLAST) || message == WM_SETCURSOR || message == WM_NCHITTEST;
    if (!pThis->m_bUIDead || !input) return FALSE;
    *plResult = 0;
    return TRUE;
}

// Symbol: ?InitializeIIDs@COleControl@@QEAAXPEBU_GUID@@0@Z
extern "C" void MS_ABI impl__InitializeIIDs_COleControl__QEAAXPEBU_GUID__0_Z(
    COleControl* pThis, const GUID* piidPrimary, const GUID* piidEvents)
{
    pThis->m_piidPrimary = piidPrimary;
    pThis->m_piidEvents = piidEvents;
    impl__EnableTypeLib_CCmdTarget__QEAAXXZ(pThis);
    // The maps of the derived class are in place now.
    impl__InitStockEventMask_COleControl__IEAAXXZ(pThis);
    impl__InitStockPropMask_COleControl__IEAAXXZ(pThis);
}

// Symbol: ?InitStockEventMask@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__InitStockEventMask_COleControl__IEAAXXZ(COleControl* pThis)
{
    const AFX_EVENTMAP* map = pThis->GetEventMap();
    DWORD* mask = map ? map->lpStockEventMask : nullptr;
    if (!mask || *mask != static_cast<DWORD>(-1)) return;
    DWORD bits = 0;
    for (; map; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr)
        for (const AFX_EVENTMAP_ENTRY* entry = map->lpEntries; entry && entry->pszName; ++entry)
            if (entry->flags & afxDispStock_) bits |= FindStockBit(kStockEvents, entry->dispid);
    *mask = bits;
}

// Symbol: ?InitStockPropMask@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__InitStockPropMask_COleControl__IEAAXXZ(COleControl* pThis)
{
    const AFX_DISPMAP* map = pThis->GetDispatchMap();
    DWORD* mask = map ? map->lpStockPropMask : nullptr;
    if (!mask || *mask != static_cast<DWORD>(-1)) return;
    DWORD bits = 0;
    for (; map; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr)
        for (const AFX_DISPMAP_ENTRY* entry = map->lpEntries; entry && entry->nPropOffset != static_cast<size_t>(-1); ++entry)
            if (entry->flags & afxDispStock_) bits |= FindStockBit(kStockProperties, entry->lDispID);
    *mask = bits;
}

// Symbol: ?InternalGetText@COleControl@@QEAAAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" const CString* MS_ABI impl__InternalGetText_COleControl__QEAAAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    COleControl* pThis)
{
    return &CurrentText(pThis);
}

// Symbol: ?InvalidateRgn@COleControl@@QEAAXPEAVCRgn@@H@Z
extern "C" void MS_ABI impl__InvalidateRgn_COleControl__QEAAXPEAVCRgn__H_Z(
    COleControl* pThis, CRgn* pRgn, int bErase)
{
    HRGN region = pRgn ? static_cast<HRGN>(pRgn->m_hObject) : nullptr;
    if (IOleInPlaceSiteWindowless* site = WindowlessSite(pThis)) {
        site->InvalidateRgn(nullptr, bErase);   // always the whole control
    } else if (pThis->m_hWnd) {
        ::InvalidateRgn(pThis->m_hWnd, region, bErase);
    }
}

// Symbol: ?OnGetColorSet@COleControl@@UEAAHPEAUtagDVTARGETDEVICE@@PEAUHDC__@@PEAPEAUtagLOGPALETTE@@@Z
extern "C" int MS_ABI impl__OnGetColorSet_COleControl__UEAAHPEAUtagDVTARGETDEVICE__PEAUHDC____PEAPEAUtagLOGPALETTE___Z(
    COleControl* /*pThis*/, DVTARGETDEVICE* /*ptd*/, HDC /*hicTargetDev*/,
    LOGPALETTE** /*ppColorSet*/)
{
    return FALSE;
}

// Symbol: ?OnGetDisplayString@COleControl@@UEAAHJAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__OnGetDisplayString_COleControl__UEAAHJAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COleControl* pThis, long dispid, CString* pValue)
{
    switch (dispid) {
    case DISPID_BORDERSTYLE:
        return LoadDisplayText(pThis->m_sBorderStyle == 0 ? kBorderNone : kBorderSingle, *pValue);
    case DISPID_FONT:
        return impl__GetDisplayString_CFontHolder__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(&pThis->m_font, pValue);
    }
    return FALSE;
}

// COleControl::OnGetDlgCode asks for character messages when the control has
// the stock KeyPress event, on top of what a subclassed control asks for.
// Symbol: ?OnGetDlgCode@COleControl@@IEAAIXZ
extern "C" unsigned int MS_ABI impl__OnGetDlgCode_COleControl__IEAAIXZ(
    COleControl* pThis)
{
    unsigned int code = 0;
    if (pThis->IsSubclassedControl()) code = static_cast<unsigned int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    if (StockEvents(pThis) & kKeyPress) code |= DLGC_WANTCHARS;
    return code;
}

// Symbol: ?OnGetInPlaceMenu@COleControl@@UEAAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__OnGetInPlaceMenu_COleControl__UEAAPEAUHMENU____XZ(
    COleControl* /*pThis*/)
{
    return nullptr;
}

// Symbol: ?OnGetNaturalExtent@COleControl@@UEAAHKJPEAUtagDVTARGETDEVICE@@PEAUHDC__@@PEAUtagExtentInfo@@PEAUtagSIZE@@@Z
extern "C" int MS_ABI impl__OnGetNaturalExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUHDC____PEAUtagExtentInfo__PEAUtagSIZE___Z(
    COleControl* /*pThis*/, unsigned long /*dwAspect*/, long /*lindex*/,
    DVTARGETDEVICE* /*ptd*/, HDC /*hicTargetDev*/, DVEXTENTINFO* /*pExtentInfo*/,
    SIZEL* /*psizel*/)
{
    return FALSE;
}

// Symbol: ?OnGetPredefinedStrings@COleControl@@UEAAHJPEAVCStringArray@@PEAVCDWordArray@@@Z
extern "C" int MS_ABI impl__OnGetPredefinedStrings_COleControl__UEAAHJPEAVCStringArray__PEAVCDWordArray___Z(
    COleControl* pThis, long dispid, CStringArray* pStringArray,
    CDWordArray* pCookieArray)
{
    if (dispid != DISPID_BORDERSTYLE) return FALSE;
    const UINT ids[] = {kBorderNone, kBorderSingle};
    for (DWORD value = 0; value < 2; ++value) {
        CString text;
        LoadDisplayText(ids[value], text);
        pStringArray->Add(text);
        pCookieArray->Add(value);
    }
    return TRUE;
}

// Symbol: ?OnGetPredefinedValue@COleControl@@UEAAHJKPEAUtagVARIANT@@@Z
extern "C" int MS_ABI impl__OnGetPredefinedValue_COleControl__UEAAHJKPEAUtagVARIANT___Z(
    COleControl* /*pThis*/, long dispid, unsigned long dwCookie, VARIANT* lpvarOut)
{
    if (dispid != DISPID_BORDERSTYLE || dwCookie > 1) return FALSE;
    lpvarOut->vt = VT_I4;
    lpvarOut->lVal = static_cast<long>(dwCookie);
    return TRUE;
}

// Symbol: ?OnGetViewExtent@COleControl@@UEAAHKJPEAUtagDVTARGETDEVICE@@PEAUtagSIZE@@@Z
extern "C" int MS_ABI impl__OnGetViewExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z(
    COleControl* pThis, unsigned long dwAspect, long /*lindex*/, void* /*ptd*/,
    SIZEL* lpsizel)
{
    if (!(dwAspect & (DVASPECT_CONTENT | DVASPECT_OPAQUE))) return FALSE;
    lpsizel->cx = pThis->m_cxExtent;
    lpsizel->cy = pThis->m_cyExtent;
    return TRUE;
}

// Symbol: ?OnGetViewRect@COleControl@@UEAAHKPEAU_RECTL@@@Z
extern "C" int MS_ABI impl__OnGetViewRect_COleControl__UEAAHKPEAU_RECTL___Z(
    COleControl* pThis, unsigned long dwAspect, RECTL* prcViewRect)
{
    SIZEL size{};
    if (!pThis->OnGetViewExtent(dwAspect, -1, nullptr, &size)) return FALSE;
    ::SetRect(reinterpret_cast<RECT*>(prcViewRect), 0, 0, size.cx, -size.cy);
    return TRUE;
}

// Symbol: ?OnGetViewStatus@COleControl@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__OnGetViewStatus_COleControl__UEAAKXZ(
    COleControl* /*pThis*/)
{
    return VIEWSTATUS_OPAQUE;
}

// COleControl::OnHide hides the open frame or the control's own window, drops
// the container's in-place windows, and reports a closing open frame.
// Symbol: ?OnHide@COleControl@@MEAAJXZ
extern "C" long MS_ABI impl__OnHide_COleControl__MEAAJXZ(COleControl* pThis)
{
    if (pThis->m_bOpen && pThis->m_pWndOpenFrame) {
        ::ShowWindow(pThis->m_pWndOpenFrame->m_hWnd, SW_HIDE);
        impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kHideWindow);
    } else if (CWnd* outer = impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(pThis); outer->m_hWnd) {
        ::ShowWindow(outer->m_hWnd, SW_HIDE);
    }
    ReleaseMember<IOleInPlaceFrame>(pThis->m_pInPlaceFrame);
    ReleaseMember<IOleInPlaceUIWindow>(pThis->m_pInPlaceDoc);
    return S_OK;
}

// Symbol: ?OnHideToolBars@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnHideToolBars_COleControl__UEAAXXZ(
    COleControl* /*pThis*/)
{
}

// Symbol: ?OnInactiveMouseMove@COleControl@@UEAAXPEBUtagRECT@@JJK@Z
extern "C" void MS_ABI impl__OnInactiveMouseMove_COleControl__UEAAXPEBUtagRECT__JJK_Z(
    COleControl* pThis, const RECT* pRectBounds, long x, long y,
    unsigned long grfKeyState)
{
    POINT point{x, y};
    pThis->ParentToClient(pRectBounds, &point, FALSE);
    (void)grfKeyState;
    if (StockEvents(pThis) & kMouseMove)
        pThis->FireMouseMove(static_cast<short>(pThis->m_iButtonState), GetShiftState(), point.x, point.y);
}

// Symbol: ?OnInactiveSetCursor@COleControl@@UEAAHPEBUtagRECT@@JJKH@Z
extern "C" int MS_ABI impl__OnInactiveSetCursor_COleControl__UEAAHPEBUtagRECT__JJKH_Z(
    COleControl* pThis, const RECT* pRectBounds, long x, long y,
    unsigned long dwMouseMsg, int fSetAlways)
{
    (void)pThis; (void)pRectBounds; (void)x; (void)y; (void)dwMouseMsg;
    if (fSetAlways) ::SetCursor(::LoadCursorW(nullptr, IDC_ARROW));
    return fSetAlways;
}

// Symbol: ?OnInitMenuPopup@COleControl@@IEAAXPEAVCMenu@@IH@Z
extern "C" void MS_ABI impl__OnInitMenuPopup_COleControl__IEAAXPEAVCMenu__IH_Z(COleControl* pThis, CMenu* menu, UINT, BOOL system)
{
    // Commands of the menu are updated like those of a frame window.
    if (system) return;
    CCmdUI state;
    state.m_pMenu = menu;
    state.m_nIndexMax = ::GetMenuItemCount(menu->m_hMenu);
    for (state.m_nIndex = 0; state.m_nIndex < state.m_nIndexMax; ++state.m_nIndex) {
        state.m_nID = ::GetMenuItemID(menu->m_hMenu, state.m_nIndex);
        if (!state.m_nID) continue;   // separator
        if (state.m_nID == static_cast<UINT>(-1)) {
            state.m_pSubMenu = impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(::GetSubMenu(menu->m_hMenu, state.m_nIndex));
            if (!state.m_pSubMenu) continue;
            state.m_nID = ::GetMenuItemID(state.m_pSubMenu->m_hMenu, 0);
            if (!state.m_nID || state.m_nID == static_cast<UINT>(-1)) continue;
            impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(&state, pThis, FALSE);
        } else {
            state.m_pSubMenu = nullptr;
            impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(&state, pThis, pThis->m_bAutoMenuEnable && state.m_nID < 0xF000);
        }
        // A handler may have added or removed items.
        const UINT count = ::GetMenuItemCount(menu->m_hMenu);
        if (count < state.m_nIndexMax) {
            state.m_nIndex -= state.m_nIndexMax - count;
            while (state.m_nIndex < count && ::GetMenuItemID(menu->m_hMenu, state.m_nIndex) == state.m_nID) ++state.m_nIndex;
        }
        state.m_nIndexMax = count;
    }
}

// Symbol: ?OnKeyDown@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_COleControl__IEAAXIII_Z(
    COleControl* pThis, unsigned int nChar, unsigned int nRepCnt,
    unsigned int nFlags)
{
    USHORT key = static_cast<USHORT>(nChar);
    impl__KeyDown_COleControl__IEAAXPEAG_Z(pThis, &key);
    if (key) pThis->DefWindowProcW(WM_KEYDOWN, key, MAKELONG(nRepCnt, nFlags));
}

// Symbol: ?OnKeyDownEvent@COleControl@@UEAAXGG@Z
extern "C" void MS_ABI impl__OnKeyDownEvent_COleControl__UEAAXGG_Z(
    COleControl* /*pThis*/, unsigned short /*nChar*/,
    unsigned short /*nShiftState*/)
{
}

// Symbol: ?OnKeyPressEvent@COleControl@@UEAAXG@Z
extern "C" void MS_ABI impl__OnKeyPressEvent_COleControl__UEAAXG_Z(
    COleControl* /*pThis*/, unsigned short /*nChar*/)
{
}

// Symbol: ?OnKeyUp@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyUp_COleControl__IEAAXIII_Z(
    COleControl* pThis, unsigned int nChar, unsigned int nRepCnt,
    unsigned int nFlags)
{
    USHORT key = static_cast<USHORT>(nChar);
    impl__KeyUp_COleControl__IEAAXPEAG_Z(pThis, &key);
    if (key) pThis->DefWindowProcW(WM_KEYUP, key, MAKELONG(nRepCnt, nFlags));
}

// Symbol: ?OnKeyUpEvent@COleControl@@UEAAXGG@Z
extern "C" void MS_ABI impl__OnKeyUpEvent_COleControl__UEAAXGG_Z(
    COleControl* /*pThis*/, unsigned short /*nChar*/,
    unsigned short /*nShiftState*/)
{
}

// Symbol: ?OnKillFocus@COleControl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_COleControl__IEAAXPEAVCWnd___Z(
    COleControl* pThis, CWnd* /*pNewWnd*/)
{
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (IOleControlSite* site = ControlSite(pThis)) site->OnFocus(FALSE);
}

// Symbol: ?OnLButtonDblClk@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonDblClk_COleControl__IEAAXGIVCPoint___Z(pThis, MK_LBUTTON, nFlags, pt);
}

// Symbol: ?OnLButtonDown@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(pThis, MK_LBUTTON, nFlags, pt);
}

// Symbol: ?OnLButtonUp@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(pThis, MK_LBUTTON, nFlags, pt);
}

// Symbol: ?OnMButtonDblClk@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMButtonDblClk_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonDblClk_COleControl__IEAAXGIVCPoint___Z(pThis, kMiddleButton, nFlags, pt);
}

// Symbol: ?OnMButtonDown@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMButtonDown_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(pThis, kMiddleButton, nFlags, pt);
}

// Symbol: ?OnMButtonUp@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMButtonUp_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(pThis, kMiddleButton, nFlags, pt);
}

// Symbol: ?OnMenuSelect@COleControl@@IEAAXIIPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__OnMenuSelect_COleControl__IEAAXIIPEAUHMENU_____Z(
    COleControl* pThis, unsigned int nItemID, unsigned int nFlags,
    HMENU /*hSysMenu*/)
{
    // Remember the item; its text appears when the menu is idle.
    if (nFlags == 0xFFFF) {
        pThis->m_nIDTracking = kIdleMessage;
        pThis->SendMessageW(kSetMessageString, pThis->m_nIDTracking, 0);
    } else if (!nItemID || (nFlags & (MF_SEPARATOR | MF_POPUP))) {
        pThis->m_nIDTracking = 0;
    } else {
        pThis->m_nIDTracking = nItemID;
    }
}

// Symbol: ?OnMouseActivate@COleControl@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_COleControl__IEAAHPEAVCWnd__II_Z(
    COleControl* pThis, CWnd* /*pDesktopWnd*/, unsigned int /*nHitTest*/,
    unsigned int /*message*/)
{
    // The click that activates the window also starts UI activation, which the
    // release of the button completes.
    if (pThis->m_bInPlaceActive && !pThis->m_bUIActive) pThis->m_bPendingUIActivation = TRUE;
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}

// Symbol: ?OnMouseMove@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int /*nFlags*/, unsigned long long pt)
{
    if (StockEvents(pThis) & kMouseMove)
        pThis->FireMouseMove(static_cast<short>(pThis->m_iButtonState), GetShiftState(), PtX(pt), PtY(pt));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnMove@COleControl@@IEAAXHH@Z
extern "C" void MS_ABI impl__OnMove_COleControl__IEAAXHH_Z(
    COleControl* pThis, int /*x*/, int /*y*/)
{
    if (pThis->IsSubclassedControl()) impl__Default_CWnd__IEAA_JXZ(pThis);
}

// COleControl::OnNcCalcSize leaves room for the UI-active border around the
// client area.
// Symbol: ?OnNcCalcSize@COleControl@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_COleControl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    COleControl* pThis, int /*bCalcValidRects*/, void* lpncsp)
{
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (const int border = TrackerBorder(pThis)) {
        ::InflateRect(&static_cast<NCCALCSIZE_PARAMS*>(lpncsp)->rgrc[0], -border, -border);
        PlaceFramedTracker(pThis);
    }
}

// Symbol: ?OnNcCreate@COleControl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_COleControl__IEAAHPEAUtagCREATESTRUCTW___Z(
    COleControl* pThis, void* /*lpcs*/)
{
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}

// Symbol: ?OnNcHitTest@COleControl@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_COleControl__IEAA_JVCPoint___Z(
    COleControl* pThis, unsigned long long point)
{
    const LRESULT hit = impl__Default_CWnd__IEAA_JXZ(pThis);
    if (hit != HTNOWHERE || !Tracker(pThis)) return hit;
    RECT window;
    ::GetWindowRect(pThis->m_hWnd, &window);
    return ::PtInRect(&window, UnpackPoint(point)) ? HTBORDER : HTNOWHERE;
}

// Symbol: ?OnNcLButtonDown@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcLButtonDown_COleControl__IEAAXIVCPoint___Z(COleControl* pThis, UINT hit, unsigned long long packed)
{
    ControlTracker* tracker = Tracker(pThis);
    if (hit != HTBORDER || !tracker) {
        impl__Default_CWnd__IEAA_JXZ(pThis);
        return;
    }
    // Dragging a handle moves or resizes the control in its container.
    CPoint point = UnpackPoint(packed);
    ::ScreenToClient(pThis->m_hWnd, reinterpret_cast<POINT*>(&point));
    CWnd* outer = impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(pThis);
    CWnd* parent = CWnd::FromHandle(::GetParent(outer->m_hWnd));
    if (!impl__Track_CRectTracker__QEAAHPEAVCWnd__VCPoint__H0_Z(tracker, pThis, PackPoint(point), FALSE, parent)) return;
    tracker = Tracker(pThis);
    if (!tracker) return;
    CRect rect(tracker->base.rect);
    ::MapWindowPoints(pThis->m_hWnd, parent->m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
    pThis->OnPosRectChange(rect);
}

// Symbol: ?OnNcPaint@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_COleControl__IEAAXXZ(COleControl* pThis)
{
    if (ControlTracker* tracker = Tracker(pThis)) {
        CWindowDC dc(pThis);
        CRect window, client;
        ::GetWindowRect(pThis->m_hWnd, window);
        ::GetClientRect(pThis->m_hWnd, client);
        ::MapWindowPoints(pThis->m_hWnd, nullptr, reinterpret_cast<POINT*>(&client), 2);
        ::ExcludeClipRect(dc.m_hDC, client.left - window.left, client.top - window.top, client.right - window.left, client.bottom - window.top);
        ::PatBlt(dc.m_hDC, 0, 0, window.Width(), window.Height(), WHITENESS);
        // Draw needs a DC without an origin, so the tracker moves for a moment.
        const CRect rect = tracker->base.rect;
        tracker->base.rect.OffsetRect(client.left - window.left, client.top - window.top);
        impl__Draw_CRectTracker__QEBAXPEAVCDC___Z(tracker, &dc);
        tracker->base.rect = rect;
        return;
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnOcmCtlColorBtn@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorBtn_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    return pThis->DefWindowProcW(WM_CTLCOLORBTN, wParam, lParam);
}

// Symbol: ?OnOcmCtlColorDlg@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorDlg_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    return pThis->DefWindowProcW(WM_CTLCOLORDLG, wParam, lParam);
}

// Symbol: ?OnOcmCtlColorEdit@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorEdit_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    return pThis->DefWindowProcW(WM_CTLCOLOREDIT, wParam, lParam);
}

// Symbol: ?OnOcmCtlColorListBox@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorListBox_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    return pThis->DefWindowProcW(WM_CTLCOLORLISTBOX, wParam, lParam);
}

// Symbol: ?OnOcmCtlColorMsgBox@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorMsgBox_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    return pThis->DefWindowProcW(WM_CTLCOLORMSGBOX, wParam, lParam);
}

// Symbol: ?OnOcmCtlColorScrollBar@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorScrollBar_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    return pThis->DefWindowProcW(WM_CTLCOLORSCROLLBAR, wParam, lParam);
}

// Symbol: ?OnOcmCtlColorStatic@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorStatic_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    return pThis->DefWindowProcW(WM_CTLCOLORSTATIC, wParam, lParam);
}

// Symbol: ?OnOpen@COleControl@@MEAAJHPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__OnOpen_COleControl__MEAAJHPEAUtagMSG___Z(COleControl* pThis, int tryInPlace, MSG* message)
{
    if (tryInPlace && !pThis->m_bOpen && SUCCEEDED(pThis->OnActivateInPlace(tryInPlace, message))) return S_OK;
    if (pThis->m_bOpen && pThis->m_pWndOpenFrame) {
        ::ShowWindow(pThis->m_pWndOpenFrame->m_hWnd, SW_SHOW);
        ::SetActiveWindow(pThis->m_pWndOpenFrame->m_hWnd);
        impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kShowWindow);
        return S_OK;
    }
    if (pThis->m_bInPlaceActive) Deactivate(pThis);
    CControlFrameWnd* created = pThis->CreateFrameWindow();
    CWnd* frame = reinterpret_cast<CWnd*>(created);
    if (!frame) return E_FAIL;
    pThis->m_pWndOpenFrame = frame;
    pThis->m_bOpen = TRUE;

    const SIZE size = HimetricToPixel(pThis->m_cxExtent, pThis->m_cyExtent);
    pThis->ResizeFrameWindow(size.cx, size.cy);
    CRect client;
    ::GetClientRect(frame->m_hWnd, client);
    if (!pThis->CreateControlWindow(frame->m_hWnd, client, client)) {
        pThis->m_bOpen = FALSE;
        pThis->m_pWndOpenFrame = nullptr;
        frame->DestroyWindow();
        return E_FAIL;
    }
    ::ShowWindow(impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(pThis)->m_hWnd, SW_SHOW);
    ::ShowWindow(frame->m_hWnd, SW_SHOW);
    ::SetActiveWindow(frame->m_hWnd);
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, kShowWindow);
    return S_OK;
}

// Symbol: ?OnPaint@COleControl@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnPaint_COleControl__IEAAXPEAVCDC___Z(
    COleControl* pThis, CDC* pDC)
{
    const bool lent = pDC != nullptr;   // a windowless control paints on the DC of the container
    if (pThis->m_bNoRedraw) {
        // The container said that the control already looks as it should.
        pThis->m_bNoRedraw = FALSE;
        if (!lent) ::ValidateRect(pThis->m_hWnd, nullptr);
        return;
    }
    // A subclassed control draws through DoSuperclassPaint.
    CRect bounds;
    pThis->GetClientRect(bounds);
    pThis->m_bOptimizedDraw = FALSE;
    if (lent) {
        const int saved = pDC->SaveDC();
        pThis->OnDraw(pDC, bounds, bounds);
        pDC->RestoreDC(saved);
        return;
    }
    CPaintDC dc(pThis);
    if (pThis->GetControlFlags() & kClipPaintDC) ::IntersectClipRect(dc.m_hDC, bounds.left, bounds.top, bounds.right, bounds.bottom);
    pThis->OnDraw(&dc, bounds, CRect(dc.m_ps.rcPaint));
}

// Symbol: ?OnQueryHitPoint@COleControl@@UEAAHKPEBUtagRECT@@UtagPOINT@@JPEAK@Z
extern "C" int MS_ABI impl__OnQueryHitPoint_COleControl__UEAAHKPEBUtagRECT__UtagPOINT__JPEAK_Z(
    COleControl* /*pThis*/, unsigned long dwAspect, const RECT* /*pRectBounds*/,
    unsigned long long /*ptlLoc*/, long /*lCloseHint*/, unsigned long* pHitResult)
{
    if (dwAspect != DVASPECT_CONTENT) return FALSE;
    *pHitResult = HITRESULT_HIT;
    return TRUE;
}

// Symbol: ?OnQueryHitRect@COleControl@@UEAAHKPEBUtagRECT@@0JPEAK@Z
extern "C" int MS_ABI impl__OnQueryHitRect_COleControl__UEAAHKPEBUtagRECT__0JPEAK_Z(
    COleControl* /*pThis*/, unsigned long dwAspect, const RECT* /*pRectBounds*/,
    const RECT* /*prcLoc*/, long /*lCloseHint*/, unsigned long* pHitResult)
{
    if (dwAspect != DVASPECT_CONTENT) return FALSE;
    *pHitResult = HITRESULT_HIT;
    return TRUE;
}

// Symbol: ?OnRButtonDblClk@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDblClk_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonDblClk_COleControl__IEAAXGIVCPoint___Z(pThis, MK_RBUTTON, nFlags, pt);
}

// Symbol: ?OnRButtonDown@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDown_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(pThis, MK_RBUTTON, nFlags, pt);
}

// Symbol: ?OnRButtonUp@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonUp_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(pThis, MK_RBUTTON, nFlags, pt);
}

// Symbol: ?OnReflectorDestroyed@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__OnReflectorDestroyed_COleControl__MEAAXXZ(
    COleControl* pThis)
{
    pThis->m_pReflect = nullptr;
}

// Symbol: ?OnRenderData@COleControl@@UEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__OnRenderData_COleControl__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(COleControl* control, FORMATETC* format, STGMEDIUM* medium)
{
    if (format->cfFormat == CF_METAFILEPICT)
        return impl__GetMetafileData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(control, format, medium);
    if (format->cfFormat == FormatOf(kPersistPropertySet))
        return impl__GetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(control, format, medium, &kPersistPropertySet);
    return FALSE;
}

// Symbol: ?OnRenderFileData@COleControl@@UEAAHPEAUtagFORMATETC@@PEAVCFile@@@Z
extern "C" int MS_ABI impl__OnRenderFileData_COleControl__UEAAHPEAUtagFORMATETC__PEAVCFile___Z(
    COleControl* /*pThis*/, FORMATETC* /*pFormatEtc*/, CFile* /*pFile*/)
{
    return FALSE;
}

// Symbol: ?OnRenderGlobalData@COleControl@@UEAAHPEAUtagFORMATETC@@PEAPEAX@Z
extern "C" int MS_ABI impl__OnRenderGlobalData_COleControl__UEAAHPEAUtagFORMATETC__PEAPEAX_Z(
    COleControl* /*pThis*/, FORMATETC* /*pFormatEtc*/, HGLOBAL* /*phGlobal*/)
{
    return FALSE;
}

// Symbol: ?OnSetCursor@COleControl@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_COleControl__IEAAHPEAVCWnd__II_Z(COleControl* pThis, CWnd* pWnd, UINT hit, UINT)
{
    ControlTracker* tracker = Tracker(pThis);
    (void)pWnd;
    if (!tracker) return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    if (hit == HTCLIENT) impl__Default_CWnd__IEAA_JXZ(pThis);
    else impl__SetCursor_CRectTracker__QEBAHPEAVCWnd__I_Z(tracker, pThis, HTCLIENT);
    return TRUE;
}

extern "C" int MS_ABI impl__SetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(COleControl*, FORMATETC*, STGMEDIUM*, const GUID*);
// Symbol: ?OnSetData@COleControl@@UEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" int MS_ABI impl__OnSetData_COleControl__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(COleControl* control, FORMATETC* format, STGMEDIUM* medium, BOOL release)
{
    (void)release;
    for (const GUID& set : {kPersistPropertySet, kStockPropertySet})
        if (format->cfFormat == FormatOf(set))
            return impl__SetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(control, format, medium, &set);
    return FALSE;
}

// Symbol: ?OnSetFocus@COleControl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_COleControl__IEAAXPEAVCWnd___Z(
    COleControl* pThis, CWnd* pOldWnd)
{
    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(pThis, pOldWnd);
    if (IOleControlSite* site = ControlSite(pThis)) site->OnFocus(TRUE);
}

// Symbol: ?OnSetMessageString@COleControl@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnSetMessageString_COleControl__IEAA_J_K_J_Z(COleControl* pThis, WPARAM id, LPARAM text)
{
    CString message;
    if (text) message = reinterpret_cast<const wchar_t*>(text);
    else if (id) pThis->GetMessageString(static_cast<UINT>(id), message);
    if (InPlaceFrame(pThis)) InPlaceFrame(pThis)->SetStatusText(message);
    const UINT previous = pThis->m_nIDLastMessage;
    pThis->m_nIDLastMessage = pThis->m_nIDTracking = static_cast<UINT>(id);
    return previous;
}

// Symbol: ?OnSetText@COleControl@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_COleControl__IEAAHPEB_W_Z(COleControl* pThis, const wchar_t* text)
{
    const wchar_t* value = text ? text : L"";
    if (CurrentText(pThis) == value) return 0;
    // One value behind two properties.
    if (!pThis->BoundPropertyRequestEdit(DISPID_CAPTION) || !pThis->BoundPropertyRequestEdit(DISPID_TEXT)) return -1;
    int result = 0;
    if (pThis->m_hWnd) result = static_cast<int>(pThis->DefWindowProcW(WM_SETTEXT, 0, reinterpret_cast<LPARAM>(text)));
    pThis->m_strText = value;
    pThis->m_bModified = TRUE;
    pThis->OnTextChanged();
    pThis->BoundPropertyChanged(DISPID_CAPTION);
    pThis->BoundPropertyChanged(DISPID_TEXT);
    return result;
}

// Symbol: ?OnShowToolBars@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowToolBars_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (InPlaceFrame(pThis)) InPlaceFrame(pThis)->SetBorderSpace(nullptr);
}

// Symbol: ?OnShowWindow@COleControl@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_COleControl__IEAAXHI_Z(
    COleControl* pThis, BOOL /*bShow*/, UINT /*nStatus*/)
{
    if (pThis->IsSubclassedControl()) impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnSize@COleControl@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_COleControl__IEAAXIHH_Z(
    COleControl* pThis, UINT /*nType*/, int /*cx*/, int /*cy*/)
{
    if (pThis->IsSubclassedControl()) impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnSysKeyDown@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnSysKeyDown_COleControl__IEAAXIII_Z(
    COleControl* pThis, UINT nChar, UINT nRepCnt, UINT nFlags)
{
    USHORT key = static_cast<USHORT>(nChar);
    impl__KeyDown_COleControl__IEAAXPEAG_Z(pThis, &key);
    if (key) pThis->DefWindowProcW(WM_SYSKEYDOWN, key, MAKELONG(nRepCnt, nFlags));
}

// Symbol: ?OnSysKeyUp@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnSysKeyUp_COleControl__IEAAXIII_Z(
    COleControl* pThis, UINT nChar, UINT nRepCnt, UINT nFlags)
{
    USHORT key = static_cast<USHORT>(nChar);
    impl__KeyUp_COleControl__IEAAXPEAG_Z(pThis, &key);
    if (key) pThis->DefWindowProcW(WM_SYSKEYUP, key, MAKELONG(nRepCnt, nFlags));
}

// Symbol: ?OnTextChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnTextChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
}

// Symbol: ?OnWindowlessMessage@COleControl@@UEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnWindowlessMessage_COleControl__UEAAHI_K_JPEA_J_Z(
    COleControl* pThis, UINT message, WPARAM wParam, LPARAM lParam,
    LRESULT* plResult)
{
    if (message >= WM_MOUSEFIRST && message <= WM_MOUSELAST) {
        POINT point{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        pThis->ParentToClient(pThis->m_rcPos, &point, FALSE);
        lParam = MAKELPARAM(point.x, point.y);
    }
    return impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z(pThis, message, wParam, lParam, plResult);
}

// Symbol: ?ParentToClient@COleControl@@UEBAIPEBUtagRECT@@PEAUtagPOINT@@H@Z
extern "C" unsigned int MS_ABI impl__ParentToClient_COleControl__UEBAIPEBUtagRECT__PEAUtagPOINT__H_Z(
    const COleControl* pThis, const RECT* pRectBounds, POINT* pPoint,
    int bHitTest)
{
    CRect bounds(pRectBounds ? *pRectBounds : ToRect(pThis->m_rcPos));
    long dx = 0, dy = 0;
    pThis->GetClientOffset(&dx, &dy);
    UINT hit = 0;
    if (bHitTest && bounds.PtInRect(*pPoint)) {
        bounds.DeflateRect(dx, dy);
        hit = bounds.PtInRect(*pPoint) ? HTCLIENT : HTBORDER;
        bounds.InflateRect(dx, dy);
    }
    pPoint->x -= bounds.left + dx;
    pPoint->y -= bounds.top + dy;
    return hit;
}

// Symbol: ?PostModalDialog@COleControl@@QEAAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__PostModalDialog_COleControl__QEAAXPEAUHWND_____Z(COleControl* pThis, HWND hWndParent)
{
    if (InPlaceFrame(pThis)) InPlaceFrame(pThis)->EnableModeless(TRUE);
    if (hWndParent) ::EnableWindow(hWndParent, TRUE);
}

// Symbol: ?PreModalDialog@COleControl@@QEAAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__PreModalDialog_COleControl__QEAAXPEAUHWND_____Z(COleControl* pThis, HWND hWndParent)
{
    if (hWndParent) ::EnableWindow(hWndParent, FALSE);
    if (InPlaceFrame(pThis)) InPlaceFrame(pThis)->EnableModeless(FALSE);
}

// Symbol: ?QueryDefHandler@COleControl@@IEAAPEAXAEBU_GUID@@@Z
extern "C" void* MS_ABI impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(
    COleControl* pThis, const GUID& iid)
{
    // The default handler of OLE is aggregated; it keeps cached presentations.
    if (!pThis->m_pDefIUnknown) {
        CLSID classId = CLSID_NULL;
        if (FAILED(pThis->GetClassID(&classId))) return nullptr;
        void* handler = nullptr;
        if (FAILED(::OleCreateDefaultHandler(classId, impl__GetControllingUnknown_CCmdTarget__QEAAPEAUIUnknown__XZ(pThis), IID_IUnknown, &handler)))
            return nullptr;
        pThis->m_pDefIUnknown = static_cast<IUnknown*>(handler);
    }
    void* result = nullptr;
    if (FAILED(pThis->m_pDefIUnknown->QueryInterface(iid, &result))) return nullptr;
    // Interfaces of an aggregated object count on the outer one, which would
    // never be released.
    impl__ExternalRelease_CCmdTarget__QEAAKXZ(pThis);
    return result;
}

// Symbol: ?RecreateControlWindow@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__RecreateControlWindow_COleControl__QEAAXXZ(COleControl* pThis)
{
    if (pThis->m_bInPlaceActive) {
        const BOOL uiActive = pThis->m_bUIActive;
        Deactivate(pThis);
        pThis->DestroyWindow();
        pThis->OnActivateInPlace(uiActive, nullptr);
        return;
    }
    pThis->DestroyWindow();
    if (pThis->m_bOpen && pThis->m_pWndOpenFrame) {
        CRect client;
        ::GetClientRect(pThis->m_pWndOpenFrame->m_hWnd, client);
        pThis->CreateControlWindow(pThis->m_pWndOpenFrame->m_hWnd, client, client);
    } else {
        CreateIdleWindow(pThis);
    }
}

// Symbol: ?Refresh@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__Refresh_COleControl__QEAAXXZ(COleControl* pThis)
{
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
    if (pThis->m_hWnd) ::UpdateWindow(pThis->m_hWnd);
}

// Symbol: ?ReleaseCaches@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__ReleaseCaches_COleControl__IEAAXXZ(COleControl* pThis)
{
    // Their references were given back when they were queried.
    if (!pThis->m_pDefIUnknown) return;
    for (void** member : {&pThis->m_pDefIPersistStorage, &pThis->m_pDefIViewObject, &pThis->m_pDefIOleCache})
        *member = nullptr;
    ReleaseMember(pThis->m_pDefIUnknown);
}

// COleControl::ReleaseDC gives a windowless DC back to the site with the
// origin it arrived with and returns the site's result.
// Symbol: ?ReleaseDC@COleControl@@QEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__ReleaseDC_COleControl__QEAAHPEAVCDC___Z(
    COleControl* pThis, CDC* pDC)
{
    IOleInPlaceSiteWindowless* site = WindowlessSite(pThis);
    if (!site) return ::ReleaseDC(pThis->m_hWnd, pDC->m_hDC);
    HDC dc = static_cast<ControlDC*>(pDC)->Return();
    delete pDC;
    return site->ReleaseDC(dc);
}

// Symbol: ?RemoveFrameLevelUI@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__RemoveFrameLevelUI_COleControl__MEAAXXZ(COleControl* pThis)
{
    pThis->OnHideToolBars();
    const UIActiveInfo* info = MenuInfo(pThis);
    if (info && InPlaceFrame(pThis)) InPlaceFrame(pThis)->RemoveMenus(info->menu);
    pThis->DestroySharedMenu();
}

// Symbol: ?ReparentControlWindow@COleControl@@UEAAXPEAUHWND__@@0@Z
extern "C" void MS_ABI impl__ReparentControlWindow_COleControl__UEAAXPEAUHWND____0_Z(
    COleControl* /*pThis*/, HWND hWnd, HWND hWndNewParent)
{
    ::SetParent(hWnd, hWndNewParent);
}

// Symbol: ?ResetStockProps@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__ResetStockProps_COleControl__QEAAXXZ(COleControl* pThis)
{
    const DWORD own = StockProperties(pThis);
    if (own & (kCaption | kText)) pThis->SetText(nullptr);
    if (own & kForeColor) pThis->m_clrForeColor = pThis->AmbientForeColor();
    if (own & kBackColor) pThis->m_clrBackColor = pThis->AmbientBackColor();
    if (own & kFont) {
        const Ref<IFontDisp> ambient(pThis->AmbientFont());
        impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&pThis->m_font, nullptr, ambient.Get());
        pThis->OnFontChanged();
    }
    if (own & kBorderStyle) pThis->m_sBorderStyle = 0;
    if (own & kEnabled) pThis->m_bEnabled = TRUE;
    if (own & kAppearance) pThis->m_sAppearance = static_cast<short>(pThis->AmbientAppearance());
}

// Symbol: ?ResetVersion@COleControl@@QEAAXK@Z
extern "C" void MS_ABI impl__ResetVersion_COleControl__QEAAXK_Z(
    COleControl* pThis, unsigned long dwVersion)
{
    pThis->m_dwVersionLoaded = dwVersion;
}

// Symbol: ?ResizeFrameWindow@COleControl@@MEAAXHH@Z
extern "C" void MS_ABI impl__ResizeFrameWindow_COleControl__MEAAXHH_Z(COleControl* pThis, int cx, int cy)
{
    CWnd* frame = pThis->m_pWndOpenFrame;
    if (!frame) return;
    CRect window, client;
    ::GetWindowRect(frame->m_hWnd, window);
    ::GetClientRect(frame->m_hWnd, client);
    ::SetWindowPos(frame->m_hWnd, nullptr, 0, 0, window.Width() - client.Width() + cx, window.Height() - client.Height() + cy,
                   SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// Symbol: ?ResizeOpenControl@COleControl@@IEAAXHH@Z
extern "C" void MS_ABI impl__ResizeOpenControl_COleControl__IEAAXHH_Z(COleControl* pThis, int cx, int cy)
{
    CWnd* outer = impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(pThis);
    if (outer->m_hWnd)
        ::SetWindowPos(outer->m_hWnd, nullptr, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    pThis->ResizeFrameWindow(cx, cy);
}

// Symbol: ?SaveState@COleControl@@IEAAJPEAUIStream@@@Z
extern "C" long MS_ABI impl__SaveState_COleControl__IEAAJPEAUIStream___Z(COleControl* pThis, IStream* stream)
{
    try {
        UseArchive(stream, CArchive::store, [=](CArchive& archive) { pThis->Serialize(archive); });
    } catch (CException* error) {
        return ErrorOf(error);
    }
    return S_OK;
}

// Symbol: ?ScrollWindow@COleControl@@QEAAXHHPEBUtagRECT@@0@Z
extern "C" void MS_ABI impl__ScrollWindow_COleControl__QEAAXHHPEBUtagRECT__0_Z(
    COleControl* pThis, int dx, int dy, const RECT* lpRect,
    const RECT* lpClipRect)
{
    IOleInPlaceSiteWindowless* site = WindowlessSite(pThis);
    if (!site) {
        if (pThis->m_hWnd) impl__ScrollWindow_CWnd__QEAAXHHPEBUtagRECT__0_Z(pThis, dx, dy, lpRect, lpClipRect);
        return;
    }
    const CPoint origin = ClientOrigin(pThis);
    CRect scroll, clip;
    if (lpRect) { scroll = *lpRect; scroll.OffsetRect(origin); }
    if (lpClipRect) { clip = *lpClipRect; clip.OffsetRect(origin); }
    site->ScrollRect(dx, dy, lpRect ? static_cast<const RECT*>(scroll) : nullptr, lpClipRect ? static_cast<const RECT*>(clip) : nullptr);
}

// Symbol: ?SelectFontObject@COleControl@@QEAAPEAVCFont@@PEAVCDC@@AEAVCFontHolder@@@Z
extern "C" CFont* MS_ABI impl__SelectFontObject_COleControl__QEAAPEAVCFont__PEAVCDC__AEAVCFontHolder___Z(COleControl* pThis, CDC* pDC, CFontHolder& font)
{
    return impl__Select_CFontHolder__QEAAPEAVCFont__PEAVCDC__JJ_Z(&font, pDC, pThis->m_rcBounds.Height(), pThis->m_cyExtent);
}

// Symbol: ?SelectStockFont@COleControl@@QEAAPEAVCFont@@PEAVCDC@@@Z
extern "C" CFont* MS_ABI impl__SelectStockFont_COleControl__QEAAPEAVCFont__PEAVCDC___Z(COleControl* pThis, CDC* pDC)
{
    return impl__Select_CFontHolder__QEAAPEAVCFont__PEAVCDC__JJ_Z(&pThis->m_font, pDC, pThis->m_rcBounds.Height(), pThis->m_cyExtent);
}

// Symbol: ?SendAdvise@COleControl@@IEAAXI@Z
extern "C" void MS_ABI impl__SendAdvise_COleControl__IEAAXI_Z(COleControl* pThis, unsigned int code)
{
    switch (code) {
    case kSaved:
        if (pThis->m_pOleAdviseHolder) pThis->m_pOleAdviseHolder->SendOnSave();
        break;
    case kClosed:
        if (pThis->m_pOleAdviseHolder) pThis->m_pOleAdviseHolder->SendOnClose();
        break;
    case kSaveObject:
        if (pThis->m_pClientSite && pThis->m_bModified) pThis->m_pClientSite->SaveObject();
        break;
    case kDataChanged:
        if (pThis->m_pDataAdviseHolder)
            pThis->m_pDataAdviseHolder->SendOnDataChange(Part<IDataObject>(pThis->m_xDataObject), 0, 0);
        break;
    case kShowWindow:
        if (pThis->m_pClientSite) pThis->m_pClientSite->OnShowWindow(TRUE);
        break;
    case kHideWindow:
        if (pThis->m_pClientSite) pThis->m_pClientSite->OnShowWindow(FALSE);
        break;
    case kShowObject:
        if (pThis->m_pClientSite) pThis->m_pClientSite->ShowObject();
        break;
    case kViewChanged:
        if (AdviseInfo* info = ViewAdvise(pThis); info && info->sink) info->sink->OnViewChange(DVASPECT_CONTENT, -1);
        break;
    }
}

// Symbol: ?SerializeExtent@COleControl@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SerializeExtent_COleControl__QEAAXAEAVCArchive___Z(COleControl* control, CArchive* archive)
{
    if (archive->IsStoring()) {
        *archive << control->m_cxExtent << control->m_cyExtent;
        return;
    }
    long cx = 0, cy = 0;
    *archive >> cx >> cy;
    LoadExtent(control, cx, cy);
}

// Symbol: ?SerializeStockProps@COleControl@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SerializeStockProps_COleControl__QEAAXAEAVCArchive___Z(COleControl* control, CArchive* archive)
{
    const LoadedWindowState state(control);
    const bool storing = archive->IsStoring();
    const DWORD own = StockProperties(control);
    DWORD stored = own;
    if (storing) *archive << stored; else *archive >> stored;
    if (stored & (kCaption | kText)) {
        if (storing) {
            *archive << CurrentText(control);
        } else {
            CString text;
            *archive >> text;
            control->SetText(text);
        }
    } else if (!storing) {
        control->SetText(nullptr);
    }
    if (stored & kForeColor) {
        if (storing) *archive << control->m_clrForeColor; else *archive >> control->m_clrForeColor;
    } else if (!storing) {
        control->m_clrForeColor = control->AmbientForeColor();
    }
    if (stored & kBackColor) {
        if (storing) *archive << control->m_clrBackColor; else *archive >> control->m_clrBackColor;
    } else if (!storing) {
        control->m_clrBackColor = control->AmbientBackColor();
    }
    if (stored & kFont) {
        ArchiveExchange exchange(*archive);
        const Ref<IFontDisp> ambient(storing ? nullptr : control->AmbientFont());
        impl__PX_Font__YAHPEAVCPropExchange__PEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(&exchange, L"", &control->m_font, nullptr, ambient.Get());
        if (!storing) control->OnFontChanged();
    } else if (!storing) {
        const Ref<IFontDisp> ambient(control->AmbientFont());
        impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&control->m_font, nullptr, ambient.Get());
        control->OnFontChanged();
    }
    if (stored & kBorderStyle) {
        if (storing) *archive << control->m_sBorderStyle; else *archive >> control->m_sBorderStyle;
    } else if (!storing) {
        control->m_sBorderStyle = 0;
    }
    if (stored & kEnabled) {
        if (storing) *archive << control->m_bEnabled; else *archive >> control->m_bEnabled;
    } else if (!storing) {
        control->m_bEnabled = TRUE;
    }
    if (stored & kAppearance) {
        if (storing) *archive << control->m_sAppearance; else *archive >> control->m_sAppearance;
    } else if (!storing) {
        control->m_sAppearance = 0;
    }
    if (!storing) state.Apply();
}

// Symbol: ?SerializeVersion@COleControl@@QEAAKAEAVCArchive@@KH@Z
extern "C" unsigned long MS_ABI impl__SerializeVersion_COleControl__QEAAKAEAVCArchive__KH_Z(COleControl* control, CArchive* archive, unsigned long version, int convertDefault)
{
    if (archive->IsStoring()) {
        const DWORD written = convertDefault ? version : control->m_dwVersionLoaded;
        *archive << written;
        return written;
    }
    *archive >> control->m_dwVersionLoaded;
    return control->m_dwVersionLoaded;
}

// Symbol: ?SetFocus@COleControl@@QEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl* control)
{
    IOleInPlaceSiteWindowless* site = WindowlessSite(control);
    if (!site) return control->m_hWnd ? impl__SetFocus_CWnd__QEAAPEAV1_XZ(control) : nullptr;
    CWnd* previous = impl__GetFocus_COleControl__QEAAPEAVCWnd__XZ(control);
    site->SetFocus(TRUE);
    return previous;
}

// Symbol: ?SetInitialDataFormats@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__SetInitialDataFormats_COleControl__MEAAXXZ(COleControl* control)
{
    COleControl::CControlDataSource* source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(control);
    FORMATETC format{CF_METAFILEPICT, nullptr, DVASPECT_CONTENT, -1, TYMED_MFPICT};
    impl__DelayRenderData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(source, format.cfFormat, &format);
    format.cfFormat = FormatOf(kPersistPropertySet);
    format.tymed = TYMED_ISTREAM | TYMED_ISTORAGE;
    impl__DelayRenderData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(source, format.cfFormat, &format);
    impl__DelaySetData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(source, format.cfFormat, &format);
    format.cfFormat = FormatOf(kStockPropertySet);
    impl__DelaySetData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(source, format.cfFormat, &format);
}

// Symbol: ?SetNotPermitted@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__SetNotPermitted_COleControl__QEAAXXZ(COleControl* control)
{
    impl__ThrowError_COleControl__QEAAXJII_Z(control, CTL_E_SETNOTPERMITTED, kSetNotPermitted, static_cast<UINT>(-1));
}

// Symbol: ?SetNotSupported@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__SetNotSupported_COleControl__QEAAXXZ(COleControl* control)
{
    impl__ThrowError_COleControl__QEAAXJII_Z(control, CTL_E_SETNOTSUPPORTED, kSetNotSupported, static_cast<UINT>(-1));
}

// Symbol: ?SetPropsetData@COleControl@@IEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@AEBU_GUID@@@Z
extern "C" int MS_ABI impl__SetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(
    COleControl* control, FORMATETC* format, STGMEDIUM* medium, const GUID* id)
{
    (void)format;
    Ref<IStream> opened;
    IStorage* storage = nullptr;
    IStream* stream = nullptr;
    if (medium->tymed == TYMED_ISTORAGE) {
        storage = medium->pstg;
        if (FAILED(storage->OpenStream(kContents, nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &opened))) return FALSE;
        stream = opened.Get();
    } else if (medium->tymed == TYMED_ISTREAM) {
        stream = medium->pstm;
    } else {
        return FALSE;
    }
    PropertySet set(CLSID_NULL);
    if (!impl__ReadFromStream_CPropertySet__QEAAHPEAUIStream___Z(set.storage, stream)) return FALSE;
    GUID copy = *id;
    void* section = impl__GetSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(set.storage, &copy);
    if (!section) return FALSE;
    return SUCCEEDED(LoadWith(control, [=] {
        SectionExchange exchange(section, storage, TRUE);
        control->DoPropExchange(&exchange);
    }));
}

// Symbol: ?SetRectInContainer@COleControl@@QEAAHPEBUtagRECT@@@Z
extern "C" int MS_ABI impl__SetRectInContainer_COleControl__QEAAHPEBUtagRECT___Z(COleControl* control, const RECT* rect)
{
    return SUCCEEDED(control->OnPosRectChange(rect));
}

// Symbol: ?ThrowError@COleControl@@QEAAXJII@Z
extern "C" void MS_ABI impl__ThrowError_COleControl__QEAAXJII_Z(
    COleControl* pThis, long scode, unsigned int nDescriptionID, unsigned int nHelpID) {
    (void)pThis;
    wchar_t text[256] = L"";
    impl__AfxLoadString__YAHIPEA_WI_Z(nDescriptionID, text, static_cast<UINT>(std::size(text)));
    ThrowControlError(scode, text, nHelpID == static_cast<UINT>(-1) ? nDescriptionID : nHelpID);
}

// Symbol: ?ThrowError@COleControl@@QEAAXJPEB_WI@Z
extern "C" void MS_ABI impl__ThrowError_COleControl__QEAAXJPEB_WI_Z(
    COleControl* pThis, long scode, const wchar_t* description, unsigned int nHelpID) {
    (void)pThis;
    ThrowControlError(scode, description, nHelpID);
}

// Symbol: ?TransformCoords@COleControl@@QEAAXPEAU_POINTL@@PEAUtagPOINTF@@K@Z
extern "C" void MS_ABI impl__TransformCoords_COleControl__QEAAXPEAU_POINTL__PEAUtagPOINTF__K_Z(COleControl* control, POINTL* himetric, POINTF* container, unsigned long flags)
{
    IOleControlSite* site = ControlSite(control);
    if (site && SUCCEEDED(site->TransformCoords(himetric, container, flags))) return;
    // Without the container a unit is a unit.
    if (flags & XFORMCOORDS_HIMETRICTOCONTAINER) {
        container->x = static_cast<float>(himetric->x);
        container->y = static_cast<float>(himetric->y);
    } else {
        himetric->x = static_cast<long>(container->x);
        himetric->y = static_cast<long>(container->y);
    }
}

// Symbol: ?TranslateColor@COleControl@@QEAAKKPEAUHPALETTE__@@@Z
extern "C" unsigned long MS_ABI impl__TranslateColor_COleControl__QEAAKKPEAUHPALETTE_____Z(COleControl* /*control*/, unsigned long color, HPALETTE palette)
{
    COLORREF result = 0;
    ::OleTranslateColor(color, palette, &result);
    return result;
}

// Symbol: ?WillAmbientsBeValidDuringLoad@COleControl@@QEAAHXZ
extern "C" int MS_ABI impl__WillAmbientsBeValidDuringLoad_COleControl__QEAAHXZ(COleControl* control)
{
    return control->m_bCountOnAmbients;
}

// Symbol: ?WindowProc@COleControl@@UEAA_JI_K_J@Z
extern "C" __int64 MS_ABI impl__WindowProc_COleControl__UEAA_JI_K_J_Z(COleControl* control, unsigned int message, unsigned __int64 wParam, __int64 lParam)
{
    ModuleScope scope(control);
    const KeepAlive alive(control);
    LRESULT result = 0;
    if (impl__IgnoreWindowMessage_COleControl__IEAAHI_K_JPEA_J_Z(control, message, wParam, lParam, &result)) return result;
    // The container of a simple frame control sees the messages before and after.
    ISimpleFrameSite* frame = control->m_bSimpleFrame ? SimpleFrameSite(control) : nullptr;
    if (!frame) return impl__WindowProc_CWnd__MEAA_JI_K_J_Z(control, message, wParam, lParam);
    frame->AddRef();
    const Ref<ISimpleFrameSite> keep(frame);
    HWND window = control->m_hWnd;
    DWORD cookie = 0;
    if (frame->PreMessageFilter(window, message, wParam, lParam, &result, &cookie) == S_OK) {
        result = impl__WindowProc_CWnd__MEAA_JI_K_J_Z(control, message, wParam, lParam);
        frame->PostMessageFilter(window, message, wParam, lParam, &result, cookie);
    }
    return result;
}

// Symbol: ?Advise@XOleObject@COleControl@@UEAAJPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__Advise_XOleObject_COleControl__UEAAJPEAUIAdviseSink__PEAK_Z(
    void* pItf, IAdviseSink* pAdvSink, unsigned long* pdwConnection)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    if (!control->m_pOleAdviseHolder && FAILED(::CreateOleAdviseHolder(&control->m_pOleAdviseHolder))) return E_OUTOFMEMORY;
    return control->m_pOleAdviseHolder->Advise(pAdvSink, pdwConnection);
}

// Symbol: ?Cache@XOleCache@COleControl@@UEAAJPEAUtagFORMATETC@@KPEAK@Z
extern "C" long MS_ABI impl__Cache_XOleCache_COleControl__UEAAJPEAUtagFORMATETC__KPEAK_Z(
    void* pItf, FORMATETC* pformatetc, unsigned long advf, unsigned long* pdwConnection)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleCache);
    ModuleScope scope(control);
    IOleCache* cache = DefaultCache(control);
    return cache ? cache->Cache(pformatetc, advf, pdwConnection) : E_NOTIMPL;
}

// Symbol: ?Close@XOleObject@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__Close_XOleObject_COleControl__UEAAJK_Z(void* pItf, unsigned long dwSaveOption)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    ModuleScope scope(control);
    // The container may let go of the control while it is closed.
    impl__ExternalAddRef_CCmdTarget__QEAAKXZ(control);
    control->OnClose(dwSaveOption);
    impl__ExternalRelease_CCmdTarget__QEAAKXZ(control);
    return S_OK;
}

// Symbol: ?ContextSensitiveHelp@XOleInPlaceActiveObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?ContextSensitiveHelp@XOleInPlaceObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceObject_COleControl__UEAAJH_Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?DAdvise@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@KPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__DAdvise_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z(
    void* pItf, FORMATETC* pFormatetc, unsigned long advf, IAdviseSink* pAdvSink,
    unsigned long* pdwConnection)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    if (!control->m_pDataAdviseHolder && FAILED(::CreateDataAdviseHolder(&control->m_pDataAdviseHolder))) return E_OUTOFMEMORY;
    return control->m_pDataAdviseHolder->Advise(Part<IDataObject>(control->m_xDataObject), pFormatetc, advf, pAdvSink, pdwConnection);
}

// Symbol: ?DUnadvise@XDataObject@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__DUnadvise_XDataObject_COleControl__UEAAJK_Z(void* pItf, unsigned long dwConnection)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    return control->m_pDataAdviseHolder ? control->m_pDataAdviseHolder->Unadvise(dwConnection) : E_FAIL;
}

// Symbol: ?DoVerb@XOleObject@COleControl@@UEAAJJPEAUtagMSG@@PEAUIOleClientSite@@JPEAUHWND__@@PEBUtagRECT@@@Z
extern "C" long MS_ABI impl__DoVerb_XOleObject_COleControl__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(
    void* pItf, long iVerb, MSG* lpmsg, IOleClientSite* pActiveSite, long lindex,
    HWND hwndParent, const RECT* lprcPosRect)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    ModuleScope scope(control);
    // Verbs of the control itself come first.
    if (control->OnDoVerb(iVerb, lpmsg, hwndParent, lprcPosRect)) return S_OK;
    switch (iVerb) {
    case OLEIVERB_PRIMARY:
    case OLEIVERB_INPLACEACTIVATE:
    case OLEIVERB_UIACTIVATE:
        if (control->m_bOpen && iVerb != OLEIVERB_PRIMARY) return OLE_E_NOT_INPLACEACTIVE;
        control->m_rcPos = lprcPosRect ? CRect(*lprcPosRect) : CRect(0, 0, 0, 0);
        return control->OnActivateInPlace(iVerb != OLEIVERB_INPLACEACTIVATE, lpmsg);
    case OLEIVERB_SHOW:
        return control->OnOpen(iVerb, lpmsg);
    case OLEIVERB_OPEN:
        return control->OnOpen(FALSE, lpmsg);
    case OLEIVERB_HIDE:
        if (control->m_bUIActive) InPlaceObjectPart(control)->UIDeactivate();
        return control->OnHide();
    case OLEIVERB_PROPERTIES:
        return control->OnProperties(lpmsg, hwndParent, lprcPosRect) ? S_OK : E_FAIL;
    }
    if (iVerb <= 0) return E_NOTIMPL;
    // An unknown verb of the control means the primary one.
    const HRESULT result = OleObjectPart(control)->DoVerb(OLEIVERB_PRIMARY, lpmsg, pActiveSite, lindex, hwndParent, lprcPosRect);
    return FAILED(result) ? result : OLEOBJ_S_INVALIDVERB;
}

// Symbol: ?Draw@XViewObject@COleControl@@UEAAJKJPEAXPEAUtagDVTARGETDEVICE@@PEAUHDC__@@2PEBU_RECTL@@3P6AH_K@Z4@Z
extern "C" long MS_ABI impl__Draw_XViewObject_COleControl__UEAAJKJPEAXPEAUtagDVTARGETDEVICE__PEAUHDC____2PEBU_RECTL__3P6AH_K_Z4_Z(
    void* pItf, unsigned long dwDrawAspect, long lindex, void* pvAspect, DVTARGETDEVICE* ptd,
    HDC hicTargetDev, HDC hdcDraw, const RECTL* lprcBounds, const RECTL* lprcWBounds,
    BOOL (STDMETHODCALLTYPE* pfnContinue)(ULONG_PTR), ULONG_PTR dwContinue)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    ModuleScope scope(control);
    if (dwDrawAspect != DVASPECT_CONTENT) {
        // The other aspects can only come from the cache.
        if (!control->m_pDefIViewObject)
            control->m_pDefIViewObject = impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(control, IID_IViewObject);
        auto* handler = static_cast<IViewObject*>(control->m_pDefIViewObject);
        return handler ? handler->Draw(dwDrawAspect, lindex, pvAspect, ptd, hicTargetDev, hdcDraw, lprcBounds, lprcWBounds,
                                       pfnContinue, dwContinue) : OLE_E_BLANK;
    }
    // A container may leave out the bounds of an active windowless control.
    if (!lprcBounds && !WindowlessSite(control)) return E_INVALIDARG;
    CRect bounds(lprcBounds ? *reinterpret_cast<const RECT*>(lprcBounds) : ToRect(control->m_rcPos));
    const auto* info = static_cast<const DVASPECTINFO*>(pvAspect);
    // The container may restore selected objects itself.
    control->m_bOptimizedDraw = info && info->cb >= sizeof(DVASPECTINFO) && (info->dwFlags & DVASPECTINFOFLAG_CANOPTIMIZE) &&
                                (control->GetControlFlags() & kCanOptimizeDraw);
    if (::GetDeviceCaps(hdcDraw, TECHNOLOGY) == DT_METAFILE) {
        CMetaFileDC dc;
        impl__Attach_CDC__QEAAHPEAUHDC_____Z(&dc, hdcDraw);
        HDC screen = ::GetDC(nullptr);
        dc.SetAttribDC(screen);
        (void)lprcWBounds;
        dc.SaveDC();
        impl__DrawMetafile_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(control, &dc, bounds);
        dc.RestoreDC(-1);
        dc.ReleaseAttribDC();
        ::ReleaseDC(nullptr, screen);
        impl__Detach_CDC__QEAAPEAUHDC____XZ(&dc);
    } else {
        // Controls draw in pixels, whatever the container uses.
        ::LPtoDP(hdcDraw, reinterpret_cast<POINT*>(&bounds), 2);
        CDC dc;
        impl__Attach_CDC__QEAAHPEAUHDC_____Z(&dc, hdcDraw);
        dc.SaveDC();
        dc.SetViewportOrg(0, 0);
        dc.SetWindowOrg(0, 0);
        dc.SetMapMode(MM_TEXT);
        impl__DrawContent_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(control, &dc, bounds);
        dc.RestoreDC(-1);
        impl__Detach_CDC__QEAAPEAUHDC____XZ(&dc);
    }
    control->m_bOptimizedDraw = FALSE;
    return S_OK;
}

// Symbol: ?EnableModeless@XOleInPlaceActiveObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__EnableModeless_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(int p0) {
    return 0;
}

// Symbol: ?EnumAdvise@XOleObject@COleControl@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumAdvise_XOleObject_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pItf, IEnumSTATDATA** ppenumAdvise)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    return control->m_pOleAdviseHolder ? control->m_pOleAdviseHolder->EnumAdvise(ppenumAdvise) : E_FAIL;
}

// Symbol: ?EnumCache@XOleCache@COleControl@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumCache_XOleCache_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pItf, IEnumSTATDATA** ppenum)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleCache);
    ModuleScope scope(control);
    IOleCache* cache = DefaultCache(control);
    return cache ? cache->EnumCache(ppenum) : E_NOTIMPL;
}

// Symbol: ?EnumDAdvise@XDataObject@COleControl@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumDAdvise_XDataObject_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pItf, IEnumSTATDATA** ppenum)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    *ppenum = nullptr;
    return control->m_pDataAdviseHolder ? control->m_pDataAdviseHolder->EnumAdvise(ppenum) : E_FAIL;
}

// Symbol: ?EnumFormatEtc@XDataObject@COleControl@@UEAAJKPEAPEAUIEnumFORMATETC@@@Z
extern "C" long MS_ABI impl__EnumFormatEtc_XDataObject_COleControl__UEAAJKPEAPEAUIEnumFORMATETC___Z(void* pItf, DWORD direction, IEnumFORMATETC** formats)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    ModuleScope scope(control);
    IDataObject& source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(control)->m_xDataObject;
    return source.EnumFormatEtc(direction, formats);
}

// Symbol: ?EnumVerbs@XOleObject@COleControl@@UEAAJPEAPEAUIEnumOLEVERB@@@Z
extern "C" long MS_ABI impl__EnumVerbs_XOleObject_COleControl__UEAAJPEAPEAUIEnumOLEVERB___Z(
    void* pItf, IEnumOLEVERB** ppEnumOleVerb)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    ModuleScope scope(control);
    *ppEnumOleVerb = nullptr;
    return control->OnEnumVerbs(ppEnumOleVerb) ? S_OK : OLEOBJ_E_NOVERBS;
}

// Symbol: ?Freeze@XViewObject@COleControl@@UEAAJKJPEAXPEAK@Z
extern "C" long MS_ABI impl__Freeze_XViewObject_COleControl__UEAAJKJPEAXPEAK_Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?FreezeEvents@XOleControl@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__FreezeEvents_XOleControl_COleControl__UEAAJH_Z(void* pItf, int bFreeze)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleControl);
    ModuleScope scope(control);
    // Nested calls count; the control hears of the first and the last one.
    if (bFreeze) {
        if (!control->m_cEventsFrozen++) control->OnFreezeEvents(TRUE);
    } else if (!--control->m_cEventsFrozen) {
        control->OnFreezeEvents(FALSE);
    }
    return S_OK;
}

// Symbol: ?GetActivationPolicy@XPointerInactive@COleControl@@UEAAJPEAK@Z
extern "C" long MS_ABI impl__GetActivationPolicy_XPointerInactive_COleControl__UEAAJPEAK_Z(
    void* pItf, unsigned long* pdwPolicy)
{
    COleControl* control = CONTROL_OF(pItf, m_xPointerInactive);
    ModuleScope scope(control);
    *pdwPolicy = control->GetActivationPolicy();
    return S_OK;
}

// Symbol: ?GetAdvise@XViewObject@COleControl@@UEAAJPEAK0PEAPEAUIAdviseSink@@@Z
extern "C" long MS_ABI impl__GetAdvise_XViewObject_COleControl__UEAAJPEAK0PEAPEAUIAdviseSink___Z(
    void* pItf, unsigned long* pAspects, unsigned long* pAdvf, IAdviseSink** ppAdvSink)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    const AdviseInfo* info = ViewAdvise(control);
    const bool advised = info && info->sink;
    if (pAspects) *pAspects = advised ? info->aspects : 0;
    if (pAdvf) *pAdvf = advised ? info->flags : 0;
    if (ppAdvSink) {
        *ppAdvSink = advised ? info->sink : nullptr;
        if (advised) info->sink->AddRef();
    }
    return S_OK;
}

// Symbol: ?GetCanonicalFormatEtc@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@0@Z
extern "C" long MS_ABI impl__GetCanonicalFormatEtc_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__0_Z(void* pItf, FORMATETC* input, FORMATETC* output)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    ModuleScope scope(control);
    IDataObject& source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(control)->m_xDataObject;
    return source.GetCanonicalFormatEtc(input, output);
}

// Symbol: ?GetClassID@XPersistMemory@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistMemory_COleControl__UEAAJPEAU_GUID___Z(void* iface, GUID* clsid)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistMemory);
    ModuleScope scope(control);
    return clsid ? control->GetClassID(clsid) : E_POINTER;
}

// Symbol: ?GetClassID@XPersistPropertyBag@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistPropertyBag_COleControl__UEAAJPEAU_GUID___Z(void* iface, GUID* clsid)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistPropertyBag);
    ModuleScope scope(control);
    return clsid ? control->GetClassID(clsid) : E_POINTER;
}

// Symbol: ?GetClassID@XPersistStorage@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistStorage_COleControl__UEAAJPEAU_GUID___Z(void* iface, GUID* clsid)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStorage);
    ModuleScope scope(control);
    return clsid ? control->GetClassID(clsid) : E_POINTER;
}

// Symbol: ?GetClassID@XPersistStreamInit@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistStreamInit_COleControl__UEAAJPEAU_GUID___Z(void* iface, GUID* clsid)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStreamInit);
    ModuleScope scope(control);
    return clsid ? control->GetClassID(clsid) : E_POINTER;
}

// Symbol: ?GetClassInfoW@XProvideClassInfo@COleControl@@UEAAJPEAPEAUITypeInfo@@@Z
extern "C" long MS_ABI impl__GetClassInfoW_XProvideClassInfo_COleControl__UEAAJPEAPEAUITypeInfo___Z(
    void* pItf, ITypeInfo** ppTypeInfo)
{
    COleControl* control = CONTROL_OF(pItf, m_xProvideClassInfo);
    ModuleScope scope(control);
    if (!ppTypeInfo) return E_POINTER;
    *ppTypeInfo = nullptr;
    CLSID classId = CLSID_NULL;
    const HRESULT result = control->GetClassID(&classId);
    return FAILED(result) ? result : impl__GetTypeInfoOfGuid_CCmdTarget__QEAAJKAEBU_GUID__PEAPEAUITypeInfo___Z(
        control, ::GetUserDefaultLCID(), &classId, reinterpret_cast<void**>(ppTypeInfo));
}

// Symbol: ?GetClientSite@XOleObject@COleControl@@UEAAJPEAPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__GetClientSite_XOleObject_COleControl__UEAAJPEAPEAUIOleClientSite___Z(
    void* pItf, IOleClientSite** ppClientSite)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    *ppClientSite = control->m_pClientSite;
    if (!*ppClientSite) return E_FAIL;
    (*ppClientSite)->AddRef();
    return S_OK;
}

// Symbol: ?GetClipboardData@XOleObject@COleControl@@UEAAJKPEAPEAUIDataObject@@@Z
extern "C" long MS_ABI impl__GetClipboardData_XOleObject_COleControl__UEAAJKPEAPEAUIDataObject___Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?GetColorSet@XViewObject@COleControl@@UEAAJKJPEAXPEAUtagDVTARGETDEVICE@@PEAUHDC__@@PEAPEAUtagLOGPALETTE@@@Z
extern "C" long MS_ABI impl__GetColorSet_XViewObject_COleControl__UEAAJKJPEAXPEAUtagDVTARGETDEVICE__PEAUHDC____PEAPEAUtagLOGPALETTE___Z(
    void* pItf, unsigned long dwDrawAspect, long lindex, void* /*pvAspect*/,
    DVTARGETDEVICE* ptd, HDC hicTargetDev, LOGPALETTE** ppColorSet)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    ModuleScope scope(control);
    (void)dwDrawAspect; (void)lindex;
    return control->OnGetColorSet(ptd, hicTargetDev, ppColorSet) ? S_OK : E_FAIL;
}

// Symbol: ?GetContentExtent@XQuickActivate@COleControl@@UEAAJPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetContentExtent_XQuickActivate_COleControl__UEAAJPEAUtagSIZE___Z(
    void* pItf, SIZE* pSizel)
{
    COleControl* control = CONTROL_OF(pItf, m_xQuickActivate);
    return OleObjectPart(control)->GetExtent(DVASPECT_CONTENT, pSizel);
}

// Symbol: ?GetControlInfo@XOleControl@COleControl@@UEAAJPEAUtagCONTROLINFO@@@Z
extern "C" long MS_ABI impl__GetControlInfo_XOleControl_COleControl__UEAAJPEAUtagCONTROLINFO___Z(
    void* pItf, CONTROLINFO* pCI)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleControl);
    ModuleScope scope(control);
    control->OnGetControlInfo(pCI);
    return S_OK;
}

// Symbol: ?GetData@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void* pItf, FORMATETC* format, STGMEDIUM* medium)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    ModuleScope scope(control);
    IDataObject& source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(control)->m_xDataObject;
    return source.GetData(format, medium);
}

// Symbol: ?GetDataHere@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetDataHere_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void* pItf, FORMATETC* format, STGMEDIUM* medium)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    ModuleScope scope(control);
    IDataObject& source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(control)->m_xDataObject;
    return source.GetDataHere(format, medium);
}

// Symbol: ?GetDisplayString@XPerPropertyBrowsing@COleControl@@UEAAJJPEAPEA_W@Z
extern "C" long MS_ABI impl__GetDisplayString_XPerPropertyBrowsing_COleControl__UEAAJJPEAPEA_W_Z(
    void* pItf, long dispid, wchar_t** pBstr)
{
    COleControl* control = CONTROL_OF(pItf, m_xPerPropertyBrowsing);
    ModuleScope scope(control);
    CString text;
    if (!control->OnGetDisplayString(dispid, text)) {
        *pBstr = nullptr;
        return S_FALSE;
    }
    *pBstr = ::SysAllocStringLen(text, text.GetLength());
    return *pBstr ? S_OK : E_OUTOFMEMORY;
}

// Symbol: ?GetDropTarget@XOleInPlaceObject@COleControl@@UEAAJPEAPEAUIDropTarget@@@Z
extern "C" long MS_ABI impl__GetDropTarget_XOleInPlaceObject_COleControl__UEAAJPEAPEAUIDropTarget___Z(
    void* pItf, IDropTarget** ppDropTarget)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceObject);
    ModuleScope scope(control);
    *ppDropTarget = control->GetWindowlessDropTarget();
    return *ppDropTarget ? S_OK : E_NOTIMPL;   // with the reference of the control
}

// Symbol: ?GetExtent@XOleObject@COleControl@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetExtent_XOleObject_COleControl__UEAAJKPEAUtagSIZE___Z(
    void* pItf, unsigned long dwDrawAspect, SIZE* lpsizel)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    if (!(dwDrawAspect & DVASPECT_CONTENT)) return E_NOTIMPL;
    *lpsizel = {control->m_cxExtent, control->m_cyExtent};
    return S_OK;
}

// Symbol: ?GetExtent@XViewObject@COleControl@@UEAAJKJPEAUtagDVTARGETDEVICE@@PEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetExtent_XViewObject_COleControl__UEAAJKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z(
    void* pItf, unsigned long dwDrawAspect, long lindex, DVTARGETDEVICE* ptd, SIZE* lpsizel)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    ModuleScope scope(control);
    return control->OnGetViewExtent(dwDrawAspect, lindex, ptd, lpsizel) ? S_OK : E_FAIL;
}

// Symbol: ?GetGUID@XProvideClassInfo@COleControl@@UEAAJKPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetGUID_XProvideClassInfo_COleControl__UEAAJKPEAU_GUID___Z(
    void* pItf, unsigned long dwGuidKind, GUID* pGUID)
{
    COleControl* control = CONTROL_OF(pItf, m_xProvideClassInfo);
    const bool known = dwGuidKind == GUIDKIND_DEFAULT_SOURCE_DISP_IID;
    *pGUID = known ? *control->m_piidEvents : GUID_NULL;
    return known ? S_OK : E_INVALIDARG;
}

// Symbol: ?GetIID@XEventConnPt@COleControl@@UEAAAEBU_GUID@@XZ
extern "C" const GUID* MS_ABI impl__GetIID_XEventConnPt_COleControl__UEAAAEBU_GUID__XZ(
    void* pConnPt)
{
    COleControl* control = CONTROL_OF(pConnPt, m_xEventConnPt);
    return control->m_piidEvents;
}

// Symbol: ?GetMiscStatus@XOleObject@COleControl@@UEAAJKPEAK@Z
extern "C" long MS_ABI impl__GetMiscStatus_XOleObject_COleControl__UEAAJKPEAK_Z(
    void* pItf, unsigned long dwAspect, unsigned long* pdwStatus)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    ModuleScope scope(control);
    *pdwStatus = dwAspect == DVASPECT_CONTENT ? control->GetMiscStatus() : 0;
    return S_OK;
}

// Symbol: ?GetMoniker@XOleObject@COleControl@@UEAAJKKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__GetMoniker_XOleObject_COleControl__UEAAJKKPEAPEAUIMoniker___Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?GetNaturalExtent@XViewObject@COleControl@@UEAAJKJPEAUtagDVTARGETDEVICE@@PEAUHDC__@@PEAUtagExtentInfo@@PEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetNaturalExtent_XViewObject_COleControl__UEAAJKJPEAUtagDVTARGETDEVICE__PEAUHDC____PEAUtagExtentInfo__PEAUtagSIZE___Z(
    void* pItf, unsigned long dwAspect, long lindex, DVTARGETDEVICE* ptd, HDC hicTargetDev,
    DVEXTENTINFO* pExtentInfo, SIZE* psizel)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    ModuleScope scope(control);
    return control->OnGetNaturalExtent(dwAspect, lindex, ptd, hicTargetDev, pExtentInfo, psizel) ? S_OK : E_NOTIMPL;
}

// Symbol: ?GetPages@XSpecifyPropertyPages@COleControl@@UEAAJPEAUtagCAUUID@@@Z
extern "C" long MS_ABI impl__GetPages_XSpecifyPropertyPages_COleControl__UEAAJPEAUtagCAUUID___Z(
    void* pItf, CAUUID* pPages)
{
    COleControl* control = CONTROL_OF(pItf, m_xSpecifyPropertyPages);
    ModuleScope scope(control);
    ULONG count = 0;
    const CLSID* pages = control->GetPropPageIDs(count);
    *pPages = {0, nullptr};
    if (!count) return S_OK;
    pPages->pElems = static_cast<GUID*>(::CoTaskMemAlloc(count * sizeof(GUID)));
    if (!pPages->pElems) return E_OUTOFMEMORY;
    std::copy(pages, pages + count, pPages->pElems);
    pPages->cElems = count;
    return S_OK;
}

// Symbol: ?GetPredefinedStrings@XPerPropertyBrowsing@COleControl@@UEAAJJPEAUtagCALPOLESTR@@PEAUtagCADWORD@@@Z
extern "C" long MS_ABI impl__GetPredefinedStrings_XPerPropertyBrowsing_COleControl__UEAAJJPEAUtagCALPOLESTR__PEAUtagCADWORD___Z(
    void* pItf, long dispid, CALPOLESTR* pCaStringsOut, CADWORD* pCaCookiesOut)
{
    COleControl* control = CONTROL_OF(pItf, m_xPerPropertyBrowsing);
    ModuleScope scope(control);
    CStringArray strings;
    CDWordArray cookies;
    if (!control->OnGetPredefinedStrings(dispid, &strings, &cookies)) return S_FALSE;
    const INT_PTR count = strings.GetSize();
    auto** texts = static_cast<LPOLESTR*>(::CoTaskMemAlloc(count * sizeof(LPOLESTR)));
    auto* values = static_cast<DWORD*>(::CoTaskMemAlloc(count * sizeof(DWORD)));
    if (!texts || !values) {
        ::CoTaskMemFree(texts);
        ::CoTaskMemFree(values);
        return E_OUTOFMEMORY;
    }
    for (INT_PTR i = 0; i < count; ++i) {
        texts[i] = CopyForTask(strings.GetAt(i));
        values[i] = cookies.GetAt(i);
    }
    *pCaStringsOut = {static_cast<ULONG>(count), texts};
    *pCaCookiesOut = {static_cast<ULONG>(count), values};
    return S_OK;
}

// Symbol: ?GetPredefinedValue@XPerPropertyBrowsing@COleControl@@UEAAJJKPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__GetPredefinedValue_XPerPropertyBrowsing_COleControl__UEAAJJKPEAUtagVARIANT___Z(
    void* pItf, long dispid, unsigned long dwCookie, VARIANT* pVarOut)
{
    COleControl* control = CONTROL_OF(pItf, m_xPerPropertyBrowsing);
    ModuleScope scope(control);
    return control->OnGetPredefinedValue(dispid, dwCookie, pVarOut) ? S_OK : E_FAIL;
}

// Symbol: ?GetRect@XViewObject@COleControl@@UEAAJKPEAU_RECTL@@@Z
extern "C" long MS_ABI impl__GetRect_XViewObject_COleControl__UEAAJKPEAU_RECTL___Z(
    void* pItf, unsigned long dwAspect, RECTL* pRect)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    ModuleScope scope(control);
    if (!control->OnGetViewRect(dwAspect, pRect)) ::SetRectEmpty(reinterpret_cast<RECT*>(pRect));
    return S_OK;
}

// Symbol: ?GetSizeMax@XPersistMemory@COleControl@@UEAAJPEAK@Z
extern "C" long MS_ABI impl__GetSizeMax_XPersistMemory_COleControl__UEAAJPEAK_Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?GetSizeMax@XPersistStreamInit@COleControl@@UEAAJPEAT_ULARGE_INTEGER@@@Z
extern "C" long MS_ABI impl__GetSizeMax_XPersistStreamInit_COleControl__UEAAJPEAT_ULARGE_INTEGER___Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?GetUserClassID@XOleObject@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetUserClassID_XOleObject_COleControl__UEAAJPEAU_GUID___Z(
    void* pItf, GUID* pClsid)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    ModuleScope scope(control);
    return control->GetClassID(pClsid);
}

// Symbol: ?GetUserType@XOleObject@COleControl@@UEAAJKPEAPEA_W@Z
extern "C" long MS_ABI impl__GetUserType_XOleObject_COleControl__UEAAJKPEAPEA_W_Z(
    void* pItf, unsigned long /*dwFormOfType*/, wchar_t** ppszUserType)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    ModuleScope scope(control);
    wchar_t name[256];
    impl__GetUserType_COleControl__IEAAXPEA_W_Z(control, name);
    *ppszUserType = CopyForTask(name);
    return *ppszUserType ? S_OK : E_OUTOFMEMORY;
}

// Symbol: ?GetViewStatus@XViewObject@COleControl@@UEAAJPEAK@Z
extern "C" long MS_ABI impl__GetViewStatus_XViewObject_COleControl__UEAAJPEAK_Z(
    void* pItf, unsigned long* pdwStatus)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    ModuleScope scope(control);
    *pdwStatus = control->OnGetViewStatus();
    return S_OK;
}

// Symbol: ?GetWindow@XOleInPlaceActiveObject@COleControl@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceActiveObject_COleControl__UEAAJPEAPEAUHWND_____Z(
    void* pItf, HWND* phwnd)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceActiveObject);
    *phwnd = control->m_bInPlaceActive ? impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(control)->m_hWnd : nullptr;
    return *phwnd ? S_OK : E_FAIL;
}

// Symbol: ?GetWindow@XOleInPlaceObject@COleControl@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceObject_COleControl__UEAAJPEAPEAUHWND_____Z(
    void* pItf, HWND* phwnd)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceObject);
    *phwnd = control->m_bInPlaceActive ? impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(control)->m_hWnd : nullptr;
    return *phwnd ? S_OK : E_FAIL;
}

// Symbol: ?HandsOffStorage@XPersistStorage@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__HandsOffStorage_XPersistStorage_COleControl__UEAAJXZ(void* iface)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStorage);
    ModuleScope scope(control);
    if (IPersistStorage* handler = DefaultStorage(control)) handler->HandsOffStorage();
    return S_OK;
}

// Symbol: ?InPlaceDeactivate@XOleInPlaceObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__InPlaceDeactivate_XOleInPlaceObject_COleControl__UEAAJXZ(void* pItf)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceObject);
    ModuleScope scope(control);
    if (!control->m_bInPlaceActive) return S_OK;
    if (control->m_bUIActive) InPlaceObjectPart(control)->UIDeactivate();
    control->m_bInPlaceActive = FALSE;
    const bool flickerFree = control->m_bInPlaceSiteEx && (control->GetControlFlags() & kNoFlickerActivate);
    // The container keeps the last picture, so it has to be complete.
    if (flickerFree && !control->m_bInPlaceSiteWndless) {
        if (control->m_hWnd) ::UpdateWindow(control->m_hWnd);
        control->m_bNoRedraw = FALSE;
    }
    if (!flickerFree || !control->m_bInPlaceSiteWndless) control->OnHide();
    if (flickerFree) InPlaceSiteEx(control)->OnInPlaceDeactivateEx(TRUE);
    else if (InPlaceSite(control)) InPlaceSite(control)->OnInPlaceDeactivate();
    return S_OK;
}

// Symbol: ?InitCache@XOleCache@COleControl@@UEAAJPEAUIDataObject@@@Z
extern "C" long MS_ABI impl__InitCache_XOleCache_COleControl__UEAAJPEAUIDataObject___Z(
    void* pItf, IDataObject* pDataObject)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleCache);
    ModuleScope scope(control);
    IOleCache* cache = DefaultCache(control);
    return cache ? cache->InitCache(pDataObject) : E_NOTIMPL;
}

// Symbol: ?InitFromData@XOleObject@COleControl@@UEAAJPEAUIDataObject@@HK@Z
extern "C" long MS_ABI impl__InitFromData_XOleObject_COleControl__UEAAJPEAUIDataObject__HK_Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?InitNew@XPersistMemory@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__InitNew_XPersistMemory_COleControl__UEAAJXZ(void* iface)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistMemory);
    ModuleScope scope(control);
    ResetState(control);
    return S_OK;
}

// Symbol: ?InitNew@XPersistPropertyBag@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__InitNew_XPersistPropertyBag_COleControl__UEAAJXZ(void* iface)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistPropertyBag);
    ModuleScope scope(control);
    ResetState(control);
    return S_OK;
}

// Symbol: ?InitNew@XPersistStorage@COleControl@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__InitNew_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(void* iface, IStorage* storage)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStorage);
    ModuleScope scope(control);
    (void)storage;
    ResetState(control);
    return S_OK;
}

// Symbol: ?InitNew@XPersistStreamInit@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__InitNew_XPersistStreamInit_COleControl__UEAAJXZ(void* iface)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStreamInit);
    ModuleScope scope(control);
    ResetState(control);
    return S_OK;
}

// Symbol: ?IsDirty@XPersistMemory@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistMemory_COleControl__UEAAJXZ(void* iface)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistMemory);
    return control->m_bModified ? S_OK : S_FALSE;
}

// Symbol: ?IsDirty@XPersistStorage@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistStorage_COleControl__UEAAJXZ(void* iface)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStorage);
    ModuleScope scope(control);
    if (control->m_bModified) return S_OK;
    IPersistStorage* handler = DefaultStorage(control);
    return handler ? handler->IsDirty() : S_FALSE;
}

// Symbol: ?IsDirty@XPersistStreamInit@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistStreamInit_COleControl__UEAAJXZ(void* iface)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStreamInit);
    return control->m_bModified ? S_OK : S_FALSE;
}

// Symbol: ?IsUpToDate@XOleObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__IsUpToDate_XOleObject_COleControl__UEAAJXZ() {
    return 0;
}

// Symbol: ?Load@XPersistMemory@COleControl@@UEAAJPEAXK@Z
extern "C" long MS_ABI impl__Load_XPersistMemory_COleControl__UEAAJPEAXK_Z(void* iface, void* buffer, unsigned long size)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistMemory);
    ModuleScope scope(control);
    return LoadWith(control, [=] {
        CMemFile file(static_cast<BYTE*>(buffer), size);
        CArchive archive(&file, CArchive::load);
        try {
            control->Serialize(archive);
        } catch (...) {
            archive.Abort();
            throw;
        }
    });
}

// Symbol: ?Load@XPersistPropertyBag@COleControl@@UEAAJPEAUIPropertyBag@@PEAUIErrorLog@@@Z
extern "C" long MS_ABI impl__Load_XPersistPropertyBag_COleControl__UEAAJPEAUIPropertyBag__PEAUIErrorLog___Z(void* iface, IPropertyBag* bag, IErrorLog* log)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistPropertyBag);
    ModuleScope scope(control);
    if (!bag) return E_INVALIDARG;
    return LoadWith(control, [=] {
        BagExchange exchange(bag, log, TRUE, FALSE);
        control->DoPropExchange(&exchange);
    });
}

// Symbol: ?Load@XPersistStorage@COleControl@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__Load_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(void* iface, IStorage* storage)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStorage);
    ModuleScope scope(control);
    if (!storage) return E_INVALIDARG;
    Ref<IStream> stream;
    const HRESULT opened = storage->OpenStream(kContents, nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &stream);
    if (FAILED(opened)) return opened;
    const HRESULT loaded = impl__LoadState_COleControl__IEAAJPEAUIStream___Z(control, stream.Get());
    if (IPersistStorage* handler = DefaultStorage(control)) handler->Load(storage);
    return loaded;
}

// Symbol: ?Load@XPersistStreamInit@COleControl@@UEAAJPEAUIStream@@@Z
extern "C" long MS_ABI impl__Load_XPersistStreamInit_COleControl__UEAAJPEAUIStream___Z(void* iface, IStream* stream)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStreamInit);
    ModuleScope scope(control);
    return stream ? impl__LoadState_COleControl__IEAAJPEAUIStream___Z(control, stream) : E_INVALIDARG;
}

// Symbol: ?MapPropertyToPage@XPerPropertyBrowsing@COleControl@@UEAAJJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__MapPropertyToPage_XPerPropertyBrowsing_COleControl__UEAAJJPEAU_GUID___Z(
    void* pItf, long dispid, GUID* pClsid)
{
    COleControl* control = CONTROL_OF(pItf, m_xPerPropertyBrowsing);
    ModuleScope scope(control);
    *pClsid = CLSID_NULL;
    BOOL optional = TRUE;
    return control->OnMapPropertyToPage(dispid, pClsid, &optional) ? S_OK : PERPROP_E_NOPAGEAVAILABLE;
}

// Symbol: ?OnAdvise@XEventConnPt@COleControl@@UEAAXH@Z
extern "C" void MS_ABI impl__OnAdvise_XEventConnPt_COleControl__UEAAXH_Z(void* pConnPt, int bAdvise)
{
    COleControl* control = CONTROL_OF(pConnPt, m_xEventConnPt);
    control->OnEventAdvise(bAdvise);
}

// Symbol: ?OnAmbientPropertyChange@XOleControl@COleControl@@UEAAJJ@Z
extern "C" long MS_ABI impl__OnAmbientPropertyChange_XOleControl_COleControl__UEAAJJ_Z(
    void* pItf, long dispid)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleControl);
    ModuleScope scope(control);
    if (dispid == DISPID_AMBIENT_UIDEAD || dispid == DISPID_UNKNOWN)
        control->m_bUIDead = impl__AmbientUIDead_COleControl__QEAAHXZ(control) != FALSE;
    control->OnAmbientPropertyChange(dispid);
    return S_OK;
}

// Symbol: ?OnChanged@XFontNotification@COleControl@@UEAAJJ@Z
extern "C" long MS_ABI impl__OnChanged_XFontNotification_COleControl__UEAAJJ_Z(
    void* pItf, long /*dispid*/)
{
    COleControl* control = CONTROL_OF(pItf, m_xFontNotification);
    ModuleScope scope(control);
    control->m_bModified = TRUE;
    control->OnFontChanged();
    control->BoundPropertyChanged(DISPID_FONT);
    return S_OK;
}

// Symbol: ?OnDocWindowActivate@XOleInPlaceActiveObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__OnDocWindowActivate_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(
    void* pItf, int fActivate)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceActiveObject);
    ModuleScope scope(control);
    if (fActivate && control->m_bUIActive) control->AddFrameLevelUI();
    else control->OnHideToolBars();
    return S_OK;
}

// Symbol: ?OnFrameWindowActivate@XOleInPlaceActiveObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__OnFrameWindowActivate_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(int p0) {
    return 0;
}

// Symbol: ?OnInactiveMouseMove@XPointerInactive@COleControl@@UEAAJPEBUtagRECT@@JJK@Z
extern "C" long MS_ABI impl__OnInactiveMouseMove_XPointerInactive_COleControl__UEAAJPEBUtagRECT__JJK_Z(
    void* pItf, const RECT* pRectBounds, long x, long y, unsigned long dwMouseMsg)
{
    COleControl* control = CONTROL_OF(pItf, m_xPointerInactive);
    ModuleScope scope(control);
    control->OnInactiveMouseMove(pRectBounds, x, y, dwMouseMsg);
    return S_OK;
}

// Symbol: ?OnInactiveSetCursor@XPointerInactive@COleControl@@UEAAJPEBUtagRECT@@JJKH@Z
extern "C" long MS_ABI impl__OnInactiveSetCursor_XPointerInactive_COleControl__UEAAJPEBUtagRECT__JJKH_Z(
    void* pItf, const RECT* pRectBounds, long x, long y, unsigned long dwMouseMsg, int bSetAlways)
{
    COleControl* control = CONTROL_OF(pItf, m_xPointerInactive);
    ModuleScope scope(control);
    return control->OnInactiveSetCursor(pRectBounds, x, y, dwMouseMsg, bSetAlways) ? S_OK : S_FALSE;
}

// Symbol: ?OnMnemonic@XOleControl@COleControl@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__OnMnemonic_XOleControl_COleControl__UEAAJPEAUtagMSG___Z(void* pItf, MSG* pMsg)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleControl);
    ModuleScope scope(control);
    control->OnMnemonic(pMsg);
    return S_OK;
}

// Symbol: ?OnRequestEdit@XFontNotification@COleControl@@UEAAJJ@Z
extern "C" long MS_ABI impl__OnRequestEdit_XFontNotification_COleControl__UEAAJJ_Z(long p0) {
    return 0;
}

// Symbol: ?OnWindowMessage@XOleInPlaceObject@COleControl@@UEAAJI_K_JPEA_J@Z
extern "C" long MS_ABI impl__OnWindowMessage_XOleInPlaceObject_COleControl__UEAAJI_K_JPEA_J_Z(
    void* pItf, unsigned int msg, unsigned long long wParam, long long lParam, long long* plResult)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceObject);
    ModuleScope scope(control);
    const KeepAlive alive(control);
    LRESULT ignored = 0;
    return control->OnWindowlessMessage(msg, wParam, lParam, plResult ? plResult : &ignored) ? S_OK : S_FALSE;
}

// Symbol: ?QueryGetData@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@@Z
extern "C" long MS_ABI impl__QueryGetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC___Z(void* pItf, FORMATETC* format)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    ModuleScope scope(control);
    IDataObject& source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(control)->m_xDataObject;
    return source.QueryGetData(format);
}

// Symbol: ?QueryHitPoint@XViewObject@COleControl@@UEAAJKPEBUtagRECT@@UtagPOINT@@JPEAK@Z
extern "C" long MS_ABI impl__QueryHitPoint_XViewObject_COleControl__UEAAJKPEBUtagRECT__UtagPOINT__JPEAK_Z(
    void* pItf, unsigned long dwAspect, const RECT* pRectBounds, POINT ptlLoc, long lCloseHint,
    unsigned long* pHitResult)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    ModuleScope scope(control);
    return control->OnQueryHitPoint(dwAspect, pRectBounds, ptlLoc, lCloseHint, pHitResult) ? S_OK : E_FAIL;
}

// Symbol: ?QueryHitRect@XViewObject@COleControl@@UEAAJKPEBUtagRECT@@0JPEAK@Z
extern "C" long MS_ABI impl__QueryHitRect_XViewObject_COleControl__UEAAJKPEBUtagRECT__0JPEAK_Z(
    void* pItf, unsigned long dwAspect, const RECT* pRectBounds, const RECT* prcLoc,
    long lCloseHint, unsigned long* pHitResult)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    ModuleScope scope(control);
    return control->OnQueryHitRect(dwAspect, pRectBounds, prcLoc, lCloseHint, pHitResult) ? S_OK : E_FAIL;
}

// Symbol: ?QuerySinkInterface@XEventConnPt@COleControl@@UEAAJPEAUIUnknown@@PEAPEAX@Z
extern "C" long MS_ABI impl__QuerySinkInterface_XEventConnPt_COleControl__UEAAJPEAUIUnknown__PEAPEAX_Z(
    void* pConnPt, IUnknown* pUnkSink, void** ppInterface)
{
    COleControl* control = CONTROL_OF(pConnPt, m_xEventConnPt);
    // Sinks that only know IDispatch are welcome, too.
    const HRESULT result = pUnkSink->QueryInterface(*control->m_piidEvents, ppInterface);
    return SUCCEEDED(result) ? result : pUnkSink->QueryInterface(IID_IDispatch, ppInterface);
}

// Symbol: ?QuickActivate@XQuickActivate@COleControl@@UEAAJPEAUtagQACONTAINER@@PEAUtagQACONTROL@@@Z
extern "C" long MS_ABI impl__QuickActivate_XQuickActivate_COleControl__UEAAJPEAUtagQACONTAINER__PEAUtagQACONTROL___Z(
    void* pItf, QACONTAINER* pQaContainer, QACONTROL* pQaControl)
{
    COleControl* control = CONTROL_OF(pItf, m_xQuickActivate);
    ModuleScope scope(control);
    ambientCache.Set(*pQaContainer);
    IOleObject* object = OleObjectPart(control);
    object->SetClientSite(pQaContainer->pClientSite);
    if (pQaContainer->pAdviseSink)
        Part<IViewObject>(control->m_xViewObject)->SetAdvise(DVASPECT_CONTENT, 0, pQaContainer->pAdviseSink);
    if (pQaContainer->pUnkEventSink)
        Interface(control->m_xEventConnPt)->Advise(pQaContainer->pUnkEventSink, &pQaControl->dwEventCookie);
    if (pQaContainer->pPropertyNotifySink)
        Interface(control->m_xPropConnPt)->Advise(pQaContainer->pPropertyNotifySink, &pQaControl->dwPropNotifyCookie);
    object->GetMiscStatus(DVASPECT_CONTENT, &pQaControl->dwMiscStatus);
    pQaControl->dwViewStatus = control->OnGetViewStatus();
    return S_OK;
}

// Symbol: ?ReactivateAndUndo@XOleInPlaceObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__ReactivateAndUndo_XOleInPlaceObject_COleControl__UEAAJXZ(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?ResizeBorder@XOleInPlaceActiveObject@COleControl@@UEAAJPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" long MS_ABI impl__ResizeBorder_XOleInPlaceActiveObject_COleControl__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(const void* /*struct*/* p0, void* /*struct*/* p1, int p2) {
    return 0;
}

// Symbol: ?Save@XPersistMemory@COleControl@@UEAAJPEAXHK@Z
extern "C" long MS_ABI impl__Save_XPersistMemory_COleControl__UEAAJPEAXHK_Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?Save@XPersistPropertyBag@COleControl@@UEAAJPEAUIPropertyBag@@HH@Z
extern "C" long MS_ABI impl__Save_XPersistPropertyBag_COleControl__UEAAJPEAUIPropertyBag__HH_Z(void* iface, IPropertyBag* bag, int clearDirty, int saveAll)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistPropertyBag);
    ModuleScope scope(control);
    if (!bag) return E_INVALIDARG;
    try {
        BagExchange exchange(bag, nullptr, FALSE, saveAll);
        control->DoPropExchange(&exchange);
    } catch (CException* error) {
        return ErrorOf(error);
    }
    if (clearDirty) control->m_bModified = FALSE;
    return S_OK;
}

// Symbol: ?Save@XPersistStorage@COleControl@@UEAAJPEAUIStorage@@H@Z
extern "C" long MS_ABI impl__Save_XPersistStorage_COleControl__UEAAJPEAUIStorage__H_Z(void* iface, IStorage* storage, int sameAsLoad)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStorage);
    ModuleScope scope(control);
    if (!storage) return E_INVALIDARG;
    if (sameAsLoad && !control->m_bModified) return S_OK;   // still there
    Ref<IStream> stream;
    HRESULT result = storage->CreateStream(kContents, STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &stream);
    if (FAILED(result)) return result;
    result = impl__SaveState_COleControl__IEAAJPEAUIStream___Z(control, stream.Get());
    if (FAILED(result)) return result;
    if (sameAsLoad) control->m_bModified = FALSE;
    if (IPersistStorage* handler = DefaultStorage(control)) handler->Save(storage, sameAsLoad);
    return S_OK;
}

// Symbol: ?Save@XPersistStreamInit@COleControl@@UEAAJPEAUIStream@@H@Z
extern "C" long MS_ABI impl__Save_XPersistStreamInit_COleControl__UEAAJPEAUIStream__H_Z(void* iface, IStream* stream, int clearDirty)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStreamInit);
    ModuleScope scope(control);
    if (!stream) return E_INVALIDARG;
    const HRESULT result = impl__SaveState_COleControl__IEAAJPEAUIStream___Z(control, stream);
    if (SUCCEEDED(result) && clearDirty) control->m_bModified = FALSE;
    return result;
}

// Symbol: ?SaveCompleted@XPersistStorage@COleControl@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__SaveCompleted_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(void* iface, IStorage* storage)
{
    COleControl* control = CONTROL_OF(iface, m_xPersistStorage);
    ModuleScope scope(control);
    if (IPersistStorage* handler = DefaultStorage(control)) handler->SaveCompleted(storage);
    return S_OK;
}

// Symbol: ?SetAdvise@XViewObject@COleControl@@UEAAJKKPEAUIAdviseSink@@@Z
extern "C" long MS_ABI impl__SetAdvise_XViewObject_COleControl__UEAAJKKPEAUIAdviseSink___Z(
    void* pItf, unsigned long aspects, unsigned long advf, IAdviseSink* pAdvSink)
{
    COleControl* control = CONTROL_OF(pItf, m_xViewObject);
    AdviseInfo* info = ViewAdvise(control);
    if (!info) control->m_pAdviseInfo = info = new AdviseInfo{};
    if (pAdvSink) pAdvSink->AddRef();
    IAdviseSink* previous = info->sink;
    *info = {aspects, advf, pAdvSink};
    if (previous) previous->Release();
    return S_OK;
}

// Symbol: ?SetClientSite@XOleObject@COleControl@@UEAAJPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__SetClientSite_XOleObject_COleControl__UEAAJPEAUIOleClientSite___Z(
    void* pItf, IOleClientSite* pClientSite)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    ModuleScope scope(control);
    control->m_bCountOnAmbients = FALSE;
    if (pClientSite) pClientSite->AddRef();
    // Everything that came from the previous site.
    control->m_ambientDispDriver.ReleaseDispatch();
    ReleaseMember<IOleControlSite>(control->m_pControlSite);
    ReleaseMember<ISimpleFrameSite>(control->m_pSimpleFrameSite);
    ReleaseMember<IOleInPlaceSite>(control->m_pInPlaceSite);
    ReleaseMember(control->m_pClientSite);
    control->m_pClientSite = pClientSite;
    if (pClientSite) {
        control->m_ambientDispDriver.AttachDispatch(Query<IDispatch>(pClientSite, IID_IDispatch));
        BOOL value = FALSE;
        control->m_bAutoClip = control->GetAmbientProperty(DISPID_AMBIENT_AUTOCLIP, VT_BOOL, &value) && value;
        control->m_bMsgReflect = control->GetAmbientProperty(DISPID_AMBIENT_MESSAGEREFLECT, VT_BOOL, &value) && value;
        control->m_bUIDead = control->GetAmbientProperty(DISPID_AMBIENT_UIDEAD, VT_BOOL, &value) && value;
        control->m_pControlSite = Query<IOleControlSite>(pClientSite, IID_IOleControlSite);
        if (control->m_bSimpleFrame) control->m_pSimpleFrameSite = Query<ISimpleFrameSite>(pClientSite, IID_ISimpleFrameSite);
    }
    control->OnSetClientSite();
    return S_OK;
}

// Symbol: ?SetColorScheme@XOleObject@COleControl@@UEAAJPEAUtagLOGPALETTE@@@Z
extern "C" long MS_ABI impl__SetColorScheme_XOleObject_COleControl__UEAAJPEAUtagLOGPALETTE___Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?SetContentExtent@XQuickActivate@COleControl@@UEAAJPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__SetContentExtent_XQuickActivate_COleControl__UEAAJPEAUtagSIZE___Z(
    void* pItf, SIZE* pSizel)
{
    COleControl* control = CONTROL_OF(pItf, m_xQuickActivate);
    return OleObjectPart(control)->SetExtent(DVASPECT_CONTENT, pSizel);
}

// Symbol: ?SetData@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" long MS_ABI impl__SetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(void* pItf, FORMATETC* format, STGMEDIUM* medium, int release)
{
    COleControl* control = CONTROL_OF(pItf, m_xDataObject);
    ModuleScope scope(control);
    IDataObject& source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(control)->m_xDataObject;
    return source.SetData(format, medium, release);
}

// Symbol: ?SetData@XOleCache@COleControl@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" long MS_ABI impl__SetData_XOleCache_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(
    void* pItf, FORMATETC* pformatetc, STGMEDIUM* pmedium, int fRelease)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleCache);
    ModuleScope scope(control);
    IOleCache* cache = DefaultCache(control);
    return cache ? cache->SetData(pformatetc, pmedium, fRelease) : E_NOTIMPL;
}

// Symbol: ?SetExtent@XOleObject@COleControl@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__SetExtent_XOleObject_COleControl__UEAAJKPEAUtagSIZE___Z(
    void* pItf, unsigned long dwDrawAspect, SIZE* lpsizel)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    ModuleScope scope(control);
    if (!(dwDrawAspect & DVASPECT_CONTENT)) return E_NOTIMPL;
    if (!control->OnSetExtent(lpsizel)) return E_FAIL;
    const bool changed = lpsizel->cx != control->m_cxExtent || lpsizel->cy != control->m_cyExtent;
    control->m_cxExtent = lpsizel->cx;
    control->m_cyExtent = lpsizel->cy;
    const SIZE size = HimetricToPixel(lpsizel->cx, lpsizel->cy);
    CRect rect(control->m_rcPos);
    rect.right = rect.left + size.cx;
    rect.bottom = rect.top + size.cy;
    if (changed) control->m_bModified = TRUE;
    if (changed) impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(control, nullptr, TRUE);
    if (control->m_bOpen || (control->m_bInPlaceActive && control->m_pInPlaceSite)) control->OnPosRectChange(rect);   // the container decides
    else {
        control->m_rcPos = rect;
        if (control->m_hWnd)
            ::SetWindowPos(control->m_hWnd, nullptr, 0, 0, size.cx, size.cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return S_OK;
}

// Symbol: ?SetHostNames@XOleObject@COleControl@@UEAAJPEB_W0@Z
extern "C" long MS_ABI impl__SetHostNames_XOleObject_COleControl__UEAAJPEB_W0_Z(const wchar_t* p0, const wchar_t* p1) {
    return 0;
}

// Symbol: ?SetMoniker@XOleObject@COleControl@@UEAAJKPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__SetMoniker_XOleObject_COleControl__UEAAJKPEAUIMoniker___Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?SetObjectRects@XOleInPlaceObject@COleControl@@UEAAJPEBUtagRECT@@0@Z
extern "C" long MS_ABI impl__SetObjectRects_XOleInPlaceObject_COleControl__UEAAJPEBUtagRECT__0_Z(
    void* pItf, const RECT* lprcPos, const RECT* lprcClip)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceObject);
    ModuleScope scope(control);
    if (ControlTracker* tracker = Tracker(control); tracker && lprcClip) tracker->clip = *lprcClip;
    return control->OnSetObjectRects(lprcPos, lprcClip) ? S_OK : E_FAIL;
}

// Symbol: ?TranslateAcceleratorW@XOleInPlaceActiveObject@COleControl@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XOleInPlaceActiveObject_COleControl__UEAAJPEAUtagMSG___Z(
    void* pItf, MSG* pMsg)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceActiveObject);
    ModuleScope scope(control);
    if (control->PreTranslateMessage(pMsg)) return S_OK;
    IOleControlSite* site = ControlSite(control);
    return site ? site->TranslateAccelerator(pMsg, GetShiftState()) : S_FALSE;
}

// Symbol: ?UIDeactivate@XOleInPlaceObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__UIDeactivate_XOleInPlaceObject_COleControl__UEAAJXZ(void* pItf)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleInPlaceObject);
    ModuleScope scope(control);
    control->m_bPendingUIActivation = FALSE;
    if (!control->m_bUIActive) return S_OK;
    control->m_bUIActive = FALSE;
    impl__DestroyTracker_COleControl__IEAAXXZ(control);
    if (InPlaceDocument(control)) InPlaceDocument(control)->SetActiveObject(nullptr, nullptr);
    if (InPlaceFrame(control)) InPlaceFrame(control)->SetActiveObject(nullptr, nullptr);
    control->RemoveFrameLevelUI();
    if (InPlaceSite(control)) InPlaceSite(control)->OnUIDeactivate(FALSE);
    return S_OK;
}

// Symbol: ?Unadvise@XOleObject@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__Unadvise_XOleObject_COleControl__UEAAJK_Z(void* pItf, unsigned long dwConnection)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleObject);
    return control->m_pOleAdviseHolder ? control->m_pOleAdviseHolder->Unadvise(dwConnection) : E_FAIL;
}

// Symbol: ?Uncache@XOleCache@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__Uncache_XOleCache_COleControl__UEAAJK_Z(void* pItf, unsigned long dwConnection)
{
    COleControl* control = CONTROL_OF(pItf, m_xOleCache);
    ModuleScope scope(control);
    IOleCache* cache = DefaultCache(control);
    return cache ? cache->Uncache(dwConnection) : E_NOTIMPL;
}

// Symbol: ?Unfreeze@XViewObject@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__Unfreeze_XViewObject_COleControl__UEAAJK_Z(void* /*pItf*/)
{
    return E_NOTIMPL;
}

// Symbol: ?Update@XOleObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__Update_XOleObject_COleControl__UEAAJXZ() {
    return 0;
}

// ---- interface parts of COleControl ----------------------------------------
// The control embeds one object without data per COM interface. Each method is
// the exported X...::method of the same name.
namespace {
template<class Interface, size_t Offset>
struct InterfacePart : Interface {
    COleControl* Control() { return reinterpret_cast<COleControl*>(reinterpret_cast<BYTE*>(this) - Offset); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override
    {
        return static_cast<HRESULT>(impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Control(), &iid, object));
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Control()); }
    ULONG STDMETHODCALLTYPE Release() override { return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Control()); }
};

struct OleObjectInterface final : InterfacePart<IOleObject, offsetof(COleControl, m_xOleObject)> {
    HRESULT STDMETHODCALLTYPE SetClientSite(IOleClientSite* site) override
    { return impl__SetClientSite_XOleObject_COleControl__UEAAJPEAUIOleClientSite___Z(this, site); }
    HRESULT STDMETHODCALLTYPE GetClientSite(IOleClientSite** site) override
    { return impl__GetClientSite_XOleObject_COleControl__UEAAJPEAPEAUIOleClientSite___Z(this, site); }
    HRESULT STDMETHODCALLTYPE SetHostNames(LPCOLESTR, LPCOLESTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Close(DWORD option) override
    { return impl__Close_XOleObject_COleControl__UEAAJK_Z(this, option); }
    HRESULT STDMETHODCALLTYPE SetMoniker(DWORD, IMoniker*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetMoniker(DWORD, DWORD, IMoniker**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InitFromData(IDataObject*, BOOL, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetClipboardData(DWORD, IDataObject**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DoVerb(LONG verb, MSG* message, IOleClientSite* site, LONG index, HWND parent, LPCRECT position) override
    { return impl__DoVerb_XOleObject_COleControl__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(this, verb, message, site, index, parent, position); }
    HRESULT STDMETHODCALLTYPE EnumVerbs(IEnumOLEVERB** verbs) override
    { return impl__EnumVerbs_XOleObject_COleControl__UEAAJPEAPEAUIEnumOLEVERB___Z(this, verbs); }
    HRESULT STDMETHODCALLTYPE Update() override { return impl__Update_XOleObject_COleControl__UEAAJXZ(); }
    HRESULT STDMETHODCALLTYPE IsUpToDate() override { return impl__IsUpToDate_XOleObject_COleControl__UEAAJXZ(); }
    HRESULT STDMETHODCALLTYPE GetUserClassID(CLSID* id) override
    { return impl__GetUserClassID_XOleObject_COleControl__UEAAJPEAU_GUID___Z(this, id); }
    HRESULT STDMETHODCALLTYPE GetUserType(DWORD form, LPOLESTR* type) override
    { return impl__GetUserType_XOleObject_COleControl__UEAAJKPEAPEA_W_Z(this, form, type); }
    HRESULT STDMETHODCALLTYPE SetExtent(DWORD aspect, SIZEL* size) override
    { return impl__SetExtent_XOleObject_COleControl__UEAAJKPEAUtagSIZE___Z(this, aspect, size); }
    HRESULT STDMETHODCALLTYPE GetExtent(DWORD aspect, SIZEL* size) override
    { return impl__GetExtent_XOleObject_COleControl__UEAAJKPEAUtagSIZE___Z(this, aspect, size); }
    HRESULT STDMETHODCALLTYPE Advise(IAdviseSink* sink, DWORD* cookie) override
    { return impl__Advise_XOleObject_COleControl__UEAAJPEAUIAdviseSink__PEAK_Z(this, sink, cookie); }
    HRESULT STDMETHODCALLTYPE Unadvise(DWORD cookie) override
    { return impl__Unadvise_XOleObject_COleControl__UEAAJK_Z(this, cookie); }
    HRESULT STDMETHODCALLTYPE EnumAdvise(IEnumSTATDATA** list) override
    { return impl__EnumAdvise_XOleObject_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(this, list); }
    HRESULT STDMETHODCALLTYPE GetMiscStatus(DWORD aspect, DWORD* status) override
    { return impl__GetMiscStatus_XOleObject_COleControl__UEAAJKPEAK_Z(this, aspect, status); }
    HRESULT STDMETHODCALLTYPE SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }
};

struct InPlaceObjectInterface final : InterfacePart<IOleInPlaceObjectWindowless, offsetof(COleControl, m_xOleInPlaceObject)> {
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* window) override
    { return impl__GetWindow_XOleInPlaceObject_COleControl__UEAAJPEAPEAUHWND_____Z(this, window); }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InPlaceDeactivate() override
    { return impl__InPlaceDeactivate_XOleInPlaceObject_COleControl__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE UIDeactivate() override
    { return impl__UIDeactivate_XOleInPlaceObject_COleControl__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE SetObjectRects(LPCRECT position, LPCRECT clip) override
    { return impl__SetObjectRects_XOleInPlaceObject_COleControl__UEAAJPEBUtagRECT__0_Z(this, position, clip); }
    HRESULT STDMETHODCALLTYPE ReactivateAndUndo() override
    { return impl__ReactivateAndUndo_XOleInPlaceObject_COleControl__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE OnWindowMessage(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* result) override
    { return impl__OnWindowMessage_XOleInPlaceObject_COleControl__UEAAJI_K_JPEA_J_Z(this, message, wParam, lParam, result); }
    HRESULT STDMETHODCALLTYPE GetDropTarget(IDropTarget** target) override
    { return impl__GetDropTarget_XOleInPlaceObject_COleControl__UEAAJPEAPEAUIDropTarget___Z(this, target); }
};

struct InPlaceActiveObjectInterface final : InterfacePart<IOleInPlaceActiveObject, offsetof(COleControl, m_xOleInPlaceActiveObject)> {
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* window) override
    { return impl__GetWindow_XOleInPlaceActiveObject_COleControl__UEAAJPEAPEAUHWND_____Z(this, window); }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE TranslateAccelerator(MSG* message) override
    { return impl__TranslateAcceleratorW_XOleInPlaceActiveObject_COleControl__UEAAJPEAUtagMSG___Z(this, message); }
    HRESULT STDMETHODCALLTYPE OnFrameWindowActivate(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDocWindowActivate(BOOL active) override
    { return impl__OnDocWindowActivate_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(this, active); }
    HRESULT STDMETHODCALLTYPE ResizeBorder(LPCRECT, IOleInPlaceUIWindow*, BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE EnableModeless(BOOL) override { return S_OK; }
};
// The interface of the control, not that of its data source.
struct DataObjectInterface final : InterfacePart<IDataObject, offsetof(COleControl, m_xDataObject)> {
    HRESULT STDMETHODCALLTYPE GetData(FORMATETC* format, STGMEDIUM* medium) override
    { return impl__GetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, format, medium); }
    HRESULT STDMETHODCALLTYPE GetDataHere(FORMATETC* format, STGMEDIUM* medium) override
    { return impl__GetDataHere_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, format, medium); }
    HRESULT STDMETHODCALLTYPE QueryGetData(FORMATETC* format) override
    { return impl__QueryGetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC___Z(this, format); }
    HRESULT STDMETHODCALLTYPE GetCanonicalFormatEtc(FORMATETC* in, FORMATETC* out) override
    { return impl__GetCanonicalFormatEtc_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__0_Z(this, in, out); }
    HRESULT STDMETHODCALLTYPE SetData(FORMATETC* format, STGMEDIUM* medium, BOOL release) override
    { return impl__SetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(this, format, medium, release); }
    HRESULT STDMETHODCALLTYPE EnumFormatEtc(DWORD direction, IEnumFORMATETC** list) override
    { return impl__EnumFormatEtc_XDataObject_COleControl__UEAAJKPEAPEAUIEnumFORMATETC___Z(this, direction, list); }
    HRESULT STDMETHODCALLTYPE DAdvise(FORMATETC* format, DWORD flags, IAdviseSink* sink, DWORD* cookie) override
    { return impl__DAdvise_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z(this, format, flags, sink, cookie); }
    HRESULT STDMETHODCALLTYPE DUnadvise(DWORD cookie) override
    { return impl__DUnadvise_XDataObject_COleControl__UEAAJK_Z(this, cookie); }
    HRESULT STDMETHODCALLTYPE EnumDAdvise(IEnumSTATDATA** list) override
    { return impl__EnumDAdvise_XDataObject_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(this, list); }
};

struct ViewObjectInterface final : InterfacePart<IViewObjectEx, offsetof(COleControl, m_xViewObject)> {
    HRESULT STDMETHODCALLTYPE Draw(DWORD aspect, LONG index, void* info, DVTARGETDEVICE* device, HDC target, HDC dc,
                                   LPCRECTL bounds, LPCRECTL window, BOOL (STDMETHODCALLTYPE* proceed)(ULONG_PTR),
                                   ULONG_PTR context) override
    { return impl__Draw_XViewObject_COleControl__UEAAJKJPEAXPEAUtagDVTARGETDEVICE__PEAUHDC____2PEBU_RECTL__3P6AH_K_Z4_Z(this, aspect, index, info, device, target, dc, bounds, window, proceed, context); }
    HRESULT STDMETHODCALLTYPE GetColorSet(DWORD aspect, LONG index, void* info, DVTARGETDEVICE* device, HDC target, LOGPALETTE** colors) override
    { return impl__GetColorSet_XViewObject_COleControl__UEAAJKJPEAXPEAUtagDVTARGETDEVICE__PEAUHDC____PEAPEAUtagLOGPALETTE___Z(this, aspect, index, info, device, target, colors); }
    HRESULT STDMETHODCALLTYPE Freeze(DWORD, LONG, void*, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Unfreeze(DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetAdvise(DWORD aspects, DWORD flags, IAdviseSink* sink) override
    { return impl__SetAdvise_XViewObject_COleControl__UEAAJKKPEAUIAdviseSink___Z(this, aspects, flags, sink); }
    HRESULT STDMETHODCALLTYPE GetAdvise(DWORD* aspects, DWORD* flags, IAdviseSink** sink) override
    { return impl__GetAdvise_XViewObject_COleControl__UEAAJPEAK0PEAPEAUIAdviseSink___Z(this, aspects, flags, sink); }
    HRESULT STDMETHODCALLTYPE GetExtent(DWORD aspect, LONG index, DVTARGETDEVICE* device, SIZEL* size) override
    { return impl__GetExtent_XViewObject_COleControl__UEAAJKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z(this, aspect, index, device, size); }
    HRESULT STDMETHODCALLTYPE GetRect(DWORD aspect, RECTL* rect) override
    { return impl__GetRect_XViewObject_COleControl__UEAAJKPEAU_RECTL___Z(this, aspect, rect); }
    HRESULT STDMETHODCALLTYPE GetViewStatus(DWORD* status) override
    { return impl__GetViewStatus_XViewObject_COleControl__UEAAJPEAK_Z(this, status); }
    HRESULT STDMETHODCALLTYPE QueryHitPoint(DWORD aspect, LPCRECT bounds, POINT point, LONG close, DWORD* result) override
    { return impl__QueryHitPoint_XViewObject_COleControl__UEAAJKPEBUtagRECT__UtagPOINT__JPEAK_Z(this, aspect, bounds, point, close, result); }
    HRESULT STDMETHODCALLTYPE QueryHitRect(DWORD aspect, LPCRECT bounds, LPCRECT rect, LONG close, DWORD* result) override
    { return impl__QueryHitRect_XViewObject_COleControl__UEAAJKPEBUtagRECT__0JPEAK_Z(this, aspect, bounds, rect, close, result); }
    HRESULT STDMETHODCALLTYPE GetNaturalExtent(DWORD aspect, LONG index, DVTARGETDEVICE* device, HDC target, DVEXTENTINFO* info, SIZEL* size) override
    { return impl__GetNaturalExtent_XViewObject_COleControl__UEAAJKJPEAUtagDVTARGETDEVICE__PEAUHDC____PEAUtagExtentInfo__PEAUtagSIZE___Z(this, aspect, index, device, target, info, size); }
};

struct PersistStorageInterface final : InterfacePart<IPersistStorage, offsetof(COleControl, m_xPersistStorage)> {
    HRESULT STDMETHODCALLTYPE GetClassID(CLSID* id) override
    { return impl__GetClassID_XPersistStorage_COleControl__UEAAJPEAU_GUID___Z(this, id); }
    HRESULT STDMETHODCALLTYPE IsDirty() override
    { return impl__IsDirty_XPersistStorage_COleControl__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE InitNew(IStorage* storage) override
    { return impl__InitNew_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(this, storage); }
    HRESULT STDMETHODCALLTYPE Load(IStorage* storage) override
    { return impl__Load_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(this, storage); }
    HRESULT STDMETHODCALLTYPE Save(IStorage* storage, BOOL same) override
    { return impl__Save_XPersistStorage_COleControl__UEAAJPEAUIStorage__H_Z(this, storage, same); }
    HRESULT STDMETHODCALLTYPE SaveCompleted(IStorage* storage) override
    { return impl__SaveCompleted_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(this, storage); }
    HRESULT STDMETHODCALLTYPE HandsOffStorage() override
    { return impl__HandsOffStorage_XPersistStorage_COleControl__UEAAJXZ(this); }
};

struct PersistStreamInitInterface final : InterfacePart<IPersistStreamInit, offsetof(COleControl, m_xPersistStreamInit)> {
    HRESULT STDMETHODCALLTYPE GetClassID(CLSID* id) override
    { return impl__GetClassID_XPersistStreamInit_COleControl__UEAAJPEAU_GUID___Z(this, id); }
    HRESULT STDMETHODCALLTYPE IsDirty() override
    { return impl__IsDirty_XPersistStreamInit_COleControl__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE Load(IStream* stream) override
    { return impl__Load_XPersistStreamInit_COleControl__UEAAJPEAUIStream___Z(this, stream); }
    HRESULT STDMETHODCALLTYPE Save(IStream* stream, BOOL clear) override
    { return impl__Save_XPersistStreamInit_COleControl__UEAAJPEAUIStream__H_Z(this, stream, clear); }
    HRESULT STDMETHODCALLTYPE GetSizeMax(ULARGE_INTEGER*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InitNew() override
    { return impl__InitNew_XPersistStreamInit_COleControl__UEAAJXZ(this); }
};

struct PersistMemoryInterface final : InterfacePart<IPersistMemory, offsetof(COleControl, m_xPersistMemory)> {
    HRESULT STDMETHODCALLTYPE GetClassID(CLSID* id) override
    { return impl__GetClassID_XPersistMemory_COleControl__UEAAJPEAU_GUID___Z(this, id); }
    HRESULT STDMETHODCALLTYPE IsDirty() override
    { return impl__IsDirty_XPersistMemory_COleControl__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE Load(void* memory, ULONG size) override
    { return impl__Load_XPersistMemory_COleControl__UEAAJPEAXK_Z(this, memory, size); }
    HRESULT STDMETHODCALLTYPE Save(void*, BOOL, ULONG) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetSizeMax(ULONG*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InitNew() override
    { return impl__InitNew_XPersistMemory_COleControl__UEAAJXZ(this); }
};

struct PersistPropertyBagInterface final : InterfacePart<IPersistPropertyBag, offsetof(COleControl, m_xPersistPropertyBag)> {
    HRESULT STDMETHODCALLTYPE GetClassID(CLSID* id) override
    { return impl__GetClassID_XPersistPropertyBag_COleControl__UEAAJPEAU_GUID___Z(this, id); }
    HRESULT STDMETHODCALLTYPE InitNew() override
    { return impl__InitNew_XPersistPropertyBag_COleControl__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE Load(IPropertyBag* bag, IErrorLog* log) override
    { return impl__Load_XPersistPropertyBag_COleControl__UEAAJPEAUIPropertyBag__PEAUIErrorLog___Z(this, bag, log); }
    HRESULT STDMETHODCALLTYPE Save(IPropertyBag* bag, BOOL clear, BOOL all) override
    { return impl__Save_XPersistPropertyBag_COleControl__UEAAJPEAUIPropertyBag__HH_Z(this, bag, clear, all); }
};

struct OleCacheInterface final : InterfacePart<IOleCache, offsetof(COleControl, m_xOleCache)> {
    HRESULT STDMETHODCALLTYPE Cache(FORMATETC* format, DWORD flags, DWORD* cookie) override
    { return impl__Cache_XOleCache_COleControl__UEAAJPEAUtagFORMATETC__KPEAK_Z(this, format, flags, cookie); }
    HRESULT STDMETHODCALLTYPE Uncache(DWORD cookie) override
    { return impl__Uncache_XOleCache_COleControl__UEAAJK_Z(this, cookie); }
    HRESULT STDMETHODCALLTYPE EnumCache(IEnumSTATDATA** list) override
    { return impl__EnumCache_XOleCache_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(this, list); }
    HRESULT STDMETHODCALLTYPE InitCache(IDataObject* data) override
    { return impl__InitCache_XOleCache_COleControl__UEAAJPEAUIDataObject___Z(this, data); }
    HRESULT STDMETHODCALLTYPE SetData(FORMATETC* format, STGMEDIUM* medium, BOOL release) override
    { return impl__SetData_XOleCache_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(this, format, medium, release); }
};

struct OleControlInterface final : InterfacePart<IOleControl, offsetof(COleControl, m_xOleControl)> {
    HRESULT STDMETHODCALLTYPE GetControlInfo(CONTROLINFO* info) override
    { return impl__GetControlInfo_XOleControl_COleControl__UEAAJPEAUtagCONTROLINFO___Z(this, info); }
    HRESULT STDMETHODCALLTYPE OnMnemonic(MSG* message) override
    { return impl__OnMnemonic_XOleControl_COleControl__UEAAJPEAUtagMSG___Z(this, message); }
    HRESULT STDMETHODCALLTYPE OnAmbientPropertyChange(DISPID id) override
    { return impl__OnAmbientPropertyChange_XOleControl_COleControl__UEAAJJ_Z(this, id); }
    HRESULT STDMETHODCALLTYPE FreezeEvents(BOOL freeze) override
    { return impl__FreezeEvents_XOleControl_COleControl__UEAAJH_Z(this, freeze); }
};

struct ProvideClassInfoInterface final : InterfacePart<IProvideClassInfo2, offsetof(COleControl, m_xProvideClassInfo)> {
    HRESULT STDMETHODCALLTYPE GetClassInfo(ITypeInfo** info) override
    { return impl__GetClassInfoW_XProvideClassInfo_COleControl__UEAAJPEAPEAUITypeInfo___Z(this, info); }
    HRESULT STDMETHODCALLTYPE GetGUID(DWORD kind, GUID* id) override
    { return impl__GetGUID_XProvideClassInfo_COleControl__UEAAJKPEAU_GUID___Z(this, kind, id); }
};

struct SpecifyPropertyPagesInterface final : InterfacePart<ISpecifyPropertyPages, offsetof(COleControl, m_xSpecifyPropertyPages)> {
    HRESULT STDMETHODCALLTYPE GetPages(CAUUID* pages) override
    { return impl__GetPages_XSpecifyPropertyPages_COleControl__UEAAJPEAUtagCAUUID___Z(this, pages); }
};

struct PerPropertyBrowsingInterface final : InterfacePart<IPerPropertyBrowsing, offsetof(COleControl, m_xPerPropertyBrowsing)> {
    HRESULT STDMETHODCALLTYPE GetDisplayString(DISPID id, BSTR* text) override
    { return impl__GetDisplayString_XPerPropertyBrowsing_COleControl__UEAAJJPEAPEA_W_Z(this, id, text); }
    HRESULT STDMETHODCALLTYPE MapPropertyToPage(DISPID id, CLSID* page) override
    { return impl__MapPropertyToPage_XPerPropertyBrowsing_COleControl__UEAAJJPEAU_GUID___Z(this, id, page); }
    HRESULT STDMETHODCALLTYPE GetPredefinedStrings(DISPID id, CALPOLESTR* texts, CADWORD* cookies) override
    { return impl__GetPredefinedStrings_XPerPropertyBrowsing_COleControl__UEAAJJPEAUtagCALPOLESTR__PEAUtagCADWORD___Z(this, id, texts, cookies); }
    HRESULT STDMETHODCALLTYPE GetPredefinedValue(DISPID id, DWORD cookie, VARIANT* value) override
    { return impl__GetPredefinedValue_XPerPropertyBrowsing_COleControl__UEAAJJKPEAUtagVARIANT___Z(this, id, cookie, value); }
};

struct FontNotificationInterface final : InterfacePart<IPropertyNotifySink, offsetof(COleControl, m_xFontNotification)> {
    HRESULT STDMETHODCALLTYPE OnChanged(DISPID id) override
    { return impl__OnChanged_XFontNotification_COleControl__UEAAJJ_Z(this, id); }
    HRESULT STDMETHODCALLTYPE OnRequestEdit(DISPID) override { return S_OK; }
    // Not an interface of the control, only its font knows it.
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override
    {
        const bool known = iid == IID_IUnknown || iid == IID_IPropertyNotifySink;
        *object = known ? this : nullptr;
        if (known) AddRef();
        return known ? S_OK : E_NOINTERFACE;
    }
};

struct QuickActivateInterface final : InterfacePart<IQuickActivate, offsetof(COleControl, m_xQuickActivate)> {
    HRESULT STDMETHODCALLTYPE QuickActivate(QACONTAINER* container, QACONTROL* control) override
    { return impl__QuickActivate_XQuickActivate_COleControl__UEAAJPEAUtagQACONTAINER__PEAUtagQACONTROL___Z(this, container, control); }
    HRESULT STDMETHODCALLTYPE SetContentExtent(SIZEL* size) override
    { return impl__SetContentExtent_XQuickActivate_COleControl__UEAAJPEAUtagSIZE___Z(this, size); }
    HRESULT STDMETHODCALLTYPE GetContentExtent(SIZEL* size) override
    { return impl__GetContentExtent_XQuickActivate_COleControl__UEAAJPEAUtagSIZE___Z(this, size); }
};

struct PointerInactiveInterface final : InterfacePart<IPointerInactive, offsetof(COleControl, m_xPointerInactive)> {
    HRESULT STDMETHODCALLTYPE GetActivationPolicy(DWORD* policy) override
    { return impl__GetActivationPolicy_XPointerInactive_COleControl__UEAAJPEAK_Z(this, policy); }
    HRESULT STDMETHODCALLTYPE OnInactiveMouseMove(LPCRECT bounds, LONG x, LONG y, DWORD keys) override
    { return impl__OnInactiveMouseMove_XPointerInactive_COleControl__UEAAJPEBUtagRECT__JJK_Z(this, bounds, x, y, keys); }
    HRESULT STDMETHODCALLTYPE OnInactiveSetCursor(LPCRECT bounds, LONG x, LONG y, DWORD message, BOOL always) override
    { return impl__OnInactiveSetCursor_XPointerInactive_COleControl__UEAAJPEBUtagRECT__JJKH_Z(this, bounds, x, y, message, always); }
};

template<class Part>
void InstallPart(void*& slot)
{
    static_assert(sizeof(Part) == sizeof(void*), "interface parts are a single vtable pointer");
    new (&slot) Part;
}
}

static void CtlInstallInterfaceParts(COleControl* control)
{
    InstallPart<OleObjectInterface>(control->m_xOleObject);
    InstallPart<InPlaceObjectInterface>(control->m_xOleInPlaceObject);
    InstallPart<InPlaceActiveObjectInterface>(control->m_xOleInPlaceActiveObject);
    InstallPart<DataObjectInterface>(control->m_xDataObject);
    InstallPart<ViewObjectInterface>(control->m_xViewObject);
    InstallPart<PersistStorageInterface>(control->m_xPersistStorage);
    InstallPart<PersistStreamInitInterface>(control->m_xPersistStreamInit);
    InstallPart<PersistMemoryInterface>(control->m_xPersistMemory);
    InstallPart<PersistPropertyBagInterface>(control->m_xPersistPropertyBag);
    InstallPart<OleCacheInterface>(control->m_xOleCache);
    InstallPart<OleControlInterface>(control->m_xOleControl);
    InstallPart<ProvideClassInfoInterface>(control->m_xProvideClassInfo);
    InstallPart<SpecifyPropertyPagesInterface>(control->m_xSpecifyPropertyPages);
    InstallPart<PerPropertyBrowsingInterface>(control->m_xPerPropertyBrowsing);
    InstallPart<FontNotificationInterface>(control->m_xFontNotification);
    InstallPart<QuickActivateInterface>(control->m_xQuickActivate);
    InstallPart<PointerInactiveInterface>(control->m_xPointerInactive);
}

// ---- message map ------------------------------------------------------------
// The afx_msg members of afxctl.h. The dispatcher passes the control in the
// first register, so each entry is the exported handler itself.
#define CTL_HANDLER(message, signature, handler) \
    {message, 0, 0, 0, signature, openmfc::detail::docview::ViewHandler(&handler)},
extern const AFX_MSGMAP_ENTRY COleControlEntries[];
const AFX_MSGMAP_ENTRY COleControlEntries[] = {
    CTL_HANDLER(WM_PAINT, AfxSig_v_D_v, impl__OnPaint_COleControl__IEAAXPEAVCDC___Z)
    CTL_HANDLER(WM_ERASEBKGND, AfxSig_b_D_v, impl__OnEraseBkgnd_COleControl__IEAAHPEAVCDC___Z)
    CTL_HANDLER(WM_NCCREATE, AfxSig_i_v_s, impl__OnNcCreate_COleControl__IEAAHPEAUtagCREATESTRUCTW___Z)
    CTL_HANDLER(WM_NCCALCSIZE, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_COleControl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z)
    CTL_HANDLER(WM_SIZE, AfxSig_v_u_ii, impl__OnSize_COleControl__IEAAXIHH_Z)
    CTL_HANDLER(WM_MOVE, AfxSig_v_v_ii, impl__OnMove_COleControl__IEAAXHH_Z)
    CTL_HANDLER(WM_SHOWWINDOW, AfxSig_v_u_u, impl__OnShowWindow_COleControl__IEAAXHI_Z)
    CTL_HANDLER(WM_CREATE, AfxSig_i_v_s, impl__OnCreate_COleControl__IEAAHPEAUtagCREATESTRUCTW___Z)
    CTL_HANDLER(WM_SETTEXT, AfxSig_i_v_S, impl__OnSetText_COleControl__IEAAHPEB_W_Z)
    CTL_HANDLER(WM_NCPAINT, AfxSig_v_v_v, impl__OnNcPaint_COleControl__IEAAXXZ)
    CTL_HANDLER(WM_DESTROY, AfxSig_v_v_v, impl__OnDestroy_COleControl__IEAAXXZ)
    CTL_HANDLER(WM_ENTERIDLE, AfxSig_v_u_W, impl__OnEnterIdle_COleControl__IEAAXIPEAVCWnd___Z)
    CTL_HANDLER(WM_KILLFOCUS, AfxSig_v_W_v, impl__OnKillFocus_COleControl__IEAAXPEAVCWnd___Z)
    CTL_HANDLER(WM_SETFOCUS, AfxSig_v_W_v, impl__OnSetFocus_COleControl__IEAAXPEAVCWnd___Z)
    CTL_HANDLER(OCM_CTLCOLORBTN, AfxSig_l_w_l, impl__OnOcmCtlColorBtn_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORDLG, AfxSig_l_w_l, impl__OnOcmCtlColorDlg_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLOREDIT, AfxSig_l_w_l, impl__OnOcmCtlColorEdit_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORLISTBOX, AfxSig_l_w_l, impl__OnOcmCtlColorListBox_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORMSGBOX, AfxSig_l_w_l, impl__OnOcmCtlColorMsgBox_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORSCROLLBAR, AfxSig_l_w_l, impl__OnOcmCtlColorScrollBar_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORSTATIC, AfxSig_l_w_l, impl__OnOcmCtlColorStatic_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(WM_MOUSEMOVE, AfxSig_v_u_p, impl__OnMouseMove_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_NCHITTEST, AfxSig_l_p, impl__OnNcHitTest_COleControl__IEAA_JVCPoint___Z)
    CTL_HANDLER(WM_MOUSEACTIVATE, AfxSig_i_W_uu, impl__OnMouseActivate_COleControl__IEAAHPEAVCWnd__II_Z)
    CTL_HANDLER(WM_NCLBUTTONDOWN, AfxSig_v_u_p, impl__OnNcLButtonDown_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_LBUTTONDOWN, AfxSig_v_u_p, impl__OnLButtonDown_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_LBUTTONUP, AfxSig_v_u_p, impl__OnLButtonUp_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_LBUTTONDBLCLK, AfxSig_v_u_p, impl__OnLButtonDblClk_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_MBUTTONDOWN, AfxSig_v_u_p, impl__OnMButtonDown_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_MBUTTONUP, AfxSig_v_u_p, impl__OnMButtonUp_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_MBUTTONDBLCLK, AfxSig_v_u_p, impl__OnMButtonDblClk_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_RBUTTONDOWN, AfxSig_v_u_p, impl__OnRButtonDown_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_RBUTTONUP, AfxSig_v_u_p, impl__OnRButtonUp_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_RBUTTONDBLCLK, AfxSig_v_u_p, impl__OnRButtonDblClk_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_KEYDOWN, AfxSig_v_u_uu, impl__OnKeyDown_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_KEYUP, AfxSig_v_u_uu, impl__OnKeyUp_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_CHAR, AfxSig_v_u_uu, impl__OnChar_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_SYSKEYDOWN, AfxSig_v_u_uu, impl__OnSysKeyDown_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_SYSKEYUP, AfxSig_v_u_uu, impl__OnSysKeyUp_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_INITMENUPOPUP, AfxSig_v_M_ub, impl__OnInitMenuPopup_COleControl__IEAAXPEAVCMenu__IH_Z)
    CTL_HANDLER(WM_MENUSELECT, AfxSig_v_uu_M, impl__OnMenuSelect_COleControl__IEAAXIIPEAUHMENU_____Z)
    CTL_HANDLER(WM_CANCELMODE, AfxSig_v_v_v, impl__OnCancelMode_COleControl__IEAAXXZ)
    CTL_HANDLER(WM_SETCURSOR, AfxSig_b_W_uu, impl__OnSetCursor_COleControl__IEAAHPEAVCWnd__II_Z)
    CTL_HANDLER(WM_GETDLGCODE, AfxSig_u_v_v, impl__OnGetDlgCode_COleControl__IEAAIXZ)
    CTL_HANDLER(0x0362 /* WM_SETMESSAGESTRING */, AfxSig_l_w_l, impl__OnSetMessageString_COleControl__IEAA_J_K_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
#undef CTL_HANDLER

const AFX_MSGMAP* AFXAPI COleControl::GetThisMessageMap() {
    static const AFX_MSGMAP map = {&CWnd::GetThisMessageMap, COleControlEntries};
    return &map;
}
const AFX_MSGMAP* COleControl::GetMessageMap() const { return GetThisMessageMap(); }
