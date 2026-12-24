#include "dock.h"
int main(){ setvbuf(stdout,0,_IONBF,0); CRuntimeClass*c=RUNTIME_CLASS(CMultiPaneFrameWnd); printf("%s %d %x base %s create %d init %d\n",c->m_lpszClassName,c->m_nObjectSize,c->m_wSchema,c->m_pfnGetBaseClass()->m_lpszClassName,c->m_pfnCreateObject!=0,c->m_pClassInit!=0); Done(); }
