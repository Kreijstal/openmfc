#include "mf.h"
#include <vector>
int main(int c,char**v){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 // which escapes go to the attribute DC
 for(int rev=0;rev<2;++rev){ HDC out=CreateMetaFile(0), at=CreateMetaFile(0); M m; m.Attach(out); m.SetAttribDC(at); for(int e=-3;e<5000;++e){ int q[64]={}; m.Escape(e,4,(LPCSTR)q,q);} m.Detach(); std::vector<int> a,o;
  static std::vector<int>*cur; auto cb=[](HDC,HANDLETABLE*,METARECORD*r,int,LPARAM)->int{ if(r->rdFunction==META_ESCAPE)cur->push_back((short)r->rdParm[0]); return 1;};
  cur=&a; HMETAFILE f=CloseMetaFile(at); EnumMetaFile(0,f,(MFENUMPROC)+cb,0); cur=&o; f=CloseMetaFile(out); EnumMetaFile(0,f,(MFENUMPROC)+cb,0); printf("attr %zu:",a.size()); for(int e:a)printf(" %d",e); puts(""); std::vector<char> in(5100); for(int e:o)in[e+3]=1; printf("not out:"); for(int e=-3;e<5000;++e)if(!in[e+3])printf(" %d",e); puts(""); }
 // SetAttribDC and ReleaseAttribDC, protected
 { M m; m.Create(); V(m.SetOutputDC(0)); P(m.m_hDC!=0); V(m.ReleaseOutputDC()); P(m.m_hDC!=0); HDC a=CreateCompatibleDC(0); CFont f; f.CreateFontW(20,0,0,0,400,0,0,0,0,0,0,0,0,L"Arial"); m.SelectObject(&f); m.SetTextColor(255); m.SetMapMode(MM_LOMETRIC); m.SetAttribDC(a); State("a",a); P(GetCurrentObject(a,OBJ_FONT)==f.m_hObject); V(m.ReleaseAttribDC()); P(m.m_hAttribDC); V(m.SetAttribDC((HDC)1234)); P(m.m_hAttribDC); V(m.SetAttribDC(0)); P(m.m_hAttribDC); V(m.SetAttribDC(m.m_hDC));P(m.m_hAttribDC==m.m_hDC); CRect c(1,1,2,2); P(m.GetClipBox(c)); P(m.PtVisible(0,0)); DumpW(m.Close()); P(m.m_hAttribDC); DeleteDC(a);}
 // ScaleViewport and co with same dc
 { M m; m.Create(); m.SetAttribDC(m.m_hDC); PT(m.SetViewportOrg(3,4)); SZ(m.SetViewportExt(3,4)); PT(m.OffsetViewportOrg(3,4)); SZ(m.ScaleViewportExt(1,2,3,4)); P(m.TextOut(1,2,L"abc",3)); DumpW(m.Close()); }
 // destruction
 for(int k=0;k<6;++k){ HDC h; HDC a=CreateCompatibleDC(0); wchar_t n[]=L"tmpx0.mf"; n[4]+=k; DeleteFileW(n); { M m; bool ok= k<2? m.Create(k?n:0) : k<4? m.CreateEnhanced(0,k&1?n:0,0,L"a\0b\0") : m.Attach(k==4?CreateCompatibleDC(0):CreateICW(L"DISPLAY",0,0,0)); h=m.m_hDC; m.SetAttribDC(a); printf("k%d ok %d type %lu file %d\n",k,ok,GetObjectType(h),GetFileAttributesW(n)!=INVALID_FILE_ATTRIBUTES); m.TextOut(1,1,L"x",1);} printf(" after type %lu attr %lu file %d map %d\n",GetObjectType(h),GetObjectType(a),GetFileAttributesW(n)!=INVALID_FILE_ATTRIBUTES, 0); WIN32_FILE_ATTRIBUTE_DATA d={}; GetFileAttributesExW(n,GetFileExInfoStandard,&d); printf(" size %lu\n",d.nFileSizeLow); DeleteFileW(n); }
 { M m; m.Create(); P(m.Create()); P(m.CreateEnhanced(0,0,0,0)); } { M m; P(m.Create(L"/nodir/x/y.wmf")); P(m.CreateEnhanced(0,L"q:\\nodir\\x\\y.emf",0,0)); P(m.m_hDC); }
 { M* m=new M; m->CreateEnhanced(0,0,CRect(0,0,1000,1000),0); HDC h=m->m_hDC; P(CDC::FromHandle(h)==m); HENHMETAFILE e=m->CloseEnhanced(); P(e!=0); P(m->m_hDC); P(CDC::FromHandle(h)==m); DeleteEnhMetaFile(e); P(m->CloseEnhanced()); P(m->Close()); m->Create(); P(m->CloseEnhanced()); delete m; }
 { M m; m.CreateEnhanced(0,0,0,0); P(m.Close()); P(m.m_hDC); }
 // CP adjustment
 { HDC a=CreateCompatibleDC(0); M m; m.Create(); m.SetAttribDC(a); for(int k=0;k<32;++k){ SetTextAlign(a,k); MoveToEx(a,100,100,0); m.AdjustCP(7); POINT p; GetCurrentPositionEx(a,&p); m.AdjustCP(-3); POINT q; GetCurrentPositionEx(a,&q); printf("al %x %ld,%ld %ld,%ld\n",k,p.x,p.y,q.x,q.y);} 
   CPen pen; }
 END; }
