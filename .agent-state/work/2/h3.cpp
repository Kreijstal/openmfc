#include "od.h"
struct A : AppT { BOOL InitInstance() override { printf("init %d\n", AfxOleGetUserCtrl()); CCommandLineInfo c; c.m_nShellCommand = CCommandLineInfo::FileNothing; ProcessShellCommand(c); printf("shell %d\n", AfxOleGetUserCtrl()); return TRUE; } } app;
int main() { printf("before %d\n", AfxOleGetUserCtrl()); Start(app); printf("start %d\n", AfxOleGetUserCtrl()); app.InitApplication(); app.InitInstance(); { auto* d = new DocT<COleDocument>; d->OnNewDocument(); printf("doc %d\n", AfxOleGetUserCtrl()); delete d; } printf("end %d\n", AfxOleGetUserCtrl()); Stop(); }
