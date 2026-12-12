// COleServerItem — OpenMFC implementation.
// Sources: ole_olectors_exports.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/OleDialogAbi.h"
#include "detail/OleDataSourceSupport.h"
#include "detail/OleDocumentItemsSupport.h"
#include "detail/OleObjectDescriptorSupport.h"
#include "detail/CCmdTargetVirtualsSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---------------------------------------------------------------------------
// COleServerItem entry points decoded from the retail mfc140 exports.
//
// Method used here is the project's usual one (see the header comment of
// core/ole/COleControl.cpp): each body below was read out of the retail
// implementation with objdump and transcribed; RVAs are cited per function.
//
// Retail member offsets seen in that disassembly, for reference (they are NOT
// OpenMFC's offsets -- OpenMFC's COleServerItem is a reduced model, so the
// bodies below are written against OpenMFC's named members):
//   +0x38  m_pModuleState        (CCmdTarget)
//   +0x40  m_pDocument           (CDocItem)
//   +0x50  m_bNeedUnlock         -- not modeled by OpenMFC
//   +0x54  m_bAutoDelete
//   +0x58  m_strItemName         -- not modeled by OpenMFC
//   +0x60  m_lpOleAdviseHolder   -- not modeled by OpenMFC
//   +0x68  m_lpDataAdviseHolder  -- not modeled by OpenMFC
//   +0x70  m_dataSource          (CItemDataSource, a COleDataSource)
//   +0xc8  m_dataSource.m_xDataObject -- COleDataSource keeps its own nested
//                                IDataObject 0x58 into itself, so 0x70+0x58
//   +0xd0  m_xOleObject          -- nested IOleObject, not modeled by OpenMFC
//   +0xd8  m_xDataObject         -- nested IDataObject, not modeled by OpenMFC
// Every one of those offsets is one read out of the retail disassembly cited at
// the use site; none of them is asserted about OpenMFC. (The member *names* are
// the ones the shipping MFC header uses -- note m_lpOleAdviseHolder /
// m_lpDataAdviseHolder, not m_p*; an earlier revision of this comment had the
// wrong prefix.)
//
// Retail's COleServerItem virtual slots, dumped from the one shipping vtable
// that instantiates them -- CDocObjectServerItem's, at RVA 0x32cf68.
// (COleServerItem itself is AFX_NOVTABLE/abstract, so it has no vtable of its
// own to read. Read that dump with care: slots 28, 33 and 35 hold
// CDocObjectServerItem's own OnDoVerb/OnShow/OnHide overrides, not
// COleServerItem's, which live at 0x2690d0 / 0x269170 / 0x2691e0. Every other
// slot listed resolves to a COleServerItem body. Slot 22 is COleServerItem's
// override of CDocItem::IsBlank -- CDocItem's own vtable, RVA 0x32c510, has a
// different body there.)
//   22 (0xb0)  IsBlank        23 (0xb8)  OnDraw (pure)  24 (0xc0)  OnUpdate
//   25 (0xc8)  OnDrawEx       26 (0xd0)  OnSetExtent    27 (0xd8)  OnGetExtent
//   28 (0xe0)  OnDoVerb       29 (0xe8)  OnSetColorScheme
//   30 (0xf0)  OnGetClipboardData      31 (0xf8) OnQueryUpdateItems
//   32 (0x100) OnUpdateItems  33 (0x108) OnShow  34 (0x110) OnOpen
//   35 (0x118) OnHide         36 (0x120) OnInitFromData
//   37 (0x128) OnRenderGlobalData      38 (0x130) OnRenderFileData
//   39 (0x138) OnRenderData   40 (0x140) OnSetData
//   41 (0x148) GetMetafileData         42 (0x150) OnSaveEmbedding
// Several of those slots point at one-instruction bodies that the retail linker
// folded (ICF) with unrelated exports -- 0x7260 `xor eax,eax; ret`, 0x3ae0
// `mov eax,1; ret`, 0xf540 `mov eax,0x80004001; ret`. That fold is why their
// own mangled names are missing from mfc140_rva_symbols.json; the vtable, not
// the symbol map, is how their bodies are recovered here.
//
// One deliberate deviation, stated once here rather than at seven call sites:
// where retail reads m_pDocument and tail-calls ?AfxThrowInvalidArgException@@
// YAXXZ (RVA 0x225b80, followed by int3) when it is NULL, the bodies below
// return quietly instead. That is a release-mode ENSURE that throws, not a
// debug-only ASSERT; an earlier revision of these comments wrote it as
// "ASSERT(pDoc != NULL)", which understated it.
//
// OpenMFC's COleServerItem declares none of OnShow / OnOpen / OnHide /
// OnDoVerb / GetMetafileData / NotifyClient as virtuals (checked against
// include/openmfc/afxole.h: the class carries only m_pServerDoc, m_bAutoDelete
// and char _oleserveritem_padding[136]), so where retail dispatches virtually
// this file calls the corresponding impl__ thunk directly -- a derived-class
// override is not picked up; noted per function.
// ---------------------------------------------------------------------------

// Forward declarations for the sibling thunks called below. Every one of these
// is defined later in THIS file, so no cross-object dependency is introduced.
extern "C" void MS_ABI impl__OnShow_COleServerItem__MEAAXXZ(COleServerItem* pThis);
extern "C" void MS_ABI impl__OnOpen_COleServerItem__MEAAXXZ(COleServerItem* pThis);
extern "C" void MS_ABI impl__OnHide_COleServerItem__MEAAXXZ(COleServerItem* pThis);
extern "C" void MS_ABI impl__NotifyClient_COleServerItem__QEAAXW4OLE_NOTIFICATION___K_Z(
    COleServerItem* pThis, unsigned int wNotification, ULONG_PTR dwParam);
extern "C" int MS_ABI impl__GetMetafileData_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium);
extern "C" void MS_ABI impl__GetClipboardData_COleServerItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
    COleServerItem* pThis, COleDataSource* pDataSource, int bIncludeLink,
    POINT* lpOffset, SIZE* lpSize);
extern "C" void* MS_ABI impl__OnGetClipboardData_COleServerItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
    COleServerItem* pThis, int bIncludeLink, POINT* lpOffset, SIZE* lpSize);
extern "C" int MS_ABI impl__OnQueryUpdateItems_COleServerItem__UEAAHXZ(COleServerItem* pThis);
extern "C" void MS_ABI impl__OnUpdateItems_COleServerItem__UEAAXXZ(COleServerItem* pThis);

// Sibling exports in other translation units. Per this DLL's rule, C++ methods
// exist only as these extern "C" thunks, so they are called by thunk name:
//   COleServerDoc::ActivateInPlace   -- core/ole/COleServerDoc.cpp
//   COleDocument::GetStartPosition   -- core/ole/Thunks.cpp
//   COleDocument::GetNextClientItem  -- core/ole/Thunks.cpp
//   AfxThrowOleException             -- detail/MfcExceptionsSupport.cpp
extern "C" int MS_ABI impl__ActivateInPlace_COleServerDoc__QEAAHXZ(COleServerDoc* pThis);
extern "C" void* MS_ABI impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ(
    const COleDocument* pThis);
extern "C" COleClientItem* MS_ABI
impl__GetNextClientItem_COleDocument__QEBAPEAVCOleClientItem__AEAPEAU__POSITION___Z(
    const COleDocument* pThis, void** ppos);
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(long sc);
//   CCmdTarget::GetInterface         -- core/runtime/CCmdTarget.cpp
//   CCmdTarget::InternalRelease      -- core/runtime/CCmdTarget.cpp
//   COleDataSource::DoDragDrop       -- core/ole/Thunks.cpp
// (each declared with the parameter list its mangled name describes, which is
// also the list its definition uses).
extern "C" IUnknown* MS_ABI impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(
    CCmdTarget* pThis, const void* iid);
extern "C" unsigned long MS_ABI impl__InternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget* pThis);
extern "C" unsigned long MS_ABI impl__DoDragDrop_COleDataSource__QEAAKKPEBUtagRECT__PEAVCOleDropSource___Z(
    COleDataSource* pThis, unsigned long dwEffects, const RECT* lpRectStartDrag,
    COleDropSource* pDropSource);
//   COleDataSource::GetCacheEntry / OnRenderData -- core/ole/COleDataSource.cpp
//   CDC::Attach / CDC::Detach                     -- core/gdi/CDCHandleMap.cpp
//   CMetaFileDC::SetAttribDC                      -- core/gdi/CMetaFileDC.cpp
//   COleServerItem::OnDrawEx / OnGetExtent        -- core/ole/Thunks.cpp
extern "C" AFX_DATACACHE_ENTRY* MS_ABI impl__GetCacheEntry_COleDataSource__IEAAPEAUAFX_DATACACHE_ENTRY__PEAUtagFORMATETC__W4tagDATADIR___Z(
    COleDataSource* pThis, FORMATETC* lpFormatEtc, DATADIR nDataDir);
extern "C" BOOL MS_ABI impl__OnRenderData_COleDataSource__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    COleDataSource* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium);
extern "C" BOOL MS_ABI impl__Attach_CDC__QEAAHPEAUHDC_____Z(CDC* pThis, HDC hDC);
extern "C" HDC MS_ABI impl__Detach_CDC__QEAAPEAUHDC____XZ(CDC* pThis);
extern "C" void MS_ABI impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(CMetaFileDC* pThis, HDC hDC);
extern "C" int MS_ABI impl__OnDrawEx_COleServerItem__UEAAHPEAVCDC__W4tagDVASPECT__AEAVCSize___Z(
    COleServerItem* pThis, CDC* pDC, tagDVASPECT nDrawAspect, CSize* pSize);
extern "C" int MS_ABI impl__OnGetExtent_COleServerItem__UEAAHW4tagDVASPECT__AEAVCSize___Z(
    COleServerItem* pThis, tagDVASPECT nDrawAspect, CSize* pSize);
// This file's own render/set/colour-scheme thunks (defined below), forwarded to
// by the CItemDataSource and XOleObject bodies.
extern "C" int MS_ABI impl__OnRenderData_COleServerItem__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium);
extern "C" int MS_ABI impl__OnRenderFileData_COleServerItem__UEAAHPEAUtagFORMATETC__PEAVCFile___Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, CFile* pFile);
extern "C" int MS_ABI impl__OnRenderGlobalData_COleServerItem__UEAAHPEAUtagFORMATETC__PEAPEAX_Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, HGLOBAL* phGlobal);
extern "C" int MS_ABI impl__OnSetData_COleServerItem__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium, int bRelease);
extern "C" int MS_ABI impl__OnSetColorScheme_COleServerItem__UEAAHPEBUtagLOGPALETTE___Z(
    COleServerItem* pThis, const LOGPALETTE* lpLogPalette);


extern "C" void MS_ABI impl__GetEmbedSourceData_COleServerItem__QEAAXPEAUtagSTGMEDIUM___Z(COleServerItem*, STGMEDIUM*);
extern "C" int MS_ABI impl__GetLinkSourceData_COleServerItem__QEAAHPEAUtagSTGMEDIUM___Z(COleServerItem*, STGMEDIUM*);
extern "C" void MS_ABI impl__GetObjectDescriptorData_COleServerItem__QEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(COleServerItem*, POINT*, SIZE*, STGMEDIUM*);
extern "C" void MS_ABI impl__AddOtherClipboardData_COleServerItem__QEAAXPEAVCOleDataSource___Z(COleServerItem*, COleDataSource*);
extern "C" void MS_ABI impl__CacheData_COleDataSource__QEAAXGPEAUtagSTGMEDIUM__PEAUtagFORMATETC___Z(COleDataSource*, unsigned short, STGMEDIUM*, FORMATETC*);
extern "C" void MS_ABI impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(COleDocument*, int, IStorage*);
extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException*);
extern "C" int MS_ABI impl__OnRenderData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void*, FORMATETC*, STGMEDIUM*);
extern "C" int MS_ABI impl__OnRenderFileData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAVCFile___Z(void*, FORMATETC*, void*);
extern "C" int MS_ABI impl__OnRenderGlobalData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAPEAX_Z(void*, FORMATETC*, void**);
extern "C" int MS_ABI impl__OnSetData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(void*, FORMATETC*, STGMEDIUM*, int);

