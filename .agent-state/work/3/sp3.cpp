#include "sp.h"
App app; __declspec(noinline) void Fill(){ volatile BYTE q[20000]; for(auto&b:q) b=0; }
int main(){ Start(); CMemFile f; { CArchive ar(&f,CArchive::store); Sp a; a.SetRange(11,222); a.Serialize(ar);} for(int cut: {0,3,3}) { f.SetLength(f.GetLength()-cut); f.SeekToBegin(); Fill(); Sp c; int r=0; try { CArchive ar(&f,CArchive::load); c.Serialize(ar); r=1; } catch(CArchiveException*e){ r=100+e->m_cause; e->Delete(); } catch(COleException*e){ r=999; } P("%d min %d max %d",r,c.m_nMin,c.m_nMax); } Stop(); }
