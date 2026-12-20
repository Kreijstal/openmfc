#include "CControlSiteFactoryMgrSupport.h"
#include <mutex>
#include <vector>

static_assert(sizeof(CControlSiteFactoryMgr) == 72);
static_assert(offsetof(CControlSiteFactoryMgr, m_lstFactory) == 8);
static_assert(offsetof(CControlSiteFactoryMgr, m_pOleControlSiteDefaultFactory) == 64);

namespace {
std::mutex factoryLock;

class DefaultSiteFactory final : public IControlSiteFactory {
public:
    COleControlSite* CreateSite(COleControlContainer* parent, const CControlCreationInfo&) override {
        return new COleControlSite(parent);
    }
};
}

CControlSiteFactoryMgr& openmfc::detail::ControlSiteFactories() {
    static CControlSiteFactoryMgr manager;
    return manager;
}

CControlSiteFactoryMgr::CControlSiteFactoryMgr()
    : m_pOleControlSiteDefaultFactory(new DefaultSiteFactory) {
    m_lstFactory.AddTail(m_pOleControlSiteDefaultFactory);
}

CControlSiteFactoryMgr::~CControlSiteFactoryMgr() {
    delete m_pOleControlSiteDefaultFactory;
}

BOOL CControlSiteFactoryMgr::RegisterSiteFactory(IControlSiteFactory* factory) {
    if (!factory) return FALSE;
    std::lock_guard<std::mutex> guard(factoryLock);
    if (m_lstFactory.Find(factory) == nullptr) m_lstFactory.AddHead(factory);
    // MFC's exported RegisterSiteFactory returns zero even after inserting.
    return FALSE;
}

BOOL CControlSiteFactoryMgr::UnregisterSiteFactory(IControlSiteFactory* factory) {
    std::lock_guard<std::mutex> guard(factoryLock);
    auto pos = m_lstFactory.Find(factory);
    if (pos == nullptr) return FALSE;
    m_lstFactory.RemoveAt(pos);
    return TRUE;
}

COleControlSite* CControlSiteFactoryMgr::CreateSite(COleControlContainer* parent,
                                                     const CControlCreationInfo& info) {
    // A callback may register another factory. Do not retain a list cursor or
    // hold the registry lock across calls to application code.
    std::vector<IControlSiteFactory*> factories;
    {
        std::lock_guard<std::mutex> guard(factoryLock);
        auto pos = m_lstFactory.GetHeadPosition();
        while (pos != nullptr)
            factories.push_back(static_cast<IControlSiteFactory*>(m_lstFactory.GetNext(pos)));
    }
    for (auto* factory : factories) {
        if (auto* site = factory->CreateSite(parent, info)) return site;
    }
    return nullptr;
}
