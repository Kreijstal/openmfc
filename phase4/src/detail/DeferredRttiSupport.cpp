#include "DeferredRttiSupport.h"

namespace openmfc { namespace detail { namespace deferredrtti {
CRuntimeClass* AFXAPI gb_CGopherFile() { return impl__GetThisClass_CInternetFile__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass* AFXAPI gb_CMFCHeaderCtrl() { return impl__GetThisClass_CHeaderCtrl__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass* AFXAPI gb_CMFCOutlookBar() { return impl__GetThisClass_CBaseTabbedPane__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass* AFXAPI gb_CMFCOutlookBarPaneAdapter() { return impl__GetThisClass_CDockablePaneAdapter__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass* AFXAPI gb_CMFCToolTipCtrl() { return impl__GetThisClass_CToolTipCtrl__SAPEAUCRuntimeClass__XZ(); }
} } }  // namespace openmfc::detail::deferredrtti

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject, m_pfnGetBaseClass,
// m_pNextClass(null), m_pNextClass(null).
#define DEF_DESC(Cls, Size, Schema, GB) \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, GB, nullptr, nullptr }
#define DEF_DESC_CREATE(Cls, Size, Schema, GB) \
extern "C" CObject* MS_ABI impl__CreateObject_##Cls##__SAPEAVCObject__XZ(); \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), &impl__CreateObject_##Cls##__SAPEAVCObject__XZ, GB, nullptr, nullptr }
DEF_DESC(CGopherFile, 152, 0xFFFF, gb_CGopherFile);
DEF_DESC(CMFCHeaderCtrl, 320, 0xFFFF, gb_CMFCHeaderCtrl);
DEF_DESC(CMFCOutlookBar, 1384, 0x00000001, gb_CMFCOutlookBar);
DEF_DESC_CREATE(CMFCOutlookBarPaneAdapter, 1280, 0x80000002, gb_CMFCOutlookBarPaneAdapter);
DEF_DESC(CMFCToolTipCtrl, 424, 0xFFFF, gb_CMFCToolTipCtrl);
#undef DEF_DESC
