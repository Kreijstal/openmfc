#include "common.h"
App app;
int main(){ Start(); try { P("a"); Frame*f=new Frame; P("b"); P("%d",f->Create(0,L"x",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400))); } catch(CException*e){ P("exc %s",e->GetRuntimeClass()->m_lpszClassName);} Stop(); }
