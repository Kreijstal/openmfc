// CConnectionPoint: one source interface of an object and the sinks that are
// connected to it.
//
// A single sink is kept in a member. The array exists only when a second sink
// arrives or the program asks for it. Disconnected sinks leave a null entry in
// the array, which the next sink reuses, so that the other cookies stay valid.

#define OPENMFC_APPCORE_IMPL
#include "detail/CCmdTargetConnectionsSupport.h"
#include "detail/CEnumConnectionsSupport.h"
#include "detail/OleExceptionTranslationSupport.h"

#include "openmfc/afxole.h"

#include <ocidl.h>
#include <olectl.h>

#include <cstddef>
#include <new>

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();          // detail/MfcExceptionsSupport.cpp
extern "C" unsigned long MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget* pThis);   // core/runtime/CCmdTarget.cpp

// As declared in the public header afxdisp.h.
class CConnectionPoint : public CCmdTarget {
public:
    CConnectionPoint() = default;
    ~CConnectionPoint() override;

    POSITION GetStartPosition() const;
    IUnknown* GetNextConnection(POSITION& position) const;
    const CPtrArray* GetConnections();
    void CreateConnectionArray();
    int GetConnectionCount();

    virtual IConnectionPointContainer* GetContainer();
    virtual REFIID GetIID() = 0;
    virtual void OnAdvise(BOOL) {}
    virtual int GetMaxConnections() { return -1; }
    virtual HRESULT QuerySinkInterface(IUnknown* sink, void** result) { return sink->QueryInterface(GetIID(), result); }

    struct XConnPt : IConnectionPoint {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** result) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE GetConnectionInterface(IID* iid) override;
        HRESULT STDMETHODCALLTYPE GetConnectionPointContainer(IConnectionPointContainer** container) override;
        HRESULT STDMETHODCALLTYPE Advise(IUnknown* sink, DWORD* cookie) override;
        HRESULT STDMETHODCALLTYPE Unadvise(DWORD cookie) override;
        HRESULT STDMETHODCALLTYPE EnumConnections(IEnumConnections** result) override;

    private:
        CConnectionPoint& Point();
    };

protected:
    // The object that contains this connection point as a member.
    CCmdTarget* Owner() { return reinterpret_cast<CCmdTarget*>(reinterpret_cast<BYTE*>(this) - m_nOffset); }
    DWORD Add(IUnknown* sink);
    IUnknown* Remove(DWORD cookie);

    std::size_t m_nOffset = 0;
    IUnknown* m_pUnkFirstConnection = nullptr;
    CPtrArray* m_pConnections = nullptr;

public:
    XConnPt m_xConnPt;
};

namespace {

// A position is the cookie of the sink. The sink outside the array has a
// position of its own, because an array may come into being on the way.
const POSITION kFirstConnection = reinterpret_cast<POSITION>(static_cast<INT_PTR>(-1));
constexpr DWORD kFirstCookie = 1;

// The program always derives from the class; its constructor needs a complete
// one for the time until the constructor of the derived class runs.
class PlainConnectionPoint final : public CConnectionPoint {
    REFIID GetIID() override { return IID_NULL; }
};

CConnectionPoint* Self(void* object) { return static_cast<CConnectionPoint*>(object); }
const CConnectionPoint* Self(const void* object) { return static_cast<const CConnectionPoint*>(object); }
CConnectionPoint::XConnPt* Part(void* object) { return static_cast<CConnectionPoint::XConnPt*>(object); }

}  // namespace

CConnectionPoint::~CConnectionPoint() {
    // Release may call back; the position is taken before it.
    for (POSITION position = GetStartPosition(); position;) {
        if (IUnknown* sink = GetNextConnection(position)) sink->Release();
    }
    delete m_pConnections;
}

IConnectionPointContainer* CConnectionPoint::GetContainer() {
    void* container = nullptr;
    impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Owner(), &IID_IConnectionPointContainer, &container);
    return static_cast<IConnectionPointContainer*>(container);
}