// Retail's OLE_NOTIFICATION values. Read out of the NotifyClient switch at RVA
// 0x268ef0 (cases 0,1,2,3 select SendOnDataChange / SendOnSave / SendOnClose /
// SendOnRename respectively) and cross-checked against the shipping MFC header
// on this host, atlmfc/include/afxole.h, which declares
//   enum OLE_NOTIFICATION { OLE_CHANGED, OLE_SAVED, OLE_CLOSED, OLE_RENAMED,
//                           OLE_CHANGED_STATE, OLE_CHANGED_ASPECT };
// NOTE: openmfc/afxole.h typedefs OLE_NOTIFICATION to DWORD and #defines
// OLE_CHANGED as 5 in the OLE_STATUS run (OLE_EMPTY..OLE_OPEN), so the macro
// there names a different value than retail's enumerator. The literals below
// are used rather than that macro; the header is the real fix (headerRequests).
namespace {
enum RetailOleNotification {
    kRetailOleChanged = 0,
    kRetailOleSaved   = 1,
    kRetailOleClosed  = 2,
    kRetailOleRenamed = 3
};

// IID_IDataObject {0000010E-0000-0000-C000-000000000046}, spelled locally (as
// core/runtime/CCmdTarget.cpp does for IID_IUnknown) so this file adds no
// dependency on libuuid's data symbol.
const IID kIID_IDataObject =
    { 0x0000010e, 0x0000, 0x0000, { 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };

// Retail's cfLinkSource. mfc140u keeps it in a global (0x1803c334c, read by
// `movzwl` at 0x18026a7d1 inside COleServerItem::DoDragDrop, RVA 0x26a750
// (mfc140u)); the startup code at 0x180002470 (mfc140u) fills that global
// with RegisterClipboardFormatW (IAT slot 0x1802c6e68, resolved with iatu.py)
// of the string at 0x18034e400 (mfc140u), which reads "Link Source". Retail
// registers once at startup; this registers on first use. The registered id
// is the same either way -- RegisterClipboardFormat hands back the existing
// atom for a name already registered.
CLIPFORMAT RetailCfLinkSource()
{
    static const CLIPFORMAT cf =
        static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(L"Link Source"));
    return cf;
}

// METHOD_PROLOGUE adjustment for COleServerItem::XOleObject. Every retail
// XOleObject method recovers its item with `lea -0xd0(%rcx),%rbx` (read in
// ::Update, RVA 0x26a030, and ::IsUpToDate, RVA 0x26a080, both mfc140.dll),
// and the retail interface map (see the section comment above the XOleObject
// bodies) lists IID_IOleObject at offset 0xd0 and IID_IDataObject at 0xd8, so
// retail's two one-pointer interface parts end at 0xe0. OpenMFC's
// COleServerItem measures 0xe0 bytes (m_pServerDoc at 0x48, m_bAutoDelete at
// 0x50, _oleserveritem_padding from 0x54), so +0xd0 lies inside the object --
// inside _oleserveritem_padding, where no vptr is installed today (see
// headerRequests). The asserts pin that size and that the sub-object the item
// is recovered from lies within one COleServerItem.
constexpr unsigned int kXOleObjectOffset = 0xd0;
static_assert(sizeof(COleServerItem) == 0xe0,
              "OpenMFC COleServerItem is expected to match retail's 0xe0 bytes");
static_assert(kXOleObjectOffset + sizeof(void*) <= sizeof(COleServerItem),
              "XOleObject sub-object offset must lie inside COleServerItem");

COleServerItem* ItemFromXOleObject(void* pXOleObject)
{
    return reinterpret_cast<COleServerItem*>(
        static_cast<unsigned char*>(pXOleObject) - kXOleObjectOffset);
}

// IID_IOleObject {00000112-0000-0000-C000-000000000046}; retail passes the
// one at 0x1802d9b98 (mfc140u), whose 16 bytes read exactly this GUID.  (The
// IDataObject IID used by GetDataObject / NotifyClient / AddOtherClipboardData
// is retail's 0x1802d9ab8, which reads {0000010E-...}, kIID_IDataObject above.)
const IID kIID_IOleObject =
    { 0x00000112, 0x0000, 0x0000, { 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };

// CCmdTarget::GetInterface on the item (retail call target 0x26ce40, mfc140u).
// OpenMFC's COleServerItem is a CCmdTarget (CDocItem : CCmdTarget), so the
// item is handed to the thunk directly. Its interface map exposes the
// nested IOleObject (+0xd0) and IDataObject (+0xd8) installed by the constructor.
IUnknown* ItemInterface(COleServerItem* pItem, const IID& iid)
{
    return impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(
        static_cast<CCmdTarget*>(pItem), &iid);
}

// Retail COleServerItem's two advise holders: m_lpOleAdviseHolder at +0x60
// (NotifyClient RVA 0x26a130, mfc140u: `mov 0x60(%rcx),%rcx`) and
// m_lpDataAdviseHolder at +0x68 (`mov 0x68(%rcx),%rdi`).  OpenMFC's object
// keeps m_pServerDoc at +0x48 and m_bAutoDelete at +0x50, and +0x54..+0xdc is
// its zero-initialised _oleserveritem_padding, so both retail slots fall inside
// that padding and are read through this view at their retail offsets (where
// a retail-compiled derived class would also find them).
struct ServerItemAdviseView {
    unsigned char m_prefix[0x60];
    IOleAdviseHolder* m_lpOleAdviseHolder;     // +0x60
    IDataAdviseHolder* m_lpDataAdviseHolder;   // +0x68
};
static_assert(offsetof(ServerItemAdviseView, m_lpOleAdviseHolder) == 0x60,
              "retail COleServerItem::m_lpOleAdviseHolder");
static_assert(offsetof(ServerItemAdviseView, m_lpDataAdviseHolder) == 0x68,
              "retail COleServerItem::m_lpDataAdviseHolder");
static_assert(offsetof(COleServerItem, m_bAutoDelete) == 0x54 &&
              offsetof(COleServerItem, m_bAutoDelete) + sizeof(BOOL) <= 0x60,
              "the advise-holder view must start past OpenMFC's declared members");
static_assert(sizeof(ServerItemAdviseView) <= sizeof(COleServerItem),
              "the advise-holder view must lie inside COleServerItem");

ServerItemAdviseView* AdviseView(COleServerItem* pItem)
{
    return reinterpret_cast<ServerItemAdviseView*>(pItem);
}

// COleServerItem::CItemDataSource is embedded in the retail item at +0x70:
// each CItemDataSource override starts with `add $-0x70,%rcx` (RVAs
// 0x26b7f0 / 0x26b810 / 0x26b830 / 0x26b890, mfc140u).
constexpr size_t kItemDataSourceOffset = offsetof(openmfc::detail::oledocitems::ServerDataSourceImage, source);
COleServerItem* ItemFromDataSource(void* pDataSource)
{
    return reinterpret_cast<COleServerItem*>(
        static_cast<unsigned char*>(pDataSource) - kItemDataSourceOffset);
}

// Retail constructor 0x269ed0-0x269edc embeds an owner-reflecting source.
// No extra members: the owner is recovered by the retail -0x70 adjustment.
class ItemDataSource final : public COleDataSource {
public:
    BOOL OnRenderGlobalData(FORMATETC* f, HGLOBAL* h) override {
        return impl__OnRenderGlobalData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAPEAX_Z(this, f, h);
    }
    BOOL OnRenderFileData(FORMATETC* f, CFile* file) override {
        return impl__OnRenderFileData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAVCFile___Z(this, f, file);
    }
    BOOL OnRenderData(FORMATETC* f, STGMEDIUM* medium) override {
        return impl__OnRenderData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, f, medium);
    }
    BOOL OnSetData(FORMATETC* f, STGMEDIUM* medium, BOOL release) override {
        return impl__OnSetData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(this, f, medium, release);
    }
};
static_assert(sizeof(ItemDataSource) == sizeof(COleDataSource));
ItemDataSource* ItemSource(COleServerItem* item) {
    return reinterpret_cast<ItemDataSource*>(reinterpret_cast<BYTE*>(item) + kItemDataSourceOffset);
}

// _AfxOleCreateDC (internal, RVA 0x260690, mfc140u): a NULL target device
// gives CreateDCW(L"DISPLAY", NULL, NULL, NULL) (string at 0x18034c638 reads
// "DISPLAY"); otherwise CreateDCW over the DVTARGETDEVICE's driver (+4),
// device (+6) and port (+8) name offsets and its DEVMODE (+0xa, NULL when the
// offset is 0).  Retail copies the three names through CString temporaries
// first, which does not change the arguments in the Unicode build.
HDC OleCreateDC(const DVTARGETDEVICE* ptd)
{
    if (ptd == nullptr)
        return ::CreateDCW(L"DISPLAY", nullptr, nullptr, nullptr);
    const BYTE* base = reinterpret_cast<const BYTE*>(ptd);
    const DEVMODEW* pDevMode = ptd->tdExtDevmodeOffset == 0 ? nullptr
        : reinterpret_cast<const DEVMODEW*>(base + ptd->tdExtDevmodeOffset);
    return ::CreateDCW(reinterpret_cast<const wchar_t*>(base + ptd->tdDriverNameOffset),
                       reinterpret_cast<const wchar_t*>(base + ptd->tdDeviceNameOffset),
                       reinterpret_cast<const wchar_t*>(base + ptd->tdPortNameOffset),
                       pDevMode);
}

// CMetaFileDC::Close as retail inlines it here (Detach 0x2a24d0, then
// CloseMetaFile): returns the metafile handle.
HMETAFILE CloseMetaFileDC(CMetaFileDC* pDC)
{
    return ::CloseMetaFile(impl__Detach_CDC__QEAAPEAUHDC____XZ(pDC));
}
} // namespace

























// Symbol: ??0COleServerItem@@IEAA@PEAVCOleServerDoc@@H@Z
extern void OpenMFC_InstallServerItemInterfaces(COleServerItem*);
extern "C" void MS_ABI impl__AfxOleLockApp__YAXXZ();
extern "C" void MS_ABI impl__AfxOleUnlockApp__YAXXZ();
extern "C" void* MS_ABI impl___0COleServerItem__IEAA_PEAVCOleServerDoc__H_Z(void* storage, COleServerDoc* pServerDoc, int bAutoDelete) {
    return new(storage) COleServerItem(pServerDoc, bAutoDelete);
}
COleServerItem::COleServerItem(COleServerDoc* pServerDoc, BOOL bAutoDelete)
    : m_sizeExtent(0,0), m_bNeedUnlock(FALSE), m_bAutoDelete(bAutoDelete) {
    m_dwRef=0; // retail 0x269efb
    memset(_oleserveritem_padding, 0, sizeof(_oleserveritem_padding));
    OpenMFC_InstallServerItemInterfaces(this);
    auto* source = new(ItemSource(this)) ItemDataSource;
    try {
        // Retail 0x269f29 changes m_dataSource.m_nGrowBy (+0xc0) to one.
        openmfc::detail::OleDataSourceAccess::Grow(source) = 1;
        FORMATETC format{CF_METAFILEPICT, nullptr, DVASPECT_CONTENT, -1, TYMED_MFPICT};
        auto* entry = impl__GetCacheEntry_COleDataSource__IEAAPEAUAFX_DATACACHE_ENTRY__PEAUtagFORMATETC__W4tagDATADIR___Z(source, &format, DATADIR_GET);
        // Retail 0x269f64-0x269f6e: advertise delayed rendering, no medium yet.
        memset(&entry->m_stgMedium, 0, sizeof(entry->m_stgMedium));
        // Retail 0x269f74: AddItem (document slot 73) attaches the item.
        m_pDocument = nullptr;
        GetServerItemState(this, true);
        if (pServerDoc) openmfc::ole_dialog_abi::Call<73, void>(pServerDoc, static_cast<CDocItem*>(this));
        impl__AfxOleLockApp__YAXXZ();
    } catch (...) {
        source->~ItemDataSource();
        throw;
    }
}
extern "C" void MS_ABI impl__OnFinalRelease_COleServerItem__UEAAXXZ(COleServerItem*);
void COleServerItem::OnFinalRelease() { impl__OnFinalRelease_COleServerItem__UEAAXXZ(this); }
COleServerItem::~COleServerItem() {
    // Retail 0x26a010: prevent holder releases/disconnect from deleting us again.
    m_bAutoDelete = FALSE;
    auto* holders = AdviseView(this);
    if (holders->m_lpOleAdviseHolder) {
        holders->m_lpOleAdviseHolder->Release();
        holders->m_lpOleAdviseHolder = nullptr;
    }
    if (holders->m_lpDataAdviseHolder) {
        holders->m_lpDataAdviseHolder->Release();
        holders->m_lpDataAdviseHolder = nullptr;
    }
    impl__ExternalDisconnect_CCmdTarget__QEAAXXZ(this);
    if (auto* doc = m_pServerDoc) {
        if (m_bNeedUnlock) {
            ::CoLockObjectExternal(impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(doc, &IID_IUnknown), FALSE, TRUE);
            m_bNeedUnlock = FALSE;
        }
        if (doc->m_retailTail.m_pEmbeddedItem == this) doc->m_retailTail.m_pEmbeddedItem = nullptr;
        openmfc::ole_dialog_abi::Call<74, void>(doc, static_cast<CDocItem*>(this));
    }
    impl__AfxOleUnlockApp__YAXXZ();
    ItemSource(this)->~ItemDataSource();
    RemoveServerItemState(this);
}
// The four drawing/extent methods below are OpenMFC's own reduced model, NOT
// transcriptions -- they diverge from retail and the divergence is stated here
// once so nobody later mistakes them for decoded bodies. Retail, disassembled:
//   OnDrawEx   (0x269150) `cmp $1,%r8d; jne -> return FALSE` then tail-jumps
//              through vtable slot 23 (0xb8) == OnDraw(pDC, rSize). So retail
//              accepts DVASPECT_CONTENT ONLY -- DVASPECT_ICON returns FALSE --
//              and it draws; it never consults OnGetExtent.
//   OnGetExtent(0x2690c0) is three instructions: `movq $0x0,(%r8); xor
//              %eax,%eax; ret` -- it zeroes rSize and returns FALSE for EVERY
//              aspect, including DVASPECT_CONTENT. The version below returns
//              TRUE and reports a stored extent instead.
//   OnSetExtent(0x2690a0) stores *size into the item at +0x48 and returns TRUE
//              only for DVASPECT_CONTENT (`cmp $1,%edx`), FALSE otherwise; the
//              version below also accepts DVASPECT_ICON, and keeps the size in
//              the olecore side table because OpenMFC's COleServerItem has no
//              member at +0x48.
//   OnDraw     is pure virtual in retail (slot 23 of CDocObjectServerItem's
//              vtable, RVA 0x32cf68, is the _purecall thunk at 0x2b5bc0);
//              OpenMFC gives it a body so the class can be instantiated.
BOOL COleServerItem::OnDraw(CDC* pDC, CSize& rSize) {
    return OnDrawEx(pDC, DVASPECT_CONTENT, rSize);
}
BOOL COleServerItem::OnDrawEx(CDC* pDC, DVASPECT nDrawAspect, CSize& rSize) {
    (void)pDC; // Lifecycle-only fallback: use stored extent when no rendering backend is available.
    if (nDrawAspect != DVASPECT_CONTENT && nDrawAspect != DVASPECT_ICON) return FALSE;
    return OnGetExtent(nDrawAspect, rSize);
}
BOOL COleServerItem::OnGetExtent(DVASPECT nDrawAspect, CSize& rSize) {
    if (nDrawAspect != DVASPECT_CONTENT && nDrawAspect != DVASPECT_ICON) return FALSE;
    ServerItemState* state = GetServerItemState(this, false);
    if (!state || !state->hasExtent) {
        rSize.cx = 0;
        rSize.cy = 0;
        return TRUE;
    }
    rSize.cx = state->contentExtent.cx;
    rSize.cy = state->contentExtent.cy;
    return TRUE;
}
BOOL COleServerItem::OnSetExtent(DVASPECT nDrawAspect, const CSize& size) {
    if (nDrawAspect != DVASPECT_CONTENT && nDrawAspect != DVASPECT_ICON) return FALSE;
    ServerItemState* state = GetServerItemState(this, true);
    if (!state) return FALSE;
    state->contentExtent.cx = size.cx;
    state->contentExtent.cy = size.cy;
    state->hasExtent = TRUE;
    return TRUE;
}
void COleServerItem::Serialize(CArchive& ar) {
    CDocItem::Serialize(ar);
}
COleDataSource* COleServerItem::GetDataSource() {
    return ItemSource(this);
}
void COleServerItem::CopyToClipboard(BOOL bIncludeLink) {
    (void)bIncludeLink;
    COleDataSource* dataSource = GetDataSource();
    if (dataSource) dataSource->SetClipboard();
}
void COleServerItem::NotifyChanged() {
    if (m_pServerDoc) m_pServerDoc->NotifyChanged();
}
BOOL COleServerItem::IsConnected() const {
    return m_pServerDoc && m_pServerDoc->IsRegistered();
}
COleServerDoc* COleServerItem::GetDocument() const {
    return m_pServerDoc;
}
// COleServerItem::AddOtherClipboardData(COleDataSource*) -- retail (0x269840),
// re-read instruction by instruction:
//     pdo = this->GetInterface(&IID_IDataObject);            // 0x26bc00
//     if (pdo->EnumFormatEtc(DATADIR_GET, &penum) != S_OK) return;  // slot 8
//     while (penum->Next(1, &fmt, NULL) == S_OK) {           // IEnum slot 3
//         STGMEDIUM medium;
//         if (pdo->GetData(&fmt, &medium) == S_OK &&         // slot 3
//             medium.pUnkForRelease == NULL) {
//             fmt.tymed = medium.tymed;                      // 0x2698c0/0x2698cd
//             e = pDataSource->GetCacheEntry(&fmt, DATADIR_GET);  // 0x252260
//             e->stgMedium = medium;                         // entry+0x20/+0x30
//         } else {
//             if (GetData succeeded) ReleaseStgMedium(&medium);
//             CoTaskMemFree(fmt.ptd);                        // and skip it
//         }
//     }
//     penum->Release();
// NOTE: an earlier revision of this comment claimed the loop branched on
// `fmt.ptd != NULL`. It does not -- the discriminator is whether GetData
// succeeded AND handed back a medium with a NULL pUnkForRelease
// (`cmpq $0x0,-0x30(%rbp)` at 0x2698a3 is STGMEDIUM.pUnkForRelease, not
// FORMATETC.ptd). CoTaskMemFree(fmt.ptd) is what the *reject* path does with
// the target device the enumerator allocated, not the test.
// (All addresses in this comment are mfc140.dll, the ANSI twin; the body is
// the same bytes in mfc140u.) The call at 0x26985c is
// ?GetInterface@CCmdTarget@@ on `this` with IID_IDataObject; the two ole32
// calls resolve (iat.py) to ReleaseStgMedium (slot 0x1802c5a98) and
// CoTaskMemFree (slot 0x1802c5b08).
// mfc140u twin: RVA 0x26aa80 (same instruction sequence).  Deviation: retail
// dereferences the IDataObject unchecked; GetInterface returns NULL for the
// item today (see ItemInterface), and this returns without work in that case.
// Symbol: ?AddOtherClipboardData@COleServerItem@@QEAAXPEAVCOleDataSource@@@Z
extern "C" void MS_ABI impl__AddOtherClipboardData_COleServerItem__QEAAXPEAVCOleDataSource___Z(
    COleServerItem* pThis, COleDataSource* pDataSource)
{
    IDataObject* lpDataObject = reinterpret_cast<IDataObject*>(
        ItemInterface(pThis, kIID_IDataObject));
    if (lpDataObject == nullptr) return;   // OpenMFC guard; see above
    IEnumFORMATETC* lpEnumFORMATETC = nullptr;
    if (lpDataObject->EnumFormatEtc(DATADIR_GET, &lpEnumFORMATETC) != S_OK)
        return;
    FORMATETC formatEtc;
    while (lpEnumFORMATETC->Next(1, &formatEtc, nullptr) == S_OK) {
        STGMEDIUM stgMedium;
        if (lpDataObject->GetData(&formatEtc, &stgMedium) != S_OK) {
            ::CoTaskMemFree(formatEtc.ptd);
        } else if (stgMedium.pUnkForRelease != nullptr) {
            ::ReleaseStgMedium(&stgMedium);
            ::CoTaskMemFree(formatEtc.ptd);
        } else {
            formatEtc.tymed = stgMedium.tymed;
            AFX_DATACACHE_ENTRY* pEntry =
                impl__GetCacheEntry_COleDataSource__IEAAPEAUAFX_DATACACHE_ENTRY__PEAUtagFORMATETC__W4tagDATADIR___Z(
                    pDataSource, &formatEtc, DATADIR_GET);
            pEntry->m_stgMedium = stgMedium;
        }
    }
    lpEnumFORMATETC->Release();
}

