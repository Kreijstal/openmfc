#include "ctl.h"
#include "ctlimpl.h"
void T::Run() {
    for (int f : {0, 0xff}) { void* p = malloc(sizeof(Ctl) + 64); memset(p, f, sizeof(Ctl) + 64); auto* c = new (p) Ctl; Log("fill %x", f); c->Show(); c->Props(); SHOW(c->m_bFinalReleaseCalled); Log("uia%d def%d adv%d dps%d dv%d dc%d cs%d oah%d dah%d sfs%d ds%d frame%u rcB %s", c->m_pUIActiveInfo != nullptr, c->m_pDefIUnknown != nullptr, c->m_pAdviseInfo != nullptr, c->m_pDefIPersistStorage != nullptr, c->m_pDefIViewObject != nullptr, c->m_pDefIOleCache != nullptr, c->m_pClientSite != nullptr, c->m_pOleAdviseHolder != nullptr, c->m_pDataAdviseHolder != nullptr, c->m_pSimpleFrameSite != nullptr, c->m_pDataSource != nullptr, c->m_frameInfo.cb, RS(&c->m_rcBounds)); 
      Log("track %u %u amb%d ip%d", c->m_nIDTracking, c->m_nIDLastMessage, c->m_ambientDispDriver.m_lpDispatch != nullptr, c->m_pReflect != nullptr); c->InternalRelease(); }
}
