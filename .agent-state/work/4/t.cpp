#include "pch.h"
App app;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); try{ Frame f; P("ctor\n"); P("%d\n",f.Make()); }catch(CException*e){ P("%s\n",e->GetRuntimeClass()->m_lpszClassName);} catch(...){P("other\n");} END; }