// COleServerItem::DoDragDrop(LPCRECT lpItemRect, CPoint ptOffset,
// BOOL bIncludeLink, DWORD dwEffects, LPCRECT lpRectStartDrag) -- retail RVA
// 0x269510 (mfc140.dll) == RVA 0x26a750 (mfc140u), same bytes; instruction
// addresses below are mfc140.dll's. Transcribed:
//     SIZE size = { lpItemRect->right - lpItemRect->left,     // 0x269549..
//                   lpItemRect->bottom - lpItemRect->top };   //  ..0x269558
//     // ptOffset arrives BY VALUE in r8 (an 8-byte aggregate); retail spills
//     // it to its home slot and passes that slot's address on.
//     pDataSource = this->OnGetClipboardData(bIncludeLink,    // vtable slot 30
//                                            &ptOffset, &size); // (0xf0)
//     pdo = pDataSource->GetInterface(&IID_IDataObject);      // 0x26bc00
//     FORMATETC fmt = { cfLinkSource, NULL, DVASPECT_CONTENT, -1, -1 };
//     if (pdo->QueryGetData(&fmt) == S_OK)                    // IDataObject slot 5
//         dwEffects |= DROPEFFECT_LINK;
//         // 0x2695d3 ors in 4 and 0x2695d8 `cmovne` takes the original back
//         // when QueryGetData returned non-zero: the link effect is added when
//         // the link format IS available.
//     CRect rectDrag(0,0,0,0);                                // 0x2695e0
//     if (lpRectStartDrag == NULL) {
//         SetRect(&rectDrag, left, top, left, top);  // USER32!SetRect, IAT
//         lpRectStartDrag = &rectDrag;               // slot 0x1802c5398
//     }
//     DROPEFFECT de = pDataSource->DoDragDrop(dwEffects,      // 0x259710, third
//                                             lpRectStartDrag); // arg NULL
//     pDataSource->InternalRelease();                         // 0x26bb70
//     return de;
// All of the above except `return de` runs inside MFC's CATCH_ALL, i.e.
// `catch (CException*)`: the function's FH4 EH metadata (try state 0) names a
// single handler, typed .PEAVCException@@, whose funclet at 0x2c0342
// (mfc140.dll) does
//     if (pDataSource != NULL) pDataSource->InternalRelease();  // 0x26bb70
//     throw;                  // _CxxThrowException(NULL, NULL) -- a rethrow
// reading pDataSource from the frame slot 0x38(%rsp) that the body zeroes at
// entry and fills right after OnGetClipboardData returns.
// Deviations, all stated:
//   * pThis and lpItemRect are null-checked on entry (DROPEFFECT_NONE is
//     returned); retail dereferences lpItemRect unchecked at 0x269549.
//   * OnGetClipboardData is called through its thunk, not virtually (OpenMFC
//     does not declare it virtual), so a derived override is not picked up.
//   * Retail dereferences pDataSource and pdo unchecked. Both are checked here.
//     That matters today: OpenMFC's CCmdTarget::GetInterface thunk walks only
//     CCmdTarget's own map, g_imap_CCmdTarget (detail/InterfaceMapsSupport.cpp),
//     which holds nothing but the terminator, so it returns NULL for every IID;
//     the link-format probe is therefore currently skipped and dwEffects is passed
//     through unchanged. Nothing is lost by that at present -- the data source
//     comes from GetClipboardData, a stub, so it never holds cfLinkSource.
//   * The catch clause above is not reproduced: an exception escaping the body
//     propagates without the InternalRelease. With OpenMFC's InternalRelease
//     (next point) that call would not free anything anyway.
//   * The callee differs from retail's: OpenMFC's COleDataSource::DoDragDrop
//     (core/ole/COleDataSource.cpp) discards lpRectStartDrag
//     (`(void)lpRectStartDrag;`) and enters ::DoDragDrop straight away, so
//     the start rectangle computed here has no effect. Retail's callee
//     (0x259710, mfc140.dll) copies the rectangle into the drop source
//     (CopyRect, then IsRectEmpty/InflateRect), calls the drop source's
//     virtual at +0xc0 (OnBeginDrag) and returns DROPEFFECT_NONE without
//     calling ole32!DoDragDrop when that returns FALSE (0x259819).
//   * InternalRelease is retail's call, made through its thunk. OpenMFC's
//     InternalRelease does not run OnFinalRelease (core/runtime/CCmdTarget.cpp
//     documents that), so the data source is NOT freed here -- one
//     COleDataSource leaks per drag. `delete` was deliberately not substituted:
//     retail frees only on the LAST reference, and a drop target may still
//     hold the data object's interface.
// Symbol: ?DoDragDrop@COleServerItem@@QEAAKPEBUtagRECT@@VCPoint@@HK0@Z
extern "C" unsigned long MS_ABI impl__DoDragDrop_COleServerItem__QEAAKPEBUtagRECT__VCPoint__HK0_Z(
    COleServerItem* pThis, const RECT* lpItemRect, long long ptOffsetBits,
    int bIncludeLink, unsigned long dwEffects, const RECT* lpRectStartDrag)
{
    if (!pThis || !lpItemRect) return DROPEFFECT_NONE;

    POINT ptOffset;
    static_assert(sizeof(ptOffset) == sizeof(ptOffsetBits), "CPoint by value is 8 bytes");
    memcpy(&ptOffset, &ptOffsetBits, sizeof(ptOffset));
    SIZE size = { lpItemRect->right - lpItemRect->left,
                  lpItemRect->bottom - lpItemRect->top };

    COleDataSource* pDataSource = static_cast<COleDataSource*>(
        impl__OnGetClipboardData_COleServerItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
            pThis, bIncludeLink, &ptOffset, &size));
    if (!pDataSource) return DROPEFFECT_NONE;

    IDataObject* pdo = reinterpret_cast<IDataObject*>(
        impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pDataSource, &kIID_IDataObject));
    if (pdo) {
        FORMATETC fmt;
        fmt.cfFormat = RetailCfLinkSource();
        fmt.ptd = nullptr;
        fmt.dwAspect = DVASPECT_CONTENT;
        fmt.lindex = -1;
        fmt.tymed = static_cast<DWORD>(-1);
        if (pdo->QueryGetData(&fmt) == S_OK)
            dwEffects |= DROPEFFECT_LINK;
    }

    RECT rectDrag = { 0, 0, 0, 0 };
    if (!lpRectStartDrag) {
        ::SetRect(&rectDrag, lpItemRect->left, lpItemRect->top,
                  lpItemRect->left, lpItemRect->top);
        lpRectStartDrag = &rectDrag;
    }
    unsigned long dropEffect =
        impl__DoDragDrop_COleDataSource__QEAAKKPEBUtagRECT__PEAVCOleDropSource___Z(
            pDataSource, dwEffects, lpRectStartDrag, nullptr);
    impl__InternalRelease_CCmdTarget__QEAAKXZ(pDataSource);
    return dropEffect;
}

// Retail mfc140u RVA 0x26a890.
// Symbol: ?GetClipboardData@COleServerItem@@QEAAXPEAVCOleDataSource@@HPEAUtagPOINT@@PEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__GetClipboardData_COleServerItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
    COleServerItem* pThis, COleDataSource* pDataSource, int bIncludeLink,
    POINT* lpOffset, SIZE* lpSize)
{
    STGMEDIUM medium;
    auto cache = [&](const wchar_t* format) {
        impl__CacheData_COleDataSource__QEAAXGPEAUtagSTGMEDIUM__PEAUtagFORMATETC___Z(
            pDataSource, static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(format)), &medium, nullptr);
    };
    impl__GetEmbedSourceData_COleServerItem__QEAAXPEAUtagSTGMEDIUM___Z(pThis, &medium);
    cache(L"Embed Source");
    impl__GetObjectDescriptorData_COleServerItem__QEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(pThis, lpOffset, lpSize, &medium);
    cache(L"Object Descriptor");
    impl__AddOtherClipboardData_COleServerItem__QEAAXPEAVCOleDataSource___Z(pThis, pDataSource);
    if (bIncludeLink && impl__GetLinkSourceData_COleServerItem__QEAAHPEAUtagSTGMEDIUM___Z(pThis, &medium)) {
        cache(L"Link Source");
        impl__GetObjectDescriptorData_COleServerItem__QEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(pThis, lpOffset, lpSize, &medium);
        cache(L"Link Source Descriptor");
    }
}

// Retail mfc140u RVA 0x26a1d0: return the item's own nested IDataObject
// through CCmdTarget::GetInterface. Its data-transfer methods forward to the
// embedded data source; advise operations use the item's holder at +0x68.
// Symbol: ?GetDataObject@COleServerItem@@QEAAPEAUIDataObject@@XZ
extern "C" void* MS_ABI impl__GetDataObject_COleServerItem__QEAAPEAUIDataObject__XZ(
    COleServerItem* pThis)
{
    return ItemInterface(pThis, kIID_IDataObject);
}

// Retail mfc140u RVA 0x26a970.
// Symbol: ?GetEmbedSourceData@COleServerItem@@QEAAXPEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__GetEmbedSourceData_COleServerItem__QEAAXPEAUtagSTGMEDIUM___Z(
    COleServerItem* pThis, STGMEDIUM* lpStgMedium)
{
    ILockBytes* bytes = nullptr;
    HRESULT hr = ::CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes);
    if (hr != S_OK) AfxThrowOleException(hr);
    IStorage* storage = nullptr;
    hr = ::StgCreateDocfileOnILockBytes(bytes, STGM_SHARE_EXCLUSIVE | STGM_CREATE | STGM_READWRITE, 0, &storage);
    if (hr != S_OK) { bytes->Release(); AfxThrowOleException(hr); }
    auto* doc = static_cast<COleDocument*>(pThis->m_pDocument);
    if (!doc) AfxThrowInvalidArgException();
    doc->m_bSameAsLoad = doc->m_bRemember = FALSE;
    try {
        openmfc::ole_dialog_abi::Call<42, void>(pThis, storage);
        impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(doc, FALSE, nullptr);
    } catch (...) {
        storage->Release(); bytes->Release();
        doc->m_bSameAsLoad = doc->m_bRemember = TRUE;
        throw;
    }
    doc->m_bSameAsLoad = doc->m_bRemember = TRUE;
    bytes->Release();
    lpStgMedium->tymed = TYMED_ISTORAGE;
    lpStgMedium->pstg = storage;
    lpStgMedium->pUnkForRelease = nullptr;
}

// Retail mfc140u RVA 0x26abd0.
// Symbol: ?GetLinkSourceData@COleServerItem@@QEAAHPEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__GetLinkSourceData_COleServerItem__QEAAHPEAUtagSTGMEDIUM___Z(
    COleServerItem* pThis, STGMEDIUM* lpStgMedium)
{
    auto* object = reinterpret_cast<IOleObject*>(ItemInterface(pThis, kIID_IOleObject));
    IMoniker* moniker = nullptr;
    if (object->GetMoniker(OLEGETMONIKER_TEMPFORUSER, OLEWHICHMK_OBJFULL, &moniker) != S_OK)
        return FALSE;
    IStream* stream = nullptr;
    if (::CreateStreamOnHGlobal(nullptr, TRUE, &stream) != S_OK) {
        moniker->Release(); AfxThrowMemoryException();
    }
    HRESULT hr = ::OleSaveToStream(moniker, stream);
    moniker->Release();
    if (hr != S_OK) { stream->Release(); AfxThrowOleException(hr); }
    auto* doc = static_cast<COleServerDoc*>(pThis->m_pDocument);
    hr = ::WriteClassStm(stream, doc->m_pFactory->m_clsid);
    if (hr != S_OK) { stream->Release(); AfxThrowOleException(hr); }
    lpStgMedium->tymed = TYMED_ISTREAM;
    lpStgMedium->pstm = stream;
    lpStgMedium->pUnkForRelease = nullptr;
    return TRUE;
}

// COleServerItem::GetMetafileData(LPFORMATETC, LPSTGMEDIUM) -- retail 0x269210.
// Transcribed far enough to see what it needs: it requires
// lpFormatEtc->tymed & TYMED_MFPICT and lpStgMedium->hGlobal == NULL, creates a
// metafile DC (CreateMetaFileA @0x2c42a0, CMetaFileDC + CDC::Attach), calls
// the item's OnDrawEx virtual -- slot 25 / 0xc8, called with three arguments
// (pDC, lpFormatEtc->dwAspect, &size) at 0x2692a6; slot 25 is OnDrawEx, NOT
// OnDraw, which is the pure virtual TWO slots earlier (slot 23 / 0xb8 -- slot
// 24 in between is OnUpdate) -- into it, closes
// the metafile, allocates a moveable METAFILEPICT in
// GMEM_DDESHARE|GMEM_MOVEABLE (0x2002, 0x18 bytes), sets mm = MM_ANISOTROPIC,
// fills xExt/yExt from the extent the OnGetExtent virtual (slot 27, 0xd8)
// returns when OnDrawEx left it at (0,0), negating a negative yExt, and
// returns tymed 0x20 == TYMED_MFPICT.
// mfc140u RVA 0x26a450, transcribed:
//     if (!(lpFormatEtc->tymed & TYMED_MFPICT) || lpStgMedium->hGlobal != NULL)
//         return FALSE;
//     CMetaFileDC dc;                                         // vftable 0x324ff8
//     if (!dc.Attach(::CreateMetaFileW(NULL))) return FALSE;  // Create(), 0x2a2480
//     HDC hAttribDC = _AfxOleCreateDC(lpFormatEtc->ptd);      // 0x260690
//     if (hAttribDC == NULL) return FALSE;
//     dc.SetAttribDC(hAttribDC);                              // 0x2055a0
//     CSize size(0, 0);
//     BOOL bResult = OnDrawEx(&dc, lpFormatEtc->dwAspect, size);   // slot 25
//     dc.SetAttribDC(NULL);                                   // inlined
//     ::DeleteDC(hAttribDC);
//     if (!bResult) return FALSE;
//     HMETAFILE hMF = dc.Close();                             // Detach + CloseMetaFile
//     if (hMF == NULL) return FALSE;
//     HGLOBAL hPict = ::GlobalAlloc(GMEM_SHARE|GMEM_MOVEABLE /*0x2002*/, sizeof(METAFILEPICT));
//     if (hPict == NULL) { ::DeleteMetaFile(hMF); return FALSE; }
//     LPMETAFILEPICT lpPict = (LPMETAFILEPICT)::GlobalLock(hPict);
//     if (lpPict == NULL) { ::DeleteMetaFile(hMF); ::GlobalFree(hPict); return FALSE; }
//     lpPict->mm = MM_ANISOTROPIC (8); lpPict->hMF = hMF;
//     if (size.cx == 0 && size.cy == 0)
//         OnGetExtent(lpFormatEtc->dwAspect, size);           // slot 27, result ignored
//     lpPict->xExt = size.cx; lpPict->yExt = abs(size.cy);
//     ::GlobalUnlock(hPict);
//     lpStgMedium->hGlobal = hPict; lpStgMedium->tymed = TYMED_MFPICT (0x20);
//     return TRUE;
// On every exit the CMetaFileDC destructor closes and deletes a metafile that
// is still attached (retail 0x26a5a3..: Detach, CloseMetaFile, DeleteMetaFile).
// Deviations: OnDrawEx / OnGetExtent go through their export thunks (OpenMFC's
// C++ virtuals), not retail slots 25 / 27; the still-attached metafile is
// closed here explicitly because OpenMFC's ~CMetaFileDC uses
// CloseEnhMetaFile.
// Symbol: ?GetMetafileData@COleServerItem@@MEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__GetMetafileData_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium)
{
    if ((lpFormatEtc->tymed & TYMED_MFPICT) == 0 || lpStgMedium->hGlobal != nullptr)
        return FALSE;

    CMetaFileDC dc;
    struct CloseOnExit {
        CMetaFileDC* pDC;
        ~CloseOnExit() {
            if (pDC->m_hDC != nullptr) {
                HMETAFILE hMF = CloseMetaFileDC(pDC);
                if (hMF != nullptr) ::DeleteMetaFile(hMF);
            }
        }
    } closeOnExit{ &dc };

    if (!impl__Attach_CDC__QEAAHPEAUHDC_____Z(&dc, ::CreateMetaFileW(nullptr)))
        return FALSE;
    HDC hAttribDC = OleCreateDC(lpFormatEtc->ptd);
    if (hAttribDC == nullptr)
        return FALSE;
    impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(&dc, hAttribDC);
    CSize size(0, 0);
    const BOOL bResult = impl__OnDrawEx_COleServerItem__UEAAHPEAVCDC__W4tagDVASPECT__AEAVCSize___Z(
        pThis, &dc, static_cast<tagDVASPECT>(lpFormatEtc->dwAspect), &size);
    impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(&dc, nullptr);
    ::DeleteDC(hAttribDC);
    if (!bResult)
        return FALSE;

    HMETAFILE hMF = CloseMetaFileDC(&dc);
    if (hMF == nullptr)
        return FALSE;
    HGLOBAL hPict = ::GlobalAlloc(GMEM_SHARE | GMEM_MOVEABLE, sizeof(METAFILEPICT));
    if (hPict == nullptr) {
        ::DeleteMetaFile(hMF);
        return FALSE;
    }
    METAFILEPICT* lpPict = static_cast<METAFILEPICT*>(::GlobalLock(hPict));
    if (lpPict == nullptr) {
        ::DeleteMetaFile(hMF);
        ::GlobalFree(hPict);
        return FALSE;
    }
    lpPict->mm = MM_ANISOTROPIC;
    lpPict->hMF = hMF;
    if (size.cx == 0 && size.cy == 0)
        (void)impl__OnGetExtent_COleServerItem__UEAAHW4tagDVASPECT__AEAVCSize___Z(
            pThis, static_cast<tagDVASPECT>(lpFormatEtc->dwAspect), &size);
    lpPict->xExt = size.cx;
    lpPict->yExt = size.cy < 0 ? -size.cy : size.cy;
    ::GlobalUnlock(hPict);
    lpStgMedium->hGlobal = hPict;
    lpStgMedium->tymed = TYMED_MFPICT;
    return TRUE;
}

