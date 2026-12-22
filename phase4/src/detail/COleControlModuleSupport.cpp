#include "COleControlModuleSupport.h"

static_assert(sizeof(CDynLinkLibrary) == 128, "OR_DESC(CDynLinkLibrary,128,...)");

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define OR_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }

// CDHtmlDialog before CMultiPageDHtmlDialog so the latter can take its address.
OR_DESC(CDHtmlDialog,          664, 0xFFFF,     &CDialog::classCDialog);          // DECLARE_DYNAMIC
OR_DESC(CMultiPageDHtmlDialog, 672, 0xFFFF,     &classCDHtmlDialog);              // DECLARE_DYNAMIC
OR_DESC(CDocObjectServer,      144, 0xFFFF,     &CCmdTarget::classCCmdTarget);    // DECLARE_DYNAMIC
OR_DESC(COleControlModule,     376, 0xFFFF,     &CWinApp::classCWinApp);          // DECLARE_DYNAMIC
OR_DESC(CSettingsStore,        56,  0xFFFF,     &CObject::classCObject);          // DECLARE_DYNCREATE
OR_DESC(CMouseManager,         176, 0x00000001, &CObject::classCObject);          // DECLARE_SERIAL, schema 1
OR_DESC(CUserTool,             56,  0x80000001, &CObject::classCObject);          // DECLARE_SERIAL, VERSIONABLE|1
#undef OR_DESC
