#include "detail/CControlSiteFactoryMgrSupport.h"
#include <new>

extern "C" CControlSiteFactoryMgr* AFXAPI impl___0CControlSiteFactoryMgr__QEAA_XZ(void* storage) {
    return ::new(storage) CControlSiteFactoryMgr;
}
extern "C" void AFXAPI impl___1CControlSiteFactoryMgr__UEAA_XZ(CControlSiteFactoryMgr* self) {
    self->CControlSiteFactoryMgr::~CControlSiteFactoryMgr();
}
extern "C" BOOL AFXAPI impl__RegisterSiteFactory_CControlSiteFactoryMgr__QEAAHPEAVIControlSiteFactory___Z(
    CControlSiteFactoryMgr* self, IControlSiteFactory* factory) {
    return self->RegisterSiteFactory(factory);
}
extern "C" BOOL AFXAPI impl__UnregisterSiteFactory_CControlSiteFactoryMgr__QEAAHPEAVIControlSiteFactory___Z(
    CControlSiteFactoryMgr* self, IControlSiteFactory* factory) {
    return self->UnregisterSiteFactory(factory);
}
extern "C" COleControlSite* AFXAPI impl__CreateSite_CControlSiteFactoryMgr__QEAAPEAVCOleControlSite__PEAVCOleControlContainer__AEBVCControlCreationInfo___Z(
    CControlSiteFactoryMgr* self, COleControlContainer* parent, const CControlCreationInfo& info) {
    return self->CreateSite(parent, info);
}
