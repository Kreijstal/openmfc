#include "detail/OleDataBinding.h"
#include "detail/OleStorage.h"

namespace {
constexpr DISPID DataSourceProperty = static_cast<DISPID>(0x80010001);
struct __declspec(uuid("9BFBBC00-EFF1-101A-84ED-00AA00341D07")) BoundObject : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE OnSourceChanged(DISPID id, BOOL bound, BOOL* transfers) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsDirty(DISPID id) = 0;
};
}

CDataBoundProperty::CDataBoundProperty(CDataBoundProperty* next, DISPID id, WORD sourceID)
    : m_ctlid(sourceID), m_dispid(id), m_pNext(next) {
}

IUnknown* CDataBoundProperty::GetCursor() {
    if (!m_pDSCSite) return nullptr;
    m_pDSCSite->EnableDSC();
    auto* source = m_pDSCSite->m_pDataSourceControl;
    return source ? source->GetCursor() : nullptr;
}

CDataBoundProperty* CDataBoundProperty::GetNext() {
    return m_pNext;
}

void CDataBoundProperty::Notify() {
    if (m_dispid == DataSourceProperty || !m_pClientSite) return;
    if (!m_pClientSite->m_pObject) AfxThrowInvalidArgException();
    using namespace openmfc::detail::storage;
    auto bound = Query<BoundObject>(m_pClientSite->m_pObject);
    if (bound) {
        bound->OnSourceChanged(m_dispid, m_pDSCSite != nullptr, &m_bOwnXferOut);
    } else if (Owner<IUnknown> cursor{GetCursor()}) {
        // VT_MFCFORCEPUTREF supplies the object itself, bypassing its default property.
        m_pClientSite->SetProperty(m_dispid, VT_UNKNOWN | 0x8000, cursor.get());
    }
}

void CDataBoundProperty::RemoveSource() {
    m_pDSCSite = nullptr;
    Notify();
}

void CDataBoundProperty::SetClientSite(COleControlSite* site) {
    m_pClientSite = site;
}

void CDataBoundProperty::SetDSCSite(COleControlSite* site) {
    if (m_pDSCSite == site) return;
    m_pDSCSite = site;
    Notify();
}
