#include "occ.h"
CWinApp app;
struct W:CWnd{ static const AFX_MSGMAP*m(){return GetThisMessageMap();} };
int main(){ setvbuf(stdout,nullptr,_IONBF,0); for(auto*e=W::m()->lpEntries;e->nSig||e->nMessage;e++) printf("%x %x %u %u sig %llu\n",e->nMessage,e->nCode,e->nID,e->nLastID,(ULONGLONG)e->nSig); END; }
