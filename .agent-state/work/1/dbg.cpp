#include "occ.h"
CWinApp app;
int main(){ setvbuf(stdout,nullptr,_IONBF,0); printf("oi %lx\n",OleInitialize(0)); RegAll(); AfxEnableControlContainer(); { CComPtr<IUnknown> u; printf("cci %lx %ls\n",CoCreateInstance(Cls(0),0,CLSCTX_INPROC_SERVER|CLSCTX_LOCAL_SERVER,IID_IUnknown,(void**)&u),ClsName(0)); }
 CWnd f; f.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_OVERLAPPEDWINDOW,0,0,300,300,0,0); CWnd c; printf("cc %d\n",c.CreateControl(Cls(0),L"cap",WS_CHILD|WS_VISIBLE,CRect(0,0,50,50),&f,5)); printf("err %lu\n",GetLastError()); END; }
