#include "dos.h"
DOS_IMPL
App app;
struct SI : COleServerItem { SI(COleServerDoc*d):COleServerItem(d,TRUE){} BOOL OnDraw(CDC*,CSize&) override { return TRUE; } void OnShow() override { T("OnShow"); } void OnOpen() override { T("OnOpen"); } void OnHide() override { T("OnHide"); } int thr=0; void OnDoVerb(LONG v) override { T("OnDoVerb %ld",v); if(thr&&v) AfxThrowOleException(thr); COleServerItem::OnDoVerb(v); } };
int main(){ Init(); Host h; h.Attach(); auto*it=new SI(h.doc); it->ExternalAddRef(); it->m_dwRef++; auto*o=it->GetOleObject(); 
 for(int a:{1,2,4,8}){ CSize z(100,200); P("ext %d ->%d size %ld %ld\n",a,it->OnSetExtent((DVASPECT)a,z),it->m_sizeExtent.cx,it->m_sizeExtent.cy); SIZEL q={300,400}; CALL(o->SetExtent(a,&q)); P(" %ld %ld\n",it->m_sizeExtent.cx,it->m_sizeExtent.cy); }
 COleDataSource ds; COleDataObject dob; IDataObject*dt=(IDataObject*)ds.GetInterface(&IID_IDataObject); try{ P("init %d\n",it->OnInitFromData(nullptr,TRUE)); }catch(CException*e){ P("threw %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } CALL(o->InitFromData(dt,TRUE,0)); CALL(o->InitFromData(nullptr,FALSE,0)); CALL(h.obj->InitFromData(dt,TRUE,0));
 for(LONG v:{0L,1L,2L,3L,7L,-7L}) CALL(o->DoVerb(v,nullptr,nullptr,0,nullptr,nullptr)); for(int t:{(int)E_NOTIMPL,(int)OLEOBJ_S_INVALIDVERB,(int)E_FAIL,(int)OLEOBJ_E_INVALIDVERB}){ it->thr=t; P("throws %x\n",t); for(LONG v:{3L,-9L,1L}) CALL(o->DoVerb(v,nullptr,nullptr,0,nullptr,nullptr)); }
 P("clip\n"); IDataObject*d=0; CALL(o->GetClipboardData(0,&d)); if(d){ CComPtr<IEnumFORMATETC> e; d->EnumFormatEtc(DATADIR_GET,&e); FORMATETC f; while(e&&e->Next(1,&f,0)==S_OK){ wchar_t n[80]=L"?"; GetClipboardFormatNameW(f.cfFormat,n,80); P(" %S %lu\n",n,f.tymed);} d->Release(); } P("linked %d link %d\n",it->IsLinkedItem(),0); STGMEDIUM m={}; P("getlink %d\n",it->GetLinkSourceData(&m));
 DONE; }
