#include "fs.h"
int main(){ Start(); 
 { Fs a; P("default style %x w %d id %d",a.m_dwStyle,a.m_iWidth,a.m_nID); a.Dump(); } 
 { Fs a(5,3); P("ctor style %x w %d id %d im %d",a.m_dwStyle,a.m_iWidth,a.m_nID,a.GetImage()); a.Dump(); 
   for(int log: {0,96,120,72,-96}) { a.m_nLogVert=log; printf("log %d:",log); for(int t: {0,1,5,9,10,11,19,20,21,100,115,119,199,200,201,205,209,210,211,215,219,229,230,240,1440,32767,32768,65535,100000,2147483647,-1,-10,-200,-210,-205,(int)0x80000000}) printf(" %d='%ls'",t,(LPCTSTR)a.TwipsToPointString(t)); puts(""); }
 }
 { Fs a(5,3); on=true; for(int log: {0,96,72,120}) { a.m_nLogVert=log; for(int n: {0,8,13,10,-12,8,100,13}) { P("insert log %d n %d",log,n); a.InsertSize(n); } a.Dump(); } on=false; }
 { Fs a(5,3); a.m_nLogVert=96; on=true; for(int t: {0,200,210,205,-200,1}) { P("SetTwipSize %d",t); a.SetTwipSize(t); a.Dump(); } a.InsertSize(200); a.InsertSize(240); a.SetTwipSize(240); a.Dump(); a.SetTwipSize(200); a.Dump(); a.SetTwipSize(300); a.Dump(); on=false; }
 for(auto s: {L"",L"10",L"10.5",L"10,5",L"abc",L" 12",L"12 ",L"12x",L"x12",L"-10",L"+10",L"1e2",L"10.04",L"10.05",L"10.06",L"10.24",L"10.26",L"10.55",L".5",L"0",L"0.04",L"99999999",L"1638",L"1639",L"107374182",L"107374183",L"1e300",L"nan",L"10.5.5",L"\t9",L"0x10",L"\xff11\xff12",L"10.95",L"10.99",L"8.333"}) { Fs a(5,3); a.m_nLogVert=96; a.SetText(s); printf("'%ls' -> %d; ",s,a.GetTwipSize()); a.m_strEdit=s; printf("m_strEdit %d\n",a.GetTwipSize()); }
 { Fs a(5,3); a.m_nLogVert=96; a.InsertSize(200); a.InsertSize(240); a.AddItem(L"33",7); a.AddItem(L"text",0); a.m_iSelIndex=-1; for(int i=-1;i<4;++i){ if(i>=0) a.SelectItem(i,FALSE); a.Dump(); } a.m_strEdit=L"44"; a.Dump(); }
 Stop(); }
