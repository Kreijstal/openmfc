// IEnumConnectionPoints shares CEnumArray's native IEnumVOID interface.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxole.h"
#include "detail/InterfaceMapsSupport.h"
#include <cstring>
#include <new>

extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();

namespace {
const AFX_INTERFACEMAP_ENTRY entries[] = {
    {&IID_IEnumConnectionPoints, offsetof(CEnumArray, m_xEnumVOID)},
    {nullptr, SIZE_MAX},
};
const AFX_INTERFACEMAP map = {
    impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ, entries
};

class ConnectionPoints final : public CEnumArray {
public:
    ConnectionPoints(const void* values, UINT count)
        : CEnumArray(sizeof(IConnectionPoint*), values, count, TRUE) {}

    ~ConnectionPoints() override {
        for (UINT i = 0; i < m_nSize; ++i)
            if (Points()[i]) Points()[i]->Release();
    }

    const AFX_INTERFACEMAP* GetInterfaceMap() const override { return &map; }

    void Add(IConnectionPoint* point) {
        if (m_nSize >= capacity) {
            if (m_nSize > UINT_MAX - 2) impl__AfxThrowMemoryException__YAXXZ();
            auto** values = new IConnectionPoint*[m_nSize + 2];
            if (m_nSize) std::memcpy(values, m_pvEnum, m_nSize * sizeof(*values));
            if (m_bNeedFree) delete[] Points();
            m_pvEnum = values;
            capacity = m_nSize + 2;
            m_bNeedFree = TRUE;
        }
        Points()[m_nSize++] = point;
        point->AddRef();
    }

    BOOL OnNext(void* output) override {
        if (!output || !CEnumArray::OnNext(output)) return FALSE;
        if (auto* point = *static_cast<IConnectionPoint**>(output)) point->AddRef();
        return TRUE;
    }

    CEnumArray* OnClone() override {
        // Appending a connection can reallocate the source's array. Keep
        // the clone's enumeration stable even when that happens.
        auto* copy = new ConnectionPoints(nullptr, 0);
        try {
            for (UINT i = 0; i < m_nSize; ++i) copy->Add(Points()[i]);
        } catch (...) {
            delete copy;
            throw;
        }
        copy->m_nCurPos = m_nCurPos;
        return copy;
    }

    UINT capacity = 0;

private:
    IConnectionPoint** Points() {
        return static_cast<IConnectionPoint**>(const_cast<void*>(m_pvEnum));
    }
};
static_assert(offsetof(ConnectionPoints, capacity) == 0x70 && sizeof(ConnectionPoints) == 0x78);
}

// Symbol: ??0CEnumConnPoints@@QEAA@PEBXI@Z
extern "C" void* MS_ABI impl___0CEnumConnPoints__QEAA_PEBXI_Z(
    void* self, const void* values, UINT count) {
    return new (self) ConnectionPoints(values, count);
}
// Symbol: ??1CEnumConnPoints@@UEAA@XZ
extern "C" void MS_ABI impl___1CEnumConnPoints__UEAA_XZ(ConnectionPoints* self) {
    if (self) self->ConnectionPoints::~ConnectionPoints();
}
// Symbol: ?AddConnPoint@CEnumConnPoints@@QEAAXPEAUIConnectionPoint@@@Z
extern "C" void MS_ABI impl__AddConnPoint_CEnumConnPoints__QEAAXPEAUIConnectionPoint___Z(
    ConnectionPoints* self, IConnectionPoint* point) {
    if (self && point) self->Add(point);
}
// Symbol: ?OnNext@CEnumConnPoints@@MEAAHPEAX@Z
extern "C" BOOL MS_ABI impl__OnNext_CEnumConnPoints__MEAAHPEAX_Z(ConnectionPoints* self, void* output) {
    return self && self->ConnectionPoints::OnNext(output);
}
// Symbol: ?GetThisInterfaceMap@CEnumConnPoints@@KAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetThisInterfaceMap_CEnumConnPoints__KAPEBUAFX_INTERFACEMAP__XZ() {
    return &map;
}
// Symbol: ?GetInterfaceMap@CEnumConnPoints@@MEBAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetInterfaceMap_CEnumConnPoints__MEBAPEBUAFX_INTERFACEMAP__XZ(
    const ConnectionPoints* self) {
    return &map;
}
