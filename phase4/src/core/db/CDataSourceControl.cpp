// CDataSourceControl — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp
//
// CDataSourceControl is the OLE-control-container data-source binding helper.
// Retail declares it only in the private occimpl.h (not shipped; afxocc.h has
// just a forward declaration), so the layout below is derived from the retail
// disassembly.  Bodies are transcribed from mfc140u.dll; the disassembler also
// reads the ANSI twin mfc140.dll, whose bodies are byte-identical but sit at
// different RVAs, so every RVA below names its image.
//
// Object layout (retail constructor, RVA 0x23d290 (mfc140u); ANSI twin
// 0x23b890 (mfc140)) -- every member the constructor initialises:
//   +0x00  vfptr                     (mfc140u vftable 0x18032b4d0)
//   +0x08  COleControlSite* m_pClientSite       (the ctor argument)
//   +0x10  ICursorMove*     m_pCursorMove
//   +0x18  ICursorUpdateARow* m_pCursorUpdateARow
//   +0x20  INT_PTR          m_nColumns          (compared as a qword)
//   +0x28  METAROWTYPE*     m_pMetaRowData      (stride 0x40; +0x38 in each
//                                                element is a CPtrList* of
//                                                bound client sites)
//   +0x30  CPtrList         m_CursorBoundProps  (0x38 bytes; the ctor inlines
//                                                CPtrList(10): vfptr = mfc140u
//                                                0x18032a758, block size 10 at
//                                                +0x60, everything else 0)
//   +0x68  void*            m_pVarData
//   +0x70  INT_PTR          m_nBindings
//   +0x78  DBCOLUMNBINDING* m_pColumnBindings   (stride 0x38)
//   +0x80  VARIANT*         m_pValues           (stride 0x18)
//   +0x88  BOOL             m_bUpdateInProgress (4-byte store)
//   +0x90  IUnknown*        m_pDataSource       (OLE DB DataSource)
//   +0x98  IRowPosition*    m_pRowPosition
//   +0xa0  CRowset*         m_pRowset           (ATL consumer; deleted with
//                                                size 0x28 by the dtor)
//   +0xa8  CDynamicAccessor* m_pDynamicAccessor (deleted with size 0x48)
//   +0xb0  DWORD            m_dwRowsetNotify    (4-byte store)
//   sizeof == 0xb8 (the scalar deleting dtor frees 0xb8 bytes)
// The member names are MFC's (occimpl.h); the offsets are the retail ones.
//
// Vtable (mfc140u vftable 0x18032b4d0, read slot by slot):
//   0 scalar deleting dtor (0x239490)   1 GetCursor (0x23d920)
//   2 BindProp(CDataBoundProperty*,BOOL) (0x23e250)
//   3 BindProp(COleControlSite*,BOOL)    (0x23e010)
//   4 BindColumns (0x23e2c0)  5 UpdateControls (0x23ee50)
//   6 UpdateCursor (0x23f070)
// (Slots 5/6 are not in the mfc140u symbol map; in the ANSI twin the same
// slots are 0x23d450 ?UpdateControls@ and 0x23d670 ?UpdateCursor@.)
//
#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstring>
#include <cwchar>
#include "detail/DataSourceAccessorSupport.h"
#include "detail/CPtrListSupport.h"

