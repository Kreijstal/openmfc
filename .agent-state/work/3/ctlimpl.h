const IID EVID = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x01}};
const IID PRID = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x02}};
const CLSID CTID = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x03}};
const CLSID PG1 = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x04}}, PG2 = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x05}};
IMPLEMENT_DYNCREATE(Ctl, COleControl)
BEGIN_DISPATCH_MAP(Ctl, COleControl)
    DISP_PROPERTY_EX_ID(Ctl, "Val", 1, Ctl::GetVal, Ctl::SetVal, VT_I4)
    DISP_STOCKPROP_APPEARANCE() DISP_STOCKPROP_BACKCOLOR() DISP_STOCKPROP_BORDERSTYLE() DISP_STOCKPROP_CAPTION() DISP_STOCKPROP_ENABLED() DISP_STOCKPROP_FONT() DISP_STOCKPROP_FORECOLOR() DISP_PROPERTY_STOCK(COleControl, "hWnd", DISPID_HWND, COleControl::GetHwnd, COleControl::SetNotSupported, VT_HANDLE) DISP_STOCKPROP_TEXT() DISP_PROPERTY_STOCK(COleControl, "ReadyState", DISPID_READYSTATE, COleControl::GetReadyState, COleControl::SetNotSupported, VT_I4) DISP_STOCKFUNC_REFRESH() DISP_STOCKFUNC_DOCLICK()
END_DISPATCH_MAP()
BEGIN_EVENT_MAP(Ctl, COleControl)
    EVENT_CUSTOM_ID("Custom", 7, FireCustom, VTS_I4)
    EVENT_STOCK_CLICK() EVENT_STOCK_DBLCLICK() EVENT_STOCK_KEYDOWN() EVENT_STOCK_KEYPRESS() EVENT_STOCK_KEYUP() EVENT_STOCK_MOUSEDOWN() EVENT_STOCK_MOUSEMOVE() EVENT_STOCK_MOUSEUP() EVENT_STOCK_ERROREVENT() EVENT_STOCK_READYSTATECHANGE()
END_EVENT_MAP()
BEGIN_MESSAGE_MAP(Ctl, COleControl)
END_MESSAGE_MAP()
static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* p) { printf("CRASH %lx\n", p->ExceptionRecord->ExceptionCode); return EXCEPTION_EXECUTE_HANDLER; }
template <class F> void CrashInner(F& f) { __try { f(); } __except (CrashFilter(GetExceptionInformation())) {} }
template <class F> void Crash(const char* n, F f) { Log("- %s", n); CrashInner(f); }
CWinApp theApp;
struct T { static void Run(); template <class D> static D* Mk() { auto* e = new D; ((Ctl*)e)->InitStockPropMask(); SHOW(((Ctl*)e)->GetStockPropMask()); return e; } };
static LONG WINAPI Last(EXCEPTION_POINTERS* p) { printf("DIED %lx\n", p->ExceptionRecord->ExceptionCode); ::TerminateProcess(::GetCurrentProcess(), 9); return 0; }
int main() { setvbuf(stdout, nullptr, _IONBF, 0); SetUnhandledExceptionFilter(Last); AfxWinInit(::GetModuleHandleW(nullptr), nullptr, L"", 0); AfxOleInit(); AfxEnableControlContainer(); T::Run(); printf("done\n"); ::TerminateProcess(::GetCurrentProcess(), 0); }
