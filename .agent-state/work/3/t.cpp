#include "sp.h"
App app; struct E2: CMFCToolBarEditBoxButton { E2(){} };
const char* step="";
void Load(const char*n,CMemFile&f){ { f.SeekToBegin(); static BYTE z[99]; int k=f.Read(z,99); for(int i=0;i<k;++i) printf("%02x",z[i]); puts(""); } f.SeekToBegin(); try { step="ar"; CArchive ar(&f,CArchive::load); step="ctor"; E2 s; step="ser"; s.Serialize(ar); step="read"; P("%s ok",n); } catch(CException*e){ P("%s exc at %s %s",n,step,e->GetRuntimeClass()->m_lpszClassName); if(e->IsKindOf(RUNTIME_CLASS(COleException))) P(" sc %x",((COleException*)e)->m_sc);  if(e->IsKindOf(RUNTIME_CLASS(CFileException))) P(" file");} }
int main(){ Start(); { CMemFile f; { CArchive ar(&f,CArchive::store); E2 a; a.Serialize(ar);} Load("plain",f); BYTE q[500]; f.SeekToBegin(); f.Read(q,52); Load("read52",f); f.SeekToBegin(); f.Read(q,60); Load("read60",f); Load("again",f); }
 for(int id: {0,1,7,8}) for(int im: {-1,0,2}) { CMemFile f; { CArchive ar(&f,CArchive::store); E2 a; a.m_nID=id; a.SetImage(im); a.Serialize(ar);} char b[30]; sprintf(b,"id %d im %d",id,im); Load(b,f); } Stop(); }