namespace {

// Retail CPtrList node / object; OpenMFC_CPtrList (detail/CPtrListSupport.h)
// keeps this exact layout, and the CPtrList thunks below operate on it.
struct S_PtrNode {
    S_PtrNode* pNext;
    S_PtrNode* pPrev;
    void*      data;
};
static_assert(offsetof(S_PtrNode, pNext) == 0x00, "CPtrList node pNext");
static_assert(offsetof(S_PtrNode, data) == 0x10, "CPtrList node data");

struct S_PtrList {
    void*      vfptr;
    S_PtrNode* m_pNodeHead;
    S_PtrNode* m_pNodeTail;
    INT_PTR    m_nCount;
    void*      m_pNodeFree;
    void*      m_pBlocks;
    INT_PTR    m_nBlockSize;
};
static_assert(sizeof(S_PtrList) == 0x38, "CPtrList is 0x38 bytes");
static_assert(offsetof(S_PtrList, m_pNodeHead) == 0x08, "CPtrList head");

// ATL OLE DB consumer pieces reached through m_pRowset.  Only the members the
// inlined CRowset::GetData (see RowsetGetData below) touches are named.
struct S_AccessorInfo {        // ATL _ATL_ACCESSOR_INFO, stride 0x10
    ULONG_PTR hAccessor;       // +0x00 HACCESSOR
    bool      bAutoAccessor;   // +0x08
};
static_assert(sizeof(S_AccessorInfo) == 0x10, "accessor info stride 0x10");
static_assert(offsetof(S_AccessorInfo, bAutoAccessor) == 0x08, "bAutoAccessor at +8");

struct S_AccessorBase {        // ATL CAccessorBase
    S_AccessorInfo* m_pAccessorInfo;  // +0x00
    ULONG           m_nAccessors;     // +0x08
    BYTE*           m_pBuffer;        // +0x10
};
static_assert(offsetof(S_AccessorBase, m_nAccessors) == 0x08, "m_nAccessors at +8");
static_assert(offsetof(S_AccessorBase, m_pBuffer) == 0x10, "m_pBuffer at +0x10");

struct S_Rowset {              // ATL CRowset<CAccessorBase>
    IUnknown*       m_spRowset;        // +0x00 IRowset*
    IUnknown*       m_spRowsetChange;  // +0x08
    S_AccessorBase* m_pAccessor;       // +0x10
    ULONG_PTR       m_hRow;            // +0x18 HROW
    void*           m_reserved20;      // +0x20 (not touched here)
};
static_assert(sizeof(S_Rowset) == 0x28, "retail deletes m_pRowset with size 0x28");
static_assert(offsetof(S_Rowset, m_pAccessor) == 0x10, "m_pAccessor at +0x10");
static_assert(offsetof(S_Rowset, m_hRow) == 0x18, "m_hRow at +0x18");

struct S_DataSourceControl {
    void* const*     vfptr;               // +0x00
    COleControlSite* m_pClientSite;       // +0x08
    IUnknown*        m_pCursorMove;       // +0x10 ICursorMove*
    IUnknown*        m_pCursorUpdateARow; // +0x18
    INT_PTR          m_nColumns;          // +0x20
    BYTE*            m_pMetaRowData;      // +0x28 METAROWTYPE[]
    S_PtrList        m_CursorBoundProps;  // +0x30
    void*            m_pVarData;          // +0x68
    INT_PTR          m_nBindings;         // +0x70
    void*            m_pColumnBindings;   // +0x78
    VARIANT*         m_pValues;           // +0x80
    DWORD            m_bUpdateInProgress; // +0x88
    IUnknown*        m_pDataSource;       // +0x90
    IUnknown*        m_pRowPosition;      // +0x98
    S_Rowset*        m_pRowset;           // +0xa0
    void*            m_pDynamicAccessor;  // +0xa8
    DWORD            m_dwRowsetNotify;    // +0xb0
};
static_assert(offsetof(S_DataSourceControl, m_pClientSite) == 0x08, "m_pClientSite");
static_assert(offsetof(S_DataSourceControl, m_pCursorMove) == 0x10, "m_pCursorMove");
static_assert(offsetof(S_DataSourceControl, m_pCursorUpdateARow) == 0x18, "m_pCursorUpdateARow");
static_assert(offsetof(S_DataSourceControl, m_nColumns) == 0x20, "m_nColumns");
static_assert(offsetof(S_DataSourceControl, m_pMetaRowData) == 0x28, "m_pMetaRowData");
static_assert(offsetof(S_DataSourceControl, m_CursorBoundProps) == 0x30, "m_CursorBoundProps");
static_assert(offsetof(S_DataSourceControl, m_pVarData) == 0x68, "m_pVarData");
static_assert(offsetof(S_DataSourceControl, m_nBindings) == 0x70, "m_nBindings");
static_assert(offsetof(S_DataSourceControl, m_pColumnBindings) == 0x78, "m_pColumnBindings");
static_assert(offsetof(S_DataSourceControl, m_pValues) == 0x80, "m_pValues");
static_assert(offsetof(S_DataSourceControl, m_bUpdateInProgress) == 0x88, "m_bUpdateInProgress");
static_assert(offsetof(S_DataSourceControl, m_pDataSource) == 0x90, "m_pDataSource");
static_assert(offsetof(S_DataSourceControl, m_pRowPosition) == 0x98, "m_pRowPosition");
static_assert(offsetof(S_DataSourceControl, m_pRowset) == 0xa0, "m_pRowset");
static_assert(offsetof(S_DataSourceControl, m_pDynamicAccessor) == 0xa8, "m_pDynamicAccessor");
static_assert(offsetof(S_DataSourceControl, m_dwRowsetNotify) == 0xb0, "m_dwRowsetNotify");
static_assert(sizeof(S_DataSourceControl) == 0xb8, "retail sizeof(CDataSourceControl) == 0xb8");

inline S_DataSourceControl* DSC(void* p) { return static_cast<S_DataSourceControl*>(p); }

// OCDB DBCOLUMNID (atlmfc/include/ocdb.h, tagDBCOLUMNID): guid, dwKind, then a
// union of LONG lNumber / LPDBSTR lpdbsz (LPWSTR on Win32/64).
struct S_DBColumnID {
    GUID  guid;       // +0x00
    DWORD dwKind;     // +0x10 DBCOLKIND
    union {
        LONG     lNumber;
        wchar_t* lpdbsz;
    };                // +0x18
};
static_assert(offsetof(S_DBColumnID, dwKind) == 0x10, "DBCOLUMNID dwKind at +0x10");
static_assert(sizeof(S_DBColumnID) == 0x20, "DBCOLUMNID is 0x20 bytes");

struct ColumnBinding {
    S_DBColumnID id;
    ULONG data,maxLength,varLength,info,binding,type;
};
static_assert(sizeof(ColumnBinding)==0x38 && offsetof(ColumnBinding,type)==0x34,"OCDB binding");

// One m_pMetaRowData entry (MFC's METAROWTYPE), stride 0x40 (BindColumns and
// BindProp index it with `shl $0x6`).  Only what this file touches is named:
// BindColumns hands &entry (+0x00) to CopyColumnID as the source column id,
// and +0x38 is the CPtrList* of client sites bound to the column.  +0x28 is
// the column name the bind path of BindProp(COleControlSite*)
// compares against; the rest is not decoded.
struct S_MetaRow {
    S_DBColumnID idColumn;           // +0x00
    BYTE         m_undecoded20[0x18];// +0x20..+0x37
    S_PtrList*   m_pClientList;      // +0x38
};
static_assert(offsetof(S_MetaRow, m_pClientList) == 0x38, "METAROWTYPE client list at +0x38");
static_assert(sizeof(S_MetaRow) == 0x40, "METAROWTYPE stride 0x40");

// OCDB DBFETCHROWS (ocdb.h tagDBFETCHROWS).  The retail call site fills it at
// rsp+0x30..0x50 with exactly these offsets.
struct S_DBFetchRows {
    ULONG_PTR cRowsRequested;  // +0x00
    DWORD     dwFlags;         // +0x08
    void*     pData;           // +0x10
    void*     pVarData;        // +0x18
    ULONG_PTR cbVarData;       // +0x20
    ULONG_PTR cRowsReturned;   // +0x28
};
static_assert(offsetof(S_DBFetchRows, pData) == 0x10, "DBFETCHROWS pData at +0x10");
static_assert(offsetof(S_DBFetchRows, cbVarData) == 0x20, "DBFETCHROWS cbVarData at +0x20");

// IIDs, read from the 16 bytes each retail call site loads (mfc140u image).
// {9f6aa700-d188-11cd-ad48-00aa003c9cb6} = IID_ICursor (mfc140u 0x1802d9878).
const GUID kIID_ICursor =
    {0x9f6aa700, 0xd188, 0x11cd, {0xad, 0x48, 0x00, 0xaa, 0x00, 0x3c, 0x9c, 0xb6}};
// {1ab42240-8c70-11ce-9421-00aa0062be57} (mfc140u 0x18033e3d8): the VB
// data-source-control interface (IVBDSC in MFC's private sources -- the name is
// not in any header on this host; only the GUID and the slot used are verified).
const GUID kIID_IVBDSC =
    {0x1ab42240, 0x8c70, 0x11ce, {0x94, 0x21, 0x00, 0xaa, 0x00, 0x62, 0xbe, 0x57}};

// ocdb.h: `EXTERNAL_DEFN BYTE NEAR DBBMK_CURRENT = 0x1;` -- the retail call site
// passes the address of a byte holding 1 (mfc140u 0x1802d9f68).
BYTE g_dbbmkCurrent = 0x1;

typedef HRESULT (MS_ABI* PFN_QueryInterface)(void*, const GUID*, void**);
typedef ULONG   (MS_ABI* PFN_Release)(void*);
typedef HRESULT (MS_ABI* PFN_CreateCursor)(void*, void**);                    // IVBDSC slot 5
typedef HRESULT (MS_ABI* PFN_CursorMove)(void*, ULONG, void*, long long, S_DBFetchRows*); // ICursorMove slot 8
typedef HRESULT (MS_ABI* PFN_RowsetGetData)(void*, ULONG_PTR, ULONG_PTR, void*); // IRowset slot 4
typedef void    (MS_ABI* PFN_BindPropProp)(void*, void*, int);                // this slot 2
typedef void    (MS_ABI* PFN_BindPropSite)(void*, void*, int);                // this slot 3
typedef long    (MS_ABI* PFN_UpdateCursor)(void*);                            // this slot 6 (and slot 5, UpdateControls)

inline void* const* Vtbl(void* pInterface) { return *static_cast<void* const* const*>(pInterface); }

// ATL CRowset::GetData(), inlined as the non-exported helper at RVA 0x240dac
// (mfc140u) / 0x23f3ac (mfc140) that GetBoundClientRow calls.  Transcription:
// the accessor count is read once up front; for each index it re-reads
// m_pAccessor, skips the entry when the index is out of range, the info array
// is null, or bAutoAccessor is false, and otherwise calls
// m_spRowset->GetData(m_hRow, hAccessor, m_pBuffer) (IRowset vtable slot 4,
// +0x20), returning at once on a failed HRESULT.  The result is the last
// HRESULT seen (S_OK when no accessor was called).
HRESULT RowsetGetData(S_Rowset* pRowset) {
    HRESULT hr = S_OK;
    const ULONG nAccessors = pRowset->m_pAccessor->m_nAccessors;
    for (ULONG i = 0; i < nAccessors; ++i) {
        S_AccessorBase* pAcc = pRowset->m_pAccessor;
        if (i >= pAcc->m_nAccessors) continue;
        S_AccessorInfo* pInfo = pAcc->m_pAccessorInfo;
        if (pInfo == nullptr || !pInfo[i].bAutoAccessor) continue;
        hr = reinterpret_cast<PFN_RowsetGetData>(Vtbl(pRowset->m_spRowset)[4])(
            pRowset->m_spRowset, pRowset->m_hRow, pInfo[i].hAccessor, pAcc->m_pBuffer);
        if (FAILED(hr)) return hr;
    }
    return hr;
}

} // namespace

// --- thunks used here --------------------------------------------------------
extern "C" void* MS_ABI impl___0CPtrList__QEAA__J_Z(void* pThis, INT_PTR nBlockSize);            // core/collections/CPtrList.cpp
extern "C" void* MS_ABI impl__AddTail_CPtrList__QEAAPEAU__POSITION__PEAX_Z(void* pThis, void* newElement); // core/collections/CPtrList.cpp
extern "C" void  MS_ABI impl__RemoveAt_CPtrList__QEAAXPEAU__POSITION___Z(void* pThis, void* position);     // core/collections/CPtrList.cpp
extern "C" void* MS_ABI impl___1CDataSourceControl__UEAA_XZ(void* pThis);                         // core/db/Thunks.cpp
extern "C" void  MS_ABI impl___3_YAXPEAX_Z(void* ptr);                                            // detail/MemcoreSupport.cpp (??3@YAXPEAX@Z)

extern "C" int MS_ABI impl__CopyColumnID_CDataSourceControl__QEAAHPEAUtagDBCOLUMNID__PEBU2__Z(void*,void*,const void*);

