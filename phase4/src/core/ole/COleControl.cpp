// COleControl — OpenMFC implementation.
// Sources: global_ole-5_impl.cpp, global_ole-6_impl.cpp, global_olecontrol_batch1.cpp, global_olecontrol_batch2.cpp, manual_small_stub_implementations.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SdkVirtualCall.h"
#include "detail/ViewMessageMap.h"
#include "detail/COleControlSupport.h"
#include "detail/AuxDataSupport.h"
#include "detail/Ole6ImplSupport.h"
#include "detail/OlecontrolBatch2Support.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/OlecoreSupport.h"
#include <olectl.h>
#include <deque>
#include <utility>
#include "detail/VirtualCall.h"

// COleControl methods that the corrected retail member layout makes
// implementable for real. Every function here was decoded from the retail
// mfc140u export (ordinal -> RVA -> objdump) rather than inferred, and the
// member offsets the disassembly uses are exactly the ones transcribed into
// include/openmfc/afxole.h (see the layout assertions in detail/OlecoreSupport.cpp and below).
//
// The retail bitfield word lives at this+0x160; bit positions referenced below
// are the ones the shipping code actually tests:
//   bit  2 = m_bModified, bit 10 = m_bInPlaceActive.
//
// Kept in a global_*.cpp file so the build's AUTO_EXCLUDES pass drops the
// generated stubs for these ordinals.
//
// Resolving an export that mfc140_rva_symbols.json reports as "NOT FOUND":
// that map is rva -> symbol, so when the linker's /OPT:ICF folded several
// exports onto one address only one of them survives the inversion (14,022
// exports, 12,478 distinct RVAs).  The lost ones are recoverable by joining
// mfc_complete_ordinal_mapping.json (symbol -> ordinal, mfc140u) against the
// export address table of
//   ~/msvc/VC/Redist/MSVC/14.51.36231/x64/Microsoft.VC145.MFC/mfc140u.dll
// (objdump -p, "Ordinal  Address" rows).  Several bodies below were decoded
// that way and cite mfc140u RVAs; the DLL-wide folded bodies worth knowing are
// 0x27d0 `ret` (158 exports fold onto it), 0x71e0 `xor eax,eax ; ret` (134) and
// 0x3a60 `mov eax,1 ; ret` (101) -- counts measured by that same ordinal join
// over mfc140u, not by mfc140_rva_symbols.json, whose own totals (14,022 named
// ordinals resolving to 12,478 distinct RVAs) describe the MBCS mfc140.dll.
// Do NOT mix the two RVA spaces: RVAs cited as
// "mfc140" elsewhere in this file come from the MBCS mfc140.dll and differ.
// The real MFC headers on this host
// (~/msvc/VC/Tools/MSVC/14.51.36231/atlmfc/include/afxctl.h) give the virtual
// declaration order, which is what pins the vtable slot numbers cited below.

#include "openmfc/afxwin.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxole.h"
#include "openmfc/afxstat_.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

#include "detail/COleControlMetafileSupport.h"
#include "detail/COleControlConnectionSupport.h"


extern "C" BOOL MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*, const CRuntimeClass*);
extern "C" void* MS_ABI impl___0CArchiveStream__QEAA_PEAVCArchive___Z(void*, CArchive*);
extern "C" void MS_ABI impl__AfxThrowArchiveException__YAXHPEB_W_Z(int, const wchar_t*);
extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException*);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);
extern "C" int MS_ABI impl__ReflectChildNotify_CWnd__IEAAHI_K_JPEA_J_Z(CWnd*, unsigned int, unsigned __int64, __int64, __int64*);
extern "C" int MS_ABI impl__ReadFromStream_CPropertySet__QEAAHPEAUIStream___Z(void*, IStream*);
extern "C" void* MS_ABI impl__GetSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(void*, const GUID*);
extern "C" void* MS_ABI impl___0CPropbagPropExchange__QEAA_PEAUIPropertyBag__PEAUIErrorLog__HH_Z(void*, IPropertyBag*, IErrorLog*, int, int);
extern "C" void MS_ABI impl___1CPropbagPropExchange__UEAA_XZ(void*);
// Shared transcriptions of retail's private font helpers (CArchivePropExchange.cpp).
IFont* OpenMfcCtlCreateFontFromStream(IStream*);
int OpenMfcCtlIsSameFont(const void*, IFontDisp*);

extern "C" CPoint* MS_ABI impl__SetWindowOrg_CDC__QEAA_AVCPoint__HH_Z(CDC*, CPoint*, int, int);

// Dependencies used by the retail persistence and control-window paths.
extern "C" void MS_ABI impl__AfxLockGlobals__YAXH_Z(int);
extern "C" void MS_ABI impl__AfxUnlockGlobals__YAXH_Z(int);
extern "C" void MS_ABI impl__SetAtGrow_CPtrArray__QEAAX_JPEAX_Z(CPtrArray*, long long, void*);
extern "C" int MS_ABI impl__PX_ULong__YAHPEAVCPropExchange__PEB_WAEAK_Z(void*, const wchar_t*, unsigned long*);
extern "C" int MS_ABI impl__PX_Color__YAHPEAVCPropExchange__PEB_WAEAKK_Z(void*, const wchar_t*, unsigned long*, unsigned long);
extern "C" int MS_ABI impl__PX_Short__YAHPEAVCPropExchange__PEB_WAEAFF_Z(void*, const wchar_t*, short*, short);
extern "C" int MS_ABI impl__PX_Bool__YAHPEAVCPropExchange__PEB_WAEAHH_Z(void*, const wchar_t*, int*, int);
extern "C" int MS_ABI impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__1_Z(void*, const wchar_t*, CString*, const wchar_t*);
extern "C" int MS_ABI impl__PX_Font__YAHPEAVCPropExchange__PEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(void*, const wchar_t*, void*, const FONTDESC*, IFontDisp*);
extern "C" void MS_ABI impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(void*, const void*, void*);
extern "C" short MS_ABI impl__AmbientAppearance_COleControl__QEAAFXZ(COleControl*);
extern "C" unsigned long MS_ABI impl__AmbientBackColor_COleControl__QEAAKXZ(COleControl*);
extern "C" unsigned long MS_ABI impl__AmbientForeColor_COleControl__QEAAKXZ(COleControl*);
extern "C" IFontDisp* MS_ABI impl__AmbientFont_COleControl__QEAAPEAUIFontDisp__XZ(COleControl*);
extern "C" const CString* MS_ABI impl__InternalGetText_COleControl__QEAAAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(COleControl*);
extern "C" void MS_ABI impl__SetText_COleControl__QEAAXPEB_W_Z(COleControl*, const wchar_t*);
extern "C" void MS_ABI impl__ThrowError_COleControl__QEAAXJII_Z(COleControl*, long, unsigned int, unsigned int);
extern "C" void MS_ABI impl__ThrowError_COleControl__QEAAXJPEB_WI_Z(COleControl*, long, const wchar_t*, unsigned int);
extern "C" void MS_ABI impl__ResizeOpenControl_COleControl__IEAAXHH_Z(COleControl*, int, int);
extern "C" COleDispatchException* MS_ABI impl___0COleDispatchException__QEAA_PEB_WIG_Z(COleDispatchException*, const wchar_t*, UINT, WORD);
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
extern "C" void* MS_ABI impl___0CPropertySet__QEAA_U_GUID___Z(void*, const GUID*);
extern "C" void MS_ABI impl___1CPropertySet__QEAA_XZ(void*);
extern "C" void* MS_ABI impl__AddSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(void*, const GUID*);
extern "C" int MS_ABI impl__SetSectionName_CPropertySection__QEAAHPEB_W_Z(void*, const wchar_t*);
extern "C" int MS_ABI impl__WriteToStream_CPropertySet__QEAAHPEAUIStream___Z(void*, IStream*);
extern "C" void* MS_ABI impl___0CPropsetPropExchange__QEAA_AEAVCPropertySection__PEAUIStorage__H_Z(void*, void*, void*, int);
extern "C" BOOL MS_ABI impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z(CWnd*, DWORD, const wchar_t*, const wchar_t*, DWORD, int, int, int, int, HWND, HMENU, void*);

extern "C" LRESULT MS_ABI impl__WindowProc_CWnd__MEAA_JI_K_J_Z(CWnd*, UINT, WPARAM, LPARAM);
extern "C" int MS_ABI impl__Lookup_CMapWordToPtr__QEBAHGAEAPEAX_Z(const CMapWordToPtr*, unsigned short, void*&);
extern "C" int MS_ABI impl__RemoveKey_CMapWordToPtr__QEAAHG_Z(CMapWordToPtr*, unsigned short);
extern "C" void** MS_ABI impl___ACMapWordToPtr__QEAAAEAPEAXG_Z(CMapWordToPtr*, unsigned short);

namespace openmfc { namespace detail { namespace colecontrol {
AFX_MODULE_STATE* ParkingModuleState();
void RegisterParkingWindowClass();
} } }

extern "C" BOOL AFXAPI impl__DestroyWindow_CWnd__UEAAHXZ(CWnd*);
extern "C" HWND MS_ABI impl__Detach_CWnd__QEAAPEAUHWND____XZ(CWnd*);
extern "C" BOOL impl__OnRenderData_COleDataSource__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(COleDataSource*, FORMATETC*, STGMEDIUM*);
extern "C" void impl__DelayRenderData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(COleDataSource*, CLIPFORMAT, FORMATETC*);
extern "C" void impl__DelaySetData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(COleDataSource*, CLIPFORMAT, FORMATETC*);

// ---- sibling impl_ exports called by the bodies in this file ----
// (see the link rule at the top of the campaign briefing: C++ methods of other
// classes exist in this DLL only as impl__ thunks, so they must be called by
// their thunk name.  Every declaration below matches a definition that exists
// today -- CFontHolder.cpp, CDC.cpp, CCmdTarget.cpp, CMFC_misc_stubs.cpp,
// CStringArray.cpp, CDWordArray.cpp, core/window/Thunks.cpp.)
extern "C" void* MS_ABI
impl__GetFontDispatch_CFontHolder__QEAAPEAUIFontDisp__XZ(void* pHolder);
extern "C" void MS_ABI
impl__QueryTextMetrics_CFontHolder__QEAAXPEAUtagTEXTMETRICW___Z(void* pHolder,
                                                               TEXTMETRICW* ptm);
extern "C" int MS_ABI
impl__GetDisplayString_CFontHolder__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pHolder, CString* pValue);
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC hDC);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__ScrollWindow_CWnd__QEAAXHHPEBUtagRECT__0_Z(
    CWnd* pThis, int dx, int dy, const RECT* lpRect, const RECT* lpClipRect);
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, void* pOldWnd);
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();
extern "C" int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(unsigned int nID,
                                                        wchar_t* lpszBuf,
                                                        unsigned int nMaxBuf);
extern "C" void MS_ABI impl__EnableTypeLib_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void MS_ABI
impl__SetAtGrow_CStringArray__QEAAX_JAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CStringArray* pThis, long long nIndex, const CString& value);
extern "C" void MS_ABI impl__SetAtGrow_CDWordArray__QEAAX_JK_Z(
    CDWordArray* pThis, long long nIndex, unsigned long value);
extern "C" void* MS_ABI impl___0CStringArray__QEAA_XZ(CStringArray* pThis);
extern "C" void MS_ABI impl___1CStringArray__UEAA_XZ(CStringArray* pThis);
extern "C" long long MS_ABI impl__Append_CStringArray__QEAA_JAEBV1__Z(
    CStringArray* pThis, const CStringArray* pSrc);
extern "C" void* MS_ABI impl___0CDWordArray__QEAA_XZ(CDWordArray* pThis);
extern "C" void MS_ABI impl___1CDWordArray__UEAA_XZ(CDWordArray* pThis);
extern "C" long long MS_ABI impl__Append_CDWordArray__QEAA_JAEBV1__Z(
    CDWordArray* pThis, const CDWordArray* pSrc);
// CConnectionPoint.cpp defines these retail-layout placement thunks; COleControl
// constructs the two embedded points at +0x2d0 and +0x330 in retail.
extern "C" void* MS_ABI impl___0CConnectionPoint__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CConnectionPoint__UEAA_XZ(void* pThis);

// ---- forward declarations of exports defined later in this file ----
extern "C" void MS_ABI impl__InitStockEventMask_COleControl__IEAAXXZ(
    COleControl* pThis);
extern "C" void MS_ABI impl__InitStockPropMask_COleControl__IEAAXXZ(
    COleControl* pThis);
extern "C" int MS_ABI impl__OnGetViewExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z(
    COleControl* pThis, unsigned long dwAspect, long lindex, void* ptd,
    SIZEL* lpsizel);

// ---- sibling impl_ exports used by the window-message handlers below ----
// (CWnd::OnWndMsg lives in core/window/CWnd.cpp; CReflectorWnd::SetControl in
// core/window/CReflectorWnd.cpp.  Both definitions were checked before being
// declared here, per the campaign's link rule.)
extern "C" int MS_ABI impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z(
    CWnd* pThis, UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
extern "C" void MS_ABI impl__SetControl_CReflectorWnd__QEAAXPEAVCOleControl___Z(
    void* pThis, void* pControl);

// ---- further sibling impl_ exports used by the bodies added below ----
// Every one of these was checked to have a definition before being declared
// here, per the campaign's link rule:
//   core/ole/Thunks.cpp                 IsSubclassedControl
//   core/runtime/CCmdTarget.cpp         GetInterface, GetThisConnectionMap
//   core/gdi/CRectTracker.cpp           HitTest, Draw
//   featurepack/CMFC_misc_stubs.cpp     AfxLockTempMaps / AfxUnlockTempMaps
extern "C" int MS_ABI impl__IsSubclassedControl_COleControl__UEAAHXZ(COleControl* pThis);
extern "C" IUnknown* MS_ABI impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(
    CCmdTarget* pThis, const void* piid);
extern "C" const void* MS_ABI
impl__GetThisConnectionMap_CCmdTarget__KAPEBUAFX_CONNECTIONMAP__XZ();
extern "C" int MS_ABI impl__HitTest_CRectTracker__QEBAHVCPoint___Z(
    const void* pThis, unsigned long long point);
extern "C" void MS_ABI impl__Draw_CRectTracker__QEBAXPEAVCDC___Z(
    const void* pThis, void* pDC);
extern "C" void MS_ABI impl__AfxLockTempMaps__YAXXZ();
extern "C" int MS_ABI impl__AfxUnlockTempMaps__YAHH_Z(int bDeleteTemps);
extern "C" int MS_ABI impl__SaveDC_CDC__QEAAHXZ(CDC* pThis);
extern "C" int MS_ABI impl__RestoreDC_CDC__QEAAHH_Z(CDC* pThis, int nSavedDC);

namespace {

// ---- COleControl's two static maps, copied out of retail .rdata -------------
// ?GetConnectionMap@COleControl@@ and ?GetThisConnectionMap@COleControl@@ are
// one ICF-folded body at mfc140u 0x1deff0 (`lea rax,[rip+0x144301] ; ret`) that
// hands back the AFX_CONNECTIONMAP at rva 0x3232f8.  Its 16 bytes read
//     { pfnGetBaseMap = 0x1de8e0, lpEntries = 0x34b5d0 }
// where 0x1de8e0 is CCmdTarget::GetThisConnectionMap (itself ICF-folded with
// CCmdTarget::GetConnectionMap), and the entry table at 0x34b5d0 reads
//     { piid = 0x2d9d28, nOffset = 0x330 }, { NULL, (size_t)-1 }
// with the 16 bytes at 0x2d9d28 being 02 bc fb 9b f1 ef 1a 10 84 ed 00 aa 00 34
// 1d 07 = IID_IPropertyNotifySink.  nOffset 0x330 is afxole.h's m_xPropConnPt.
//
// ?GetEventMap@COleControl@@ and ?GetThisEventMap@COleControl@@ are likewise
// one body at mfc140u 0x1e3560 yielding the AFX_EVENTMAP at rva 0x33e2d0 --
// whose 24 bytes are all zero.  COleControl is the root of the event-map chain
// (pfnGetBaseMap NULL ends the walk) and declares no events, and its
// lpStockEventMask is never dereferenced because InitStockEventMask reads that
// field only from the *first* map in the chain, i.e. from the derived control's.
//
// The two struct shapes below are the real afxctl.h AFX_EVENTMAP /
// AFX_EVENTMAP_ENTRY and afxwin.h AFX_CONNECTIONMAP / AFX_CONNECTIONMAP_ENTRY;
// core/runtime/CCmdTarget.cpp models the same two for CCmdTarget's own maps.
struct EventMapEntry {                          // AFX_EVENTMAP_ENTRY, 0x18 bytes
    unsigned int   flags;                       // +0x00
    long           dispid;                      // +0x04
    const wchar_t* pszName;                     // +0x08
    const char*    lpszParams;                  // +0x10
};
struct EventMap {                               // AFX_EVENTMAP
    const EventMap* (MS_ABI* pfnGetBaseMap)();  // +0x00
    const EventMapEntry* lpEntries;             // +0x08
    unsigned long*       lpStockEventMask;      // +0x10
};
struct ConnectionMapEntry {                     // AFX_CONNECTIONMAP_ENTRY
    const IID* piid;
    size_t     nOffset;
};
struct ConnectionMap {                          // AFX_CONNECTIONMAP
    const void* (MS_ABI* pfnGetBaseMap)();
    const ConnectionMapEntry* pEntry;
};
static_assert(sizeof(EventMapEntry) == 0x18,
              "AFX_EVENTMAP_ENTRY is 0x18 bytes -- retail strides the entry array by 0x18");
static_assert(offsetof(EventMapEntry, dispid) == 0x04, "AFX_EVENTMAP_ENTRY::dispid at +0x04");
static_assert(offsetof(EventMapEntry, pszName) == 0x08, "AFX_EVENTMAP_ENTRY::pszName at +0x08");
static_assert(offsetof(EventMap, lpEntries) == 0x08, "AFX_EVENTMAP::lpEntries at +0x08");
static_assert(offsetof(EventMap, lpStockEventMask) == 0x10,
              "AFX_EVENTMAP::lpStockEventMask at +0x10");

const EventMap g_eventMap_COleControl = { nullptr, nullptr, nullptr };

// {9BFBBC02-EFF1-101A-84ED-00AA00341D07} -- the bytes at mfc140u rva 0x2d9d28.
const IID kIID_IPropertyNotifySink =
    { 0x9BFBBC02, 0xEFF1, 0x101A, { 0x84, 0xED, 0x00, 0xAA, 0x00, 0x34, 0x1D, 0x07 } };
static_assert(offsetof(COleControl, m_xEventConnPt) == 0x2d0,
              "COleControl event connection point at +0x2d0");
static_assert(offsetof(COleControl, m_xPropConnPt) == 0x330,
              "retail's connection-map entry names nOffset 0x330");
static_assert(sizeof(COleControl::ConnectionPointStorage) == 0x60,
              "retail CConnectionPoint storage size");
static_assert(offsetof(COleControl::ConnectionPointStorage, m_ccmdTargetPrefix) == 0,
              "CConnectionPoint CCmdTarget prefix starts at +0x00");
static_assert(offsetof(COleControl::ConnectionPointStorage, m_nOffset) == 0x40,
              "CConnectionPoint::m_nOffset at +0x40");
static_assert(offsetof(COleControl::ConnectionPointStorage, m_pUnkFirstConnection) == 0x48,
              "CConnectionPoint first-connection pointer at +0x48");
static_assert(offsetof(COleControl::ConnectionPointStorage, m_pConnections) == 0x50,
              "CConnectionPoint connection array at +0x50");
static_assert(offsetof(COleControl::ConnectionPointStorage, m_xConnPtVftable) == 0x58,
              "CConnectionPoint::XConnPt view at +0x58");
static_assert(offsetof(COleControl, m_xEventConnPt) +
                  offsetof(COleControl::ConnectionPointStorage, m_xConnPtVftable) == 0x328,
              "retail event connection-point interface at +0x328");
static_assert(offsetof(COleControl, m_pReflect) == 0x150,
              "COleControl::m_pReflect at +0x150");
static_assert(offsetof(COleControl, m_pInPlaceSiteWndless) == 0x1e0,
              "COleControl windowless site union at +0x1e0");
static_assert(offsetof(COleControl, m_pInPlaceFrame) == 0x208,
              "COleControl::m_pInPlaceFrame at +0x208");
const ConnectionMapEntry g_connEntries_COleControl[] = {
    { &kIID_IPropertyNotifySink, offsetof(COleControl, m_xPropConnPt) },
    { nullptr, (size_t)-1 }
};
const ConnectionMap g_connectionMap_COleControl = {
    &impl__GetThisConnectionMap_CCmdTarget__KAPEBUAFX_CONNECTIONMAP__XZ,
    g_connEntries_COleControl
};

// CRectTracker as OpenMFC lays it out (phase4/src/core/gdi/CRectTracker.cpp,
// harvested with cl.exe /d1reportSingleClassLayoutCRectTracker, size 80).  The
// two fields the COleControl bodies below read are exactly the two the retail
// disassembly reads at +0x08 and +0x24, so the layouts agree.
struct TrackerView {
    const void*  vfptr;          // 0x00
    unsigned int m_nStyle;       // 0x08
    RECT         m_rect;         // 0x0C
    SIZE         m_sizeMin;      // 0x1C
    int          m_nHandleSize;  // 0x24
};
static_assert(offsetof(TrackerView, m_nStyle) == 0x08, "CRectTracker::m_nStyle at +0x08");
static_assert(offsetof(TrackerView, m_rect) == 0x0C, "CRectTracker::m_rect at +0x0C");
static_assert(offsetof(TrackerView, m_nHandleSize) == 0x24, "CRectTracker::m_nHandleSize at +0x24");
// CRectTracker::resizeInside | CRectTracker::resizeOutside
const unsigned int kTrackerResizeMask = 0x18;

// The unexported border helper the OnNcPaint body below calls, transcribed from
// retail mfc140u 0x1e03a0.  It has no export, so it is reproduced here:
//     lea rbx,[rcx+8]                 ; &pDC->m_hDC (CDC::m_hDC is at +8, which
//                                     ;  is also where OpenMFC's CDC keeps it --
//                                     ;  see DcHandle() in core/gdi/CRectTracker.cpp)
//     if (bBorder)  DrawEdge(hdc, lpRect,
//                            bClientEdge ? 0x0C : 0x03,
//                            bClientEdge ? 0x600F : 0xA00F);
//     if (bClientEdge) DrawEdge(hdc, lpRect, 0x0A, 0x200F);
// The two flag words are literally what the `sbb`/`and`/`add` idioms compute:
// 0xA00F = BF_MONO|BF_ADJUST|BF_RECT, 0x600F = BF_FLAT|BF_ADJUST|BF_RECT,
// 0x200F = BF_ADJUST|BF_RECT, 0x0A = EDGE_SUNKEN.  BF_ADJUST means each call
// shrinks *lpRect in place, and the caller depends on that: the scrollbar-corner
// rectangle is computed from the rect AFTER these calls have adjusted it.
void DrawTrackerBorder(HDC hdc, RECT* lpRect, int bBorder, int bClientEdge)
{
    if (bBorder)
        ::DrawEdge(hdc, lpRect, bClientEdge ? 0x0Cu : 0x03u,
                   (unsigned int)(bClientEdge ? 0x600F : 0xA00F));
    if (bClientEdge)
        ::DrawEdge(hdc, lpRect, 0x0Au, 0x200Fu);
}

// Retail's RELEASE helper (mfc140 0x26ba84), used by OnHide below:
//     if (*ppUnk != NULL) { (*ppUnk)->Release(); *ppUnk = NULL; }
// (the disassembly loads vtable slot 2 -- byte offset 0x10 -- i.e. Release.)
void ReleaseIface(void** ppUnk)
{
    if (ppUnk == nullptr || *ppUnk == nullptr) return;
    IUnknown* p = static_cast<IUnknown*>(*ppUnk);
    p->Release();
    *ppUnk = nullptr;
}

// Shared coordinate transform transcribed from ParentToClient's retail body
// at mfc140u RVA 0x1e60e0. Retail obtains the client offset through virtual
// slot 0x4a8; the OpenMFC COleControl declaration omits that virtual, so this
// calls its base thunk directly rather than indexing the incompatible vtable.
// This does not honor a derived GetClientOffset override. The null checks are
// defensive deviations from retail's direct loads.
unsigned int ParentToClientLocal(const COleControl* pThis, const RECT* lprcBounds,
                                 POINT* pPoint, int bHitTest)
{
    long dx = 0, dy = 0;
    openmfc::detail::Virtual<149>(impl__GetClientOffset_COleControl__UEBAXPEAJ0_Z)(pThis, &dx, &dy);

    unsigned int nHit = 0;
    if (bHitTest && lprcBounds != nullptr && pPoint != nullptr &&
        ::PtInRect(lprcBounds, *pPoint)) {
        if (dx > 0) {
            RECT rc = *lprcBounds;
            ::InflateRect(&rc, -dx, -dy);
            nHit = ::PtInRect(&rc, *pPoint) ? HTCLIENT : HTBORDER;
        } else {
            nHit = HTCLIENT;
        }
    }
    if (lprcBounds != nullptr && pPoint != nullptr) {
        pPoint->x -= lprcBounds->left + dx;
        pPoint->y -= lprcBounds->top + dy;
    }
    return nHit;
}

// Reproduce IsSubclassedControl's test from retail mfc140u RVA 0x1dfed0:
// when m_pfnSuper is null, call the inherited virtual GetSuperWndProcAddr and
// compare its result against &m_pfnSuper. The COleControl declaration here
// omits IsSubclassedControl's retail virtual slot, so callers use this base
// logic rather than indexing the shifted COleControl vtable.
BOOL IsSubclassedControlLocal(COleControl* pThis)
{
    if (pThis->m_pfnSuper != nullptr) return FALSE;
    return pThis->GetSuperWndProcAddr() != &pThis->m_pfnSuper;
}

// MAKELONG for the two 16-bit halves the retail packs into an LPARAM, then
// sign-extended to 64 bits exactly as retail's `movslq` does.
LPARAM PackLParam(long lo, long hi)
{
    const unsigned int v = (static_cast<unsigned int>(lo) & 0xFFFFu) |
                           ((static_cast<unsigned int>(hi) & 0xFFFFu) << 16);
    return static_cast<LPARAM>(static_cast<long>(v));
}

}  // namespace

// ---- shared infrastructure for the retail-transcribed bodies below ----------
extern "C" void* MS_ABI impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(
    void*, AFX_MODULE_STATE*);
extern "C" void MS_ABI impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(void*);
extern "C" unsigned long MS_ABI impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
    CCmdTarget* pThis, const void* iid, void** ppvObj);
extern "C" unsigned long MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget* pThis);
extern "C" unsigned long MS_ABI impl__ExternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget* pThis);

// Base implementation at a position of the afxctl.h vtable (detail/COleControlBaseSlots.cpp).
const void* CtlBaseFunction(size_t byteOffset);

namespace {

// Retail virtual dispatch.  A live COleControl is always an instance of a
// client-derived class whose vtable was laid out by the client's compiler from
// the real afxctl.h, so retail's `call *<off>(vfptr)` is reproduced by reading
// the very same byte offset out of the object's own vtable.  (OpenMFC's own
// C++ declaration of COleControl does not share that slot order, which is why
// the bodies below never call COleControl virtuals as C++ members.)
// While ~COleControl runs the vtable is OpenMFC's own; the base implementation
// of the same position is used then.
template <class Fn>
inline Fn CtlVirt(const void* pObj, size_t byteOffset)
{
    if (const void* base = openmfc::detail::sdk::HasClientVtable(pObj) ? nullptr : CtlBaseFunction(byteOffset))
        return reinterpret_cast<Fn>(const_cast<void*>(base));
    const void* const* vft = *static_cast<const void* const* const*>(pObj);
    return reinterpret_cast<Fn>(const_cast<void*>(vft[byteOffset / sizeof(void*)]));
}

// COM interface dispatch by vtable index (IUnknown = 0..2).
template <class Fn>
inline Fn ComSlot(const void* pItf, unsigned index)
{
    const void* const* vft = *static_cast<const void* const* const*>(pItf);
    return reinterpret_cast<Fn>(const_cast<void*>(vft[index]));
}

// METHOD_PROLOGUE_EX: retail recovers the outer COleControl by subtracting the
// nested interface's member offset from the interface pointer.
inline COleControl* CtlFromIface(const void* pItf, size_t memberOffset)
{
    return reinterpret_cast<COleControl*>(
        const_cast<char*>(static_cast<const char*>(pItf)) - memberOffset);
}

// AFX_MANAGE_STATE(pThis->m_pModuleState) -- every nested-interface body in
// retail opens with ??0AFX_MAINTAIN_STATE2 on CCmdTarget+0x38 (u 0x133170).
class CtlModuleScope {
    void* m_fields[2];
public:
    explicit CtlModuleScope(COleControl* pCtl)
    {
        impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(
            m_fields, pCtl->m_pModuleState);
    }
    ~CtlModuleScope() { impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(m_fields); }
    CtlModuleScope(const CtlModuleScope&) = delete;
    CtlModuleScope& operator=(const CtlModuleScope&) = delete;
};

}  // namespace

// ==== BEGIN w1 helpers ====
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long);
extern "C" void MS_ABI impl__SendAdvise_COleControl__IEAAXI_Z(COleControl*, unsigned int);
extern "C" void MS_ABI impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(HMENU, HMENU, HMENU);

extern "C" void* MS_ABI impl___0CControlFrameWnd__QEAA_PEAVCOleControl___Z(void*, void*);
extern "C" int MS_ABI impl__Create_CReflectorWnd__QEAAHAEBVCRect__PEAUHWND_____Z(void*, const CRect&, HWND);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd*, int);
extern "C" void MS_ABI impl__AfxCancelModes__YAXPEAUHWND_____Z(HWND);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" CMenu* MS_ABI impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(HMENU);
extern "C" int MS_ABI impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(CCmdUI*, CCmdTarget*, int);
extern "C" int MS_ABI impl__Track_CRectTracker__QEAAHPEAVCWnd__VCPoint__H0_Z(void*, void*, unsigned long long, int, void*);
void CtlConstructReflector(void*);
namespace {
void CtlDeactivate(COleControl* pThis) {
    void* inPlace = &pThis->m_xOleInPlaceObject;
    ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*)>(inPlace, 5)(inPlace);
}
}


extern "C" int MS_ABI impl__PX_Long__YAHPEAVCPropExchange__PEB_WAEAJ_Z(void*, const wchar_t*, long*);
extern "C" CFont* MS_ABI impl__Select_CFontHolder__QEAAPEAVCFont__PEAVCDC__JJ_Z(void*, CDC*, long, long);
extern "C" int MS_ABI impl__BoundPropertyRequestEdit_COleControl__QEAAHJ_Z(COleControl*, long);
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(CWnd*, const CWnd*, int, int, int, int, UINT);
extern "C" int MS_ABI impl__SetCursor_CRectTracker__QEBAHPEAVCWnd__I_Z(const void*, void*, unsigned int);
extern "C" HMENU MS_ABI impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(HMENU, HMENU, LONG*, int, BOOL);
namespace {
// UI record allocated by BuildSharedMenu (0x1e5341); tracker constructor 0x275700.
struct CtlUIActiveInfo { LONG widths[6]; HMENU menu; HOLEMENU descriptor; };
static_assert(offsetof(CtlUIActiveInfo, menu) == 0x18 && sizeof(CtlUIActiveInfo) == 0x28);
struct CtlTrackerView { void* vptr; UINT style; RECT rect; SIZE minimum; int handles; };
static_assert(offsetof(CtlTrackerView, rect) == 0xc && offsetof(CtlTrackerView, handles) == 0x24);
template<class T> void CtlRelease(T*& slot) {
    if (slot) {
        reinterpret_cast<IUnknown*>(slot)->Release();
        slot = nullptr;
    }
}
}

// ==== END w1 helpers ====
// ==== BEGIN w2 helpers ====
// ==== END w2 helpers ====
// ==== BEGIN w3 helpers ====
extern "C" void MS_ABI impl__GetUserType_COleControl__IEAAXPEA_W_Z(COleControl* pThis, wchar_t* lpszUserType);
extern "C" int MS_ABI impl__AmbientUIDead_COleControl__QEAAHXZ(COleControl* pThis);
extern "C" int MS_ABI impl__GetAmbientProperty_COleControl__QEAAHJGPEAX_Z(
    COleControl* pThis, long dispid, unsigned short vtProp, void* pvProp);
extern "C" void MS_ABI impl__ReleaseDispatch_COleDispatchDriver__QEAAXXZ(COleDispatchDriver* pThis);
extern "C" unsigned long MS_ABI impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
    CCmdTarget* pThis, const void* iid, void** ppvObj);
namespace {
// Unexported u 0x1e77b4: CoTaskMemAlloc copy of a wide string (NULL in -> NULL).
wchar_t* W3_TaskStrDup(const wchar_t* psz)
{
    if (psz == nullptr) return nullptr;
    const size_t cb = (std::wcslen(psz) + 1) * sizeof(wchar_t);
    wchar_t* p = static_cast<wchar_t*>(::CoTaskMemAlloc(cb));
    if (p != nullptr) std::memcpy(p, psz, cb);
    return p;
}

// The aggregation-aware QI retail inlines in QuickActivate (mfc140u 0x1f37fe):
// m_pOuterUnknown ? m_pOuterUnknown->QueryInterface : InternalQueryInterface.
long W3_QueryControl(COleControl* pThis, const IID& iid, void** ppv)
{
    if (pThis->m_pOuterUnknown != nullptr)
        return pThis->m_pOuterUnknown->QueryInterface(iid, ppv);
    return static_cast<long>(
        impl__InternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(pThis, &iid, ppv));
}

// Retail keeps a CThreadLocal ambient cache (a 0x30-byte CNoTrackObject, factory
// u 0x1e2a90) that QuickActivate fills from QACONTAINER through u 0x1f36d4:
//     m_bValid = (pQaContainer != NULL);
//     if (valid) { m_dwAmbientFlags, m_colorFore, m_colorBack, m_pFont (AddRef'd),
//                  m_pUndoMgr, m_dwAppearance } = the QACONTAINER fields;
//     else { Release m_pFont; zero every field }.
// The fields are modeled here so the cached values exist per thread exactly
// as in retail.  NOTE: OpenMFC's COleControl::GetAmbientProperty does not
// consult this cache yet; ambient reads still go to the client site.
struct W3_AmbientCache {
    BOOL      m_bValid;
    DWORD     m_dwAmbientFlags;
    OLE_COLOR m_colorFore;
    OLE_COLOR m_colorBack;
    IFont*    m_pFont;
    void*     m_pReserved;      // QACONTAINER +0x40, copied without AddRef
    DWORD     m_dwAppearance;
};
thread_local W3_AmbientCache t_w3AmbientCache = {};

void W3_CacheQuickActivateAmbients(const QACONTAINER* pQa)
{
    W3_AmbientCache& c = t_w3AmbientCache;
    c.m_bValid = pQa != nullptr;
    if (pQa != nullptr) {
        c.m_dwAmbientFlags = pQa->dwAmbientFlags;
        c.m_colorFore = pQa->colorFore;
        c.m_colorBack = pQa->colorBack;
        c.m_pFont = pQa->pFont;
        c.m_pReserved = pQa->pUndoMgr;
        c.m_dwAppearance = pQa->dwAppearance;
        if (c.m_pFont != nullptr) c.m_pFont->AddRef();
        return;
    }
    if (c.m_pFont != nullptr) c.m_pFont->Release();
    c.m_dwAmbientFlags = 0; c.m_colorFore = 0; c.m_colorBack = 0;
    c.m_pFont = nullptr; c.m_pReserved = nullptr; c.m_dwAppearance = 0;
}
}  // namespace
// ==== END w3 helpers ====
// ==== BEGIN w4 helpers ====
extern "C" void* MS_ABI impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(
    COleControl* pThis, const GUID& iid);
extern "C" int MS_ABI impl__Attach_CDC__QEAAHPEAUHDC_____Z(CDC* pThis, HDC hDC);
extern "C" HDC MS_ABI impl__Detach_CDC__QEAAPEAUHDC____XZ(CDC* pThis);
extern "C" void MS_ABI impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(CMetaFileDC* pThis, HDC hDC);
extern "C" void MS_ABI impl__DrawContent_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(
    COleControl* pThis, CDC* pDC, CRect& rc);
extern "C" void MS_ABI impl__DrawMetafile_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(
    COleControl* pThis, CDC* pDC, CRect& rc);
namespace {
// Retail's view-advise record behind m_pAdviseInfo (+0x1b8): a zeroed 16-byte
// operator-new block, see XViewObject::SetAdvise (mfc140u 0x1f61f0).
struct W4_AdviseInfo {
    DWORD        m_dwAspects;   // +0x00
    DWORD        m_dwAdvf;      // +0x04
    IAdviseSink* m_pAdvSink;    // +0x08
};
static_assert(sizeof(W4_AdviseInfo) == 0x10, "retail advise record is 16 bytes");

// The lazy default-cache lookup every XOleCache body opens with (mfc140u
// 0x1dee10 ff.): if (!m_pDefIOleCache) m_pDefIOleCache = QueryDefHandler(IID_IOleCache).
void* W4_DefOleCache(COleControl* pThis)
{
    if (pThis->m_pDefIOleCache == nullptr)
        pThis->m_pDefIOleCache =
            impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(pThis, IID_IOleCache);
    return pThis->m_pDefIOleCache;
}

// _AfxOleCreateDC, unexported, mfc140u 0x260690:
//     if (!ptd) return CreateDC(L"DISPLAY", NULL, NULL, NULL);
//     DEVMODE* pdm = ptd->tdExtDevmodeOffset ? (BYTE*)ptd + off : NULL;
//     return CreateDC(driver, device, port, pdm);   // the three name offsets
HDC W4_OleCreateDC(DVTARGETDEVICE* ptd)
{
    if (ptd == nullptr) return ::CreateDCW(L"DISPLAY", nullptr, nullptr, nullptr);
    const BYTE* base = reinterpret_cast<const BYTE*>(ptd);
    const DEVMODEW* pdm = ptd->tdExtDevmodeOffset != 0
        ? reinterpret_cast<const DEVMODEW*>(base + ptd->tdExtDevmodeOffset) : nullptr;
    return ::CreateDCW(reinterpret_cast<const wchar_t*>(base + ptd->tdDriverNameOffset),
                       reinterpret_cast<const wchar_t*>(base + ptd->tdDeviceNameOffset),
                       reinterpret_cast<const wchar_t*>(base + ptd->tdPortNameOffset), pdm);
}
}  // namespace

namespace {
// Retail AFX_DISPMAP/ENTRY: afxwin.h; InitStockPropMask (0x1ece40)
// reads dispid +8 and the sentinel nPropOffset +0x30, stepping by 0x40.
struct CtlDispEntry {
    const wchar_t* name;
    long dispid;
    const char* params;
    WORD vt;
    void* get;
    void* set;
    size_t propOffset;
    int flags;
};
struct CtlDispMap {
    const CtlDispMap* (MS_ABI* base)();
    const CtlDispEntry* entries;
    UINT* count;
    DWORD* stockMask;
};
static_assert(sizeof(CtlDispEntry) == 0x40, "retail dispatch entry stride");
static_assert(offsetof(CtlDispEntry, dispid) == 8, "retail dispatch ID");
static_assert(offsetof(CtlDispEntry, propOffset) == 0x30, "retail dispatch sentinel");
static_assert(offsetof(CtlDispMap, stockMask) == 0x18, "retail stock property cache");
struct CtlPXView {
    void* vptr;
    BOOL loading;
    BOOL async;
    DWORD version;
};
static_assert(offsetof(CtlPXView, loading) == 8, "CPropExchange loading flag");
static_assert(sizeof(CtlPXView) == 0x18, "CPropExchange base size");
struct CtlMapLock {
    CtlMapLock() { impl__AfxLockGlobals__YAXH_Z(14); }
    ~CtlMapLock() { impl__AfxUnlockGlobals__YAXH_Z(14); }
};
// _AfxHimetricToPixel, mfc140u 0x26080c, uses the cached screen DPI.
SIZE CtlHimetricToPixel(LONG cx, LONG cy)
{
    // Retail reloads AUX_DATA+0x18/+0x1c for every conversion (0x26081b).
    const auto& data = openmfc::detail::GetAuxData();
    const int dpiX = data.cxPixelsPerInch;
    const int dpiY = data.cyPixelsPerInch;
    return { ::MulDiv(dpiX, cx, 2540), ::MulDiv(dpiY, cy, 2540) };
}
// _AfxPixelToHimetric, mfc140u RVA 0x2607b4, uses AUX_DATA screen DPI.
SIZE CtlPixelToHimetric(LONG cx, LONG cy)
{
    const auto& data = openmfc::detail::GetAuxData();
    return { ::MulDiv(2540, cx, data.cxPixelsPerInch),
             ::MulDiv(2540, cy, data.cyPixelsPerInch) };
}
// CParkingWnd::WindowProc, mfc140u 0x1f3b80, reflects control
// notifications and keeps the WORD-ID lookup needed by WM_MEASUREITEM.
// The map starts at +0xe8 (ctor 0x1df4b5); OpenMFC's map uses a side table.
class CtlParkingWnd : public CWnd {
public:
    CMapWordToPtr children;
    BYTE mapPadding[0x38 - sizeof(CMapWordToPtr)];
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override
    {
        HWND child = nullptr;
        switch (message) {
        case WM_DRAWITEM: child = reinterpret_cast<DRAWITEMSTRUCT*>(lParam)->hwndItem; break;
        case WM_DELETEITEM: child = reinterpret_cast<DELETEITEMSTRUCT*>(lParam)->hwndItem; break;
        case WM_COMPAREITEM: child = reinterpret_cast<COMPAREITEMSTRUCT*>(lParam)->hwndItem; break;
        case WM_NOTIFY: child = reinterpret_cast<NMHDR*>(lParam)->hwndFrom; break;
        case WM_MEASUREITEM: {
            void* value = nullptr;
            impl__Lookup_CMapWordToPtr__QEBAHGAEAPEAX_Z(&children, HIWORD(wParam), value);
            child = static_cast<HWND>(value);
            break;
        }
        case WM_PARENTNOTIFY: {
            const WORD id = HIWORD(wParam);
            if (LOWORD(wParam) == WM_CREATE) {
                *impl___ACMapWordToPtr__QEAAAEAPEAXG_Z(&children, id) = reinterpret_cast<void*>(lParam);
                child = reinterpret_cast<HWND>(lParam);
            } else if (LOWORD(wParam) == WM_DESTROY) {
                impl__RemoveKey_CMapWordToPtr__QEAAHG_Z(&children, id);
                child = reinterpret_cast<HWND>(lParam);
            } else {
                void* value = nullptr;
                impl__Lookup_CMapWordToPtr__QEBAHGAEAPEAX_Z(&children, id, value);
                child = static_cast<HWND>(value);
            }
            break;
        }
        case WM_VKEYTOITEM: case WM_CHARTOITEM: case WM_COMMAND:
        case WM_HSCROLL: case WM_VSCROLL:
        case WM_CTLCOLORMSGBOX: case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX:
        case WM_CTLCOLORBTN: case WM_CTLCOLORDLG: case WM_CTLCOLORSCROLLBAR:
        case WM_CTLCOLORSTATIC:
            child = reinterpret_cast<HWND>(lParam);
            break;
        }
        if (child) return ::SendMessageW(child, message + 0x2000, wParam, lParam);
        return impl__WindowProc_CWnd__MEAA_JI_K_J_Z(this, message, wParam, lParam);
    }
};
static_assert(offsetof(CtlParkingWnd, children) == 0xe8, "retail parking window map");
static_assert(sizeof(CtlParkingWnd) == 0x120, "retail parking window size");
// _AfxGetParkingWindow, mfc140u 0x1df440. Use the existing native thread
// state slot, not a second cache. Class registration is 0x29197e..0x2919ab.
HWND CtlParkingWindow()
{
    static_assert(offsetof(_AFX_THREAD_STATE, m_pWndPark) == 0x1d0, "retail parking window cache");
    _AFX_THREAD_STATE* thread = impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
    if (!thread->m_pWndPark) {
        void* savedState[2];
        impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(savedState, ParkingModuleState());
        struct RestoreState {
            void* p;
            ~RestoreState() { impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(p); }
        } restore{savedState};
        CtlParkingWnd* window = nullptr;
        try {
            window = new CtlParkingWnd;
            RegisterParkingWindowClass();
            openmfc::detail::Virtual<25>(impl__CreateEx_CWnd__UEAAHKPEB_W0KHHHHPEAUHWND____PEAUHMENU____PEAX_Z)(
                window, 0x84, L"AfxOleControl140u", nullptr, WS_CHILD | WS_VISIBLE,
                -1000, -1000, 1, 1, ::GetDesktopWindow(), nullptr, nullptr);
        } catch (CException* error) {
            // Retail unwind destroys the failed object, then 0x1df558 clears
            // the cached pointer so a later call can retry creation.
            delete window;
            window = nullptr;
            error->Delete();
        }
        thread->m_pWndPark = window;
    }
    return thread->m_pWndPark ? thread->m_pWndPark->m_hWnd : nullptr;
}
// Retail 0x1df93f..0x1df9e9: the last control releases the thread's
// parking window after detaching it and restoring its system window procedure.
void CtlReleaseParkingWindow()
{
    static_assert(offsetof(_AFX_THREAD_STATE, m_nCtrlRef) == 0x1d8, "retail control count");
    auto* thread = impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
    if (thread->m_nCtrlRef && --thread->m_nCtrlRef) return;
    if (!thread->m_pWndPark) return;
    void* savedState[2];
    impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(savedState, ParkingModuleState());
    struct RestoreState {
        void* p;
        ~RestoreState() { impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(p); }
    } restore{savedState};
    HWND window = impl__Detach_CWnd__QEAAPEAUHWND____XZ(thread->m_pWndPark);
    ::SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(::DefWindowProcW));
    ::DestroyWindow(window);
    delete static_cast<CtlParkingWnd*>(thread->m_pWndPark);
    thread->m_pWndPark = nullptr;
}
// Helpers at 0x1ecee8 / 0x1ecf44 toggle the corresponding style bit and
// force a nonclient recalculation when the exchanged value changes.
void CtlToggleFrameStyle(HWND window, int index, LONG bit)
{
    if (window) {
        ::SetWindowLongW(window, index, ::GetWindowLongW(window, index) ^ bit);
        ::SetWindowPos(window, nullptr, 0, 0, 0, 0, 0x37);
    }
}
}
// ==== END w4 helpers ====
// ==== BEGIN w5 helpers ====
// ==== END w5 helpers ====
// ==== BEGIN w6 helpers ====
extern "C" long MS_ABI impl__GetTypeInfoOfGuid_CCmdTarget__QEAAJKAEBU_GUID__PEAPEAUITypeInfo___Z(
    CCmdTarget*, unsigned long, const void*, void**);
extern "C" void MS_ABI impl__BoundPropertyChanged_COleControl__QEAAXJ_Z(COleControl* pThis, long dispid);
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__DestroyTracker_COleControl__IEAAXXZ(COleControl* pThis);
// ==== END w6 helpers ====

extern "C" void* MS_ABI impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(const void*);
extern "C" void* MS_ABI impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(const void*, void**);
extern "C" CWnd* MS_ABI impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl* control);
extern "C" long MS_ABI impl__Close_XOleObject_COleControl__UEAAJK_Z(void* pItf, unsigned long dwSaveOption);
extern "C" void MS_ABI impl__ReleaseCaches_COleControl__IEAAXXZ(COleControl* pThis);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" void MS_ABI impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(COleControl* pThis, const RECT* lpRect, int bErase);
extern "C" void MS_ABI impl__ReleaseFont_CFontHolder__QEAAXXZ(void* pHolder);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWindowlessDC__SAPEAUCRuntimeClass__XZ();

namespace {
// VT_MFCBYREF: marks a by-reference parameter in a VTS_ string.
constexpr BYTE CTL_BYREF = 0x40;

// Bits of the stock event mask, in the order of the DISPID_CLICK family.
enum : DWORD {
    kCtlEventClick     = 0x001,
    kCtlEventDblClick  = 0x002,
    kCtlEventKeyDown   = 0x004,
    kCtlEventKeyPress  = 0x008,
    kCtlEventKeyUp     = 0x010,
    kCtlEventMouseDown = 0x020,
    kCtlEventMouseMove = 0x040,
    kCtlEventMouseUp   = 0x080,
    kCtlButtonEvents = kCtlEventClick | kCtlEventDblClick | kCtlEventMouseDown | kCtlEventMouseUp,
};

DWORD CtlStockEvents(const COleControl* control)
{
    const EventMap* map = CtlVirt<const EventMap* (MS_ABI*)(const COleControl*)>(control, 0x4d0)(control);
    return map && map->lpStockEventMask ? *map->lpStockEventMask : 0;
}

DWORD CtlStockProperties(const COleControl* control)
{
    const CtlDispMap* map = CtlVirt<const CtlDispMap* (MS_ABI*)(const COleControl*)>(control, 0x70)(control);
    return map && map->stockMask ? *map->stockMask : 0;
}

void CtlDraw(COleControl* control, CDC* dc, const CRect& bounds, const CRect& invalid)
{
    CtlVirt<void (MS_ABI*)(COleControl*, CDC*, const CRect&, const CRect&)>(control, 0x2f0)(control, dc, bounds, invalid);
}

LRESULT CtlDefWindowProc(COleControl* control, UINT message, WPARAM wParam, LPARAM lParam)
{
    return CtlVirt<LRESULT (MS_ABI*)(COleControl*, UINT, WPARAM, LPARAM)>(control, 0x248)(
        control, message, wParam, lParam);
}

RECT& CtlRect(CRect& rect) { return reinterpret_cast<RECT&>(rect); }

IFont* CtlFont(COleControl* control) { return reinterpret_cast<IFont*>(control->m_font.m_pFont); }

// The font at its normal size, not locked.
HFONT CtlFontHandle(IFont* font)
{
    HFONT handle = nullptr;
    font->SetRatio(openmfc::detail::GetAuxData().cyPixelsPerInch, 2540);
    return SUCCEEDED(font->get_hFont(&handle)) ? handle : nullptr;
}

// The control's tracker: a CRectTracker followed by the clip rectangle that
// was in force when the control became UI active.
struct CtlControlTracker {
    CtlTrackerView view;
    BYTE rest[0x50 - sizeof(CtlTrackerView)];
    RECT clip;
};
static_assert(sizeof(CtlControlTracker) == 0x60, "tracker allocation");

void CtlDeleteTracker(COleControl* control)
{
    if (void* tracker = std::exchange(control->m_pRectTracker, nullptr)) {
        impl___1CRectTracker__UEAA_XZ(tracker);
        impl___3_YAXPEAX_Z(tracker);
    }
}

// The tracker works in client coordinates, so its rectangle starts at (0,0).
void CtlUpdateTrackerRect(COleControl* control)
{
    RECT& rect = static_cast<CtlControlTracker*>(control->m_pRectTracker)->view.rect;
    rect = {0, 0, control->m_rcPos.right - control->m_rcPos.left,
            control->m_rcPos.bottom - control->m_rcPos.top};
}

// The CWindowlessDC of afxctl.h: a CDC on a borrowed handle that remembers the
// viewport origin to put back.
class CtlWindowlessDC : public CDC {
public:
    CtlWindowlessDC(HDC hdc, POINT origin)
    {
        impl__Attach_CDC__QEAAHPEAUHDC_____Z(this, hdc);
        ::OffsetViewportOrgEx(hdc, origin.x, origin.y, &m_pointSaveOrg);
    }
    ~CtlWindowlessDC() override { if (m_hDC) Restore(); }
    CRuntimeClass* GetRuntimeClass() const override
    {
        return impl__GetThisClass_CWindowlessDC__SAPEAUCRuntimeClass__XZ();
    }
    HDC Restore()
    {
        HDC hdc = impl__Detach_CDC__QEAAPEAUHDC____XZ(this);
        if (hdc) ::SetViewportOrgEx(hdc, m_pointSaveOrg.x, m_pointSaveOrg.y, nullptr);
        return hdc;
    }
private:
    POINT m_pointSaveOrg;
};
static_assert(sizeof(CtlWindowlessDC) == 40, "CWindowlessDC size");

// Picks the richest in-place site that both the control and its container want.
bool CtlQueryInPlaceSite(COleControl* control)
{
    IOleClientSite* client = control->m_pClientSite;
    const DWORD flags = CtlVirt<DWORD (MS_ABI*)(COleControl*)>(control, 0x478)(control);
    control->m_bInPlaceSiteEx = control->m_bInPlaceSiteWndless = 0;
    void** site = &control->m_pInPlaceSite;
    if ((flags & 0x10 /* windowlessActivate */) &&
        SUCCEEDED(client->QueryInterface(IID_IOleInPlaceSiteWindowless, site)) && *site) {
        control->m_bInPlaceSiteEx = control->m_bInPlaceSiteWndless = 1;
        return true;
    }
    if ((flags & 0x08 /* noFlickerActivate */) &&
        SUCCEEDED(client->QueryInterface(IID_IOleInPlaceSiteEx, site)) && *site) {
        control->m_bInPlaceSiteEx = 1;
        return true;
    }
    if (SUCCEEDED(client->QueryInterface(IID_IOleInPlaceSite, site)) && *site) return true;
    *site = nullptr;
    return false;
}

// UI activation proper: menus, active object, border and toolbars.
void CtlActivateUI(COleControl* control, IOleInPlaceSite* site, IOleInPlaceSiteEx* siteEx, const RECT& clip)
{
    if (siteEx && siteEx->RequestUIActivate() != S_OK) siteEx->OnUIDeactivate(FALSE);
    if (FAILED(site->OnUIActivate())) return;
    control->m_bUIActive = 1;
    CtlVirt<BOOL (MS_ABI*)(COleControl*)>(control, 0x520)(control);   // BuildSharedMenu

    auto* active = reinterpret_cast<IOleInPlaceActiveObject*>(&control->m_xOleInPlaceActiveObject);
    if (control->m_pInPlaceFrame)
        static_cast<IOleInPlaceFrame*>(control->m_pInPlaceFrame)->SetActiveObject(active, nullptr);
    if (control->m_pInPlaceDoc)
        static_cast<IOleInPlaceUIWindow*>(control->m_pInPlaceDoc)->SetActiveObject(active, nullptr);

    if (!control->m_bInPlaceSiteWndless) {
        const BOOL handles = control->AmbientShowGrabHandles();
        const BOOL hatching = control->AmbientShowHatching();
        if (handles || hatching)
            impl__CreateTracker_COleControl__IEAAXHHPEBUtagRECT___Z(control, handles, hatching, &clip);
    }
    if (control->m_pInPlaceFrame)
        CtlVirt<void (MS_ABI*)(COleControl*)>(control, 0x510)(control);   // AddFrameLevelUI

    if (control->m_bInPlaceSiteWndless ||
        (::GetFocus() != control->m_hWnd && !::IsChild(control->m_hWnd, ::GetFocus())))
        impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(control);
}

// Converts the arguments of a fired event to DISPPARAMS order.
struct CtlEventArguments {
    std::vector<VARIANTARG> values;
    struct Flag { BOOL* target; VARIANT_BOOL value; };
    std::deque<Flag> flags;   // BOOL* parameters travel as VARIANT_BOOL*

    ~CtlEventArguments()
    {
        // Everything but the strings created by Read belongs to the caller.
        for (VARIANTARG& value : values)
            if (value.vt == VT_BSTR) ::SysFreeString(value.bstrVal);
    }
    void CopyBack()
    {
        for (Flag& flag : flags) *flag.target = flag.value != VARIANT_FALSE;
    }
    bool Read(const BYTE* types, va_list args)
    {
        for (; types && *types; ++types) {
            VARIANTARG value;
            ::VariantInit(&value);
            const VARTYPE type = *types & ~CTL_BYREF;
            value.vt = type;
            if (*types & CTL_BYREF) {
                value.vt = VT_BYREF | type;
                value.byref = va_arg(args, void*);
                if (type == VT_BOOL && value.byref) {
                    BOOL* target = static_cast<BOOL*>(value.byref);
                    flags.push_back({target, static_cast<VARIANT_BOOL>(*target ? VARIANT_TRUE : VARIANT_FALSE)});
                    value.pboolVal = &flags.back().value;
                }
            } else switch (type) {
            case VT_I1: case VT_UI1:  value.bVal = static_cast<BYTE>(va_arg(args, int)); break;
            case VT_I2: case VT_UI2:  value.iVal = static_cast<short>(va_arg(args, int)); break;
            case VT_I4: case VT_UI4: case VT_ERROR: value.lVal = va_arg(args, long); break;
            case VT_I8: case VT_UI8:  value.llVal = va_arg(args, long long); break;
            case VT_R4:               value.fltVal = static_cast<float>(va_arg(args, double)); break;
            case VT_R8: case VT_DATE: value.dblVal = va_arg(args, double); break;
            case VT_CY:               value.cyVal = *va_arg(args, CY*); break;
            case VT_BOOL:             value.boolVal = va_arg(args, int) ? VARIANT_TRUE : VARIANT_FALSE; break;
            case VT_DISPATCH:         value.pdispVal = va_arg(args, IDispatch*); break;
            case VT_UNKNOWN:          value.punkVal = va_arg(args, IUnknown*); break;
            case VT_VARIANT: {
                const VARIANT* source = va_arg(args, const VARIANT*);
                if (source) value = *source;
                if (value.vt == VT_BSTR)
                    value.bstrVal = ::SysAllocStringLen(value.bstrVal, ::SysStringLen(value.bstrVal));
                break;
            }
            case VT_BSTR:             value.bstrVal = ::SysAllocString(va_arg(args, const wchar_t*)); break;
            case 14: {   // VTS_BSTR of a client built without UNICODE
                const char* text = va_arg(args, const char*);
                value.vt = VT_BSTR;
                value.bstrVal = nullptr;
                if (const int size = text ? ::MultiByteToWideChar(CP_ACP, 0, text, -1, nullptr, 0) : 0) {
                    value.bstrVal = ::SysAllocStringLen(nullptr, size - 1);
                    if (value.bstrVal) ::MultiByteToWideChar(CP_ACP, 0, text, -1, value.bstrVal, size);
                }
                break;
            }
            default: return false;
            }
            values.push_back(value);
        }
        std::reverse(values.begin(), values.end());
        return true;
    }
};
}





// COleControl::AmbientScaleUnits() — retail (0x1ee9e0):
//     _AtlInstallStringThunk; *pRet = nil-string
//     GetAmbientProperty(DISPID_AMBIENT_SCALEUNITS, VT_BSTR, pRet)
//     return pRet
// RDX carries the hidden return slot for the by-value CString; the retail
// writes the result straight into it via the ambient lookup. The OpenMFC C++
// member AmbientScaleUnits() performs exactly that lookup.
// Symbol: ?AmbientScaleUnits@COleControl@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI
impl__AmbientScaleUnits_COleControl__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    COleControl* pThis, void* pRet)
{
    if (!pThis || !pRet) return nullptr;
    new (pRet) CString(pThis->AmbientScaleUnits());
    return pRet;
}
// COleControl::DoClick simulates a click of the left button through the
// OnClick override point.
// Symbol: ?DoClick@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__DoClick_COleControl__QEAAXXZ(COleControl* pThis)
{
    if (!pThis) return;
    CtlVirt<void (MS_ABI*)(COleControl*, unsigned short)>(pThis, 0x340)(pThis, 1);
}
// COleControl::FireError fires the stock Error event (Number, Description,
// SCode, Source, HelpFile, HelpContext, CancelDisplay). The container may
// rewrite the description, and unless it sets CancelDisplay the error is then
// shown through DisplayError.
// Symbol: ?FireError@COleControl@@QEAAXJPEB_WI@Z
extern "C" void MS_ABI impl__FireError_COleControl__QEAAXJPEB_WI_Z(
    COleControl* pThis, long scode, const wchar_t* lpszDescription, unsigned int nHelpID)
{
    if (!pThis) return;
    const CWinApp* app = AfxGetApp();
    const wchar_t* source = app && app->m_pszAppName ? app->m_pszAppName : L"";
    const wchar_t* helpFile = nHelpID != 0 && app && app->m_pszHelpFilePath ? app->m_pszHelpFilePath : L"";

    BSTR description = lpszDescription ? ::SysAllocString(lpszDescription) : nullptr;
    BOOL cancelDisplay = FALSE;
    BYTE params[] = { VT_I2, CTL_BYREF | VT_BSTR, VT_ERROR, VT_BSTR, VT_BSTR, VT_I4,
                      CTL_BYREF | VT_BOOL, 0 };
    pThis->FireEvent(DISPID_ERROREVENT, params, static_cast<int>(static_cast<short>(SCODE_CODE(scode))),
                     &description, scode, source, helpFile, static_cast<long>(nHelpID), &cancelDisplay);
    if (!cancelDisplay)
        CtlVirt<void (MS_ABI*)(COleControl*, long, const wchar_t*, const wchar_t*, const wchar_t*, unsigned int)>(
            pThis, 0x310)(pThis, scode, description ? description : L"", source, helpFile, nHelpID);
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
    if (!pThis) return;
    const DWORD mask = CtlStockEvents(pThis);
    if (!(mask & kCtlButtonEvents) && !pThis->m_bPendingUIActivation) return;
    if (pThis->m_iButtonState == 0) pThis->SetCapture();
    pThis->m_iButtonState |= nButton & 7;
    if (mask & kCtlEventMouseDown)
        pThis->FireMouseDown((short)nButton, GetShiftState(), PtX(pt), PtY(pt));
    pThis->m_iDblClkState &= ~(nButton & 7);
}
// Symbol: ?ButtonDblClk@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__ButtonDblClk_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int /*nShiftState*/,
    unsigned long long /*pt*/)
{
    if (!pThis) return;
    const DWORD mask = CtlStockEvents(pThis);
    if (!(mask & kCtlButtonEvents)) return;
    if (pThis->m_iButtonState == 0) pThis->SetCapture();
    pThis->m_iButtonState |= nButton & 7;
    if (mask & kCtlEventDblClick) {
        pThis->FireDblClick();
        pThis->m_iDblClkState |= nButton & 7;
    }
}
// Symbol: ?ButtonUp@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__ButtonUp_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int /*nShiftState*/,
    unsigned long long pt)
{
    if (!pThis || pThis->m_iButtonState == 0) return;
    pThis->m_iButtonState &= ~(nButton & 7);
    if (pThis->m_iButtonState == 0) pThis->ReleaseCapture();
    const DWORD mask = CtlStockEvents(pThis);
    if (mask & kCtlEventMouseUp)
        pThis->FireMouseUp((short)nButton, GetShiftState(), PtX(pt), PtY(pt));
    if ((mask & kCtlEventClick) && !(pThis->m_iDblClkState & nButton & 7)) {
        RECT client{};
        CtlVirt<void (MS_ABI*)(const COleControl*, RECT*)>(pThis, 0x2d8)(pThis, &client);
        if (::PtInRect(&client, POINT{PtX(pt), PtY(pt)}))
            CtlVirt<void (MS_ABI*)(COleControl*, unsigned short)>(pThis, 0x340)(pThis, nButton);
    }
    pThis->m_iDblClkState &= ~(nButton & 7);
}
// COleControl::GetClientOffset(long*, long*) const — retail (0x1e6060):
//     n = (m_sBorderStyle == 1) + (m_sAppearance == 1 ? 2 : 0);
//     if (!n) { *pDx = 0; *pDy = 0; }
//     else { *pDx = GetSystemMetrics(SM_CXBORDER) * n;
//            *pDy = GetSystemMetrics(SM_CYBORDER) * n; }
// Symbol: ?GetClientOffset@COleControl@@UEBAXPEAJ0@Z
extern "C" void MS_ABI impl__GetClientOffset_COleControl__UEBAXPEAJ0_Z(
    const COleControl* pThis, long* pDx, long* pDy)
{
    if (!pThis || !pDx || !pDy) return;
    const long n = (pThis->m_sBorderStyle == 1) + (pThis->m_sAppearance == 1 ? 2 : 0);
    if (n != 0) {
        *pDx = ::GetSystemMetrics(SM_CXBORDER) * n;
        *pDy = ::GetSystemMetrics(SM_CYBORDER) * n;
    } else {
        *pDx = 0;
        *pDy = 0;
    }
}
// COleControl::ClientToParent(LPCRECT, LPPOINT) const — retail (0x1e61c0):
//     GetClientOffset(&offX, &offY);               // virtual slot 0x4a8
//     pt->x += lpRect->left + offX;
//     pt->y += lpRect->top  + offY;
// Symbol: ?ClientToParent@COleControl@@UEBAXPEBUtagRECT@@PEAUtagPOINT@@@Z
extern "C" void MS_ABI impl__ClientToParent_COleControl__UEBAXPEBUtagRECT__PEAUtagPOINT___Z(
    const COleControl* pThis, const RECT* lpRect, POINT* lpPoint)
{
    if (!pThis || !lpRect || !lpPoint) return;
    long offX = 0, offY = 0;
    // Retail dispatches through the virtual GetClientOffset; the base-class
    // implementation (this file) is the OpenMFC one.
    openmfc::detail::Virtual<149>(impl__GetClientOffset_COleControl__UEBAXPEAJ0_Z)(pThis, &offX, &offY);
    lpPoint->x += lpRect->left + offX;
    lpPoint->y += lpRect->top + offY;
}
// COleControl::GetClientRect(LPRECT) const — retail (0x1e6c00):
//     if (m_bInPlaceActive && m_bInPlaceSiteWndless) {
//         GetClientOffset(&offX, &offY);           // virtual slot 0x4a8
//         *lpRect = m_rcPos;
//         OffsetRect(lpRect, -offX, -offY);
//         OffsetRect(lpRect, -lpRect->left, -lpRect->top);   // origin (0,0)
//     } else if (m_hWnd) GetClientRect(m_hWnd, lpRect);
//     else SetRectEmpty(lpRect);
// The two offsets cancel out of the origin normalization, leaving the control's
// own (0,0,width,height) client rect.
// Symbol: ?GetClientRect@COleControl@@UEBAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetClientRect_COleControl__UEBAXPEAUtagRECT___Z(
    const COleControl* pThis, RECT* lpRect)
{
    if (!pThis || !lpRect) return;
    if (pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless) {
        long offX = 0, offY = 0;
        openmfc::detail::Virtual<149>(impl__GetClientOffset_COleControl__UEBAXPEAJ0_Z)(pThis, &offX, &offY);
        RECT rc = { pThis->m_rcPos.left, pThis->m_rcPos.top,
                    pThis->m_rcPos.right, pThis->m_rcPos.bottom };
        ::OffsetRect(&rc, -offX, -offY);
        ::OffsetRect(&rc, -rc.left, -rc.top);
        *lpRect = rc;
    } else if (pThis->m_hWnd) {
        ::GetClientRect(pThis->m_hWnd, lpRect);
    } else {
        ::SetRectEmpty(lpRect);
    }
}
// Symbol: ?ClipCaretRect@COleControl@@QEAAHPEAUtagRECT@@@Z
extern "C" int MS_ABI impl__ClipCaretRect_COleControl__QEAAHPEAUtagRECT___Z(COleControl* pThis, RECT* lpRect)
{
    // Retail mfc140u RVA 0x1e6b20.
    if (!(pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless)) return FALSE;
    POINT offset{};
    CtlVirt<void (MS_ABI*)(COleControl*, const RECT*, POINT*)>(pThis, 0x4b8)(
        pThis, reinterpret_cast<const RECT*>(&pThis->m_rcPos), &offset);
    RECT rect = *lpRect;
    ::OffsetRect(&rect, offset.x, offset.y);
    void* site = pThis->m_pInPlaceSite;
    HRESULT result = ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, RECT*)>(site, 28)(site, &rect);
    ::OffsetRect(&rect, -offset.x, -offset.y);
    return result == S_OK;
}
// COleControl::GetCapture() — retail (0x1e6630):
//     if (m_bInPlaceActive && m_bInPlaceSiteWndless)
//         return m_pInPlaceSite->GetCapture() == S_OK ? this : NULL;
//     return CWnd::FromHandle(::GetCapture());
// (IOleInPlaceSiteWindowless::GetCapture takes no arguments and returns S_OK
// when the control holds the capture.)
// Symbol: ?GetCapture@COleControl@@QEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetCapture_COleControl__QEAAPEAVCWnd__XZ(COleControl* pThis)
{
    if (!pThis) return nullptr;
    if (pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless) {
        void* pSite = pThis->m_pInPlaceSite;
        if (!pSite) return nullptr;
        // IOleInPlaceSiteWindowless::GetCapture is slot 19 of the site vtable.
        void** vft = *static_cast<void***>(pSite);
        auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*)>(vft[19]);
        return fn(pSite) == S_OK ? pThis : nullptr;
    }
    return impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetCapture());
}
// COleControl::DefWindowProcW — retail (0x1e2130):
//     if (m_hWnd) goto CWnd::DefWindowProcW;       // shared implementation
//     return 0;
// Symbol: ?DefWindowProcW@COleControl@@MEAA_JI_K_J@Z
extern "C" LRESULT MS_ABI impl__DefWindowProcW_COleControl__MEAA_JI_K_J_Z(
    COleControl* pThis, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (!pThis || !pThis->m_hWnd) return 0;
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
    if (!pThis || !pMsg) return;
    const bool windowless = pThis->m_bInPlaceSiteWndless && pThis->m_pInPlaceSiteWndless;
    LPARAM lParam = pMsg->lParam;
    if (pMsg->message >= WM_MOUSEMOVE && pMsg->message <= WM_MBUTTONDBLCLK) {
        HWND window = pThis->m_hWnd;
        if (windowless) static_cast<IOleInPlaceSite*>(pThis->m_pInPlaceSiteWndless)->GetWindow(&window);
        POINT point = pMsg->pt;
        ::ScreenToClient(window, &point);
        lParam = PackLParam(point.x, point.y);
    }
    if (windowless) {
        LRESULT result = 0;
        CtlVirt<BOOL (MS_ABI*)(COleControl*, UINT, WPARAM, LPARAM, LRESULT*)>(pThis, 0x498)(
            pThis, pMsg->message, pMsg->wParam, lParam, &result);
    } else if (pThis->m_hWnd) {
        ::SendMessageW(pThis->m_hWnd, pMsg->message, pMsg->wParam, lParam);
    }
}

// COleControl::CreateWindowForSubclassedControl() — retail RVA 0x1e1cd0 (mfc140u):
//     if (!<virtual slot 0x468>()) return;
//     if (m_hWnd) return;                      // cmpq $0,0x40(this)
//     HWND hWndParent = <unexported helper, u 0x1df440>();
//     if (hWndParent == NULL) return;
//     SIZE szPixels;
//     <unexported helper, u 0x26080c>(&{m_cxExtent, m_cyExtent}, &szPixels);
//     RECT rc = { 0, 0, szPixels.cx, szPixels.cy };
//     <virtual slot 0x4c0>(hWndParent, &rc, NULL);
// Slot 0x468 is a no-argument BOOL virtual; InternalGetText (0x1ede80) and
// OnGetDlgCode (0x1e3b10) gate on the very same slot, which is what MFC
// documents as IsSubclassedControl().  (An older revision of this comment named
// it PreCreateWindow(); nothing in the three call sites supports that.)
// The real afxctl.h on this host settles it independently: COleControl declares
// IsSubclassedControl, ReparentControlWindow and GetControlFlags consecutively,
// and the retail slots 0x468 / 0x470 / 0x478 are consecutive too, with 0x478
// pinned to GetControlFlags by GetInterfaceHook (this file).  OnMove (this
// file) gates on 0x468 as well.
// The two helpers, both read out of the retail bodies rather than guessed:
//   u 0x1df440 -- returns an HWND, not a class name.  It caches a hidden
//     module-wide parent window in AfxGetThreadState()->+0x1d0: on first call it
//     allocates a 0x120-byte CWnd (ctor u 0x28a700), calls
//     AfxEndDeferRegisterClass(0x20) and CWnd::CreateEx(u 0x28b500) with
//     dwExStyle 0x84, class name L"AfxOleControl140u" (rdata 0x34b770), style
//     WS_CHILD|WS_VISIBLE (0x50000000) at (-1000,-1000) size 1x1 parented to
//     GetDesktopWindow(); it then returns that CWnd's m_hWnd.
//   u 0x26080c -- HIMETRIC to pixels: MulDiv(<screen dpi at rdata 0x3c32d8 /
//     0x3c32dc>, extent, 2540) for each axis.
// Slot 0x4c0 takes (HWND, const CRect&, LPCRECT), i.e. it is
// COleControl::CreateControlWindow -- the export with that signature is defined
// above in this file.
// Symbol: ?CreateWindowForSubclassedControl@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__CreateWindowForSubclassedControl_COleControl__IEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u 0x1e1cd0: subclass predicate precedes the HWND check.
    if (!CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis) || pThis->m_hWnd)
        return;
    HWND parent = CtlParkingWindow();
    if (!parent) return;
    SIZE pixels = CtlHimetricToPixel(pThis->m_cxExtent, pThis->m_cyExtent);
    CRect rect(0, 0, pixels.cx, pixels.cy);
    CtlVirt<BOOL (MS_ABI*)(COleControl*, HWND, const CRect&, const RECT*)>(pThis, 0x4c0)(
        pThis, parent, rect, nullptr);
}
// COleControl::DoSuperclassPaint has the subclassed Windows control paint
// itself into pDC at rcBounds, scaling when the bounds and the window differ
// in size. The request goes straight to the superclass window procedure, so
// it is safe to call from OnDraw.
// Symbol: ?DoSuperclassPaint@COleControl@@QEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__DoSuperclassPaint_COleControl__QEAAXPEAVCDC__AEBVCRect___Z(
    COleControl* pThis, CDC* pDC, const CRect& rcBounds)
{
    if (!pThis || !pDC) return;
    if (!pThis->m_hWnd) impl__CreateWindowForSubclassedControl_COleControl__IEAAXXZ(pThis);
    if (!pThis->m_hWnd) return;

    HDC hdc = pDC->GetSafeHdc();
    RECT window{};
    ::GetWindowRect(pThis->m_hWnd, &window);
    const SIZE from{window.right - window.left, window.bottom - window.top};
    const SIZE to{rcBounds.right - rcBounds.left, rcBounds.bottom - rcBounds.top};
    if (from.cx != to.cx || from.cy != to.cy) {
        ::SetMapMode(hdc, MM_ANISOTROPIC);
        ::SetWindowExtEx(hdc, from.cx, from.cy, nullptr);
        ::SetViewportExtEx(hdc, to.cx, to.cy, nullptr);
    }
    ::SetWindowOrgEx(hdc, 0, 0, nullptr);
    ::SetViewportOrgEx(hdc, rcBounds.left, rcBounds.top, nullptr);

    WNDPROC* slot = pThis->GetSuperWndProcAddr();
    WNDPROC superclass = pThis->m_pfnSuper ? pThis->m_pfnSuper : (slot ? *slot : nullptr);
    if (!superclass) superclass = ::DefWindowProcW;
    ::CallWindowProcW(superclass, pThis->m_hWnd, WM_PRINT, reinterpret_cast<WPARAM>(hdc),
                      PRF_CHILDREN | PRF_CLIENT);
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
    // Retail mfc140u RVA 0x1dff10.
    using CreateFn = BOOL (MS_ABI*)(COleControl*, DWORD, const wchar_t*, const wchar_t*, DWORD, int, int, int, int, HWND, HMENU, void*);
    if (!pThis->m_hWnd) {
        DWORD style = 0x56000000 | (pThis->m_sBorderStyle ? WS_BORDER : 0) | (pThis->m_bEnabled ? 0 : WS_DISABLED);
        DWORD exStyle = 4 | (pThis->m_sAppearance ? WS_EX_CLIENTEDGE : 0);
        if ((!CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis) || pThis->m_bMsgReflect) && pThis->m_bAutoClip) {
            impl__AfxEndDeferRegisterClass__YAHJ_Z(0x20);
            openmfc::detail::colecontrol::RegisterParkingWindowClass();
            CtlVirt<CreateFn>(pThis, 0xc8)(pThis, exStyle, L"AfxOleControl140u", pThis->m_strText.GetString(), style,
                pos.left, pos.top, pos.right-pos.left, pos.bottom-pos.top, parent, nullptr, nullptr);
        } else {
            if (!pThis->m_pReflect) {
                void* reflect = impl___2_YAPEAX_K_Z(0xf0);
                if (reflect) CtlConstructReflector(reflect);
                pThis->m_pReflect = reinterpret_cast<CWnd*>(reflect);
                CRect bounds = clip ? CRect(*clip) : pos;
                if (!impl__Create_CReflectorWnd__QEAAHAEBVCRect__PEAUHWND_____Z(reflect, bounds, parent)) pThis->m_pReflect = nullptr;
            } else if (pThis->m_pReflect->m_hWnd) {
                ::SetParent(pThis->m_pReflect->m_hWnd, parent);
                ::SetWindowPos(pThis->m_pReflect->m_hWnd, nullptr, 0, 0, 0, 0, 0x57);
            }
            CWnd* reflect = pThis->m_pReflect;
            if (reflect && reflect->m_hWnd) {
                CtlVirt<CreateFn>(pThis, 0xc8)(pThis, exStyle, nullptr, pThis->m_strText.GetString(), style,
                    pThis->m_ptOffset.x, pThis->m_ptOffset.y, pos.right-pos.left, pos.bottom-pos.top,
                    reflect->m_hWnd, nullptr, nullptr);
                if (!pThis->m_hWnd) {
                    CtlVirt<BOOL (MS_ABI*)(CWnd*)>(reflect, 0xd0)(reflect);
                    pThis->m_pReflect = nullptr;
                }
            }
        }
        CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x388)(pThis);
    } else {
        CWnd* window = pThis->m_pReflect ? pThis->m_pReflect : pThis;
        if (::GetParent(window->m_hWnd) != parent)
            CtlVirt<void (MS_ABI*)(COleControl*, HWND, HWND)>(pThis, 0x470)(pThis, window->m_hWnd, parent);
        ::SetWindowPos(window->m_hWnd, nullptr, 0, 0, 0, 0, 0x57);
        CtlVirt<void (MS_ABI*)(COleControl*, const RECT*, const RECT*)>(pThis, 0x330)(pThis, reinterpret_cast<const RECT*>(&pos), clip);
    }
    return pThis->m_hWnd != nullptr;
}
// COleControl::DrawContent(CDC*, CRect&) — retail (0x1e0420):
//     if (!m_bOptimizedDraw) nSaveDC = pDC->SaveDC();
//     ... SetBkMode(TRANSPARENT) ...; m_rcBounds = rc;
//     OnDraw(pDC, rc, rc);                         // virtual slot 0x2f0
//     if (!m_bOptimizedDraw && nSaveDC) pDC->RestoreDC(nSaveDC);
// Symbol: ?DrawContent@COleControl@@IEAAXPEAVCDC@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__DrawContent_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(
    COleControl* pThis, CDC* pDC, CRect& rc)
{
    if (!pThis || !pDC) return;
    pThis->m_rcBounds = rc;
    CtlDraw(pThis, pDC, rc, rc);
}
// COleControl::DrawMetafile(CDC*, CRect&) — retail (0x1e0550):
//     SaveDC, draw border, OnDrawMetafile (slot 0x2f8), RestoreDC.
// Symbol: ?DrawMetafile@COleControl@@IEAAXPEAVCDC@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__DrawMetafile_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(
    COleControl* pThis, CDC* pDC, CRect& rc)
{
    // Retail mfc140u 0x1e0550, with border helper at 0x1e03a0.
    int saved = 0;
    if (!pThis->m_bOptimizedDraw)
        saved = CtlVirt<int (MS_ABI*)(CDC*)>(pDC, 0x48)(pDC);
    pThis->m_rcBounds = rc;
    if (pThis->m_sBorderStyle == 1) {
        BOOL appearance = pThis->m_sAppearance == 1;
        ::DrawEdge(pDC->m_hDC, reinterpret_cast<RECT*>(&rc), appearance ? 12 : 3, appearance ? 0x600f : 0xa00f);
    }
    if (pThis->m_sAppearance == 1) ::DrawEdge(pDC->m_hDC, reinterpret_cast<RECT*>(&rc), 0xa, 0x200f);
    CtlVirt<void (MS_ABI*)(COleControl*, CDC*, const CRect&)>(pThis, 0x2f8)(pThis, pDC, rc);
    if (!pThis->m_bOptimizedDraw && saved)
        CtlVirt<BOOL (MS_ABI*)(CDC*, int)>(pDC, 0x50)(pDC, saved);
}
// Symbol: ?ExchangeExtent@COleControl@@QEAAHPEAVCPropExchange@@@Z
extern "C" int MS_ABI impl__ExchangeExtent_COleControl__QEAAHPEAVCPropExchange___Z(COleControl* pThis, CPropExchange* pPX)
{
    // Retail mfc140u RVA 0x1ef880.
    SIZE extent = {pThis->m_cxExtent, pThis->m_cyExtent};
    if (!impl__PX_Long__YAHPEAVCPropExchange__PEB_WAEAJ_Z(pPX, L"_ExtentX", &extent.cx) ||
        !impl__PX_Long__YAHPEAVCPropExchange__PEB_WAEAJ_Z(pPX, L"_ExtentY", &extent.cy)) return FALSE;
    if (reinterpret_cast<CtlPXView*>(pPX)->loading &&
        (extent.cx != pThis->m_cxExtent || extent.cy != pThis->m_cyExtent)) {
        void* object = &pThis->m_xOleObject;
        ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, DWORD, SIZE*)>(object, 17)(object, DVASPECT_CONTENT, &extent);
    }
    return TRUE;
}

// COleControl::ExchangeStockProps — retail mfc140u RVA 0x1ecfa0.
// _StockProps stores the mask; supported properties absent from that mask
// load their ambient/default values. Property order follows the retail body.
// Symbol: ?ExchangeStockProps@COleControl@@QEAAXPEAVCPropExchange@@@Z
extern "C" void MS_ABI impl__ExchangeStockProps_COleControl__QEAAXPEAVCPropExchange___Z(
    COleControl* pThis, CPropExchange* pPX)
{
    // Retail mfc140u 0x1ecfa0..0x1ed2f9. The stored mask can omit
    // properties supported by the current class; those load their defaults.
    const BOOL loading = reinterpret_cast<CtlPXView*>(pPX)->loading;
    const CtlDispMap* map = CtlVirt<const CtlDispMap* (MS_ABI*)(COleControl*)>(pThis, 0x70)(pThis);
    const DWORD supported = *map->stockMask;
    DWORD stored = supported;
    impl__PX_ULong__YAHPEAVCPropExchange__PEB_WAEAK_Z(pPX, L"_StockProps", &stored);
    if (supported & 0x12) {
        CString text;
        if (stored & 0x12) {
            if (!loading)
                text = *impl__InternalGetText_COleControl__QEAAAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(pThis);
            if (supported & 2)
                impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__1_Z(pPX, L"Caption", &text, L"");
            if (supported & 0x10)
                impl__PX_String__YAHPEAVCPropExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__1_Z(pPX, L"Text", &text, L"");
        }
        if (loading) {
            // Only SetText (0x1ed097..0x1ed0a5) is inside retail's catch.
            try {
                impl__SetText_COleControl__QEAAXPEB_W_Z(pThis, text.GetString());
            } catch (CException* error) {
                error->Delete();
            }
        }
    }
    if (supported & 8) {
        if (stored & 8)
            impl__PX_Color__YAHPEAVCPropExchange__PEB_WAEAKK_Z(pPX, L"ForeColor", &pThis->m_clrForeColor,
                impl__AmbientForeColor_COleControl__QEAAKXZ(pThis));
        else if (loading) pThis->m_clrForeColor = impl__AmbientForeColor_COleControl__QEAAKXZ(pThis);
    }
    if (supported & 1) {
        if (stored & 1)
            impl__PX_Color__YAHPEAVCPropExchange__PEB_WAEAKK_Z(pPX, L"BackColor", &pThis->m_clrBackColor,
                impl__AmbientBackColor_COleControl__QEAAKXZ(pThis));
        else if (loading) pThis->m_clrBackColor = impl__AmbientBackColor_COleControl__QEAAKXZ(pThis);
    }
    if (supported & 4) {
        IFontDisp* font = impl__AmbientFont_COleControl__QEAAPEAUIFontDisp__XZ(pThis);
        struct ReleaseFont { IFontDisp* p; ~ReleaseFont() { if (p) p->Release(); } } release{font};
        BOOL changed = FALSE;
        if (stored & 4)
            changed = impl__PX_Font__YAHPEAVCPropExchange__PEB_WAEAVCFontHolder__PEBUtagFONTDESC__PEAUIFontDisp___Z(
                pPX, L"Font", &pThis->m_font, nullptr, font);
        else if (loading) {
            impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&pThis->m_font, nullptr, font);
            changed = TRUE;
        }
        if (loading && changed)
            CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x388)(pThis);
    }
    if (supported & 0x20) {
        short old = pThis->m_sBorderStyle;
        if (stored & 0x20)
            impl__PX_Short__YAHPEAVCPropExchange__PEB_WAEAFF_Z(pPX, L"BorderStyle", &pThis->m_sBorderStyle, 0);
        else if (loading) pThis->m_sBorderStyle = 0;
        if (old != pThis->m_sBorderStyle) CtlToggleFrameStyle(pThis->m_hWnd, GWL_STYLE, WS_BORDER);
    }
    if (supported & 0x40) {
        BOOL old = pThis->m_bEnabled;
        if (stored & 0x40)
            impl__PX_Bool__YAHPEAVCPropExchange__PEB_WAEAHH_Z(pPX, L"Enabled", &pThis->m_bEnabled, TRUE);
        else if (loading) pThis->m_bEnabled = TRUE;
        if (old != pThis->m_bEnabled && pThis->m_hWnd) ::EnableWindow(pThis->m_hWnd, pThis->m_bEnabled);
    }
    if (supported & 0x80) {
        short old = pThis->m_sAppearance;
        if (stored & 0x80)
            impl__PX_Short__YAHPEAVCPropExchange__PEB_WAEAFF_Z(pPX, L"Appearance", &pThis->m_sAppearance, 0);
        else if (loading) pThis->m_sAppearance = impl__AmbientAppearance_COleControl__QEAAFXZ(pThis);
        if (old != pThis->m_sAppearance) CtlToggleFrameStyle(pThis->m_hWnd, GWL_EXSTYLE, WS_EX_CLIENTEDGE);
    }
}
// Symbol: ?BuildSharedMenu@COleControl@@MEAAHXZ
extern "C" int MS_ABI impl__BuildSharedMenu_COleControl__MEAAHXZ(COleControl* pThis)
{
    // Retail mfc140u RVA 0x1e52f0.
    if (pThis->m_pUIActiveInfo) return TRUE;
    HMENU source = pThis->m_bUIDead ? nullptr : CtlVirt<HMENU (MS_ABI*)(COleControl*)>(pThis, 0x3b8)(pThis);
    try {
        auto* info = static_cast<CtlUIActiveInfo*>(impl___2_YAPEAX_K_Z(sizeof(CtlUIActiveInfo)));
        if (info) {
            std::memset(info, 0, sizeof(*info));
            if (source) {
                info->menu = ::CreateMenu();
                if (!info->menu) { pThis->m_pUIActiveInfo = info; return FALSE; }
                void* frame = pThis->m_pInPlaceFrame;
                if (ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, HMENU, LONG*)>(frame, 9)(frame, info->menu, info->widths) != S_OK) {
                    ::DestroyMenu(info->menu);
                    info->menu = nullptr;
                } else {
                    impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(info->menu, source, info->widths, 1, FALSE);
                }
            }
            info->descriptor = ::OleCreateMenuDescriptor(info->menu, reinterpret_cast<OLEMENUGROUPWIDTHS*>(info->widths));
        }
        pThis->m_pUIActiveInfo = info;
    } catch (CException* error) { error->Delete(); }
    auto* info = static_cast<CtlUIActiveInfo*>(pThis->m_pUIActiveInfo);
    return info && info->descriptor;
}
// COleControl::DestroySharedMenu() — retail (0x1e5430) releases the shared
// menu held by the m_pUIActiveInfo holder and frees the 0x28-byte object.
// Symbol: ?DestroySharedMenu@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__DestroySharedMenu_COleControl__MEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u RVA 0x1e5430; holder destructor 0x1e4b98.
    auto* info = static_cast<CtlUIActiveInfo*>(pThis->m_pUIActiveInfo);
    if (!info) return;
    if (info->menu) {
        HMENU source = CtlVirt<HMENU (MS_ABI*)(COleControl*)>(pThis, 0x3b8)(pThis);
        if (source) {
            info = static_cast<CtlUIActiveInfo*>(pThis->m_pUIActiveInfo);
            impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(info->menu, source, nullptr);
            void* frame = pThis->m_pInPlaceFrame;
            info = static_cast<CtlUIActiveInfo*>(pThis->m_pUIActiveInfo);
            ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, HMENU)>(frame, 11)(frame, info->menu);
        }
    }
    info = static_cast<CtlUIActiveInfo*>(pThis->m_pUIActiveInfo);
    if (info) {
        if (info->menu) ::DestroyMenu(info->menu);
        if (info->descriptor) ::OleDestroyMenuDescriptor(info->descriptor);
        impl___3_YAXPEAX_Z(info);
    }
    pThis->m_pUIActiveInfo = nullptr;
}
// COleControl::ControlInfoChanged() — retail (0x1e1700):
//     if (m_pControlSite) m_pControlSite->OnControlInfoChanged();
// (OnControlInfoChanged is slot 3 of the IOleControlSite vtable.)
// Symbol: ?ControlInfoChanged@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__ControlInfoChanged_COleControl__QEAAXXZ(COleControl* pThis)
{
    if (!pThis) return;
    void* pSite = pThis->m_pControlSite;
    if (!pSite) return;
    void** vft = *static_cast<void***>(pSite);
    auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*)>(vft[3]);
    fn(pSite);
}

// COleControl::DisplayError(SCODE, LPCTSTR lpszDescription, LPCTSTR lpszSource,
// LPCTSTR lpszHelpFile, UINT nHelpID) — retail mfc140u 0x1e45b0:
//     if (lpszSource == NULL)
//         lpszSource = AfxGetModuleState()->+0x20;   // = AFX_MODULE_STATE::
//                                                    // m_lpszCurrentAppName;
//                                                    // +0x10/+0x18/+0x20 are
//                                                    // written by CWinApp::
//                                                    // SetCurrentHandles,
//                                                    // u 0x1ce190
//     ::MessageBox(this ? m_hWnd : NULL, lpszDescription, lpszSource, MB_OK);
// (tail jump to the MessageBoxW import; scode, lpszHelpFile and nHelpID are not
// touched by this body at all).
// Symbol: ?DisplayError@COleControl@@UEAAXJPEB_W00I@Z
extern "C" void MS_ABI impl__DisplayError_COleControl__UEAAXJPEB_W00I_Z(
    COleControl* pThis, long /*scode*/, const wchar_t* lpszDescription,
    const wchar_t* lpszSource, const wchar_t* /*lpszHelpFile*/,
    unsigned int /*nHelpID*/)
{
    if (lpszSource == nullptr) {
        // Retail reads AFX_MODULE_STATE::m_lpszCurrentAppName (+0x20).
        // CWinApp::SetCurrentHandles (mfc140u 0x1ce190) is what fills that
        // field, with `mov 0xa0(rbx),rax ; mov rax,0x20(rsi)` -- i.e. it is a
        // copy of CWinApp::m_pszAppName, which OpenMFC does keep. If there is
        // no app object the caption stays NULL and MessageBoxW substitutes its
        // own default title.
        CWinApp* pApp = static_cast<CWinApp*>(
            impl__AfxGetThread__YAPEAVCWinThread__XZ());
        if (pApp != nullptr) lpszSource = pApp->m_pszAppName;
    }
    ::MessageBoxW(pThis ? pThis->m_hWnd : nullptr, lpszDescription, lpszSource,
                  MB_OK);
}
// COleControl::CreateTracker(int, int) — retail (0x1f5510) zeroes the RECT
// pointer and tail-calls the 3-argument form (default rect = m_rcPos).
// Symbol: ?CreateTracker@COleControl@@IEAAXHH@Z
extern "C" void MS_ABI impl__CreateTracker_COleControl__IEAAXHH_Z(
    COleControl* pThis, int nSize, int bEnableResize)
{
    if (!pThis) return;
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
    if (!pThis) return;
    CtlDeleteTracker(pThis);
    const unsigned int style = (bHandles ? 0x10u : 0u) |   // resizeOutside
                               (bHatching ? 0x4u : 0u);    // hatchedBorder
    auto* tracker = static_cast<CtlControlTracker*>(impl___2_YAPEAX_K_Z(sizeof(CtlControlTracker)));
    impl___0CRectTracker__QEAA_PEBUtagRECT__I_Z(tracker, &CtlRect(pThis->m_rcPos), style);
    tracker->clip = lpRect ? *lpRect : RECT{};
    pThis->m_pRectTracker = tracker;
    CtlUpdateTrackerRect(pThis);
    const RECT* position = &CtlRect(pThis->m_rcPos);
    CtlVirt<BOOL (MS_ABI*)(COleControl*, const RECT*, const RECT*)>(pThis, 0x330)(
        pThis, position, lpRect ? lpRect : position);
}
// Symbol: ?DestroyTracker@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__DestroyTracker_COleControl__IEAAXXZ(COleControl* pThis)
{
    if (!pThis || !pThis->m_pRectTracker) return;
    const RECT clip = static_cast<CtlControlTracker*>(pThis->m_pRectTracker)->clip;
    CtlDeleteTracker(pThis);
    CtlVirt<BOOL (MS_ABI*)(COleControl*, const RECT*, const RECT*)>(pThis, 0x330)(
        pThis, &CtlRect(pThis->m_rcPos), &clip);
}

// COleControl::GetConnectionMap() const — retail mfc140u 0x1deff0 is
//     lea rax,[rip+0x144301] ; ret        -> &<static map at rva 0x3232f8>
// (COleControl::GetThisConnectionMap shares that exact body.)  The map is NOT
// entry-less, contrary to what this comment used to claim: its first field is a
// pfnGetBaseMap at 0x1de8e0, its second points at an entry table at rva
// 0x34b5d0 whose single live entry is { piid = 0x2d9d28, nOffset = 0x330 } —
// the property-notify connection point sub-object — followed by the
// { NULL, -1 } terminator.
// Symbol: ?GetConnectionMap@COleControl@@MEBAPEBUAFX_CONNECTIONMAP@@XZ
extern "C" const void* MS_ABI impl__GetConnectionMap_COleControl__MEBAPEBUAFX_CONNECTIONMAP__XZ(
    const COleControl* /*pThis*/)
{
    // The map itself is now reproduced byte-for-byte from retail .rdata (see
    // g_connectionMap_COleControl at the top of this file): base map getter =
    // CCmdTarget::GetThisConnectionMap, one live entry
    // { &IID_IPropertyNotifySink, offsetof(COleControl, m_xPropConnPt) = 0x330 },
    // then the { NULL, (size_t)-1 } terminator.
    //
    // Remaining deviation: the constructor initializes the CConnectionPoint
    // base state and inner interface table at this offset, but does not install
    // the COleControl-specific outer vtable. Callers must not treat this partial
    // sub-object as a usable connection point. Handing back the correct *map*
    // still lets derived connection maps chain through the retail entry.
    return &g_connectionMap_COleControl;
}
// COleControl::GetConnectionHook(const IID&) — retail mfc140u RVA 0x1df000:
//     if (!m_piidEvents) return NULL;
//     return memcmp(piid, m_piidEvents, 16) == 0 ? this+0x328 : NULL;
// Symbol: ?GetConnectionHook@COleControl@@MEAAPEAUIConnectionPoint@@AEBU_GUID@@@Z
extern "C" IConnectionPoint* MS_ABI
impl__GetConnectionHook_COleControl__MEAAPEAUIConnectionPoint__AEBU_GUID___Z(
    COleControl* pThis, const GUID& iid)
{
    if (!pThis || !pThis->m_piidEvents) return nullptr;
    if (::IsEqualGUID(iid, *pThis->m_piidEvents)) {
        // Retail returns the inner IConnectionPoint view at this+0x328.
        // Both its interface and native outer tables are installed by the ctor.
        const void* pOuterVftable = nullptr;
        std::memcpy(&pOuterVftable, pThis->m_xEventConnPt.m_ccmdTargetPrefix,
                    sizeof(pOuterVftable));
        if (pOuterVftable == nullptr ||
            pThis->m_xEventConnPt.m_xConnPtVftable == nullptr) return nullptr;
        return reinterpret_cast<IConnectionPoint*>(
            &pThis->m_xEventConnPt.m_xConnPtVftable);
    }
    return nullptr;
}
// COleControl::KeyDown and KeyUp fire the stock event when the control's event
// map has it. The container may change or clear the character; whatever is left
// is reported to OnKeyDownEvent / OnKeyUpEvent.
// Symbol: ?KeyDown@COleControl@@IEAAXPEAG@Z
extern "C" void MS_ABI impl__KeyDown_COleControl__IEAAXPEAG_Z(
    COleControl* pThis, unsigned short* pnChar)
{
    if (!pThis || !pnChar || !(CtlStockEvents(pThis) & kCtlEventKeyDown)) return;
    const short shift = GetShiftState();
    pThis->FireKeyDown(pnChar, shift);
    if (*pnChar != 0)
        CtlVirt<void (MS_ABI*)(COleControl*, unsigned short, unsigned short)>(pThis, 0x348)(
            pThis, *pnChar, static_cast<unsigned short>(shift));
}
// Symbol: ?KeyUp@COleControl@@IEAAXPEAG@Z
extern "C" void MS_ABI impl__KeyUp_COleControl__IEAAXPEAG_Z(
    COleControl* pThis, unsigned short* pnChar)
{
    if (!pThis || !pnChar || !(CtlStockEvents(pThis) & kCtlEventKeyUp)) return;
    const short shift = GetShiftState();
    pThis->FireKeyUp(pnChar, shift);
    if (*pnChar != 0)
        CtlVirt<void (MS_ABI*)(COleControl*, unsigned short, unsigned short)>(pThis, 0x350)(
            pThis, *pnChar, static_cast<unsigned short>(shift));
}
// COleControl::OnChar fires KeyPress, reports the resulting character to
// OnKeyPressEvent and passes it on to the default window procedure. A
// character the container cleared goes no further.
// Symbol: ?OnChar@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnChar_COleControl__IEAAXIII_Z(
    COleControl* pThis, unsigned int nChar, unsigned int nRepCnt,
    unsigned int nFlags)
{
    if (!pThis) return;
    const HWND window = pThis->m_hWnd;
    unsigned short ch = static_cast<unsigned short>(nChar);
    if (CtlStockEvents(pThis) & kCtlEventKeyPress) {
        pThis->FireKeyPress(&ch);
        if (ch != 0)
            CtlVirt<void (MS_ABI*)(COleControl*, unsigned short)>(pThis, 0x358)(pThis, ch);
        if (pThis->m_hWnd != window) return;
    }
    if (ch != 0)
        CtlDefWindowProc(pThis, WM_CHAR, ch, PackLParam(static_cast<long>(nRepCnt), static_cast<long>(nFlags)));
}
// COleControl::OnClick fires the Click event if the control has it.
// Symbol: ?OnClick@COleControl@@UEAAXG@Z
extern "C" void MS_ABI impl__OnClick_COleControl__UEAAXG_Z(
    COleControl* pThis, unsigned short /*nButton*/)
{
    if (pThis && (CtlStockEvents(pThis) & kCtlEventClick)) pThis->FireClick();
}
// Shared WM_xBUTTONDOWN handling: the left button takes the focus, the stock
// events are fired, and the message continues to the default handler unless an
// event handler destroyed or replaced the window.
// Symbol: ?OnButtonDown@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int nShiftState,
    unsigned long long pt)
{
    if (!pThis) return;
    const HWND window = pThis->m_hWnd;
    if (nButton == 1 /* left */)
        impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(pThis);
    impl__ButtonDown_COleControl__IEAAXGIVCPoint___Z(pThis, nButton, nShiftState, pt);
    if (pThis->m_hWnd == window) (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnButtonDblClk@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__OnButtonDblClk_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int nShiftState,
    unsigned long long pt)
{
    if (!pThis) return;
    const HWND window = pThis->m_hWnd;
    impl__ButtonDblClk_COleControl__IEAAXGIVCPoint___Z(pThis, nButton, nShiftState, pt);
    if (pThis->m_hWnd == window) (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Shared WM_xBUTTONUP handling. The default handler runs first; the release
// that ends a click on an inactive control then completes its UI activation,
// provided the focus is still inside the control.
// Symbol: ?OnButtonUp@COleControl@@IEAAXGIVCPoint@@@Z
extern "C" void MS_ABI impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(
    COleControl* pThis, unsigned short nButton, unsigned int nShiftState,
    unsigned long long pt)
{
    if (!pThis) return;
    const HWND window = pThis->m_hWnd;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
    if (pThis->m_hWnd != window) return;
    impl__ButtonUp_COleControl__IEAAXGIVCPoint___Z(pThis, nButton, nShiftState, pt);
    if (pThis->m_hWnd != window) return;
    if (pThis->m_bInPlaceActive && !pThis->m_bUIActive && pThis->m_bPendingUIActivation) {
        pThis->m_bPendingUIActivation = 0;
        const HWND focus = ::GetFocus();
        if (window && (focus == window || ::IsChild(window, focus)))
            CtlVirt<HRESULT (MS_ABI*)(COleControl*, BOOL, MSG*)>(pThis, 0x508)(pThis, TRUE, nullptr);
    }
}
// Symbol: ?OnCancelMode@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_COleControl__IEAAXXZ(COleControl* pThis)
{
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
    if (pThis->m_iButtonState != 0 || pThis->m_iDblClkState != 0) {
        pThis->ReleaseCapture();
        pThis->m_iButtonState = 0;
        pThis->m_iDblClkState = 0;
    }
}
// COleControl::OnAppearanceChanged() — retail (0x1edd40) is
// `xor edx,edx; lea r8d,0x1(rdx); jmp <InvalidateControl>`, i.e. exactly
// InvalidateControl(NULL, TRUE).
// Symbol: ?OnAppearanceChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnAppearanceChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (!pThis) return;
    pThis->InvalidateControl(nullptr, TRUE);
}
// COleControl::OnBackColorChanged() — retail alias of InvalidateControl
// (see file header).
// Symbol: ?OnBackColorChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnBackColorChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (!pThis) return;
    pThis->InvalidateControl(nullptr, TRUE);
}
// COleControl::OnBorderStyleChanged() — retail alias of InvalidateControl.
// Symbol: ?OnBorderStyleChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnBorderStyleChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (!pThis) return;
    pThis->InvalidateControl(nullptr, TRUE);
}
// COleControl::OnEnabledChanged() — retail alias of InvalidateControl.
// Symbol: ?OnEnabledChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnEnabledChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (!pThis) return;
    pThis->InvalidateControl(nullptr, TRUE);
}
// COleControl::OnForeColorChanged() — retail alias of InvalidateControl.
// Symbol: ?OnForeColorChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnForeColorChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (!pThis) return;
    pThis->InvalidateControl(nullptr, TRUE);
}
// COleControl::OnFontChanged. A subclassed control whose dispatch map has the
// stock Font property is given the new font with WM_SETFONT. The control locks
// the HFONT it hands out (m_hFontPrev) until it is replaced.
// Symbol: ?OnFontChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnFontChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (!pThis) return;
    if (pThis->m_hWnd && (CtlStockProperties(pThis) & 4 /* Font */) &&
        CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis)) {
        IFont* font = CtlFont(pThis);
        HFONT handle = font ? CtlFontHandle(font) : nullptr;
        if (handle) font->AddRefHfont(handle);
        ::SendMessageW(pThis->m_hWnd, WM_SETFONT, reinterpret_cast<WPARAM>(handle), 0);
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
    if (!pThis) return FALSE;
    if (lpRect) ::CopyRect(pThis->m_rcPos, lpRect);
    return SUCCEEDED((CtlVirt<HRESULT (MS_ABI*)(COleControl*, BOOL, MSG*)>(pThis, 0x508)(pThis, TRUE, lpmsg)));
}
// COleControl::OnDrawMetafile(CDC*, const CRect&) — retail (0x1e0600) simply
// forwards to OnDraw(pDC, rcBounds, rcBounds) through the vtable.
// Symbol: ?OnDrawMetafile@COleControl@@UEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawMetafile_COleControl__UEAAXPEAVCDC__AEBVCRect___Z(
    COleControl* pThis, CDC* pDC, const CRect& rcBounds)
{
    if (!pThis || !pDC) return;
    CtlDraw(pThis, pDC, rcBounds, rcBounds);
}
// Symbol: ?OnEraseBkgnd@COleControl@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_COleControl__IEAAHPEAVCDC___Z(COleControl* pThis, CDC*)
{
    // Retail mfc140u RVA 0x1e1610.
    if (CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis))
        return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    return TRUE;
}
// Symbol: ?OnCreate@COleControl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_COleControl__IEAAHPEAUtagCREATESTRUCTW___Z(COleControl* pThis, CREATESTRUCTW*)
{
    // Retail mfc140u RVA 0x1e2140.
    if (CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis))
        return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    return 0;
}
// COleControl::OnDestroy takes the stock font back from a subclassed control
// and unlocks it, then lets CWnd finish.
// Symbol: ?OnDestroy@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_COleControl__IEAAXXZ(COleControl* pThis)
{
    if (!pThis) return;
    if (pThis->m_hFontPrev) {
        if (pThis->m_hWnd) ::SendMessageW(pThis->m_hWnd, WM_SETFONT, 0, 0);
        if (IFont* font = CtlFont(pThis)) font->ReleaseHfont(pThis->m_hFontPrev);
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
    if (!pThis || pThis->m_bFinalReleaseCalled) return;
    pThis->m_bFinalReleaseCalled = 1;
    if (pThis->m_hWnd) pThis->DestroyWindow();
    impl__ReleaseCaches_COleControl__IEAAXXZ(pThis);
    delete pThis;
}
// COleControl::OnFrameClose, called while the open (not in-place) frame window
// closes. The control's window is hidden and taken out of the dying frame so
// that it can be shown again later; the object is then closed, which saves it
// if it is dirty, and the container is told.
// Symbol: ?OnFrameClose@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__OnFrameClose_COleControl__MEAAXXZ(COleControl* pThis)
{
    if (!pThis) return;
    CWnd* window = pThis->m_pReflect ? pThis->m_pReflect : static_cast<CWnd*>(pThis);
    if (window->m_hWnd) {
        ::SetWindowPos(window->m_hWnd, nullptr, 0, 0, 0, 0,
                       SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_HIDEWINDOW);
        ::SetParent(window->m_hWnd, nullptr);
    }
    pThis->m_bOpen = 0;
    pThis->m_pWndOpenFrame = nullptr;
    impl__Close_XOleObject_COleControl__UEAAJK_Z(&pThis->m_xOleObject, OLECLOSE_SAVEIFDIRTY);
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, 6);   // hidden
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, 1);   // closed
}
// COleControl::OnEnterIdle(UINT, CWnd*) — retail (0x1e2640):
//     if (nIdle != MSGF_DIALOGBOX) return;
//     if (m_nIDTracking == m_nIDLastMessage) return;
//     SendMessageW(m_hWnd, WM_ENTERIDLE, m_nIDTracking, 0);
// Symbol: ?OnEnterIdle@COleControl@@IEAAXIPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnEnterIdle_COleControl__IEAAXIPEAVCWnd___Z(
    COleControl* pThis, unsigned int nIdle, CWnd* /*pWnd*/)
{
    if (!pThis) return;
    if (nIdle != MSGF_DIALOGBOX) return;
    if (pThis->m_nIDTracking == pThis->m_nIDLastMessage) return;
    if (pThis->m_hWnd) {
        ::SendMessageW(pThis->m_hWnd, WM_ENTERIDLE,
                       static_cast<WPARAM>(pThis->m_nIDTracking), 0);
    }
}
// COleControl::OnActivateInPlace — the in-place activation handshake of the OLE
// documentation, with the extended and windowless sites used when
// GetControlFlags asks for them (noFlickerActivate / windowlessActivate) and
// the container supports them.
// Symbol: ?OnActivateInPlace@COleControl@@MEAAJHPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__OnActivateInPlace_COleControl__MEAAJHPEAUtagMSG___Z(
    COleControl* pThis, int bUIActivate, MSG* pMsg)
{
    if (!pThis) return E_UNEXPECTED;
    if (pThis->m_bOpen) {
        // Already open in its own frame: just bring that to the front.
        if (pThis->m_pWndOpenFrame) ::SetActiveWindow(pThis->m_pWndOpenFrame->m_hWnd);
        impl__SendAdvise_COleControl__IEAAXI_Z(pThis, 5);
        return S_OK;
    }
    if (!pThis->m_pClientSite) return E_UNEXPECTED;

    if (pThis->m_bInPlaceActive && (!bUIActivate || pThis->m_bUIActive)) {
        // Nothing to activate; make sure the control is where it should be.
        HWND parent = nullptr;
        if (!pThis->m_bInPlaceSiteWndless) {
            static_cast<IOleInPlaceSite*>(pThis->m_pInPlaceSite)->GetWindow(&parent);
            CWnd* window = pThis->m_pReflect ? pThis->m_pReflect : static_cast<CWnd*>(pThis);
            if (parent && window->m_hWnd && ::GetParent(window->m_hWnd) != parent)
                CtlVirt<void (MS_ABI*)(COleControl*, HWND, HWND)>(pThis, 0x470)(pThis, window->m_hWnd, parent);
        }
        CtlVirt<BOOL (MS_ABI*)(COleControl*, const RECT*, const RECT*)>(pThis, 0x330)(
            pThis, &CtlRect(pThis->m_rcPos), nullptr);
        return S_OK;
    }

    if (!pThis->m_pInPlaceSite && !CtlQueryInPlaceSite(pThis)) return E_FAIL;
    if (pThis->m_bInPlaceSiteWndless &&
        static_cast<IOleInPlaceSiteWindowless*>(pThis->m_pInPlaceSite)->CanWindowlessActivate() != S_OK)
        pThis->m_bInPlaceSiteWndless = 0;

    auto* site = static_cast<IOleInPlaceSite*>(pThis->m_pInPlaceSite);
    auto* siteEx = pThis->m_bInPlaceSiteEx ? static_cast<IOleInPlaceSiteEx*>(site) : nullptr;
    if (site->CanInPlaceActivate() != S_OK)
        return CtlVirt<HRESULT (MS_ABI*)(COleControl*, BOOL, MSG*)>(pThis, 0x4e0)(pThis, FALSE, pMsg);

    if (!pThis->m_bInPlaceActive) {
        if (siteEx) {
            BOOL noRedraw = FALSE;
            siteEx->OnInPlaceActivateEx(&noRedraw, pThis->m_bInPlaceSiteWndless ? ACTIVATE_WINDOWLESS : 0);
            pThis->m_bNoRedraw = noRedraw != FALSE;
        } else {
            site->OnInPlaceActivate();
        }
        pThis->m_bInPlaceActive = 1;
    }

    HWND parent = nullptr;
    site->GetWindow(&parent);
    CtlRelease(pThis->m_pInPlaceFrame);
    CtlRelease(pThis->m_pInPlaceDoc);
    RECT clip{};
    pThis->m_frameInfo.cb = sizeof(pThis->m_frameInfo);
    site->GetWindowContext(reinterpret_cast<IOleInPlaceFrame**>(&pThis->m_pInPlaceFrame),
                           reinterpret_cast<IOleInPlaceUIWindow**>(&pThis->m_pInPlaceDoc),
                           &CtlRect(pThis->m_rcPos), &clip, &pThis->m_frameInfo);

    if (!pThis->m_bInPlaceSiteWndless) {
        RECT visible{};
        ::IntersectRect(&visible, &CtlRect(pThis->m_rcPos), &clip);
        const CRect position = pThis->m_rcPos;
        if (!CtlVirt<BOOL (MS_ABI*)(COleControl*, HWND, const CRect&, const RECT*)>(pThis, 0x4c0)(
                pThis, parent, position, &visible)) {
            pThis->m_bInPlaceActive = 0;
            CtlRelease(pThis->m_pInPlaceFrame);
            CtlRelease(pThis->m_pInPlaceDoc);
            return E_FAIL;
        }
    }

    if (bUIActivate) CtlActivateUI(pThis, site, siteEx, clip);
    if (pMsg) impl__ForwardActivationMsg_COleControl__IEAAXPEAUtagMSG___Z(pThis, pMsg);
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, 7);   // ShowObject
    return S_OK;
}
// COleControl::OnEventAdvise(int) — retail mfc140u RVA 0x27d0 is a bare `ret $0x0`;
// the base body returns without reading either argument.
// Symbol: ?OnEventAdvise@COleControl@@UEAAXH@Z
extern "C" void MS_ABI impl__OnEventAdvise_COleControl__UEAAXH_Z(
    COleControl* /*pThis*/, int /*fAdvise*/)
{
    // Documented stub: retail's base body is a bare return (mfc140u RVA 0x27d0).
}
// COleControl::OnFreezeEvents(int) — retail mfc140u RVA 0x27d0 is a bare `ret $0x0`.
// Symbol: ?OnFreezeEvents@COleControl@@UEAAXH@Z
extern "C" void MS_ABI impl__OnFreezeEvents_COleControl__UEAAXH_Z(
    COleControl* /*pThis*/, int /*bFreeze*/)
{
    // Documented stub: retail's base body is a bare return (mfc140u RVA 0x27d0).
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
    if (!pThis || !pProp) return;
    static_cast<CtlDataPathProperty*>(pProp)->control = pThis;
    // afxctl.h: virtual BOOL Open(LPCTSTR lpszPath, CFileException* pError).
    CtlVirt<BOOL (MS_ABI*)(void*, const wchar_t*, CFileException*)>(pProp, 28 * sizeof(void*))(
        pProp, lpszPath, nullptr);
}

namespace {
IPersistStorage* CtlDefPersistStorage(COleControl* control)
{
    // Retail 0x1f2de0 ff.: lazy default-handler interface, retained by control.
    if (!control->m_pDefIPersistStorage)
        control->m_pDefIPersistStorage = impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(control, IID_IPersistStorage);
    return static_cast<IPersistStorage*>(control->m_pDefIPersistStorage);
}
void CtlResetPersistence(COleControl* control)
{
    CtlVirt<void (MS_ABI*)(COleControl*)>(control, 0x2e8)(control);
    control->m_bInitialized = TRUE;
    control->m_bCountOnAmbients = TRUE;
    W3_CacheQuickActivateAmbients(nullptr);
}
void CtlFinishLoad(COleControl* control)
{
    control->m_bModified = FALSE;
    control->m_bInitialized = TRUE;
    control->m_bCountOnAmbients = TRUE;
    W3_CacheQuickActivateAmbients(nullptr);
}
HRESULT CtlExceptionResult(CException* error)
{
    // EH funclets 0x2c0b5b, 0x2c0c9b, 0x2c0cd2, 0x2c0f92:
    // persistence catches discard the exception's SCODE.
    if (error) error->Delete();
    return E_FAIL;
}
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
    {
        // Retail private helper 0x1ef698: Flush also rewinds loading buffers.
        ar->Flush();
        CFile* file = ar->GetFile();
        if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(file, &COleStreamFile::classCOleStreamFile))
            return static_cast<COleStreamFile*>(file)->m_lpStream;
        archive = ar;
        return reinterpret_cast<IStream*>(this);
    }
};
static_assert(sizeof(CtlArchiveStream) == 0x10, "retail CArchiveStream");
struct CtlBagExchange {
    // CPropbagPropExchange ctor 0x1e7b40: base +0x18, bag/error +0x18/+0x20, saveAll +0x28.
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
    // Retail mfc140u RVA 0x1e0b40.
    HRESULT status = S_OK;
    try {
        COleStreamFile file(stream);
        CArchive archive(&file, CArchive::load, 4096, nullptr);
        CtlVirt<void (MS_ABI*)(COleControl*, CArchive&)>(pThis, 0x10)(pThis, archive);
    } catch (CException* error) {
        // Retail catch RVA 0x2c0b2b resets state before marking initialization.
        CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x2e8)(pThis);
        pThis->m_bInitialized = TRUE;
        status = E_FAIL;
        if (error) error->Delete();
    }
    pThis->m_bModified = FALSE;
    pThis->m_bInitialized = TRUE;
    pThis->m_bCountOnAmbients = TRUE;
    W3_CacheQuickActivateAmbients(nullptr);
    return status;
}
// COleControl::LockInPlaceActive(int) — retail (0x1e1730):
//     if (!m_pControlSite) return FALSE;
//     return SUCCEEDED(m_pControlSite->LockInPlaceActive(bLock));
// IOleControlSite::LockInPlaceActive is slot 4 of the site vtable.
// Symbol: ?LockInPlaceActive@COleControl@@QEAAHH@Z
extern "C" int MS_ABI impl__LockInPlaceActive_COleControl__QEAAHH_Z(
    COleControl* pThis, int bLock)
{
    if (!pThis) return FALSE;
    void* pSite = pThis->m_pControlSite;
    if (!pSite) return FALSE;
    void** vft = *static_cast<void***>(pSite);
    auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*, BOOL)>(vft[4]);
    return SUCCEEDED(fn(pSite, bLock ? TRUE : FALSE)) ? TRUE : FALSE;
}
// COleControl::GetClientSite() — retail is a single load:
//     mov rax,[rcx+0x1d8] ; ret          (0x1d8 == 472 == m_pClientSite)
// Note it does NOT AddRef, matching the raw-pointer accessor contract.
// Symbol: ?GetClientSite@COleControl@@QEAAPEAUIOleClientSite@@XZ
extern "C" IOleClientSite* MS_ABI impl__GetClientSite_COleControl__QEAAPEAUIOleClientSite__XZ(
    COleControl* pThis)
{
    if (!pThis) return nullptr;
    return pThis->m_pClientSite;
}
// COleControl::IsModified() — retail:
//     mov eax,[rcx+0x160] ; shr eax,2 ; and eax,1 ; ret
// i.e. it returns the m_bModified bit directly, not a normalized TRUE/FALSE
// from any other state.
// Symbol: ?IsModified@COleControl@@QEAAHXZ
extern "C" int MS_ABI impl__IsModified_COleControl__QEAAHXZ(COleControl* pThis)
{
    if (!pThis) return FALSE;
    return static_cast<int>(pThis->m_bModified);
}
// COleControl::GetActivationPolicy() — retail mfc140u RVA 0x71e0 is literally
// `xor eax,eax ; ret`.
// The base control declares no activation policy; derived controls override to
// return POINTERINACTIVE_* flags.
// Symbol: ?GetActivationPolicy@COleControl@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__GetActivationPolicy_COleControl__UEAAKXZ(
    COleControl* /*pThis*/)
{
    // Documented stub: retail's base body only returns zero (mfc140u RVA 0x71e0).
    return 0;
}
// COleControl::GetRectInContainer(RECT*) — retail decodes to:
//     if (m_bInPlaceActive)              // test dword [rcx+0x160],0x400
//         CopyRect(lpRect, &m_rcPos);    // lea rdx,[rcx+0x120]
//     return m_bInPlaceActive;           // shr eax,0xa ; and eax,1
// The rect is left untouched when the control is not in-place active, and the
// return value is the same bit that gated the copy.
// Symbol: ?GetRectInContainer@COleControl@@QEAAHPEAUtagRECT@@@Z
extern "C" int MS_ABI impl__GetRectInContainer_COleControl__QEAAHPEAUtagRECT___Z(
    COleControl* pThis, RECT* lpRect)
{
    if (!pThis) return FALSE;
    const int bInPlaceActive = static_cast<int>(pThis->m_bInPlaceActive);
    if (bInPlaceActive && lpRect) {
        ::CopyRect(lpRect, reinterpret_cast<const RECT*>(&pThis->m_rcPos));
    }
    return bInPlaceActive;
}
// COleControl::GetAmbientDispatchDriver() — retail lazily binds the driver to
// the container's IDispatch the first time it is asked:
//     lea rbx,[rcx+0x100]                 ; &m_ambientDispDriver
//     cmp qword ptr [rbx],0 ; jne done    ; already attached?
//     mov rcx,[rcx+0x1d8]                 ; m_pClientSite
//     ... QueryInterface(IID_IDispatch) and attach ...
// It always returns the address of the embedded driver, attached or not.
// Symbol: ?GetAmbientDispatchDriver@COleControl@@IEAAPEAVCOleDispatchDriver@@XZ
extern "C" COleDispatchDriver* MS_ABI
impl__GetAmbientDispatchDriver_COleControl__IEAAPEAVCOleDispatchDriver__XZ(COleControl* pThis)
{
    if (!pThis) return nullptr;
    COleDispatchDriver* pDriver = &pThis->m_ambientDispDriver;
    // m_lpDispatch is private; GetIDispatch(FALSE) reads the same slot without
    // taking a reference.
    if (pDriver->GetIDispatch(FALSE) == nullptr && pThis->m_pClientSite != nullptr) {
        IDispatch* pDisp = nullptr;
        if (SUCCEEDED(pThis->m_pClientSite->QueryInterface(IID_IDispatch,
                                                           reinterpret_cast<void**>(&pDisp)))
            && pDisp != nullptr) {
            // AttachDispatch takes ownership of the reference QueryInterface
            // handed back, matching retail (no extra AddRef at this site).
            pDriver->AttachDispatch(pDisp, TRUE);
        }
    }
    return pDriver;
}
// COleControl::EnableSimpleFrame() — retail is a single bit set:
//     bts DWORD PTR [rcx+0x160],0x10 ; ret
// It only raises the flag; it does not create the frame or notify the
// container. There is no matching disable entry point in retail either.
// Symbol: ?EnableSimpleFrame@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__EnableSimpleFrame_COleControl__QEAAXXZ(COleControl* pThis)
{
    if (!pThis) return;
    pThis->m_bSimpleFrame = 1;   // bit 16 of the 0x160 word
}
// COleControl::IsInvokeAllowed(DISPID) — retail:
//     mov eax,[rcx+0x160] ; shr eax,0x12 ; and eax,1 ; ret
// Bit 18 is returned directly and the DISPID argument is ignored entirely --
// the base class makes no per-member decision, it reports whether the control
// is in a state that permits automation at all. Derived classes override.
// Symbol: ?IsInvokeAllowed@COleControl@@MEAAHJ@Z
extern "C" int MS_ABI impl__IsInvokeAllowed_COleControl__MEAAHJ_Z(
    COleControl* pThis, long /*dispid*/)
{
    if (!pThis) return FALSE;
    return pThis->m_bInitialized ? TRUE : FALSE;   // bit 18 of the 0x160 word
}
// COleControl::GetOuterWindow() const — retail:
//     mov rax,[rcx+0x150] ; test rax,rax ; cmovne rcx,rax ; mov rax,rcx ; ret
// i.e. the reflected window if one is installed, otherwise the control itself.
// The cmov makes the fallback branchless but the semantics are a plain
// null-check; note it never returns null for a valid control.
// Symbol: ?GetOuterWindow@COleControl@@IEBAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetOuterWindow_COleControl__IEBAPEAVCWnd__XZ(
    const COleControl* pThis)
{
    if (!pThis) return nullptr;
    CWnd* pReflect = pThis->m_pReflect;
    return pReflect != nullptr ? pReflect
                               : const_cast<CWnd*>(static_cast<const CWnd*>(pThis));
}
// COleControl::InternalGetFont() — retail is `lea rax,[rcx+0x178] ; ret`:
// it hands back a reference to the embedded CFontHolder, not a copy and not a
// COM pointer, so callers mutate the control's own font state through it.
// Symbol: ?InternalGetFont@COleControl@@QEAAAEAVCFontHolder@@XZ
extern "C" CFontHolder* MS_ABI impl__InternalGetFont_COleControl__QEAAAEAVCFontHolder__XZ(
    COleControl* pThis)
{
    if (!pThis) return nullptr;
    return &pThis->m_font;
}
// COleControl::GetWindowlessDropTarget() — retail mfc140u RVA 0x71e0 is
// `xor eax,eax ; ret`.
// The base control supplies no drop target; a windowless control that wants
// drag-and-drop overrides this to return one.
// Symbol: ?GetWindowlessDropTarget@COleControl@@UEAAPEAUIDropTarget@@XZ
extern "C" void* MS_ABI impl__GetWindowlessDropTarget_COleControl__UEAAPEAUIDropTarget__XZ(
    COleControl* /*pThis*/)
{
    // Documented stub: retail's base body only returns null (mfc140u RVA 0x71e0).
    return nullptr;
}
// COleControl::OnCreateAggregates() — retail mfc140u RVA 0x3a60 is
// `mov eax,0x1 ; ret`, returning TRUE without reading state or arguments.
// Symbol: ?OnCreateAggregates@COleControl@@MEAAHXZ
extern "C" int MS_ABI impl__OnCreateAggregates_COleControl__MEAAHXZ(COleControl* /*pThis*/)
{
    // Documented stub: retail's base body only returns TRUE (mfc140u RVA 0x3a60).
    return TRUE;
}
// COleControl::GetPropPageIDs(DWORD&) — retail:
//     mov DWORD PTR [rdx],0x0 ; xor eax,eax ; ret
// The base control publishes no property pages: it writes a zero count through
// the out-parameter and returns a null array. Writing the count matters --
// the generated stub left the caller's DWORD untouched, so a container could
// walk a null array using stack garbage as the length.
// Symbol: ?GetPropPageIDs@COleControl@@MEAAPEAU_GUID@@AEAK@Z
extern "C" GUID* MS_ABI impl__GetPropPageIDs_COleControl__MEAAPEAU_GUID__AEAK_Z(
    COleControl* /*pThis*/, DWORD* pcPages)
{
    if (pcPages) *pcPages = 0;
    return nullptr;
}
namespace {
// Retail 0x1e2bdc/0x1e2c98, GUIDs at 0x2d9908 and 0x2d9918.
const GUID kCtlPropertySets[2] = {
    {0xfb8f0821,0x0164,0x101b,{0x84,0xed,0x08,0x00,0x2b,0x2e,0xc7,0x13}},
    {0xfb8f0822,0x0164,0x101b,{0x84,0xed,0x08,0x00,0x2b,0x2e,0xc7,0x13}}
};
CLIPFORMAT CtlPropertySetFormat(unsigned index)
{
    static CLIPFORMAT formats[2] = {};
    if (!formats[index])
        formats[index] = static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(index ?
            L"{FB8F0822-0164-101B-84ED-08002B2EC713}" :
            L"{FB8F0821-0164-101B-84ED-08002B2EC713}"));
    return formats[index];
}
BOOL CtlPropertySetId(CLIPFORMAT format, GUID* id)
{
    if (format == CtlPropertySetFormat(0)) { *id = kCtlPropertySets[0]; return TRUE; }
    if (format == CtlPropertySetFormat(1)) { *id = kCtlPropertySets[1]; return TRUE; }
    return FALSE;
}
}
// Symbol: ??0CControlDataSource@COleControl@@QEAA@PEAV1@@Z
extern "C" void* MS_ABI impl___0CControlDataSource_COleControl__QEAA_PEAV1__Z(void* pThis, void* pContainer)
{
    // Retail 0x1e3040: COleDataSource base, owner at +0x60, growth of four.
    return new (pThis) COleControl::CControlDataSource(static_cast<COleControl*>(pContainer));
}
// Symbol: ?GetDataSource@COleControl@@IEAAPEAVCControlDataSource@1@XZ
extern "C" COleControl::CControlDataSource* MS_ABI impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(COleControl* control)
{
    // Retail 0x1e32d0. Publish the cache before SetInitialDataFormats so
    // callbacks can recursively obtain this same source. MFC exceptions leave
    // an already-published source intact and are deleted by the catch.
    if (!control->m_pDataSource) {
        try {
            CtlModuleScope state(control);
            void* storage = impl___2_YAPEAX_K_Z(sizeof(COleControl::CControlDataSource));
            COleControl::CControlDataSource* source = nullptr;
            if (storage) {
                try { source = new (storage) COleControl::CControlDataSource(control); }
                catch (...) { impl___3_YAXPEAX_Z(storage); throw; }
            }
            control->m_pDataSource = source;
            CtlVirt<void (MS_ABI*)(COleControl*)>(control, 0x4c8)(control);
        } catch (CException* error) {
            error->Delete();
        }
    }
    return static_cast<COleControl::CControlDataSource*>(control->m_pDataSource);
}
// Symbol: ?OnRenderData@CControlDataSource@COleControl@@MEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__OnRenderData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void* pThis, FORMATETC* format, STGMEDIUM* medium)
{
    // Retail 0x1e3130: control override first, base source renderer second.
    auto* source = static_cast<COleControl::CControlDataSource*>(pThis);
    COleControl* control = source->m_pCtrl;
    if (!control) impl__AfxThrowInvalidArgException__YAXXZ();
    if (CtlVirt<BOOL (MS_ABI*)(COleControl*, FORMATETC*, STGMEDIUM*)>(control, 0x418)(control, format, medium))
        return TRUE;
    return impl__OnRenderData_COleDataSource__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(source, format, medium);
}
// Symbol: ?OnRenderFileData@CControlDataSource@COleControl@@MEAAHPEAUtagFORMATETC@@PEAVCFile@@@Z
extern "C" int MS_ABI impl__OnRenderFileData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAVCFile___Z(void* pThis, FORMATETC* format, CFile* file)
{
    // Retail 0x1e3100: forward to the owning control's virtual callback.
    auto* source = static_cast<COleControl::CControlDataSource*>(pThis);
    COleControl* control = source->m_pCtrl;
    if (!control) impl__AfxThrowInvalidArgException__YAXXZ();
    return CtlVirt<BOOL (MS_ABI*)(COleControl*, FORMATETC*, CFile*)>(control, 0x410)(control, format, file);
}
// Symbol: ?OnRenderGlobalData@CControlDataSource@COleControl@@MEAAHPEAUtagFORMATETC@@PEAPEAX@Z
extern "C" int MS_ABI impl__OnRenderGlobalData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAPEAX_Z(void* pThis, FORMATETC* format, void** global)
{
    // Retail 0x1e30d0: forward to the owning control's virtual callback.
    auto* source = static_cast<COleControl::CControlDataSource*>(pThis);
    COleControl* control = source->m_pCtrl;
    if (!control) impl__AfxThrowInvalidArgException__YAXXZ();
    return CtlVirt<BOOL (MS_ABI*)(COleControl*, FORMATETC*, HGLOBAL*)>(control, 0x408)(control, format, global);
}
// Symbol: ?OnSetData@CControlDataSource@COleControl@@MEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" int MS_ABI impl__OnSetData_CControlDataSource_COleControl__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(void* pThis, FORMATETC* format, STGMEDIUM* medium, int release)
{
    // Retail 0x1e3190: forward to the owning control's virtual callback.
    auto* source = static_cast<COleControl::CControlDataSource*>(pThis);
    COleControl* control = source->m_pCtrl;
    if (!control) impl__AfxThrowInvalidArgException__YAXXZ();
    return CtlVirt<BOOL (MS_ABI*)(COleControl*, FORMATETC*, STGMEDIUM*, BOOL)>(control, 0x420)(control, format, medium, release);
}
static_assert(sizeof(COleControl::CControlDataSource) == 0x68, "retail control data source size");
static_assert(offsetof(COleControl::CControlDataSource, m_pCtrl) == 0x60, "retail data source owner");
COleControl::CControlDataSource::CControlDataSource(COleControl* control) : m_pCtrl(control)
{
    m_nGrowBy = 4; // Retail 0x1e306b.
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
    // Zero the whole retail member block, then set the members whose retail
    // initial values are not zero. Members live at fixed offsets now, so this
    // clears exactly the region a real client would inspect.
    std::memset(reinterpret_cast<char*>(this) + sizeof(CWnd), 0,
                sizeof(COleControl) - sizeof(CWnd));
    // Retail 0x1df83e/0x1df847 and SetInitialSize(100, 50) at 0x1df869.
    m_bModified = TRUE;
    m_bDataPathPropertiesLoaded = TRUE;
    const auto& data = openmfc::detail::GetAuxData();
    m_cxExtent = ::MulDiv(2540, 100, data.cxPixelsPerInch);
    m_cyExtent = ::MulDiv(2540, 50, data.cyPixelsPerInch);
    m_bAutoMenuEnable = 1;
    m_bAutoClip = 1;                // left unset by the reference until a site is known
    m_bCountOnAmbients = 1;
    m_sAppearance = 0;
    m_bEnabled = TRUE;
    m_lReadyState = 4;              // READYSTATE_COMPLETE
    m_clrBackColor = 0x80000005;    // COLOR_WINDOW  | 0x80000000
    m_clrForeColor = 0x80000008;    // COLOR_WINDOWTEXT | 0x80000000
    new (&m_strText) CString();
    new (&m_font) CFontHolder();
    new (&m_ambientDispDriver) COleDispatchDriver();
    // Retail COleControl constructs CConnectionPoint at +0x2d0 and +0x330;
    // each base constructor initializes its inner interface view at +0x58.
    // Install the native event point table before publishing its interface.
    impl___0CConnectionPoint__QEAA_XZ(&m_xEventConnPt);
    const void* eventTable = kCtlEventConnectionVtable;
    std::memcpy(m_xEventConnPt.m_ccmdTargetPrefix, &eventTable, sizeof(eventTable));
    m_xEventConnPt.m_nOffset = offsetof(COleControl, m_xEventConnPt);
    impl___0CConnectionPoint__QEAA_XZ(&m_xPropConnPt);
    m_xPropConnPt.m_nOffset = offsetof(COleControl, m_xPropConnPt);
    ++impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ()->m_nCtrlRef; // Retail 0x1df782.
    GetOleControlState(this, true);
    CtlInstallInterfaceParts(this);
}
COleControl::~COleControl() {
    if (m_pDataSource) {
        auto* source = static_cast<COleControl::CControlDataSource*>(m_pDataSource);
        m_pDataSource = nullptr;
        delete source;
    }
    if (m_hWnd) impl__DestroyWindow_CWnd__UEAAHXZ(this);
    if (CWnd* reflector = std::exchange(m_pReflect, nullptr)) {
        // The reflector stays alive between two control windows and goes with the control.
        impl__SetControl_CReflectorWnd__QEAAXPEAVCOleControl___Z(reflector, nullptr);
        reflector->DestroyWindow();   // deletes it
    }
    impl__ReleaseCaches_COleControl__IEAAXXZ(this);
    if (!m_bOpen) CtlDeleteTracker(this);
    if (auto* info = static_cast<CtlUIActiveInfo*>(std::exchange(m_pUIActiveInfo, nullptr))) {
        if (info->menu) ::DestroyMenu(info->menu);
        if (info->descriptor) ::OleDestroyMenuDescriptor(info->descriptor);
        impl___3_YAXPEAX_Z(info);
    }
    impl__ReleaseFont_CFontHolder__QEAAXXZ(&m_font);
    CtlReleaseParkingWindow();
    impl___1CConnectionPoint__UEAA_XZ(&m_xPropConnPt);
    impl___1CConnectionPoint__UEAA_XZ(&m_xEventConnPt);
    RemoveOleControlState(this);
}
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(COleControlContainer*,CWnd*,const GUID*,const wchar_t*,DWORD,const RECT*,UINT,CFile*,int,wchar_t*,COleControlSite**);
BOOL COleControl::CreateControl(REFCLSID clsid, const wchar_t* lpszWindowName,
                                 DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                                 UINT nID, CFile* pPersist, BOOL bStorage, BSTR bstrLicKey) {
    if (!pParentWnd) return FALSE;

    if (!pParentWnd->InitControlContainer(FALSE)) return FALSE;
    COleControlContainer* container = pParentWnd->GetControlContainer();

    COleControlSite* site = container->CreateSite(container);
    if (!site) return FALSE;

    if (FAILED(site->CreateControl(this, clsid, lpszWindowName, dwStyle, rect, nID, pPersist, bStorage, bstrLicKey))) {
        container->DeleteSite(site);
        return FALSE;
    }

    if (OleControlState* state = GetOleControlState(this, true)) {
        state->container = container;
        state->mfcSite = site;
    }
    m_bInitialized = 1;
    return TRUE;
}
BOOL COleControl::CreateControl(const wchar_t* lpszProgID, const wchar_t* lpszWindowName,
                                 DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                                 UINT nID, CFile* pPersist, BOOL bStorage, BSTR bstrLicKey) {
    if (!lpszProgID) return FALSE;
    CLSID clsid;
    HRESULT hr = CLSIDFromProgID(lpszProgID, &clsid);
    if (FAILED(hr)) return FALSE;
    return CreateControl(clsid, lpszWindowName, dwStyle, rect, pParentWnd, nID, pPersist, bStorage, bstrLicKey);
}
BOOL COleControl::GetLicenseKey(DWORD dwReserved, BSTR* pbstrKey) {
    (void)dwReserved;
    if (pbstrKey) {
        *pbstrKey = nullptr;
    }

    OleControlState* state = GetOleControlState(this, false);
    if (!state || state->licenseKey.IsEmpty()) {
        return FALSE;
    }

    if (pbstrKey) {
        *pbstrKey = AllocateLicenseBstr(state->licenseKey);
    }
    return TRUE;
}
BSTR COleControl::GetLicenseKey(REFCLSID clsid) {
    return AllocateLicenseBstr(FindFactoryLicense(clsid));
}
void COleControl::Serialize(CArchive& ar) {
    CWnd::Serialize(ar);
}
BOOL COleControl::DoPropExchange(CPropExchange* pPX) {
    return pPX != nullptr;
}
BOOL COleControl::GetAmbientProperty(DISPID dwDispid, VARTYPE vtProp, void* pvProp) {
    if (!pvProp) return FALSE;

    // OpenMFC's own CreateControl path records a COleControlSite in the side
    // table and that site answers ambients directly, so it stays the preferred
    // source. It is not the only way to be hosted, though: an ordinary COM
    // container calls SetClientSite and never touches the side table, and for
    // those controls every ambient lookup used to fail outright. Fall back to
    // the container's IDispatch, which is the path retail always takes.
    if (COleControlSite* pSite = MfcSiteOf(this))
        return pSite->GetAmbientProperty(dwDispid, vtProp, pvProp);

    COleDispatchDriver* pDriver =
        impl__GetAmbientDispatchDriver_COleControl__IEAAPEAVCOleDispatchDriver__XZ(this);
    if (pDriver == nullptr || pDriver->GetIDispatch(FALSE) == nullptr)
        return FALSE;

    // DISPATCH_PROPERTYGET == 2. A container that does not implement the
    // ambient reports failure through the driver rather than by throwing here.
    pDriver->InvokeHelper(dwDispid, 2, vtProp, pvProp, nullptr);
    return TRUE;
}
void COleControl::FireEvent(DISPID dispId, BYTE* pbParams, ...) {
    va_list args;
    va_start(args, pbParams);
    FireEventV(dispId, pbParams, args);
    va_end(args);
}
// Fires an event at every sink connected to the control's event connection
// point. pbParams uses the VTS_ codes of afxdisp.h.
void COleControl::FireEventV(DISPID dispId, BYTE* pbParams, va_list argList) {
    CtlEventArguments arguments;
    if (!arguments.Read(pbParams, argList)) return;
    DISPPARAMS dp{};
    dp.cArgs = static_cast<UINT>(arguments.values.size());
    dp.rgvarg = dp.cArgs ? arguments.values.data() : nullptr;

    void* pos = impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(&m_xEventConnPt);
    while (pos) {
        auto* sink = static_cast<IUnknown*>(
            impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(&m_xEventConnPt, &pos));
        IDispatch* dispatch = nullptr;
        if (sink && SUCCEEDED(sink->QueryInterface(IID_IDispatch, reinterpret_cast<void**>(&dispatch))) && dispatch) {
            dispatch->Invoke(dispId, IID_NULL, LOCALE_NEUTRAL, DISPATCH_METHOD, &dp, nullptr, nullptr, nullptr);
            dispatch->Release();
        }
    }
    arguments.CopyBack();
}
BOOL COleControl::IsOptimizedDraw() const {
    return m_bOptimizedDraw;
}
void COleControl::SetInitialSize(int cx, int cy) {
    SetControlSize(cx, cy);
}
void COleControl::OnDraw(CDC* pDC, const CRect& rcBounds, const CRect& rcInvalid) {
    (void)rcInvalid;
    if (!pDC || !pDC->GetSafeHdc()) return;

    RECT rc = *rcBounds;
    const COLORREF backColor = m_bEnabled ? AmbientBackColor() : RGB(240, 240, 240);
    HBRUSH hBrush = ::CreateSolidBrush(backColor);
    if (hBrush) {
        ::FillRect(pDC->GetSafeHdc(), &rc, hBrush);
        ::DeleteObject(hBrush);
    } else {
        ::FillRect(pDC->GetSafeHdc(), &rc, (HBRUSH)::GetStockObject(WHITE_BRUSH));
    }
    ::FrameRect(pDC->GetSafeHdc(), &rc, (HBRUSH)::GetStockObject(BLACK_BRUSH));

    const wchar_t* text = m_strText.IsEmpty() ? L"ActiveX Control" : m_strText.GetString();
    int oldMode = ::SetBkMode(pDC->GetSafeHdc(), TRANSPARENT);
    ::SetTextColor(pDC->GetSafeHdc(), AmbientForeColor());
    ::DrawTextW(pDC->GetSafeHdc(), text, -1, &rc,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    ::SetBkMode(pDC->GetSafeHdc(), oldMode);
}
BOOL COleControl::VerifyUserLicense() { return TRUE; }
BOOL COleControl::VerifyLicenseKey(BSTR bstrKey) {
    OleControlState* state = GetOleControlState(this, false);
    if (!state || state->licenseKey.IsEmpty()) {
        return TRUE;
    }
    CString key = bstrKey ? bstrKey : L"";
    return key == state->licenseKey;
}
BOOL COleControl::SetLicenseKey(const wchar_t* lpszLicenseKey) {
    OleControlState* state = GetOleControlState(this, true);
    if (!state) return FALSE;
    state->licenseKey = lpszLicenseKey ? lpszLicenseKey : L"";
    return TRUE;
}
void COleControl::DoDataExchange(CDataExchange* pDX) { (void)pDX; }
void COleControl::OnResetState() {
    OleControlState* state = GetOleControlState(this, true);
    if (state) state->text.Empty();
    m_strText.Empty();
    // The properties below now live in the ABI-visible members, so the reset
    // has to clear those rather than the side-table shadow a client cannot
    // see. Values match what the retail constructor establishes.
    m_clrBackColor = 0x80000005;   // COLOR_WINDOW     | 0x80000000
    m_clrForeColor = 0x80000008;   // COLOR_WINDOWTEXT | 0x80000000
    m_bEnabled     = TRUE;
    m_sAppearance  = 0;
    m_sBorderStyle = 0;
    m_lReadyState  = 4;            // READYSTATE_COMPLETE
    // The side table is not the ABI-visible copy: IsModified() reads the
    // m_bModified bit at this+0x160, so the reset has to clear that too or a
    // freshly reset control still reports itself dirty to a real client.
    m_bModified = 0;
    m_cxExtent = 0;
    m_cyExtent = 0;
}
DWORD COleControl::GetControlFlags() {
    return 0x00000002;   // clipPaintDC
}
BOOL COleControl::OnSetExtent(DVASPECT dwDrawAspect, const SIZE& size) {
    if (dwDrawAspect != DVASPECT_CONTENT) return FALSE;
    m_cxExtent = size.cx;
    m_cyExtent = size.cy;
    return TRUE;
}
BOOL COleControl::OnGetExtent(DVASPECT dwDrawAspect, SIZE& size) {
    if (dwDrawAspect != DVASPECT_CONTENT) return FALSE;
    size.cx = m_cxExtent;
    size.cy = m_cyExtent;
    return TRUE;
}
BOOL COleControl::OnMapPropertyToPage(DISPID dispid, CLSID* pclsid, BOOL* pbPageOptional) {
    if (!pclsid) return FALSE;
    *pclsid = CLSID_NULL;
    if (pbPageOptional) *pbPageOptional = FALSE;

    IPerPropertyBrowsing* browsing = QueryOleControlInterface<IPerPropertyBrowsing>(this, IID_IPerPropertyBrowsing);
    if (!browsing) return FALSE;

    CLSID clsid = CLSID_NULL;
    HRESULT hr = browsing->MapPropertyToPage(dispid, &clsid);
    browsing->Release();
    if (FAILED(hr) || IsEqualCLSID(clsid, CLSID_NULL)) return FALSE;

    *pclsid = clsid;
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
    BSTR bstr = nullptr;
    if (!GetAmbientProperty(DISPID_AMBIENT_DISPLAYNAME, VT_BSTR, &bstr) || !bstr) return CString();
    CString text(bstr);
    SysFreeString(bstr);
    return text;
}
BOOL COleControl::AmbientDisplayAsDefault() { BOOL b = FALSE; GetAmbientProperty(DISPID_AMBIENT_DISPLAYASDEFAULT, VT_BOOL, &b); return b; }
BOOL COleControl::AmbientAutoClip() { return TRUE; }
BOOL COleControl::AmbientSupportsMnemonics() { BOOL b = TRUE; GetAmbientProperty(DISPID_AMBIENT_SUPPORTSMNEMONICS, VT_BOOL, &b); return b; }
CString COleControl::AmbientScaleUnits() {
    BSTR bstr = nullptr;
    if (!GetAmbientProperty(DISPID_AMBIENT_SCALEUNITS, VT_BSTR, &bstr) || !bstr) return CString();
    CString text(bstr);
    SysFreeString(bstr);
    return text;
}
unsigned long COleControl::AmbientLocaleID() { unsigned long locale = static_cast<unsigned long>(::GetUserDefaultLCID()); GetAmbientProperty(DISPID_AMBIENT_LOCALEID, VT_I4, &locale); return locale; }
void COleControl::FireClick() {
    BYTE noParams[1] = { 0 };
    FireEvent(DISPID_CLICK, noParams);
}
void COleControl::FireDblClick() {
    BYTE noParams[1] = { 0 };
    FireEvent(DISPID_DBLCLICK, noParams);
}
void COleControl::FireKeyDown(USHORT* pnChar, short nShiftState) {
    BYTE params[] = { CTL_BYREF | VT_I2, VT_I2, 0 };
    FireEvent(DISPID_KEYDOWN, params, pnChar, nShiftState);
}
void COleControl::FireKeyPress(USHORT* pnChar) {
    BYTE params[] = { CTL_BYREF | VT_I2, 0 };
    FireEvent(DISPID_KEYPRESS, params, pnChar);
}
void COleControl::FireKeyUp(USHORT* pnChar, short nShiftState) {
    BYTE params[] = { CTL_BYREF | VT_I2, VT_I2, 0 };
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
    if (m_clrBackColor == static_cast<OLE_COLOR>(clr)) return;
    m_clrBackColor = static_cast<OLE_COLOR>(clr);
    SetModifiedFlag(TRUE);
    InvalidateControl();
}
COLORREF COleControl::GetForeColor() const {
    return static_cast<COLORREF>(m_clrForeColor);
}
void COleControl::SetForeColor(COLORREF clr) {
    if (m_clrForeColor == static_cast<OLE_COLOR>(clr)) return;
    m_clrForeColor = static_cast<OLE_COLOR>(clr);
    SetModifiedFlag(TRUE);
    InvalidateControl();
}
BOOL COleControl::GetEnabled() const {
    return m_bEnabled;
}
void COleControl::SetEnabled(BOOL bEnabled) {
    if (m_bEnabled == bEnabled) return;
    m_bEnabled = bEnabled;
    if (m_hWnd) ::EnableWindow(m_hWnd, bEnabled);
    SetModifiedFlag(TRUE);
    // A windowless control never sees ::EnableWindow, so this is its only
    // trigger to repaint in the grayed state.
    InvalidateControl();
}
// The stock Font property keeps its own copy of the font that is passed in.
void COleControl::SetFont(LPFONTDISP pFontDisp) {
    impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&m_font, nullptr, pFontDisp);
    m_bModified = TRUE;
    CtlVirt<void (MS_ABI*)(COleControl*)>(this, 0x388)(this);   // OnFontChanged
    BoundPropertyChanged(DISPID_FONT);
}
void COleControl::SetFont(CFont* pFont) {
    impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(&m_font,
                                                  pFont ? pFont->GetSafeHandle() : nullptr);
    SetModifiedFlag(TRUE);
    InvalidateControl();

    if (m_hWnd) {
        ::SendMessageW(m_hWnd, WM_SETFONT,
                       reinterpret_cast<WPARAM>(impl__GetFontHandle_CFontHolder__QEAAPEAUHFONT____XZ(&m_font)),
                       TRUE);
    }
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
    if (m_sAppearance == nAppearance) return;
    m_sAppearance = nAppearance;
    SetModifiedFlag(TRUE);
    InvalidateControl();
}
short COleControl::GetBorderStyle() const {
    return m_sBorderStyle;
}
void COleControl::SetBorderStyle(short nBorderStyle) {
    if (m_sBorderStyle == nBorderStyle) return;
    m_sBorderStyle = nBorderStyle;
    SetModifiedFlag(TRUE);
    InvalidateControl();
}
wchar_t* COleControl::GetText() {
    return const_cast<wchar_t*>(m_strText.GetString());
}
const CString& COleControl::InternalGetText() { return m_strText; }
extern "C" int MS_ABI impl__OnSetText_COleControl__IEAAHPEB_W_Z(COleControl*, const wchar_t*);
extern "C" void MS_ABI impl__SetNotPermitted_COleControl__QEAAXXZ(COleControl*);
void COleControl::SetText(const wchar_t* lpszText) {
    // Retail 0x1edfb0: WM_SETTEXT routes windowed controls through OnSetText.
    LRESULT result = m_hWnd ? ::SendMessageW(m_hWnd, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(lpszText))
                          : impl__OnSetText_COleControl__IEAAHPEB_W_Z(this, lpszText);
    if (result == -1) impl__SetNotPermitted_COleControl__QEAAXXZ(this);
}
void COleControl::GetText(CString& strText) const { strText = m_strText; }
long COleControl::GetReadyState() const {
    return m_lReadyState;
}
// Controls that subclass a Windows control override this. The base answer is
// TRUE only for a class that supplies its own superclass procedure slot.
BOOL COleControl::IsSubclassedControl() {
    return IsSubclassedControlLocal(this);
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
    if (!ppv) return E_POINTER;
    *ppv = nullptr;
    if (MfcSiteOf(this) && MfcSiteOf(this)->m_lpObject) {
        return MfcSiteOf(this)->m_lpObject->QueryInterface(riid, ppv);
    }
    return E_NOINTERFACE;
}
void COleControl::GetControlSize(int* pCX, int* pCY) {
    if (pCX) *pCX = m_cxExtent;
    if (pCY) *pCY = m_cyExtent;
}
BOOL COleControl::SetControlSize(int cx, int cy) {
    SIZE size = { cx, cy };
    if (OnSetExtent(DVASPECT_CONTENT, size)) {
        SetModifiedFlag(TRUE);
        return TRUE;
    }
    return FALSE;
}
void COleControl::OnSetClientSite() {
    COleControlSite* site = MfcSiteOf(this);
    m_bInitialized = (site != nullptr) ? 1u : 0u;
    if (OleControlState* state = GetOleControlState(this, true)) {
        state->container = site ? site->GetContainer() : nullptr;
    }
}
void COleControl::OnGetControlInfo(LPCONTROLINFO pControlInfo) {
    if (!pControlInfo) return;
    memset(pControlInfo, 0, sizeof(*pControlInfo));
    pControlInfo->cb = sizeof(*pControlInfo);

    IOleControl* control = QueryOleControlInterface<IOleControl>(this, IID_IOleControl);
    if (control) {
        CONTROLINFO info = {};
        info.cb = sizeof(info);
        if (SUCCEEDED(control->GetControlInfo(&info))) {
            *pControlInfo = info;
        }
        control->Release();
    }
}
BOOL COleControl::OnMnemonic(LPMSG pMsg) {
    if (!pMsg) return FALSE;
    IOleControl* control = QueryOleControlInterface<IOleControl>(this, IID_IOleControl);
    if (!control) return FALSE;
    HRESULT hr = control->OnMnemonic(pMsg);
    control->Release();
    return SUCCEEDED(hr) ? TRUE : FALSE;
}
void COleControl::OnAmbientPropertyChange(DISPID dispid) {
    OleControlState* state = GetOleControlState(this, true);
    if (!state) return;
    if (dispid == DISPID_AMBIENT_BACKCOLOR || dispid == DISPID_UNKNOWN) {
        state->backColor = AmbientBackColor();
        InvalidateControl();
    }
    if (dispid == DISPID_AMBIENT_FORECOLOR || dispid == DISPID_UNKNOWN) {
        state->foreColor = AmbientForeColor();
        InvalidateControl();
    }
}
extern "C" void* MS_ABI impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(const void*);
extern "C" void* MS_ABI impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(const void*, void**);
void COleControl::BoundPropertyChanged(DISPID dispid) {
    // Retail 0x1eeb40 only notifies; it does not mark the control dirty.
    void* pos = impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(&m_xPropConnPt);
    while (pos) {
        auto* sink = static_cast<IPropertyNotifySink*>(impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(&m_xPropConnPt, &pos));
        if (sink) sink->OnChanged(dispid);
    }
}
BOOL COleControl::BoundPropertyRequestEdit(DISPID dispid) {
    // Retail 0x1eebd0 vetoes any result other than S_OK (including S_FALSE).
    void* pos = impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(&m_xPropConnPt);
    while (pos) {
        auto* sink = static_cast<IPropertyNotifySink*>(impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(&m_xPropConnPt, &pos));
        if (sink && sink->OnRequestEdit(dispid) != S_OK) return FALSE;
    }
    return TRUE;
}
void COleControl::InvalidateControl(LPCRECT lpRect, BOOL bErase) {
    if (m_hWnd) ::InvalidateRect(m_hWnd, lpRect, bErase);
}
int COleControl::OnProperties(MSG* pMsg, HWND hWnd, const RECT* lpRect) {
    (void)pMsg; (void)lpRect;
    if (COleControlSite* site = MfcSiteOf(this)) {
        site->ShowPropertyFrame();
        return TRUE;
    }
    HWND oldWnd = m_hWnd;
    if (!m_hWnd && hWnd) m_hWnd = hWnd;
    int count = GetPropertyPageCount();
    if (count > 0) ShowPropertyPages();
    if (!oldWnd && hWnd) m_hWnd = oldWnd;
    return count > 0 ? TRUE : FALSE;
}
void COleControl::ShowPropertyPages() {
    if (!m_hWnd) return;
    ISpecifyPropertyPages* pSPP = nullptr;
    if (FAILED(InternalQueryInterface(IID_ISpecifyPropertyPages, reinterpret_cast<void**>(&pSPP))) || !pSPP)
        return;
    CAUUID pages = {};
    if (SUCCEEDED(pSPP->GetPages(&pages)) && pages.cElems > 0) {
        IUnknown* pUnk = nullptr;
        InternalQueryInterface(IID_IUnknown, reinterpret_cast<void**>(&pUnk));
        OleCreatePropertyFrame(m_hWnd, 0, 0, nullptr,
                               pUnk ? 1u : 0u, pUnk ? &pUnk : nullptr,
                               pages.cElems, pages.pElems,
                               LOCALE_USER_DEFAULT, 0, nullptr);
        if (pUnk) pUnk->Release();
        CoTaskMemFree(pages.pElems);
    }
    pSPP->Release();
}
int COleControl::GetPropertyPageCount() const {
    IUnknown* unknown = nullptr;
    if (MfcSiteOf(this) && MfcSiteOf(this)->m_lpObject) {
        unknown = MfcSiteOf(this)->m_lpObject;
        unknown->AddRef();
    } else {
        const_cast<COleControl*>(this)->InternalQueryInterface(IID_IUnknown, reinterpret_cast<void**>(&unknown));
    }
    if (!unknown) return 0;

    ISpecifyPropertyPages* pages = nullptr;
    HRESULT hr = unknown->QueryInterface(IID_ISpecifyPropertyPages, reinterpret_cast<void**>(&pages));
    unknown->Release();
    if (FAILED(hr) || !pages) return 0;
    CAUUID cauuid = {};
    int count = 0;
    if (SUCCEEDED(pages->GetPages(&cauuid))) {
        count = static_cast<int>(cauuid.cElems);
        CoTaskMemFree(cauuid.pElems);
    }
    pages->Release();
    return count;
}
BOOL COleControl::IsPropertyPage(LPUNKNOWN lpUnk) {
    if (!lpUnk) return FALSE;
    IPropertyPage* page = nullptr;
    HRESULT hr = lpUnk->QueryInterface(IID_IPropertyPage, reinterpret_cast<void**>(&page));
    if (page) page->Release();
    return SUCCEEDED(hr) ? TRUE : FALSE;
}
BOOL COleControl::CanCreateConnectionPoints() { return TRUE; }
void COleControl::EnableConnectionPoints() {
    OleControlState* state = GetOleControlState(this, true);
    if (!state) return;
    IConnectionPointContainer* container = nullptr;
    IUnknown* unknown = nullptr;
    if (MfcSiteOf(this) && MfcSiteOf(this)->m_lpObject) {
        unknown = MfcSiteOf(this)->m_lpObject;
        unknown->AddRef();
    } else {
        InternalQueryInterface(IID_IUnknown, reinterpret_cast<void**>(&unknown));
    }
    if (!unknown) return;
    HRESULT hr = unknown->QueryInterface(IID_IConnectionPointContainer, reinterpret_cast<void**>(&container));
    unknown->Release();
    if (FAILED(hr) || !container) return;

    IEnumConnectionPoints* enumPoints = nullptr;
    if (SUCCEEDED(container->EnumConnectionPoints(&enumPoints)) && enumPoints) {
        IConnectionPoint* point = nullptr;
        ULONG fetched = 0;
        while (enumPoints->Next(1, &point, &fetched) == S_OK && fetched == 1) {
            IID iid = IID_NULL;
            if (SUCCEEDED(point->GetConnectionInterface(&iid))) {
                bool exists = std::any_of(state->enabledConnectionPoints.begin(), state->enabledConnectionPoints.end(),
                    [&iid](const IID& value) { return IsEqualIID(value, iid); });
                if (!exists) state->enabledConnectionPoints.push_back(iid);
            }
            point->Release();
        }
        enumPoints->Release();
    }
    container->Release();
}
BOOL COleControl::IsConnectionPointEnabled(REFIID riid) {
    OleControlState* state = GetOleControlState(this, false);
    if (!state) return FALSE;
    for (const IID& iid : state->enabledConnectionPoints) {
        if (IsEqualIID(iid, riid)) return TRUE;
    }
    for (auto& sink : state->eventSinks) {
        if (IsEqualIID(sink.iid, riid)) return TRUE;
    }
    return FALSE;
}
void COleControl::FirePropChanged(DISPID dispid) {
    BoundPropertyChanged(dispid);
}
BOOL COleControl::PreTranslateMessage(MSG* pMsg) {
    if (!pMsg) return FALSE;
    IOleInPlaceActiveObject* activeObject = QueryOleControlInterface<IOleInPlaceActiveObject>(this, IID_IOleInPlaceActiveObject);
    if (!activeObject) return FALSE;
    HRESULT hr = activeObject->TranslateAccelerator(pMsg);
    activeObject->Release();
    return hr == S_OK ? TRUE : FALSE;
}
LONG COleControl::OnPosRectChange(LPCRECT lprcPosRect) {
    if (!lprcPosRect) return E_POINTER;
    RECT clipRect = *lprcPosRect;
    OleControlState* state = GetOleControlState(this, true);
    if (state && state->hasObjectRects) {
        clipRect = state->clipRect;
    }
    return OnSetObjectRects(lprcPosRect, &clipRect) ? S_OK : E_FAIL;
}
// Moves the control to lprcPosRect (container coordinates), leaving room for
// the UI-active border, and records how far its origin lies outside the clip
// rectangle in m_ptOffset.
BOOL COleControl::OnSetObjectRects(LPCRECT lprcPosRect, LPCRECT lprcClipRect) {
    if (!lprcPosRect) return FALSE;
    COleControlSite* hosting = MfcSiteOf(this);
    if (hosting && hosting->m_lpInPlaceObject) {
        // Created through CreateControl: the wrapped object owns the window.
        const RECT& clip = lprcClipRect ? *lprcClipRect : *lprcPosRect;
        if (OleControlState* state = GetOleControlState(this, true)) {
            state->posRect = *lprcPosRect;
            state->clipRect = clip;
            state->hasObjectRects = TRUE;
        }
        return SUCCEEDED(hosting->m_lpInPlaceObject->SetObjectRects(lprcPosRect, &clip));
    }

    RECT bounds = *lprcPosRect;
    ::CopyRect(m_rcPos, &bounds);
    if (m_bUIActive && !m_bOpen && m_pRectTracker) {
        auto* tracker = static_cast<CtlControlTracker*>(m_pRectTracker);
        CtlUpdateTrackerRect(this);
        if (lprcClipRect) tracker->clip = *lprcClipRect;
        const int border = tracker->view.handles - 1;
        ::InflateRect(&bounds, border, border);
    }
    m_ptOffset.x = lprcClipRect ? std::min(0L, bounds.left - lprcClipRect->left) : 0;
    m_ptOffset.y = lprcClipRect ? std::min(0L, bounds.top - lprcClipRect->top) : 0;

    if (m_hWnd) {
        const int cx = bounds.right - bounds.left, cy = bounds.bottom - bounds.top;
        CWnd* outer = m_pReflect && m_pReflect->m_hWnd ? m_pReflect : static_cast<CWnd*>(this);
        ::SetWindowPos(outer->m_hWnd, nullptr, bounds.left, bounds.top, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
        if (outer != this) ::SetWindowPos(m_hWnd, nullptr, 0, 0, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return TRUE;
}
// Deactivates the control and, unless told not to, has the container save it
// if it is dirty.
void COleControl::OnClose(DWORD dwSaveOption) {
    if (m_bInPlaceActive) CtlDeactivate(this);
    if (m_bModified && (dwSaveOption == OLECLOSE_SAVEIFDIRTY || dwSaveOption == OLECLOSE_PROMPTSAVE)) {
        impl__SendAdvise_COleControl__IEAAXI_Z(this, 3);   // SaveObject
        impl__SendAdvise_COleControl__IEAAXI_Z(this, 0);   // OnSave
    }
}
CWnd* COleControl::SetCapture() {
    if (m_bInPlaceActive && m_bInPlaceSiteWndless) {
        CWnd* previous = impl__GetCapture_COleControl__QEAAPEAVCWnd__XZ(this);
        static_cast<IOleInPlaceSiteWindowless*>(m_pInPlaceSiteWndless)->SetCapture(TRUE);
        return previous;
    }
    return impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::SetCapture(m_hWnd));
}
BOOL COleControl::ReleaseCapture() {
    if (m_bInPlaceActive && m_bInPlaceSiteWndless)
        return static_cast<IOleInPlaceSiteWindowless*>(m_pInPlaceSiteWndless)->SetCapture(FALSE) == S_OK;
    return ::ReleaseCapture();
}
void COleControl::BringWindowToTop() { if(m_hWnd) ::BringWindowToTop(m_hWnd); }
void COleControl::MoveWindow(int X, int Y, int nWidth, int nHeight, BOOL bRepaint) { if(m_hWnd) ::MoveWindow(m_hWnd, X, Y, nWidth, nHeight, bRepaint); }
void COleControl::MoveWindow(LPCRECT lpRect, BOOL bRepaint) { if(m_hWnd && lpRect) ::MoveWindow(m_hWnd, lpRect->left, lpRect->top, lpRect->right-lpRect->left, lpRect->bottom-lpRect->top, bRepaint); }

// === Moved from ManualThunks.cpp ===
// COleControl::InvalidateControl(LPCRECT, BOOL) — retail mfc140u RVA 0x1e0980.
// The windowless path copies and translates the rectangle to the container,
// then calls the site's vtable byte offset 0xc8; the windowed path calls
// USER32 InvalidateRect when the control is active or open. Retail also sends
// advise code 8 when neither active nor open, and code 4 whenever the modified
// bit is set. Those notifications are not reproduced here because the local
// SendAdvise thunk is still a placeholder.
// The null checks for pThis and the windowless site are defensive deviations;
// retail dereferences the site without checking it. m_hWnd is passed through to
// USER32 without a separate null check, as in retail.
// Symbol: ?InvalidateControl@COleControl@@QEAAXPEBUtagRECT@@H@Z
extern "C" void MS_ABI impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(
    COleControl* pThis, const RECT* lpRect, int bErase)
{
    if (!pThis) return;

    if (pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless) {
        void* pSite = pThis->m_pInPlaceSiteWndless;
        if (!pSite) return;

        RECT rc = {};
        if (lpRect) {
            POINT offset = {};
            // Retail dispatches ClientToParent through slot 0x4b8. That
            // COleControl virtual is absent from OpenMFC's declaration, so use
            // the base thunk instead of indexing the incompatible vtable.
            // Derived ClientToParent overrides are therefore not honored.
            openmfc::detail::Virtual<151>(impl__ClientToParent_COleControl__UEBAXPEBUtagRECT__PEAUtagPOINT___Z)(
                pThis, reinterpret_cast<const RECT*>(&pThis->m_rcPos), &offset);
            ::CopyRect(&rc, lpRect);
            ::OffsetRect(&rc, offset.x, offset.y);
        }
        void** vft = *static_cast<void***>(pSite);
        auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*, const RECT*, BOOL)>(vft[25]);
        fn(pSite, &rc, bErase);
    } else if (pThis->m_bInPlaceActive || pThis->m_bOpen) {
        ::InvalidateRect(pThis->m_hWnd, lpRect, bErase);
    }
}


// COleControl::OnSetExtent — retail mfc140u RVA 0x1e7510.
// Symbol: ?OnSetExtent@COleControl@@UEAAHPEAUtagSIZE@@@Z
extern "C" int MS_ABI impl__OnSetExtent_COleControl__UEAAHPEAUtagSIZE___Z(COleControl* pThis, SIZE* pSize)
{
    // Retail mfc140u 0x1e7510: reject recursive extent changes first.
    if (pThis->m_bChangingExtent) return FALSE;
    if (!pSize) impl__AfxThrowInvalidArgException__YAXXZ();
    pThis->m_bChangingExtent = TRUE;
    const BOOL changed = pThis->m_cxExtent != pSize->cx || pThis->m_cyExtent != pSize->cy;
    if (changed) {
        pThis->m_cxExtent = pSize->cx;
        pThis->m_cyExtent = pSize->cy;
        pThis->m_bModified = TRUE;
    }
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
    if (changed) {
        SIZE pixels = CtlHimetricToPixel(pSize->cx, pSize->cy);
        RECT pos = *reinterpret_cast<const RECT*>(&pThis->m_rcPos);
        pos.right = static_cast<LONG>(static_cast<ULONG>(pos.left) + pixels.cx);
        pos.bottom = static_cast<LONG>(static_cast<ULONG>(pos.top) + pixels.cy);
        if (pThis->m_pInPlaceSite && pThis->m_bInPlaceActive) {
            ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, const RECT*)>(pThis->m_pInPlaceSite, 14)(pThis->m_pInPlaceSite, &pos);
        } else if (pThis->m_bOpen) {
            impl__ResizeOpenControl_COleControl__IEAAXHH_Z(pThis, pixels.cx, pixels.cy);
        } else {
            ::CopyRect(reinterpret_cast<RECT*>(&pThis->m_rcPos), &pos);
            if (pThis->m_hWnd)
                ::SetWindowPos(pThis->m_hWnd, nullptr, 0, 0, pixels.cx, pixels.cy, 0x16);
        }
    }
    pThis->m_bChangingExtent = FALSE;
    return TRUE;
}


// Symbol: ?AddFrameLevelUI@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__AddFrameLevelUI_COleControl__MEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u RVA 0x1e54e0.
    auto* info = static_cast<CtlUIActiveInfo*>(pThis->m_pUIActiveInfo);
    if (!info) return;
    void* frame = pThis->m_pInPlaceFrame;
    ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, HMENU, HOLEMENU, HWND)>(frame, 10)(frame, info->menu, info->descriptor, pThis->m_hWnd);
    CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x3c0)(pThis);
}


// COleControl::AmbientDisplayName() — retail mfc140u 0x1ee8d0:
//     *pRet = <the shared nil string buffer>;    // empty CString in the retval
//     GetAmbientProperty(DISPID_AMBIENT_DISPLAYNAME /* 0xfffffd42 = -702 */,
//                        VT_BSTR /* 8 */, pRet);
//     return pRet;
// RDX carries the hidden return slot for the by-value CString, exactly as in
// AmbientScaleUnits above.  Retail hands the CString slot straight to the
// ambient lookup as a BSTR out-parameter; the OpenMFC C++ member does the same
// lookup and converts the BSTR to a CString explicitly.
// Symbol: ?AmbientDisplayName@COleControl@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__AmbientDisplayName_COleControl__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    COleControl* pThis, void* pRet)
{
    if (!pThis || !pRet) return nullptr;
    new (pRet) CString(pThis->AmbientDisplayName());
    return pRet;
}


// COleControl::GetDC. A windowless control draws on a DC lent by its site; the
// returned CWindowlessDC has its origin at the control's client area.
// Symbol: ?GetDC@COleControl@@QEAAPEAVCDC@@PEBUtagRECT@@K@Z
extern "C" CDC* MS_ABI impl__GetDC_COleControl__QEAAPEAVCDC__PEBUtagRECT__K_Z(
    COleControl* pThis, const RECT* lprcRect, unsigned long dwFlags)
{
    if (!pThis) return nullptr;
    if (!(pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless))
        return impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(::GetDC(pThis->m_hWnd));

    POINT origin{};
    CtlVirt<void (MS_ABI*)(const COleControl*, const RECT*, POINT*)>(pThis, 0x4b8)(
        pThis, &CtlRect(pThis->m_rcPos), &origin);
    RECT area{};
    if (lprcRect) {
        area = *lprcRect;
        ::OffsetRect(&area, origin.x, origin.y);
    }
    HDC hdc = nullptr;
    auto* site = static_cast<IOleInPlaceSiteWindowless*>(pThis->m_pInPlaceSiteWndless);
    if (FAILED(site->GetDC(lprcRect ? &area : nullptr, dwFlags, &hdc)) || !hdc) return nullptr;
    return new CtlWindowlessDC(hdc, origin);
}


// COleControl::GetDispatchIID(IID* pIID) — retail mfc140u 0x1dfd10:
//     if (m_piidPrimary) *pIID = *m_piidPrimary;   // 16-byte movups/movdqu
//     return m_piidPrimary != NULL;
// Symbol: ?GetDispatchIID@COleControl@@MEAAHPEAU_GUID@@@Z
extern "C" int MS_ABI impl__GetDispatchIID_COleControl__MEAAHPEAU_GUID___Z(
    COleControl* pThis, GUID* pIID)
{
    if (!pThis) return FALSE;
    // Deviation: retail does not test pIID before writing through it.
    if (pThis->m_piidPrimary && pIID) *pIID = *pThis->m_piidPrimary;
    return pThis->m_piidPrimary != nullptr;
}


// COleControl::GetEventMap() const — retail mfc140u 0x1e3560 is
//     lea rax,[rip+0x15ad69] ; ret     -> &<static AFX_EVENTMAP at rva 0x33e2d0>
// COleControl::GetThisEventMap() shares that exact body (same RVA).  The layout
// the consumers in this file use is { pfnGetBaseMap @0, lpEntries @8,
// lpStockEventMask @0x10 } -- see GetEventMapEntry and InitStockEventMask below.
// Symbol: ?GetEventMap@COleControl@@MEBAPEBUAFX_EVENTMAP@@XZ
extern "C" const void* MS_ABI impl__GetEventMap_COleControl__MEBAPEBUAFX_EVENTMAP__XZ(
    const COleControl* /*pThis*/)
{
    // Reproduced from retail: the 24 bytes at mfc140u rva 0x33e2d0 are all
    // zero, so COleControl's own map is { NULL, NULL, NULL } -- no base map
    // (COleControl is the root of the event-map chain), no entries, and no
    // stock-event-mask word.  Returning it rather than NULL is what lets a
    // derived control's BEGIN_EVENT_MAP chain terminate the way retail's does.
    return &g_eventMap_COleControl;
}


// COleControl::GetEventMapEntry(LPCTSTR lpszName, DISPID* pDispid) const —
// retail mfc140u 0x1e3570 (disassembled at the identical mfc140 0x1e1490):
//     const AFX_EVENTMAP* pMap = GetEventMap();     // virtual slot 0x4d0
//     DWORD dwIndex = 1;                            // low word = entry index,
//                                                   // high word = map depth
//     for (;;) {
//         for (pEntry = pMap->lpEntries; pEntry->pszName != NULL;
//              pEntry = (const BYTE*)pEntry + 0x18, ++dwIndex)
//             if (lstrcmp(pEntry->pszName, lpszName) == 0) {
//                 DISPID id = pEntry->dispid;       // entry + 4
//                 *pDispid = (id == -1) ? dwIndex : id;
//                 return pEntry;
//             }
//         if (pMap->pfnGetBaseMap == NULL) return NULL;
//         pMap = pMap->pfnGetBaseMap();
//         dwIndex = ((((dwIndex >> 16) + 1) & 0xffff) << 16) | 1;
//     }
// The walk itself is transcribed below over the EventMap/EventMapEntry shapes
// declared at the top of this file (afxctl.h's AFX_EVENTMAP*, confirmed against
// the strides and field offsets the disassembly uses: entries advance by 0x18,
// pszName is read at +0x08 and dispid at +0x04).  Retail compares names with
// KERNEL32 lstrcmpW; ::lstrcmpW is used here for the same reason.
//
// DEVIATION, and it is what makes this body a no-op today: retail seeds the
// walk from the *virtual* GetEventMap (slot 0x4d0), so a derived control's map
// is what gets walked.  OpenMFC's COleControl does not declare GetEventMap, so
// there is no virtual to dispatch through and this code can only seed from
// COleControl's own map -- which retail itself defines as all-NULL.  The loop
// therefore always falls out at the first `pMap->lpEntries == NULL` test and
// returns NULL, exactly as the previous stub did.
// Two smaller, deliberate deviations on the found path: retail writes *pDispid
// with no null check (`mov %ecx,(%r14)`) and calls lstrcmpW with whatever
// lpszName it was handed; the body below guards both.
// Symbol: ?GetEventMapEntry@COleControl@@IEBAPEBUAFX_EVENTMAP_ENTRY@@PEB_WPEAJ@Z
extern "C" const void* MS_ABI impl__GetEventMapEntry_COleControl__IEBAPEBUAFX_EVENTMAP_ENTRY__PEB_WPEAJ_Z(
    const COleControl* pThis, const wchar_t* lpszName, long* pDispid)
{
    if (!lpszName) return nullptr;
    const EventMap* pMap = static_cast<const EventMap*>(
        openmfc::detail::Virtual<154>(impl__GetEventMap_COleControl__MEBAPEBUAFX_EVENTMAP__XZ)(pThis));
    unsigned int dwIndex = 1;   // low word = entry index, high word = map depth
    while (pMap != nullptr) {
        for (const EventMapEntry* pEntry = pMap->lpEntries;
             pEntry != nullptr && pEntry->pszName != nullptr; ++pEntry, ++dwIndex) {
            if (::lstrcmpW(pEntry->pszName, lpszName) == 0) {
                long id = pEntry->dispid;
                if (pDispid) *pDispid = (id == -1) ? (long)dwIndex : id;
                return pEntry;
            }
        }
        if (pMap->pfnGetBaseMap == nullptr) break;
        pMap = pMap->pfnGetBaseMap();
        dwIndex = ((((dwIndex >> 16) + 1) & 0xffffu) << 16) | 1u;
    }
    return nullptr;   // not found: retail leaves *pDispid untouched here too
}


// COleControl::GetExtendedControl() — retail mfc140u 0x1e1760:
//     IDispatch* pDisp = NULL;
//     if (m_pControlSite)                                  // member 0x1e8
//         m_pControlSite->GetExtendedControl(&pDisp);       // vtable slot 5
//     return pDisp;
// (The retail body ignores the HRESULT and returns whatever the out-parameter
// holds, which stays NULL when there is no site.)
// Symbol: ?GetExtendedControl@COleControl@@QEAAPEAUIDispatch@@XZ
extern "C" IDispatch* MS_ABI impl__GetExtendedControl_COleControl__QEAAPEAUIDispatch__XZ(
    COleControl* pThis)
{
    if (!pThis) return nullptr;
    void* pSite = pThis->m_pControlSite;
    if (!pSite) return nullptr;
    IDispatch* pDisp = nullptr;
    void** vft = *static_cast<void***>(pSite);
    auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*, IDispatch**)>(vft[5]);
    fn(pSite, &pDisp);
    return pDisp;
}


// COleControl::GetExtraConnectionPoints(CPtrArray* pConnPoints) — retail
// RVA 0x1df050 (mfc140u; identical body at mfc140 RVA 0x1dcf80):
//     pConnPoints->SetAtGrow(pConnPoints->m_nSize /* +0x10 */,
//                            (BYTE*)this + 0x328);
//     return TRUE;
// The +0x328 address is the IConnectionPoint view at +0x58 within the
// CConnectionPoint storage beginning at +0x2d0; its base constructor installs
// the inner interface vtable at that offset. The separate property-notify
// connection-map entry uses the CConnectionPoint storage at +0x330. These
// offsets agree with afxole.h and the assertions in
// phase4/src/detail/Ole6ImplSupport.cpp.
// Symbol: ?GetExtraConnectionPoints@COleControl@@MEAAHPEAVCPtrArray@@@Z
extern "C" int MS_ABI impl__GetExtraConnectionPoints_COleControl__MEAAHPEAVCPtrArray___Z(COleControl* pThis, CPtrArray* pConnPoints)
{
    // Retail mfc140u 0x1df050 publishes the event point's interface view.
    impl__SetAtGrow_CPtrArray__QEAAX_JPEAX_Z(pConnPoints, pConnPoints->GetSize(),
        reinterpret_cast<BYTE*>(pThis) + 0x328);
    return TRUE;
}


// COleControl::GetFocus() — retail mfc140u 0x1e66f0:
//     if (m_bInPlaceActive && m_bInPlaceSiteWndless)   // (0x160 & 0x400400)
//                                                      //   == 0x400400
//         return m_pInPlaceSiteWndless->GetFocus() == S_OK ? this : NULL;
//                                                      // site vtable slot 21
//     return CWnd::FromHandle(::GetFocus());
// Symbol: ?GetFocus@COleControl@@QEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl* pThis)
{
    if (!pThis) return nullptr;
    if (pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless) {
        void* pSite = pThis->m_pInPlaceSiteWndless;
        if (!pSite) return nullptr;
        void** vft = *static_cast<void***>(pSite);
        auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*)>(vft[21]);
        return fn(pSite) == S_OK ? pThis : nullptr;
    }
    return impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus());
}


// COleControl::GetFont() — retail mfc140u 0x1ee220 is a two-instruction tail
// call:  add rcx,0x178 ; jmp CFontHolder::GetFontDispatch
// i.e. return m_font.GetFontDispatch();   (m_font is at 0x178)
// Symbol: ?GetFont@COleControl@@QEAAPEAUIFontDisp@@XZ
extern "C" void* MS_ABI impl__GetFont_COleControl__QEAAPEAUIFontDisp__XZ(
    COleControl* pThis)
{
    if (!pThis) return nullptr;
    return impl__GetFontDispatch_CFontHolder__QEAAPEAUIFontDisp__XZ(&pThis->m_font);
}


// COleControl::GetFontTextMetrics(LPTEXTMETRIC lptm, CFontHolder& fontHolder) —
// retail mfc140u 0x1ee580 is a two-instruction tail call:
//     mov rcx,r8 ; jmp CFontHolder::QueryTextMetrics
// `this` is discarded outright: the metrics come from the caller's holder, not
// from the control's own m_font.
// Symbol: ?GetFontTextMetrics@COleControl@@QEAAXPEAUtagTEXTMETRICW@@AEAVCFontHolder@@@Z
extern "C" void MS_ABI impl__GetFontTextMetrics_COleControl__QEAAXPEAUtagTEXTMETRICW__AEAVCFontHolder___Z(
    COleControl* /*pThis*/, TEXTMETRICW* lptm, CFontHolder* pFontHolder)
{
    if (!lptm || !pFontHolder) return;
    impl__QueryTextMetrics_CFontHolder__QEAAXPEAUtagTEXTMETRICW___Z(pFontHolder, lptm);
}


// COleControl::GetInterfaceHook(const void* pv) — retail mfc140u 0x1dfc30
// (disassembled at the identical mfc140 0x1ddb60).  The whole body, which is
// only two branches long:
//     if (m_piidPrimary != NULL &&
//         memcmp(pv, m_piidPrimary, 16) == 0)          // four 32-bit compares
//         return CCmdTarget::GetInterface(&IID_IDispatch);   // tail jmp to
//                                                            // u 0x26ce40,
//                                                            // rdx = the
//                                                            // IID_IDispatch
//                                                            // GUID at rdata
//                                                            // 0x2d9b48
//     if (memcmp(pv, &IID_IPointerInactive, 16) == 0)   // GUID at rdata
//                                                       // 0x2d9e08 =
//                                                       // {55980BA0-35AA-11CF-
//                                                       //  B671-00AA004CD6D8}
//         return (<virtual slot 0x478>() & 4) ? (IUnknown*)(this + 0x2c8)
//                                             : NULL;   // m_xPointerInactive
//     return NULL;
// The +0x2c8 sub-object is m_xPointerInactive: XPointerInactive::
// GetActivationPolicy (u 0x1e63b0) opens with `add rcx,-0x2c8` to recover the
// control.  That same thunk calls virtual slot 0x480, so slot 0x480 -- not
// 0x478 -- is COleControl::GetActivationPolicy; slot 0x478 is a different
// no-argument DWORD virtual whose bit 2 gates IPointerInactive (MFC documents
// GetControlFlags()'s `pointerInactive` flag as 4, which fits, but that
// identification is inference, not something read out of the binary: COleControl
// is abstract, so it emits no vtable to resolve the slot against).
// Symbol: ?GetInterfaceHook@COleControl@@MEAAPEAUIUnknown@@PEBX@Z
extern "C" IUnknown* MS_ABI impl__GetInterfaceHook_COleControl__MEAAPEAUIUnknown__PEBX_Z(
    COleControl* pThis, const void* pv)
{
    if (!pThis || !pv) return nullptr;
    const IID& iid = *static_cast<const IID*>(pv);

    // Branch 1, transcribed: retail compares the four dwords of *piid against
    // *m_piidPrimary (this+0xE8) and, on a match, tail-jumps to
    // CCmdTarget::GetInterface(this, &IID_IDispatch) -- 0x18026ce40 with rdx
    // pointing at the 16 bytes 00 04 02 00 00 00 00 00 c0 00 00 00 00 00 00 46
    // at rva 0x2d9b48.  CCmdTarget::GetInterface is a real implementation in
    // this DLL (phase4/src/core/runtime/CCmdTarget.cpp).
    if (pThis->m_piidPrimary != nullptr && ::IsEqualGUID(iid, *pThis->m_piidPrimary)) {
        static const IID kIID_IDispatch =
            { 0x00020400, 0x0000, 0x0000, { 0xC0, 0, 0, 0, 0, 0, 0, 0x46 } };
        return impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(
            static_cast<CCmdTarget*>(pThis), &kIID_IDispatch);
    }

    // Branch 2, transcribed but deliberately not completed:
    //     if (*piid == IID_IPointerInactive /* rva 0x2d9e08 */)
    //         return (GetControlFlags() & 4) ? (IUnknown*)(this + 0x2C8) : NULL;
    // where slot 0x478 is GetControlFlags (afxctl.h declares IsSubclassedControl,
    // ReparentControlWindow, GetControlFlags consecutively and the retail slots
    // 0x468/0x470/0x478 line up one-for-one), 4 is COleControl's pointerInactive
    // flag, and this+0x2C8 is afxole.h's m_xPointerInactive.
    // COleControl::GetControlFlags itself is `mov eax,2 ; ret` (mfc140u 0xf3790),
    // so for a base control retail already returns NULL here.  A derived control
    // that sets the pointerInactive bit would get &m_xPointerInactive, which
    // OpenMFC never initialises -- handing that out would give the container a
    // vtable-less object to QueryInterface through, so NULL is returned instead.

    // The interface parts installed by the constructor (CtlInstallInterfaceParts).
    // The control's interface map has no entries for them.
    struct Part { const IID* iid; size_t offset; };
    static const Part parts[] = {
        {&IID_IOleObject, offsetof(COleControl, m_xOleObject)},
        {&IID_IOleInPlaceObject, offsetof(COleControl, m_xOleInPlaceObject)},
        {&IID_IOleInPlaceObjectWindowless, offsetof(COleControl, m_xOleInPlaceObject)},
        {&IID_IOleInPlaceActiveObject, offsetof(COleControl, m_xOleInPlaceActiveObject)},
        {&IID_IDataObject, offsetof(COleControl, m_xDataObject)},
        {&IID_IViewObject, offsetof(COleControl, m_xViewObject)},
        {&IID_IViewObject2, offsetof(COleControl, m_xViewObject)},
        {&IID_IViewObjectEx, offsetof(COleControl, m_xViewObject)},
    };
    for (const Part& part : parts)
        if (::IsEqualGUID(iid, *part.iid))
            return reinterpret_cast<IUnknown*>(reinterpret_cast<char*>(pThis) + part.offset);

    return nullptr;
}


// COleControl::GetMessageString(UINT nID, CString& rMessage) const — retail
// mfc140u 0x1e2460 (disassembled at the identical mfc140 0x1e0390):
//     LPTSTR psz = rMessage.GetBuffer(255);
//     if (AfxLoadString(nID, psz, 256) != 0) {
//         LPTSTR p = _tcschr(psz, '\n');
//         if (p) *p = '\0';                 // truncate at the first newline
//     }
//     rMessage.ReleaseBuffer();             // relength with strnlen
// Symbol: ?GetMessageString@COleControl@@UEBAXIAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetMessageString_COleControl__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const COleControl* /*pThis*/, unsigned int nID, CString* pMessage)
{
    if (!pMessage) return;
    wchar_t* psz = pMessage->GetBuffer(255);
    if (!psz) return;
    // Deviation: retail leaves the raw buffer untouched before the load and
    // relies on AfxLoadString to terminate it. The explicit terminator here
    // keeps the ReleaseBuffer() relength safe if the load writes nothing.
    psz[0] = L'\0';
    if (impl__AfxLoadString__YAHIPEA_WI_Z(nID, psz, 256) != 0) {
        wchar_t* p = ::wcschr(psz, L'\n');
        if (p) *p = L'\0';
    }
    pMessage->ReleaseBuffer();
}


// COleControl::GetMetafileData(LPFORMATETC, LPSTGMEDIUM) — retail mfc140u
// RVA 0x1e0620 (identical body at mfc140 RVA 0x1de550). Verified shape:
//     if (!(lpFormatEtc->tymed & TYMED_MFPICT /*0x20*/)) return FALSE;
//     if (lpStgMedium->u.hGlobal != NULL) return FALSE;
//     CMetaFileDC dc; dc.Create(NULL);          // CreateMetaFile import
//     ... set the map mode from the control extent, run the control's draw
//     path into the metafile DC, close it and package the result as an
//     HGLOBAL METAFILEPICT in lpStgMedium ...
// Symbol: ?GetMetafileData@COleControl@@IEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__GetMetafileData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(COleControl* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium)
{
    // Retail mfc140u 0x1e0620: no replacement of an existing medium.
    if (!(lpFormatEtc->tymed & TYMED_MFPICT) || lpStgMedium->hGlobal) return FALSE;
    CMetaFileDC dc;
    static_assert(offsetof(CDC, m_hDC) == 8, "retail CDC output handle");
    static_assert(offsetof(CDC, m_hAttribDC) == 0x10, "retail CDC attribute handle");
    void* originalVtable = *reinterpret_cast<void**>(&dc);
    *reinterpret_cast<void* const**>(&dc) = kCtlMetaFileVtable;
    struct CloseDC {
        CMetaFileDC& dc;
        void* vtable;
        ~CloseDC() {
            if (dc.m_hDC) {
                HMETAFILE metafile = ::CloseMetaFile(impl__Detach_CDC__QEAAPEAUHDC____XZ(&dc));
                if (metafile) ::DeleteMetaFile(metafile);
            }
            *reinterpret_cast<void**>(&dc) = vtable;
        }
    } close{dc, originalVtable};
    if (!impl__Attach_CDC__QEAAHPEAUHDC_____Z(&dc, ::CreateMetaFileW(nullptr))) return FALSE;
    HDC attributes = W4_OleCreateDC(lpFormatEtc->ptd);
    openmfc::detail::Virtual<5>(impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z)(&dc, attributes);
    SIZE pixels = CtlHimetricToPixel(pThis->m_cxExtent, pThis->m_cyExtent);
    CRect rect(0, 0, pixels.cx, pixels.cy);
    if (dc.m_hDC != dc.m_hAttribDC) ::SetMapMode(dc.m_hDC, MM_ANISOTROPIC);
    if (dc.m_hAttribDC) ::SetMapMode(dc.m_hAttribDC, MM_ANISOTROPIC);
    CPoint point;
    CSize size;
    impl__SetWindowOrg_CDC__QEAA_AVCPoint__HH_Z(&dc, &point, 0, 0);
    openmfc::detail::Virtual<20>(impl__SetWindowExt_CDC__UEAA_AVCSize__HH_Z)(&dc, &size, pixels.cx, pixels.cy);
    impl__DrawMetafile_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(pThis, &dc, rect);
    openmfc::detail::Virtual<5>(impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z)(&dc, nullptr);
    ::DeleteDC(attributes);
    HMETAFILE metafile = ::CloseMetaFile(impl__Detach_CDC__QEAAPEAUHDC____XZ(&dc));
    if (!metafile) return FALSE;
    HGLOBAL data = ::GlobalAlloc(GMEM_MOVEABLE, sizeof(METAFILEPICT));
    if (!data) {
        ::DeleteMetaFile(metafile);
        return FALSE;
    }
    auto* picture = static_cast<METAFILEPICT*>(::GlobalLock(data));
    if (!picture) {
        ::DeleteMetaFile(metafile);
        ::GlobalFree(data);
        return FALSE;
    }
    picture->mm = MM_ANISOTROPIC;
    picture->hMF = metafile;
    picture->xExt = pThis->m_cxExtent;
    picture->yExt = pThis->m_cyExtent;
    ::GlobalUnlock(data);
    lpStgMedium->hGlobal = data;
    lpStgMedium->tymed = TYMED_MFPICT;
    return TRUE;
}


// COleControl::GetNotSupported() — retail RVA 0x1eeca0 (mfc140u):
//     ThrowError(CTL_E_GETNOTSUPPORTED /* 0x800a018a */,
//                AFX_IDP_E_GETNOTSUPPORTED /* 0xfec0 */, (UINT)-1);
// It is a plain call followed by int3 padding, i.e. ThrowError never returns.
// Symbol: ?GetNotSupported@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__GetNotSupported_COleControl__QEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u 0x1eeca0; ThrowError always throws a dispatch exception.
    impl__ThrowError_COleControl__QEAAXJII_Z(pThis, static_cast<LONG>(0x800a018a), 0xfec0, UINT_MAX);
}


// COleControl::GetPropsetData(LPFORMATETC, LPSTGMEDIUM, REFGUID fmtid) — retail
// RVA 0x1f1430 (mfc140u; identical body at mfc140 RVA 0x1ef190). Verified
// shape: it rejects null lpFormatEtc / lpStgMedium, requires
// lpFormatEtc->tymed to carry TYMED_ISTORAGE|TYMED_ISTREAM (mask 0xc), reuses a
// caller-supplied medium when one is present and otherwise builds one with
// CreateILockBytesOnHGlobal + StgCreateDocfileOnILockBytes, then writes the
// control's property set into it.
// Symbol: ?GetPropsetData@COleControl@@IEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@AEBU_GUID@@@Z
extern "C" int MS_ABI impl__GetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(COleControl* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium, const GUID* pFmtid)
{
    // Retail mfc140u 0x1f1430..0x1f17c4. Storage wins when both
    // TYMED bits are offered. The stream is released on a failed write.
    if (!lpFormatEtc || !lpStgMedium) impl__AfxThrowInvalidArgException__YAXXZ();
    if (!(lpFormatEtc->tymed & (TYMED_ISTORAGE | TYMED_ISTREAM))) return FALSE;
    IStorage* storage = nullptr;
    IStream* stream = nullptr;
    const DWORD supplied = lpStgMedium->tymed;
    const BOOL useStorage = (lpFormatEtc->tymed & TYMED_ISTORAGE) != 0;
    if (useStorage) {
        if (supplied) storage = lpStgMedium->pstg;
        else {
            ILockBytes* bytes = nullptr;
            if (FAILED(::CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes))) return FALSE;
            HRESULT hr = ::StgCreateDocfileOnILockBytes(bytes, 0x1012, 0, &storage);
            bytes->Release();
            if (FAILED(hr)) return FALSE;
        }
        if (!storage) impl__AfxThrowInvalidArgException__YAXXZ();
        if (FAILED(storage->CreateStream(L"Contents", 0x1012, 0, 0, &stream))) {
            if (!supplied) storage->Release();
            return FALSE;
        }
    } else if (supplied) stream = lpStgMedium->pstm;
    else {
        // Retail helper 0x1f13dc creates an owned, initially empty HGLOBAL.
        HGLOBAL data = ::GlobalAlloc(0x2002, 0);
        if (!data) return FALSE;
        if (FAILED(::CreateStreamOnHGlobal(data, TRUE, &stream))) {
            ::GlobalFree(data);
            return FALSE;
        }
    }
    // Sizes come from CPropertySet's constructors (0x2630f0) and the
    // CPropsetPropExchange constructor (0x1f1a70), implemented in this tree.
    CLSID clsid;
    CtlVirt<HRESULT (MS_ABI*)(COleControl*, CLSID*)>(pThis, 0x300)(pThis, &clsid);
    struct PropertySet {
        alignas(void*) BYTE storage[0x58];
        PropertySet(const GUID* clsid) { impl___0CPropertySet__QEAA_U_GUID___Z(storage, clsid); }
        ~PropertySet() { impl___1CPropertySet__QEAA_XZ(storage); }
    } props(&clsid);
    void* section = impl__AddSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(props.storage, pFmtid);
    BOOL written = FALSE;
    if (section) {
        // AmbientDisplayName returns a placement-constructed CString.
        {
            alignas(CString) BYTE nameStorage[sizeof(CString)];
            auto* name = static_cast<CString*>(impl__AmbientDisplayName_COleControl__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(pThis, nameStorage));
            struct DestroyName { CString* p; ~DestroyName() { p->~CString(); } } destroy{name};
            impl__SetSectionName_CPropertySection__QEAAHPEB_W_Z(section, name->GetString());
        }
        alignas(void*) BYTE exchange[0x30];
        impl___0CPropsetPropExchange__QEAA_AEAVCPropertySection__PEAUIStorage__H_Z(exchange, section, storage, FALSE);
        BOOL exchanged = FALSE;
        try {
            CtlVirt<void (MS_ABI*)(COleControl*, CPropExchange*)>(pThis, 0x2e0)(
                pThis, reinterpret_cast<CPropExchange*>(exchange));
            exchanged = TRUE;
        } catch (CException* error) {
            error->Delete();
        }
        if (exchanged) written = impl__WriteToStream_CPropertySet__QEAAHPEAUIStream___Z(props.storage, stream);
    }
    if (!written) {
        if (stream) stream->Release();
        if (storage) storage->Release();
        return FALSE;
    }
    if (useStorage) {
        stream->Release();
        lpStgMedium->pstg = storage;
        lpStgMedium->tymed = TYMED_ISTORAGE;
    } else {
        lpStgMedium->pstm = stream;
        lpStgMedium->tymed = TYMED_ISTREAM;
    }
    lpStgMedium->pUnkForRelease = nullptr;
    return TRUE;
}


// COleControl::GetStockTextMetrics(LPTEXTMETRIC lptm) — retail mfc140u 0x1ee570
// is a two-instruction tail call:  add rcx,0x178 ; jmp
// CFontHolder::QueryTextMetrics, i.e. m_font.QueryTextMetrics(lptm).
// Symbol: ?GetStockTextMetrics@COleControl@@QEAAXPEAUtagTEXTMETRICW@@@Z
extern "C" void MS_ABI impl__GetStockTextMetrics_COleControl__QEAAXPEAUtagTEXTMETRICW___Z(
    COleControl* pThis, TEXTMETRICW* lptm)
{
    if (!pThis || !lptm) return;
    impl__QueryTextMetrics_CFontHolder__QEAAXPEAUtagTEXTMETRICW___Z(&pThis->m_font, lptm);
}


// COleControl::GetThisConnectionMap() — retail mfc140u 0x1deff0 is
//     lea rax,[rip+...] ; ret     -> &<static map at rva 0x3232f8>
// It is the same body, at the same RVA, as the virtual GetConnectionMap()
// above; see that comment for the map's contents.
// Symbol: ?GetThisConnectionMap@COleControl@@KAPEBUAFX_CONNECTIONMAP@@XZ
extern "C" const void* MS_ABI impl__GetThisConnectionMap_COleControl__KAPEBUAFX_CONNECTIONMAP__XZ()
{
    // Same static as GetConnectionMap above -- retail ICF-folds the two bodies
    // into the single `lea rax,[rip+0x144301] ; ret` at mfc140u 0x1deff0.
    return &g_connectionMap_COleControl;
}


// COleControl::GetThisEventMap() — retail mfc140u 0x1e3560 is
//     lea rax,[rip+...] ; ret     -> &<static AFX_EVENTMAP at rva 0x33e2d0>
// Same body, same RVA, as the virtual GetEventMap() above.
// Symbol: ?GetThisEventMap@COleControl@@KAPEBUAFX_EVENTMAP@@XZ
extern "C" const void* MS_ABI impl__GetThisEventMap_COleControl__KAPEBUAFX_EVENTMAP__XZ()
{
    // Same static as GetEventMap above -- retail ICF-folds the two bodies into
    // the single `lea rax,[rip+0x15ad69] ; ret` at mfc140u 0x1e3560.
    return &g_eventMap_COleControl;
}


// COleControl::GetUserType(LPTSTR lpszUserType) — retail mfc140u 0x1e7490:
//     *lpszUserType = 0;                             // 2-byte store, U build
//     AfxLoadString(<virtual slot 0x538>(), lpszUserType, 256);
// Slot 0x538 is a no-argument UINT virtual (the user-type-name string id); the
// 256 is a character count, and the buffer is the caller's.
// Symbol: ?GetUserType@COleControl@@IEAAXPEA_W@Z
extern "C" void MS_ABI impl__GetUserType_COleControl__IEAAXPEA_W_Z(
    COleControl* pThis, wchar_t* lpszUserType)
{
    *lpszUserType = L'\0';
    const unsigned int nID =
        CtlVirt<unsigned int (MS_ABI*)(COleControl*)>(pThis, 0x538)(pThis);
    impl__AfxLoadString__YAHIPEA_WI_Z(nID, lpszUserType, 256);
}


// COleControl::IgnoreWindowMessage(UINT message, WPARAM wParam, LPARAM lParam,
// LRESULT* plResult) — retail mfc140u 0x1e1ed0 (disassembled at the identical
// mfc140 0x1dfe00):
//     if (!m_bUIDead) return FALSE;              // testl $0x20000,0x160(this)
//     if (message == WM_SETCURSOR) {
//         *plResult = ::SendMessage(::GetParent(m_hWnd), WM_SETCURSOR,
//                                   wParam, lParam);
//         return TRUE;
//     }
//     if (message == WM_NCHITTEST ||             // (message - 0x20) == 0x64
//         (unsigned)(message - WM_KEYFIRST) <= 9) {   // 0x100 .. 0x109
//         *plResult = 0;
//         return TRUE;
//     }
//     return FALSE;
// Symbol: ?IgnoreWindowMessage@COleControl@@IEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__IgnoreWindowMessage_COleControl__IEAAHI_K_JPEA_J_Z(
    COleControl* pThis, unsigned int message, unsigned long long wParam,
    long long lParam, long long* plResult)
{
    if (!pThis) return FALSE;
    if (!pThis->m_bUIDead) return FALSE;
    if (message == WM_SETCURSOR) {
        LRESULT lr = ::SendMessageW(::GetParent(pThis->m_hWnd), WM_SETCURSOR,
                                    static_cast<WPARAM>(wParam),
                                    static_cast<LPARAM>(lParam));
        // Deviation: retail writes through plResult unconditionally.
        if (plResult) *plResult = static_cast<long long>(lr);
        return TRUE;
    }
    if (message == WM_NCHITTEST ||
        (message >= 0x100u && message <= 0x109u)) {
        if (plResult) *plResult = 0;
        return TRUE;
    }
    return FALSE;
}


// COleControl::InitializeIIDs(const IID* piidPrimary, const IID* piidEvents) —
// retail mfc140u 0x1dfd30:
//     m_piidPrimary = piidPrimary;      // member 0x0e8
//     m_piidEvents  = piidEvents;       // member 0x0f0
//     CCmdTarget::EnableTypeLib();      // mfc140 0x26ad30, `this` in rcx
//     InitStockEventMask();             // u 0x1e34a0
//     InitStockPropMask();              // u 0x1ece40, tail call
// Symbol: ?InitializeIIDs@COleControl@@QEAAXPEBU_GUID@@0@Z
extern "C" void MS_ABI impl__InitializeIIDs_COleControl__QEAAXPEBU_GUID__0_Z(
    COleControl* pThis, const GUID* piidPrimary, const GUID* piidEvents)
{
    if (!pThis) return;
    pThis->m_piidPrimary = piidPrimary;
    pThis->m_piidEvents  = piidEvents;
    // OpenMFC's CCmdTarget::EnableTypeLib export (phase4/src/core/runtime/
    // CCmdTarget.cpp) does take `this` and is an empty stub -- the retail body
    // caches a type library on the module state, which OpenMFC does not model.
    // Retail passes the control itself; CCmdTarget is at offset 0 of
    // COleControl, so the conversion is the same address.
    impl__EnableTypeLib_CCmdTarget__QEAAXXZ(pThis);
    impl__InitStockEventMask_COleControl__IEAAXXZ(pThis);
    impl__InitStockPropMask_COleControl__IEAAXXZ(pThis);
}


// COleControl::InitStockEventMask() — retail RVA 0x1e34a0 (mfc140u; identical
// body at mfc140 RVA 0x1e13c0):
//     const AFX_EVENTMAP* pMap = GetEventMap();          // virtual slot 0x4d0
//     if (*pMap->lpStockEventMask /* +0x10 */ != (DWORD)-1) return;
//     <enter a global critical section, id 0xe>;
//     if (*pMap->lpStockEventMask != (DWORD)-1) { leave; return; }
//     DWORD dwMask = 0;
//     for (; pMap; pMap = pMap->pfnGetBaseMap())
//         for (pEntry = pMap->lpEntries; pEntry && pEntry->pszName;
//              pEntry = (const BYTE*)pEntry + 0x18)
//             if (pEntry->flags & 1) {                   // stock event entry
//                 int i = -600 /* 0xfffffda8 */ - pEntry->dispid;
//                 if ((unsigned)i < 10)
//                     dwMask |= <table at mfc140u rdata 0x34b830>[i];
//                                        (mfc140 rdata 0x345440)
//             }
//     *pMap->lpStockEventMask = dwMask;
//     <leave the critical section>;
// The 10 DWORDs at mfc140u 0x34b830, read out of .rdata, are simply
//     1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200
// i.e. one bit per stock event in DISPID order starting at DISPID_CLICK (-600):
// Click, DblClick, KeyDown, KeyPress, KeyUp, MouseDown, MouseMove, MouseUp,
// Error, ReadyStateChange.  Slot 0x4d0 is GetEventMap: afxctl.h declares
// CreateControlWindow, SetInitialDataFormats, GetEventMap consecutively and the
// retail slots 0x4c0 / 0x4c8 / 0x4d0 match one-for-one.  The critical section
// is entered with AfxLockGlobals(0xe) (mfc140u 0x33540) and left by
// LeaveCriticalSection on the object at 0x3c3d20.
// Symbol: ?InitStockEventMask@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__InitStockEventMask_COleControl__IEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u 0x1e34a0, cached under CRIT_STOCKMASK (14).
    const EventMap* map = CtlVirt<const EventMap* (MS_ABI*)(COleControl*)>(pThis, 0x4d0)(pThis);
    if (!map->lpStockEventMask) return; // the base class has no stock-mask storage
    DWORD* cache = map->lpStockEventMask;
    if (*cache != DWORD(-1)) return;
    CtlMapLock lock;
    if (*cache != DWORD(-1)) return;
    DWORD mask = 0;
    for (;;) {
        for (const EventMapEntry* entry = map->lpEntries; entry && entry->pszName; ++entry) {
            if (entry->flags & 1) {
                const unsigned index = static_cast<unsigned>(-600) - static_cast<unsigned>(entry->dispid);
                if (index < 10) mask |= DWORD(1) << index;
            }
        }
        if (!map->pfnGetBaseMap) break;
        map = map->pfnGetBaseMap();
    }
    *cache = mask;
}


// COleControl::InitStockPropMask() — retail RVA 0x1ece40 (mfc140u; identical
// body at mfc140 RVA 0x1eabe0). Same shape as InitStockEventMask, but over
// the dispatch map reached through virtual slot 0x70:
//     if (*pMap->+0x18 != (DWORD)-1) return;             // cached mask word
//     <enter the global critical section, id 0xe>; re-test;
//     DWORD dwMask = 0;
//     for (; pMap; pMap = pMap->+0x0())
//         for (pEntry = pMap->lpEntries /* +8 */;
//              pEntry->+0x30 != -1; pEntry = (const BYTE*)pEntry + 0x40) {
//             int i = -501 /* 0xfffffe0b */ - pEntry->dispid /* +8 */;
//             if ((unsigned)i < 20)
//                 dwMask |= <table at mfc140u rdata 0x34bbb0>[i];
//                                            (mfc140 rdata 0x345750)
//         }
//     *pMap->+0x18 = dwMask;  <leave the critical section>;
// The 20 DWORDs at mfc140u 0x34bbb0, read out of .rdata, are sparse -- only
// eight stock properties have a mask bit, the rest are 0:
//     [0x00]=1  [0x03]=0x20  [0x0b]=4  [0x0c]=8  [0x0d]=0x40  [0x10]=0x10
//     [0x11]=2  [0x13]=0x80
// indexed by (-501 - dispid), so index 0 is DISPID_BACKCOLOR (-501) and index
// 0x13 is DISPID (-520).  Note the loop's terminator test is the *entry's*
// +0x30 field being (size_t)-1, not a NULL name, and the entry stride is 0x40.
// Symbol: ?InitStockPropMask@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__InitStockPropMask_COleControl__IEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u 0x1ece40, table at 0x34bbb0.
    const CtlDispMap* map = CtlVirt<const CtlDispMap* (MS_ABI*)(COleControl*)>(pThis, 0x70)(pThis);
    if (!map->stockMask) return;
    DWORD* cache = map->stockMask;
    if (*cache != DWORD(-1)) return;
    CtlMapLock lock;
    if (*cache != DWORD(-1)) return;
    static const DWORD bits[20] = {1,0,0,0x20,0,0,0,0,0,0,0,4,8,0x40,0,0,0x10,2,0,0x80};
    DWORD mask = 0;
    for (;;) {
        for (const CtlDispEntry* entry = map->entries; entry->propOffset != size_t(-1); ++entry) {
            const unsigned index = static_cast<unsigned>(-501) - static_cast<unsigned>(entry->dispid);
            if (index < 20) mask |= bits[index];
        }
        if (!map->base) break;
        map = map->base();
    }
    *cache = mask;
}


// COleControl::InternalGetText() — retail mfc140u 0x1ede80 (disassembled at the
// identical mfc140 0x1ebc20):
//     if (m_hWnd != NULL && <virtual slot 0x468>() /* IsSubclassedControl */) {
//         int n = (int)<virtual slot 0x248>(WM_GETTEXTLENGTH, 0, 0) + 1;
//         if (n < 0) throw E_INVALIDARG;
//         LPTSTR psz = m_strText.GetBuffer(n);      // member 0x170
//         m_strText's length is set to n and psz[n] = 0;
//         <virtual slot 0x248>(WM_GETTEXT, n, psz);
//         m_strText.ReleaseBuffer();                // relength with strnlen
//     }
//     return m_strText;                             // lea rax,[this+0x170]
// Slot 0x248 is the DefWindowProc virtual (a subclassed control's text lives in
// the superclass window proc, which is why retail bypasses SendMessage).
// Symbol: ?InternalGetText@COleControl@@QEAAAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" const CString* MS_ABI impl__InternalGetText_COleControl__QEAAAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    COleControl* pThis)
{
    if (!pThis) return nullptr;
    // Deviation: retail dispatches both the predicate and DefWindowProc through
    // the control's vtable, so a derived override is honoured. OpenMFC has no
    // vtable slot for either, so the base implementations are called directly.
    if (pThis->m_hWnd && CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis)) {
        LRESULT lLen = openmfc::detail::Virtual<73>(impl__DefWindowProcW_COleControl__MEAA_JI_K_J_Z)(
            pThis, WM_GETTEXTLENGTH, 0, 0);
        int nLen = static_cast<int>(lLen) + 1;
        if (nLen > 0) {
            wchar_t* psz = pThis->m_strText.GetBuffer(nLen);
            if (psz) {
                psz[0] = L'\0';
                openmfc::detail::Virtual<73>(impl__DefWindowProcW_COleControl__MEAA_JI_K_J_Z)(
                    pThis, WM_GETTEXT, static_cast<WPARAM>(nLen),
                    reinterpret_cast<LPARAM>(psz));
                pThis->m_strText.ReleaseBuffer();
            }
        }
    }
    return &pThis->m_strText;
}


// COleControl::InvalidateRgn(CRgn* pRgn, BOOL bErase) — retail mfc140u 0x1e6920
// (disassembled at the identical mfc140 0x1e4880):
//     if (m_bInPlaceActive && m_bInPlaceSiteWndless) {   // (0x160 & 0x400400)
//         CRgn rgnTemp;                                  // m_hObject == NULL
//         if (pRgn != NULL) {
//             POINT ptOffset = { 0, 0 };
//             <virtual slot 0x4b8>(&m_rcPos, &ptOffset);
//             ::CombineRgn(rgnTemp.m_hObject, pRgn->m_hObject, NULL, RGN_COPY);
//             ::OffsetRgn(rgnTemp.m_hObject, ptOffset.x, ptOffset.y);
//         }
//         m_pInPlaceSiteWndless->InvalidateRgn(NULL, bErase);  // site slot 26
//         rgnTemp.~CRgn();
//         return;
//     }
//     ::InvalidateRgn(m_hWnd, pRgn ? pRgn->m_hObject : NULL, bErase);
// Note the windowless branch: because rgnTemp is never given a handle, the
// compiler folded its m_hObject to a literal NULL, so both GDI calls are
// no-ops and the site is always asked to invalidate the *whole* control. That
// is transcribed verbatim below rather than "fixed".
// Symbol: ?InvalidateRgn@COleControl@@QEAAXPEAVCRgn@@H@Z
extern "C" void MS_ABI impl__InvalidateRgn_COleControl__QEAAXPEAVCRgn__H_Z(
    COleControl* pThis, CRgn* pRgn, int bErase)
{
    if (!pThis) return;
    if (pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless) {
        void* pSite = pThis->m_pInPlaceSiteWndless;
        if (!pSite) return;
        void** vft = *static_cast<void***>(pSite);
        auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*, HRGN, BOOL)>(vft[26]);
        fn(pSite, nullptr, bErase);
        return;
    }
    ::InvalidateRgn(pThis->m_hWnd,
                    pRgn ? static_cast<HRGN>(pRgn->GetSafeHandle()) : nullptr,
                    bErase);
}


// COleControl::OnGetColorSet(...) — the retail export shares the DLL-wide
// `xor eax,eax ; ret` body at RVA 0x71e0 (mfc140u): it returns FALSE and leaves
// the out-parameter untouched.
// Symbol: ?OnGetColorSet@COleControl@@UEAAHPEAUtagDVTARGETDEVICE@@PEAUHDC__@@PEAPEAUtagLOGPALETTE@@@Z
extern "C" int MS_ABI impl__OnGetColorSet_COleControl__UEAAHPEAUtagDVTARGETDEVICE__PEAUHDC____PEAPEAUtagLOGPALETTE___Z(
    COleControl* /*pThis*/, DVTARGETDEVICE* /*ptd*/, HDC /*hicTargetDev*/,
    LOGPALETTE** /*ppColorSet*/)
{
    // Documented stub: retail's base body only returns FALSE (mfc140u RVA 0x71e0).
    return FALSE;
}


// COleControl::OnGetDisplayString(DISPID dispid, CString& strValue) — retail
// mfc140u 0x1eee20 (disassembled at the identical mfc140 0x1ecba0):
//     if (dispid == DISPID_FONT /* 0xfffffe00 = -512 */)
//         return m_font.GetDisplayString(strValue);          // m_font @0x178
//     if (dispid == DISPID_BORDERSTYLE /* 0xfffffe08 = -504 */) {
//         UINT nID = 0xfe31 + (m_sBorderStyle != 0);         // m_sBorderStyle
//                                                            //   @0x19a
//         HINSTANCE h = AfxFindStringResourceHandle(nID);
//         if (h == NULL) return FALSE;
//         return strValue.LoadString(h, nID);
//     }
//     return FALSE;
// Symbol: ?OnGetDisplayString@COleControl@@UEAAHJAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__OnGetDisplayString_COleControl__UEAAHJAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COleControl* pThis, long dispid, CString* pValue)
{
    if (!pThis || !pValue) return FALSE;
    if (dispid == -512) {   // DISPID_FONT
        return impl__GetDisplayString_CFontHolder__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            &pThis->m_font, pValue);
    }
    if (dispid == -504) {   // DISPID_BORDERSTYLE
        // Deviation: retail resolves the string through
        // AfxFindStringResourceHandle, which walks the module's resource-handle
        // chain; OpenMFC's AfxLoadString consults AfxGetResourceHandle only.
        unsigned int nID = (pThis->m_sBorderStyle != 0) ? 0xfe32u : 0xfe31u;
        wchar_t szText[256];
        szText[0] = L'\0';
        if (impl__AfxLoadString__YAHIPEA_WI_Z(nID, szText, 256) == 0) return FALSE;
        *pValue = szText;
        return TRUE;
    }
    return FALSE;
}


// COleControl::OnGetDlgCode asks for character messages when the control has
// the stock KeyPress event, on top of what a subclassed control asks for.
// Symbol: ?OnGetDlgCode@COleControl@@IEAAIXZ
extern "C" unsigned int MS_ABI impl__OnGetDlgCode_COleControl__IEAAIXZ(
    COleControl* pThis)
{
    if (!pThis) return 0;
    unsigned int nCode = 0;
    if (CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis))
        nCode = static_cast<unsigned int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    if (CtlStockEvents(pThis) & kCtlEventKeyPress) nCode |= DLGC_WANTCHARS;
    return nCode;
}


// COleControl::OnGetInPlaceMenu() — the retail export shares the DLL-wide
// `xor eax,eax ; ret` body at RVA 0x71e0 (mfc140u), returning NULL.
// Symbol: ?OnGetInPlaceMenu@COleControl@@UEAAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__OnGetInPlaceMenu_COleControl__UEAAPEAUHMENU____XZ(
    COleControl* /*pThis*/)
{
    // Documented stub: retail's base body only returns null (mfc140u RVA 0x71e0).
    return nullptr;
}


// COleControl::OnGetNaturalExtent(...) — the retail export shares the DLL-wide
// `xor eax,eax ; ret` body at RVA 0x71e0 (mfc140u), returning FALSE and leaving
// the out SIZEL untouched.
// Symbol: ?OnGetNaturalExtent@COleControl@@UEAAHKJPEAUtagDVTARGETDEVICE@@PEAUHDC__@@PEAUtagExtentInfo@@PEAUtagSIZE@@@Z
extern "C" int MS_ABI impl__OnGetNaturalExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUHDC____PEAUtagExtentInfo__PEAUtagSIZE___Z(
    COleControl* /*pThis*/, unsigned long /*dwAspect*/, long /*lindex*/,
    DVTARGETDEVICE* /*ptd*/, HDC /*hicTargetDev*/, DVEXTENTINFO* /*pExtentInfo*/,
    SIZEL* /*psizel*/)
{
    // Documented stub: retail's base body only returns FALSE (mfc140u RVA 0x71e0).
    return FALSE;
}



// COleControl::OnGetPredefinedStrings(DISPID dispid, CStringArray* pStringArray,
// CDWordArray* pCookieArray) — retail mfc140u 0x1ef220 (disassembled at the
// identical mfc140 0x1ecf90):
//     if (dispid != DISPID_BORDERSTYLE /* 0xfffffe08 = -504 */) return FALSE;
//     CString str;
//     str.LoadString(AfxFindStringResourceHandle(0xfe31), 0xfe31);
//     pStringArray->SetAtGrow(pStringArray->m_nSize /* +0x10 */, str);
//     pCookieArray->SetAtGrow(pCookieArray->m_nSize /* +0x10 */, 0);
//     str.LoadString(AfxFindStringResourceHandle(0xfe32), 0xfe32);
//     pStringArray->SetAtGrow(pStringArray->m_nSize, str);
//     pCookieArray->SetAtGrow(pCookieArray->m_nSize, 1);
//     return TRUE;
// (A failed resource lookup branches to mfc140 0x180225b80, which does not
// return.)
// Symbol: ?OnGetPredefinedStrings@COleControl@@UEAAHJPEAVCStringArray@@PEAVCDWordArray@@@Z
extern "C" int MS_ABI impl__OnGetPredefinedStrings_COleControl__UEAAHJPEAVCStringArray__PEAVCDWordArray___Z(
    COleControl* pThis, long dispid, CStringArray* pStringArray,
    CDWordArray* pCookieArray)
{
    if (!pThis || !pStringArray || !pCookieArray) return FALSE;
    if (dispid != -504) return FALSE;   // DISPID_BORDERSTYLE

    // Stage both entries before appending them to the caller's arrays.
    alignas(16) unsigned char scratchStrings[sizeof(CStringArray)];
    alignas(16) unsigned char scratchCookies[sizeof(CDWordArray)];
    CStringArray* pTmpStrings = reinterpret_cast<CStringArray*>(scratchStrings);
    CDWordArray*  pTmpCookies = reinterpret_cast<CDWordArray*>(scratchCookies);
    impl___0CStringArray__QEAA_XZ(pTmpStrings);
    impl___0CDWordArray__QEAA_XZ(pTmpCookies);

    int bOk = TRUE;
    for (unsigned long dwCookie = 0; dwCookie < 2; ++dwCookie) {
        wchar_t szText[256];
        szText[0] = L'\0';
        // Deviation: retail resolves the string through
        // AfxFindStringResourceHandle and throws when it is missing; OpenMFC's
        // AfxLoadString consults AfxGetResourceHandle only, and a missing
        // resource reports failure here instead of throwing.
        if (impl__AfxLoadString__YAHIPEA_WI_Z(
                static_cast<unsigned int>(0xfe31u + dwCookie), szText, 256) == 0) {
            bOk = FALSE;
            break;
        }
        CString strText(szText);
        impl__SetAtGrow_CStringArray__QEAAX_JAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            pTmpStrings, static_cast<long long>(dwCookie), strText);
        impl__SetAtGrow_CDWordArray__QEAAX_JK_Z(
            pTmpCookies, static_cast<long long>(dwCookie), dwCookie);
    }

    if (bOk) {
        impl__Append_CStringArray__QEAA_JAEBV1__Z(pStringArray, pTmpStrings);
        impl__Append_CDWordArray__QEAA_JAEBV1__Z(pCookieArray, pTmpCookies);
    }
    impl___1CDWordArray__UEAA_XZ(pTmpCookies);
    impl___1CStringArray__UEAA_XZ(pTmpStrings);
    return bOk;
}


// COleControl::OnGetPredefinedValue(DISPID dispid, DWORD dwCookie,
// VARIANT* lpvarOut) — retail mfc140u 0x1ef3c0 (disassembled at the identical
// mfc140 0x1ed130):
//     if (dispid == DISPID_BORDERSTYLE /* 0xfffffe08 = -504 */ && dwCookie < 2) {
//         ::VariantClear(lpvarOut);          // oleaut32 ordinal 9
//         lpvarOut->vt = VT_I2;              // 16-bit store of 3
//         *(DWORD*)((BYTE*)lpvarOut + 8) = dwCookie;   // 32-bit store
//         return TRUE;
//     }
//     return FALSE;
// Symbol: ?OnGetPredefinedValue@COleControl@@UEAAHJKPEAUtagVARIANT@@@Z
extern "C" int MS_ABI impl__OnGetPredefinedValue_COleControl__UEAAHJKPEAUtagVARIANT___Z(
    COleControl* /*pThis*/, long dispid, unsigned long dwCookie, VARIANT* lpvarOut)
{
    if (!lpvarOut) return FALSE;
    if (dispid != -504 || dwCookie >= 2) return FALSE;   // DISPID_BORDERSTYLE
    ::VariantClear(lpvarOut);
    lpvarOut->vt = VT_I2;
    // Retail stores the full 32-bit cookie at offset 8 even though vt is VT_I2;
    // lVal aliases iVal there, so this is the same store.
    lpvarOut->lVal = static_cast<long>(dwCookie);
    return TRUE;
}


// COleControl::OnGetViewExtent(DWORD dwAspect, LONG lindex, DVTARGETDEVICE* ptd,
// LPSIZEL lpsizel) — retail mfc140u 0x1f5d20 (disassembled at the identical
// mfc140 0x1f40a0):
//     if (dwAspect == DVASPECT_OPAQUE || dwAspect == DVASPECT_TRANSPARENT)
//         dwAspect = DVASPECT_CONTENT;       // lea eax,[rdx-0x10];
//                                            // test eax,0xffffffef; cmove
//     HRESULT hr = m_xOleObject.GetExtent(dwAspect, lpsizel);  // &this[0x268],
//                                                              // IOleObject
//                                                              // vtable slot 18
//     return SUCCEEDED(hr);                  // not eax; shr eax,31
// lindex and ptd are dropped on the floor by this body.
// Symbol: ?OnGetViewExtent@COleControl@@UEAAHKJPEAUtagDVTARGETDEVICE@@PEAUtagSIZE@@@Z
extern "C" int MS_ABI impl__OnGetViewExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z(
    COleControl* pThis, unsigned long dwAspect, long /*lindex*/, void* /*ptd*/,
    SIZEL* lpsizel)
{
    if (!pThis || !lpsizel) return FALSE;
    if (dwAspect == 16u /* DVASPECT_OPAQUE */ ||
        dwAspect == 32u /* DVASPECT_TRANSPARENT */)
        dwAspect = 1u;  // DVASPECT_CONTENT
    // m_xOleObject is a nested BEGIN_INTERFACE_PART sub-object, so the
    // interface pointer is its ADDRESS (retail: `add rcx,0x268`) and the value
    // stored in the member is that sub-object's vtable pointer. afxole.h models
    // the sub-object as the single void* that holds the vptr, so the two must
    // not be confused: `&m_xOleObject` is the `this`, `m_xOleObject` is the
    // vtable.
    void* pVtbl = pThis->m_xOleObject;
    // Deviation: retail does not test the sub-object, which it always
    // constructs; OpenMFC never initialises m_xOleObject, so it is guarded.
    if (!pVtbl) return FALSE;
    void* pObj = &pThis->m_xOleObject;
    void** vft = static_cast<void**>(pVtbl);
    auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*, DWORD, SIZEL*)>(vft[18]);
    return SUCCEEDED(fn(pObj, static_cast<DWORD>(dwAspect), lpsizel)) ? TRUE : FALSE;
}


// COleControl::OnGetViewRect(DWORD dwAspect, RECTL* prcViewRect) — retail
// mfc140u 0x1f5d60 (disassembled at the identical mfc140 0x1f40e0):
//     SIZEL size;
//     <virtual slot 0x3d8>(dwAspect, -1, NULL, &size);   // OnGetViewExtent
//     prcViewRect->left  = 0;                            // one 8-byte zero
//     prcViewRect->top   = 0;                            //   store
//     prcViewRect->right  =  size.cx;
//     prcViewRect->bottom = -size.cy;
//     return TRUE;
// The extent call's result is deliberately ignored; the bottom edge is negated
// because the view rect is expressed in the container's upward HIMETRIC space.
// Symbol: ?OnGetViewRect@COleControl@@UEAAHKPEAU_RECTL@@@Z
extern "C" int MS_ABI impl__OnGetViewRect_COleControl__UEAAHKPEAU_RECTL___Z(
    COleControl* pThis, unsigned long dwAspect, RECTL* prcViewRect)
{
    if (!pThis || !prcViewRect) return FALSE;
    SIZEL size;
    size.cx = 0;
    size.cy = 0;
    // Deviation: retail reaches OnGetViewExtent through vtable slot 0x3d8, so a
    // derived override is honoured; OpenMFC has no such slot, so the base
    // implementation is called directly.
    openmfc::detail::Virtual<123>(impl__OnGetViewExtent_COleControl__UEAAHKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z)(
        pThis, dwAspect, -1, nullptr, &size);
    prcViewRect->left   = 0;
    prcViewRect->top    = 0;
    prcViewRect->right  = size.cx;
    prcViewRect->bottom = -size.cy;
    return TRUE;
}


// COleControl::OnGetViewStatus() — the retail export shares the DLL-wide
// `mov eax,1 ; ret` body at mfc140u 0x3a60, i.e. it returns
// VIEWSTATUS_OPAQUE (1): the base control paints its whole rectangle.
// (The generated stub returned 0, which advertises a transparent control.)
// Symbol: ?OnGetViewStatus@COleControl@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__OnGetViewStatus_COleControl__UEAAKXZ(
    COleControl* /*pThis*/)
{
    return 1;   // VIEWSTATUS_OPAQUE
}

//=============================================================================
// Window / UI message handlers.
//
// Most bodies below were decoded from the retail export (mangled name -> RVA ->
// objdump of mfc140.dll; the U-build is a separate compile of the same sources,
// so the A/W imports it calls differ -- the transcriptions here name the W
// import where the ANSI DLL calls the A one).  The exceptions, each stubbed and
// individually annotated, are OnHideToolBars, OnMove, OnKeyDownEvent,
// OnKeyUpEvent and OnKeyPressEvent (no RVA of their own in
// mfc140_rva_symbols.json, so there is no body to read) and OnInitMenuPopup
// (read but not transcribable).
// In those listings `call *0x...(%rip) # 0x1802c5bd0` is Control Flow Guard's
// __guard_dispatch_icall_fptr, so the real target is whatever the preceding
// instruction left in RAX: `mov (%rcx),%rax ; mov 0xNN(%rax),%rax ; call *cfg`
// is a virtual call at vtable byte offset NN.  Slots used below and how they
// were pinned:
//   0x240 -> CWnd::OnWndMsg        (pinned: a CWnd-derived vtable in .rdata has
//                                   WindowProc/OnWndMsg/DefWindowProc at byte
//                                   offsets 0x238/0x240/0x248)
//   0x248 -> DefWindowProc         (same vtable dump for the slot number; on a
//                                   COleControl that slot holds COleControl's
//                                   own override, ?DefWindowProcA@COleControl@@
//                                   MEAA_JI_K_J@Z at mfc140 0x1e0060, which is
//                                   `if (!m_hWnd) return 0; else tail-jmp
//                                   CWnd::DefWindowProc` -- so the bodies below
//                                   call impl__DefWindowProcW_COleControl__...,
//                                   as InternalGetText above already does)
//   0x4a8 -> COleControl::GetClientOffset  (see ClientToParent above)
//   0x4b0 -> COleControl::ParentToClient   (arity + UINT return match 0x1e4040;
//                                   0x4a8/0x4b8/0x4c0 are GetClientOffset /
//                                   GetClippingRect / CreateControlWindow, and
//                                   ParentToClient is declared between them.
//                                   COleControl is abstract -- OnDraw is pure
//                                   -- so it emits no vtable of its own to
//                                   resolve these against; this identification
//                                   is inference from the call sites, not a
//                                   vtable read.)
//   0x4d0 -> COleControl::GetEventMap      (same use as OnGetDlgCode above)
// `call 0x180289090` is CWnd::Default (the RVA map names it), reached in this
// file through impl__Default_CWnd__IEAA_JXZ.
//=============================================================================

// COleControl::OnHide hides the open frame or the control's own window, drops
// the container's in-place windows, and reports a closing open frame.
// Symbol: ?OnHide@COleControl@@MEAAJXZ
extern "C" long MS_ABI impl__OnHide_COleControl__MEAAJXZ(COleControl* pThis)
{
    if (!pThis) return S_OK;
    CWnd* window = pThis->m_bOpen ? pThis->m_pWndOpenFrame
                                  : pThis->m_pReflect ? pThis->m_pReflect : static_cast<CWnd*>(pThis);
    if (window && window->m_hWnd) ::ShowWindow(window->m_hWnd, SW_HIDE);
    ReleaseIface(&pThis->m_pInPlaceFrame);
    ReleaseIface(&pThis->m_pInPlaceDoc);
    if (pThis->m_bOpen) impl__SendAdvise_COleControl__IEAAXI_Z(pThis, 6);
    return S_OK;
}

// COleControl::OnHideToolBars() — no entry in mfc140_rva_symbols.json, but the
// ordinal join described in this file's header resolves it: mfc140u RVA 0x27d0,
// the DLL-wide `ret` that 158 exports fold onto. So the no-op below is the
// retail body, not a placeholder. (The sibling
// ?OnShowToolBars@COleControl@@UEAAXXZ is a different, non-empty function --
// mfc140u RVA 0x1e5580, which is the 0x1e34f0 that mfc140_rva_symbols.json reports
// because that map is the MBCS mfc140.dll.  Do not read 0x1e34f0 as a mfc140u
// address; it is not one.)
// Symbol: ?OnHideToolBars@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnHideToolBars_COleControl__UEAAXXZ(
    COleControl* /*pThis*/)
{
    // Documented stub: retail's base body is a bare return (mfc140u RVA 0x27d0).
}

// COleControl::OnInactiveMouseMove(LPCRECT, long, long, DWORD) — retail
// mfc140 0x1e4220:
//     CPoint pt(x, y);
//     ParentToClient(pRectBounds, &pt, FALSE);        // virtual slot 0x4b0
//     OnWndMsg(WM_MOUSEMOVE, grfKeyState,             // virtual slot 0x240
//              MAKELONG(pt.x, pt.y), NULL);
// (the retail builds `pt` as four 16-bit stores into the argument home area,
// which reassemble to exactly { LONG x; LONG y; }, and passes its address as
// the third argument of slot 0x4b0.)
// Symbol: ?OnInactiveMouseMove@COleControl@@UEAAXPEBUtagRECT@@JJK@Z
extern "C" void MS_ABI impl__OnInactiveMouseMove_COleControl__UEAAXPEBUtagRECT__JJK_Z(
    COleControl* pThis, const RECT* pRectBounds, long x, long y,
    unsigned long grfKeyState)
{
    if (!pThis) return;
    POINT pt = { x, y };
    ParentToClientLocal(pThis, pRectBounds, &pt, FALSE);
    openmfc::detail::Virtual<72>(impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z)(
        pThis, WM_MOUSEMOVE, static_cast<WPARAM>(grfKeyState),
        PackLParam(pt.x, pt.y), nullptr);
}

// COleControl::OnInactiveSetCursor(LPCRECT, long, long, DWORD, BOOL) — retail
// mfc140 0x1e4170:
//     BOOL bResult = TRUE;
//     CPoint pt(x, y);
//     UINT nHitTest = ParentToClient(pRectBounds, &pt, TRUE);  // slot 0x4b0
//     LRESULT lResult = 0;
//     OnWndMsg(WM_SETCURSOR, nHitTest, dwMouseMsg, &lResult);  // slot 0x240
//     if (fSetAlways) {
//         if (lResult == 0)
//             SetCursor(LoadCursor(NULL, IDC_ARROW));
//     } else if (lResult == 0) {
//         bResult = FALSE;
//     }
//     return bResult;
// Note the retail passes the hit-test code as WM_SETCURSOR's wParam and
// dwMouseMsg as its lParam -- not the (HWND, MAKELONG(hit, msg)) packing the
// window manager uses. That is what the binary does; it is transcribed as-is.
// Symbol: ?OnInactiveSetCursor@COleControl@@UEAAHPEBUtagRECT@@JJKH@Z
extern "C" int MS_ABI impl__OnInactiveSetCursor_COleControl__UEAAHPEBUtagRECT__JJKH_Z(
    COleControl* pThis, const RECT* pRectBounds, long x, long y,
    unsigned long dwMouseMsg, int fSetAlways)
{
    if (!pThis) return TRUE;

    int bResult = TRUE;
    POINT pt = { x, y };
    const unsigned int nHitTest =
        ParentToClientLocal(pThis, pRectBounds, &pt, TRUE);

    LRESULT lResult = 0;
    openmfc::detail::Virtual<72>(impl__OnWndMsg_CWnd__MEAAHI_K_JPEA_J_Z)(
        pThis, WM_SETCURSOR, static_cast<WPARAM>(nHitTest),
        static_cast<LPARAM>(static_cast<long>(dwMouseMsg)), &lResult);

    if (fSetAlways) {
        if (lResult == 0) {
            ::SetCursor(::LoadCursorW(nullptr, IDC_ARROW));
        }
    } else if (lResult == 0) {
        bResult = FALSE;
    }
    return bResult;
}

// Symbol: ?OnInitMenuPopup@COleControl@@IEAAXPEAVCMenu@@IH@Z
extern "C" void MS_ABI impl__OnInitMenuPopup_COleControl__IEAAXPEAVCMenu__IH_Z(COleControl* pThis, CMenu* menu, UINT, BOOL system)
{
    // Retail mfc140u RVA 0x1e21b0.
    impl__AfxCancelModes__YAXPEAUHWND_____Z(pThis->m_hWnd);
    if (system) return;
    if (!menu) impl__AfxThrowInvalidArgException__YAXXZ();
    CCmdUI state;
    state.m_pMenu = menu;
    if (impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ()->m_hTrackingMenu == menu->m_hMenu) {
        state.m_pParentMenu = menu;
    } else {
        CFrameWnd* frame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
        CMenu* parentMenu = frame ? CtlVirt<CMenu* (MS_ABI*)(CFrameWnd*)>(frame, 0xe8)(frame) : nullptr;
        if (parentMenu && parentMenu->m_hMenu) {
            int count = ::GetMenuItemCount(parentMenu->m_hMenu);
            for (int i=0; i<count; ++i) if (::GetSubMenu(parentMenu->m_hMenu, i) == menu->m_hMenu) {
                state.m_pParentMenu = impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(parentMenu->m_hMenu);
                break;
            }
        }
    }
    state.m_nIndexMax = ::GetMenuItemCount(menu->m_hMenu);
    for (state.m_nIndex=0; state.m_nIndex<state.m_nIndexMax; ++state.m_nIndex) {
        state.m_nID = ::GetMenuItemID(menu->m_hMenu, state.m_nIndex);
        if (!state.m_nID) continue;
        if (state.m_nID == UINT(-1)) {
            state.m_pSubMenu = impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(::GetSubMenu(menu->m_hMenu, state.m_nIndex));
            if (!state.m_pSubMenu) continue;
            state.m_nID = ::GetMenuItemID(state.m_pSubMenu->m_hMenu, 0);
            if (state.m_nID == 0 || state.m_nID == UINT(-1) || LOWORD(state.m_nID) == 0xffff) continue;
            state.m_bEnableChanged = FALSE;
            CtlVirt<BOOL (MS_ABI*)(COleControl*, UINT, int, void*, void*)>(pThis, 0x28)(pThis, state.m_nID, -1, &state, nullptr);
        } else {
            state.m_pSubMenu = nullptr;
            impl__DoUpdate_CCmdUI__QEAAHPEAVCCmdTarget__H_Z(&state, pThis, pThis->m_bAutoMenuEnable && state.m_nID<0xf000);
        }
    }
}

// COleControl::OnKeyDown(UINT, UINT, UINT) — retail mfc140 0x1e17b0:
//     USHORT nChar16 = (USHORT)nChar;
//     HWND hWnd = m_hWnd;                             // 0x40
//     KeyDown(&nChar16);                              // direct call 0x1e1920
//     if (m_hWnd == hWnd && nChar16 != 0)
//         DefWindowProc(WM_KEYDOWN, nChar16,          // virtual slot 0x248 =
//                       MAKELONG(nRepCnt, nFlags));   // COleControl's override
// Symbol: ?OnKeyDown@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_COleControl__IEAAXIII_Z(
    COleControl* pThis, unsigned int nChar, unsigned int nRepCnt,
    unsigned int nFlags)
{
    if (!pThis) return;
    unsigned short nChar16 = static_cast<unsigned short>(nChar);
    HWND hWnd = pThis->m_hWnd;
    impl__KeyDown_COleControl__IEAAXPEAG_Z(pThis, &nChar16);
    if (pThis->m_hWnd == hWnd && nChar16 != 0) {
        CtlDefWindowProc(pThis, WM_KEYDOWN, static_cast<WPARAM>(nChar16),
            PackLParam(static_cast<long>(nRepCnt), static_cast<long>(nFlags)));
    }
}

// COleControl::OnKeyDownEvent(USHORT nChar, USHORT nShiftState) — this export
// has no entry in mfc140_rva_symbols.json, so its own body cannot be
// disassembled. What the binary *does* show is who calls it: retail
// COleControl::KeyDown (0x1e1920) fires DISPID_KEYDOWN (-602) and then, when
// *pnChar is still non-zero, calls virtual slot 0x348 with (this, *pnChar,
// nShiftState) -- two 16-bit values, which is exactly this export's signature
// (X G G). So slot 0x348 is OnKeyDownEvent. The ordinal join described in this
// file's header confirms the rest: the export resolves to mfc140u RVA 0x27d0,
// the DLL-wide `ret` that 158 exports fold onto, so the no-op below is
// the retail body. The only prototype change was the missing `this`.
// (The KeyDown/KeyUp/OnChar comments further up this file name slots
// 0x348/0x350/0x358 as OnKeyDownEvent/OnKeyUpEvent/OnKeyPressEvent for the same
// reason; do not confuse them with ?OnKeyDown@COleControl@@IEAAXIII@Z and
// ?OnKeyUp@...@IEAAXIII@Z, the WM_KEYDOWN/WM_KEYUP handlers at 0x1e17b0 and
// 0x1e1820, which take three UINTs.)
// Symbol: ?OnKeyDownEvent@COleControl@@UEAAXGG@Z
extern "C" void MS_ABI impl__OnKeyDownEvent_COleControl__UEAAXGG_Z(
    COleControl* /*pThis*/, unsigned short /*nChar*/,
    unsigned short /*nShiftState*/)
{
    // Documented stub: retail's base callback is a bare return (mfc140u RVA 0x27d0).
}

// COleControl::OnKeyPressEvent(USHORT nChar) — no entry in
// mfc140_rva_symbols.json; same situation as OnKeyDownEvent above. Retail
// COleControl::OnChar (0x1e1a90) fires DISPID_KEYPRESS (-603) and then, when
// the character is non-zero, calls virtual slot 0x358 with (this, ch) -- one
// 16-bit value, matching this export's signature (X G). The ordinal join
// described in this file's header resolves the export to mfc140u RVA 0x27d0,
// the DLL-wide empty `ret`, so the no-op below is the retail body.
// Symbol: ?OnKeyPressEvent@COleControl@@UEAAXG@Z
extern "C" void MS_ABI impl__OnKeyPressEvent_COleControl__UEAAXG_Z(
    COleControl* /*pThis*/, unsigned short /*nChar*/)
{
    // Documented stub: retail's base callback is a bare return (mfc140u RVA 0x27d0).
}

// COleControl::OnKeyUp(UINT, UINT, UINT) — retail mfc140 0x1e1820, the mirror
// image of OnKeyDown above: KeyUp(&nChar16) (direct call 0x1e1890) and then
// DefWindowProc(WM_KEYUP, ...) under the same two guards.
// Symbol: ?OnKeyUp@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyUp_COleControl__IEAAXIII_Z(
    COleControl* pThis, unsigned int nChar, unsigned int nRepCnt,
    unsigned int nFlags)
{
    if (!pThis) return;
    unsigned short nChar16 = static_cast<unsigned short>(nChar);
    HWND hWnd = pThis->m_hWnd;
    impl__KeyUp_COleControl__IEAAXPEAG_Z(pThis, &nChar16);
    if (pThis->m_hWnd == hWnd && nChar16 != 0) {
        CtlDefWindowProc(pThis, WM_KEYUP, static_cast<WPARAM>(nChar16),
            PackLParam(static_cast<long>(nRepCnt), static_cast<long>(nFlags)));
    }
}

// COleControl::OnKeyUpEvent(USHORT nChar, USHORT nShiftState) — no entry in
// mfc140_rva_symbols.json; the mirror of OnKeyDownEvent above. Retail
// COleControl::KeyUp (0x1e1890) is KeyDown's mirror image and reaches it
// through virtual slot 0x350. The ordinal join described in this file's header
// resolves the export to mfc140u RVA 0x27d0, the DLL-wide empty `ret`, so the
// no-op below is the retail body.
// Symbol: ?OnKeyUpEvent@COleControl@@UEAAXGG@Z
extern "C" void MS_ABI impl__OnKeyUpEvent_COleControl__UEAAXGG_Z(
    COleControl* /*pThis*/, unsigned short /*nChar*/,
    unsigned short /*nShiftState*/)
{
    // Documented stub: retail's base callback is a bare return (mfc140u RVA 0x27d0).
}

// COleControl::OnKillFocus(CWnd*) — retail mfc140 0x1e0780:
//     Default();                                      // 0x180289090
//     if (m_pControlSite != NULL)                     // 0x1e8
//         m_pControlSite->OnFocus(FALSE);             // vtable slot 8 (+0x40)
// Slot 8 of IOleControlSite is OnFocus(BOOL) (QueryInterface/AddRef/Release,
// OnControlInfoChanged, LockInPlaceActive, GetExtendedControl, TransformCoords,
// TranslateAccelerator, OnFocus), and the retail passes 0 in EDX.
// Symbol: ?OnKillFocus@COleControl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_COleControl__IEAAXPEAVCWnd___Z(
    COleControl* pThis, CWnd* /*pNewWnd*/)
{
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    void* pSite = pThis->m_pControlSite;
    if (pSite != nullptr) {
        void** vft = *static_cast<void***>(pSite);
        auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*, BOOL)>(vft[8]);
        fn(pSite, FALSE);
    }
}

// COleControl::OnLButtonDblClk(UINT, CPoint) — retail mfc140 0x1e2060:
//     HWND hWnd = m_hWnd;
//     ButtonDblClk(1, nFlags, point);                 // direct call 0x1e1ef0
//     if (m_hWnd == hWnd) Default();
// Note it calls ButtonDblClk directly, not the virtual OnButtonDblClk (0x1e2290).
// Symbol: ?OnLButtonDblClk@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    HWND hWnd = pThis->m_hWnd;
    impl__ButtonDblClk_COleControl__IEAAXGIVCPoint___Z(pThis, 1, nFlags, pt);
    if (pThis->m_hWnd == hWnd) {
        (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    }
}

// COleControl::OnLButtonDown(UINT, CPoint) — retail mfc140 0x1e2020 is a bare
// argument shuffle and tail jump: OnButtonDown(1, nFlags, point) at 0x1e21a0.
// Symbol: ?OnLButtonDown@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(pThis, 1, nFlags, pt);
}

// COleControl::OnLButtonUp(UINT, CPoint) — retail mfc140 0x1e2040 tail-jumps to
// OnButtonUp(1, nFlags, point) at 0x1e21f0.
// Symbol: ?OnLButtonUp@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(pThis, 1, nFlags, pt);
}

// COleControl::OnMButtonDblClk(UINT, CPoint) — retail mfc140 0x1e20e0, the same
// body as OnLButtonDblClk with the button code 4 instead of 1.
// Symbol: ?OnMButtonDblClk@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMButtonDblClk_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    HWND hWnd = pThis->m_hWnd;
    impl__ButtonDblClk_COleControl__IEAAXGIVCPoint___Z(pThis, 4, nFlags, pt);
    if (pThis->m_hWnd == hWnd) {
        (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    }
}

// COleControl::OnMButtonDown(UINT, CPoint) — retail mfc140 0x1e20a0 tail-jumps
// to OnButtonDown(4, nFlags, point).
// Symbol: ?OnMButtonDown@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMButtonDown_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(pThis, 4, nFlags, pt);
}

// COleControl::OnMButtonUp(UINT, CPoint) — retail mfc140 0x1e20c0 tail-jumps to
// OnButtonUp(4, nFlags, point).
// Symbol: ?OnMButtonUp@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMButtonUp_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(pThis, 4, nFlags, pt);
}

// COleControl::OnMenuSelect(UINT, UINT, HMENU) — retail mfc140 0x1e02c0:
//     if (nFlags == 0xFFFF) {                      // menu closed
//         m_nIDTracking = 0xE001;                  // AFX_IDS_IDLEMESSAGE
//         SendMessage(m_hWnd, 0x0362 /*WM_SETMESSAGESTRING*/, 0xE001, 0);
//     } else if (nItemID == 0 || (nFlags & 0x870) != 0) {
//         m_nIDTracking = 0;                       // popup/separator/break
//     } else if ((UINT)(nItemID - 0xF000) <= 0x1EF) {
//         m_nIDTracking = ((nItemID - 0xF000) >> 4) + 0xEF00;   // SC_* command
//     } else if (nItemID >= 0xFF00) {
//         m_nIDTracking = 0xEF1F;
//     } else {
//         m_nIDTracking = nItemID;
//     }
//     if (m_nIDTracking != m_nIDLastMessage) {      // 0x158 vs 0x15c
//         if (CWnd::FromHandle(GetParent(m_hWnd)) != NULL)
//             PostMessage(m_hWnd, 0, 0, 0);         // message id 0 (WM_NULL)
//     }
// The trailing post really does use message 0 in the binary (`xor %edx,%edx`
// immediately before the PostMessage import); it is transcribed unchanged.
// The binary carries only the numbers; `WM_SETMESSAGESTRING` (0x0362) and
// `AFX_IDS_IDLEMESSAGE` (0xE001) are MFC's names for them and are written here
// as annotations, not as anything read out of the DLL.
// Symbol: ?OnMenuSelect@COleControl@@IEAAXIIPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__OnMenuSelect_COleControl__IEAAXIIPEAUHMENU_____Z(
    COleControl* pThis, unsigned int nItemID, unsigned int nFlags,
    HMENU /*hSysMenu*/)
{
    if (!pThis) return;

    if (nFlags == 0xFFFFu) {
        pThis->m_nIDTracking = 0xE001u;   // AFX_IDS_IDLEMESSAGE
        ::SendMessageW(pThis->m_hWnd, 0x0362 /*WM_SETMESSAGESTRING*/,
                       static_cast<WPARAM>(0xE001u), 0);
    } else if (nItemID == 0 || (nFlags & 0x870u) != 0) {
        pThis->m_nIDTracking = 0;
    } else if (static_cast<unsigned int>(nItemID - 0xF000u) <= 0x1EFu) {
        pThis->m_nIDTracking = ((nItemID - 0xF000u) >> 4) + 0xEF00u;
    } else if (nItemID >= 0xFF00u) {
        pThis->m_nIDTracking = 0xEF1Fu;
    } else {
        pThis->m_nIDTracking = nItemID;
    }

    if (pThis->m_nIDTracking != pThis->m_nIDLastMessage) {
        if (impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(
                ::GetParent(pThis->m_hWnd)) != nullptr) {
            ::PostMessageW(pThis->m_hWnd, 0, 0, 0);
        }
    }
}

// COleControl::OnMouseActivate(CWnd*, UINT, UINT) — retail mfc140 0x1dfcc0:
//     DWORD w = <bitfield word at 0x160>;
//     if ((w & 0xC00) == 0x400)            // m_bInPlaceActive && !m_bUIActive
//         <0x160> = w | (1 << 12);         // m_bPendingUIActivation = TRUE
//     return (int)Default();               // tail jmp 0x180289090
// Symbol: ?OnMouseActivate@COleControl@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_COleControl__IEAAHPEAVCWnd__II_Z(
    COleControl* pThis, CWnd* /*pDesktopWnd*/, unsigned int /*nHitTest*/,
    unsigned int /*message*/)
{
    if (!pThis) return 0;
    if (pThis->m_bInPlaceActive && !pThis->m_bUIActive) {
        pThis->m_bPendingUIActivation = 1;
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis)));
}

// COleControl::OnMouseMove(UINT, CPoint) — retail mfc140 0x1e1f90:
//     const AFX_EVENTMAP* pMap = GetEventMap();          // virtual slot 0x4d0
//     if (*pMap->lpStockEventMask /* +0x10 */ & 0x40) {  // stock MouseMove
//         HWND hWnd = m_hWnd;
//         short nShift = GetShiftState();                // helper 0x1e1670
//         FireEvent(DISPID_MOUSEMOVE /* -606 */, params,
//                   m_iButtonState /* bits 4-6 of 0x160 */, nShift,
//                   point.x, point.y);
//         if (m_hWnd != hWnd) return;                    // window died: no
//     }                                                  //   Default()
//     Default();
// The retail helper at 0x1e1670 is GetKeyState(VK_SHIFT/VK_CONTROL/VK_MENU)
// folded into 1|2|4, which is exactly detail::ole6impl::GetShiftState().
// Symbol: ?OnMouseMove@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int /*nFlags*/, unsigned long long pt)
{
    if (!pThis) return;

    // Deviation: the stock-event-mask gate cannot be evaluated. GetEventMap in
    // this file returns only the zeroed COleControl root map, and OpenMFC does
    // not expose a derived control's event map or mask word. The fire is made
    // unconditional, matching the
    // precedent set by KeyDown/OnClick/DoClick above; a control that declares
    // no stock MouseMove event will therefore see FireEvent called where retail
    // would have gone straight to Default().
    HWND hWnd = pThis->m_hWnd;
    if (CtlStockEvents(pThis) & kCtlEventMouseMove) pThis->FireMouseMove(static_cast<short>(pThis->m_iButtonState),
                         GetShiftState(), PtX(pt), PtY(pt));
    if (pThis->m_hWnd != hWnd) return;
    (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
}

// Symbol: ?OnMove@COleControl@@IEAAXHH@Z
extern "C" void MS_ABI impl__OnMove_COleControl__IEAAXHH_Z(
    COleControl* pThis, int /*x*/, int /*y*/)
{
    if (pThis && CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis))
        (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// COleControl::OnNcCalcSize leaves room for the UI-active border around the
// client area.
// Symbol: ?OnNcCalcSize@COleControl@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_COleControl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    COleControl* pThis, int /*bCalcValidRects*/, void* lpncsp)
{
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
    if (pThis->m_bOpen || !pThis->m_pRectTracker || !lpncsp) return;
    CtlUpdateTrackerRect(pThis);
    const int border = 1 - static_cast<CtlControlTracker*>(pThis->m_pRectTracker)->view.handles;
    ::InflateRect(&static_cast<NCCALCSIZE_PARAMS*>(lpncsp)->rgrc[0], border, border);
}

// COleControl::OnNcCreate(LPCREATESTRUCT) — retail mfc140 0x1dfaa0:
//     if (m_pReflect != NULL)                        // 0x150
//         *(COleControl**)((BYTE*)m_pReflect + 0xE8) = this;
//     return (BOOL)Default();                        // tail jmp 0x180289090
// Offset 0xE8 is the first member past CWnd in the reflector window, i.e.
// CReflectorWnd's back-pointer to the control -- the slot
// ?SetControl@CReflectorWnd@@QEAAXPEAVCOleControl@@@Z writes. OpenMFC keeps
// that back-pointer in a side table (core/window/CReflectorWnd.cpp) instead of
// at +0xE8, so the store is routed through SetControl; a raw store at +0xE8
// would corrupt the OpenMFC object. SetControl additionally clears any stale
// mapping, which the retail store does not do.
// Symbol: ?OnNcCreate@COleControl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_COleControl__IEAAHPEAUtagCREATESTRUCTW___Z(
    COleControl* pThis, void* /*lpcs*/)
{
    if (!pThis) return 0;
    if (pThis->m_pReflect != nullptr) {
        impl__SetControl_CReflectorWnd__QEAAXPEAVCOleControl___Z(
            pThis->m_pReflect, pThis);
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis)));
}

// COleControl::OnNcHitTest(CPoint) - retail mfc140u 0x1f58e0, transcribed:
//     if (m_bOpen) return Default();                     // bit 13 of 0x160
//     CRectTracker* pT = m_pRectTracker;                 // 0x118
//     if (pT == NULL) return Default();
//     if (!(pT->m_nStyle & 0x18)) return Default();      // resizeInside|Outside
//     LRESULT lr = Default();
//     if ((ULONG_PTR)(lr - 4) <= 3 && lr != 5) return lr;   // the retail test is
//         // `lea rcx,[rax-4] ; test rcx,-4 ; jne continue ; cmp rax,5 ; jne ret`
//     CPoint ptClient = point; ScreenToClient(m_hWnd, &ptClient);
//     RECT rc = {0,0,0,0};
//     GetClientRect(&rc);                                // virtual slot 0x2d8
//     if (PtInRect(&rc, ptClient)) return HTCLIENT;      // 1
//     ::GetWindowRect(m_hWnd, &rc);                      // NOTE: window, not client
//     int d = pT->m_nHandleSize - 1;
//     ::InflateRect(&rc, -d, -d);
//     if (PtInRect(&rc, point)) return HTBORDER;         // 18; the ORIGINAL
//         // screen-coordinate point, which matches rc now being a screen rect
//     return pT->HitTest(ptClient) != -1 ? HTBORDER : HTNOWHERE;   // 18 : 0
//         // (`inc eax ; neg eax ; sbb rax,rax ; and eax,0x12`)
// Slot 0x2d8 is COleControl::GetClientRect(LPRECT) const: afxctl.h declares
// GetClientRect, DoPropExchange, OnResetState, OnDraw, OnDrawMetafile in that
// order and the retail slots 0x2d8/0x2e0/0x2e8/0x2f0/0x2f8 match one-for-one
// (0x2f0 = OnDraw and 0x2f8 = OnDrawMetafile are already relied on by
// DrawContent/DrawMetafile above).  OpenMFC's COleControl does not declare
// GetClientRect virtual, so the base implementation in this file is called
// directly -- a derived override is not seen.
// Symbol: ?OnNcHitTest@COleControl@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_COleControl__IEAA_JVCPoint___Z(
    COleControl* pThis, unsigned long long point)
{
    if (!pThis) return 0;
    const TrackerView* pT = static_cast<const TrackerView*>(pThis->m_pRectTracker);
    if (pThis->m_bOpen || pT == nullptr || (pT->m_nStyle & kTrackerResizeMask) == 0)
        return impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));

    __int64 lr = impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    if ((unsigned long long)(lr - 4) <= 3 && lr != 5)
        return lr;

    POINT ptClient = { (LONG)(unsigned int)(point & 0xFFFFFFFFull),
                       (LONG)(unsigned int)(point >> 32) };
    ::ScreenToClient(pThis->m_hWnd, &ptClient);

    RECT rc = { 0, 0, 0, 0 };
    openmfc::detail::Virtual<91>(impl__GetClientRect_COleControl__UEBAXPEAUtagRECT___Z)(pThis, &rc);
    if (::PtInRect(&rc, ptClient)) return HTCLIENT;

    ::GetWindowRect(pThis->m_hWnd, &rc);
    const int d = pT->m_nHandleSize - 1;
    ::InflateRect(&rc, -d, -d);
    POINT ptScreen = { (LONG)(unsigned int)(point & 0xFFFFFFFFull),
                       (LONG)(unsigned int)(point >> 32) };
    if (::PtInRect(&rc, ptScreen)) return HTBORDER;

    const unsigned long long ptClientPacked =
        ((unsigned long long)(unsigned int)ptClient.y << 32) |
        (unsigned long long)(unsigned int)ptClient.x;
    return impl__HitTest_CRectTracker__QEBAHVCPoint___Z(pT, ptClientPacked) != -1
               ? HTBORDER : HTNOWHERE;
}

// Symbol: ?OnNcLButtonDown@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcLButtonDown_COleControl__IEAAXIVCPoint___Z(COleControl* pThis, UINT hit, unsigned long long packed)
{
    // Retail mfc140u RVA 0x1f5a20.
    auto* tracker = reinterpret_cast<CtlTrackerView*>(pThis->m_pRectTracker);
    if (pThis->m_bOpen || !tracker || !(tracker->style & 0x18) || (hit-6u)<=1) {
        impl__Default_CWnd__IEAA_JXZ(pThis);
        return;
    }
    POINT point = {PtX(packed), PtY(packed)};
    ::ScreenToClient(pThis->m_hWnd, &point);
    RECT original = tracker->rect;
    CWnd* window = pThis->m_pReflect ? pThis->m_pReflect : pThis;
    CWnd* parent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(window->m_hWnd));
    unsigned long long local;
    std::memcpy(&local, &point, sizeof(local));
    if (!impl__Track_CRectTracker__QEAAHPEAVCWnd__VCPoint__H0_Z(tracker, pThis, local, FALSE, parent)) return;
    tracker = reinterpret_cast<CtlTrackerView*>(pThis->m_pRectTracker);
    if (::EqualRect(&original, &tracker->rect)) return;
    RECT changed = tracker->rect;
    ::OffsetRect(&tracker->rect, -tracker->rect.left, -tracker->rect.top);
    window = pThis->m_pReflect ? pThis->m_pReflect : pThis;
    parent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(window->m_hWnd));
    RECT windowRect{}, parentRect{};
    ::GetWindowRect(window->m_hWnd, &windowRect);
    ::GetClientRect(parent->m_hWnd, &parentRect);
    ::MapWindowPoints(parent->m_hWnd, nullptr, reinterpret_cast<POINT*>(&parentRect), 2);
    int borderX = ::GetSystemMetrics(SM_CXBORDER) * pThis->m_sBorderStyle;
    int borderY = ::GetSystemMetrics(SM_CYBORDER) * pThis->m_sBorderStyle;
    tracker = reinterpret_cast<CtlTrackerView*>(pThis->m_pRectTracker);
    ::OffsetRect(&changed, tracker->handles-1-parentRect.left+borderX+windowRect.left,
        tracker->handles-1-parentRect.top+borderY+windowRect.top);
    SIZE pixels = {changed.right-changed.left, changed.bottom-changed.top};
    SIZE extent = CtlPixelToHimetric(pixels.cx, pixels.cy);
    if (pThis->m_cxExtent != extent.cx || pThis->m_cyExtent != extent.cy) {
        pThis->m_bModified = TRUE;
        pThis->m_cxExtent = extent.cx; pThis->m_cyExtent = extent.cy;
    }
    void* site = pThis->m_pInPlaceSite;
    ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, const RECT*)>(site, 14)(site, &changed);
}

// COleControl::OnNcPaint() - retail mfc140u 0x1f56a0, transcribed:
//     if (m_bOpen || m_pRectTracker == NULL) { Default(); return; }
//     DWORD dwStyle = GetStyle(), dwExStyle = GetExStyle();
//     BOOL bScroll = (dwStyle & (WS_HSCROLL|WS_VSCROLL)) != 0;
//     if (bScroll) Default();
//     int d = m_pRectTracker->m_nHandleSize - 1;            // +0x24
//     CWindowDC dc(this);
//     CRect& rcT = m_pRectTracker->m_rect;                  // +0x0c
//     int dx = rcT.left - d, dy = rcT.top - d;
//     rcT.OffsetRect(-dx, -dy);                             // park it at (d,d)
//     CRect rect = rcT;
//     m_pRectTracker->Draw(&dc);                            // 0x180276120
//     rcT.OffsetRect(dx, dy);                               // put it back
//     <border helper 0x1e03a0>(&dc, &rect, dwStyle & WS_BORDER,
//                              dwExStyle & WS_EX_CLIENTEDGE);
//     if ((dwStyle & (WS_HSCROLL|WS_VSCROLL)) == (WS_HSCROLL|WS_VSCROLL)) {
//         int cx = GetSystemMetrics(SM_CXVSCROLL);
//         if (dwExStyle & WS_EX_LAYOUTRTL) rect.right = rect.left + cx;
//         else                             rect.left  = rect.right - cx;
//         rect.top = rect.bottom - GetSystemMetrics(SM_CYHSCROLL);
//         CBrush br(GetSysColor(COLOR_BTNFACE));
//         ::FillRect(dc.m_hDC, &rect, br);                  // the scrollbar corner
//     }
// Implemented.  (An earlier revision left this a stub and named CRectTracker::Draw
// as one of the blockers; that was wrong -- OpenMFC implements Draw for real at
// phase4/src/core/gdi/CRectTracker.cpp:329 and exports the thunk.  The border
// helper at 0x1e03a0 has no export, so it is transcribed as DrawTrackerBorder at
// the top of this file.)
// DEVIATIONS, all of them in how the two stack objects are obtained:
//  * retail builds a stack CWindowDC; OpenMFC's CWindowDC constructor thunk
//    (core/gdi/CWindowDC.cpp) installs no vtable pointer, so ::GetWindowDC +
//    CDC::FromHandle + ::ReleaseDC is used instead.  That is observationally the
//    same DC; it just also parks a temp CDC in the handle map until the next
//    AfxUnlockTempMaps.
//  * retail builds a stack CBrush; a raw ::CreateSolidBrush/::DeleteObject pair
//    is used here for the same reason.
//  * retail does not null-check the DC.  This body returns without painting when
//    ::GetWindowDC fails, rather than passing NULL down to DrawEdge/FillRect.
// Symbol: ?OnNcPaint@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_COleControl__IEAAXXZ(COleControl* pThis)
{
    if (!pThis) return;

    TrackerView* pT = static_cast<TrackerView*>(pThis->m_pRectTracker);
    if (pThis->m_bOpen || pT == nullptr) {
        (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
        return;
    }

    const DWORD dwStyle   = (DWORD)::GetWindowLongW(pThis->m_hWnd, GWL_STYLE);
    const DWORD dwExStyle = (DWORD)::GetWindowLongW(pThis->m_hWnd, GWL_EXSTYLE);
    const DWORD dwScroll  = dwStyle & (WS_HSCROLL | WS_VSCROLL);
    if (dwScroll != 0)
        (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));

    const int d = pT->m_nHandleSize - 1;

    HDC hDC = ::GetWindowDC(pThis->m_hWnd);
    if (hDC == nullptr) return;

    // Park the tracker rect at (d,d), draw it, then put it back exactly where it
    // was -- retail mutates the member in place and restores it the same way.
    const int dx = pT->m_rect.left - d;
    const int dy = pT->m_rect.top  - d;
    ::OffsetRect(&pT->m_rect, -dx, -dy);
    RECT rect = pT->m_rect;
    if (CDC* pDC = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(hDC))
        impl__Draw_CRectTracker__QEBAXPEAVCDC___Z(pT, pDC);
    ::OffsetRect(&pT->m_rect, dx, dy);

    DrawTrackerBorder(hDC, &rect, (int)(dwStyle & WS_BORDER),
                      (int)(dwExStyle & WS_EX_CLIENTEDGE));

    if (dwScroll == (WS_HSCROLL | WS_VSCROLL)) {
        const int cx = ::GetSystemMetrics(SM_CXVSCROLL);
        if (dwExStyle & WS_EX_LAYOUTRTL) rect.right = rect.left + cx;
        else                             rect.left  = rect.right - cx;
        rect.top = rect.bottom - ::GetSystemMetrics(SM_CYHSCROLL);
        if (HBRUSH hbr = ::CreateSolidBrush(::GetSysColor(COLOR_BTNFACE))) {
            ::FillRect(hDC, &rect, hbr);
            ::DeleteObject(hbr);
        }
    }

    ::ReleaseDC(pThis->m_hWnd, hDC);
}

// COleControl::OnOcmCtlColor*(WPARAM, LPARAM) - seven ICF-distinct one-liners at
// retail mfc140u 0x1e28d0/0x1e28f0/0x1e2910/0x1e2930/0x1e2950/0x1e2970/0x1e2990.
// Each is the same five instructions:
//     mov rcx,[rcx+0x40]       ; m_hWnd
//     mov r9,r8 ; mov r8,rdx   ; shuffle wParam/lParam up one slot
//     mov edx,<WM_CTLCOLOR*>
//     jmp  qword ptr [DefWindowProcW]    ; USER32 import at 0x2c7350
// i.e. `return ::DefWindowProcW(m_hWnd, WM_CTLCOLORxxx, wParam, lParam);`
// The tail-jump target is the USER32 IAT slot 0x2c7350, and objdump -p on
// mfc140u names that slot DefWindowProcW -- NOT SendMessageW, which lives at
// 0x2c7120.  (An earlier revision of this comment and of the seven bodies below
// said SendMessageW; that was a misread of the import table.  It matters: these
// handlers run on the control's OWN window, so ::SendMessageW(m_hWnd, ...) would
// re-enter the control's window procedure instead of reaching the default one.)
// The message numbers are the immediates the seven bodies load, in this order:
//   MSGBOX 0x132, EDIT 0x133, LISTBOX 0x134, BTN 0x135, DLG 0x136,
//   SCROLLBAR 0x137, STATIC 0x138.
// These are the WM_OCM_* reflections: the container sends OCM_CTLCOLORxxx to the
// control, and the control hands the plain WM_CTLCOLORxxx straight to the
// default window procedure of its (usually superclassed) window.
// Symbol: ?OnOcmCtlColorBtn@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorBtn_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;
    return (__int64)::DefWindowProcW(pThis->m_hWnd, WM_CTLCOLORBTN,
                                     (WPARAM)wParam, (LPARAM)lParam);
}

// Symbol: ?OnOcmCtlColorDlg@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorDlg_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;
    return (__int64)::DefWindowProcW(pThis->m_hWnd, WM_CTLCOLORDLG,
                                     (WPARAM)wParam, (LPARAM)lParam);
}

// Symbol: ?OnOcmCtlColorEdit@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorEdit_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;
    return (__int64)::DefWindowProcW(pThis->m_hWnd, WM_CTLCOLOREDIT,
                                     (WPARAM)wParam, (LPARAM)lParam);
}

// Symbol: ?OnOcmCtlColorListBox@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorListBox_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;
    return (__int64)::DefWindowProcW(pThis->m_hWnd, WM_CTLCOLORLISTBOX,
                                     (WPARAM)wParam, (LPARAM)lParam);
}

// Symbol: ?OnOcmCtlColorMsgBox@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorMsgBox_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;
    return (__int64)::DefWindowProcW(pThis->m_hWnd, WM_CTLCOLORMSGBOX,
                                     (WPARAM)wParam, (LPARAM)lParam);
}

// Symbol: ?OnOcmCtlColorScrollBar@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorScrollBar_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;
    return (__int64)::DefWindowProcW(pThis->m_hWnd, WM_CTLCOLORSCROLLBAR,
                                     (WPARAM)wParam, (LPARAM)lParam);
}

// Symbol: ?OnOcmCtlColorStatic@COleControl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnOcmCtlColorStatic_COleControl__IEAA_J_K_J_Z(
    COleControl* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;
    return (__int64)::DefWindowProcW(pThis->m_hWnd, WM_CTLCOLORSTATIC,
                                     (WPARAM)wParam, (LPARAM)lParam);
}

// Symbol: ?OnOpen@COleControl@@MEAAJHPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__OnOpen_COleControl__MEAAJHPEAUtagMSG___Z(COleControl* pThis, int tryInPlace, MSG* message)
{
    // Retail mfc140u RVA 0x1e0e10.
    if (!pThis->m_bOpen) {
        if (tryInPlace && CtlVirt<HRESULT (MS_ABI*)(COleControl*, BOOL, MSG*)>(pThis, 0x508)(pThis, tryInPlace, message) >= 0) return S_OK;
        if (pThis->m_bInPlaceActive) CtlDeactivate(pThis);
        pThis->m_bOpen = TRUE;
        if (!pThis->m_pWndOpenFrame) {
            pThis->m_pWndOpenFrame = reinterpret_cast<CWnd*>(CtlVirt<void* (MS_ABI*)(COleControl*)>(pThis, 0x4e8)(pThis));
            if (!pThis->m_pWndOpenFrame) return E_FAIL;
            SIZE pixels = CtlHimetricToPixel(pThis->m_cxExtent, pThis->m_cyExtent);
            CtlVirt<void (MS_ABI*)(COleControl*, int, int)>(pThis, 0x4f0)(pThis, pixels.cx, pixels.cy);
            CRect bounds(0,0,0,0);
            ::GetClientRect(pThis->m_pWndOpenFrame->m_hWnd, reinterpret_cast<RECT*>(&bounds));
            if (!CtlVirt<BOOL (MS_ABI*)(COleControl*, HWND, const CRect&, const RECT*)>(pThis, 0x4c0)(
                pThis, pThis->m_pWndOpenFrame->m_hWnd, bounds, reinterpret_cast<const RECT*>(&bounds))) return E_FAIL;
        }
    }
    impl__ShowWindow_CWnd__QEAAHH_Z(pThis->m_pWndOpenFrame, SW_SHOW);
    impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::SetActiveWindow(pThis->m_pWndOpenFrame->m_hWnd));
    impl__SendAdvise_COleControl__IEAAXI_Z(pThis, 5);
    return S_OK;
}

// COleControl::OnPaint(CDC*) - retail mfc140u 0x1e1470, transcribed:
//     if (m_bNoRedraw) {                                 // bit 23 of 0x160
//         ::ValidateRect(m_hWnd, NULL); m_bNoRedraw = FALSE; return;
//     }
//     AfxLockTempMaps();
//     ::GetWindowRect(m_hWnd, &m_rcBounds);              // the member, in place
//         // NOTE: the WINDOW rect, not the client rect.  The call at 0x1e14d5
//         // goes through the USER32 IAT slot 0x2c6c08, which objdump -p names
//         // GetWindowRect; GetClientRect is a different slot, 0x2c7330 (retail
//         // uses that one three instructions into OnOpen, so both appear in this
//         // file).  It has to be the window rect: the InflateRect below then
//         // shrinks it by the tracker handle size to strip the tracker border.
//     ::OffsetRect(&m_rcBounds, -m_rcBounds.left, -m_rcBounds.top);
//     if (!m_bOpen && m_pRectTracker != NULL) {
//         int d = 1 - m_pRectTracker->m_nHandleSize;     // +0x24
//         ::InflateRect(&m_rcBounds, d, d);
//     }
//     CRect rcClient(0,0,0,0);
//     GetClientRect(&rcClient);                          // virtual slot 0x2d8
//     if (pDC != NULL) {
//         int nSave = pDC->SaveDC();                     // CDC vtable +0x48
//         OnDraw(pDC, rcClient, rcClient);               // virtual slot 0x2f0
//         pDC->RestoreDC(nSave);                         // CDC vtable +0x50
//         // (retail dispatches SaveDC/RestoreDC virtually; the code below calls
//         //  the CDC export thunks non-virtually, so a CDC-derived override is
//         //  not seen.  OnDraw *is* dispatched virtually -- OpenMFC's COleControl
//         //  declares it -- so a derived control's OnDraw does run.)
//     } else {
//         CPaintDC dc(this);
//         CRect rcInvalid; ::CopyRect(&rcInvalid, &dc.m_ps.rcPaint);
//         OnDraw(&dc, rcClient, rcInvalid);
//     }
//     AfxUnlockTempMaps(TRUE);
// DEVIATION in the pDC == NULL branch: retail builds a stack CPaintDC.  OpenMFC's
// CPaintDC constructor thunk (core/gdi/CPaintDC.cpp) does not install a vtable
// pointer, so a CPaintDC built on raw storage here would be handed to a derived
// OnDraw with a null vptr.  BeginPaint/EndPaint are called directly instead and
// the DC is wrapped with CDC::FromHandle, which yields a properly constructed
// CDC from the handle map.  The rectangles passed to OnDraw are the same ones
// retail passes (client rect, and the PAINTSTRUCT's rcPaint as rcInvalid).
// Second, smaller deviation: that branch is skipped entirely when m_hWnd is
// NULL, because BeginPaint on a null window would fail and leave an unbalanced
// EndPaint; retail's CPaintDC constructor asserts on that case instead.
// Symbol: ?OnPaint@COleControl@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnPaint_COleControl__IEAAXPEAVCDC___Z(
    COleControl* pThis, CDC* pDC)
{
    if (!pThis) return;

    if (pThis->m_bNoRedraw) {
        ::ValidateRect(pThis->m_hWnd, nullptr);
        pThis->m_bNoRedraw = 0;
        return;
    }

    impl__AfxLockTempMaps__YAXXZ();

    ::GetWindowRect(pThis->m_hWnd, pThis->m_rcBounds);
    ::OffsetRect(pThis->m_rcBounds, -pThis->m_rcBounds.left, -pThis->m_rcBounds.top);
    if (!pThis->m_bOpen && pThis->m_pRectTracker != nullptr) {
        const TrackerView* pT = static_cast<const TrackerView*>(pThis->m_pRectTracker);
        const int d = 1 - pT->m_nHandleSize;
        ::InflateRect(pThis->m_rcBounds, d, d);
    }

    CRect rcClient(0, 0, 0, 0);
    openmfc::detail::Virtual<91>(impl__GetClientRect_COleControl__UEBAXPEAUtagRECT___Z)(pThis, rcClient);

    if (pDC != nullptr) {
        const int nSave = impl__SaveDC_CDC__QEAAHXZ(pDC);
        CtlDraw(pThis, pDC, rcClient, rcClient);
        (void)impl__RestoreDC_CDC__QEAAHH_Z(pDC, nSave);
    } else if (pThis->m_hWnd != nullptr) {
        PAINTSTRUCT ps;
        ::memset(&ps, 0, sizeof(ps));
        HDC hDC = ::BeginPaint(pThis->m_hWnd, &ps);
        if (hDC != nullptr) {
            CDC* pPaintDC = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(hDC);
            if (pPaintDC != nullptr) {
                CRect rcInvalid(ps.rcPaint);
                CtlDraw(pThis, pPaintDC, rcClient, rcInvalid);
            }
            ::EndPaint(pThis->m_hWnd, &ps);
        }
    }

    (void)impl__AfxUnlockTempMaps__YAHH_Z(TRUE);
}

// COleControl::OnQueryHitPoint(DWORD, LPCRECT, POINT, LONG, DWORD*) and
// COleControl::OnQueryHitRect(DWORD, LPCRECT, LPCRECT, LONG, DWORD*) are one
// ICF-folded body at retail mfc140u 0x1f5db0 (the two exports resolve to the
// same RVA), which is:
//     mov ecx,1 ; cmp edx,ecx ; jne .no
//     mov rax,[rsp+0x30] ; mov dword ptr [rax],3 ; jmp .ret
//   .no: xor ecx,ecx
//   .ret: mov eax,ecx ; ret
// i.e. `if (dwAspect != DVASPECT_CONTENT) return FALSE;
//       *pHitResult = HITRESULT_HIT; return TRUE;` -- the bounds rect, the
// location and lCloseHint are all ignored, and pHitResult is written without a
// null check.  The two functions fold because they take the same six argument
// slots and neither reads the third one.
// Deviation: the two bodies below DO null-check pHitResult before writing, in
// line with the defensive style of the rest of this file.  Retail would fault.
// Symbol: ?OnQueryHitPoint@COleControl@@UEAAHKPEBUtagRECT@@UtagPOINT@@JPEAK@Z
extern "C" int MS_ABI impl__OnQueryHitPoint_COleControl__UEAAHKPEBUtagRECT__UtagPOINT__JPEAK_Z(
    COleControl* /*pThis*/, unsigned long dwAspect, const RECT* /*pRectBounds*/,
    unsigned long long /*ptlLoc*/, long /*lCloseHint*/, unsigned long* pHitResult)
{
    if (dwAspect != DVASPECT_CONTENT) return FALSE;
    if (pHitResult) *pHitResult = HITRESULT_HIT;
    return TRUE;
}

// Symbol: ?OnQueryHitRect@COleControl@@UEAAHKPEBUtagRECT@@0JPEAK@Z
extern "C" int MS_ABI impl__OnQueryHitRect_COleControl__UEAAHKPEBUtagRECT__0JPEAK_Z(
    COleControl* /*pThis*/, unsigned long dwAspect, const RECT* /*pRectBounds*/,
    const RECT* /*prcLoc*/, long /*lCloseHint*/, unsigned long* pHitResult)
{
    if (dwAspect != DVASPECT_CONTENT) return FALSE;
    if (pHitResult) *pHitResult = HITRESULT_HIT;
    return TRUE;
}

// COleControl::OnRButtonDblClk(UINT, CPoint) - retail mfc140u 0x1e4240, the same
// body as OnLButtonDblClk/OnMButtonDblClk above with the button code 2:
//     HWND hWnd = m_hWnd;
//     ButtonDblClk(2, nFlags, point);          // direct call 0x1e3fd0
//     if (m_hWnd == hWnd) Default();
// Symbol: ?OnRButtonDblClk@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDblClk_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    HWND hWnd = pThis->m_hWnd;
    impl__ButtonDblClk_COleControl__IEAAXGIVCPoint___Z(pThis, 2, nFlags, pt);
    if (pThis->m_hWnd == hWnd) {
        (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
    }
}

// COleControl::OnRButtonDown(UINT, CPoint) - retail mfc140u 0x1e4200 is a bare
// argument shuffle and tail jump to OnButtonDown(2, nFlags, point) at 0x1e4280.
// Note it does NOT carry the m_hWnd/Default() tail that OnRButtonDblClk has.
// Symbol: ?OnRButtonDown@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDown_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    impl__OnButtonDown_COleControl__IEAAXGIVCPoint___Z(pThis, 2, nFlags, pt);
}

// COleControl::OnRButtonUp(UINT, CPoint) - retail mfc140u 0x1e4220 tail-jumps to
// OnButtonUp(2, nFlags, point) at 0x1e42d0.
// Symbol: ?OnRButtonUp@COleControl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonUp_COleControl__IEAAXIVCPoint___Z(
    COleControl* pThis, unsigned int nFlags, unsigned long long pt)
{
    if (!pThis) return;
    impl__OnButtonUp_COleControl__IEAAXGIVCPoint___Z(pThis, 2, nFlags, pt);
}

// COleControl::OnReflectorDestroyed() — retail mfc140u RVA 0x1e0aa0 stores
// NULL at this+0x150, which is m_pReflect in afxole.h.
// Symbol: ?OnReflectorDestroyed@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__OnReflectorDestroyed_COleControl__MEAAXXZ(
    COleControl* pThis)
{
    if (pThis) pThis->m_pReflect = nullptr;
}

// COleControl::OnRenderData — retail mfc140u RVA 0x1e31c0.
// Symbol: ?OnRenderData@COleControl@@UEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__OnRenderData_COleControl__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(COleControl* control, FORMATETC* format, STGMEDIUM* medium)
{
    // Retail 0x1e31c0: only non-indexed metafile/property-set requests.
    if (!format) impl__AfxThrowInvalidArgException__YAXXZ();
    if (format->lindex != -1) return FALSE;
    if (format->cfFormat == CF_METAFILEPICT)
        return impl__GetMetafileData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(control, format, medium);
    GUID id;
    if (CtlPropertySetId(format->cfFormat, &id))
        return impl__GetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(control, format, medium, &id);
    return FALSE;
}

// These exports share the literal `xor eax,eax; ret` body at RVA 0x71e0
// (mfc140u); they return FALSE without touching their arguments.
// Symbol: ?OnRenderFileData@COleControl@@UEAAHPEAUtagFORMATETC@@PEAVCFile@@@Z
extern "C" int MS_ABI impl__OnRenderFileData_COleControl__UEAAHPEAUtagFORMATETC__PEAVCFile___Z(
    COleControl* /*pThis*/, FORMATETC* /*pFormatEtc*/, CFile* /*pFile*/)
{
    // Documented stub: retail's base body only returns FALSE (mfc140u RVA 0x71e0).
    return FALSE;
}

// Symbol: ?OnRenderGlobalData@COleControl@@UEAAHPEAUtagFORMATETC@@PEAPEAX@Z
extern "C" int MS_ABI impl__OnRenderGlobalData_COleControl__UEAAHPEAUtagFORMATETC__PEAPEAX_Z(
    COleControl* /*pThis*/, FORMATETC* /*pFormatEtc*/, HGLOBAL* /*phGlobal*/)
{
    // Documented stub: retail's base body only returns FALSE (mfc140u RVA 0x71e0).
    return FALSE;
}

// Symbol: ?OnSetCursor@COleControl@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_COleControl__IEAAHPEAVCWnd__II_Z(COleControl* pThis, CWnd* pWnd, UINT hit, UINT)
{
    // Retail mfc140u RVA 0x1f5c70.
    auto* tracker = reinterpret_cast<CtlTrackerView*>(pThis->m_pRectTracker);
    if (!pThis->m_bOpen && tracker && (tracker->style & 0x18)) {
        if (hit <= 7 && (0xd2 & (1u << hit))) {
            if (!impl__Default_CWnd__IEAA_JXZ(pThis)) ::SetCursor(::LoadCursorW(nullptr, MAKEINTRESOURCEW(0x7f00)));
        } else {
            impl__SetCursor_CRectTracker__QEBAHPEAVCWnd__I_Z(tracker, pWnd, 1);
        }
        return TRUE;
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}

extern "C" int MS_ABI impl__SetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(COleControl*, FORMATETC*, STGMEDIUM*, const GUID*);
// COleControl::OnSetData — retail mfc140u RVA 0x1e3230.
// Symbol: ?OnSetData@COleControl@@UEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" int MS_ABI impl__OnSetData_COleControl__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(COleControl* control, FORMATETC* format, STGMEDIUM* medium, BOOL release)
{
    // Retail 0x1e3230: transfer medium ownership only after a successful load.
    if (!format || !medium) impl__AfxThrowInvalidArgException__YAXXZ();
    GUID id;
    BOOL result = FALSE;
    if (CtlPropertySetId(format->cfFormat, &id))
        result = impl__SetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(control, format, medium, &id);
    if (result && release) ::ReleaseStgMedium(medium);
    return result;
}

// COleControl::OnSetFocus(CWnd*) — retail mfc140u RVA 0x1e2890 calls
// CWnd::OnSetFocus and, when m_pControlSite is non-null, invokes its vtable
// byte offset 0x40 with TRUE (IOleControlSite::OnFocus).
// Symbol: ?OnSetFocus@COleControl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_COleControl__IEAAXPEAVCWnd___Z(
    COleControl* pThis, CWnd* pOldWnd)
{
    if (!pThis) return;
    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(static_cast<CWnd*>(pThis), pOldWnd);
    void* pSite = pThis->m_pControlSite;
    if (!pSite) return;
    void** vft = *static_cast<void***>(pSite);
    auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*, BOOL)>(vft[8]);
    fn(pSite, TRUE);
}

// Symbol: ?OnSetMessageString@COleControl@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnSetMessageString_COleControl__IEAA_J_K_J_Z(COleControl* pThis, WPARAM id, LPARAM text)
{
    // Retail mfc140u RVA 0x1e2520.
    if (pThis->m_pInPlaceFrame) {
        CString prompt;
        const wchar_t* message = reinterpret_cast<const wchar_t*>(text);
        if (!message) {
            if (id) CtlVirt<void (MS_ABI*)(COleControl*, UINT, CString&)>(pThis, 0x308)(pThis, static_cast<UINT>(id), prompt);
            message = prompt.GetString();
            if (!message) message = L"";
        }
        CString copy(message);
        void* frame = pThis->m_pInPlaceFrame;
        ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, const wchar_t*)>(frame, 12)(frame, copy.GetString());
    }
    UINT previous = pThis->m_nIDLastMessage;
    pThis->m_nIDLastMessage = pThis->m_nIDTracking = static_cast<UINT>(id);
    return previous;
}

// Symbol: ?OnSetText@COleControl@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_COleControl__IEAAHPEB_W_Z(COleControl* pThis, const wchar_t* text)
{
    // Retail mfc140u RVA 0x1ee000.
    CString old = *impl__InternalGetText_COleControl__QEAAAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(pThis);
    if (text ? std::wcscmp(old.GetString(), text) == 0 : old.IsEmpty()) return 0;
    const CtlDispMap* map = CtlVirt<const CtlDispMap* (MS_ABI*)(COleControl*)>(pThis, 0x70)(pThis);
    DWORD mask = *map->stockMask;
    BOOL caption = (mask & 2) != 0;
    if (caption && !impl__BoundPropertyRequestEdit_COleControl__QEAAHJ_Z(pThis, -518)) return -1;
    BOOL stockText = (mask & 0x10) != 0;
    if (stockText && !impl__BoundPropertyRequestEdit_COleControl__QEAAHJ_Z(pThis, -517)) return -1;
    pThis->m_strText = text ? text : L"";
    pThis->m_bModified = TRUE;
    int result = 0;
    if (pThis->m_hWnd)
        result = static_cast<int>(CtlVirt<LRESULT (MS_ABI*)(COleControl*, UINT, WPARAM, LPARAM)>(pThis, 0x248)(pThis, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(text)));
    CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x380)(pThis);
    if (caption) impl__BoundPropertyChanged_COleControl__QEAAXJ_Z(pThis, -518);
    if (stockText) impl__BoundPropertyChanged_COleControl__QEAAXJ_Z(pThis, -517);
    return result;
}

// COleControl::OnShowToolBars() — retail mfc140u RVA 0x1e5580 calls through
// m_pInPlaceFrame's vtable byte offset 0x38 with a null second argument.
// The null check is defensive; retail dereferences the frame unconditionally.
// Symbol: ?OnShowToolBars@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowToolBars_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (!pThis || !pThis->m_pInPlaceFrame) return;
    void* pFrame = pThis->m_pInPlaceFrame;
    void** vft = *static_cast<void***>(pFrame);
    auto* fn = reinterpret_cast<HRESULT (STDMETHODCALLTYPE*)(void*, const RECT*)>(vft[7]);
    fn(pFrame, nullptr);
}

// OnShowWindow and OnSize share the retail mfc140u body at RVA 0x1e2180:
// it calls virtual IsSubclassedControl (slot 0x468), then CWnd::Default if
// true. OpenMFC omits that COleControl virtual, so use the retail base test
// reproduced above (derived IsSubclassedControl overrides are not honored) and
// avoid indexing the incompatible COleControl vtable. Message arguments unused.
// Symbol: ?OnShowWindow@COleControl@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_COleControl__IEAAXHI_Z(
    COleControl* pThis, BOOL /*bShow*/, UINT /*nStatus*/)
{
    if (!pThis) return;
    if (CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis))
        (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
}

// Symbol: ?OnSize@COleControl@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_COleControl__IEAAXIHH_Z(
    COleControl* pThis, UINT /*nType*/, int /*cx*/, int /*cy*/)
{
    if (!pThis) return;
    if (CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0x468)(pThis))
        (void)impl__Default_CWnd__IEAA_JXZ(static_cast<CWnd*>(pThis));
}

// COleControl::OnSysKeyDown() — retail mfc140u RVA 0x1e37b0 calls KeyDown,
// then DefWindowProc(WM_SYSKEYDOWN, ...) only if m_hWnd stayed unchanged and
// the 16-bit character remains nonzero.
// Symbol: ?OnSysKeyDown@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnSysKeyDown_COleControl__IEAAXIII_Z(
    COleControl* pThis, UINT nChar, UINT nRepCnt, UINT nFlags)
{
    if (!pThis) return;
    unsigned short ch = static_cast<unsigned short>(nChar);
    HWND hWnd = pThis->m_hWnd;
    impl__KeyDown_COleControl__IEAAXPEAG_Z(pThis, &ch);
    if (pThis->m_hWnd == hWnd && ch != 0) {
        CtlDefWindowProc(pThis, WM_SYSKEYDOWN, static_cast<WPARAM>(ch),
            PackLParam(static_cast<long>(nRepCnt), static_cast<long>(nFlags)));
    }
}

// COleControl::OnSysKeyUp() mirrors the same guards and calls KeyUp before
// DefWindowProc(WM_SYSKEYUP, ...), as disassembled at mfc140u RVA 0x1e3820.
// Symbol: ?OnSysKeyUp@COleControl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnSysKeyUp_COleControl__IEAAXIII_Z(
    COleControl* pThis, UINT nChar, UINT nRepCnt, UINT nFlags)
{
    if (!pThis) return;
    unsigned short ch = static_cast<unsigned short>(nChar);
    HWND hWnd = pThis->m_hWnd;
    impl__KeyUp_COleControl__IEAAXPEAG_Z(pThis, &ch);
    if (pThis->m_hWnd == hWnd && ch != 0) {
        CtlDefWindowProc(pThis, WM_SYSKEYUP, static_cast<WPARAM>(ch),
            PackLParam(static_cast<long>(nRepCnt), static_cast<long>(nFlags)));
    }
}

// COleControl::OnTextChanged() — retail mfc140u RVA 0x1edd40 tail-jumps to
// InvalidateControl(this, NULL, TRUE). OnAppearanceChanged is a separate entry.
// Symbol: ?OnTextChanged@COleControl@@UEAAXXZ
extern "C" void MS_ABI impl__OnTextChanged_COleControl__UEAAXXZ(
    COleControl* pThis)
{
    if (pThis)
        impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
}

// COleControl::OnWindowlessMessage() — retail mfc140u RVA 0x1e6450 converts
// packed point coordinates for WM_MOUSEFIRST..0x209 and WM_CONTEXTMENU through
// ParentToClient (vtable byte offset 0x4b0), then forwards through CWnd::OnWndMsg
// (vtable byte offset 0x240). OpenMFC omits the COleControl ParentToClient
// virtual, so the base transform is called directly here; derived overrides are
// not honored. The inherited CWnd::OnWndMsg slot remains the retail dispatch.
// Symbol: ?OnWindowlessMessage@COleControl@@UEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnWindowlessMessage_COleControl__UEAAHI_K_JPEA_J_Z(
    COleControl* pThis, UINT message, WPARAM wParam, LPARAM lParam,
    LRESULT* plResult)
{
    if (!pThis) return FALSE;
    if ((message >= 0x200u && message <= 0x209u) || message == WM_CONTEXTMENU) {
        const unsigned long long packed = static_cast<unsigned long long>(lParam);
        POINT point = {
            static_cast<short>(packed & 0xFFFFu),
            static_cast<short>((packed >> 16) & 0xFFFFu)
        };
        ParentToClientLocal(pThis,
                            reinterpret_cast<const RECT*>(&pThis->m_rcPos),
                            &point, FALSE);
        lParam = PackLParam(point.x, point.y);
    }
    void** controlVft = *reinterpret_cast<void***>(pThis);
    using OnWndMsgFn = int (MS_ABI*)(CWnd*, UINT, WPARAM, LPARAM, LRESULT*);
    auto* onWndMsg = reinterpret_cast<OnWndMsgFn>(
        controlVft[0x240 / sizeof(void*)]);
    return onWndMsg(static_cast<CWnd*>(pThis), message, wParam, lParam, plResult);
}

// COleControl::ParentToClient() — retail mfc140u RVA 0x1e60e0 gets the client
// offset, conditionally computes HTCLIENT/HTBORDER when hit testing, and always
// subtracts bounds origin plus offset from the point. The helper adds defensive
// null checks that retail does not perform.
// Symbol: ?ParentToClient@COleControl@@UEBAIPEBUtagRECT@@PEAUtagPOINT@@H@Z
extern "C" unsigned int MS_ABI impl__ParentToClient_COleControl__UEBAIPEBUtagRECT__PEAUtagPOINT__H_Z(
    const COleControl* pThis, const RECT* pRectBounds, POINT* pPoint,
    int bHitTest)
{
    if (!pThis) return 0;
    return ParentToClientLocal(pThis, pRectBounds, pPoint, bHitTest);
}

// Symbol: ?PostModalDialog@COleControl@@QEAAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__PostModalDialog_COleControl__QEAAXPEAUHWND_____Z(COleControl* pThis, HWND hWndParent)
{
    // Retail mfc140u RVA 0x1e1e20.
    if (void* frame = pThis->m_pInPlaceFrame) {
        ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, BOOL)>(frame, 13)(frame, TRUE);
        return;
    }
    HWND top = hWndParent;
    for (HWND parent; (parent = ::GetParent(top)) != nullptr;) top = parent;
    if (top) ::EnableWindow(top, TRUE);
}

// Symbol: ?PreModalDialog@COleControl@@QEAAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__PreModalDialog_COleControl__QEAAXPEAUHWND_____Z(COleControl* pThis, HWND hWndParent)
{
    // Retail mfc140u RVA 0x1e1dc0.
    if (void* frame = pThis->m_pInPlaceFrame) {
        ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, BOOL)>(frame, 13)(frame, FALSE);
        return;
    }
    HWND top = hWndParent;
    for (HWND parent; (parent = ::GetParent(top)) != nullptr;) top = parent;
    if (top) ::EnableWindow(top, FALSE);
}

// COleControl::QueryDefHandler(REFIID) — retail mfc140u 0x1e08a0:
//     IUnknown* pUnk = m_pOuterUnknown ? m_pOuterUnknown : GetInterface(&IID_IUnknown);
//     CLSID clsid; <virtual 0x300>(&clsid);                 // GetClassID
//     if (!m_pDefIUnknown &&
//         FAILED(CreateDataCache(pUnk, clsid, IID_IUnknown, &m_pDefIUnknown))) return NULL;
//     void* pv; if (SUCCEEDED(m_pDefIUnknown->QueryInterface(iid, &pv)))
//         pUnk->Release();      // aggregation: undo the outer AddRef the QI produced
//     return pv;
// Symbol: ?QueryDefHandler@COleControl@@IEAAPEAXAEBU_GUID@@@Z
extern "C" void* MS_ABI impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(
    COleControl* pThis, const GUID& iid)
{
    IUnknown* pUnk = pThis->m_pOuterUnknown;
    if (pUnk == nullptr)
        pUnk = impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &IID_IUnknown);
    CLSID clsid;
    CtlVirt<long (MS_ABI*)(COleControl*, CLSID*)>(pThis, 0x300)(pThis, &clsid);
    if (pThis->m_pDefIUnknown == nullptr &&
        ::CreateDataCache(pUnk, clsid, IID_IUnknown,
                          reinterpret_cast<void**>(&pThis->m_pDefIUnknown)) < 0)
        return nullptr;
    void* pv = nullptr;
    if (pThis->m_pDefIUnknown->QueryInterface(iid, &pv) >= 0)
        pUnk->Release();
    return pv;
}

// Symbol: ?RecreateControlWindow@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__RecreateControlWindow_COleControl__QEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u RVA 0x1e1b90.
    BOOL active = pThis->m_bInPlaceActive, ui = pThis->m_bUIActive;
    if (active) {
        CtlDeactivate(pThis);
        CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0xd0)(pThis);
        CtlVirt<HRESULT (MS_ABI*)(COleControl*, BOOL, MSG*)>(pThis, 0x508)(pThis, ui, nullptr);
        return;
    }
    CRect bounds(0,0,0,0);
    HWND parent;
    const RECT* clip = nullptr;
    if (pThis->m_bOpen) {
        CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0xd0)(pThis);
        parent = pThis->m_pWndOpenFrame->m_hWnd;
        ::GetClientRect(parent, reinterpret_cast<RECT*>(&bounds));
        clip = reinterpret_cast<const RECT*>(&bounds);
    } else {
        parent = CtlParkingWindow();
        if (!parent) return;
        CtlVirt<BOOL (MS_ABI*)(COleControl*)>(pThis, 0xd0)(pThis);
        SIZE pixels = CtlHimetricToPixel(pThis->m_cxExtent, pThis->m_cyExtent);
        bounds.right = pixels.cx; bounds.bottom = pixels.cy;
    }
    CtlVirt<BOOL (MS_ABI*)(COleControl*, HWND, const CRect&, const RECT*)>(pThis, 0x4c0)(pThis, parent, bounds, clip);
}

// Retail mfc140.dll (ANSI twin) calls InvalidateControl(NULL, TRUE), then
// calls USER32 UpdateWindow only when m_hWnd is non-null; function bodies are
// byte-identical between mfc140.dll and mfc140u.dll.
// Symbol: ?Refresh@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__Refresh_COleControl__QEAAXXZ(COleControl* pThis)
{
    if (!pThis) return;
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(pThis, nullptr, TRUE);
    if (pThis->m_hWnd) ::UpdateWindow(pThis->m_hWnd);
}

// Symbol: ?ReleaseCaches@COleControl@@IEAAXXZ
extern "C" void MS_ABI impl__ReleaseCaches_COleControl__IEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u RVA 0x1dfa80.
    CtlRelease(pThis->m_pClientSite);
    CtlRelease(pThis->m_pOleAdviseHolder);
    CtlRelease(pThis->m_pDataAdviseHolder);
    CtlRelease(pThis->m_pInPlaceSite);
    CtlRelease(pThis->m_pInPlaceFrame);
    CtlRelease(pThis->m_pInPlaceDoc);
    CtlRelease(pThis->m_pControlSite);
    CtlRelease(pThis->m_pSimpleFrameSite);
    IUnknown* outer = pThis->m_pOuterUnknown;
    if (!outer) outer = impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &IID_IUnknown);
    ::InterlockedIncrement(&pThis->m_dwRef);
    void** caches[] = {&pThis->m_pDefIPersistStorage, &pThis->m_pDefIViewObject, &pThis->m_pDefIOleCache};
    for (void** cache : caches) if (*cache) {
        outer->AddRef();
        CtlRelease(*cache);
    }
    if (auto* advise = static_cast<W4_AdviseInfo*>(pThis->m_pAdviseInfo)) {
        CtlRelease(advise->m_pAdvSink);
        impl___3_YAXPEAX_Z(pThis->m_pAdviseInfo);
        pThis->m_pAdviseInfo = nullptr;
    }
    CtlRelease(pThis->m_pDefIUnknown);
    ::InterlockedDecrement(&pThis->m_dwRef);
}

// COleControl::ReleaseDC gives a windowless DC back to the site with the
// origin it arrived with and returns the site's result.
// Symbol: ?ReleaseDC@COleControl@@QEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__ReleaseDC_COleControl__QEAAHPEAVCDC___Z(
    COleControl* pThis, CDC* pDC)
{
    if (!pThis || !pDC) return FALSE;
    if (pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless) {
        HDC hdc = static_cast<CtlWindowlessDC*>(pDC)->Restore();
        delete pDC;
        return static_cast<IOleInPlaceSiteWindowless*>(pThis->m_pInPlaceSiteWndless)->ReleaseDC(hdc);
    }
    return ::ReleaseDC(pThis->m_hWnd, pDC->m_hDC);
}

// Symbol: ?RemoveFrameLevelUI@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__RemoveFrameLevelUI_COleControl__MEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u RVA 0x1e5530.
    if (!pThis->m_pUIActiveInfo) return;
    CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x3c8)(pThis);
    auto* info = static_cast<CtlUIActiveInfo*>(pThis->m_pUIActiveInfo);
    if (info->menu) {
        void* frame = pThis->m_pInPlaceFrame;
        ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, HMENU)>(frame, 11)(frame, info->menu);
    }
}

// COleControl::ReparentControlWindow forwards its two HWND arguments to
// USER32 SetParent; the this pointer is unused. The ANSI mfc140.dll retail
// body was disassembled and its import slot resolved to USER32!SetParent; the
// campaign briefing establishes that this function body is byte-identical in
// mfc140u.dll.
// Symbol: ?ReparentControlWindow@COleControl@@UEAAXPEAUHWND__@@0@Z
extern "C" void MS_ABI impl__ReparentControlWindow_COleControl__UEAAXPEAUHWND____0_Z(
    COleControl* /*pThis*/, HWND hWnd, HWND hWndNewParent)
{
    ::SetParent(hWnd, hWndNewParent);
}

// Symbol: ?ResetStockProps@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__ResetStockProps_COleControl__QEAAXXZ(COleControl* pThis)
{
    // Retail mfc140u RVA 0x1edba0.
    const CtlDispMap* map = CtlVirt<const CtlDispMap* (MS_ABI*)(COleControl*)>(pThis, 0x70)(pThis);
    DWORD mask = *map->stockMask;
    if (mask & 0x12) {
        try { impl__SetText_COleControl__QEAAXPEB_W_Z(pThis, L""); }
        catch (CException* error) { error->Delete(); }
    }
    if (mask & 8) pThis->m_clrForeColor = impl__AmbientForeColor_COleControl__QEAAKXZ(pThis);
    if (mask & 1) pThis->m_clrBackColor = impl__AmbientBackColor_COleControl__QEAAKXZ(pThis);
    if (mask & 4) {
        IFontDisp* font = impl__AmbientFont_COleControl__QEAAPEAUIFontDisp__XZ(pThis);
        impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&pThis->m_font, nullptr, font);
        if (font) font->Release();
        CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x388)(pThis);
    }
    if (mask & 0x20) pThis->m_sBorderStyle = 0;
    if (mask & 0x40) pThis->m_bEnabled = TRUE;
    if (mask & 0x80) pThis->m_sAppearance = impl__AmbientAppearance_COleControl__QEAAFXZ(pThis);
}

// Symbol: ?ResetVersion@COleControl@@QEAAXK@Z
extern "C" void MS_ABI impl__ResetVersion_COleControl__QEAAXK_Z(
    COleControl* pThis, unsigned long dwVersion)
{
    // The retail mfc140.dll (ANSI twin) body stores the version argument at
    // this+0xf8; the briefing confirms the body is byte-identical in mfc140u.
    // The member is COleControl::m_dwVersionLoaded (include/openmfc/afxole.h:2145).
    if (pThis) pThis->m_dwVersionLoaded = dwVersion;
}

// Symbol: ?ResizeFrameWindow@COleControl@@MEAAXHH@Z
extern "C" void MS_ABI impl__ResizeFrameWindow_COleControl__MEAAXHH_Z(COleControl* pThis, int cx, int cy)
{
    // Retail mfc140u RVA 0x1e1150.
    CWnd* frame = reinterpret_cast<CWnd*>(pThis->m_pWndOpenFrame);
    if (!frame) impl__AfxThrowInvalidArgException__YAXXZ();
    impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(frame, nullptr, 0, 0, 100, 100, 0x16);
    RECT client{}, window{};
    ::GetClientRect(frame->m_hWnd, &client);
    ::GetWindowRect(frame->m_hWnd, &window);
    impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(frame, nullptr, 0, 0,
        cx + window.right - window.left - client.right + client.left,
        cy + window.bottom - window.top - client.bottom + client.top, 0x16);
}

// Retail resizes the open control window and dispatches ResizeFrameWindow.
// Symbol: ?ResizeOpenControl@COleControl@@IEAAXHH@Z
extern "C" void MS_ABI impl__ResizeOpenControl_COleControl__IEAAXHH_Z(COleControl* pThis, int cx, int cy)
{
    // Retail mfc140u 0x1e10d0: reflector (when present) precedes this HWND.
    CWnd* window = pThis->m_pReflect ? reinterpret_cast<CWnd*>(pThis->m_pReflect) : pThis;
    if (window && window->m_hWnd)
        ::SetWindowPos(window->m_hWnd, nullptr, 0, 0, cx, cy, 0x16);
    CtlVirt<void (MS_ABI*)(COleControl*, int, int)>(pThis, 0x4f0)(pThis, cx, cy);
}

// Symbol: ?SaveState@COleControl@@IEAAJPEAUIStream@@@Z
extern "C" long MS_ABI impl__SaveState_COleControl__IEAAJPEAUIStream___Z(COleControl* pThis, IStream* stream)
{
    // Retail mfc140u RVA 0x1e0ab0.
    HRESULT status = S_OK;
    try {
        COleStreamFile file(stream);
        CArchive archive(&file, CArchive::store, 4096, nullptr);
        CtlVirt<void (MS_ABI*)(COleControl*, CArchive&)>(pThis, 0x10)(pThis, archive);
    } catch (CException* error) {
        // Retail catch RVA 0x2c0af4 always reports E_FAIL.
        status = E_FAIL;
        if (error) error->Delete();
    }
    return status;
}

// Retail's windowless path translates rectangles and calls the site; that path
// is not modeled. The ordinary windowed path delegates to CWnd::ScrollWindow.
// Symbol: ?ScrollWindow@COleControl@@QEAAXHHPEBUtagRECT@@0@Z
extern "C" void MS_ABI impl__ScrollWindow_COleControl__QEAAXHHPEBUtagRECT__0_Z(
    COleControl* pThis, int dx, int dy, const RECT* lpRect,
    const RECT* lpClipRect)
{
    if (!pThis) return;
    if (pThis->m_bInPlaceActive && pThis->m_bInPlaceSiteWndless) return;
    impl__ScrollWindow_CWnd__QEAAXHHPEBUtagRECT__0_Z(
        static_cast<CWnd*>(pThis), dx, dy, lpRect, lpClipRect);
}

// Symbol: ?SelectFontObject@COleControl@@QEAAPEAVCFont@@PEAVCDC@@AEAVCFontHolder@@@Z
extern "C" CFont* MS_ABI impl__SelectFontObject_COleControl__QEAAPEAVCFont__PEAVCDC__AEAVCFontHolder___Z(COleControl* pThis, CDC* pDC, CFontHolder& font)
{
    // Retail mfc140u RVA 0x1ee550.
    return impl__Select_CFontHolder__QEAAPEAVCFont__PEAVCDC__JJ_Z(&font, pDC,
        pThis->m_rcBounds.bottom - pThis->m_rcBounds.top, pThis->m_cyExtent);
}

// Symbol: ?SelectStockFont@COleControl@@QEAAPEAVCFont@@PEAVCDC@@@Z
extern "C" CFont* MS_ABI impl__SelectStockFont_COleControl__QEAAPEAVCFont__PEAVCDC___Z(COleControl* pThis, CDC* pDC)
{
    // Retail mfc140u RVA 0x1ee520.
    return impl__Select_CFontHolder__QEAAPEAVCFont__PEAVCDC__JJ_Z(&pThis->m_font, pDC,
        pThis->m_rcBounds.bottom - pThis->m_rcBounds.top, pThis->m_cyExtent);
}

// Symbol: ?SendAdvise@COleControl@@IEAAXI@Z
extern "C" void MS_ABI impl__SendAdvise_COleControl__IEAAXI_Z(COleControl* pThis, unsigned int code)
{
    // Retail mfc140u RVA 0x1e0c10.
    switch (code) {
    case 0: if (pThis->m_pOleAdviseHolder) pThis->m_pOleAdviseHolder->SendOnSave(); break;
    case 1: if (pThis->m_pOleAdviseHolder) pThis->m_pOleAdviseHolder->SendOnClose(); break;
    case 3: if (pThis->m_bModified && pThis->m_pClientSite) pThis->m_pClientSite->SaveObject(); break;
    case 4:
        if (pThis->m_pDataAdviseHolder) pThis->m_pDataAdviseHolder->SendOnDataChange(
            reinterpret_cast<IDataObject*>(&pThis->m_xDataObject), 0, 0);
        break;
    case 5: case 6: if (pThis->m_pClientSite) pThis->m_pClientSite->OnShowWindow(code == 5); break;
    case 7: if (pThis->m_pClientSite) pThis->m_pClientSite->ShowObject(); break;
    case 8: {
        DWORD aspects, flags;
        IAdviseSink* sink;
        void* view = &pThis->m_xViewObject;
        if (ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, DWORD*, DWORD*, IAdviseSink**)>(view, 8)(view, &aspects, &flags, &sink) >= 0 && sink) {
            sink->OnViewChange(DVASPECT_CONTENT, -1);
            sink->Release();
        }
        break;
    }
    }
}

// Symbol: ?SerializeExtent@COleControl@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SerializeExtent_COleControl__QEAAXAEAVCArchive___Z(COleControl* control, CArchive* archive)
{
    // Retail mfc140u 0x1ef9e0: load requests SetExtent through IOleObject.
    if (archive->IsLoading()) {
        SIZE extent;
        *archive >> extent.cx >> extent.cy;
        if (extent.cx != control->m_cxExtent || extent.cy != control->m_cyExtent) {
            void* object = &control->m_xOleObject;
            ComSlot<HRESULT (MS_ABI*)(void*, DWORD, SIZE*)>(object, 17)(object, DVASPECT_CONTENT, &extent);
        }
    } else {
        *archive << control->m_cxExtent << control->m_cyExtent;
    }
}

// Symbol: ?SerializeStockProps@COleControl@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SerializeStockProps_COleControl__QEAAXAEAVCArchive___Z(COleControl* control, CArchive* archive)
{
    // Retail mfc140u 0x1ed300: positional format selected by the stock mask.
    const auto* map = CtlVirt<const CtlDispMap* (MS_ABI*)(COleControl*)>(control, 0x70)(control);
    const DWORD supported = *map->stockMask;
    if (archive->IsLoading()) {
        DWORD stored;
        *archive >> stored;
        if (supported & 0x12) {
            CString text;
            if (stored & 0x12) *archive >> text;
            try {
                impl__SetText_COleControl__QEAAXPEB_W_Z(control, text.GetString());
            } catch (CException* error) {
                error->Delete();
            }
        }
        if (supported & 8) {
            if (stored & 8) *archive >> control->m_clrForeColor;
            else control->m_clrForeColor = impl__AmbientForeColor_COleControl__QEAAKXZ(control);
        }
        if (supported & 1) {
            if (stored & 1) *archive >> control->m_clrBackColor;
            else control->m_clrBackColor = impl__AmbientBackColor_COleControl__QEAAKXZ(control);
        }
        if (supported & 4) {
            IFont* font = nullptr;
            if (stored & 4) {
                BYTE marker;
                *archive >> marker;
                if (marker != 0xff) {
                    CtlArchiveStream stream(archive);
                    font = OpenMfcCtlCreateFontFromStream(stream.Get(archive));
                }
            }
            if (font) {
                impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(&control->m_font, font);
            } else {
                IFontDisp* ambient = impl__AmbientFont_COleControl__QEAAPEAUIFontDisp__XZ(control);
                impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(&control->m_font, nullptr, ambient);
                if (ambient) ambient->Release();
            }
            CtlVirt<void (MS_ABI*)(COleControl*)>(control, 0x388)(control);
        }
        if (supported & 0x20) {
            if (stored & 0x20) {
                short old = control->m_sBorderStyle;
                *archive >> control->m_sBorderStyle;
                if (old != control->m_sBorderStyle) CtlToggleFrameStyle(control->m_hWnd, GWL_STYLE, WS_BORDER);
            } else control->m_sBorderStyle = 0;
        }
        if (supported & 0x40) {
            if (stored & 0x40) {
                BOOL old = control->m_bEnabled;
                *archive >> control->m_bEnabled;
                if (old != control->m_bEnabled && control->m_hWnd) ::EnableWindow(control->m_hWnd, control->m_bEnabled);
            } else control->m_bEnabled = TRUE;
        }
        if (supported & 0x80) {
            if (stored & 0x80) {
                short old = control->m_sAppearance;
                *archive >> control->m_sAppearance;
                if (old != control->m_sAppearance) CtlToggleFrameStyle(control->m_hWnd, GWL_EXSTYLE, WS_EX_CLIENTEDGE);
            } else control->m_sAppearance = impl__AmbientAppearance_COleControl__QEAAFXZ(control);
        }
    } else {
        *archive << supported;
        if (supported & 0x12) *archive << control->m_strText;
        if (supported & 8) *archive << control->m_clrForeColor;
        if (supported & 1) *archive << control->m_clrBackColor;
        if (supported & 4) {
            BOOL saved = FALSE;
            if (control->m_font.m_pFont) {
                IFontDisp* ambient = impl__AmbientFont_COleControl__QEAAPEAUIFontDisp__XZ(control);
                if (!OpenMfcCtlIsSameFont(&control->m_font, ambient)) {
                    IPersistStream* persist = nullptr;
                    if (SUCCEEDED(control->m_font.m_pFont->QueryInterface(IID_IPersistStream, reinterpret_cast<void**>(&persist)))) {
                        *archive << BYTE(0);
                        CtlArchiveStream stream(archive);
                        saved = SUCCEEDED(::OleSaveToStream(persist, stream.Get(archive)));
                        persist->Release();
                        if (!saved) impl__AfxThrowArchiveException__YAXHPEB_W_Z(1, nullptr);
                    }
                }
                if (ambient) ambient->Release();
            }
            if (!saved) *archive << BYTE(0xff);
        }
        if (supported & 0x20) *archive << control->m_sBorderStyle;
        if (supported & 0x40) *archive << control->m_bEnabled;
        if (supported & 0x80) *archive << control->m_sAppearance;
    }
}

// Symbol: ?SerializeVersion@COleControl@@QEAAKAEAVCArchive@@KH@Z
extern "C" unsigned long MS_ABI impl__SerializeVersion_COleControl__QEAAKAEAVCArchive__KH_Z(COleControl* control, CArchive* archive, unsigned long version, int convertDefault)
{
    // Retail mfc140u 0x1ef930.
    if (archive->IsLoading()) {
        *archive >> control->m_dwVersionLoaded;
        return control->m_dwVersionLoaded;
    }
    if (!convertDefault) version = control->m_dwVersionLoaded;
    *archive << version;
    return version;
}

// Symbol: ?SetFocus@COleControl@@QEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl* control)
{
    // Retail mfc140u 0x1e6690: windowless focus belongs to the site.
    if (control->m_bInPlaceActive && control->m_bInPlaceSiteWndless) {
        CWnd* previous = impl__GetFocus_COleControl__QEAAPEAVCWnd__XZ(control);
        void* site = control->m_pInPlaceSite;
        ComSlot<HRESULT (MS_ABI*)(void*, BOOL)>(site, 22)(site, TRUE);
        return previous;
    }
    return impl__SetFocus_CWnd__QEAAPEAV1_XZ(control);
}

// Symbol: ?SetInitialDataFormats@COleControl@@MEAAXXZ
extern "C" void MS_ABI impl__SetInitialDataFormats_COleControl__MEAAXXZ(COleControl* control)
{
    // Retail 0x1e3360: one metafile and one property-set GET entry,
    // followed by the two property-set SET entries, all delayed.
    auto* source = static_cast<COleControl::CControlDataSource*>(control->m_pDataSource);
    if (!source) impl__AfxThrowInvalidArgException__YAXXZ();
    FORMATETC format = {CF_METAFILEPICT, nullptr, DVASPECT_CONTENT, -1, TYMED_MFPICT};
    impl__DelayRenderData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(source, 0, &format);
    format.cfFormat = CtlPropertySetFormat(0);
    format.tymed = TYMED_ISTREAM | TYMED_ISTORAGE;
    impl__DelayRenderData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(source, 0, &format);
    impl__DelaySetData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(source, 0, &format);
    format.cfFormat = CtlPropertySetFormat(1);
    impl__DelaySetData_COleDataSource__QEAAXGPEAUtagFORMATETC___Z(source, 0, &format);
}

// Symbol: ?SetNotPermitted@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__SetNotPermitted_COleControl__QEAAXXZ(COleControl* control)
{
    // Retail mfc140u 0x1eec60.
    impl__ThrowError_COleControl__QEAAXJII_Z(control, static_cast<LONG>(0x800a0183), 0xfebe, UINT_MAX);
}

// Symbol: ?SetNotSupported@COleControl@@QEAAXXZ
extern "C" void MS_ABI impl__SetNotSupported_COleControl__QEAAXXZ(COleControl* control)
{
    // Retail mfc140u 0x1eec80.
    impl__ThrowError_COleControl__QEAAXJII_Z(control, static_cast<LONG>(0x800a017f), 0xfebc, UINT_MAX);
}

// Symbol: ?SetPropsetData@COleControl@@IEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@AEBU_GUID@@@Z
extern "C" int MS_ABI impl__SetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(
    COleControl* control, FORMATETC* format, STGMEDIUM* medium, const GUID* id)
{
    // Retail mfc140u 0x1f17d0. Only storage-backed streams are released here.
    if (!format || !medium) impl__AfxThrowInvalidArgException__YAXXZ();
    IStream* stream = nullptr;
    IStorage* storage = nullptr;
    if (medium->tymed == TYMED_ISTREAM) stream = medium->pstm;
    else if (medium->tymed == TYMED_ISTORAGE) {
        storage = medium->pstg;
        if (!storage) impl__AfxThrowInvalidArgException__YAXXZ();
        if (FAILED(storage->OpenStream(L"Contents", nullptr, 0x10, 0, &stream))) return FALSE;
    } else return FALSE;
    if (!stream) impl__AfxThrowInvalidArgException__YAXXZ();
    struct PropertySet {
        alignas(void*) BYTE data[0x58];
        PropertySet() { impl___0CPropertySet__QEAA_U_GUID___Z(data, &GUID_NULL); }
        ~PropertySet() { impl___1CPropertySet__QEAA_XZ(data); }
    } props;
    if (!impl__ReadFromStream_CPropertySet__QEAAHPEAUIStream___Z(props.data, stream)) return FALSE;
    void* section = impl__GetSection_CPropertySet__QEAAPEAVCPropertySection__U_GUID___Z(props.data, id);
    if (!section) return FALSE;
    control->m_bConvertVBX = std::memcmp(id, &kCtlPropertySets[1], sizeof(GUID)) == 0;
    alignas(void*) BYTE exchange[0x30];
    impl___0CPropsetPropExchange__QEAA_AEAVCPropertySection__PEAUIStorage__H_Z(exchange, section, storage, TRUE);
    BOOL exchanged = FALSE;
    try {
        CtlVirt<void (MS_ABI*)(COleControl*, CPropExchange*)>(control, 0x2e0)(control, reinterpret_cast<CPropExchange*>(exchange));
        exchanged = TRUE;
    } catch (CException* error) {
        error->Delete();
    }
    impl__BoundPropertyChanged_COleControl__QEAAXJ_Z(control, -1);
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(control, nullptr, TRUE);
    control->m_bModified = FALSE;
    control->m_bInitialized = TRUE;
    control->m_bCountOnAmbients = TRUE;
    control->m_bConvertVBX = FALSE;
    if (storage) stream->Release();
    impl__BoundPropertyChanged_COleControl__QEAAXJ_Z(control, -1);
    return exchanged;
}

// Symbol: ?SetRectInContainer@COleControl@@QEAAHPEBUtagRECT@@@Z
extern "C" int MS_ABI impl__SetRectInContainer_COleControl__QEAAHPEBUtagRECT___Z(COleControl* control, const RECT* rect)
{
    // Retail mfc140u 0x1e02f0 ignores the site's HRESULT.
    void* site = control->m_pInPlaceSite;
    if (site && control->m_bInPlaceActive) {
        ComSlot<HRESULT (MS_ABI*)(void*, const RECT*)>(site, 14)(site, rect);
        return TRUE;
    }
    if (!control->m_bOpen) return FALSE;
    impl__ResizeOpenControl_COleControl__IEAAXHH_Z(control, rect->right - rect->left, rect->bottom - rect->top);
    return TRUE;
}

// Symbol: ?ThrowError@COleControl@@QEAAXJII@Z
extern "C" void MS_ABI impl__ThrowError_COleControl__QEAAXJII_Z(
    COleControl* pThis, long scode, unsigned int nDescriptionID, unsigned int nHelpID) {
    // Retail mfc140u 0x1e29b0: -1 selects the description resource as help ID.
    wchar_t text[256];
    impl__AfxLoadString__YAHIPEA_WI_Z(nDescriptionID, text, 256);
    impl__ThrowError_COleControl__QEAAXJPEB_WI_Z(pThis, scode, text,
        nHelpID == UINT_MAX ? nDescriptionID : nHelpID);
}

// Symbol: ?ThrowError@COleControl@@QEAAXJPEB_WI@Z
extern "C" void MS_ABI impl__ThrowError_COleControl__QEAAXJPEB_WI_Z(
    COleControl* pThis, long scode, const wchar_t* description, unsigned int nHelpID) {
    // Retail mfc140u 0x1e2a10 constructs a 0x40-byte COleDispatchException,
    // with wCode zero, and replaces its SCODE before throwing the pointer.
    (void)pThis;
    auto* storage = static_cast<COleDispatchException*>(impl___2_YAPEAX_K_Z(sizeof(COleDispatchException)));
    COleDispatchException* error;
    try {
        error = impl___0COleDispatchException__QEAA_PEB_WIG_Z(storage, description, nHelpID, 0);
    } catch (...) {
        impl___3_YAXPEAX_Z(storage);
        throw;
    }
    error->m_scError = scode;
    throw error;
}

// Symbol: ?TransformCoords@COleControl@@QEAAXPEAU_POINTL@@PEAUtagPOINTF@@K@Z
extern "C" void MS_ABI impl__TransformCoords_COleControl__QEAAXPEAU_POINTL__PEAUtagPOINTF__K_Z(COleControl* control, POINTL* himetric, POINTF* container, unsigned long flags)
{
    // Retail mfc140u 0x1e17a0: site first, then an unscaled numeric conversion.
    void* site = control->m_pControlSite;
    if (site && SUCCEEDED(ComSlot<HRESULT (MS_ABI*)(void*, POINTL*, POINTF*, DWORD)>(site, 6)(site, himetric, container, flags))) return;
    if (flags & 8) {
        himetric->x = static_cast<LONG>(container->x);
        himetric->y = static_cast<LONG>(container->y);
    } else {
        container->x = static_cast<float>(himetric->x);
        container->y = static_cast<float>(himetric->y);
    }
}

// Symbol: ?TranslateColor@COleControl@@QEAAKKPEAUHPALETTE__@@@Z
extern "C" unsigned long MS_ABI impl__TranslateColor_COleControl__QEAAKKPEAUHPALETTE_____Z(COleControl* /*control*/, unsigned long color, HPALETTE palette)
{
    // Retail mfc140u 0x1e1af0 ignores OleTranslateColor's HRESULT.
    COLORREF translated = 0;
    ::OleTranslateColor(color, palette, &translated);
    return translated;
}

// Symbol: ?WillAmbientsBeValidDuringLoad@COleControl@@QEAAHXZ
extern "C" int MS_ABI impl__WillAmbientsBeValidDuringLoad_COleControl__QEAAHXZ(COleControl* control)
{
    // Retail mfc140u 0x1e1eb0, bit 3 at +0x160.
    return control->m_bCountOnAmbients;
}

// Symbol: ?WindowProc@COleControl@@UEAA_JI_K_J@Z
extern "C" __int64 MS_ABI impl__WindowProc_COleControl__UEAA_JI_K_J_Z(COleControl* control, unsigned int message, unsigned __int64 wParam, __int64 lParam)
{
    // Retail mfc140u 0x1e1f50: pin lifetime across reflection and site filters.
    impl__ExternalAddRef_CCmdTarget__QEAAKXZ(control);
    __int64 result = 0;
    BOOL reflected = FALSE;
    switch (message) {
    case 0x202b: case 0x202c: case 0x202d: case 0x202e: case 0x202f:
    case 0x2039: case 0x204e: case 0x2111: case 0x2114: case 0x2115:
    case 0x2132: case 0x2133: case 0x2134: case 0x2135: case 0x2136:
    case 0x2137: case 0x2138: case 0x2210:
        reflected = impl__ReflectChildNotify_CWnd__IEAAHI_K_JPEA_J_Z(control, message - 0x2000, wParam, lParam, &result);
    }
    if (!reflected) {
        void* site = control->m_pSimpleFrameSite;
        DWORD cookie;
        HRESULT filtered = site ? ComSlot<HRESULT (MS_ABI*)(void*, HWND, UINT, WPARAM, LPARAM, __int64*, DWORD*)>(site, 3)(site, control->m_hWnd, message, wParam, lParam, &result, &cookie) : E_FAIL;
        if (FAILED(filtered) || filtered == S_OK) {
            if (!impl__IgnoreWindowMessage_COleControl__IEAAHI_K_JPEA_J_Z(control, message, wParam, lParam, &result))
                result = impl__WindowProc_CWnd__MEAA_JI_K_J_Z(control, message, wParam, lParam);
            if (filtered == S_OK) {
                site = control->m_pSimpleFrameSite;
                if (site) ComSlot<HRESULT (MS_ABI*)(void*, HWND, UINT, WPARAM, LPARAM, __int64*, DWORD)>(site, 4)(site, control->m_hWnd, message, wParam, lParam, &result, cookie);
            }
        }
    }
    impl__ExternalRelease_CCmdTarget__QEAAKXZ(control);
    return result;
}

// XOleObject::Advise — retail mfc140u 0x1e76e0 (this = +0x268, no state switch):
//     if (!m_pOleAdviseHolder && FAILED(hr = CreateOleAdviseHolder(&m_pOleAdviseHolder)))
//         return hr;
//     return m_pOleAdviseHolder->Advise(pAdvSink, pdwConnection);
// Symbol: ?Advise@XOleObject@COleControl@@UEAAJPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__Advise_XOleObject_COleControl__UEAAJPEAUIAdviseSink__PEAK_Z(
    void* pItf, IAdviseSink* pAdvSink, unsigned long* pdwConnection)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    if (pThis->m_pOleAdviseHolder == nullptr) {
        const long hr = ::CreateOleAdviseHolder(&pThis->m_pOleAdviseHolder);
        if (hr < 0) return hr;
    }
    return pThis->m_pOleAdviseHolder->Advise(pAdvSink, pdwConnection);
}

// XOleCache::Cache — retail mfc140u 0x1dee10 (this = +0x290; no state switch):
//     if (!m_pDefIOleCache) m_pDefIOleCache = QueryDefHandler(IID_IOleCache);
//     return m_pDefIOleCache->Cache(pformatetc, advf, pdwConnection);   // slot 3
// Symbol: ?Cache@XOleCache@COleControl@@UEAAJPEAUtagFORMATETC@@KPEAK@Z
extern "C" long MS_ABI impl__Cache_XOleCache_COleControl__UEAAJPEAUtagFORMATETC__KPEAK_Z(
    void* pItf, FORMATETC* pformatetc, unsigned long advf, unsigned long* pdwConnection)
{
    void* pCache = W4_DefOleCache(CtlFromIface(pItf, offsetof(COleControl, m_xOleCache)));
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, FORMATETC*, DWORD, DWORD*)>(pCache, 3)(
        pCache, pformatetc, advf, pdwConnection);
}

// XOleObject::Close — retail mfc140u 0x1e7010:
//     <virtual 0x328>(dwSaveOption);  return S_OK;        // OnClose
// Symbol: ?Close@XOleObject@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__Close_XOleObject_COleControl__UEAAJK_Z(void* pItf, unsigned long dwSaveOption)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    CtlModuleScope state(pThis);
    CtlVirt<void (MS_ABI*)(COleControl*, unsigned long)>(pThis, 0x328)(pThis, dwSaveOption);
    return S_OK;
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?ContextSensitiveHelp@XOleInPlaceActiveObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?ContextSensitiveHelp@XOleInPlaceObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceObject_COleControl__UEAAJH_Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// XDataObject::DAdvise — retail mfc140u 0x1e2f70 (this = +0x278, no state switch):
//     *pdwConnection = 0;
//     if (!m_pDataAdviseHolder && CreateDataAdviseHolder(&m_pDataAdviseHolder) != S_OK)
//         return E_OUTOFMEMORY;
//     return m_pDataAdviseHolder->Advise(this_itf, pFormatetc, advf, pAdvSink, pdwConnection);
// Symbol: ?DAdvise@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@KPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__DAdvise_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z(
    void* pItf, FORMATETC* pFormatetc, unsigned long advf, IAdviseSink* pAdvSink,
    unsigned long* pdwConnection)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xDataObject));
    *pdwConnection = 0;
    if (pThis->m_pDataAdviseHolder == nullptr &&
        ::CreateDataAdviseHolder(&pThis->m_pDataAdviseHolder) != S_OK)
        return E_OUTOFMEMORY;
    return pThis->m_pDataAdviseHolder->Advise(static_cast<IDataObject*>(pItf), pFormatetc,
                                              advf, pAdvSink, pdwConnection);
}

// XDataObject::DUnadvise — retail mfc140u 0x1e2ff0:
//     return m_pDataAdviseHolder ? m_pDataAdviseHolder->Unadvise(dw) : E_FAIL;
// Symbol: ?DUnadvise@XDataObject@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__DUnadvise_XDataObject_COleControl__UEAAJK_Z(void* pItf, unsigned long dwConnection)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xDataObject));
    if (pThis->m_pDataAdviseHolder == nullptr) return E_FAIL;
    return pThis->m_pDataAdviseHolder->Unadvise(dwConnection);
}

// XOleObject::DoVerb — retail mfc140u 0x1e70f0:
//     if (<virtual 0x430>(iVerb, lpmsg, hwndParent, lprcPosRect)) return S_OK;  // OnDoVerb
//     switch (iVerb) {
//     case OLEIVERB_PROPERTIES (-7):
//         return <virtual 0x440>(lpmsg, hwndParent, lprcPosRect) ? S_OK : E_FAIL; // OnProperties
//     case OLEIVERB_INPLACEACTIVATE (-5): case OLEIVERB_UIACTIVATE (-4):
//         if (m_bOpen) return OLE_E_NOT_INPLACEACTIVE;
//         /* fall through */
//     case OLEIVERB_PRIMARY (0):
//         if (lprcPosRect) CopyRect(&m_rcPos, lprcPosRect); else memset(&m_rcPos, 0, 16);
//         return <virtual 0x508>(iVerb != OLEIVERB_INPLACEACTIVATE, lpmsg);   // OnActivateInPlace
//     case OLEIVERB_HIDE (-3):
//         m_xOleInPlaceObject.UIDeactivate();  return <virtual 0x500>();      // OnHide
//     case OLEIVERB_OPEN (-2):  return <virtual 0x4e0>(FALSE, lpmsg);         // OnOpen
//     case OLEIVERB_SHOW (-1):  return <virtual 0x4e0>(-1, lpmsg);
//     default:
//         if (iVerb < 0) return E_NOTIMPL;
//         hr = this_itf->DoVerb(OLEIVERB_PRIMARY, <same arguments>);
//         return SUCCEEDED(hr) ? OLEOBJ_S_INVALIDVERB : hr;
//     }
// Symbol: ?DoVerb@XOleObject@COleControl@@UEAAJJPEAUtagMSG@@PEAUIOleClientSite@@JPEAUHWND__@@PEBUtagRECT@@@Z
extern "C" long MS_ABI impl__DoVerb_XOleObject_COleControl__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(
    void* pItf, long iVerb, MSG* lpmsg, IOleClientSite* pActiveSite, long lindex,
    HWND hwndParent, const RECT* lprcPosRect)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    CtlModuleScope state(pThis);
    if (CtlVirt<int (MS_ABI*)(COleControl*, long, MSG*, HWND, const RECT*)>(pThis, 0x430)(
            pThis, iVerb, lpmsg, hwndParent, lprcPosRect))
        return S_OK;
    using OpenFn = long (MS_ABI*)(COleControl*, int, MSG*);
    switch (iVerb) {
    case -7: {
        const int b = CtlVirt<int (MS_ABI*)(COleControl*, MSG*, HWND, const RECT*)>(pThis, 0x440)(
            pThis, lpmsg, hwndParent, lprcPosRect);
        return b ? S_OK : E_FAIL;
    }
    case -5:
    case -4:
        if (pThis->m_bOpen) return static_cast<long>(0x80040010L);  // OLE_E_NOT_INPLACEACTIVE
        // fall through
    case 0: {
        RECT* pPos = reinterpret_cast<RECT*>(&pThis->m_rcPos);
        if (lprcPosRect != nullptr) ::CopyRect(pPos, lprcPosRect);
        else std::memset(pPos, 0, sizeof(RECT));
        return CtlVirt<OpenFn>(pThis, 0x508)(pThis, iVerb != -5, lpmsg);
    }
    case -3: {
        void* pInPlace = &pThis->m_xOleInPlaceObject;
        ComSlot<long (STDMETHODCALLTYPE*)(void*)>(pInPlace, 6)(pInPlace);
        return CtlVirt<long (MS_ABI*)(COleControl*)>(pThis, 0x500)(pThis);
    }
    case -2:
        return CtlVirt<OpenFn>(pThis, 0x4e0)(pThis, 0, lpmsg);
    case -1:
        return CtlVirt<OpenFn>(pThis, 0x4e0)(pThis, -1, lpmsg);
    default:
        break;
    }
    if (iVerb < 0) return static_cast<long>(0x80004001L);  // E_NOTIMPL
    const long hr = ComSlot<long (STDMETHODCALLTYPE*)(void*, LONG, MSG*, IOleClientSite*, LONG,
                                                      HWND, const RECT*)>(pItf, 11)(
        pItf, 0, lpmsg, pActiveSite, lindex, hwndParent, lprcPosRect);
    return hr >= 0 ? static_cast<long>(0x00040180L) : hr;  // OLEOBJ_S_INVALIDVERB
}

// XViewObject::Draw — retail mfc140u 0x1f5e40 (this = +0x270):
//     CRect rc(0,0,0,0);
//     if (!lprcBounds) { if (!m_bInPlaceSiteWndless) return E_INVALIDARG; rc = m_rcPos; }
//     else SetRect(&rc, *lprcBounds);
//     if (pvAspect && (<virtual 0x478>() & canOptimizeDraw /*0x20*/))
//         m_bOptimizedDraw = ((DVASPECTINFO*)pvAspect)->dwFlags & DVASPECTINFOFLAG_CANOPTIMIZE;
//     AfxLockTempMaps();                       // inlined ++AfxGetModuleThreadState()->+0x20
//     if (dwDrawAspect != DVASPECT_CONTENT) {
//         if (!m_pDefIViewObject) m_pDefIViewObject = QueryDefHandler(IID_IViewObject);
//         if (m_pDefIViewObject) hr = m_pDefIViewObject->Draw(<all arguments>);
//     } else {
//         if (!hdcDraw) AfxThrowInvalidArgException();
//         if (GetDeviceCaps(hdcDraw, TECHNOLOGY) == DT_METAFILE) {
//             HDC hAttrib = hicTargetDev ? hicTargetDev : _AfxOleCreateDC(ptd);  // u 0x260690
//             CMetaFileDC dc; dc.Attach(hdcDraw); dc.SetAttribDC(hAttrib);
//             DrawMetafile(&dc, rc);
//             dc.SetAttribDC(NULL) (inlined); dc.Detach();
//             if (!hicTargetDev) DeleteDC(hAttrib);
//         } else DrawContent(CDC::FromHandle(hdcDraw), rc);
//     }
//     AfxUnlockTempMaps(TRUE); m_bOptimizedDraw = FALSE; return hr;
// Symbol: ?Draw@XViewObject@COleControl@@UEAAJKJPEAXPEAUtagDVTARGETDEVICE@@PEAUHDC__@@2PEBU_RECTL@@3P6AH_K@Z4@Z
extern "C" long MS_ABI impl__Draw_XViewObject_COleControl__UEAAJKJPEAXPEAUtagDVTARGETDEVICE__PEAUHDC____2PEBU_RECTL__3P6AH_K_Z4_Z(
    void* pItf, unsigned long dwDrawAspect, long lindex, void* pvAspect, DVTARGETDEVICE* ptd,
    HDC hicTargetDev, HDC hdcDraw, const RECTL* lprcBounds, const RECTL* lprcWBounds,
    BOOL (STDMETHODCALLTYPE* pfnContinue)(ULONG_PTR), ULONG_PTR dwContinue)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    CtlModuleScope state(pThis);
    CRect rc(0, 0, 0, 0);
    if (lprcBounds == nullptr) {
        if (!pThis->m_bInPlaceSiteWndless) return E_INVALIDARG;
        ::CopyRect(reinterpret_cast<RECT*>(&rc), reinterpret_cast<const RECT*>(&pThis->m_rcPos));
    } else {
        ::SetRect(reinterpret_cast<RECT*>(&rc), lprcBounds->left, lprcBounds->top, lprcBounds->right, lprcBounds->bottom);
    }
    long hr = S_OK;
    if (pvAspect != nullptr &&
        (CtlVirt<unsigned long (MS_ABI*)(COleControl*)>(pThis, 0x478)(pThis) & 0x20))
        pThis->m_bOptimizedDraw = (static_cast<const DVASPECTINFO*>(pvAspect)->dwFlags & 1);
    impl__AfxLockTempMaps__YAXXZ();
    if (dwDrawAspect != DVASPECT_CONTENT) {
        if (pThis->m_pDefIViewObject == nullptr)
            pThis->m_pDefIViewObject =
                impl__QueryDefHandler_COleControl__IEAAPEAXAEBU_GUID___Z(pThis, IID_IViewObject);
        if (void* pView = pThis->m_pDefIViewObject) {
            hr = ComSlot<long (STDMETHODCALLTYPE*)(void*, DWORD, LONG, void*, DVTARGETDEVICE*,
                                                   HDC, HDC, const RECTL*, const RECTL*,
                                                   BOOL (STDMETHODCALLTYPE*)(ULONG_PTR),
                                                   ULONG_PTR)>(pView, 3)(
                pView, dwDrawAspect, lindex, pvAspect, ptd, hicTargetDev, hdcDraw,
                lprcBounds, lprcWBounds, pfnContinue, dwContinue);
        }
    } else {
        if (hdcDraw == nullptr) impl__AfxThrowInvalidArgException__YAXXZ();
        if (::GetDeviceCaps(hdcDraw, TECHNOLOGY) == DT_METAFILE) {
            HDC hAttrib = hicTargetDev != nullptr ? hicTargetDev : W4_OleCreateDC(ptd);
            CMetaFileDC dc;
            impl__Attach_CDC__QEAAHPEAUHDC_____Z(&dc, hdcDraw);
            openmfc::detail::Virtual<5>(impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z)(&dc, hAttrib);
            impl__DrawMetafile_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(pThis, &dc, rc);
            openmfc::detail::Virtual<5>(impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z)(&dc, nullptr);
            impl__Detach_CDC__QEAAPEAUHDC____XZ(&dc);
            if (hicTargetDev == nullptr) ::DeleteDC(hAttrib);
        } else {
            impl__DrawContent_COleControl__IEAAXPEAVCDC__AEAVCRect___Z(
                pThis, impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(hdcDraw), rc);
        }
    }
    impl__AfxUnlockTempMaps__YAHH_Z(TRUE);
    pThis->m_bOptimizedDraw = 0;
    return hr;
}

// Symbol: ?EnableModeless@XOleInPlaceActiveObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__EnableModeless_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(int p0) {
    return 0;
}

// XOleObject::EnumAdvise — retail mfc140u 0x1e7760:
//     return m_pOleAdviseHolder ? m_pOleAdviseHolder->EnumAdvise(ppenum) : E_FAIL;
// Symbol: ?EnumAdvise@XOleObject@COleControl@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumAdvise_XOleObject_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pItf, IEnumSTATDATA** ppenumAdvise)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    if (pThis->m_pOleAdviseHolder == nullptr) return E_FAIL;
    return pThis->m_pOleAdviseHolder->EnumAdvise(ppenumAdvise);
}

// XOleCache::EnumCache — retail mfc140u 0x1deed0: lazy m_pDefIOleCache as in
// Cache, then tail-calls IOleCache::EnumCache (slot 5).
// Symbol: ?EnumCache@XOleCache@COleControl@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumCache_XOleCache_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pItf, IEnumSTATDATA** ppenum)
{
    void* pCache = W4_DefOleCache(CtlFromIface(pItf, offsetof(COleControl, m_xOleCache)));
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, IEnumSTATDATA**)>(pCache, 5)(pCache, ppenum);
}

// XDataObject::EnumDAdvise — retail mfc140u 0x1e3010:
//     *ppenum = NULL;
//     return m_pDataAdviseHolder ? m_pDataAdviseHolder->EnumAdvise(ppenum) : E_FAIL;
// Symbol: ?EnumDAdvise@XDataObject@COleControl@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumDAdvise_XDataObject_COleControl__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pItf, IEnumSTATDATA** ppenum)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xDataObject));
    *ppenum = nullptr;
    if (pThis->m_pDataAdviseHolder == nullptr) return E_FAIL;
    return pThis->m_pDataAdviseHolder->EnumAdvise(ppenum);
}

// XDataObject::EnumFormatEtc — retail mfc140u 0x1e2f20:
//     CControlDataSource* p = GetDataSource(); if (!p) return E_OUTOFMEMORY;
//     return p->m_xDataObject.EnumFormatEtc(dwDirection, ppenum);   // COleDataSource+0x58
// Symbol: ?EnumFormatEtc@XDataObject@COleControl@@UEAAJKPEAPEAUIEnumFORMATETC@@@Z
extern "C" long MS_ABI impl__EnumFormatEtc_XDataObject_COleControl__UEAAJKPEAPEAUIEnumFORMATETC___Z(void* pItf, DWORD direction, IEnumFORMATETC** formats)
{
    auto* source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(
        CtlFromIface(pItf, offsetof(COleControl, m_xDataObject)));
    if (!source) return E_OUTOFMEMORY;
    void* dataObject = &source->m_xDataObject;
    return ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, DWORD, IEnumFORMATETC**)>(dataObject, 8)(dataObject, direction, formats);
}

// XOleObject::EnumVerbs — retail mfc140u 0x1e7360:
//     return <virtual 0x428>(ppEnumOleVerb) ? S_OK : OLEOBJ_E_NOVERBS;    // OnEnumVerbs
// Symbol: ?EnumVerbs@XOleObject@COleControl@@UEAAJPEAPEAUIEnumOLEVERB@@@Z
extern "C" long MS_ABI impl__EnumVerbs_XOleObject_COleControl__UEAAJPEAPEAUIEnumOLEVERB___Z(
    void* pItf, IEnumOLEVERB** ppEnumOleVerb)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    CtlModuleScope state(pThis);
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, IEnumOLEVERB**)>(pThis, 0x428)(
        pThis, ppEnumOleVerb);
    return b ? S_OK : static_cast<long>(0x80040180L);
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?Freeze@XViewObject@COleControl@@UEAAJKJPEAXPEAK@Z
extern "C" long MS_ABI impl__Freeze_XViewObject_COleControl__UEAAJKJPEAXPEAK_Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// XOleControl::FreezeEvents — retail mfc140u 0x1e19e0 (this = +0x298):
//     m_cEventsFrozen += bFreeze ? 1 : -1;
//     if ((m_cEventsFrozen == 1 && bFreeze) || (m_cEventsFrozen == 0 && !bFreeze))
//         <virtual 0x3b0>(bFreeze);                          // OnFreezeEvents
//     return S_OK;
// Symbol: ?FreezeEvents@XOleControl@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__FreezeEvents_XOleControl_COleControl__UEAAJH_Z(void* pItf, int bFreeze)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleControl));
    CtlModuleScope state(pThis);
    const int n = pThis->m_cEventsFrozen + (bFreeze ? 1 : -1);
    pThis->m_cEventsFrozen = n;
    if ((n == 1 && bFreeze) || (n == 0 && !bFreeze))
        CtlVirt<void (MS_ABI*)(COleControl*, int)>(pThis, 0x3b0)(pThis, bFreeze);
    return S_OK;
}

// XPointerInactive::GetActivationPolicy — retail mfc140u 0x1e63b0 (this = +0x2c8):
//     *pdwPolicy = <virtual 0x480>(); return S_OK;          // GetActivationPolicy
// Symbol: ?GetActivationPolicy@XPointerInactive@COleControl@@UEAAJPEAK@Z
extern "C" long MS_ABI impl__GetActivationPolicy_XPointerInactive_COleControl__UEAAJPEAK_Z(
    void* pItf, unsigned long* pdwPolicy)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xPointerInactive));
    *pdwPolicy = CtlVirt<unsigned long (MS_ABI*)(COleControl*)>(pThis, 0x480)(pThis);
    return S_OK;
}

// XViewObject::GetAdvise — retail mfc140u 0x1f62b0 (no state switch). The
// advise record at m_pAdviseInfo (+0x1b8) is { DWORD aspects; DWORD advf;
// IAdviseSink* pSink; }:
//     if (info && info->pSink) { copy each field to the non-NULL outs; AddRef sink }
//     else zero the non-NULL outs;
//     return S_OK;
// Symbol: ?GetAdvise@XViewObject@COleControl@@UEAAJPEAK0PEAPEAUIAdviseSink@@@Z
extern "C" long MS_ABI impl__GetAdvise_XViewObject_COleControl__UEAAJPEAK0PEAPEAUIAdviseSink___Z(
    void* pItf, unsigned long* pAspects, unsigned long* pAdvf, IAdviseSink** ppAdvSink)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    W4_AdviseInfo* pInfo = static_cast<W4_AdviseInfo*>(pThis->m_pAdviseInfo);
    if (pInfo != nullptr && pInfo->m_pAdvSink != nullptr) {
        if (pAspects) *pAspects = pInfo->m_dwAspects;
        if (pAdvf) *pAdvf = pInfo->m_dwAdvf;
        if (ppAdvSink) {
            *ppAdvSink = pInfo->m_pAdvSink;
            if (*ppAdvSink) (*ppAdvSink)->AddRef();
        }
    } else {
        if (pAspects) *pAspects = 0;
        if (pAdvf) *pAdvf = 0;
        if (ppAdvSink) *ppAdvSink = nullptr;
    }
    return S_OK;
}

// XDataObject::GetCanonicalFormatEtc — retail mfc140u 0x1e2e70: forwards to
// GetDataSource()->m_xDataObject.GetCanonicalFormatEtc (E_OUTOFMEMORY if none).
// Symbol: ?GetCanonicalFormatEtc@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@0@Z
extern "C" long MS_ABI impl__GetCanonicalFormatEtc_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__0_Z(void* pItf, FORMATETC* input, FORMATETC* output)
{
    auto* source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(
        CtlFromIface(pItf, offsetof(COleControl, m_xDataObject)));
    if (!source) return E_OUTOFMEMORY;
    void* dataObject = &source->m_xDataObject;
    return ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, FORMATETC*, FORMATETC*)>(dataObject, 6)(dataObject, input, output);
}

// Symbol: ?GetClassID@XPersistMemory@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistMemory_COleControl__UEAAJPEAU_GUID___Z(void* iface, GUID* clsid)
{
    // Retail mfc140u 0x1f34d0.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistMemory));
    return CtlVirt<HRESULT (MS_ABI*)(COleControl*, GUID*)>(control, 0x300)(control, clsid);
}

// Symbol: ?GetClassID@XPersistPropertyBag@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistPropertyBag_COleControl__UEAAJPEAU_GUID___Z(void* iface, GUID* clsid)
{
    // Retail mfc140u 0x1e84a0.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistPropertyBag));
    return CtlVirt<HRESULT (MS_ABI*)(COleControl*, GUID*)>(control, 0x300)(control, clsid);
}

// Symbol: ?GetClassID@XPersistStorage@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistStorage_COleControl__UEAAJPEAU_GUID___Z(void* iface, GUID* clsid)
{
    // Retail mfc140u 0x1f2de0.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStorage));
    return CtlVirt<HRESULT (MS_ABI*)(COleControl*, GUID*)>(control, 0x300)(control, clsid);
}

// Symbol: ?GetClassID@XPersistStreamInit@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistStreamInit_COleControl__UEAAJPEAU_GUID___Z(void* iface, GUID* clsid)
{
    // Retail mfc140u 0x1f32e0.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStreamInit));
    return CtlVirt<HRESULT (MS_ABI*)(COleControl*, GUID*)>(control, 0x300)(control, clsid);
}

// XProvideClassInfo::GetClassInfo — retail mfc140u 0x1df0f0 (this = +0x2a0):
//     CLSID clsid; <virtual 0x300>(&clsid);           // COleControl::GetClassID
//     return GetTypeInfoOfGuid(GetUserDefaultLCID(), clsid, ppTypeInfo);
// Symbol: ?GetClassInfoW@XProvideClassInfo@COleControl@@UEAAJPEAPEAUITypeInfo@@@Z
extern "C" long MS_ABI impl__GetClassInfoW_XProvideClassInfo_COleControl__UEAAJPEAPEAUITypeInfo___Z(
    void* pItf, ITypeInfo** ppTypeInfo)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xProvideClassInfo));
    CtlModuleScope state(pThis);
    CLSID clsid;
    CtlVirt<long (MS_ABI*)(COleControl*, CLSID*)>(pThis, 0x300)(pThis, &clsid);
    return impl__GetTypeInfoOfGuid_CCmdTarget__QEAAJKAEBU_GUID__PEAPEAUITypeInfo___Z(
        pThis, ::GetUserDefaultLCID(), &clsid, reinterpret_cast<void**>(ppTypeInfo));
}

// XOleObject::GetClientSite — retail mfc140u 0x1e6fd0:
//     *ppClientSite = m_pClientSite; if (it) it->AddRef();
//     return it ? S_OK : E_FAIL;
// Symbol: ?GetClientSite@XOleObject@COleControl@@UEAAJPEAPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__GetClientSite_XOleObject_COleControl__UEAAJPEAPEAUIOleClientSite___Z(
    void* pItf, IOleClientSite** ppClientSite)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    IOleClientSite* p = pThis->m_pClientSite;
    *ppClientSite = p;
    if (p != nullptr) p->AddRef();
    return p != nullptr ? S_OK : E_FAIL;
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?GetClipboardData@XOleObject@COleControl@@UEAAJKPEAPEAUIDataObject@@@Z
extern "C" long MS_ABI impl__GetClipboardData_XOleObject_COleControl__UEAAJKPEAPEAUIDataObject___Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// XViewObject::GetColorSet — retail mfc140u 0x1f6160:
//     if (dwDrawAspect == DVASPECT_CONTENT && lindex == -1 &&
//         <virtual 0x3d0>(ptd, hicTargetDev, ppColorSet)) return S_OK;   // OnGetColorSet
//     return E_FAIL;
// Symbol: ?GetColorSet@XViewObject@COleControl@@UEAAJKJPEAXPEAUtagDVTARGETDEVICE@@PEAUHDC__@@PEAPEAUtagLOGPALETTE@@@Z
extern "C" long MS_ABI impl__GetColorSet_XViewObject_COleControl__UEAAJKJPEAXPEAUtagDVTARGETDEVICE__PEAUHDC____PEAPEAUtagLOGPALETTE___Z(
    void* pItf, unsigned long dwDrawAspect, long lindex, void* /*pvAspect*/,
    DVTARGETDEVICE* ptd, HDC hicTargetDev, LOGPALETTE** ppColorSet)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    CtlModuleScope state(pThis);
    long hr = E_FAIL;
    if (dwDrawAspect == DVASPECT_CONTENT && lindex == -1 &&
        CtlVirt<int (MS_ABI*)(COleControl*, DVTARGETDEVICE*, HDC, LOGPALETTE**)>(pThis, 0x3d0)(
            pThis, ptd, hicTargetDev, ppColorSet))
        hr = S_OK;
    return hr;
}

// XQuickActivate::GetContentExtent — retail mfc140u 0x1f39c0: adjusts `this`
// to the sibling XOleObject (+0x268) and tail-calls
// IOleObject::GetExtent(DVASPECT_CONTENT, pSizel) (vtable slot 18).
// Symbol: ?GetContentExtent@XQuickActivate@COleControl@@UEAAJPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetContentExtent_XQuickActivate_COleControl__UEAAJPEAUtagSIZE___Z(
    void* pItf, SIZE* pSizel)
{
    void* pOleObj = static_cast<char*>(pItf) - 0x58;
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, DWORD, SIZE*)>(pOleObj, 18)(
        pOleObj, DVASPECT_CONTENT, pSizel);
}

// XOleControl::GetControlInfo — retail mfc140u 0x1e1890:
//     <virtual 0x398>(pCI); return S_OK;                    // OnGetControlInfo
// Symbol: ?GetControlInfo@XOleControl@COleControl@@UEAAJPEAUtagCONTROLINFO@@@Z
extern "C" long MS_ABI impl__GetControlInfo_XOleControl_COleControl__UEAAJPEAUtagCONTROLINFO___Z(
    void* pItf, CONTROLINFO* pCI)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleControl));
    CtlModuleScope state(pThis);
    CtlVirt<void (MS_ABI*)(COleControl*, CONTROLINFO*)>(pThis, 0x398)(pThis, pCI);
    return S_OK;
}

// XDataObject::GetData — retail mfc140u 0x1e2d90: forwards to
// GetDataSource()->m_xDataObject.GetData (E_OUTOFMEMORY if none).
// Symbol: ?GetData@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void* pItf, FORMATETC* format, STGMEDIUM* medium)
{
    auto* source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(
        CtlFromIface(pItf, offsetof(COleControl, m_xDataObject)));
    if (!source) return E_OUTOFMEMORY;
    void* dataObject = &source->m_xDataObject;
    return ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, FORMATETC*, STGMEDIUM*)>(dataObject, 3)(dataObject, format, medium);
}

// XDataObject::GetDataHere — retail mfc140u 0x1e2de0: forwards to
// GetDataSource()->m_xDataObject.GetDataHere (E_OUTOFMEMORY if none).
// Symbol: ?GetDataHere@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetDataHere_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void* pItf, FORMATETC* format, STGMEDIUM* medium)
{
    auto* source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(
        CtlFromIface(pItf, offsetof(COleControl, m_xDataObject)));
    if (!source) return E_OUTOFMEMORY;
    void* dataObject = &source->m_xDataObject;
    return ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, FORMATETC*, STGMEDIUM*)>(dataObject, 4)(dataObject, format, medium);
}

// XPerPropertyBrowsing::GetDisplayString — retail mfc140u 0x1eed30 (this = +0x2b0):
//     CString str; BOOL b = <virtual 0x448>(dispid, str);   // OnGetDisplayString
//     if (pBstr) *pBstr = b ? SysAllocStringLen(str, len) /*throws on NULL*/ : NULL;
//     return b ? S_OK : S_FALSE;
// Symbol: ?GetDisplayString@XPerPropertyBrowsing@COleControl@@UEAAJJPEAPEA_W@Z
extern "C" long MS_ABI impl__GetDisplayString_XPerPropertyBrowsing_COleControl__UEAAJJPEAPEA_W_Z(
    void* pItf, long dispid, wchar_t** pBstr)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xPerPropertyBrowsing));
    CtlModuleScope state(pThis);
    CString str;
    const int bResult =
        CtlVirt<int (MS_ABI*)(COleControl*, long, CString&)>(pThis, 0x448)(pThis, dispid, str);
    if (pBstr != nullptr) {
        BSTR bstr = nullptr;
        if (bResult) {
            bstr = ::SysAllocStringLen(str.GetString(), static_cast<UINT>(str.GetLength()));
            if (bstr == nullptr) impl__AfxThrowMemoryException__YAXXZ();
        }
        *pBstr = bstr;
    }
    return bResult ? S_OK : S_FALSE;
}

// XOleInPlaceObject::GetDropTarget — retail mfc140u 0x1e6530 (this = +0x280):
//     *ppDropTarget = <virtual 0x4a0>();               // COleControl::GetDropTarget
//     return *ppDropTarget ? S_OK : E_NOTIMPL;
// Symbol: ?GetDropTarget@XOleInPlaceObject@COleControl@@UEAAJPEAPEAUIDropTarget@@@Z
extern "C" long MS_ABI impl__GetDropTarget_XOleInPlaceObject_COleControl__UEAAJPEAPEAUIDropTarget___Z(
    void* pItf, IDropTarget** ppDropTarget)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleInPlaceObject));
    IDropTarget* p = CtlVirt<IDropTarget* (MS_ABI*)(COleControl*)>(pThis, 0x4a0)(pThis);
    *ppDropTarget = p;
    return p != nullptr ? S_OK : static_cast<long>(0x80004001L);
}

// XOleObject::GetExtent — retail mfc140u 0x1e76a0 (no state switch):
//     if (!(dwDrawAspect & DVASPECT_CONTENT)) return E_NOTIMPL;
//     if (!lpsizel) AfxThrowInvalidArgException();
//     lpsizel->cx = m_cxExtent; lpsizel->cy = m_cyExtent; return S_OK;
// Symbol: ?GetExtent@XOleObject@COleControl@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetExtent_XOleObject_COleControl__UEAAJKPEAUtagSIZE___Z(
    void* pItf, unsigned long dwDrawAspect, SIZE* lpsizel)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    if (!(dwDrawAspect & DVASPECT_CONTENT)) return static_cast<long>(0x80004001L);
    if (lpsizel == nullptr) impl__AfxThrowInvalidArgException__YAXXZ();
    lpsizel->cx = pThis->m_cxExtent;
    lpsizel->cy = pThis->m_cyExtent;
    return S_OK;
}

// XViewObject::GetExtent (IViewObject2) — retail mfc140u 0x1f6320:
//     return <virtual 0x3d8>(dwDrawAspect, lindex, ptd, lpsizel) ? S_OK : E_FAIL;
// Symbol: ?GetExtent@XViewObject@COleControl@@UEAAJKJPEAUtagDVTARGETDEVICE@@PEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetExtent_XViewObject_COleControl__UEAAJKJPEAUtagDVTARGETDEVICE__PEAUtagSIZE___Z(
    void* pItf, unsigned long dwDrawAspect, long lindex, DVTARGETDEVICE* ptd, SIZE* lpsizel)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, unsigned long, long, DVTARGETDEVICE*, SIZE*)>(
        pThis, 0x3d8)(pThis, dwDrawAspect, lindex, ptd, lpsizel);
    return b ? S_OK : E_FAIL;
}

// XProvideClassInfo::GetGUID — retail mfc140u 0x1df180 (no module-state switch):
//     if (dwGuidKind == GUIDKIND_DEFAULT_SOURCE_DISP_IID) { *pGUID = *m_piidEvents; return S_OK; }
//     *pGUID = GUID_NULL; return E_INVALIDARG;
// Symbol: ?GetGUID@XProvideClassInfo@COleControl@@UEAAJKPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetGUID_XProvideClassInfo_COleControl__UEAAJKPEAU_GUID___Z(
    void* pItf, unsigned long dwGuidKind, GUID* pGUID)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xProvideClassInfo));
    if (dwGuidKind == 1) {
        *pGUID = *pThis->m_piidEvents;
        return S_OK;
    }
    *pGUID = GUID_NULL;
    return E_INVALIDARG;
}

// XEventConnPt::GetIID — retail mfc140u 0x1df210.  `this` is the CConnectionPoint
// at +0x2d0; retail reads m_piidEvents at this-0x1e0 (= +0xf0):
//     return m_piidEvents ? *m_piidEvents : GUID_NULL;
// Symbol: ?GetIID@XEventConnPt@COleControl@@UEAAAEBU_GUID@@XZ
extern "C" const GUID* MS_ABI impl__GetIID_XEventConnPt_COleControl__UEAAAEBU_GUID__XZ(
    void* pConnPt)
{
    COleControl* pThis = CtlFromIface(pConnPt, offsetof(COleControl, m_xEventConnPt));
    return pThis->m_piidEvents != nullptr ? pThis->m_piidEvents : &GUID_NULL;
}

// XOleObject::GetMiscStatus — retail mfc140u 0x1e7780:
//     *pdwStatus = (dwAspect == DVASPECT_CONTENT) ? <virtual 0x540>() : 0;  // GetMiscStatus
//     return S_OK;
// Symbol: ?GetMiscStatus@XOleObject@COleControl@@UEAAJKPEAK@Z
extern "C" long MS_ABI impl__GetMiscStatus_XOleObject_COleControl__UEAAJKPEAK_Z(
    void* pItf, unsigned long dwAspect, unsigned long* pdwStatus)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    *pdwStatus = dwAspect == DVASPECT_CONTENT
        ? CtlVirt<unsigned long (MS_ABI*)(COleControl*)>(pThis, 0x540)(pThis) : 0;
    return S_OK;
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?GetMoniker@XOleObject@COleControl@@UEAAJKKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__GetMoniker_XOleObject_COleControl__UEAAJKKPEAPEAUIMoniker___Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// XViewObject::GetNaturalExtent (IViewObjectEx) — retail mfc140u 0x1f6440:
//     return <virtual 0x400>(dwAspect, lindex, ptd, hicTargetDev, pExtentInfo, psizel)
//            ? S_OK : E_NOTIMPL;
// Symbol: ?GetNaturalExtent@XViewObject@COleControl@@UEAAJKJPEAUtagDVTARGETDEVICE@@PEAUHDC__@@PEAUtagExtentInfo@@PEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetNaturalExtent_XViewObject_COleControl__UEAAJKJPEAUtagDVTARGETDEVICE__PEAUHDC____PEAUtagExtentInfo__PEAUtagSIZE___Z(
    void* pItf, unsigned long dwAspect, long lindex, DVTARGETDEVICE* ptd, HDC hicTargetDev,
    DVEXTENTINFO* pExtentInfo, SIZE* psizel)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, unsigned long, long, DVTARGETDEVICE*, HDC,
                                        DVEXTENTINFO*, SIZE*)>(pThis, 0x400)(
        pThis, dwAspect, lindex, ptd, hicTargetDev, pExtentInfo, psizel);
    return b ? S_OK : static_cast<long>(0x80004001L);
}

// XSpecifyPropertyPages::GetPages — retail mfc140u 0x1e26f0 (this = +0x2a8):
//     if (!pPages) return E_POINTER;
//     pPages->cElems = 0; pPages->pElems = NULL;
//     ULONG n; LPCLSID p = <virtual 0x530>(n);         // GetPropPageIDs(ULONG&)
//     if (n) { if (n*16 overflows ULONG) return E_OUTOFMEMORY;
//              pElems = CoTaskMemAlloc(n*16); if (!pElems) return E_OUTOFMEMORY;
//              cElems = n; memcpy(pElems, p, n*16); }
//     return S_OK;
// Symbol: ?GetPages@XSpecifyPropertyPages@COleControl@@UEAAJPEAUtagCAUUID@@@Z
extern "C" long MS_ABI impl__GetPages_XSpecifyPropertyPages_COleControl__UEAAJPEAUtagCAUUID___Z(
    void* pItf, CAUUID* pPages)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xSpecifyPropertyPages));
    CtlModuleScope state(pThis);
    if (pPages == nullptr) return E_POINTER;
    pPages->cElems = 0;
    pPages->pElems = nullptr;
    ULONG n = 0;
    const CLSID* pIDs =
        CtlVirt<const CLSID* (MS_ABI*)(COleControl*, ULONG&)>(pThis, 0x530)(pThis, n);
    if (n == 0) return S_OK;
    const unsigned long long cb = static_cast<unsigned long long>(n) << 4;
    if (cb > 0xFFFFFFFFull) return E_OUTOFMEMORY;
    void* pMem = ::CoTaskMemAlloc(static_cast<SIZE_T>(cb));
    pPages->pElems = static_cast<GUID*>(pMem);
    if (pMem == nullptr) return E_OUTOFMEMORY;
    pPages->cElems = n;
    if (pIDs != nullptr) std::memcpy(pMem, pIDs, static_cast<size_t>(cb));
    return S_OK;
}

// XPerPropertyBrowsing::GetPredefinedStrings — retail mfc140u 0x1eef90 (this = +0x2b0):
//     if (!pCaStrings || !pCaCookies) return E_POINTER;
//     CStringArray strs; CDWordArray cookies;
//     BOOL b = <virtual 0x458>(dispid, &strs, &cookies);  // OnGetPredefinedStrings
//     if (b) { n = strs.GetSize();
//              if ((UINT)(n-1) > 0x1ffffffe) -> E_OUTOFMEMORY;   (n == 0 included)
//              pElems = CoTaskMemAlloc(n*8); cookies.pElems = CoTaskMemAlloc(n*8);
//              cElems = n for both; each string copied with CoTaskMemAlloc+wcscpy_s,
//              cookies copied; any allocation failure frees everything -> E_OUTOFMEMORY;
//              out-of-range element access -> AfxThrowInvalidArgException }
//     return b ? S_OK : S_FALSE;
// Symbol: ?GetPredefinedStrings@XPerPropertyBrowsing@COleControl@@UEAAJJPEAUtagCALPOLESTR@@PEAUtagCADWORD@@@Z
extern "C" long MS_ABI impl__GetPredefinedStrings_XPerPropertyBrowsing_COleControl__UEAAJJPEAUtagCALPOLESTR__PEAUtagCADWORD___Z(
    void* pItf, long dispid, CALPOLESTR* pCaStringsOut, CADWORD* pCaCookiesOut)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xPerPropertyBrowsing));
    CtlModuleScope state(pThis);
    if (pCaStringsOut == nullptr || pCaCookiesOut == nullptr) return E_POINTER;

    // Retail-sized (0x28-byte) storage for both arrays, constructed and destroyed
    // through the export thunks exactly as the retail frame does.
    alignas(16) unsigned char rawStrings[sizeof(CStringArray) > 0x28 ? sizeof(CStringArray) : 0x28];
    alignas(16) unsigned char rawCookies[sizeof(CDWordArray) > 0x28 ? sizeof(CDWordArray) : 0x28];
    CStringArray* pStrings = reinterpret_cast<CStringArray*>(rawStrings);
    CDWordArray* pCookies = reinterpret_cast<CDWordArray*>(rawCookies);
    impl___0CStringArray__QEAA_XZ(pStrings);
    impl___0CDWordArray__QEAA_XZ(pCookies);

    const int bResult = CtlVirt<int (MS_ABI*)(COleControl*, long, CStringArray*, CDWordArray*)>(
        pThis, 0x458)(pThis, dispid, pStrings, pCookies);
    long hr = bResult ? S_OK : S_FALSE;
    if (bResult) {
        const INT_PTR nStrings = pStrings->GetSize();
        const INT_PTR nCookies = pCookies->GetSize();
        const unsigned int n = static_cast<unsigned int>(nStrings);
        LPOLESTR* pElems = nullptr;
        DWORD* pDw = nullptr;
        if (n - 1u <= 0x1ffffffeu) {
            const SIZE_T cb = static_cast<SIZE_T>(n) * 8;
            pElems = static_cast<LPOLESTR*>(::CoTaskMemAlloc(cb));
            pCaStringsOut->pElems = pElems;
            if (pElems != nullptr) {
                pDw = static_cast<DWORD*>(::CoTaskMemAlloc(cb));
                pCaCookiesOut->pElems = pDw;
                if (pDw == nullptr) ::CoTaskMemFree(pElems);
            }
        }
        if (pElems == nullptr || pDw == nullptr) {
            hr = E_OUTOFMEMORY;
        } else {
            pCaStringsOut->cElems = n;
            pCaCookiesOut->cElems = n;
            for (int i = 0; i < static_cast<int>(n); ++i) {
                if (i >= nStrings) impl__AfxThrowInvalidArgException__YAXXZ();
                const CString& s = pStrings->ElementAt(i);
                const wchar_t* psz = s.GetString();
                LPOLESTR pCopy = nullptr;
                if (psz != nullptr) {
                    const size_t cch = std::wcslen(psz) + 1;
                    pCopy = static_cast<LPOLESTR>(::CoTaskMemAlloc(cch * sizeof(wchar_t)));
                    if (pCopy != nullptr) ::wcscpy_s(pCopy, cch, psz);
                }
                if (pCopy == nullptr) {
                    for (int j = i - 1; j >= 0; --j) ::CoTaskMemFree(pElems[j]);
                    ::CoTaskMemFree(pDw);
                    ::CoTaskMemFree(pElems);
                    hr = E_OUTOFMEMORY;
                    break;
                }
                pElems[i] = pCopy;
                if (i >= nCookies) impl__AfxThrowInvalidArgException__YAXXZ();
                pDw[i] = pCookies->GetAt(i);
            }
        }
    }
    impl___1CDWordArray__UEAA_XZ(pCookies);
    impl___1CStringArray__UEAA_XZ(pStrings);
    return hr;
}

// XPerPropertyBrowsing::GetPredefinedValue — retail mfc140u 0x1ef350 (this = +0x2b0):
//     return <virtual 0x460>(dispid, dwCookie, pVarOut) ? S_OK : E_FAIL;  // OnGetPredefinedValue
// Symbol: ?GetPredefinedValue@XPerPropertyBrowsing@COleControl@@UEAAJJKPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__GetPredefinedValue_XPerPropertyBrowsing_COleControl__UEAAJJKPEAUtagVARIANT___Z(
    void* pItf, long dispid, unsigned long dwCookie, VARIANT* pVarOut)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xPerPropertyBrowsing));
    CtlModuleScope state(pThis);
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, long, unsigned long, VARIANT*)>(
        pThis, 0x460)(pThis, dispid, dwCookie, pVarOut);
    return b ? S_OK : E_FAIL;
}

// XViewObject::GetRect (IViewObjectEx) — retail mfc140u 0x1f6360:
//     return <virtual 0x3e0>(dwAspect, pRect) ? S_OK : DV_E_DVASPECT;
// Symbol: ?GetRect@XViewObject@COleControl@@UEAAJKPEAU_RECTL@@@Z
extern "C" long MS_ABI impl__GetRect_XViewObject_COleControl__UEAAJKPEAU_RECTL___Z(
    void* pItf, unsigned long dwAspect, RECTL* pRect)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, unsigned long, RECTL*)>(pThis, 0x3e0)(
        pThis, dwAspect, pRect);
    return b ? S_OK : static_cast<long>(0x8004006BL);  // DV_E_DVASPECT
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?GetSizeMax@XPersistMemory@COleControl@@UEAAJPEAK@Z
extern "C" long MS_ABI impl__GetSizeMax_XPersistMemory_COleControl__UEAAJPEAK_Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?GetSizeMax@XPersistStreamInit@COleControl@@UEAAJPEAT_ULARGE_INTEGER@@@Z
extern "C" long MS_ABI impl__GetSizeMax_XPersistStreamInit_COleControl__UEAAJPEAT_ULARGE_INTEGER___Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// XOleObject::GetUserClassID — retail mfc140u 0x1e73e0: tail-calls
// <virtual 0x300>(pClsid) (COleControl::GetClassID) and returns its HRESULT.
// Symbol: ?GetUserClassID@XOleObject@COleControl@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetUserClassID_XOleObject_COleControl__UEAAJPEAU_GUID___Z(
    void* pItf, GUID* pClsid)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    return CtlVirt<long (MS_ABI*)(COleControl*, GUID*)>(pThis, 0x300)(pThis, pClsid);
}

// XOleObject::GetUserType — retail mfc140u 0x1e7400 (dwFormOfType unused):
//     TCHAR sz[256]; GetUserType(sz);
//     *ppszUserType = <CoTaskMemAlloc copy of sz>;      // unexported u 0x1e77b4
//     return S_OK;
// Symbol: ?GetUserType@XOleObject@COleControl@@UEAAJKPEAPEA_W@Z
extern "C" long MS_ABI impl__GetUserType_XOleObject_COleControl__UEAAJKPEAPEA_W_Z(
    void* pItf, unsigned long /*dwFormOfType*/, wchar_t** ppszUserType)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    CtlModuleScope state(pThis);
    wchar_t sz[256];
    impl__GetUserType_COleControl__IEAAXPEA_W_Z(pThis, sz);
    *ppszUserType = W3_TaskStrDup(sz);
    return S_OK;
}

// XViewObject::GetViewStatus — retail mfc140u 0x1f6390:
//     *pdwStatus = <virtual 0x3e8>(); return S_OK;     // OnGetViewStatus
// Symbol: ?GetViewStatus@XViewObject@COleControl@@UEAAJPEAK@Z
extern "C" long MS_ABI impl__GetViewStatus_XViewObject_COleControl__UEAAJPEAK_Z(
    void* pItf, unsigned long* pdwStatus)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    *pdwStatus = CtlVirt<unsigned long (MS_ABI*)(COleControl*)>(pThis, 0x3e8)(pThis);
    return S_OK;
}

// XOleInPlaceActiveObject::GetWindow — retail mfc140u 0x1e5b90: adjusts `this`
// by -8 to the sibling XOleInPlaceObject (+0x280) and tail-calls its
// IOleWindow::GetWindow (vtable slot 3).
// Symbol: ?GetWindow@XOleInPlaceActiveObject@COleControl@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceActiveObject_COleControl__UEAAJPEAPEAUHWND_____Z(
    void* pItf, HWND* phwnd)
{
    void* pInPlace = static_cast<char*>(pItf) - 8;
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, HWND*)>(pInPlace, 3)(pInPlace, phwnd);
}

// XOleInPlaceObject::GetWindow — retail mfc140u 0x1e5610 (no module-state switch):
//     HWND h = NULL;
//     if (m_bInPlaceActive) h = (m_pReflect ? m_pReflect : this)->m_hWnd;
//     *phwnd = h; return h ? S_OK : E_FAIL;
// Symbol: ?GetWindow@XOleInPlaceObject@COleControl@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceObject_COleControl__UEAAJPEAPEAUHWND_____Z(
    void* pItf, HWND* phwnd)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleInPlaceObject));
    HWND h = nullptr;
    if (pThis->m_bInPlaceActive) {
        CWnd* pWnd = pThis->m_pReflect != nullptr ? pThis->m_pReflect : pThis;
        h = pWnd->m_hWnd;
    }
    *phwnd = h;
    return h != nullptr ? S_OK : E_FAIL;
}

// Symbol: ?HandsOffStorage@XPersistStorage@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__HandsOffStorage_XPersistStorage_COleControl__UEAAJXZ(void* iface)
{
    // Retail mfc140u 0x1f3220.
    return CtlDefPersistStorage(CtlFromIface(iface, offsetof(COleControl, m_xPersistStorage)))->HandsOffStorage();
}

// XOleInPlaceObject::InPlaceDeactivate — retail mfc140u 0x1e5650:
//     if (!m_bInPlaceActive) return S_OK;
//     m_bInPlaceActive = FALSE;
//     if (m_bUIActive) this_itf->UIDeactivate();          // IOleInPlaceObject slot 6
//     if (m_bInPlaceSiteEx && (<virtual 0x478>() & 8)) {  // GetControlFlags & noFlickerActivate
//         if (!m_bInPlaceSiteWndless) { ::UpdateWindow(m_hWnd); <virtual 0x500>(); }
//         m_pInPlaceSiteEx->OnInPlaceDeactivateEx(TRUE);  // slot 16
//     } else {
//         <virtual 0x500>();
//         m_pInPlaceSite->OnInPlaceDeactivate();          // slot 11
//     }
//     return S_OK;
// Symbol: ?InPlaceDeactivate@XOleInPlaceObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__InPlaceDeactivate_XOleInPlaceObject_COleControl__UEAAJXZ(void* pItf)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleInPlaceObject));
    CtlModuleScope state(pThis);
    if (!pThis->m_bInPlaceActive) return S_OK;
    pThis->m_bInPlaceActive = 0;
    if (pThis->m_bUIActive)
        ComSlot<long (STDMETHODCALLTYPE*)(void*)>(pItf, 6)(pItf);
    using VoidFn = void (MS_ABI*)(COleControl*);
    if (pThis->m_bInPlaceSiteEx &&
        (CtlVirt<unsigned long (MS_ABI*)(COleControl*)>(pThis, 0x478)(pThis) & 8)) {
        if (!pThis->m_bInPlaceSiteWndless) {
            ::UpdateWindow(pThis->m_hWnd);
            CtlVirt<VoidFn>(pThis, 0x500)(pThis);
        }
        void* pSite = pThis->m_pInPlaceSite;
        ComSlot<long (STDMETHODCALLTYPE*)(void*, BOOL)>(pSite, 16)(pSite, TRUE);
    } else {
        CtlVirt<VoidFn>(pThis, 0x500)(pThis);
        void* pSite = pThis->m_pInPlaceSite;
        ComSlot<long (STDMETHODCALLTYPE*)(void*)>(pSite, 11)(pSite);
    }
    return S_OK;
}

// XOleCache::InitCache — retail mfc140u 0x1def30: lazy m_pDefIOleCache, then
// tail-calls IOleCache::InitCache (slot 6).
// Symbol: ?InitCache@XOleCache@COleControl@@UEAAJPEAUIDataObject@@@Z
extern "C" long MS_ABI impl__InitCache_XOleCache_COleControl__UEAAJPEAUIDataObject___Z(
    void* pItf, IDataObject* pDataObject)
{
    void* pCache = W4_DefOleCache(CtlFromIface(pItf, offsetof(COleControl, m_xOleCache)));
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, IDataObject*)>(pCache, 6)(pCache, pDataObject);
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?InitFromData@XOleObject@COleControl@@UEAAJPEAUIDataObject@@HK@Z
extern "C" long MS_ABI impl__InitFromData_XOleObject_COleControl__UEAAJPEAUIDataObject__HK_Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// Symbol: ?InitNew@XPersistMemory@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__InitNew_XPersistMemory_COleControl__UEAAJXZ(void* iface)
{
    // Retail mfc140u 0x1f3620.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistMemory));
    CtlModuleScope state(control);
    CtlResetPersistence(control);
    return S_OK;
}

// Symbol: ?InitNew@XPersistPropertyBag@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__InitNew_XPersistPropertyBag_COleControl__UEAAJXZ(void* iface)
{
    // Retail mfc140u 0x1e84c0.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistPropertyBag));
    CtlModuleScope state(control);
    CtlResetPersistence(control);
    return S_OK;
}

// Symbol: ?InitNew@XPersistStorage@COleControl@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__InitNew_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(void* iface, IStorage* storage)
{
    // Retail mfc140u 0x1f2e60 ignores the default handler's result.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStorage));
    CtlModuleScope state(control);
    CtlDefPersistStorage(control)->InitNew(storage);
    CtlResetPersistence(control);
    return S_OK;
}

// Symbol: ?InitNew@XPersistStreamInit@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__InitNew_XPersistStreamInit_COleControl__UEAAJXZ(void* iface)
{
    // Retail mfc140u 0x1f33e0.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStreamInit));
    CtlModuleScope state(control);
    CtlResetPersistence(control);
    return S_OK;
}

// Symbol: ?IsDirty@XPersistMemory@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistMemory_COleControl__UEAAJXZ(void* iface)
{
    // Retail mfc140u 0x1f34f0.
    return CtlFromIface(iface, offsetof(COleControl, m_xPersistMemory))->m_bModified ? S_OK : S_FALSE;
}

// Symbol: ?IsDirty@XPersistStorage@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistStorage_COleControl__UEAAJXZ(void* iface)
{
    // Retail mfc140u 0x1f2e00: only S_OK makes the handler dirty.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStorage));
    HRESULT result = CtlDefPersistStorage(control)->IsDirty();
    return result == S_OK || control->m_bModified ? S_OK : S_FALSE;
}

// Symbol: ?IsDirty@XPersistStreamInit@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistStreamInit_COleControl__UEAAJXZ(void* iface)
{
    // Retail mfc140u 0x1f3300.
    return CtlFromIface(iface, offsetof(COleControl, m_xPersistStreamInit))->m_bModified ? S_OK : S_FALSE;
}

// Symbol: ?IsUpToDate@XOleObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__IsUpToDate_XOleObject_COleControl__UEAAJXZ() {
    return 0;
}

// Symbol: ?Load@XPersistMemory@COleControl@@UEAAJPEAXK@Z
extern "C" long MS_ABI impl__Load_XPersistMemory_COleControl__UEAAJPEAXK_Z(void* iface, void* buffer, unsigned long size)
{
    // Retail mfc140u 0x1f3500.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistMemory));
    CtlModuleScope state(control);
    HRESULT result = S_OK;
    try {
        CMemFile file(static_cast<BYTE*>(buffer), size, 0);
        CtlPersistenceArchive archive(&file, CArchive::load);
        CtlVirt<void (MS_ABI*)(COleControl*, CArchive*)>(control, 0x10)(control, &archive);
    } catch (CException* error) {
        // XPersistMemory::Load catch funclet at retail 0x2c0f92.
        CtlVirt<void (MS_ABI*)(COleControl*)>(control, 0x2e8)(control);
        control->m_bInitialized = TRUE;
        result = CtlExceptionResult(error);
    }
    CtlFinishLoad(control);
    return result;
}

// Symbol: ?Load@XPersistPropertyBag@COleControl@@UEAAJPEAUIPropertyBag@@PEAUIErrorLog@@@Z
extern "C" long MS_ABI impl__Load_XPersistPropertyBag_COleControl__UEAAJPEAUIPropertyBag__PEAUIErrorLog___Z(void* iface, IPropertyBag* bag, IErrorLog* log)
{
    // Retail mfc140u 0x1e8560: unlike stream loading, leaves CountOnAmbients alone.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistPropertyBag));
    CtlModuleScope state(control);
    if (!bag) return E_INVALIDARG;
    HRESULT result = S_OK;
    try {
        CtlBagExchange exchange(bag, log, TRUE, FALSE);
        CtlVirt<void (MS_ABI*)(COleControl*, CPropExchange*)>(control, 0x2e0)(control, exchange.Get());
    } catch (CException* error) {
        result = CtlExceptionResult(error);
    }
    impl__BoundPropertyChanged_COleControl__QEAAXJ_Z(control, -1);
    impl__InvalidateControl_COleControl__QEAAXPEBUtagRECT__H_Z(control, nullptr, TRUE);
    control->m_bModified = FALSE;
    control->m_bInitialized = TRUE;
    W3_CacheQuickActivateAmbients(nullptr);
    return result;
}

// Symbol: ?Load@XPersistStorage@COleControl@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__Load_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(void* iface, IStorage* storage)
{
    // Retail mfc140u 0x1f2f20: property sets and ordinary Contents streams.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStorage));
    CtlModuleScope state(control);
    if (!storage) return E_INVALIDARG;
    CLIPFORMAT format;
    GUID id;
    HRESULT result;
    if (SUCCEEDED(::ReadFmtUserTypeStg(storage, &format, nullptr)) && CtlPropertySetId(format, &id)) {
        STGMEDIUM medium = {};
        medium.tymed = TYMED_ISTORAGE;
        medium.pstg = storage;
        FORMATETC formatEtc = {};
        result = impl__SetPropsetData_COleControl__IEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__AEBU_GUID___Z(control, &formatEtc, &medium, &id) ? S_OK : E_FAIL;
    } else {
        IStream* stream = nullptr;
        result = storage->OpenStream(L"Contents", nullptr, 0x10, 0, &stream);
        if (stream) {
            result = impl__LoadState_COleControl__IEAAJPEAUIStream___Z(control, stream);
            stream->Release();
        }
    }
    CtlDefPersistStorage(control)->Load(storage);
    return result;
}

// Symbol: ?Load@XPersistStreamInit@COleControl@@UEAAJPEAUIStream@@@Z
extern "C" long MS_ABI impl__Load_XPersistStreamInit_COleControl__UEAAJPEAUIStream___Z(void* iface, IStream* stream)
{
    // Retail mfc140u 0x1f3310.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStreamInit));
    CtlModuleScope state(control);
    return stream ? impl__LoadState_COleControl__IEAAJPEAUIStream___Z(control, stream) : E_INVALIDARG;
}

// XPerPropertyBrowsing::MapPropertyToPage — retail mfc140u 0x1eee90 (this = +0x2b0):
//     CLSID clsid = GUID_NULL; BOOL bPageOptional = FALSE;
//     BOOL b = <virtual 0x450>(dispid, &clsid, &bPageOptional);   // OnMapPropertyToPage
//     if (pClsid) *pClsid = b ? clsid : GUID_NULL;
//     return b ? (bPageOptional ? S_OK : S_FALSE) : PERPROP_E_NOPAGEAVAILABLE;
// (the `sete cl` on bPageOptional == 0 yields 1 = S_FALSE for a mandatory page.)
// Symbol: ?MapPropertyToPage@XPerPropertyBrowsing@COleControl@@UEAAJJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__MapPropertyToPage_XPerPropertyBrowsing_COleControl__UEAAJJPEAU_GUID___Z(
    void* pItf, long dispid, GUID* pClsid)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xPerPropertyBrowsing));
    CtlModuleScope state(pThis);
    CLSID clsid = GUID_NULL;
    BOOL bPageOptional = FALSE;
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, long, CLSID*, BOOL*)>(pThis, 0x450)(
        pThis, dispid, &clsid, &bPageOptional);
    if (pClsid != nullptr) *pClsid = b ? clsid : GUID_NULL;
    if (!b) return static_cast<long>(0x80040200L);  // PERPROP_E_NOPAGEAVAILABLE
    return bPageOptional == 0 ? S_FALSE : S_OK;
}

// XEventConnPt::OnAdvise — retail mfc140u 0x1df1b0.  `this` is the
// CConnectionPoint at +0x2d0:  <virtual 0x338>(bAdvise)   // OnEventAdvise
// Symbol: ?OnAdvise@XEventConnPt@COleControl@@UEAAXH@Z
extern "C" void MS_ABI impl__OnAdvise_XEventConnPt_COleControl__UEAAXH_Z(void* pConnPt, int bAdvise)
{
    COleControl* pThis = CtlFromIface(pConnPt, offsetof(COleControl, m_xEventConnPt));
    CtlModuleScope state(pThis);
    CtlVirt<void (MS_ABI*)(COleControl*, int)>(pThis, 0x338)(pThis, bAdvise);
}

// XOleControl::OnAmbientPropertyChange — retail mfc140u 0x1e1950:
//     if (dispid == DISPID_AMBIENT_UIDEAD || dispid == DISPID_UNKNOWN)
//         m_bUIDead = (BYTE)AmbientUIDead();
//     <virtual 0x3a8>(dispid);  return S_OK;                // OnAmbientPropertyChange
// Symbol: ?OnAmbientPropertyChange@XOleControl@COleControl@@UEAAJJ@Z
extern "C" long MS_ABI impl__OnAmbientPropertyChange_XOleControl_COleControl__UEAAJJ_Z(
    void* pItf, long dispid)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleControl));
    CtlModuleScope state(pThis);
    if (dispid == -710 || dispid == -1)
        pThis->m_bUIDead = static_cast<unsigned char>(impl__AmbientUIDead_COleControl__QEAAHXZ(pThis)) & 1;
    CtlVirt<void (MS_ABI*)(COleControl*, long)>(pThis, 0x3a8)(pThis, dispid);
    return S_OK;
}

// XFontNotification::OnChanged — retail mfc140u 0x1ee4c0 (this = +0x2b8; dispid
// is ignored):  <virtual 0x388>();  m_bModified = TRUE;
//               BoundPropertyChanged(DISPID_FONT);  return S_OK;
// Symbol: ?OnChanged@XFontNotification@COleControl@@UEAAJJ@Z
extern "C" long MS_ABI impl__OnChanged_XFontNotification_COleControl__UEAAJJ_Z(
    void* pItf, long /*dispid*/)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xFontNotification));
    CtlModuleScope state(pThis);
    CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x388)(pThis);
    pThis->m_bModified = 1;
    impl__BoundPropertyChanged_COleControl__QEAAXJ_Z(pThis, -512 /* DISPID_FONT */);
    return S_OK;
}

// XOleInPlaceActiveObject::OnDocWindowActivate — retail mfc140u 0x1e5c50:
//     if (fActivate && m_bUIActive) <virtual 0x510>(); else <virtual 0x3c8>();
//     return S_OK;
// Symbol: ?OnDocWindowActivate@XOleInPlaceActiveObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__OnDocWindowActivate_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(
    void* pItf, int fActivate)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleInPlaceActiveObject));
    CtlModuleScope state(pThis);
    const size_t slot = (fActivate && pThis->m_bUIActive) ? 0x510 : 0x3c8;
    CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, slot)(pThis);
    return S_OK;
}

// Symbol: ?OnFrameWindowActivate@XOleInPlaceActiveObject@COleControl@@UEAAJH@Z
extern "C" long MS_ABI impl__OnFrameWindowActivate_XOleInPlaceActiveObject_COleControl__UEAAJH_Z(int p0) {
    return 0;
}

// XPointerInactive::OnInactiveMouseMove — retail mfc140u 0x1e6420:
//     <virtual 0x490>(pRectBounds, x, y, dwMouseMsg); return S_OK;
// Symbol: ?OnInactiveMouseMove@XPointerInactive@COleControl@@UEAAJPEBUtagRECT@@JJK@Z
extern "C" long MS_ABI impl__OnInactiveMouseMove_XPointerInactive_COleControl__UEAAJPEBUtagRECT__JJK_Z(
    void* pItf, const RECT* pRectBounds, long x, long y, unsigned long dwMouseMsg)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xPointerInactive));
    CtlVirt<void (MS_ABI*)(COleControl*, const RECT*, long, long, unsigned long)>(pThis, 0x490)(
        pThis, pRectBounds, x, y, dwMouseMsg);
    return S_OK;
}

// XPointerInactive::OnInactiveSetCursor — retail mfc140u 0x1e63e0:
//     return <virtual 0x488>(pRectBounds, x, y, dwMouseMsg, bSetAlways) ? S_OK : S_FALSE;
// Symbol: ?OnInactiveSetCursor@XPointerInactive@COleControl@@UEAAJPEBUtagRECT@@JJKH@Z
extern "C" long MS_ABI impl__OnInactiveSetCursor_XPointerInactive_COleControl__UEAAJPEBUtagRECT__JJKH_Z(
    void* pItf, const RECT* pRectBounds, long x, long y, unsigned long dwMouseMsg, int bSetAlways)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xPointerInactive));
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, const RECT*, long, long, unsigned long, int)>(
        pThis, 0x488)(pThis, pRectBounds, x, y, dwMouseMsg, bSetAlways);
    return b ? S_OK : S_FALSE;
}

// XOleControl::OnMnemonic — retail mfc140u 0x1e18f0:
//     <virtual 0x3a0>(pMsg); return S_OK;                   // OnMnemonic
// Symbol: ?OnMnemonic@XOleControl@COleControl@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__OnMnemonic_XOleControl_COleControl__UEAAJPEAUtagMSG___Z(void* pItf, MSG* pMsg)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleControl));
    CtlModuleScope state(pThis);
    CtlVirt<void (MS_ABI*)(COleControl*, MSG*)>(pThis, 0x3a0)(pThis, pMsg);
    return S_OK;
}

// Symbol: ?OnRequestEdit@XFontNotification@COleControl@@UEAAJJ@Z
extern "C" long MS_ABI impl__OnRequestEdit_XFontNotification_COleControl__UEAAJJ_Z(long p0) {
    return 0;
}

// XOleInPlaceObject::OnWindowMessage (IOleInPlaceObjectWindowless) — retail
// mfc140u 0x1e64f0 (no module-state switch):
//     return <virtual 0x498>(msg, wParam, lParam, plResult) ? S_OK : S_FALSE;
// Symbol: ?OnWindowMessage@XOleInPlaceObject@COleControl@@UEAAJI_K_JPEA_J@Z
extern "C" long MS_ABI impl__OnWindowMessage_XOleInPlaceObject_COleControl__UEAAJI_K_JPEA_J_Z(
    void* pItf, unsigned int msg, unsigned long long wParam, long long lParam, long long* plResult)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleInPlaceObject));
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, unsigned int, unsigned long long,
                                        long long, long long*)>(pThis, 0x498)(
        pThis, msg, wParam, lParam, plResult);
    return b ? S_OK : S_FALSE;
}

// XDataObject::QueryGetData — retail mfc140u 0x1e2e30: forwards to
// GetDataSource()->m_xDataObject.QueryGetData (E_OUTOFMEMORY if none).
// Symbol: ?QueryGetData@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@@Z
extern "C" long MS_ABI impl__QueryGetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC___Z(void* pItf, FORMATETC* format)
{
    auto* source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(
        CtlFromIface(pItf, offsetof(COleControl, m_xDataObject)));
    if (!source) return E_OUTOFMEMORY;
    void* dataObject = &source->m_xDataObject;
    return ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, FORMATETC*)>(dataObject, 5)(dataObject, format);
}

// XViewObject::QueryHitPoint — retail mfc140u 0x1f63c0:
//     return <virtual 0x3f0>(dwAspect, pRectBounds, ptlLoc, lCloseHint, pHitResult)
//            ? S_OK : E_FAIL;
// Symbol: ?QueryHitPoint@XViewObject@COleControl@@UEAAJKPEBUtagRECT@@UtagPOINT@@JPEAK@Z
extern "C" long MS_ABI impl__QueryHitPoint_XViewObject_COleControl__UEAAJKPEBUtagRECT__UtagPOINT__JPEAK_Z(
    void* pItf, unsigned long dwAspect, const RECT* pRectBounds, POINT ptlLoc, long lCloseHint,
    unsigned long* pHitResult)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, unsigned long, const RECT*, POINT, long,
                                        unsigned long*)>(pThis, 0x3f0)(
        pThis, dwAspect, pRectBounds, ptlLoc, lCloseHint, pHitResult);
    return b ? S_OK : E_FAIL;
}

// XViewObject::QueryHitRect — retail mfc140u 0x1f6400:
//     return <virtual 0x3f8>(dwAspect, pRectBounds, prcLoc, lCloseHint, pHitResult)
//            ? S_OK : E_FAIL;
// Symbol: ?QueryHitRect@XViewObject@COleControl@@UEAAJKPEBUtagRECT@@0JPEAK@Z
extern "C" long MS_ABI impl__QueryHitRect_XViewObject_COleControl__UEAAJKPEBUtagRECT__0JPEAK_Z(
    void* pItf, unsigned long dwAspect, const RECT* pRectBounds, const RECT* prcLoc,
    long lCloseHint, unsigned long* pHitResult)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, unsigned long, const RECT*, const RECT*,
                                        long, unsigned long*)>(pThis, 0x3f8)(
        pThis, dwAspect, pRectBounds, prcLoc, lCloseHint, pHitResult);
    return b ? S_OK : E_FAIL;
}

// XEventConnPt::QuerySinkInterface — retail mfc140u 0x1df230 (`this` = +0x2d0):
//     *ppv = NULL;
//     hr = pUnkSink->QueryInterface(*m_piidEvents, ppv);
//     if (FAILED(hr)) hr = pUnkSink->QueryInterface(IID_IDispatch, ppv);
// Symbol: ?QuerySinkInterface@XEventConnPt@COleControl@@UEAAJPEAUIUnknown@@PEAPEAX@Z
extern "C" long MS_ABI impl__QuerySinkInterface_XEventConnPt_COleControl__UEAAJPEAUIUnknown__PEAPEAX_Z(
    void* pConnPt, IUnknown* pUnkSink, void** ppInterface)
{
    COleControl* pThis = CtlFromIface(pConnPt, offsetof(COleControl, m_xEventConnPt));
    *ppInterface = nullptr;
    long hr = pUnkSink->QueryInterface(*pThis->m_piidEvents, ppInterface);
    if (hr < 0) hr = pUnkSink->QueryInterface(IID_IDispatch, ppInterface);
    return hr;
}

// XQuickActivate::QuickActivate — retail mfc140u 0x1f37e0 (this = +0x2c0):
//     IOleObject* pOleObj = NULL;
//     hr = m_pOuterUnknown ? m_pOuterUnknown->QueryInterface(IID_IOleObject, &pOleObj)
//                          : InternalQueryInterface(&IID_IOleObject, &pOleObj);
//     if (FAILED(hr)) return hr;
//     <thread-local ambient cache>.Cache(pQaContainer);        // u 0x1f36d4
//     pOleObj->SetClientSite(pQaContainer->pClientSite);
//     if (pQaContainer->pAdviseSink) pOleObj->Advise(pQaContainer->pAdviseSink, &dwTmp);
//     if (pQaContainer->pPropertyNotifySink)
//         m_xPropConnPt.Advise(sink, &pQaControl->dwPropNotifyCookie);   // this+0x388
//     if (pQaContainer->pUnkEventSink)
//         m_xEventConnPt.Advise(sink, &pQaControl->dwEventCookie);       // this+0x328
//     if (SUCCEEDED(QI(IID_IViewObjectEx, &pView))) {
//         pView->GetViewStatus(&pQaControl->dwViewStatus);
//         if (pQaContainer->pAdviseSink) pView->SetAdvise(DVASPECT_CONTENT, 0, pAdviseSink);
//         pView->Release();
//     } else pQaControl->dwViewStatus = 0;
//     pOleObj->GetMiscStatus(DVASPECT_CONTENT, &pQaControl->dwMiscStatus);
//     pOleObj->Release();  return S_OK;
// Symbol: ?QuickActivate@XQuickActivate@COleControl@@UEAAJPEAUtagQACONTAINER@@PEAUtagQACONTROL@@@Z
extern "C" long MS_ABI impl__QuickActivate_XQuickActivate_COleControl__UEAAJPEAUtagQACONTAINER__PEAUtagQACONTROL___Z(
    void* pItf, QACONTAINER* pQaContainer, QACONTROL* pQaControl)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xQuickActivate));
    IOleObject* pOleObj = nullptr;
    long hr = W3_QueryControl(pThis, IID_IOleObject, reinterpret_cast<void**>(&pOleObj));
    if (hr < 0) return hr;
    W3_CacheQuickActivateAmbients(pQaContainer);
    pOleObj->SetClientSite(pQaContainer->pClientSite);
    if (pQaContainer->pAdviseSink != nullptr) {
        DWORD dwCookie;
        pOleObj->Advise(pQaContainer->pAdviseSink, &dwCookie);
    }
    using AdviseFn = long (STDMETHODCALLTYPE*)(void*, IUnknown*, DWORD*);
    if (pQaContainer->pPropertyNotifySink != nullptr) {
        void* pCP = &pThis->m_xPropConnPt.m_xConnPtVftable;
        ComSlot<AdviseFn>(pCP, 5)(pCP, pQaContainer->pPropertyNotifySink,
                                  &pQaControl->dwPropNotifyCookie);
    }
    if (pQaContainer->pUnkEventSink != nullptr) {
        void* pCP = &pThis->m_xEventConnPt.m_xConnPtVftable;
        ComSlot<AdviseFn>(pCP, 5)(pCP, pQaContainer->pUnkEventSink, &pQaControl->dwEventCookie);
    }
    IViewObjectEx* pView = nullptr;
    if (W3_QueryControl(pThis, IID_IViewObjectEx, reinterpret_cast<void**>(&pView)) >= 0) {
        pView->GetViewStatus(&pQaControl->dwViewStatus);
        if (pQaContainer->pAdviseSink != nullptr)
            pView->SetAdvise(DVASPECT_CONTENT, 0, pQaContainer->pAdviseSink);
        pView->Release();
    } else {
        pQaControl->dwViewStatus = 0;
    }
    pOleObj->GetMiscStatus(DVASPECT_CONTENT, &pQaControl->dwMiscStatus);
    pOleObj->Release();
    return S_OK;
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?ReactivateAndUndo@XOleInPlaceObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__ReactivateAndUndo_XOleInPlaceObject_COleControl__UEAAJXZ(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// Symbol: ?ResizeBorder@XOleInPlaceActiveObject@COleControl@@UEAAJPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" long MS_ABI impl__ResizeBorder_XOleInPlaceActiveObject_COleControl__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(const void* /*struct*/* p0, void* /*struct*/* p1, int p2) {
    return 0;
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?Save@XPersistMemory@COleControl@@UEAAJPEAXHK@Z
extern "C" long MS_ABI impl__Save_XPersistMemory_COleControl__UEAAJPEAXHK_Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// Symbol: ?Save@XPersistPropertyBag@COleControl@@UEAAJPEAUIPropertyBag@@HH@Z
extern "C" long MS_ABI impl__Save_XPersistPropertyBag_COleControl__UEAAJPEAUIPropertyBag__HH_Z(void* iface, IPropertyBag* bag, int clearDirty, int saveAll)
{
    // Retail mfc140u 0x1e8690 clears dirty state even after a caught exception.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistPropertyBag));
    CtlModuleScope state(control);
    if (!bag) return E_INVALIDARG;
    HRESULT result = S_OK;
    try {
        CtlBagExchange exchange(bag, nullptr, FALSE, saveAll);
        CtlVirt<void (MS_ABI*)(COleControl*, CPropExchange*)>(control, 0x2e0)(control, exchange.Get());
    } catch (CException* error) {
        result = CtlExceptionResult(error);
    }
    if (clearDirty) control->m_bModified = FALSE;
    return result;
}

// Symbol: ?Save@XPersistStorage@COleControl@@UEAAJPEAUIStorage@@H@Z
extern "C" long MS_ABI impl__Save_XPersistStorage_COleControl__UEAAJPEAUIStorage__H_Z(void* iface, IStorage* storage, int sameAsLoad)
{
    // Retail mfc140u 0x1f3090: same-storage saves ask this interface's IsDirty.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStorage));
    CtlModuleScope state(control);
    if (!storage) return E_INVALIDARG;
    if (sameAsLoad && ComSlot<HRESULT (MS_ABI*)(void*)>(iface, 4)(iface) != S_OK) return S_OK;
    IStream* stream = nullptr;
    HRESULT result = storage->CreateStream(L"Contents", 0x1012, 0, 0, &stream);
    if (stream) {
        result = impl__SaveState_COleControl__IEAAJPEAUIStream___Z(control, stream);
        if (sameAsLoad) control->m_bModified = FALSE;
        stream->Release();
    }
    CtlDefPersistStorage(control)->Save(storage, sameAsLoad);
    return result;
}

// Symbol: ?Save@XPersistStreamInit@COleControl@@UEAAJPEAUIStream@@H@Z
extern "C" long MS_ABI impl__Save_XPersistStreamInit_COleControl__UEAAJPEAUIStream__H_Z(void* iface, IStream* stream, int clearDirty)
{
    // Retail mfc140u 0x1f3370.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStreamInit));
    CtlModuleScope state(control);
    if (!stream) return E_INVALIDARG;
    HRESULT result = impl__SaveState_COleControl__IEAAJPEAUIStream___Z(control, stream);
    if (clearDirty) control->m_bModified = FALSE;
    return result;
}

// Symbol: ?SaveCompleted@XPersistStorage@COleControl@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__SaveCompleted_XPersistStorage_COleControl__UEAAJPEAUIStorage___Z(void* iface, IStorage* storage)
{
    // Retail mfc140u 0x1f31c0: obtain handler before clearing modified.
    COleControl* control = CtlFromIface(iface, offsetof(COleControl, m_xPersistStorage));
    IPersistStorage* handler = CtlDefPersistStorage(control);
    if (storage) control->m_bModified = FALSE;
    return handler->SaveCompleted(storage);
}

// XViewObject::SetAdvise — retail mfc140u 0x1f61f0:
//     if (!m_pAdviseInfo) m_pAdviseInfo = new (zeroed 16-byte record);
//     if (!m_pAdviseInfo) return E_OUTOFMEMORY;
//     if (info->pSink) info->pSink->Release();
//     info->aspects = aspects; info->advf = advf; info->pSink = pAdvSink;
//     if (pAdvSink) pAdvSink->AddRef();
//     return S_OK;
// Symbol: ?SetAdvise@XViewObject@COleControl@@UEAAJKKPEAUIAdviseSink@@@Z
extern "C" long MS_ABI impl__SetAdvise_XViewObject_COleControl__UEAAJKKPEAUIAdviseSink___Z(
    void* pItf, unsigned long aspects, unsigned long advf, IAdviseSink* pAdvSink)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xViewObject));
    if (pThis->m_pAdviseInfo == nullptr)
        pThis->m_pAdviseInfo = new (std::nothrow) W4_AdviseInfo{0, 0, nullptr};
    W4_AdviseInfo* pInfo = static_cast<W4_AdviseInfo*>(pThis->m_pAdviseInfo);
    if (pInfo == nullptr) return E_OUTOFMEMORY;
    if (pInfo->m_pAdvSink != nullptr) pInfo->m_pAdvSink->Release();
    pInfo->m_dwAspects = aspects;
    pInfo->m_dwAdvf = advf;
    pInfo->m_pAdvSink = pAdvSink;
    if (pAdvSink != nullptr) pAdvSink->AddRef();
    return S_OK;
}

// XOleObject::SetClientSite — retail mfc140u 0x1e6e10:
//     if (pClientSite) pClientSite->AddRef();
//     RELEASE(m_pClientSite); m_pClientSite = pClientSite;
//     m_ambientDispDriver.ReleaseDispatch();
//     if (pClientSite) {
//         BOOL b;
//         m_bAutoClip   = GetAmbientProperty(DISPID_AMBIENT_AUTOCLIP, VT_BOOL, &b) ? b : 0;
//         m_bMsgReflect = GetAmbientProperty(DISPID_AMBIENT_MESSAGEREFLECT, VT_BOOL, &b) ? b : 0;
//         m_bUIDead     = (BYTE)AmbientUIDead();
//     }
//     RELEASE(m_pInPlaceSite);
//     RELEASE(m_pControlSite);      m_pControlSite = QI(pClientSite, IID_IOleControlSite);
//     RELEASE(m_pSimpleFrameSite);  m_pSimpleFrameSite =
//         (pClientSite && m_bSimpleFrame) ? QI(pClientSite, IID_ISimpleFrameSite) : NULL;
//     <virtual 0x318>();            // OnSetClientSite
//     m_bCountOnAmbients = FALSE;   return S_OK;
// Symbol: ?SetClientSite@XOleObject@COleControl@@UEAAJPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__SetClientSite_XOleObject_COleControl__UEAAJPEAUIOleClientSite___Z(
    void* pItf, IOleClientSite* pClientSite)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    CtlModuleScope state(pThis);
    if (pClientSite != nullptr) pClientSite->AddRef();
    ReleaseIface(reinterpret_cast<void**>(&pThis->m_pClientSite));
    pThis->m_pClientSite = pClientSite;
    impl__ReleaseDispatch_COleDispatchDriver__QEAAXXZ(&pThis->m_ambientDispDriver);
    if (pClientSite != nullptr) {
        BOOL bValue = FALSE;
        int got = impl__GetAmbientProperty_COleControl__QEAAHJGPEAX_Z(pThis, -715, VT_BOOL, &bValue);
        pThis->m_bAutoClip = got ? (bValue & 1) : 0;
        got = impl__GetAmbientProperty_COleControl__QEAAHJGPEAX_Z(pThis, -706, VT_BOOL, &bValue);
        pThis->m_bMsgReflect = got ? (bValue & 1) : 0;
        pThis->m_bUIDead =
            static_cast<unsigned char>(impl__AmbientUIDead_COleControl__QEAAHXZ(pThis)) & 1;
    }
    ReleaseIface(&pThis->m_pInPlaceSite);
    void* p = nullptr;
    if (pClientSite == nullptr || pClientSite->QueryInterface(IID_IOleControlSite, &p) < 0)
        p = nullptr;
    ReleaseIface(&pThis->m_pControlSite);
    pThis->m_pControlSite = p;
    if (pClientSite == nullptr || !pThis->m_bSimpleFrame ||
        pClientSite->QueryInterface(IID_ISimpleFrameSite, &p) < 0)
        p = nullptr;
    ReleaseIface(&pThis->m_pSimpleFrameSite);
    pThis->m_pSimpleFrameSite = p;
    CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x318)(pThis);
    pThis->m_bCountOnAmbients = 0;
    return S_OK;
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?SetColorScheme@XOleObject@COleControl@@UEAAJPEAUtagLOGPALETTE@@@Z
extern "C" long MS_ABI impl__SetColorScheme_XOleObject_COleControl__UEAAJPEAUtagLOGPALETTE___Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// XQuickActivate::SetContentExtent — retail mfc140u 0x1f39a0: adjusts `this`
// to XOleObject (+0x268) and tail-calls IOleObject::SetExtent(DVASPECT_CONTENT,
// pSizel) (vtable slot 17).
// Symbol: ?SetContentExtent@XQuickActivate@COleControl@@UEAAJPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__SetContentExtent_XQuickActivate_COleControl__UEAAJPEAUtagSIZE___Z(
    void* pItf, SIZE* pSizel)
{
    void* pOleObj = static_cast<char*>(pItf) - 0x58;
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, DWORD, SIZE*)>(pOleObj, 17)(
        pOleObj, DVASPECT_CONTENT, pSizel);
}

// XDataObject::SetData — retail mfc140u 0x1e2ec0: forwards to
// GetDataSource()->m_xDataObject.SetData (E_OUTOFMEMORY if none).
// Symbol: ?SetData@XDataObject@COleControl@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" long MS_ABI impl__SetData_XDataObject_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(void* pItf, FORMATETC* format, STGMEDIUM* medium, int release)
{
    auto* source = impl__GetDataSource_COleControl__IEAAPEAVCControlDataSource_1_XZ(
        CtlFromIface(pItf, offsetof(COleControl, m_xDataObject)));
    if (!source) return E_OUTOFMEMORY;
    void* dataObject = &source->m_xDataObject;
    return ComSlot<HRESULT (STDMETHODCALLTYPE*)(void*, FORMATETC*, STGMEDIUM*, BOOL)>(dataObject, 7)(dataObject, format, medium, release);
}

// XOleCache::SetData — retail mfc140u 0x1def90: lazy m_pDefIOleCache, then
// IOleCache::SetData (slot 7).
// Symbol: ?SetData@XOleCache@COleControl@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" long MS_ABI impl__SetData_XOleCache_COleControl__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(
    void* pItf, FORMATETC* pformatetc, STGMEDIUM* pmedium, int fRelease)
{
    void* pCache = W4_DefOleCache(CtlFromIface(pItf, offsetof(COleControl, m_xOleCache)));
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, FORMATETC*, STGMEDIUM*, BOOL)>(pCache, 7)(
        pCache, pformatetc, pmedium, fRelease);
}

// XOleObject::SetExtent — retail mfc140u 0x1e74d0 (no state switch):
//     if (!(dwDrawAspect & DVASPECT_CONTENT)) return E_NOTIMPL;
//     return <virtual 0x320>(lpsizel) ? S_OK : E_FAIL;    // OnSetExtent(LPSIZEL)
// Symbol: ?SetExtent@XOleObject@COleControl@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__SetExtent_XOleObject_COleControl__UEAAJKPEAUtagSIZE___Z(
    void* pItf, unsigned long dwDrawAspect, SIZE* lpsizel)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    if (!(dwDrawAspect & DVASPECT_CONTENT)) return static_cast<long>(0x80004001L);
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, SIZE*)>(pThis, 0x320)(pThis, lpsizel);
    return b ? S_OK : E_FAIL;
}

// Symbol: ?SetHostNames@XOleObject@COleControl@@UEAAJPEB_W0@Z
extern "C" long MS_ABI impl__SetHostNames_XOleObject_COleControl__UEAAJPEB_W0_Z(const wchar_t* p0, const wchar_t* p1) {
    return 0;
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?SetMoniker@XOleObject@COleControl@@UEAAJKPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__SetMoniker_XOleObject_COleControl__UEAAJKPEAUIMoniker___Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// XOleInPlaceObject::SetObjectRects — retail mfc140u 0x1e5840:
//     return <virtual 0x330>(lprcPos, lprcClip) ? S_OK : E_FAIL;   // OnSetObjectRects
// Symbol: ?SetObjectRects@XOleInPlaceObject@COleControl@@UEAAJPEBUtagRECT@@0@Z
extern "C" long MS_ABI impl__SetObjectRects_XOleInPlaceObject_COleControl__UEAAJPEBUtagRECT__0_Z(
    void* pItf, const RECT* lprcPos, const RECT* lprcClip)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleInPlaceObject));
    CtlModuleScope state(pThis);
    const int b = CtlVirt<int (MS_ABI*)(COleControl*, const RECT*, const RECT*)>(pThis, 0x330)(
        pThis, lprcPos, lprcClip);
    return b ? S_OK : E_FAIL;
}

// XOleInPlaceActiveObject::TranslateAccelerator — retail mfc140u 0x1e5bb0:
//     if (<virtual 0x228>(pMsg)) return S_OK;              // PreTranslateMessage
//     if (m_pControlSite)
//         return m_pControlSite->TranslateAccelerator(pMsg, (short)GetShiftState()); // slot 7
//     return S_FALSE;
// Symbol: ?TranslateAcceleratorW@XOleInPlaceActiveObject@COleControl@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XOleInPlaceActiveObject_COleControl__UEAAJPEAUtagMSG___Z(
    void* pItf, MSG* pMsg)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleInPlaceActiveObject));
    CtlModuleScope state(pThis);
    if (CtlVirt<int (MS_ABI*)(COleControl*, MSG*)>(pThis, 0x228)(pThis, pMsg)) return S_OK;
    void* pSite = pThis->m_pControlSite;
    if (pSite == nullptr) return S_FALSE;
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, MSG*, DWORD)>(pSite, 7)(
        pSite, pMsg, static_cast<DWORD>(static_cast<long>(GetShiftState())));
}

// XOleInPlaceObject::UIDeactivate — retail mfc140u 0x1e5760:
//     m_bPendingUIActivation = FALSE;
//     if (m_bUIActive) {
//         DestroyTracker();  m_bUIActive = FALSE;
//         if (m_pInPlaceDoc) m_pInPlaceDoc->SetActiveObject(NULL, NULL);   // slot 8
//         m_pInPlaceFrame->SetActiveObject(NULL, NULL);
//         <virtual 0x518>();  <virtual 0x528>();
//         m_pInPlaceSite->OnUIDeactivate(FALSE);                           // slot 10
//     }
//     return S_OK;
// Symbol: ?UIDeactivate@XOleInPlaceObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__UIDeactivate_XOleInPlaceObject_COleControl__UEAAJXZ(void* pItf)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleInPlaceObject));
    CtlModuleScope state(pThis);
    pThis->m_bPendingUIActivation = 0;
    if (pThis->m_bUIActive) {
        impl__DestroyTracker_COleControl__IEAAXXZ(pThis);
        pThis->m_bUIActive = 0;
        using SetActiveFn = long (STDMETHODCALLTYPE*)(void*, void*, const wchar_t*);
        if (void* pDoc = pThis->m_pInPlaceDoc) ComSlot<SetActiveFn>(pDoc, 8)(pDoc, nullptr, nullptr);
        void* pFrame = pThis->m_pInPlaceFrame;
        ComSlot<SetActiveFn>(pFrame, 8)(pFrame, nullptr, nullptr);
        CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x518)(pThis);
        CtlVirt<void (MS_ABI*)(COleControl*)>(pThis, 0x528)(pThis);
        void* pSite = pThis->m_pInPlaceSite;
        ComSlot<long (STDMETHODCALLTYPE*)(void*, BOOL)>(pSite, 10)(pSite, FALSE);
    }
    return S_OK;
}

// XOleObject::Unadvise — retail mfc140u 0x1e7740:
//     return m_pOleAdviseHolder ? m_pOleAdviseHolder->Unadvise(dwConnection) : E_FAIL;
// Symbol: ?Unadvise@XOleObject@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__Unadvise_XOleObject_COleControl__UEAAJK_Z(void* pItf, unsigned long dwConnection)
{
    COleControl* pThis = CtlFromIface(pItf, offsetof(COleControl, m_xOleObject));
    if (pThis->m_pOleAdviseHolder == nullptr) return E_FAIL;
    return pThis->m_pOleAdviseHolder->Unadvise(dwConnection);
}

// XOleCache::Uncache — retail mfc140u 0x1dee70: the only cache method that
// checks the lazily created handler:
//     if (!m_pDefIOleCache && !(m_pDefIOleCache = QueryDefHandler(IID_IOleCache)))
//         return E_NOINTERFACE;
//     return m_pDefIOleCache->Uncache(dwConnection);    // slot 4
// Symbol: ?Uncache@XOleCache@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__Uncache_XOleCache_COleControl__UEAAJK_Z(void* pItf, unsigned long dwConnection)
{
    void* pCache = W4_DefOleCache(CtlFromIface(pItf, offsetof(COleControl, m_xOleCache)));
    if (pCache == nullptr) return E_NOINTERFACE;
    return ComSlot<long (STDMETHODCALLTYPE*)(void*, DWORD)>(pCache, 4)(pCache, dwConnection);
}

// mfc140u RVA 0xf4d0 (ICF-folded `mov eax,0x80004001 ; ret`): E_NOTIMPL.
// Symbol: ?Unfreeze@XViewObject@COleControl@@UEAAJK@Z
extern "C" long MS_ABI impl__Unfreeze_XViewObject_COleControl__UEAAJK_Z(void* /*pItf*/)
{
    return static_cast<long>(0x80004001L);  // E_NOTIMPL
}

// Symbol: ?Update@XOleObject@COleControl@@UEAAJXZ
extern "C" long MS_ABI impl__Update_XOleObject_COleControl__UEAAJXZ() {
    return 0;
}

// ---- interface parts of COleControl ----------------------------------------
// The control embeds one vtable-only object per COM interface. These are the
// ones other objects are handed (or that the control calls itself); each
// method is the exported X...::method of the same name.
namespace {
template<class Interface, size_t Offset>
struct CtlInterfacePart : Interface {
    COleControl* Control() { return CtlFromIface(this, Offset); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override
    {
        return static_cast<HRESULT>(impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Control(), &iid, object));
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Control()); }
    ULONG STDMETHODCALLTYPE Release() override { return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Control()); }
};

struct CtlOleObjectPart final : CtlInterfacePart<IOleObject, offsetof(COleControl, m_xOleObject)> {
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

struct CtlInPlaceObjectPart final : CtlInterfacePart<IOleInPlaceObjectWindowless, offsetof(COleControl, m_xOleInPlaceObject)> {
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

struct CtlInPlaceActiveObjectPart final : CtlInterfacePart<IOleInPlaceActiveObject, offsetof(COleControl, m_xOleInPlaceActiveObject)> {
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

struct CtlDataObjectPart final : CtlInterfacePart<IDataObject, offsetof(COleControl, m_xDataObject)> {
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

struct CtlViewObjectPart final : CtlInterfacePart<IViewObjectEx, offsetof(COleControl, m_xViewObject)> {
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

template<class Part> void CtlInstallPart(void*& slot)
{
    static_assert(sizeof(Part) == sizeof(void*), "interface parts are a single vtable pointer");
    new (&slot) Part;
}
}

static void CtlInstallInterfaceParts(COleControl* control)
{
    CtlInstallPart<CtlOleObjectPart>(control->m_xOleObject);
    CtlInstallPart<CtlViewObjectPart>(control->m_xViewObject);
    CtlInstallPart<CtlDataObjectPart>(control->m_xDataObject);
    CtlInstallPart<CtlInPlaceObjectPart>(control->m_xOleInPlaceObject);
    CtlInstallPart<CtlInPlaceActiveObjectPart>(control->m_xOleInPlaceActiveObject);
}

// ---- message map ------------------------------------------------------------
// The afx_msg members of afxctl.h. The dispatcher passes the control in the
// first register, so each entry is the exported handler itself.
#define CTL_HANDLER(message, signature, handler) \
    {message, 0, 0, 0, signature, openmfc::detail::docview::ViewHandler(&handler)},
extern const AFX_MSGMAP_ENTRY COleControlEntries[];
const AFX_MSGMAP_ENTRY COleControlEntries[] = {
    CTL_HANDLER(WM_KEYDOWN, AfxSig_v_u_uu, impl__OnKeyDown_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_KEYUP, AfxSig_v_u_uu, impl__OnKeyUp_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_CHAR, AfxSig_v_u_uu, impl__OnChar_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_SYSKEYDOWN, AfxSig_v_u_uu, impl__OnSysKeyDown_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_SYSKEYUP, AfxSig_v_u_uu, impl__OnSysKeyUp_COleControl__IEAAXIII_Z)
    CTL_HANDLER(WM_MOUSEMOVE, AfxSig_v_u_p, impl__OnMouseMove_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_LBUTTONDOWN, AfxSig_v_u_p, impl__OnLButtonDown_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_LBUTTONUP, AfxSig_v_u_p, impl__OnLButtonUp_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_LBUTTONDBLCLK, AfxSig_v_u_p, impl__OnLButtonDblClk_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_MBUTTONDOWN, AfxSig_v_u_p, impl__OnMButtonDown_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_MBUTTONUP, AfxSig_v_u_p, impl__OnMButtonUp_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_MBUTTONDBLCLK, AfxSig_v_u_p, impl__OnMButtonDblClk_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_RBUTTONDOWN, AfxSig_v_u_p, impl__OnRButtonDown_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_RBUTTONUP, AfxSig_v_u_p, impl__OnRButtonUp_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_RBUTTONDBLCLK, AfxSig_v_u_p, impl__OnRButtonDblClk_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_INITMENUPOPUP, AfxSig_v_M_ub, impl__OnInitMenuPopup_COleControl__IEAAXPEAVCMenu__IH_Z)
    CTL_HANDLER(WM_MENUSELECT, AfxSig_v_uu_M, impl__OnMenuSelect_COleControl__IEAAXIIPEAUHMENU_____Z)
    CTL_HANDLER(0x0362 /* WM_SETMESSAGESTRING */, AfxSig_l_w_l, impl__OnSetMessageString_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(WM_ENTERIDLE, AfxSig_v_u_W, impl__OnEnterIdle_COleControl__IEAAXIPEAVCWnd___Z)
    CTL_HANDLER(WM_CANCELMODE, AfxSig_v_v_v, impl__OnCancelMode_COleControl__IEAAXXZ)
    // wParam is null for the system's WM_PAINT and names the DC of a windowless one.
    CTL_HANDLER(WM_PAINT, AfxSig_v_D_v, impl__OnPaint_COleControl__IEAAXPEAVCDC___Z)
    CTL_HANDLER(WM_ERASEBKGND, AfxSig_b_D_v, impl__OnEraseBkgnd_COleControl__IEAAHPEAVCDC___Z)
    CTL_HANDLER(WM_MOUSEACTIVATE, AfxSig_i_W_uu, impl__OnMouseActivate_COleControl__IEAAHPEAVCWnd__II_Z)
    CTL_HANDLER(WM_SETTEXT, AfxSig_i_v_s, impl__OnSetText_COleControl__IEAAHPEB_W_Z)
    CTL_HANDLER(WM_NCCREATE, AfxSig_i_v_s, impl__OnNcCreate_COleControl__IEAAHPEAUtagCREATESTRUCTW___Z)
    CTL_HANDLER(WM_CREATE, AfxSig_i_v_s, impl__OnCreate_COleControl__IEAAHPEAUtagCREATESTRUCTW___Z)
    CTL_HANDLER(WM_DESTROY, AfxSig_v_v_v, impl__OnDestroy_COleControl__IEAAXXZ)
    CTL_HANDLER(WM_KILLFOCUS, AfxSig_v_W_v, impl__OnKillFocus_COleControl__IEAAXPEAVCWnd___Z)
    CTL_HANDLER(WM_SETFOCUS, AfxSig_v_W_v, impl__OnSetFocus_COleControl__IEAAXPEAVCWnd___Z)
    CTL_HANDLER(WM_NCPAINT, AfxSig_v_v_v, impl__OnNcPaint_COleControl__IEAAXXZ)
    CTL_HANDLER(WM_NCCALCSIZE, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_COleControl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z)
    CTL_HANDLER(WM_NCHITTEST, AfxSig_l_p, impl__OnNcHitTest_COleControl__IEAA_JVCPoint___Z)
    CTL_HANDLER(WM_NCLBUTTONDOWN, AfxSig_v_u_p, impl__OnNcLButtonDown_COleControl__IEAAXIVCPoint___Z)
    CTL_HANDLER(WM_SETCURSOR, AfxSig_b_W_uu, impl__OnSetCursor_COleControl__IEAAHPEAVCWnd__II_Z)
    CTL_HANDLER(WM_GETDLGCODE, AfxSig_u_v_v, impl__OnGetDlgCode_COleControl__IEAAIXZ)
    CTL_HANDLER(WM_SIZE, AfxSig_v_u_ii, impl__OnSize_COleControl__IEAAXIHH_Z)
    CTL_HANDLER(WM_MOVE, AfxSig_v_v_ii, impl__OnMove_COleControl__IEAAXHH_Z)
    CTL_HANDLER(WM_SHOWWINDOW, AfxSig_v_u_u, impl__OnShowWindow_COleControl__IEAAXHI_Z)
    CTL_HANDLER(OCM_CTLCOLORBTN, AfxSig_l_w_l, impl__OnOcmCtlColorBtn_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORDLG, AfxSig_l_w_l, impl__OnOcmCtlColorDlg_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLOREDIT, AfxSig_l_w_l, impl__OnOcmCtlColorEdit_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORLISTBOX, AfxSig_l_w_l, impl__OnOcmCtlColorListBox_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORMSGBOX, AfxSig_l_w_l, impl__OnOcmCtlColorMsgBox_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORSCROLLBAR, AfxSig_l_w_l, impl__OnOcmCtlColorScrollBar_COleControl__IEAA_J_K_J_Z)
    CTL_HANDLER(OCM_CTLCOLORSTATIC, AfxSig_l_w_l, impl__OnOcmCtlColorStatic_COleControl__IEAA_J_K_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
#undef CTL_HANDLER

const AFX_MSGMAP* AFXAPI COleControl::GetThisMessageMap() {
    static const AFX_MSGMAP map = {&CWnd::GetThisMessageMap, COleControlEntries};
    return &map;
}
const AFX_MSGMAP* COleControl::GetMessageMap() const { return GetThisMessageMap(); }
