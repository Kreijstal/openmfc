#include "ctl.h"
#include "ctlimpl.h"
void T::Run() { for (int fill : {0, 1, 0xff, 0x5a}) { void* m[6]; for (auto& x : m) { x = ::operator new(sizeof(Ctl)); memset(x, fill, sizeof(Ctl)); } for (auto& x : m) ::operator delete(x); auto* c = new Ctl; Log("fill %x same%d count%x", fill, (void*)c == m[5] || (void*)c == m[0], c->m_bCountOnAmbients); c->Show(); c->Props(); Log("m %d %d %d", c->m_bFinalReleaseCalled, c->m_cEventsFrozen, c->m_bCountOnAmbients); void* q = ::operator new(sizeof(Ctl)); memset(q, fill, sizeof(Ctl)); auto* d = new (q) Ctl; d->Show("placed"); d->Props(); } }