// --- this class's own entry points, needed for the vtable below --------------
extern "C" void* MS_ABI impl__GetCursor_CDataSourceControl__UEAAPEAUIUnknown__XZ(void* pThis);
extern "C" void  MS_ABI impl__BindProp_CDataSourceControl__UEAAXPEAVCDataBoundProperty__H_Z(void* pThis, void* pProperty, int bBind);
extern "C" void  MS_ABI impl__BindProp_CDataSourceControl__UEAAXPEAVCOleControlSite__H_Z(void* pThis, void* pClientSite, int bBind);
extern "C" void  MS_ABI impl__BindColumns_CDataSourceControl__UEAAXXZ(void* pThis);
extern "C" long  MS_ABI impl__UpdateControls_CDataSourceControl__UEAAJXZ(void* pThis);
extern "C" long  MS_ABI impl__UpdateCursor_CDataSourceControl__UEAAJXZ(void* pThis);
extern "C" long  MS_ABI impl__GetBoundClientRow_CDataSourceControl__QEAAJXZ(void* pThis);

namespace {

// Slot 0: the scalar deleting destructor (retail 0x239490 (mfc140u); ANSI
// twin 0x237a90): call ~CDataSourceControl, then free the object when bit 0 of
// the flags is set.  Deviation: retail frees through the sized operator delete
// (0xb8 bytes); here the exported ::operator delete thunk is used, which is
// the counterpart of the ::operator new OpenMFC allocates with.
void* MS_ABI DataSourceControl_ScalarDeletingDtor(void* pThis, unsigned int flags) {
    impl___1CDataSourceControl__UEAA_XZ(pThis);
    if (flags & 1u) impl___3_YAXPEAX_Z(pThis);
    return pThis;
}

// OpenMFC's stand-in for the retail vftable (mfc140u 0x18032b4d0), same slot
// order.  It carries no RTTI complete-object-locator in front of it (retail
// does); the class is private to MFC, so no client runs typeid on it.
void* const g_dataSourceControlVtbl[7] = {
    reinterpret_cast<void*>(&DataSourceControl_ScalarDeletingDtor),
    reinterpret_cast<void*>(&impl__GetCursor_CDataSourceControl__UEAAPEAUIUnknown__XZ),
    reinterpret_cast<void*>(&impl__BindProp_CDataSourceControl__UEAAXPEAVCDataBoundProperty__H_Z),
    reinterpret_cast<void*>(&impl__BindProp_CDataSourceControl__UEAAXPEAVCOleControlSite__H_Z),
    reinterpret_cast<void*>(&impl__BindColumns_CDataSourceControl__UEAAXXZ),
    reinterpret_cast<void*>(&impl__UpdateControls_CDataSourceControl__UEAAJXZ),
    reinterpret_cast<void*>(&impl__UpdateCursor_CDataSourceControl__UEAAJXZ),
};

} // namespace

// Symbol: ??0CDataSourceControl@@QEAA@PEAVCOleControlSite@@@Z
// Transcribed from RVA 0x23d290 (mfc140u): store the vfptr, m_pClientSite =
// pClientSite, zero every other member listed in the layout table above,
// construct m_CursorBoundProps as CPtrList(10) (retail inlines that ctor: list
// vfptr, zeroed fields, block size 10 at +0x60), and return this.  The two
// DWORD members (+0x88, +0xb0) are 4-byte stores; retail leaves their padding
// untouched, and so does this.
extern "C" void* MS_ABI impl___0CDataSourceControl__QEAA_PEAVCOleControlSite___Z(
    void* pThis, void* pSite) {
    S_DataSourceControl* p = DSC(pThis);
    p->vfptr = g_dataSourceControlVtbl;
    p->m_pClientSite = static_cast<COleControlSite*>(pSite);
    p->m_pCursorMove = nullptr;
    p->m_pCursorUpdateARow = nullptr;
    p->m_nColumns = 0;
    p->m_pMetaRowData = nullptr;
    impl___0CPtrList__QEAA__J_Z(&p->m_CursorBoundProps, 10);
    p->m_pVarData = nullptr;
    p->m_nBindings = 0;
    p->m_pColumnBindings = nullptr;
    p->m_pValues = nullptr;
    p->m_bUpdateInProgress = 0;
    p->m_pDataSource = nullptr;
    p->m_pRowPosition = nullptr;
    p->m_pRowset = nullptr;
    p->m_pDynamicAccessor = nullptr;
    p->m_dwRowsetNotify = 0;
    return pThis;
}

// Symbol: ?BindColumns@CDataSourceControl@@UEAAXXZ
// Retail mfc140u RVA 0x23e2c0: rebuild the OCDB bindings before refreshing clients.
extern "C" void MS_ABI impl__BindColumns_CDataSourceControl__UEAAXXZ(void* pThis) {
    auto* p=DSC(pThis);
    if(!p->m_pDataSource) {
        if(p->m_pValues) {
            for(INT_PTR i=0;i<p->m_nBindings;++i) ::VariantClear(p->m_pValues+i);
            if(p->m_nBindings>0) {
                std::free(p->m_pValues); p->m_pValues=nullptr;
                std::free(p->m_pColumnBindings); p->m_pColumnBindings=nullptr;
            }
            p->m_pValues=nullptr;
        }
        p->m_nBindings=0;
        auto* meta=reinterpret_cast<S_MetaRow*>(p->m_pMetaRowData);
        for(INT_PTR i=0;i<p->m_nColumns;++i) p->m_nBindings+=meta[i].m_pClientList->m_nCount;
        if(p->m_nBindings>0) {
            size_t count=static_cast<size_t>(p->m_nBindings);
            p->m_pColumnBindings=impl___2_YAPEAX_K_Z(count>SIZE_MAX/sizeof(ColumnBinding)?SIZE_MAX:count*sizeof(ColumnBinding));
        }
        int index=0;
        for(INT_PTR i=0;i<p->m_nColumns;++i) {
            for(auto* node=meta[i].m_pClientList->m_pNodeHead;node;) {
                auto* site=static_cast<COleControlSite*>(node->data); node=node->pNext;
                auto* binding=static_cast<ColumnBinding*>(p->m_pColumnBindings)+index;
                impl__CopyColumnID_CDataSourceControl__QEAAHPEAUtagDBCOLUMNID__PEBU2__Z(pThis,&binding->id,&meta[i].idColumn);
                binding->data=static_cast<ULONG>(index++)*0x18;
                binding->maxLength=0; binding->varLength=ULONG(-1); binding->info=ULONG(-1);
                binding->binding=1; binding->type=site->m_dwType;
            }
        }
        using Set=HRESULT(MS_ABI*)(void*,ULONG_PTR,ColumnBinding*,ULONG_PTR,DWORD);
        reinterpret_cast<Set>(Vtbl(p->m_pCursorMove)[4])(p->m_pCursorMove,p->m_nBindings,
            static_cast<ColumnBinding*>(p->m_pColumnBindings),p->m_nBindings*0x18,0);
        if(p->m_nBindings) {
            size_t count=static_cast<size_t>(p->m_nBindings);
            p->m_pValues=static_cast<VARIANT*>(impl___2_YAPEAX_K_Z(count>SIZE_MAX/sizeof(VARIANT)?SIZE_MAX:count*sizeof(VARIANT)));
        }
        for(int i=0;i<p->m_nBindings;++i) std::memset(p->m_pValues+i,0,sizeof(VARIANT));
    }
    impl__GetBoundClientRow_CDataSourceControl__QEAAJXZ(pThis);
    reinterpret_cast<PFN_UpdateCursor>(p->vfptr[5])(pThis);
}