POSITION CConnectionPoint::GetStartPosition() const {
    if (m_pUnkFirstConnection) return kFirstConnection;
    return m_pConnections && m_pConnections->GetSize() ? reinterpret_cast<POSITION>(static_cast<INT_PTR>(kFirstCookie))
                                                       : nullptr;
}

IUnknown* CConnectionPoint::GetNextConnection(POSITION& position) const {
    if (position == kFirstConnection || !m_pConnections) {
        const bool first = position == kFirstConnection;
        position = nullptr;
        return first ? m_pUnkFirstConnection : nullptr;
    }
    const INT_PTR index = reinterpret_cast<INT_PTR>(position) - kFirstCookie;
    const INT_PTR size = m_pConnections->GetSize();
    if (index < 0 || index >= size) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return nullptr;
    }
    position = index + 1 < size ? reinterpret_cast<POSITION>(index + 1 + kFirstCookie) : nullptr;
    return static_cast<IUnknown*>(m_pConnections->GetAt(index));
}

const CPtrArray* CConnectionPoint::GetConnections() {
    CreateConnectionArray();
    return m_pConnections;
}

void CConnectionPoint::CreateConnectionArray() {
    // A new array for each call, as in Microsoft's DLL, would lose the sinks.
    if (!m_pConnections) m_pConnections = new CPtrArray;
    if (!m_pUnkFirstConnection) return;
    m_pConnections->InsertAt(0, m_pUnkFirstConnection);
    m_pUnkFirstConnection = nullptr;
}

int CConnectionPoint::GetConnectionCount() {
    int count = 0;
    for (POSITION position = GetStartPosition(); position;) {
        if (GetNextConnection(position)) ++count;
    }
    return count;
}

DWORD CConnectionPoint::Add(IUnknown* sink) {
    if (!m_pUnkFirstConnection && !m_pConnections) {
        m_pUnkFirstConnection = sink;
        return kFirstCookie;
    }
    CreateConnectionArray();
    INT_PTR index = 0;
    while (index < m_pConnections->GetSize() && m_pConnections->GetAt(index)) ++index;
    m_pConnections->SetAtGrow(index, sink);
    return static_cast<DWORD>(index) + kFirstCookie;
}

IUnknown* CConnectionPoint::Remove(DWORD cookie) {
    IUnknown* sink = nullptr;
    if (m_pUnkFirstConnection) {
        if (cookie == kFirstCookie) {
            sink = m_pUnkFirstConnection;
            m_pUnkFirstConnection = nullptr;
        }
    } else if (m_pConnections && cookie >= kFirstCookie) {
        const INT_PTR index = static_cast<INT_PTR>(cookie) - kFirstCookie;
        if (index < m_pConnections->GetSize()) {
            sink = static_cast<IUnknown*>(m_pConnections->GetAt(index));
            m_pConnections->SetAt(index, nullptr);
        }
    }
    return sink;
}

CConnectionPoint& CConnectionPoint::XConnPt::Point() {
    return *reinterpret_cast<CConnectionPoint*>(reinterpret_cast<BYTE*>(this) - offsetof(PlainConnectionPoint, m_xConnPt));
}

HRESULT STDMETHODCALLTYPE CConnectionPoint::XConnPt::QueryInterface(REFIID iid, void** result) {
    if (!result) return E_POINTER;
    if (iid != IID_IUnknown && iid != IID_IConnectionPoint) {
        *result = nullptr;
        return E_NOINTERFACE;
    }
    *result = this;
    AddRef();
    return S_OK;
}

// The connection point lives as long as the object that contains it.
ULONG STDMETHODCALLTYPE CConnectionPoint::XConnPt::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Point().Owner());
}

ULONG STDMETHODCALLTYPE CConnectionPoint::XConnPt::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Point().Owner());
}