// COleServerItem::GetMoniker(OLEGETMONIKER) -- retail (0x269940), transcribed:
//     LPMONIKER pmk = NULL;
//     this->GetInterface(&IID_IOleObject)
//         ->GetMoniker(nAssign, OLEWHICHMK_OBJFULL, &pmk);   // slot 8
//     return pmk;
// That nested IOleObject (retail m_xOleObject at +0xd0) is what OpenMFC's
// COleServerItem lacks, and its GetMoniker (0x269d00) in turn walks
// m_pDocument's GetMoniker virtual and CreateItemMoniker over m_strItemName --
// neither the item name nor the document moniker hookup is modeled here.
// mfc140u twin: RVA 0x26ab80.  Deviation: retail dereferences the
// GetInterface result unchecked; it is NULL today (see ItemInterface), and
// NULL is returned for it.
// Symbol: ?GetMoniker@COleServerItem@@QEAAPEAUIMoniker@@W4tagOLEGETMONIKER@@@Z
extern "C" void* MS_ABI impl__GetMoniker_COleServerItem__QEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z(
    COleServerItem* pThis, int /*OLEGETMONIKER*/ nAssign)
{
    IOleObject* lpOleObject = reinterpret_cast<IOleObject*>(ItemInterface(pThis, kIID_IOleObject));
    LPMONIKER lpMoniker = nullptr;
    if (lpOleObject != nullptr)
        lpOleObject->GetMoniker(static_cast<DWORD>(nAssign), OLEWHICHMK_OBJFULL, &lpMoniker);
    return lpMoniker;
}

// Retail mfc140u RVA 0x26ace0.
// Symbol: ?GetObjectDescriptorData@COleServerItem@@QEAAXPEAUtagPOINT@@PEAUtagSIZE@@PEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__GetObjectDescriptorData_COleServerItem__QEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
    COleServerItem* pThis, POINT* lpOffset, SIZE* lpSize, STGMEDIUM* lpStgMedium)
{
    auto* object = reinterpret_cast<IOleObject*>(ItemInterface(pThis, kIID_IOleObject));
    POINT offset = {};
    SIZE size = {};
    HDC screen = ::GetDC(nullptr);
    auto convert = [&](LONG& x, LONG& y) {
        x = ::MulDiv(x, 2540, ::GetDeviceCaps(screen, LOGPIXELSX));
        y = ::MulDiv(y, 2540, ::GetDeviceCaps(screen, LOGPIXELSY));
    };
    if (lpOffset) { offset = *lpOffset; convert(offset.x, offset.y); }
    if (lpSize) { size = *lpSize; convert(size.cx, size.cy); }
    ::ReleaseDC(nullptr, screen);
    ::InterlockedIncrement(&pThis->m_dwRef);
    HGLOBAL descriptor = openmfc::detail::CreateOleObjectDescriptor(object, nullptr, DVASPECT_CONTENT, offset, &size);
    ::InterlockedDecrement(&pThis->m_dwRef);
    if (!descriptor) AfxThrowMemoryException();
    lpStgMedium->tymed = TYMED_HGLOBAL;
    lpStgMedium->hGlobal = descriptor;
    lpStgMedium->pUnkForRelease = nullptr;
}

// COleServerItem::GetOleObject() -- retail RVA 0x268fa0 (mfc140.dll) ==
// 0x26a1e0 (mfc140u) is a two-instruction tail call, exactly parallel to
// GetDataObject:
//     lea rdx, IID_IOleObject ; jmp CCmdTarget::GetInterface   (0x26bc00)
// Transcribed: GetInterface(&IID_IOleObject) on the item (CDocItem is now a
// CCmdTarget). The constructor installs the nested IOleObject at +0xd0,
// and its interface-map entry makes it available here.
// Symbol: ?GetOleObject@COleServerItem@@QEAAPEAUIOleObject@@XZ
extern "C" void* MS_ABI impl__GetOleObject_COleServerItem__QEAAPEAUIOleObject__XZ(
    COleServerItem* pThis)
{
    return ItemInterface(pThis, kIID_IOleObject);
}

// COleServerItem::IsBlank() const -- the mangled name is absent from
// mfc140_rva_symbols.json, but the body is recoverable from the vtable and was
// read there: CDocItem declares exactly one virtual of its own (IsBlank) after
// CCmdTarget's 22 slots, so it occupies slot 22 (0xb0). CDocItem's own vtable
// (RVA 0x32c510) has 0x7260 = `xor eax,eax; ret` there -- CDocItem::IsBlank
// returns FALSE -- while CDocObjectServerItem's (RVA 0x32cf68), which inherits
// COleServerItem's override, has 0x3ae0 = `mov $0x1,%eax; ret`. So
// COleServerItem::IsBlank() returns TRUE unconditionally: it touches no member
// and takes no branch. (0x3ae0 carries the exported name
// ?OnEraseBkgnd@CPaneTrackingWnd@@IEAAHPEAVCDC@@@Z because the retail linker
// folded every identical `return 1` body together; that fold is why IsBlank has
// no RVA of its own.) All addresses up to here are mfc140.dll (the ANSI
// twin). Independently confirmed in mfc140u: its export table maps this
// export (ordinal 7849, read with ordrva.py) straight to RVA 0x3a60
// (mfc140u), whose bytes are `mov $0x1,%eax; ret`. Transcribed exactly.
// Symbol: ?IsBlank@COleServerItem@@MEBAHXZ
extern "C" int MS_ABI impl__IsBlank_COleServerItem__MEBAHXZ(const COleServerItem* pThis) {
    (void)pThis;
    return TRUE;
}

// COleServerItem::NotifyClient(OLE_NOTIFICATION, DWORD_PTR) -- retail
// (0x268ef0), fully transcribed:
//     switch (wNotification) {
//     case 0 /*OLE_CHANGED*/:
//         if (m_lpDataAdviseHolder@0x68)
//             m_lpDataAdviseHolder->SendOnDataChange(               // slot 6
//                 this->GetInterface(&IID_IDataObject), 0, 0);
//         break;
//     case 1 /*OLE_SAVED*/:
//         if (m_lpOleAdviseHolder@0x60) m_lpOleAdviseHolder->SendOnSave();   // slot 7
//         break;
//     case 2 /*OLE_CLOSED*/:
//         if (m_lpOleAdviseHolder) m_lpOleAdviseHolder->SendOnClose();       // slot 8
//         break;
//     case 3 /*OLE_RENAMED*/:
//         if (m_lpOleAdviseHolder) m_lpOleAdviseHolder->SendOnRename(        // slot 6
//             (LPMONIKER)dwParam);
//         break;
//     }
// (The slot numbers are IOleAdviseHolder's / IDataAdviseHolder's, and the
// enumerator values are retail's, not openmfc/afxole.h's OLE_* macros.)
// mfc140u twin: RVA 0x26a130.  The holders are read at their retail offsets
// through ServerItemAdviseView (inside OpenMFC's padding).  The IDataObject
// handed to SendOnDataChange is GetInterface's result, unchecked as in retail.
// Symbol: ?NotifyClient@COleServerItem@@QEAAXW4OLE_NOTIFICATION@@_K@Z
extern "C" void MS_ABI impl__NotifyClient_COleServerItem__QEAAXW4OLE_NOTIFICATION___K_Z(
    COleServerItem* pThis, unsigned int wNotification, ULONG_PTR dwParam)
{
    ServerItemAdviseView* view = AdviseView(pThis);
    switch (wNotification) {
    case kRetailOleChanged:
        if (view->m_lpDataAdviseHolder != nullptr)
            view->m_lpDataAdviseHolder->SendOnDataChange(
                reinterpret_cast<IDataObject*>(ItemInterface(pThis, kIID_IDataObject)), 0, 0);
        break;
    case kRetailOleSaved:
        if (view->m_lpOleAdviseHolder != nullptr)
            view->m_lpOleAdviseHolder->SendOnSave();
        break;
    case kRetailOleClosed:
        if (view->m_lpOleAdviseHolder != nullptr)
            view->m_lpOleAdviseHolder->SendOnClose();
        break;
    case kRetailOleRenamed:
        if (view->m_lpOleAdviseHolder != nullptr)
            view->m_lpOleAdviseHolder->SendOnRename(reinterpret_cast<IMoniker*>(dwParam));
        break;
    default:
        break;
    }
}

// COleServerItem::OnDoVerb(LONG) -- retail (0x2690d0), transcribed from the
// jump table:
//     iVerb == -1 (OLEIVERB_SHOW) or 0 (OLEIVERB_PRIMARY) -> slot 33 OnShow
//     iVerb == -2 (OLEIVERB_OPEN) or 1                    -> slot 34 OnOpen
//     iVerb == -3 (OLEIVERB_HIDE) or 2                    -> slot 35 OnHide
//     iVerb <  0  (any other)  -> AfxThrowOleException(E_NOTIMPL)
//     iVerb >= 0  (any other)  -> call vtable slot 28 with argument 0, then
//                                 AfxThrowOleException(0x00040180
//                                 == OLEOBJ_S_INVALIDVERB)
// Slot 28 is OnDoVerb itself: XOleObject::DoVerb (0x269f40) calls vtable slot
// 0xe0 with its iVerb argument. So the last branch is a re-entry with iVerb 0,
// the primary verb, which the first case arm above routes to OnShow --
// transcribed here as a direct OnShow() call rather than a recursive call.
// Dispatch is direct rather than virtual: OpenMFC does not declare OnShow /
// OnOpen / OnHide as virtuals, so a derived override is not picked up.
// Symbol: ?OnDoVerb@COleServerItem@@UEAAXJ@Z
extern "C" void MS_ABI impl__OnDoVerb_COleServerItem__UEAAXJ_Z(
    COleServerItem* pThis, long iVerb)
{
    if (!pThis) return;
    switch (iVerb) {
    case OLEIVERB_PRIMARY:      // 0
    case OLEIVERB_SHOW:         // -1
        impl__OnShow_COleServerItem__MEAAXXZ(pThis);
        return;
    case OLEIVERB_OPEN:         // -2
    case 1:
        impl__OnOpen_COleServerItem__MEAAXXZ(pThis);
        return;
    case OLEIVERB_HIDE:         // -3
    case 2:
        impl__OnHide_COleServerItem__MEAAXXZ(pThis);
        return;
    default:
        break;
    }
    if (iVerb < 0) {
        // Retail follows this call with int3: it never returns. The explicit
        // return keeps the two arms separate regardless.
        impl__AfxThrowOleException__YAXJ_Z(E_NOTIMPL);
        return;
    }
    impl__OnShow_COleServerItem__MEAAXXZ(pThis);
    impl__AfxThrowOleException__YAXJ_Z(OLEOBJ_S_INVALIDVERB);
}

// Symbol: ?OnFinalRelease@COleServerItem@@UEAAXXZ
extern "C" void MS_ABI impl__OnFinalRelease_COleServerItem__UEAAXXZ(COleServerItem* pThis)
{
    // Retail mfc140u 0x26aeb0 protects the document while unlocking/deleting.
    auto* document=pThis->m_pDocument;
    if(!document)AfxThrowInvalidArgException();
    ::InterlockedIncrement(&document->m_dwRef);
    if(pThis->m_bNeedUnlock) {
        ::CoLockObjectExternal(impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(document,&IID_IUnknown),FALSE,TRUE);
        pThis->m_bNeedUnlock=FALSE;
    }
    if(pThis->m_bAutoDelete)openmfc::ole_dialog_abi::Call<1,void*>(pThis,1u);
    impl__InternalRelease_CCmdTarget__QEAAKXZ(document);
}

// COleServerItem::OnGetClipboardData(BOOL, LPPOINT, LPSIZE) -- retail
// (0x2694a0), transcribed:
//     p = operator new(0x60);                       // sizeof(COleDataSource)
//     pDataSource = p ? new (p) COleDataSource : NULL;
//     GetClipboardData(pDataSource, bIncludeLink, lpOffset, lpSize); // 0x269650
//     return pDataSource;
// The call is bracketed by retail's unwind bookkeeping (the data source is
// spilled to a frame slot and the call is followed by the usual funclet nop),
// i.e. a throw out of GetClipboardData destroys the new data source. That
// unwind cleanup is the one part not reproduced here.
// GetClipboardData is a stub here, so the caller currently gets an empty but
// valid, owned COleDataSource. Note retail makes no non-NULL guarantee: at
// 0x2694c7 it tests operator new's result and returns NULL when the allocation
// failed (`xor %ebx,%ebx` at 0x2694d9). An earlier revision of this comment
// claimed retail guarantees a non-NULL data source; it does not.
// Symbol: ?OnGetClipboardData@COleServerItem@@UEAAPEAVCOleDataSource@@HPEAUtagPOINT@@PEAUtagSIZE@@@Z
extern "C" void* MS_ABI impl__OnGetClipboardData_COleServerItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
    COleServerItem* pThis, int bIncludeLink, POINT* lpOffset, SIZE* lpSize)
{
    if (!pThis) return nullptr;
    COleDataSource* pDataSource = new COleDataSource();
    impl__GetClipboardData_COleServerItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        pThis, pDataSource, bIncludeLink, lpOffset, lpSize);
    return pDataSource;
}