// Symbol: ?BindProp@CDataSourceControl@@UEAAXPEAVCDataBoundProperty@@H@Z
// Transcribed from RVA 0x23e250 (mfc140u):
//   if (bBind) {
//       this->BindProp(pProperty, FALSE);            // vtable slot 2 (+0x10)
//       m_CursorBoundProps.AddTail(pProperty);
//   } else {
//       this->UpdateCursor();                        // vtable slot 6 (+0x30),
//                                                    // result ignored
//       walk m_CursorBoundProps from the head for the node whose data ==
//       pProperty; if found, m_CursorBoundProps.RemoveAt(node).
//   }
// (The two CPtrList calls are to 0x231e70 / 0x2320d0 (mfc140u), the ICF-folded
// ?AddTail@CPtrList@@ and ?RemoveAt@CPtrList@@ bodies.)
extern "C" void MS_ABI impl__BindProp_CDataSourceControl__UEAAXPEAVCDataBoundProperty__H_Z(
    void* pThis, void* pProperty, int bBind) {
    S_DataSourceControl* p = DSC(pThis);
    if (bBind) {
        reinterpret_cast<PFN_BindPropProp>(p->vfptr[2])(pThis, pProperty, FALSE);
        impl__AddTail_CPtrList__QEAAPEAU__POSITION__PEAX_Z(&p->m_CursorBoundProps, pProperty);
        return;
    }
    reinterpret_cast<PFN_UpdateCursor>(p->vfptr[6])(pThis);
    for (S_PtrNode* pNode = p->m_CursorBoundProps.m_pNodeHead; pNode != nullptr; pNode = pNode->pNext) {
        if (pNode->data == pProperty) {
            impl__RemoveAt_CPtrList__QEAAXPEAU__POSITION___Z(&p->m_CursorBoundProps, pNode);
            return;
        }
    }
}

// Symbol: ?BindProp@CDataSourceControl@@UEAAXPEAVCOleControlSite@@H@Z
// Retail mfc140u RVA 0x23e010: detach, then match the bound field by name.
extern "C" void MS_ABI impl__BindProp_CDataSourceControl__UEAAXPEAVCOleControlSite__H_Z(
    void* pThis, void* pClientSite, int bBind) {
    S_DataSourceControl* p = DSC(pThis);
    if (bBind) {
        reinterpret_cast<PFN_BindPropSite>(p->vfptr[3])(pThis, pClientSite, FALSE);
        auto* site=static_cast<COleControlSite*>(pClientSite);
        auto* meta=reinterpret_cast<S_MetaRow*>(p->m_pMetaRowData);
        for(int i=0;i<p->m_nColumns;++i) {
            const wchar_t* name=nullptr;
            if(p->m_pDataSource) {
                auto* column=openmfc::datasource::Column(
                    static_cast<openmfc::datasource::Accessor*>(p->m_pDynamicAccessor),i+1);
                name=column?column->pwszName:nullptr;
                if(!name) name=L"";
                if(std::wcscmp(name,site->m_strDataField.GetString())!=0) continue;
            } else {
                const char* ansi=*reinterpret_cast<char**>(reinterpret_cast<BYTE*>(meta+i)+0x28);
                if(!ansi) continue;
                // Retail CString conversion at 0x1cd480 uses CP_THREAD_ACP.
                int count=::MultiByteToWideChar(CP_THREAD_ACP,0,ansi,-1,nullptr,0);
                CStringW wide;
                if(count) {
                    wchar_t* text=wide.GetBuffer(count);
                    ::MultiByteToWideChar(CP_THREAD_ACP,0,ansi,-1,text,count);
                    wide.ReleaseBuffer();
                }
                if(std::wcscmp(wide.GetString(),site->m_strDataField.GetString())!=0) continue;
            }
            impl__AddTail_CPtrList__QEAAPEAU__POSITION__PEAX_Z(meta[i].m_pClientList,site);
            return;
        }
        site->m_pDSCSiteOrRowSource=nullptr;
        return;
    }
    reinterpret_cast<PFN_UpdateCursor>(p->vfptr[6])(pThis);
    const INT_PTR nColumns = p->m_nColumns;
    S_MetaRow* pMeta = reinterpret_cast<S_MetaRow*>(p->m_pMetaRowData);
    for (int i = 0; i < nColumns; ++i) {
        S_PtrList* pList = pMeta[i].m_pClientList;
        for (S_PtrNode* pNode = pList->m_pNodeHead; pNode != nullptr; pNode = pNode->pNext) {
            if (pNode->data == pClientSite) {
                impl__RemoveAt_CPtrList__QEAAXPEAU__POSITION___Z(pList, pNode);
                return;
            }
        }
    }
}

// Symbol: ?CopyColumnID@CDataSourceControl@@QEAAHPEAUtagDBCOLUMNID@@PEBU2@@Z
// Transcribed from RVA 0x23df50 (mfc140u).  `this` is not used.
//   dst->dwKind = src->dwKind;
//   DBCOLKIND_GUID_NAME (0):   copy guid, then the name copy below
//   DBCOLKIND_GUID_NUMBER (1): copy guid and lNumber; TRUE
//   DBCOLKIND_NAME (2):        the name copy below
//   any other kind:            nothing else; TRUE
// Name copy: n = (src->lpdbsz ? (int)wcslen(src->lpdbsz) : 0) + 1; FALSE if n
// is negative as an int; allocate n*2 bytes with CoTaskMemAlloc (FALSE, with
// no allocation, if that exceeds 0xffffffff), store it in dst->lpdbsz (FALSE
// if null), wcscpy_s(dst->lpdbsz, n, src->lpdbsz); TRUE.  As in retail, a null
// source name reaches wcscpy_s with a null source.
extern "C" int MS_ABI impl__CopyColumnID_CDataSourceControl__QEAAHPEAUtagDBCOLUMNID__PEBU2__Z(
    void* pThis, void* pcidDst, const void* pcidSrc) {
    (void)pThis;
    S_DBColumnID* dst = static_cast<S_DBColumnID*>(pcidDst);
    const S_DBColumnID* src = static_cast<const S_DBColumnID*>(pcidSrc);
    dst->dwKind = src->dwKind;
    switch (src->dwKind) {
    case 0:  // DBCOLKIND_GUID_NAME
        dst->guid = src->guid;
        break;
    case 1:  // DBCOLKIND_GUID_NUMBER
        dst->guid = src->guid;
        dst->lNumber = src->lNumber;
        return TRUE;
    case 2:  // DBCOLKIND_NAME
        break;
    default:
        return TRUE;
    }
    unsigned int n = src->lpdbsz ? static_cast<unsigned int>(std::wcslen(src->lpdbsz)) : 0u;
    ++n;
    const long long cch = static_cast<int>(n);           // movslq
    if (static_cast<unsigned long long>(cch) > 0xffffffffULL) return FALSE;
    const unsigned long long cb = static_cast<unsigned long long>(n) * 2u;
    void* pNew = (cb > 0xffffffffULL) ? nullptr : ::CoTaskMemAlloc(static_cast<ULONG>(cb));
    dst->lpdbsz = static_cast<wchar_t*>(pNew);
    if (pNew == nullptr) return FALSE;
    wcscpy_s(dst->lpdbsz, static_cast<size_t>(cch), src->lpdbsz);
    return TRUE;
}

// Symbol: ?GetBoundClientRow@CDataSourceControl@@QEAAJXZ
// Transcribed from RVA 0x23e500 (mfc140u):
//   OLE DB path (m_pDataSource != NULL):
//       return (m_pRowset && m_pRowset->m_hRow) ? m_pRowset->GetData() : S_OK;
//       (GetData is the inlined ATL CRowset::GetData, see RowsetGetData)
//   cursor path: if m_nBindings == 0 return S_OK; otherwise fetch the current
//       row into m_pValues with
//       m_pCursorMove->Move(1, &DBBMK_CURRENT, 0, &fetch)  // slot 8 (+0x40)
//       where fetch = { cRowsRequested 1, dwFlags 0, pData m_pValues,
//       pVarData NULL, cbVarData 0 }, and return its HRESULT.
// Deviation: retail leaves fetch.cRowsReturned uninitialised; it is zeroed here.
extern "C" long MS_ABI impl__GetBoundClientRow_CDataSourceControl__QEAAJXZ(void* pThis) {
    S_DataSourceControl* p = DSC(pThis);
    if (p->m_pDataSource != nullptr) {
        if (p->m_pRowset != nullptr && p->m_pRowset->m_hRow != 0)
            return RowsetGetData(p->m_pRowset);
        return S_OK;
    }
    if (p->m_nBindings == 0) return S_OK;
    S_DBFetchRows fetch;
    fetch.cRowsRequested = 1;
    fetch.dwFlags = 0;
    fetch.pData = p->m_pValues;
    fetch.pVarData = nullptr;
    fetch.cbVarData = 0;
    fetch.cRowsReturned = 0;
    return reinterpret_cast<PFN_CursorMove>(Vtbl(p->m_pCursorMove)[8])(
        p->m_pCursorMove, 1, &g_dbbmkCurrent, 0, &fetch);
}

