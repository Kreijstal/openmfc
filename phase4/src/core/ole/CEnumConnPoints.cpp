// CEnumConnPoints — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/InterfaceMapsSupport.h"
#include "openmfc/afxole.h"
#include <new>
#include <cstring>
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);

namespace {
const AFX_INTERFACEMAP* AFXAPI CEnumConnPointsBaseMap() {
    return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ();
}
const AFX_INTERFACEMAP_ENTRY kCEnumConnPointsMapEntries[] = {
    {&IID_IEnumConnectionPoints, 0x68},
    {nullptr, static_cast<size_t>(-1)},
};
const AFX_INTERFACEMAP kCEnumConnPointsMap = {
    CEnumConnPointsBaseMap, kCEnumConnPointsMapEntries};
// Retail constructor 0x24bda0: CEnumArray prefix followed by capacity at +0x70.
struct NativeConnPoints : CEnumArray {
    UINT capacity;
    NativeConnPoints(const void* values,UINT count) : CEnumArray(sizeof(IConnectionPoint*),values,count,TRUE),capacity(0) {}
    ~NativeConnPoints() override {
        if (!m_pClonedFrom) {
            auto** values = static_cast<IConnectionPoint**>(const_cast<void*>(m_pvEnum));
            for (UINT i=0;i<m_nSize;++i) if(values[i]) { values[i]->Release(); values[i]=nullptr; }
        }
    }
    const AFX_INTERFACEMAP* GetInterfaceMap() const override { return &kCEnumConnPointsMap; }
    BOOL OnNext(void* out) override {
        if (!CEnumArray::OnNext(out)) return FALSE;
        (*static_cast<IConnectionPoint**>(out))->AddRef();
        return TRUE;
    }
};
static_assert(sizeof(NativeConnPoints)==0x78,"retail CEnumConnPoints size");
static_assert(offsetof(NativeConnPoints,capacity)==0x70,"retail growth capacity");
}  // namespace

// Symbol: ??0CEnumConnPoints@@QEAA@PEBXI@Z
// Retail mfc140u RVA 0x24bda0.
extern "C" void* MS_ABI impl___0CEnumConnPoints__QEAA_PEBXI_Z(void* self, const void* values, unsigned int count) {
    return new(self) NativeConnPoints(values,count);
}
// Symbol: ??1CEnumConnPoints@@UEAA@XZ
// Retail mfc140u RVA 0x24be30.
extern "C" void MS_ABI impl___1CEnumConnPoints__UEAA_XZ(void* self) {
    static_cast<NativeConnPoints*>(self)->NativeConnPoints::~NativeConnPoints();
}
// Symbol: ?AddConnPoint@CEnumConnPoints@@QEAAXPEAUIConnectionPoint@@@Z
// Retail mfc140u RVA 0x24be90.
extern "C" void MS_ABI impl__AddConnPoint_CEnumConnPoints__QEAAXPEAUIConnectionPoint___Z(void* self, void* point) {
    auto* owner=static_cast<NativeConnPoints*>(self);
    if(owner->m_nSize==owner->capacity) {
        UINT capacity=owner->m_nSize+2;
        auto** values=static_cast<IConnectionPoint**>(impl___2_YAPEAX_K_Z(static_cast<size_t>(capacity)*sizeof(IConnectionPoint*)));
        if(owner->m_nSize)std::memcpy(values,owner->m_pvEnum,owner->m_nSize*sizeof(IConnectionPoint*));
        impl___3_YAXPEAX_Z(const_cast<void*>(owner->m_pvEnum));
        owner->m_pvEnum=values;owner->capacity=capacity;
    }
    auto** values=static_cast<IConnectionPoint**>(const_cast<void*>(owner->m_pvEnum));
    values[owner->m_nSize]=static_cast<IConnectionPoint*>(point);
    static_cast<IConnectionPoint*>(point)->AddRef();
    // Retail RVA 0x24bf4e publishes the point only after AddRef returns.
    ++owner->m_nSize;
}
// Symbol: ?OnNext@CEnumConnPoints@@MEAAHPEAX@Z
// Retail mfc140u RVA 0x236bf0.
extern "C" int MS_ABI impl__OnNext_CEnumConnPoints__MEAAHPEAX_Z(void* self, void* out) {
    return static_cast<NativeConnPoints*>(self)->NativeConnPoints::OnNext(out);
}
// Retail GetThisInterfaceMap (mfc140 ANSI twin) at RVA 0x24a860 returns the map at RVA
// 0x32a148; its entries at RVA 0x346f88 contain IID_IEnumConnectionPoints at offset
// 0x68 and the null/SIZE_MAX terminator. The virtual getter at RVA 0x24bd90 (mfc140u)
// returns the map at RVA 0x32c308 with the same entry shape at RVA 0x34dc78. The
// mfc140u static accessor has no resolved RVA, so both accessors return this local
// equivalent rather than cross-TU generated map data.
// Symbol: ?GetThisInterfaceMap@CEnumConnPoints@@KAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetThisInterfaceMap_CEnumConnPoints__KAPEBUAFX_INTERFACEMAP__XZ() {
    return &kCEnumConnPointsMap;
}
// The instance accessor has no resolved retail RVA; the disassembled virtual getter above
// returns the class map, so this accessor returns the same map as the static accessor.
// Symbol: ?GetInterfaceMap@CEnumConnPoints@@MEBAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetInterfaceMap_CEnumConnPoints__MEBAPEBUAFX_INTERFACEMAP__XZ(
    const void* pThis) {
    (void)pThis;
    return &kCEnumConnPointsMap;
}