// COleServerItem::OnHide() -- retail (0x2691e0), transcribed in full:
//     pDoc = m_pDocument@0x40;
//     if (pDoc == NULL) AfxThrowInvalidArgException();  // 0x225b80, then int3
//     pDoc-><document virtual at slot 91 (0x2d8)>(0);
// Slot 91 is ?OnShowDocument@COleServerDoc@@MEAAXH@Z (RVA 0x265540). That is
// established from a vtable dump, not inferred: the document vtable's TRUE base
// is RVA 0x2efe28 -- COleServerDocEx's, which is the only shipping table in
// mfc140 that instantiates COleServerDoc's virtuals (0x265540 occurs exactly
// once in the image, and so does ?OnDeactivate@COleServerDoc@@ at 0x2f0108) --
// and 0x2efe28 + 0x2d8 == 0x2f0100 holds 0x265540. Base cross-checked on two
// other slots used by this file: +0x238 (slot 71) is
// ?GetStartPosition@COleDocument@@ (0x2531d0) and +0x288 (slot 81) is
// ?SaveToStorage@COleLinkingDoc@@ (0x25d300). OnOpen passes 1 and OnHide
// passes 0. (Two earlier revisions of this comment were wrong here: the first
// said the identification rested on the signature and argument shape alone;
// the second cited "COleServerDoc's vtable at RVA 0x2f0100", which is the
// ADDRESS OF SLOT 91, not the base -- reading a table at 0x2f0100 decodes
// CWnd/CBasePane accessibility entries, a different class.)
// Symbol: ?OnHide@COleServerItem@@MEAAXXZ
extern "C" void MS_ABI impl__OnHide_COleServerItem__MEAAXXZ(COleServerItem* pThis)
{
    if (!pThis) return;
    COleServerDoc* pDoc = pThis->GetDocument();
    if (pDoc) pDoc->OnShowDocument(FALSE);
}

// COleServerItem::OnInitFromData(COleDataObject*, BOOL) -- retail (0x269460)
// is a stack adjust and three instructions, and never returns:
//     sub $0x28,%rsp ; mov ecx, 0x80004001 ; call AfxThrowOleException ; int3
// i.e. the base implementation unconditionally throws COleException(E_NOTIMPL);
// a server that wants "insert from data" overrides it. Transcribed as such.
// The trailing `return FALSE` is unreachable in retail (int3 follows the call)
// and exists only because this thunk's C++ signature requires a return.
// Symbol: ?OnInitFromData@COleServerItem@@UEAAHPEAVCOleDataObject@@H@Z
extern "C" int MS_ABI impl__OnInitFromData_COleServerItem__UEAAHPEAVCOleDataObject__H_Z(
    COleServerItem* pThis, COleDataObject* pDataObject, int bCreation)
{
    (void)pThis; (void)pDataObject; (void)bCreation;
    impl__AfxThrowOleException__YAXJ_Z(E_NOTIMPL);
    return 0;
}

// COleServerItem::OnOpen() -- retail (0x2691b0), transcribed in full:
//     pDoc = m_pDocument@0x40;
//     if (pDoc == NULL) AfxThrowInvalidArgException();  // 0x225b80, then int3
//     pDoc-><document virtual at slot 91 (0x2d8)>(1);   // see OnHide below
// Symbol: ?OnOpen@COleServerItem@@MEAAXXZ
extern "C" void MS_ABI impl__OnOpen_COleServerItem__MEAAXXZ(COleServerItem* pThis)
{
    if (!pThis) return;
    COleServerDoc* pDoc = pThis->GetDocument();
    if (pDoc) pDoc->OnShowDocument(TRUE);
}

// COleServerItem::OnQueryUpdateItems() -- retail (0x268fb0), transcribed:
//     COleDocument* pDoc = m_pDocument@0x40;
//     if (pDoc == NULL) AfxThrowInvalidArgException();  // 0x225b80, then int3
//     POSITION pos = pDoc->GetStartPosition();          // vtable slot 71 (0x238)
//     while ((pItem = pDoc->GetNextItemOfKind(pos,               // call 0x2531e0
//                     RUNTIME_CLASS(COleClientItem))))   // rtc at .rdata 0x32c5f8
//         if (pItem->m_lpObject@0x48->IsUpToDate() != S_OK)   // IOleObject slot 14
//             return TRUE;
//     return FALSE;
// OpenMFC spells the enumerator GetStartPosition()/GetNextClientItem(POSITION&)
// (real definitions in core/ole/COleDocument.cpp) and keeps the OLE object in
// the public COleClientItem::m_lpObject, so the loop maps over directly.
// Symbol: ?OnQueryUpdateItems@COleServerItem@@UEAAHXZ
extern "C" int MS_ABI impl__OnQueryUpdateItems_COleServerItem__UEAAHXZ(COleServerItem* pThis)
{
    if (!pThis) return FALSE;
    COleDocument* pDoc = pThis->GetDocument();
    if (!pDoc) return FALSE;
    void* pos = impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ(pDoc);
    COleClientItem* pItem;
    while ((pItem = impl__GetNextClientItem_COleDocument__QEBAPEAVCOleClientItem__AEAPEAU__POSITION___Z(
                pDoc, &pos)) != nullptr) {
        if (pItem->m_lpObject != nullptr && pItem->m_lpObject->IsUpToDate() != S_OK)
            return TRUE;
    }
    return FALSE;
}

// COleServerItem::OnRenderData(LPFORMATETC, LPSTGMEDIUM) -- retail (0x269bd0),
// transcribed in full (it is nine instructions):
//     if (lpFormatEtc->lindex == -1 && lpFormatEtc->cfFormat == CF_METAFILEPICT)
//         return GetMetafileData(lpFormatEtc, lpStgMedium);  // vtable slot 41
//     return FALSE;
// GetMetafileData is a stub here (see its comment), so the metafile branch
// currently also returns FALSE; the shape is kept so implementing
// GetMetafileData is all that is needed. Dispatch is direct, not virtual:
// OpenMFC does not declare GetMetafileData on COleServerItem.
// Symbol: ?OnRenderData@COleServerItem@@UEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__OnRenderData_COleServerItem__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium)
{
    if (!pThis || !lpFormatEtc) return FALSE;
    if (lpFormatEtc->lindex == -1 && lpFormatEtc->cfFormat == CF_METAFILEPICT)
        return impl__GetMetafileData_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
            pThis, lpFormatEtc, lpStgMedium);
    return FALSE;
}

// The four base-class virtuals below have no body of their own in retail:
// each export is an ICF fold onto a shared `return 0` instruction pair, which
// is why none of their mangled names is in either RVA symbol map. The bodies
// were pinned two independent ways:
//   * mfc140u's export table (read by ordinal with ordrva.py) maps every one
//     of them to RVA 0x71e0 (mfc140u), whose bytes are
//     `xor %eax,%eax; ret`: OnRenderFileData (ord 10907), OnRenderGlobalData
//     (ord 10912), OnSetColorScheme (ord 11027), OnSetData (ord 11053).
//   * In mfc140.dll (the ANSI twin), CDocObjectServerItem's vtable -- RVA
//     0x32cf68 (mfc140.dll), the one shipping table that instantiates
//     COleServerItem's virtuals -- holds 0x7260 (mfc140.dll), the same
//     `xor %eax,%eax; ret`, at exactly those four slots: 29 (0xe8)
//     OnSetColorScheme, 37 (0x128) OnRenderGlobalData, 38 (0x130)
//     OnRenderFileData, 40 (0x140) OnSetData. That slot order was checked
//     against the declaration order in the shipping afxole.h.
// So each returns FALSE, reads no member, touches no argument (OnSetData does
// not release the medium even when bRelease is TRUE; OnRenderGlobalData does
// not write *phGlobal). The bodies below are retail-exact.

// Symbol: ?OnRenderFileData@COleServerItem@@UEAAHPEAUtagFORMATETC@@PEAVCFile@@@Z
extern "C" int MS_ABI impl__OnRenderFileData_COleServerItem__UEAAHPEAUtagFORMATETC__PEAVCFile___Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, CFile* pFile)
{
    (void)pThis; (void)lpFormatEtc; (void)pFile;
    return FALSE;
}

// Symbol: ?OnRenderGlobalData@COleServerItem@@UEAAHPEAUtagFORMATETC@@PEAPEAX@Z
extern "C" int MS_ABI impl__OnRenderGlobalData_COleServerItem__UEAAHPEAUtagFORMATETC__PEAPEAX_Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, HGLOBAL* phGlobal)
{
    (void)pThis; (void)lpFormatEtc; (void)phGlobal;
    return FALSE;
}

// Retail mfc140u RVA 0x26adb0.
// Symbol: ?OnSaveEmbedding@COleServerItem@@MEAAXPEAUIStorage@@@Z
extern "C" void MS_ABI impl__OnSaveEmbedding_COleServerItem__MEAAXPEAUIStorage___Z(
    COleServerItem* pThis, IStorage* lpStorage)
{
    auto* doc = static_cast<COleDocument*>(pThis->m_pDocument);
    if (!doc) AfxThrowInvalidArgException();
    IStorage* saved = doc->m_lpRootStg;
    doc->m_lpRootStg = lpStorage;
    try { openmfc::ole_dialog_abi::Call<81, void>(doc, static_cast<CObject*>(pThis)); }
    catch (...) { doc->m_lpRootStg = saved; throw; }
    doc->m_lpRootStg = saved;
}

// COleServerItem::OnSetColorScheme(const LOGPALETTE*) -- retail-exact
// `return FALSE`; see the note above OnRenderFileData.
// Symbol: ?OnSetColorScheme@COleServerItem@@UEAAHPEBUtagLOGPALETTE@@@Z
extern "C" int MS_ABI impl__OnSetColorScheme_COleServerItem__UEAAHPEBUtagLOGPALETTE___Z(
    COleServerItem* pThis, const LOGPALETTE* lpLogPalette)
{
    (void)pThis; (void)lpLogPalette;
    return FALSE;
}

// COleServerItem::OnSetData(LPFORMATETC, LPSTGMEDIUM, BOOL) -- retail-exact
// `return FALSE`; see the note above OnRenderFileData.
// Symbol: ?OnSetData@COleServerItem@@UEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" int MS_ABI impl__OnSetData_COleServerItem__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(
    COleServerItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium, int bRelease)
{
    (void)pThis; (void)lpFormatEtc; (void)lpStgMedium; (void)bRelease;
    return FALSE;
}

// COleServerItem::OnShow() -- retail (0x269170), transcribed in full:
//     pDoc = m_pDocument@0x40;
//     if (pDoc == NULL) AfxThrowInvalidArgException();  // 0x225b80, then int3
//     if (!pDoc->ActivateInPlace())       // direct call to 0x265b50
//         this->OnOpen();                 // vtable slot 34 (0x110)
// COleServerDoc::ActivateInPlace is reached through its own export thunk
// (implemented in core/ole/COleServerDoc.cpp, where it currently returns FALSE
// because no in-place frame state is modeled) -- so today this always falls
// through to OnOpen, which is retail's non-in-place path.
// Symbol: ?OnShow@COleServerItem@@MEAAXXZ
extern "C" void MS_ABI impl__OnShow_COleServerItem__MEAAXXZ(COleServerItem* pThis)
{
    if (!pThis) return;
    COleServerDoc* pDoc = pThis->GetDocument();
    if (!pDoc) return;
    if (!impl__ActivateInPlace_COleServerDoc__QEAAHXZ(pDoc))
        impl__OnOpen_COleServerItem__MEAAXXZ(pThis);
}

// COleServerItem::OnUpdate(COleServerItem*, LPARAM, CObject*, DVASPECT) --
// retail (0x264a70) is three instructions:
//     movslq [rsp+0x28], r8   ; r8 = (LONG_PTR)nDrawAspect  (5th arg, on stack)
//     xor    edx, edx         ; edx = 0 == OLE_CHANGED
//     jmp    NotifyClient                                  (0x268ef0)
// i.e. NotifyClient(OLE_CHANGED, nDrawAspect); pSender/lHint/pHint are ignored.
// The 0 is retail's OLE_NOTIFICATION::OLE_CHANGED, not openmfc/afxole.h's
// OLE_CHANGED macro (which is 5 -- see the note at the top of this file).
// NotifyClient is a stub here, so this presently does nothing observable.
// Symbol: ?OnUpdate@COleServerItem@@UEAAXPEAV1@_JPEAVCObject@@W4tagDVASPECT@@@Z
extern "C" void MS_ABI impl__OnUpdate_COleServerItem__UEAAXPEAV1__JPEAVCObject__W4tagDVASPECT___Z(
    COleServerItem* pThis, COleServerItem* pSender, LONG_PTR lHint,
    CObject* pHint, int /*DVASPECT*/ nDrawAspect)
{
    (void)pSender; (void)lHint; (void)pHint;
    if (!pThis) return;
    impl__NotifyClient_COleServerItem__QEAAXW4OLE_NOTIFICATION___K_Z(
        pThis, kRetailOleChanged, static_cast<ULONG_PTR>(static_cast<LONG_PTR>(nDrawAspect)));
}

// COleServerItem::OnUpdateItems() -- retail (0x269020), transcribed:
//     COleDocument* pDoc = m_pDocument@0x40;
//     if (pDoc == NULL) AfxThrowInvalidArgException();  // 0x225b80, then int3
//     POSITION pos = pDoc->GetStartPosition();          // vtable slot 71 (0x238)
//     while ((pItem = pDoc->GetNextItemOfKind(pos,               // call 0x2531e0
//                     RUNTIME_CLASS(COleClientItem))))   // rtc at .rdata 0x32c5f8
//         if (pItem->m_lpObject@0x48->IsUpToDate() != S_OK)  // IOleObject slot 14
//             pItem->m_lpObject->Update();                   // IOleObject slot 13
// Symbol: ?OnUpdateItems@COleServerItem@@UEAAXXZ
extern "C" void MS_ABI impl__OnUpdateItems_COleServerItem__UEAAXXZ(COleServerItem* pThis)
{
    if (!pThis) return;
    COleDocument* pDoc = pThis->GetDocument();
    if (!pDoc) return;
    void* pos = impl__GetStartPosition_COleDocument__UEBAPEAU__POSITION__XZ(pDoc);
    COleClientItem* pItem;
    while ((pItem = impl__GetNextClientItem_COleDocument__QEBAPEAVCOleClientItem__AEAPEAU__POSITION___Z(
                pDoc, &pos)) != nullptr) {
        if (pItem->m_lpObject != nullptr && pItem->m_lpObject->IsUpToDate() != S_OK)
            pItem->m_lpObject->Update();
    }
}

