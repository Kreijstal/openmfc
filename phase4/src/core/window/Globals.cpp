// Globals — OpenMFC implementation.
// Sources: wincore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/WincoreSupport.h"
extern "C" void MS_ABI impl__AfxWinTerm__YAXXZ();

// Symbol: ?AfxWinMain@@YAHPEAUHINSTANCE__@@0PEA_WH@Z
// Ordinal: 2374
extern "C" int MS_ABI impl__AfxWinMain__YAHPEAUHINSTANCE____0PEA_WH_Z(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    wchar_t* lpCmdLine,
    int nCmdShow)
{
    CWinThread* thread = AfxGetThread();
    CWinApp* app = AfxGetApp();
    if (!thread) thread = app;
    int result = -1;
    if (thread && AfxWinInit(hInstance, hPrevInstance, lpCmdLine, nCmdShow) &&
        (!app || app->InitApplication())) {
        if (thread->InitInstance()) {
            result = thread->Run();
        } else {
            if (thread->m_pMainWnd) thread->m_pMainWnd->DestroyWindow();
            result = thread->ExitInstance();
        }
    }
    impl__AfxWinTerm__YAXXZ();
    return result;
}