// Symbol: ?GetCursor@CDataSourceControl@@UEAAPEAUIUnknown@@XZ
// Transcribed from RVA 0x23d920 (mfc140u):
//   if (m_pDataSource) return m_pRowset ? m_pDataSource : NULL;  // no AddRef
//   if (m_pCursorMove) {
//       ICursor* p; if FAILED(m_pCursorMove->QueryInterface(IID_ICursor, &p))
//           return NULL;
//       return p;
//   }
//   pObj = m_pClientSite->(retail +0x80 IOleObject*);
//   if FAILED(pObj->QueryInterface({1ab42240-...}, &pDSC)) return NULL;
//   pDSC->(slot 5, +0x28)(&pCursor);   // CreateCursor; HRESULT ignored
//   pDSC->Release();
//   return pCursor;
// Retail +0x80 on the site is mapped onto COleControlSite::m_lpObject (the
// mapping core/ole/COleControlSite.cpp uses).  Retail dereferences it without
// a null check; so does this.  Deviation: retail does not initialise pCursor
// before the slot-5 call (it returns whatever is in the stack slot if the
// callee does not write it); it is initialised to NULL here.
extern "C" void* MS_ABI impl__GetCursor_CDataSourceControl__UEAAPEAUIUnknown__XZ(void* pThis) {
    S_DataSourceControl* p = DSC(pThis);
    if (p->m_pDataSource != nullptr)
        return p->m_pRowset != nullptr ? p->m_pDataSource : nullptr;
    if (p->m_pCursorMove != nullptr) {
        void* pCursor = nullptr;
        HRESULT hr = reinterpret_cast<PFN_QueryInterface>(Vtbl(p->m_pCursorMove)[0])(
            p->m_pCursorMove, &kIID_ICursor, &pCursor);
        if (FAILED(hr)) return nullptr;
        return pCursor;
    }
    void* pObject = p->m_pClientSite->m_lpObject;
    void* pDSC = nullptr;
    HRESULT hr = reinterpret_cast<PFN_QueryInterface>(Vtbl(pObject)[0])(pObject, &kIID_IVBDSC, &pDSC);
    if (FAILED(hr)) return nullptr;
    void* pCursor = nullptr;
    reinterpret_cast<PFN_CreateCursor>(Vtbl(pDSC)[5])(pDSC, &pCursor);
    reinterpret_cast<PFN_Release>(Vtbl(pDSC)[2])(pDSC);
    return pCursor;
}

extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxCheckError__YAXJ_Z(long);
extern "C" CWnd* MS_ABI impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(const CWnd*);
extern "C" void MS_ABI impl__MoveWindow_CWnd__QEAAXHHHHH_Z(CWnd*,int,int,int,int,BOOL);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd*,int);
extern "C" void MS_ABI impl__RemoveAll_CPtrList__QEAAXXZ(OpenMFC_CPtrList*);

namespace {
using openmfc::datasource::Accessor;
using openmfc::datasource::AccessorInfo;
using openmfc::datasource::Column;
using openmfc::datasource::Value;
const GUID kIID_DataSource={0x7c0ffab3,0xcd84,0x11d0,{0x94,0x9a,0,0xa0,0xc9,0x11,0x10,0xed}};
const GUID kIID_CursorMove={0xacff0690,0xd188,0x11cd,{0xad,0x48,0,0xaa,0,0x3c,0x9c,0xb6}};
const GUID kIID_CursorUpdate={0xd14216a0,0xd188,0x11cd,{0xad,0x48,0,0xaa,0,0x3c,0x9c,0xb6}};
HRESULT Query(void* object,const GUID& iid,void** out) {
    return reinterpret_cast<PFN_QueryInterface>(Vtbl(object)[0])(object,&iid,out);
}
void Release(void* object) { reinterpret_cast<PFN_Release>(Vtbl(object)[2])(object); }
void ReleaseRow(S_Rowset* row) {
    if(row->m_hRow) {
        reinterpret_cast<IRowset*>(row->m_spRowset)->ReleaseRows(1,&row->m_hRow,nullptr,nullptr,nullptr);
        row->m_hRow=0;
    }
}
HRESULT NextRow(S_Rowset* row) { // retail 0x240f50
    ReleaseRow(row);
    DBCOUNTITEM obtained=0; HROW* rows=&row->m_hRow;
    HRESULT hr=reinterpret_cast<IRowset*>(row->m_spRowset)->GetNextRows(0,0,1,&obtained,&rows);
    if(hr==S_OK) { hr=RowsetGetData(row); if(FAILED(hr)) ReleaseRow(row); }
    return hr;
}
}

// Symbol: ?GetMetaData@CDataSourceControl@@QEAAJXZ
// Retail mfc140u RVA 0x23d9e0; both OLE DB and OCDB metadata cursors.
extern "C" long MS_ABI impl__GetMetaData_CDataSourceControl__QEAAJXZ(void* pThis) {
    auto* p=DSC(pThis);
    auto* old=reinterpret_cast<S_MetaRow*>(p->m_pMetaRowData);
    INT_PTR oldCount=p->m_nColumns;
    HRESULT hr=S_OK;
    if(p->m_pDataSource) {
        IRowset* rowset=nullptr;
        using GetRowset=HRESULT(MS_ABI*)(void*,const GUID*,void**);
        hr=reinterpret_cast<GetRowset>(Vtbl(p->m_pRowPosition)[5])(p->m_pRowPosition,&__uuidof(IRowset),reinterpret_cast<void**>(&rowset));
        if(FAILED(hr)) return hr;
        IConnectionPointContainer* container=nullptr;
        if(SUCCEEDED(rowset->QueryInterface(IID_IConnectionPointContainer,reinterpret_cast<void**>(&container)))) {
            IConnectionPoint* point=nullptr;
            if(SUCCEEDED(container->FindConnectionPoint(__uuidof(IRowsetNotify),&point))) {
                point->Advise(reinterpret_cast<IUnknown*>(&p->m_pClientSite->m_xRowsetNotifyVftable),&p->m_dwRowsetNotify);
                point->Release();
            }
            container->Release();
        }
        auto* row=static_cast<S_Rowset*>(impl___2_YAPEAX_K_Z(sizeof(S_Rowset)));
        if(row) { std::memset(row,0,sizeof(*row)); rowset->AddRef(); row->m_spRowset=rowset; }
        p->m_pRowset=row; rowset->Release();
        if(row->m_spRowset) Query(row->m_spRowset,__uuidof(IRowsetChange),reinterpret_cast<void**>(&row->m_spRowsetChange));
        auto* acc=static_cast<Accessor*>(impl___2_YAPEAX_K_Z(sizeof(Accessor)));
        if(acc) { std::memset(acc,0,sizeof(*acc)); acc->blobSize=8000; }
        p->m_pDynamicAccessor=acc;
        openmfc::datasource::Bind(acc,row->m_spRowset);
        row->m_pAccessor=reinterpret_cast<S_AccessorBase*>(acc);
        p->m_nColumns=acc->columns;
        if(acc->columns>0x1ffffff) return E_OUTOFMEMORY;
        p->m_pMetaRowData=static_cast<BYTE*>(::CoTaskMemAlloc(p->m_nColumns*0x40));
        if(!p->m_pMetaRowData) { impl__AfxThrowMemoryException__YAXXZ(); return E_OUTOFMEMORY; }
        std::memset(p->m_pMetaRowData,0,p->m_nColumns*0x40);
        ReleaseRow(row);
        if(SUCCEEDED(reinterpret_cast<IRowset*>(row->m_spRowset)->RestartPosition(0))) NextRow(row);
        ReleaseRow(row);
    } else {
        if(!p->m_pCursorMove) return S_OK;
        void* cursor=nullptr; ULONG_PTR rows=0;
        using GetColumns=HRESULT(MS_ABI*)(void*,const GUID*,void**,ULONG_PTR*);
        hr=reinterpret_cast<GetColumns>(Vtbl(p->m_pCursorMove)[3])(p->m_pCursorMove,&kIID_ICursor,&cursor,&rows);
        if(FAILED(hr)) return hr;
        ColumnBinding bindings[2]={};
        const GUID metadata={0xfe284700,0xd188,0x11cd,{0xad,0x48,0,0xaa,0,0x3c,0x9c,0xb6}};
        bindings[0].id.guid=bindings[1].id.guid=metadata;
        bindings[0].id.dwKind=bindings[1].id.dwKind=1;
        bindings[0].id.lNumber=7; bindings[1].id.lNumber=16;
        bindings[0].data=0; bindings[0].maxLength=0; bindings[0].varLength=ULONG(-1);
        bindings[0].info=32; bindings[0].binding=0; bindings[0].type=507;
        bindings[1].data=40; bindings[1].maxLength=0; bindings[1].varLength=ULONG(-1);
        bindings[1].info=48; bindings[1].binding=0; bindings[1].type=30;
        using SetBindings=HRESULT(MS_ABI*)(void*,ULONG,ColumnBinding*,ULONG,DWORD);
        hr=reinterpret_cast<SetBindings>(Vtbl(cursor)[4])(cursor,2,bindings,0x40,0);
        if(FAILED(hr)) { Release(cursor); return hr; }
        S_DBFetchRows fetch={}; fetch.cRowsRequested=rows; fetch.dwFlags=1;
        using Fetch=HRESULT(MS_ABI*)(void*,DWORD,S_DBFetchRows*);
        hr=reinterpret_cast<Fetch>(Vtbl(cursor)[6])(cursor,0,&fetch);
        if(FAILED(hr)) { Release(cursor); return hr; }
        p->m_pMetaRowData=static_cast<BYTE*>(fetch.pData); p->m_pVarData=fetch.pVarData;
        p->m_nColumns=fetch.cRowsReturned; Release(cursor);
    }
    auto* meta=reinterpret_cast<S_MetaRow*>(p->m_pMetaRowData);
    for(int i=0;i<p->m_nColumns;++i) {
        void* list=impl___2_YAPEAX_K_Z(sizeof(S_PtrList));
        meta[i].m_pClientList=list ? static_cast<S_PtrList*>(impl___0CPtrList__QEAA__J_Z(list,10)) : nullptr;
    }
    if(old) {
        for(int i=0;i<oldCount;++i) {
            auto* list=old[i].m_pClientList;
            for(auto* node=list->m_pNodeHead;node;) {
                void* site=node->data; node=node->pNext;
                reinterpret_cast<PFN_BindPropSite>(p->vfptr[3])(pThis,site,TRUE);
            }
            impl__RemoveAll_CPtrList__QEAAXXZ(reinterpret_cast<OpenMFC_CPtrList*>(list));
            if(list) {
                using Delete=void*(MS_ABI*)(void*,unsigned);
                reinterpret_cast<Delete>(Vtbl(list)[1])(list,1);
            }
            old[i].m_pClientList=nullptr;
        }
        ::CoTaskMemFree(old);
    }
    return hr;
}