//===========================================================================
// COleServerItem::XOleObject / XDataObject -- the item's nested COM
// sub-objects.
//
// Every export below is a method on one of two interface sub-objects embedded
// in the retail COleServerItem: m_xOleObject at +0xd0 and m_xDataObject at
// +0xd8. Each one starts by recovering the owning item with pointer
// arithmetic on its own `this` -- `lea rbx,[rcx-0xd0]` (e.g. XOleObject::
// GetExtent 0x26a1b0, ::DoVerb 0x269f40, ::GetClipboardData 0x269ec0) or
// `rcx-0xd8` (XDataObject::DAdvise 0x26a490) -- and then works through that
// item.
//
// OpenMFC's COleServerItem has no such sub-objects: the class carries
// m_pServerDoc, m_bAutoDelete and an opaque 136-byte padding array, and
// nothing ever writes an interface vptr into it. So there is no `this` for
// these methods to be called on, and the offsets above cannot be applied to an
// OpenMFC item without reading uninitialised padding.
//
// The gap is one level deeper than "the sub-objects are missing": OpenMFC
// declares `class CDocItem : public CObject` (include/openmfc/afxole.h:478),
// so an OpenMFC COleServerItem is not a CCmdTarget at all. Retail's is -- its
// own AFX_INTERFACEMAP lives at .rdata 0x32ec80 ({ GetThisInterfaceMap@
// CCmdTarget, entries at 0x347a70 }) and that entry array reads exactly
// { &IID_IOleObject (0x2d7ae8), 0xd0 }, { &IID_IDataObject (0x2d7a08), 0xd8 },
// { NULL, -1 } -- an independent confirmation of the two sub-object offsets
// used throughout this section.
// So where a body below says "CCmdTarget::GetInterface returns NULL because
// the g_imap_* tables are empty", that is true but not the whole story: this
// class has no interface map to populate until CDocItem is reparented onto
// CCmdTarget. Both halves are reported in headerRequests.
//
// So this section splits four ways, and each body says which case it is in:
//   * XOleObject::Update and ::IsUpToDate need nothing from the item but the
//     item itself, which they hand straight to an item-level thunk. They
//     recover it with retail's METHOD_PROLOGUE constant (ItemFromXOleObject,
//     this - 0xd0) and are written against that; they are unreachable until an
//     IOleObject vptr is installed at item+0xd0, and from then on behave as
//     retail does apart from the deviations listed at each body.
//   * Retail bodies that never touch the object are transcribed exactly:
//     XDataObject::GetCanonicalFormatEtc; XOleObject::GetClientSite, ::Close,
//     ::SetClientSite, ::SetHostNames, ::SetMoniker, ::InitFromData (all
//     E_NOTIMPL) and ::SetExtent (E_FAIL).
//   * The advise-holder methods -- ::Unadvise, XDataObject::DUnadvise,
//     ::EnumAdvise, ::EnumDAdvise -- reproduce their no-holder arm, which is
//     the only arm OpenMFC can ever reach because nothing here creates a
//     holder.
//   * Everything else is a stub. Where retail unconditionally initialises an
//     out-parameter before it first touches the item, that store IS
//     reproduced, and the stub then returns a failure HRESULT rather than the
//     generated stub's 0 == S_OK -- reporting success while leaving an
//     out-parameter unwritten is the one outcome that actively corrupts a
//     caller. Every such return value is flagged in its own comment as either
//     retail-exact for this state or a stated deviation.
// The layout gap itself is reported once, in headerRequests.
//
// Where a method's own mangled name is missing from mfc140_rva_symbols.json,
// its body was recovered from the two sub-object vtables instead. Note the
// vtable RVAs below are the true bases (slot 0 == QueryInterface); an earlier
// revision of this comment cited 0x32edf8 and 0x32ecc8, which are slot 4 and
// slot 6 of those tables, and the same off-by-N applied to
// CDocObjectServerItem's vtable, cited as 0x32d048 where the base is 0x32cf68.
//
// One trap when editing this section: the generated stubs below were emitted
// WITHOUT a leading `this` parameter, so in an ms_abi function the first
// declared parameter lands in RCX and actually receives the sub-object pointer.
// That is harmless while a body only returns a constant, but any body that
// dereferences a parameter must declare `void* pThis` first or it will write
// through the interface pointer. The bodies here that take arguments do.
//
// COleServerItem's XOleObject vtable is at RVA 0x32edd8 (IOleObject slot order:
// 3 SetClientSite ... 6 Close ... 21 EnumAdvise ... 23 SetColorScheme) and its
// XDataObject vtable at RVA 0x32ec98 (IDataObject slot order: 3 GetData ...
// 10 DUnadvise, 11 EnumDAdvise).
//===========================================================================

// COleServerItem::XOleObject::Advise(IAdviseSink*, DWORD*) -- retail
// (0x26a240), transcribed:
//     // `lea -0x70(%rcx),%rbx` at 0x26a24f does NOT produce the item: for a
//     // sub-object at item+0xd0 it produces &item->m_lpOleAdviseHolder
//     // (item+0x60) directly, and every later access is through that address.
//     LPOLEADVISEHOLDER* pp = &item->m_lpOleAdviseHolder;   // item+0x60
//     *pdwConnection = 0;                    // 32-bit store, before any deref
//     if (*pp == NULL && CreateOleAdviseHolder(pp) != S_OK) // ole32 @0x2c5a70
//         return E_OUTOFMEMORY;                             // 0x8007000e
//     return (*pp)->Advise(pAdvSink, pdwConnection);        // holder slot 3
// OpenMFC has no nested sub-object and no m_lpOleAdviseHolder member, so a
// holder can never exist here and the E_OUTOFMEMORY arm is the only one
// reachable; that is what is returned. The `*pdwConnection = 0` store is
// retail-exact -- it precedes every dereference. The generated stub returned
// 0 == S_OK and left *pdwConnection unwritten, i.e. handed the caller an
// uninitialised advise cookie. Unreachable in practice either way, because
// COleServerItem::GetOleObject() hands out NULL.
// Symbol: ?Advise@XOleObject@COleServerItem@@UEAAJPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__Advise_XOleObject_COleServerItem__UEAAJPEAUIAdviseSink__PEAK_Z(
    void* pThis, void* pAdvSink, unsigned long* pdwConnection)
{
    (void)pThis; (void)pAdvSink;
    if (pdwConnection) *pdwConnection = 0;
    return E_OUTOFMEMORY;
}

// COleServerItem::XOleObject::Close(DWORD) -- the mangled name is absent from
// mfc140_rva_symbols.json, but the body was recovered from the XOleObject
// vtable at RVA 0x32edd8: IOleObject slot 6 (Close) holds 0xf540, which
// disassembles to `mov $0x80004001,%eax; ret` -- E_NOTIMPL, with `this`, the
// item and dwSaveOption all untouched. (Slots 3 SetClientSite, 5 SetHostNames,
// 7 SetMoniker and 9 InitFromData carry the same folded body; the exported name
// on it, ?UpdateUI@CDHtmlDialog@@UEAAJXZ, is just the ICF representative.)
// Closing a *document* is COleServerDoc's job, so the item's IOleObject
// declines. Transcribes exactly without the nested sub-object.
// NOTE: the generated stub returned 0 == S_OK here, which told containers the
// close had succeeded.
// Symbol: ?Close@XOleObject@COleServerItem@@UEAAJK@Z
extern "C" long MS_ABI impl__Close_XOleObject_COleServerItem__UEAAJK_Z(
    void* pThis, unsigned long dwSaveOption)
{
    (void)pThis; (void)dwSaveOption;
    return E_NOTIMPL;
}

// COleServerItem::XDataObject::DAdvise(FORMATETC*, DWORD, IAdviseSink*, DWORD*)
// -- retail (0x26a490), transcribed:
//     if (lpFormatEtc == NULL) return E_INVALIDARG;         // 0x80070057
//     if (pdwConnection == NULL) return E_POINTER;          // 0x80004003
//     *pdwConnection = 0;
//     COleServerItem* pThis = this - 0xd8;
//     FORMATETC fmt = *lpFormatEtc;              // normalised 32-byte copy
//     if (fmt.cfFormat == CF_METAFILEPICT && fmt.dwAspect == DVASPECT_DOCPRINT)
//         fmt.dwAspect = DVASPECT_CONTENT;       // 4 -> 1
//     // a wholly-wildcard FORMATETC (cfFormat 0, ptd NULL, aspect/lindex/
//     // tymed all -1) is accepted unconditionally; otherwise the item's own
//     // IDataObject must accept it:
//     if (!wildcard &&
//         pThis->GetInterface(&IID_IDataObject)->QueryGetData(&fmt) != S_OK)
//         return DV_E_FORMATETC;                            // 0x80040064
//     if (pThis->m_lpDataAdviseHolder@0x68 == NULL &&
//         CreateDataAdviseHolder(&pThis->m_lpDataAdviseHolder) != S_OK)
//         return E_OUTOFMEMORY;                    // ole32 @0x2c5aa8
//     return pThis->m_lpDataAdviseHolder->DAdvise(
//         (IDataObject*)this, lpFormatEtc, advf, pAdvSink, pdwConnection);
//         // holder slot 3 -- and it forwards the caller's ORIGINAL FORMATETC,
//         // not the normalised copy the QueryGetData test was run on.
// The two argument checks and the `*pdwConnection = 0` store are retail-exact
// (all three precede `lea -0xd8(%rcx),%rdi`). Past them OpenMFC has neither the
// nested sub-object nor an m_lpDataAdviseHolder member, so, as in
// XOleObject::Advise above, the permanent no-holder state returns
// E_OUTOFMEMORY. The generated stub returned 0 == S_OK with *pdwConnection
// unwritten. Unreachable in practice (GetDataObject hands out NULL).
// Symbol: ?DAdvise@XDataObject@COleServerItem@@UEAAJPEAUtagFORMATETC@@KPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__DAdvise_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z(
    void* pThis, FORMATETC* lpFormatEtc, unsigned long advf, void* pAdvSink,
    unsigned long* pdwConnection)
{
    (void)pThis; (void)advf; (void)pAdvSink;
    if (!lpFormatEtc) return E_INVALIDARG;
    if (!pdwConnection) return E_POINTER;
    *pdwConnection = 0;
    return E_OUTOFMEMORY;
}

// Retail mfc140u RVA 0x26b4e0 (folded with XOleObject::Unadvise).
// Symbol: ?DUnadvise@XDataObject@COleServerItem@@UEAAJK@Z
extern "C" long MS_ABI impl__DUnadvise_XDataObject_COleServerItem__UEAAJK_Z(
    void* pThis, unsigned long dwConnection)
{
    auto* holder = *reinterpret_cast<IDataAdviseHolder**>(static_cast<BYTE*>(pThis) - 0x70);
    return holder ? holder->Unadvise(dwConnection) : E_FAIL;
}

// Retail mfc140u RVA 0x26b180.
// Symbol: ?DoVerb@XOleObject@COleServerItem@@UEAAJJPEAUtagMSG@@PEAUIOleClientSite@@JPEAUHWND__@@PEBUtagRECT@@@Z
extern "C" long MS_ABI impl__DoVerb_XOleObject_COleServerItem__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(
    void* pThis, long iVerb, void* lpMsg, void* pActiveSite, long lindex,
    void* hwndParent, const void* lprcPosRect)
{
    (void)lpMsg; (void)pActiveSite; (void)lindex; (void)hwndParent; (void)lprcPosRect;
    COleServerItem* item = ItemFromXOleObject(pThis);
    openmfc::detail::CmdTargetModuleScope module(item->m_pModuleState);
    ::InterlockedIncrement(&item->m_dwRef);
    HRESULT hr = S_OK;
    try { openmfc::ole_dialog_abi::Call<28, void>(item, iVerb); }
    catch (CException* error) {
        hr = impl__Process_COleException__SAJPEBVCException___Z(error);
        error->Delete();
    }
    impl__InternalRelease_CCmdTarget__QEAAKXZ(item);
    return hr;
}

// COleServerItem::XOleObject::EnumAdvise(IEnumSTATDATA**) -- the mangled name
// is absent from mfc140_rva_symbols.json because the retail linker folded this
// body with XDataObject::EnumDAdvise, which does carry an RVA: slot 21
// (EnumAdvise) of the XOleObject vtable at RVA 0x32edd8 and slot 11
// (EnumDAdvise) of the XDataObject vtable at RVA 0x32ec98 both hold 0x26a2c0.
// The fold is exact for the same -0x70 reason as DUnadvise above -- here it
// lands on m_lpOleAdviseHolder (item+0xd0 - 0x70 == item+0x60). The body:
//     *ppenumAdvise = NULL;
//     HOLDER* p = *(this - 0x70);
//     if (p == NULL) return E_FAIL;            // 0x80004005
//     return p->EnumAdvise(ppenumAdvise);      // holder slot 5
// Only the no-holder arm is reproduced; it is the only arm OpenMFC can reach
// (nothing here ever creates an advise holder), so it is exact for this build.
// Symbol: ?EnumAdvise@XOleObject@COleServerItem@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumAdvise_XOleObject_COleServerItem__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pThis, void** ppenumAdvise)
{
    (void)pThis;
    if (ppenumAdvise) *ppenumAdvise = nullptr;
    return E_FAIL;
}

// COleServerItem::XDataObject::EnumDAdvise(IEnumSTATDATA**) -- retail
// (0x26a2c0), transcribed in full:
//     *ppenumAdvise = NULL;
//     IDataAdviseHolder* p = *(this - 0x70);   // item+0x68, m_lpDataAdviseHolder
//     if (p == NULL) return E_FAIL;            // 0x80004005
//     return p->EnumAdvise(ppenumAdvise);      // holder slot 5
// Only the no-holder arm is reproduced -- it is the only arm OpenMFC can reach,
// since DAdvise (which would create the holder) is stubbed and the holder is
// therefore permanently NULL. The generated stub returned 0 == S_OK while
// leaving *ppenumAdvise unwritten, which would have handed a caller an
// uninitialised enumerator pointer.
// Symbol: ?EnumDAdvise@XDataObject@COleServerItem@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumDAdvise_XDataObject_COleServerItem__UEAAJPEAPEAUIEnumSTATDATA___Z(
    void* pThis, void** ppenumAdvise)
{
    (void)pThis;
    if (ppenumAdvise) *ppenumAdvise = nullptr;
    return E_FAIL;
}

// COleServerItem::XDataObject::EnumFormatEtc -- retail (0x26a470) is four
// instructions: `rcx -= 0x10` then a tail jump through vtable slot 8. That
// -0x10 walks from the item's m_xDataObject (+0xd8) back to the embedded data
// source's own IDataObject (+0xc8), i.e. the whole method is a forward to
// COleDataSource's implementation. GetData (0x26a3f0, slot 3), GetDataHere
// (0x26a410, slot 4) and QueryGetData (0x26a430, slot 5) are the same four
// instructions with a different slot; SetData (0x26a450, slot 7) is the same
// forward but keeps a stack frame (`sub $0x38,%rsp` / `add $-0x10,%rcx` /
// `mov (%rcx),%rax` / `mov 0x38(%rax),%rax` / `call` / `add $0x38,%rsp` /
// `ret` -- seven instructions, not four) because it has a fifth argument that
// has to be forwarded on the stack.
// The forward itself cannot happen here: OpenMFC's COleServerItem has neither
// sub-object, so there is no `this` to walk back from.
// Stated deviation: the forward target, COleDataSource::XDataObject::
// EnumFormatEtc (0x252e10), opens with `if (ppenumFormatEtc == NULL) return
// E_POINTER; *ppenumFormatEtc = NULL;` -- those two lines are transcribed from
// it, and E_FAIL is then returned in place of the enumerator retail would have
// built. The forwarder itself performs neither check; the generated stub
// returned 0 == S_OK with *ppenumFormatEtc unwritten.
// Symbol: ?EnumFormatEtc@XDataObject@COleServerItem@@UEAAJKPEAPEAUIEnumFORMATETC@@@Z
extern "C" long MS_ABI impl__EnumFormatEtc_XDataObject_COleServerItem__UEAAJKPEAPEAUIEnumFORMATETC___Z(
    void* pThis, unsigned long dwDirection, void** ppenumFormatEtc)
{
    (void)pThis; (void)dwDirection;
    if (!ppenumFormatEtc) return E_POINTER;
    *ppenumFormatEtc = nullptr;
    return E_FAIL;
}

// COleServerItem::XOleObject::EnumVerbs(IEnumOLEVERB**) -- retail (0x269fc0),
// transcribed:
//     *ppenumOleVerb = NULL;                      // 0x269fd8, before any deref
//     CLSID clsid;
//     ((IOleObject*)(this - 0xd0)->GetInterface(&IID_IOleObject))   // 0x26bc00
//         ->GetUserClassID(&clsid);               // IOleObject slot 15 (0x78)
//     return OleRegEnumVerbs(clsid, ppenumOleVerb);       // ole32 @0x2c5920
// (The GUID operand at RVA 0x2d7ae8 reads {00000112-0000-0000-C000-
// 000000000046} == IID_IOleObject; the import slot at 0x2c5920 resolves to
// ole32!OleRegEnumVerbs. Both checked, not assumed.)
// The `*ppenumOleVerb = NULL` store is retail-exact. Past it there is no nested
// sub-object to recover the item from, and CCmdTarget::GetInterface, though
// implemented in core/runtime/CCmdTarget.cpp, returns NULL for every IID while
// the interface maps in detail/InterfaceMapsSupport.cpp are empty -- so there
// is no route to the item's CLSID.
// Stated deviation: E_FAIL is returned where retail would return
// OleRegEnumVerbs' HRESULT; the generated stub returned 0 == S_OK with
// *ppenumOleVerb unwritten.
// Symbol: ?EnumVerbs@XOleObject@COleServerItem@@UEAAJPEAPEAUIEnumOLEVERB@@@Z
extern "C" long MS_ABI impl__EnumVerbs_XOleObject_COleServerItem__UEAAJPEAPEAUIEnumOLEVERB___Z(
    void* pThis, void** ppenumOleVerb)
{
    (void)pThis;
    if (ppenumOleVerb) *ppenumOleVerb = nullptr;
    return E_FAIL;
}

