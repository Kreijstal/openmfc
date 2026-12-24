#include "img.h"
#include "res.h"
static void O(const char*n,I&a){ printf("%s: n%d ids%d inst%d off",n,a.GetCount(),(int)a.m_lstOrigResIds.GetCount(),(int)a.m_lstOrigResInstances.GetCount()); for(int i=1;i<5;i++)printf(" %d",a.GetResourceOffset(i)); printf(" map%d\n",(int)a.m_mapOrigResOffsets.GetCount()); }
int main(){ START I::MapToSysColor(0); Gp();
 Res r; r.Add(RT_BITMAP,MAKEINTRESOURCEW(1),Dib(Mk(8,1,24,0,3)));r.Add(RT_BITMAP,MAKEINTRESOURCEW(2),Dib(Mk(4,1,24,0,5))); r.Add(RT_BITMAP,MAKEINTRESOURCEW(3),Dib(Mk(12,1,24,0,7))); HMODULE m=r.Load();
 { I a; a.SetImageSize(CSize(4,1)); a.Load(1,m); a.Load(2,m,1); a.Load(3,m,1); O("load",a); a.OnSysColorChange(); O("sys",a); a.OnSysColorChange(); O("sys2",a); a.Load(2,m,1); O("+2",a); a.Load(1,m,1); O("+1",a); a.OnSysColorChange(); O("sys3",a); a.m_lstOrigResIds.AddTail(99); a.m_lstOrigResInstances.AddTail(m); a.m_lstOrigResIds.AddTail(1); a.m_lstOrigResInstances.AddTail(m); a.OnSysColorChange(); O("missing",a); a.SmoothResize(2); O("x2",a); a.OnSysColorChange(); O("x2 sys",a); a.m_mapOrigResOffsets.RemoveAll(); a.OnSysColorChange(); O("nomap",a); }
 { I a; a.SetImageSize(CSize(4,1)); a.Load(3,m,1); a.Load(2,m,1); O("two",a); I b; a.CopyTo(b); O("copy",b); a.OnSysColorChange(); O("sys",a); b.OnSysColorChange(); O("copy sys",b);}
 DONE }