HRESULT STDMETHODCALLTYPE CConnectionPoint::XConnPt::GetConnectionInterface(IID* iid) {
    if (!iid) return E_POINTER;
    *iid = Point().GetIID();
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CConnectionPoint::XConnPt::GetConnectionPointContainer(IConnectionPointContainer** container) {
    if (!container) return E_POINTER;
    *container = Point().GetContainer();
    return *container ? S_OK : E_FAIL;
}

HRESULT STDMETHODCALLTYPE CConnectionPoint::XConnPt::Advise(IUnknown* sink, DWORD* cookie) {
    if (!sink || !cookie) return E_POINTER;
    CConnectionPoint& point = Point();
    // A limit that is lowered later does not count.
    const int limit = point.GetMaxConnections();
    if (point.GetConnectionCount() == limit) return CONNECT_E_ADVISELIMIT;

    IUnknown* connection = nullptr;
    const HRESULT result = point.QuerySinkInterface(sink, reinterpret_cast<void**>(&connection));
    if (FAILED(result)) return result;
    const DWORD added = point.Add(connection);
    point.OnAdvise(TRUE);
    *cookie = added;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CConnectionPoint::XConnPt::Unadvise(DWORD cookie) {
    CConnectionPoint& point = Point();
    IUnknown* sink = point.Remove(cookie);
    if (!sink) return CONNECT_E_NOCONNECTION;
    sink->Release();
    point.OnAdvise(FALSE);
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CConnectionPoint::XConnPt::EnumConnections(IEnumConnections** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    CConnectionPoint& point = Point();
    const openmfc::detail::CmdTargetModuleScope module(point.m_pModuleState);
    void* enumerator = OpenMfcCreateConnectionEnumerator();
    if (!enumerator) return E_OUTOFMEMORY;
    IEnumConnections* const connections = OpenMfcConnectionEnumeratorInterface(enumerator);
    try {
        for (POSITION position = point.GetStartPosition(); position;) {
            const DWORD cookie = position == kFirstConnection
                ? kFirstCookie : static_cast<DWORD>(reinterpret_cast<INT_PTR>(position));
            CONNECTDATA data = {point.GetNextConnection(position), cookie};
            if (data.pUnk) impl__AddConnection_CEnumConnections__QEAAXPEAUtagCONNECTDATA___Z(enumerator, &data);
        }
    } catch (CException* error) {
        error->Delete();
        connections->Release();
        return E_OUTOFMEMORY;
    }
    *result = connections;
    return S_OK;
}

// Symbol: ??0CConnectionPoint@@QEAA@XZ
extern "C" void* MS_ABI impl___0CConnectionPoint__QEAA_XZ(void* pThis) {
    return static_cast<CConnectionPoint*>(new (pThis) PlainConnectionPoint);
}

// Symbol: ??1CConnectionPoint@@UEAA@XZ
extern "C" void MS_ABI impl___1CConnectionPoint__UEAA_XZ(void* pThis) {
    Self(pThis)->CConnectionPoint::~CConnectionPoint();
}

// Symbol: ?CreateConnectionArray@CConnectionPoint@@QEAAXXZ
extern "C" void MS_ABI impl__CreateConnectionArray_CConnectionPoint__QEAAXXZ(void* pThis) {
    Self(pThis)->CreateConnectionArray();
}

// Symbol: ?GetConnectionCount@CConnectionPoint@@QEAAHXZ
extern "C" int MS_ABI impl__GetConnectionCount_CConnectionPoint__QEAAHXZ(void* pThis) {
    return Self(pThis)->GetConnectionCount();
}

// Symbol: ?GetConnections@CConnectionPoint@@QEAAPEBVCPtrArray@@XZ
extern "C" const void* MS_ABI impl__GetConnections_CConnectionPoint__QEAAPEBVCPtrArray__XZ(void* pThis) {
    return Self(pThis)->GetConnections();
}

// Symbol: ?GetContainer@CConnectionPoint@@UEAAPEAUIConnectionPointContainer@@XZ
extern "C" IConnectionPointContainer* MS_ABI impl__GetContainer_CConnectionPoint__UEAAPEAUIConnectionPointContainer__XZ(void* pThis) {
    return Self(pThis)->CConnectionPoint::GetContainer();
}

// Symbol: ?GetMaxConnections@CConnectionPoint@@UEAAHXZ
extern "C" int MS_ABI impl__GetMaxConnections_CConnectionPoint__UEAAHXZ(void* pThis) {
    return Self(pThis)->CConnectionPoint::GetMaxConnections();
}

// Symbol: ?GetNextConnection@CConnectionPoint@@QEBAPEAUIUnknown@@AEAPEAU__POSITION@@@Z
extern "C" void* MS_ABI impl__GetNextConnection_CConnectionPoint__QEBAPEAUIUnknown__AEAPEAU__POSITION___Z(
    const void* pThis, void** pPos) {
    return Self(pThis)->GetNextConnection(*reinterpret_cast<POSITION*>(pPos));
}

// Symbol: ?GetStartPosition@CConnectionPoint@@QEBAPEAU__POSITION@@XZ
extern "C" void* MS_ABI impl__GetStartPosition_CConnectionPoint__QEBAPEAU__POSITION__XZ(const void* pThis) {
    return Self(pThis)->GetStartPosition();
}

// Symbol: ?OnAdvise@CConnectionPoint@@UEAAXH@Z
extern "C" void MS_ABI impl__OnAdvise_CConnectionPoint__UEAAXH_Z(void* pThis, int bAdvise) {
    Self(pThis)->CConnectionPoint::OnAdvise(bAdvise);
}

// Symbol: ?QuerySinkInterface@CConnectionPoint@@UEAAJPEAUIUnknown@@PEAPEAX@Z
extern "C" long MS_ABI impl__QuerySinkInterface_CConnectionPoint__UEAAJPEAUIUnknown__PEAPEAX_Z(
    void* pThis, IUnknown* pUnkSink, void** ppInterface) {
    return Self(pThis)->CConnectionPoint::QuerySinkInterface(pUnkSink, ppInterface);
}

// Symbol: ?Advise@XConnPt@CConnectionPoint@@UEAAJPEAUIUnknown@@PEAK@Z
extern "C" long MS_ABI impl__Advise_XConnPt_CConnectionPoint__UEAAJPEAUIUnknown__PEAK_Z(
    void* pThis, IUnknown* pUnkSink, unsigned long* pdwCookie) {
    return Part(pThis)->CConnectionPoint::XConnPt::Advise(pUnkSink, pdwCookie);
}

// Symbol: ?EnumConnections@XConnPt@CConnectionPoint@@UEAAJPEAPEAUIEnumConnections@@@Z
extern "C" long MS_ABI impl__EnumConnections_XConnPt_CConnectionPoint__UEAAJPEAPEAUIEnumConnections___Z(
    void* self, IEnumConnections** out) {
    return Part(self)->CConnectionPoint::XConnPt::EnumConnections(out);
}

// Symbol: ?GetConnectionInterface@XConnPt@CConnectionPoint@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetConnectionInterface_XConnPt_CConnectionPoint__UEAAJPEAU_GUID___Z(
    void* pThis, GUID* pIID) {
    return Part(pThis)->CConnectionPoint::XConnPt::GetConnectionInterface(pIID);
}

// Symbol: ?GetConnectionPointContainer@XConnPt@CConnectionPoint@@UEAAJPEAPEAUIConnectionPointContainer@@@Z
extern "C" long MS_ABI impl__GetConnectionPointContainer_XConnPt_CConnectionPoint__UEAAJPEAPEAUIConnectionPointContainer___Z(
    void* pThis, IConnectionPointContainer** ppCPC) {
    return Part(pThis)->CConnectionPoint::XConnPt::GetConnectionPointContainer(ppCPC);
}

// Symbol: ?Unadvise@XConnPt@CConnectionPoint@@UEAAJK@Z
extern "C" long MS_ABI impl__Unadvise_XConnPt_CConnectionPoint__UEAAJK_Z(void* pThis, unsigned long dwCookie) {
    return Part(pThis)->CConnectionPoint::XConnPt::Unadvise(dwCookie);
}
