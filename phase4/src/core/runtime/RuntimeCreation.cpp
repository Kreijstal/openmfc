// Classes that programs create by their runtime class. Their class records are
// declared without a factory, and get it here.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "detail/MfccoreSupport.h"

extern "C" {
CObject* MS_ABI impl__CreateObject_CMenu__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMenu__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMiniFrameWnd__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMiniFrameWnd__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMouseManager__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMouseManager__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CPane__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CSettingsStore__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CSettingsStore__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CWnd__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CWnd__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CDC__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CDC__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CDocItem__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CDocItem__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CDockablePaneAdapter__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CFrameWndEx__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CGdiObject__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CGdiObject__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMDIChildWndEx__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMDIFrameWndEx__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMFCButton__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCButton__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMFCCustomizeMenuButton__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCustomizeMenuButton__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMFCOutlookBar__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMFCOutlookBarTabCtrl__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMFCTasksPane__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCTasksPane__SAPEAUCRuntimeClass__XZ();
CObject* MS_ABI impl__CreateObject_CMFCTasksPaneFrameWnd__SAPEAVCObject__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
}

namespace {
const struct {
    CRuntimeClass* (MS_ABI* type)();
    CObject* (MS_ABI* create)();
} factories[] = {
    {&impl__GetThisClass_CMenu__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMenu__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMiniFrameWnd__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMiniFrameWnd__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMouseManager__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMouseManager__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CPane__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CPane__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CSettingsStore__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CSettingsStore__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CWnd__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CWnd__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CDC__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CDC__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CDocItem__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CDocItem__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CDockablePaneAdapter__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CFrameWndEx__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CGdiObject__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CGdiObject__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMDIChildWndEx__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMDIFrameWndEx__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMFCButton__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMFCButton__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMFCCustomizeMenuButton__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMFCCustomizeMenuButton__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMFCOutlookBar__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMFCOutlookBarTabCtrl__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMFCTasksPane__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMFCTasksPane__SAPEAVCObject__XZ},
    {&impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ, &impl__CreateObject_CMFCTasksPaneFrameWnd__SAPEAVCObject__XZ},
};

const bool registered = [] {
    for (const auto& factory : factories) factory.type()->m_pfnCreateObject = factory.create;
    // The objects of the library are smaller than the declared classes.
    impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ()->m_nObjectSize = 2072;
    impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ()->m_nObjectSize = 18192;
    CDockablePane::GetThisClass()->m_nObjectSize = 1248;
    CMFCTasksPane::GetThisClass()->m_nObjectSize = 6936;
    CMFCTasksPane::GetThisClass()->m_wSchema = VERSIONABLE_SCHEMA | 1;
    return true;
}();
}