// COleServerItem::XDataObject::GetCanonicalFormatEtc -- retail (0x252d30) is
// two instructions and touches nothing:
//     mov eax, 0x40130 ; ret        // 0x00040130 == DATA_S_SAMEFORMATETC
// Neither `this` nor either FORMATETC is read, so this one transcribes exactly
// even without the nested sub-object.
// Symbol: ?GetCanonicalFormatEtc@XDataObject@COleServerItem@@UEAAJPEAUtagFORMATETC@@0@Z
extern "C" long MS_ABI impl__GetCanonicalFormatEtc_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__0_Z(
    void* pThis, FORMATETC* lpFormatEtcIn, FORMATETC* lpFormatEtcOut)
{
    (void)pThis; (void)lpFormatEtcIn; (void)lpFormatEtcOut;
    return DATA_S_SAMEFORMATETC;
}

// COleServerItem::XOleObject::GetClientSite(IOleClientSite**) -- retail
// (0x269cf0) is three instructions and never reads `this`:
//     mov qword ptr [rdx], 0 ; mov eax, 0x80004001 ; ret   // E_NOTIMPL
// A server item has no client site of its own, so the base implementation
// declines. Transcribes exactly without the nested sub-object.
// Symbol: ?GetClientSite@XOleObject@COleServerItem@@UEAAJPEAPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__GetClientSite_XOleObject_COleServerItem__UEAAJPEAPEAUIOleClientSite___Z(
    void* pThis, void** ppClientSite)
{
    (void)pThis;
    if (ppClientSite) *ppClientSite = nullptr;
    return E_NOTIMPL;
}

// COleServerItem::XOleObject::GetClipboardData(DWORD, IDataObject**) -- retail
// (0x269ec0), transcribed:
//     COleServerItem* pThis = this - 0xd0;
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);         // 0x133df0
//     *ppDataObject = NULL;                                 // 0x269ee3
//     COleDataSource* pSource =
//         pThis->OnGetClipboardData(TRUE, NULL, NULL);      // vtable slot 30
//     *ppDataObject = pSource->GetInterface(&IID_IDataObject);   // 0x26bc00
//     return S_OK;                                          // unconditionally
// (dwReserved is ignored. Note retail does not null-check pSource before
// calling GetInterface on it.)
// The `*ppDataObject = NULL` store is retail-exact; past it there is no nested
// sub-object to recover the item. Stated deviation: E_FAIL is returned where
// retail returns S_OK, because no data object was produced -- the generated
// stub returned 0 == S_OK with *ppDataObject unwritten.
// Symbol: ?GetClipboardData@XOleObject@COleServerItem@@UEAAJKPEAPEAUIDataObject@@@Z
extern "C" long MS_ABI impl__GetClipboardData_XOleObject_COleServerItem__UEAAJKPEAPEAUIDataObject___Z(
    void* pThis, unsigned long dwReserved, void** ppDataObject)
{
    (void)pThis; (void)dwReserved;
    if (ppDataObject) *ppDataObject = nullptr;
    return E_FAIL;
}

// COleServerItem::XDataObject::GetData -- retail (0x26a3f0): `rcx -= 0x10`
// then tail-jump through vtable slot 3, i.e. a forward to the embedded data
// source's IDataObject (see EnumFormatEtc above). The forward cannot happen
// here -- OpenMFC's COleServerItem embeds no data source, so there is no
// `this` to walk back from.
// Stated deviation: DV_E_FORMATETC (0x80040064) is returned. That is what the
// forward target produces for a format it does not hold: COleDataSource::
// XDataObject::GetData (0x252ae0) looks the FORMATETC up with
// COleDataSource::Lookup (0x2525a0, DATADIR_GET) and returns 0x80040064 when
// the lookup comes back NULL. The generated stub returned 0 == S_OK while
// leaving the caller's STGMEDIUM untouched.
// Symbol: ?GetData@XDataObject@COleServerItem@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    void* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium)
{
    (void)pThis; (void)lpFormatEtc; (void)lpStgMedium;
    return DV_E_FORMATETC;
}

// COleServerItem::XDataObject::GetDataHere -- retail (0x26a410): `rcx -= 0x10`
// then tail-jump through vtable slot 4 -- the same forward to the embedded data
// source as GetData above, and unreachable here for the same reason.
// Stated deviation: DV_E_FORMATETC, as for GetData; the generated stub returned
// 0 == S_OK with the caller's STGMEDIUM untouched.
// Symbol: ?GetDataHere@XDataObject@COleServerItem@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetDataHere_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    void* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium)
{
    (void)pThis; (void)lpFormatEtc; (void)lpStgMedium;
    return DV_E_FORMATETC;
}

// Retail mfc140u RVA 0x26b3f0.
// Symbol: ?GetExtent@XOleObject@COleServerItem@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetExtent_XOleObject_COleServerItem__UEAAJKPEAUtagSIZE___Z(
    void* pThis, unsigned long dwDrawAspect, void* lpsizel)
{
    COleServerItem* item = ItemFromXOleObject(pThis);
    openmfc::detail::CmdTargetModuleScope module(item->m_pModuleState);
    CSize size(0, 0);
    HRESULT hr = E_INVALIDARG;
    try {
        if (openmfc::ole_dialog_abi::Call<27, BOOL>(item, static_cast<DVASPECT>(dwDrawAspect), &size)) {
            if (size.cy < 0) size.cy = -size.cy;
            *static_cast<SIZE*>(lpsizel) = size;
            hr = S_OK;
        }
    } catch (CException* error) {
        hr = impl__Process_COleException__SAJPEBVCException___Z(error);
        error->Delete();
    }
    return hr;
}

// COleServerItem::XOleObject::GetMiscStatus(DWORD, DWORD*) -- retail
// (0x26a2f0), transcribed:
//     *pdwStatus = 0;                          // 0x26a30b, before any deref
//     COleServerItem* pThis = this - 0xd0;
//     CLSID clsid;
//     ((IOleObject*)pThis->GetInterface(&IID_IOleObject))       // 0x26bc00
//         ->GetUserClassID(&clsid);            // IOleObject slot 15 (0x78)
//     return OleRegGetMiscStatus(clsid, dwAspect, pdwStatus);
//                                              // ole32 @0x2c5b88 (verified)
// The `*pdwStatus = 0` store is retail-exact. Past it, no nested sub-object and
// a CCmdTarget::GetInterface that returns NULL for every IID (see EnumVerbs
// above), so the CLSID is out of reach. Stated deviation: E_FAIL where retail returns
// OleRegGetMiscStatus' HRESULT; the generated stub returned 0 == S_OK with
// *pdwStatus unwritten.
// Symbol: ?GetMiscStatus@XOleObject@COleServerItem@@UEAAJKPEAK@Z
extern "C" long MS_ABI impl__GetMiscStatus_XOleObject_COleServerItem__UEAAJKPEAK_Z(
    void* pThis, unsigned long dwAspect, unsigned long* pdwStatus)
{
    (void)pThis; (void)dwAspect;
    if (pdwStatus) *pdwStatus = 0;
    return E_FAIL;
}

// COleServerItem::XOleObject::GetMoniker(DWORD, DWORD, IMoniker**) -- retail
// (0x269d00), transcribed:
//     COleServerItem* pThis = this - 0xd0;
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);
//     if (pThis->m_pDocument@0x40 == NULL) AfxThrowInvalidArgException();
//                                              // 0x225b80 at 0x269eac, + int3
//     *ppmk = NULL;                            // only after that check
//     switch (dwWhichMoniker) {
//     case OLEWHICHMK_CONTAINER:                       // 1
//         *ppmk = pDoc->GetMoniker(dwAssign);          // doc vtable slot 78
//         break;                                       //   (0x270)
//     case OLEWHICHMK_OBJREL:                          // 2
//         if (pThis->m_strItemName@0x58 is empty) break;
//         pDoc->GetMoniker(dwAssign)->Release();       // force assignment
//         if (dwAssign is 1, 2 or 4)
//             CreateItemMoniker(L"\\", m_strItemName, ppmk);
//             // the delimiter operand at 0x269e2b is the wide string at RVA
//             // 0x33d594, whose bytes are 5C 00 00 00 -- L"\\", not L"!".
//             // An earlier revision of this comment had it as L"!".
//         break;
//     case OLEWHICHMK_OBJFULL:                         // 3
//         // two recursive calls on this same sub-object, through its own
//         // IOleObject slot 8 (0x40), with OLEWHICHMK_CONTAINER then
//         // OLEWHICHMK_OBJREL:
//         this->GetMoniker(dwAssign, OLEWHICHMK_CONTAINER, &mkContainer);
//         this->GetMoniker(dwAssign, OLEWHICHMK_OBJREL,    &mkRel);
//         if (mkContainer) {
//             if (mkRel) CreateGenericComposite(mkContainer, mkRel, ppmk);
//             else     { *ppmk = mkContainer; mkContainer = NULL; }
//         }
//         release mkContainer and mkRel;
//         break;
//     }
//     return *ppmk ? S_OK : E_FAIL;    // `neg/sbb/not; and $0x80004005` @0x269e77
// (Imports verified: ole32!CreateItemMoniker @0x2c5950, ole32!
// CreateGenericComposite @0x2c5948.)
// There is no nested sub-object, and OpenMFC's COleServerItem models no item
// name (retail m_strItemName at +0x58), so no moniker can be produced. E_FAIL
// with *ppmk NULL is precisely retail's answer in that state, so the return
// value here is exact; the one stated deviation is that the NULL store is
// unconditional, where retail reaches it only after the m_pDocument check that
// otherwise throws. The generated stub returned 0 == S_OK with *ppmk unwritten.
// Symbol: ?GetMoniker@XOleObject@COleServerItem@@UEAAJKKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__GetMoniker_XOleObject_COleServerItem__UEAAJKKPEAPEAUIMoniker___Z(
    void* pThis, unsigned long dwAssign, unsigned long dwWhichMoniker,
    void** ppmk)
{
    (void)pThis; (void)dwAssign; (void)dwWhichMoniker;
    if (ppmk) *ppmk = nullptr;
    return E_FAIL;
}

// Retail mfc140u RVA 0x26b320.
// Symbol: ?GetUserClassID@XOleObject@COleServerItem@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetUserClassID_XOleObject_COleServerItem__UEAAJPEAU_GUID___Z(
    void* pThis, void* lpClassID)
{
    if (!lpClassID) return E_POINTER;
    auto* doc = static_cast<COleServerDoc*>(ItemFromXOleObject(pThis)->m_pDocument);
    if (!doc) AfxThrowInvalidArgException();
    return openmfc::ole_dialog_abi::Call<3, HRESULT>(&doc->m_xPersistFile, static_cast<CLSID*>(lpClassID));
}

// COleServerItem::XOleObject::GetUserType(DWORD, LPOLESTR*) -- retail
// (0x26a120), transcribed in full:
//     *ppszUserType = NULL;                    // 0x26a13b, before any deref
//     COleServerItem* pThis = this - 0xd0;
//     CLSID clsid;
//     ((IOleObject*)pThis->GetInterface(&IID_IOleObject))      // 0x26bc00
//         ->GetUserClassID(&clsid);            // IOleObject slot 15 (0x78)
//     return OleRegGetUserType(clsid, dwFormOfType, ppszUserType);
//                                              // ole32 @0x2c5ba0 (verified)
// (The GUID operand at RVA 0x2d7ae8 reads {00000112-0000-0000-C000-
// 000000000046} == IID_IOleObject. Note retail ignores the HRESULT from
// GetUserClassID and passes the CLSID on regardless.)
// The `*ppszUserType = NULL` store is retail-exact; past it the CLSID is out of
// reach for the same reason as EnumVerbs and GetMiscStatus above. Stated
// deviation: E_FAIL where retail returns OleRegGetUserType's HRESULT; the
// generated stub returned 0 == S_OK with *ppszUserType unwritten, i.e. handed
// callers a pointer they would have tried to CoTaskMemFree.
// Symbol: ?GetUserType@XOleObject@COleServerItem@@UEAAJKPEAPEA_W@Z
extern "C" long MS_ABI impl__GetUserType_XOleObject_COleServerItem__UEAAJKPEAPEA_W_Z(
    void* pThis, unsigned long dwFormOfType, wchar_t** ppszUserType)
{
    (void)pThis; (void)dwFormOfType;
    if (ppszUserType) *ppszUserType = nullptr;
    return E_FAIL;
}

// COleServerItem::XOleObject::InitFromData(IDataObject*, BOOL, DWORD) -- the
// mangled name is absent from mfc140_rva_symbols.json, but the body is in the
// XOleObject vtable, whose base is RVA 0x32edd8 (base verified by walking it:
// slot 4 is ?GetClientSite@XOleObject@COleServerItem@@..., slot 8 GetMoniker,
// slot 11 DoVerb, slot 19 Advise, slot 23 SetColorScheme -- IOleObject's own
// order). IOleObject slot 9 holds 0xf540, which disassembles to
// `mov $0x80004001,%eax; ret` -- E_NOTIMPL, with `this` and all three arguments
// untouched. Slots 3 (SetClientSite), 5 (SetHostNames) and 7 (SetMoniker) carry
// the same folded body; the exported name sitting on it,
// ?UpdateUI@CDHtmlDialog@@UEAAJXZ, is only the ICF representative. Note this is
// the *interface* entry point declining outright -- it is not the same thing as
// COleServerItem::OnInitFromData above, which throws COleException(E_NOTIMPL)
// and which a server is expected to override. Transcribes exactly without the
// nested sub-object. The generated stub returned 0 == S_OK.
// Symbol: ?InitFromData@XOleObject@COleServerItem@@UEAAJPEAUIDataObject@@HK@Z
extern "C" long MS_ABI impl__InitFromData_XOleObject_COleServerItem__UEAAJPEAUIDataObject__HK_Z(
    void* pThis, void* pDataObject, int fCreation, unsigned long dwReserved)
{
    (void)pThis; (void)pDataObject; (void)fCreation; (void)dwReserved;
    return E_NOTIMPL;
}

