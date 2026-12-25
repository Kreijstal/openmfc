#include "dos.h"
DOS_IMPL
App app;
int main(){ Init(); Host h; SIZEL q={300,400}; CALL(h.obj->SetExtent(1,&q)); h.Attach(); auto*it=h.doc->GetEmbeddedItem(); P("%ld\n",it->m_sizeExtent.cx); q.cx=500; CALL(h.obj->SetExtent(1,&q)); P("%ld\n",it->m_sizeExtent.cx); CSize z(1,2); P("%d %ld\n",it->OnSetExtent(DVASPECT_CONTENT,z),it->m_sizeExtent.cx); auto*o=&Srv::last->m_xOleObject; q.cx=600; CALL(o->SetExtent(1,&q)); P("%ld\n",it->m_sizeExtent.cx); q.cx=700; CALL(it->GetOleObject()->SetExtent(1,&q)); P("%ld\n",it->m_sizeExtent.cx); q.cx=5; CALL(o->GetExtent(1,&q)); P("%ld\n",q.cx); CALL(o->SetExtent(4,&q)); CALL(o->SetExtent(1,nullptr));  DONE; }