// Symbol: ?Initialize@CDataSourceControl@@QEAAJXZ
// Retail mfc140u RVA 0x23d690; cursor failure exits intentionally skip restoration.
extern "C" long MS_ABI impl__Initialize_CDataSourceControl__QEAAJXZ(void* pThis) {
    auto* p=DSC(pThis);
    if(!p->m_pClientSite || !p->m_pClientSite->m_pWndCtrl) { impl__AfxThrowInvalidArgException__YAXXZ(); return E_INVALIDARG; }
    CWnd* top=impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(p->m_pClientSite->m_pWndCtrl);
    if(!top) { impl__AfxThrowInvalidArgException__YAXXZ(); return E_INVALIDARG; }
    BOOL visible=::IsWindowVisible(top->m_hWnd);
    RECT saved={};
    if(!visible) {
        RECT desktop={}; ::GetWindowRect(::GetDesktopWindow(),&desktop); ::GetWindowRect(top->m_hWnd,&saved);
        impl__MoveWindow_CWnd__QEAAXHHHHH_Z(top,(desktop.right-desktop.left)/2,(desktop.bottom-desktop.top)/2,0,0,FALSE);
        impl__ShowWindow_CWnd__QEAAHH_Z(top,1);
    }
    HRESULT hr=Query(p->m_pClientSite->m_pObject,kIID_DataSource,reinterpret_cast<void**>(&p->m_pDataSource));
    if(SUCCEEDED(hr)) {
        using Member=HRESULT(MS_ABI*)(void*,BSTR,const GUID*,void**);
        hr=reinterpret_cast<Member>(Vtbl(p->m_pDataSource)[3])(p->m_pDataSource,nullptr,&__uuidof(IRowPosition),reinterpret_cast<void**>(&p->m_pRowPosition));
        if(!p->m_pRowPosition) hr=E_POINTER;
        if(SUCCEEDED(hr)) hr=impl__GetMetaData_CDataSourceControl__QEAAJXZ(pThis);
    } else {
        void* vb=nullptr;
        hr=Query(p->m_pClientSite->m_pObject,kIID_IVBDSC,&vb);
        if(FAILED(hr)) return hr;
        void* cursor=nullptr; reinterpret_cast<PFN_CreateCursor>(Vtbl(vb)[5])(vb,&cursor); Release(vb);
        if(!cursor) return E_FAIL;
        hr=Query(cursor,kIID_CursorMove,reinterpret_cast<void**>(&p->m_pCursorMove)); Release(cursor);
        if(FAILED(hr)) return hr;
        Query(p->m_pCursorMove,kIID_CursorUpdate,reinterpret_cast<void**>(&p->m_pCursorUpdateARow));
        hr=impl__GetMetaData_CDataSourceControl__QEAAJXZ(pThis);
    }
    if(!visible) {
        impl__MoveWindow_CWnd__QEAAXHHHHH_Z(top,saved.left,saved.top,saved.right-saved.left,saved.bottom-saved.top,FALSE);
        impl__ShowWindow_CWnd__QEAAHH_Z(top,0);
    }
    return hr;
}

namespace {
struct VariantScope {
    VARIANT value;
    VariantScope() { std::memset(&value,0,sizeof(value)); }
    ~VariantScope() { ::VariantClear(&value); }
};
// Retail ToVariant, mfc140u 0x23e590. Unsupported DBTYPEs leave VT_EMPTY.
void ToVariant(S_DataSourceControl* p,VARIANT* result,int ordinal) {
    if(!p->m_pDataSource || !p->m_pDynamicAccessor) { impl__AfxThrowInvalidArgException__YAXXZ(); return; }
    std::memset(result,0,sizeof(*result));
    auto* a=static_cast<Accessor*>(p->m_pDynamicAccessor);
    auto* c=Column(a,ordinal);
    if(!c || *openmfc::datasource::Status(a,c)==DBSTATUS_S_ISNULL) return;
    BYTE* value=Value(a,ordinal);
    switch(c->wType) {
    case DBTYPE_I2: case DBTYPE_UI2: result->vt=VT_I2; std::memcpy(&result->iVal,value,2); break;
    case DBTYPE_I4: case DBTYPE_UI4: result->vt=VT_I4; std::memcpy(&result->lVal,value,4); break;
    case DBTYPE_R4: result->vt=VT_R4; std::memcpy(&result->fltVal,value,4); break;
    case DBTYPE_R8: case DBTYPE_DATE: result->vt=c->wType==DBTYPE_DATE?VT_DATE:VT_R8; std::memcpy(&result->dblVal,value,8); break;
    case DBTYPE_CY: result->vt=VT_CY; std::memcpy(&result->cyVal,value,8); break;
    case DBTYPE_I1: case DBTYPE_UI1: result->vt=VT_UI1; result->bVal=*value; break;
    case DBTYPE_BOOL: result->vt=VT_BOOL; result->boolVal=*reinterpret_cast<SHORT*>(value)?VARIANT_TRUE:VARIANT_FALSE; break;
    case DBTYPE_VARIANT: impl__AfxCheckError__YAXJ_Z(::VariantCopy(result,reinterpret_cast<VARIANT*>(value))); break;
    case DBTYPE_BSTR: case DBTYPE_WSTR:
        result->vt=VT_BSTR; result->bstrVal=::SysAllocString(reinterpret_cast<wchar_t*>(value));
        if(!result->bstrVal) impl__AfxThrowMemoryException__YAXXZ();
        break;
    case DBTYPE_STR: {
        // Retail 0x23e9fa uses the CP_THREAD_ACP conversion at 0x1cd480.
        int count=::MultiByteToWideChar(CP_THREAD_ACP,0,reinterpret_cast<char*>(value),-1,nullptr,0);
        result->vt=VT_BSTR; result->bstrVal=::SysAllocStringLen(nullptr,count?count-1:0);
        if(!result->bstrVal) impl__AfxThrowMemoryException__YAXXZ();
        if(count) ::MultiByteToWideChar(CP_THREAD_ACP,0,reinterpret_cast<char*>(value),-1,result->bstrVal,count);
        break;
    }
    case DBTYPE_NUMERIC: {
        long long integer; std::memcpy(&integer,value+3,8);
        double number=static_cast<double>(integer);
        for(BYTE scale=value[1];scale;--scale) number/=10.;
        if(!value[2]) number=-number;
        result->vt=VT_R8; result->dblVal=number; break;
    }
    case DBTYPE_DBDATE: case DBTYPE_DBTIME: case DBTYPE_DBTIMESTAMP: {
        SYSTEMTIME time={};
        if(c->wType==DBTYPE_DBTIME) {
            auto* t=reinterpret_cast<DBTIME*>(value);
            time.wYear=1899; time.wMonth=12; time.wDay=30;
            time.wHour=t->hour; time.wMinute=t->minute; time.wSecond=t->second;
        } else if(c->wType==DBTYPE_DBDATE) {
            auto* d=reinterpret_cast<DBDATE*>(value); time.wYear=d->year; time.wMonth=d->month; time.wDay=d->day;
        } else {
            auto* d=reinterpret_cast<DBTIMESTAMP*>(value); time.wYear=d->year; time.wMonth=d->month; time.wDay=d->day;
            time.wHour=d->hour; time.wMinute=d->minute; time.wSecond=d->second;
        }
        double date=0.; ::SystemTimeToVariantTime(&time,&date);
        result->vt=VT_DATE; result->date=date; break;
    }
    default: break;
    }
}
}

