#pragma once

#include "openmfc/afxole.h"
#include "openmfc/afxstat_.h"

class IControlSiteFactory {
public:
    virtual ~IControlSiteFactory() = default;
    virtual COleControlSite* CreateSite(COleControlContainer*, const CControlCreationInfo&) = 0;
};

class CControlSiteFactoryMgr : public CNoTrackObject {
public:
    CControlSiteFactoryMgr();
    ~CControlSiteFactoryMgr() override;
    BOOL RegisterSiteFactory(IControlSiteFactory* factory);
    BOOL UnregisterSiteFactory(IControlSiteFactory* factory);
    COleControlSite* CreateSite(COleControlContainer*, const CControlCreationInfo&);

    CPtrList m_lstFactory;
    IControlSiteFactory* m_pOleControlSiteDefaultFactory;
};

namespace openmfc::detail {
CControlSiteFactoryMgr& ControlSiteFactories();
}
