#include "dos.h"
DOS_IMPL
App app;
void Hexs(IStream*s){ STATSTG t; s->Stat(&t,STATFLAG_NONAME); LARGE_INTEGER z={}; ULARGE_INTEGER pos; s->Seek(z,1,&pos); s->Seek(z,0,0); BYTE b[64]; ULONG n=0; s->Read(b,64,&n); P(" size %llu pos %llu: ",t.cbSize.QuadPart,pos.QuadPart); for(ULONG i=0;i<n;i++)P("%02x",b[i]); P("\n"); }
void Cmds(IOleCommandTarget*ct,const GUID*g,std::vector<ULONG> ids,DWORD text,DWORD preset=0){ std::vector<OLECMD> c; for(ULONG i:ids) c.push_back({i,preset}); BYTE raw[200]; memset(raw,0,200); OLECMDTEXT*t=(OLECMDTEXT*)raw; t->cmdtextf=text; t->cwBuf=20; t->cwActual=77; wcscpy(t->rgwz,L"init"); CALL(ct->QueryStatus(g,(ULONG)c.size(),c.data(),text==99?nullptr:t)); for(auto&x:c) P(" %lu:%lx",x.cmdID,x.cmdf); if(text!=99)P(" text %lu %lu '%S'",t->cmdtextf,t->cwActual,t->rgwz); P("\n"); }
int main(){ Init(); Host h; h.Attach(); auto*ct=h.ct.p; std::vector<ULONG> all={1,2,3,4,5,6,7,0};
 CALL(h.ov->SetInPlaceSite(&h.ip)); g_quiet=true; h.ov->UIActivate(TRUE); g_quiet=false; IPF::logCmd=true;
 P("-- groups\n"); Cmds(ct,&kGroup,all,99); Cmds(ct,&kGroup,all,99,0xffff); Cmds(ct,&kGroup2,{1,2},99); Cmds(ct,&kGroup2,{1,2},1,0xffff); IPF::logCmd=false; Cmds(ct,nullptr,{OLECMDID_OPEN,OLECMDID_NEW,OLECMDID_SAVE,OLECMDID_COPY,OLECMDID_PRINT,OLECMDID_PRINTPREVIEW,OLECMDID_STOP,OLECMDID_PASTE,0,999,OLECMDID_UPDATECOMMANDS},99); Cmds(ct,&GUID_NULL,{OLECMDID_COPY},99); Cmds(ct,&IID_IUnknown,{1},99);
 for(DWORD t:{0,1,2,3}) for(ULONG id:{1,2,3,4,5,6}) Cmds(ct,&kGroup,{id},t); Cmds(ct,&kGroup,{2,4},1); Cmds(ct,&kGroup,{4,2},1); Cmds(ct,&kGroup,{6,2},1); Cmds(ct,&kGroup,{2,6},1);
 { BYTE raw[60]; memset(raw,0xcc,60); OLECMDTEXT*t=(OLECMDTEXT*)raw; t->cmdtextf=1; for(ULONG n:{13,14}){ memset(t->rgwz,0xcc,20*2); t->cwBuf=n; t->cwActual=55; OLECMD c={2,0}; CALL(ct->QueryStatus(&kGroup,1,&c,t)); P(" n%lu act %lu ",n,t->cwActual); for(int i=0;i<15;i++)P("%04x ",t->rgwz[i]); P("\n"); } }
 P("-- exec\n"); IPF::logCmd=true; for(ULONG id:{1,2,3,4,5,6,7}) CALL(ct->Exec(&kGroup,id,0,nullptr,nullptr)); IPF::logCmd=false; for(ULONG id:{(ULONG)OLECMDID_COPY,(ULONG)OLECMDID_PRINT,(ULONG)OLECMDID_STOP,(ULONG)OLECMDID_NEW,(ULONG)OLECMDID_PRINTPREVIEW,0ul,999ul}) CALL(ct->Exec(nullptr,id,0,nullptr,nullptr)); CALL(ct->Exec(&kGroup2,1,0,nullptr,nullptr)); CALL(ct->Exec(&GUID_NULL,OLECMDID_COPY,0,nullptr,nullptr));
 for(DWORD opt:{0,1,2,3,4,0x10003}) for(ULONG id:{1,3,6}){ VARIANT vi,vo; VariantInit(&vi); VariantInit(&vo); P("opt %lx id %lu ",opt,id); CALL(ct->Exec(&kGroup,id,opt,&vi,&vo)); P("vt %d\n",vo.vt); } CALL(ct->Exec(&kGroup2,1,OLECMDEXECOPT_SHOWHELP,nullptr,nullptr));
 for(HRESULT ex:{(HRESULT)OLECMDERR_E_NOTSUPPORTED,S_OK}){ h.doc->exec=ex; CALL(ct->Exec(&kGroup,1,0,nullptr,nullptr)); CALL(Srv::last->OnExecOleCmd(&kGroup,1,0,nullptr,nullptr)); } h.doc->exec=E_NOTIMPL; CALL(Srv::last->OnExecOleCmd(&kGroup,1,0,nullptr,nullptr));
 P("-- hidden\n"); h.ov->UIActivate(FALSE); Cmds(ct,&kGroup,{1,2},99); CALL(ct->Exec(&kGroup,1,0,nullptr,nullptr));
 DONE; }