// Called by the exported aggregate-return thunk (this precedes the hidden result on x64).
extern "C" void* MS_ABI OpenMFCDataSourceToVariant(void* pThis,VARIANT* result,int ordinal) {
    ToVariant(DSC(pThis),result,ordinal); return result;
}

// Symbol: ?UpdateControls@CDataSourceControl@@UEAAJXZ
// Retail mfc140u RVA 0x23ee50. The value index advances only after a successful QI.
extern "C" long MS_ABI impl__UpdateControls_CDataSourceControl__UEAAJXZ(void* pThis) {
    auto* p=DSC(pThis); p->m_bUpdateInProgress=TRUE;
    int binding=0;
    for(int i=0;i<p->m_nColumns;++i) {
        auto* list=reinterpret_cast<S_MetaRow*>(p->m_pMetaRowData)[i].m_pClientList;
        if(!list) continue;
        for(auto* node=list->m_pNodeHead;node;) {
            auto* site=static_cast<COleControlSite*>(node->data); node=node->pNext;
            VariantScope converted;
            VARIANT* value=p->m_pDataSource ? nullptr : p->m_pValues+binding;
            if(p->m_pDataSource) {
                VariantScope temporary; ToVariant(p,&temporary.value,i+1);
                impl__AfxCheckError__YAXJ_Z(::VariantCopy(&converted.value,&temporary.value)); value=&converted.value;
            }
            DISPID named=DISPID_PROPERTYPUT;
            DISPPARAMS params={value,&named,1,1}; EXCEPINFO exception={}; UINT argument;
            site->m_bIgnoreNotify=TRUE;
            IDispatch* dispatch=nullptr;
            if(!site->m_pObject || FAILED(site->m_pObject->QueryInterface(IID_IDispatch,reinterpret_cast<void**>(&dispatch)))) continue;
            dispatch->Invoke(site->m_defdispid,IID_NULL,0,DISPATCH_PROPERTYPUT,&params,nullptr,&exception,&argument);
            dispatch->Release(); site->m_bIgnoreNotify=FALSE;
            ::SysFreeString(exception.bstrSource); ::SysFreeString(exception.bstrDescription); ::SysFreeString(exception.bstrHelpFile);
            ++binding;
        }
    }
    p->m_bUpdateInProgress=FALSE; return S_OK;
}

namespace {
// Single-column CManualAccessor used by retail UpdateCursor, 0x23f1a7..0x23f3c4.
struct ManualAccessor {
    S_AccessorBase base;
    DBBINDING* bindings;
    DBORDINAL capacity;
    DBORDINAL used;
    DBLENGTH bufferSize;
    void* parameterBindings;
    size_t reserved;
    ~ManualAccessor() { std::free(bindings); std::free(base.m_pAccessorInfo); }
};
static_assert(sizeof(ManualAccessor)==0x48 && offsetof(ManualAccessor,bindings)==0x18 && offsetof(ManualAccessor,bufferSize)==0x30,"manual accessor layout");
void WriteColumn(Accessor* a,DBORDINAL ordinal,DBTYPE type,VARIANT* value) {
    BYTE* dest=Value(a,ordinal);
    VARTYPE target=type;
    if(type==DBTYPE_STR || type==DBTYPE_WSTR) target=VT_BSTR;
    switch(type) {
    case DBTYPE_I2: case DBTYPE_I4: case DBTYPE_R4: case DBTYPE_R8: case DBTYPE_CY: case DBTYPE_DATE:
    case DBTYPE_BSTR: case DBTYPE_BOOL: case DBTYPE_DECIMAL: case DBTYPE_I1: case DBTYPE_UI1: case DBTYPE_UI2: case DBTYPE_UI4:
    case DBTYPE_STR: case DBTYPE_WSTR: break;
    default: return;
    }
    if(value->vt!=target) impl__AfxCheckError__YAXJ_Z(::VariantChangeType(value,value,0,target));
    switch(type) {
    case DBTYPE_I1: case DBTYPE_UI1: if(dest) *dest=value->bVal; break;
    case DBTYPE_I2: case DBTYPE_UI2: case DBTYPE_BOOL: if(dest) std::memcpy(dest,&value->iVal,2); break;
    case DBTYPE_I4: case DBTYPE_UI4: case DBTYPE_R4: if(dest) std::memcpy(dest,&value->lVal,4); break;
    case DBTYPE_CY: std::memcpy(dest,&value->cyVal,8); break;
    case DBTYPE_R8: case DBTYPE_DATE: if(dest) std::memcpy(dest,&value->dblVal,8); break;
    case DBTYPE_DECIMAL: if(dest) std::memcpy(dest,value,16); break;
    case DBTYPE_BSTR:
        ::SysFreeString(dest?*reinterpret_cast<BSTR*>(dest):nullptr);
        { BSTR copy=::SysAllocString(value->bstrVal); if(dest) *reinterpret_cast<BSTR*>(dest)=copy; }
        break;
    case DBTYPE_STR:
        ::WideCharToMultiByte(CP_ACP,0,value->bstrVal,-1,reinterpret_cast<char*>(dest),static_cast<int>(a->columnInfo[ordinal].ulColumnSize),nullptr,nullptr); break;
    case DBTYPE_WSTR: {
        size_t count=a->columnInfo[ordinal].ulColumnSize/2;
        int error=wcsncpy_s(reinterpret_cast<wchar_t*>(dest),count,value->bstrVal,count-1);
        if(error) impl__AfxCheckError__YAXJ_Z(error==12?E_OUTOFMEMORY:((error==22 || error==34)?E_INVALIDARG:E_FAIL));
        break;
    }
    default: break;
    }
}
HRESULT BeginCursorUpdate(S_DataSourceControl* p) {
    DWORD mode=0;
    using Mode=HRESULT(MS_ABI*)(void*,DWORD*);
    HRESULT hr=reinterpret_cast<Mode>(Vtbl(p->m_pCursorUpdateARow)[6])(p->m_pCursorUpdateARow,&mode);
    if(FAILED(hr)) return hr;
    if(mode==1) {
        using Begin=HRESULT(MS_ABI*)(void*,DWORD);
        hr=reinterpret_cast<Begin>(Vtbl(p->m_pCursorUpdateARow)[3])(p->m_pCursorUpdateARow,1);
        if(FAILED(hr)) return hr;
    }
    p->m_bUpdateInProgress=TRUE; return S_OK;
}
}

