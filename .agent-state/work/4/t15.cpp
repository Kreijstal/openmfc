#include "tb.h"
static HRESULT Acc(TB&t,VARIANT v,BSTR*s){ __try{ return t.get_accName(v,s);}__except(1){return 0xdead;} }
int main(){ CFrameWnd*f=Init(); f->ShowWindow(SW_SHOW); TB t; t.CreateEx(f); t.SetWindowText(L"bar title"); UINT ids[]={100,ID_FILE_NEW,0,ID_FILE_PRINT,ID_INDICATOR_CAPS,104,105}; t.SetButtons(ids,7); t.SetButtonText(0,L"text"); t.SetButtonText(1,L"&New&&x\tCtrl+N"); t.SetButtonText(5,L""); t.SetButtonInfo(2,700,TBBS_SEPARATOR,50); CButton b; b.Create(L"b",WS_CHILD,CRect(0,0,9,9),&t,700);
 for(int txt=0;txt<2;++txt) for(int i=-1;i<9;++i){ VARIANT v; memset(&v,0,sizeof v); v.vt=VT_I4; v.lVal=i; BSTR s=0; t.Hook(); gLog=txt==0; HRESULT h=Acc(t,v,&s); gLog=false; printf("acc %d: %x '%ls'\n",i,h,s?s:L"(null)"); if(txt==0)t.SetButtonText(3,L"three"),t.SetButtonText(4,L"a\nb"); }
 for(VARTYPE vt:{VT_EMPTY,VT_I2,VT_DISPATCH,VT_R4}){ VARIANT v; memset(&v,0,sizeof v); v.vt=vt; v.lVal=1; BSTR s=(BSTR)1; HRESULT h=Acc(t,v,&s); printf("vt %d %x %d\n",vt,h,s==(BSTR)1); }
 { VARIANT v; memset(&v,0,sizeof v); v.vt=VT_I4; v.lVal=1; printf("null %x\n",Acc(t,v,0)); }
 END; }