// COleServerItem::XOleObject::IsUpToDate() -- retail RVA 0x26a080
// (mfc140.dll) == 0x26b2c0 (mfc140u), same bytes. Transcribed in full:
//     COleServerItem* pThis = this - 0xd0;    // `lea -0xd0(%rcx),%rbx`
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);  // 0x133df0 ==
//                         // ??0AFX_MAINTAIN_STATE2@@ (mfc140.dll)
//     SCODE sc;
//     try {                                   // (FH4 try state 1)
//         BOOL b = pThis->OnQueryUpdateItems();   // vtable slot 31 (0xf8)
//         sc = b ? 1 : 0;  // `xor eax,eax; test ecx,ecx; setne al` -- the
//                          // HRESULT is literally S_FALSE (1) or S_OK (0)
//     } catch (CException* e) {  // typed .PEAVCException@@; funclet 0x2bff74
//         sc = COleException::Process(e);     // 0x25e2e0, stored to 0x50(frame)
//         e->Delete();                        // 0x2257d0
//     }
//     return sc;       // the catch path resumes at 0x26a0ba, which reads sc
//                      // back from 0x50(%rsp)
// i.e. S_FALSE when some contained client item is out of date, S_OK otherwise.
// (An earlier revision of this comment called the transcription "in full"
// and left the catch clause out. The funclet was found through the
// function's FH4 EH metadata; its catch object is at frame +0x20. The same
// funclet also serves XOleObject::Update below.)
// Implemented through the METHOD_PROLOGUE constant (ItemFromXOleObject, see
// the anonymous namespace at the top of this file). Deviations, stated:
//   * AFX_MANAGE_STATE is not reproduced: retail reads the item's
//     m_pModuleState at +0x38, a CCmdTarget member, and OpenMFC's
//     COleServerItem is not a CCmdTarget (CDocItem derives from CObject
//     here), so there is no module state to switch to.
//   * OnQueryUpdateItems is called through its thunk, not through vtable
//     slot 31 -- OpenMFC does not declare it virtual, so a derived override is
//     not picked up.
//   * The catch clause is not reproduced: an exception escaping
//     OnQueryUpdateItems propagates out of this COM method instead of being
//     turned into an HRESULT by COleException::Process.
// Reachability: this entry point is only ever entered through an IOleObject
// vtable installed at item+0xd0. OpenMFC installs none today (GetOleObject
// returns NULL), so the body cannot currently be reached. It is written
// against that layout so that it works, with the deviations above, once
// that sub-object exists (headerRequests).
// Symbol: ?IsUpToDate@XOleObject@COleServerItem@@UEAAJXZ
extern "C" long MS_ABI impl__IsUpToDate_XOleObject_COleServerItem__UEAAJXZ(void* pThis) {
    COleServerItem* pItem = ItemFromXOleObject(pThis);
    return impl__OnQueryUpdateItems_COleServerItem__UEAAHXZ(pItem) ? S_FALSE : S_OK;
}

//---------------------------------------------------------------------------
// COleServerItem::CItemDataSource -- the COleDataSource the retail
// COleServerItem embeds at +0x70, overriding four of its render/set virtuals so
// that the *item* gets first refusal on every format.
//
// Each of the four bodies below starts with `add $-0x70,%rcx`, walking from the
// data source back to the owning item. That +0x70 is corroborated twice over:
// the XDataObject forwarders above step from the item's m_xDataObject (+0xd8)
// back 0x10 to the data source's own nested IDataObject (+0xc8), and
// COleDataSource keeps that nested object 0x58 into itself
// (`lea -0x58(%rcx),%rsi` at 0x252af0 in COleDataSource::XDataObject::GetData)
// -- 0xc8 - 0x58 == 0x70.
//
// The constructor installs these callbacks at +0x70; each dispatches through
// the owner's retail virtual slot (mfc140u 0x26b7f0-0x26b8ac).
//---------------------------------------------------------------------------

// COleServerItem::CItemDataSource::OnRenderData(LPFORMATETC, LPSTGMEDIUM) --
// retail (0x26a5f0), transcribed in full. It is the only one of the four that
// is not a bare forward:
//     COleServerItem* pItem = (COleServerItem*)((char*)this - 0x70);
//     if (pItem->OnRenderData(lpFormatEtc, lpStgMedium))    // slot 39 (0x138)
//         return TRUE;
//     return COleDataSource::OnRenderData(this, lpFormatEtc, lpStgMedium);
//                                                           // call 0x252660
// Symbol: ?OnRenderData@CItemDataSource@COleServerItem@@MEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__OnRenderData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    void* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium)
{
    if (openmfc::ole_dialog_abi::Call<39, BOOL>(
            ItemFromDataSource(pThis), lpFormatEtc, lpStgMedium))
        return TRUE;
    return impl__OnRenderData_COleDataSource__UEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
        static_cast<COleDataSource*>(pThis), lpFormatEtc, lpStgMedium);
}

// COleServerItem::CItemDataSource::OnRenderFileData(LPFORMATETC, CFile*) --
// retail (0x26a5d0) is four instructions: `rcx -= 0x70` then a tail jump
// through the item's vtable slot 38 (0x130), i.e.
//     return ((COleServerItem*)((char*)this - 0x70))
//                ->OnRenderFileData(lpFormatEtc, pFile);
// with no COleDataSource fallback.
// Symbol: ?OnRenderFileData@CItemDataSource@COleServerItem@@MEAAHPEAUtagFORMATETC@@PEAVCFile@@@Z
extern "C" int MS_ABI impl__OnRenderFileData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAVCFile___Z(
    void* pThis, FORMATETC* lpFormatEtc, void* pFile)
{
    return openmfc::ole_dialog_abi::Call<38, BOOL>(
        ItemFromDataSource(pThis), lpFormatEtc, static_cast<CFile*>(pFile));
}

// COleServerItem::CItemDataSource::OnRenderGlobalData(LPFORMATETC, HGLOBAL*) --
// retail (0x26a5b0) is four instructions: `rcx -= 0x70` then a tail jump
// through the item's vtable slot 37 (0x128), i.e.
//     return ((COleServerItem*)((char*)this - 0x70))
//                ->OnRenderGlobalData(lpFormatEtc, phGlobal);
// with no COleDataSource fallback.
// Symbol: ?OnRenderGlobalData@CItemDataSource@COleServerItem@@MEAAHPEAUtagFORMATETC@@PEAPEAX@Z
extern "C" int MS_ABI impl__OnRenderGlobalData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAPEAX_Z(
    void* pThis, FORMATETC* lpFormatEtc, void** phGlobal)
{
    return openmfc::ole_dialog_abi::Call<37, BOOL>(
        ItemFromDataSource(pThis), lpFormatEtc, reinterpret_cast<HGLOBAL*>(phGlobal));
}

// COleServerItem::CItemDataSource::OnSetData(LPFORMATETC, LPSTGMEDIUM, BOOL) --
// retail (0x26a650) is the same forward as the two above, framed rather than
// tail-jumped because of the fourth argument: `rcx -= 0x70` then a call through
// the item's vtable slot 40 (0x140), i.e.
//     return ((COleServerItem*)((char*)this - 0x70))
//                ->OnSetData(lpFormatEtc, lpStgMedium, bRelease);
// with no COleDataSource fallback.
// Symbol: ?OnSetData@CItemDataSource@COleServerItem@@MEAAHPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" int MS_ABI impl__OnSetData_CItemDataSource_COleServerItem__MEAAHPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(
    void* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium, int bRelease)
{
    return openmfc::ole_dialog_abi::Call<40, BOOL>(
        ItemFromDataSource(pThis), lpFormatEtc, lpStgMedium, bRelease);
}

// COleServerItem::XDataObject::QueryGetData -- retail (0x26a430): `rcx -= 0x10`
// then tail-jump through vtable slot 5 -- the same forward to the embedded data
// source as GetData above, and unreachable here for the same reason.
// Stated deviation: the forward target, COleDataSource::XDataObject::
// QueryGetData (0x252d00), is `if (lpFormatEtc == NULL) return E_INVALIDARG;
// return Lookup(lpFormatEtc, DATADIR_GET) ? S_OK : DV_E_FORMATETC;` -- both of
// those results are transcribed from it, with the lookup treated as failing
// because there is no source to look in. The forwarder itself performs no
// check; the generated stub returned 0 == S_OK, i.e. told callers every format
// was available.
// Symbol: ?QueryGetData@XDataObject@COleServerItem@@UEAAJPEAUtagFORMATETC@@@Z
extern "C" long MS_ABI impl__QueryGetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC___Z(
    void* pThis, FORMATETC* lpFormatEtc)
{
    (void)pThis;
    if (!lpFormatEtc) return E_INVALIDARG;
    return DV_E_FORMATETC;
}

// COleServerItem::XOleObject::SetClientSite(IOleClientSite*) -- the mangled
// name is absent from mfc140_rva_symbols.json; the body is IOleObject slot 3 of
// the XOleObject vtable at RVA 0x32edd8 (see the base-verification note on
// InitFromData above), which holds 0xf540 == `mov $0x80004001,%eax; ret` --
// E_NOTIMPL, with `this` and pClientSite untouched. A server *item* has no
// client site of its own (its XOleObject::GetClientSite, 0x269cf0, declines the
// same way), so the base implementation refuses to be given one. Transcribes
// exactly without the nested sub-object. The generated stub returned 0 == S_OK,
// which told containers the site had been accepted.
// Symbol: ?SetClientSite@XOleObject@COleServerItem@@UEAAJPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__SetClientSite_XOleObject_COleServerItem__UEAAJPEAUIOleClientSite___Z(
    void* pThis, void* pClientSite)
{
    (void)pThis; (void)pClientSite;
    return E_NOTIMPL;
}

// COleServerItem::XOleObject::SetColorScheme(LOGPALETTE*) -- retail (0x26a370),
// transcribed in full:
//     COleServerItem* pThis = this - 0xd0;
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);            // 0x133df0
//     HRESULT hr = E_NOTIMPL;                                  // 0x80004001
//     if (pThis->OnSetColorScheme(lpLogpal)) hr = S_OK;        // slot 29 (0xe8)
//         // `xor ecx,ecx; test eax,eax; cmovne ebx,ecx` -- ebx was seeded with
//         // E_NOTIMPL and is replaced by 0 when the BOOL is non-zero.
//     return hr;
// mfc140u twin: RVA 0x26b5b0 (AFX_MANAGE_STATE helper 0x133170).  Recovered
// with ItemFromXOleObject like Update / IsUpToDate; deviations: the module
// state switch is not reproduced, and OnSetColorScheme is reached through its
// export thunk rather than slot 29, so a derived override is not consulted.
// Symbol: ?SetColorScheme@XOleObject@COleServerItem@@UEAAJPEAUtagLOGPALETTE@@@Z
extern "C" long MS_ABI impl__SetColorScheme_XOleObject_COleServerItem__UEAAJPEAUtagLOGPALETTE___Z(
    void* pThis, void* lpLogpal)
{
    COleServerItem* pItem = ItemFromXOleObject(pThis);
    return impl__OnSetColorScheme_COleServerItem__UEAAHPEBUtagLOGPALETTE___Z(
               pItem, static_cast<const LOGPALETTE*>(lpLogpal)) ? S_OK : E_NOTIMPL;
}

// COleServerItem::XDataObject::SetData -- retail (0x26a450): `rcx -= 0x10` then
// a framed call through vtable slot 7 -- the same forward to the embedded data
// source as GetData above (framed rather than tail-jumped only because of the
// fifth argument), and unreachable here for the same reason.
// Stated deviation: DV_E_FORMATETC. The forward target, COleDataSource::
// XDataObject::SetData (0x252d40), looks the FORMATETC up with
// COleDataSource::Lookup (0x2525a0, DATADIR_SET) and returns 0x80040064 when
// the lookup comes back NULL, only calling the source's OnSetData virtual
// (slot 25, 0xc8) otherwise. The generated stub returned 0 == S_OK, which told
// callers the medium had been taken -- and with bRelease set that leaks it.
// Symbol: ?SetData@XDataObject@COleServerItem@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" long MS_ABI impl__SetData_XDataObject_COleServerItem__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(
    void* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpStgMedium, int bRelease)
{
    (void)pThis; (void)lpFormatEtc; (void)lpStgMedium; (void)bRelease;
    return DV_E_FORMATETC;
}

// COleServerItem::XOleObject::SetExtent(DWORD, SIZEL*) -- retail (0x26a1a0) is
// two instructions and touches nothing:
//     mov eax, 0x80004005 ; ret        // E_FAIL
// Neither `this`, dwDrawAspect nor lpsizel is read, so this transcribes exactly
// even without the nested sub-object -- note that unlike its four E_NOTIMPL
// siblings this one is its own body, not a fold onto 0xf540. The generated stub
// returned 0 == S_OK, which told containers the item had resized.
// Symbol: ?SetExtent@XOleObject@COleServerItem@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__SetExtent_XOleObject_COleServerItem__UEAAJKPEAUtagSIZE___Z(
    void* pThis, unsigned long dwDrawAspect, void* lpsizel)
{
    (void)pThis; (void)dwDrawAspect; (void)lpsizel;
    return E_FAIL;
}

// COleServerItem::XOleObject::SetHostNames(LPCOLESTR, LPCOLESTR) -- the mangled
// name is absent from mfc140_rva_symbols.json; the body is IOleObject slot 5 of
// the XOleObject vtable at RVA 0x32edd8 (see InitFromData above), which holds
// 0xf540 == `mov $0x80004001,%eax; ret` -- E_NOTIMPL, with `this` and both
// strings untouched. Host names are a *document*-level concern in MFC
// (COleServerDoc has its own XOleObject::SetHostNames, a separate body at
// RVA 0x267460), so the item's IOleObject declines. Transcribes exactly without
// the nested sub-object. The generated stub returned 0 == S_OK.
// Symbol: ?SetHostNames@XOleObject@COleServerItem@@UEAAJPEB_W0@Z
extern "C" long MS_ABI impl__SetHostNames_XOleObject_COleServerItem__UEAAJPEB_W0_Z(
    void* pThis, const wchar_t* szContainerApp, const wchar_t* szContainerObj)
{
    (void)pThis; (void)szContainerApp; (void)szContainerObj;
    return E_NOTIMPL;
}

// COleServerItem::XOleObject::SetMoniker(DWORD, IMoniker*) -- the mangled name
// is absent from mfc140_rva_symbols.json; the body is IOleObject slot 7 of the
// XOleObject vtable at RVA 0x32edd8 (see InitFromData above), which holds
// 0xf540 == `mov $0x80004001,%eax; ret` -- E_NOTIMPL, with `this`,
// dwWhichMoniker and pmk untouched. The item hands monikers *out* (slot 8,
// GetMoniker, is a real body at 0x269d00) but will not be assigned one.
// Transcribes exactly without the nested sub-object. The generated stub
// returned 0 == S_OK.
// Symbol: ?SetMoniker@XOleObject@COleServerItem@@UEAAJKPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__SetMoniker_XOleObject_COleServerItem__UEAAJKPEAUIMoniker___Z(
    void* pThis, unsigned long dwWhichMoniker, void* pmk)
{
    (void)pThis; (void)dwWhichMoniker; (void)pmk;
    return E_NOTIMPL;
}

// Retail mfc140u RVA 0x26b4e0.
// Symbol: ?Unadvise@XOleObject@COleServerItem@@UEAAJK@Z
extern "C" long MS_ABI impl__Unadvise_XOleObject_COleServerItem__UEAAJK_Z(
    void* pThis, unsigned long dwConnection)
{
    IOleAdviseHolder* holder = AdviseView(ItemFromXOleObject(pThis))->m_lpOleAdviseHolder;
    return holder ? holder->Unadvise(dwConnection) : E_FAIL;
}

// COleServerItem::XOleObject::Update() -- retail RVA 0x26a030 (mfc140.dll)
// == 0x26b270 (mfc140u, by export ordinal 14105), same bytes. Transcribed in
// full:
//     COleServerItem* pThis = this - 0xd0;    // `lea -0xd0(%rcx),%rbx`
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);  // 0x133df0 ==
//                         // ??0AFX_MAINTAIN_STATE2@@ (mfc140.dll)
//     pThis->OnUpdateItems();                 // vtable slot 32 (0x100)
//     return S_OK;                            // `xor eax,eax` (normal path)
// That is not quite in full: as in IsUpToDate above, the call runs inside
// MFC's CATCH_ALL (FH4 try state 1, one handler typed .PEAVCException@@, the
// same funclet 0x2bff74, mfc140.dll), which stores COleException::Process(e)
// to 0x50(frame) and deletes e; the catch path resumes at 0x26a063 and returns
// that value. S_OK is unconditional only on the normal path.
// Implemented through the METHOD_PROLOGUE constant (ItemFromXOleObject), with
// the same three stated deviations as IsUpToDate above (no AFX_MANAGE_STATE --
// OpenMFC's item has no m_pModuleState; OnUpdateItems reached through its
// thunk, not virtually; the catch clause not reproduced) and the same
// reachability note: nothing installs an IOleObject vtable at item+0xd0 yet,
// so this cannot currently be entered.
// Symbol: ?Update@XOleObject@COleServerItem@@UEAAJXZ
extern "C" long MS_ABI impl__Update_XOleObject_COleServerItem__UEAAJXZ(void* pThis) {
    COleServerItem* pItem = ItemFromXOleObject(pThis);
    impl__OnUpdateItems_COleServerItem__UEAAXXZ(pItem);
    return S_OK;
}