// Symbol: ?UpdateCursor@CDataSourceControl@@UEAAJXZ
// Retail mfc140u RVA 0x23f070 (OLE DB), 0x23fe2c (OCDB).
extern "C" long MS_ABI impl__UpdateCursor_CDataSourceControl__UEAAJXZ(void* pThis) {
    auto* p=DSC(pThis); int changed=0;
    auto* meta=reinterpret_cast<S_MetaRow*>(p->m_pMetaRowData);
    if(p->m_pDataSource) {
        auto* a=static_cast<Accessor*>(p->m_pDynamicAccessor);
        if(!a) return S_OK;
        for(int ordinal=1;ordinal<=p->m_nColumns;++ordinal) {
            auto* list=meta[ordinal-1].m_pClientList;
            if(!list) continue;
            for(auto* node=list->m_pNodeHead;node;) {
                auto* site=static_cast<COleControlSite*>(node->data); node=node->pNext;
                if(!site->m_bIsDirty) continue;
                site->m_bIsDirty=FALSE;
                if(++changed==1) p->m_bUpdateInProgress=TRUE;
                auto* c=Column(a,ordinal); if(!c) continue;
                const DBTYPE type=c->wType;
                VariantScope value; impl__AfxCheckError__YAXJ_Z(::VariantCopy(&value.value,&site->m_varResult));
                // Retail indexes the binding descriptor by the ordinal itself here.
                auto& description=a->columnInfo[ordinal];
                BYTE* data=Value(a,ordinal);
                ManualAccessor manual={}; manual.base.m_pBuffer=data; manual.bufferSize=description.ulColumnSize;
                std::memset(data,0,manual.bufferSize);
                manual.bindings=static_cast<DBBINDING*>(impl___2_YAPEAX_K_Z(sizeof(DBBINDING)));
                if(!manual.bindings) impl__AfxCheckError__YAXJ_Z(E_FAIL);
                manual.capacity=1; manual.used=1;
                auto& binding=*manual.bindings; std::memset(&binding,0,sizeof(binding));
                binding.iOrdinal=description.iOrdinal; binding.wType=description.wType; binding.cbMaxLen=description.ulColumnSize;
                binding.dwMemOwner=static_cast<DBMEMOWNER>((binding.wType>>14)&1); binding.dwPart=DBPART_VALUE;
                IAccessor* accessor=nullptr;
                if(p->m_pRowset->m_spRowset && SUCCEEDED(Query(p->m_pRowset->m_spRowset,__uuidof(IAccessor),reinterpret_cast<void**>(&accessor)))) {
                    manual.base.m_pAccessorInfo=static_cast<S_AccessorInfo*>(impl___2_YAPEAX_K_Z(sizeof(S_AccessorInfo)));
                    if(manual.base.m_pAccessorInfo) {
                        manual.base.m_nAccessors=1; manual.base.m_pAccessorInfo->bAutoAccessor=true;
                        accessor->CreateAccessor(DBACCESSOR_ROWDATA,1,manual.bindings,manual.bufferSize,&manual.base.m_pAccessorInfo->hAccessor,nullptr);
                    }
                    accessor->Release();
                }
                WriteColumn(a,ordinal,type,&value.value);
                auto* row=p->m_pRowset; row->m_pAccessor=&manual.base;
                for(ULONG i=0;i<manual.base.m_nAccessors;++i) {
                    HRESULT hr=row->m_spRowsetChange ? reinterpret_cast<IRowsetChange*>(row->m_spRowsetChange)->SetData(row->m_hRow,manual.base.m_pAccessorInfo[i].hAccessor,data) : E_NOINTERFACE;
                    if(FAILED(hr)) break;
                }
                row->m_pAccessor=reinterpret_cast<S_AccessorBase*>(a);
                ::VariantClear(&site->m_varResult);

            }
        }
        if(changed>0) p->m_bUpdateInProgress=FALSE;
        return S_OK;
    }
    if(!p->m_pCursorUpdateARow && FAILED(Query(p->m_pCursorMove,kIID_CursorUpdate,reinterpret_cast<void**>(&p->m_pCursorUpdateARow)))) return S_OK;
    int binding=0;
    for(int column=0;column<p->m_nColumns;++column) {
        for(auto* node=meta[column].m_pClientList->m_pNodeHead;node;++binding) {
            auto* site=static_cast<COleControlSite*>(node->data); node=node->pNext;
            if(!site->m_bIsDirty) continue;
            site->m_bIsDirty=FALSE;
            if(++changed==1) { HRESULT hr=BeginCursorUpdate(p); if(FAILED(hr)) return hr; }
            VariantScope value;
            VARIANT* source=&site->m_varResult;
            DWORD info=24;
            if(source->vt==VT_EMPTY || source->vt==VT_NULL || source->vt==VT_ERROR) info=DWORD(-1);
            else if(source->vt==VT_BSTR && !source->bstrVal[0]) info=DWORD(-1);
            else impl__AfxCheckError__YAXJ_Z(::VariantCopy(&value.value,source));
            // VT_ERROR/EMPTY/NULL still go through VariantCopy in retail, except empty BSTR.
            if(source->vt==VT_EMPTY || source->vt==VT_NULL || source->vt==VT_ERROR)
                impl__AfxCheckError__YAXJ_Z(::VariantCopy(&value.value,source));
            struct BindParams { ULONG maxLength,binding,type,varLength,info; void* data; } params={0,1,static_cast<ColumnBinding*>(p->m_pColumnBindings)[binding].type,0,info,&value.value};
            static_assert(sizeof(BindParams)==0x20 && offsetof(BindParams,data)==0x18,"OCDB set-column parameters");
            using Set=HRESULT(MS_ABI*)(void*,S_DBColumnID*,BindParams*);
            reinterpret_cast<Set>(Vtbl(p->m_pCursorUpdateARow)[4])(p->m_pCursorUpdateARow,&static_cast<ColumnBinding*>(p->m_pColumnBindings)[binding].id,&params);
            ::VariantClear(source);
        }
    }
    const GUID bound={0x9bfbbc00,0xeff1,0x101a,{0x84,0xed,0,0xaa,0,0x34,0x1d,7}};
    for(auto* node=p->m_CursorBoundProps.m_pNodeHead;node;) {
        BYTE* prop=static_cast<BYTE*>(node->data); node=node->pNext;
        auto* site=*reinterpret_cast<COleControlSite**>(prop);
        if(!site->m_pObject) continue;
        void* object=nullptr; if(FAILED(Query(site->m_pObject,bound,&object))) continue;
        using Changed=HRESULT(MS_ABI*)(void*,DISPID);
        HRESULT hr=reinterpret_cast<Changed>(Vtbl(object)[4])(object,*reinterpret_cast<DISPID*>(prop+12));
        if(hr==S_OK && ++changed==1) {
            hr=BeginCursorUpdate(p);
            if(FAILED(hr)) return hr;
        }
        Release(object);
    }
    if(changed>0) {
        using Update=HRESULT(MS_ABI*)(void*,void*,void*,void*);
        HRESULT hr=reinterpret_cast<Update>(Vtbl(p->m_pCursorUpdateARow)[7])(p->m_pCursorUpdateARow,nullptr,nullptr,nullptr);
        p->m_bUpdateInProgress=FALSE;
        if(FAILED(hr)) { reinterpret_cast<PFN_UpdateCursor>(p->vfptr[5])(pThis); return hr; }
    }
    return S_OK;
}

// Shared with XRowsetNotify; retail mfc140u 0x240c9a..0x240d80.
extern "C" void MS_ABI OpenMFCDataSourceRowsetChange(void* pThis) {
    auto* p=DSC(pThis);
    if(!p->m_pRowset || !p->m_pDynamicAccessor) {
        impl__AfxThrowInvalidArgException__YAXXZ(); return;
    }
    auto* a=static_cast<Accessor*>(p->m_pDynamicAccessor);
    openmfc::datasource::ReleaseAccessors(a,reinterpret_cast<IRowset*>(p->m_pRowset->m_spRowset));
    openmfc::datasource::Close(a);
    openmfc::datasource::Bind(a,p->m_pRowset->m_spRowset);
    if(p->m_nColumns!=static_cast<int>(a->columns)) {
        p->m_nColumns=a->columns;
        ::CoTaskMemFree(p->m_pMetaRowData);
        size_t bytes=static_cast<size_t>(static_cast<ULONG>(p->m_nColumns))*0x40;
        p->m_pMetaRowData=bytes>0xffffffffULL?nullptr:static_cast<BYTE*>(::CoTaskMemAlloc(bytes));
        std::memset(p->m_pMetaRowData,0,p->m_nColumns*0x40);
    }
}
