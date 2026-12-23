// RuntimeClasses — OpenMFC implementation.
// Sources: gdi_rgn_richeditview_rtti.cpp, global_commonctrl2_rtti.cpp, global_controlbar_keyframe_rtti.cpp, global_frame_htmlview_rtti.cpp, global_frames_docs_preview_rtti.cpp, global_oleresidual_rtti.cpp, global_view_dialog_ctrl_rtti.cpp, global_views_rendertarget_rtti.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/COleControlModuleSupport.h"

// GDI drawing shard 02 - generated real implementations
//
// Implements RTTI helpers (GetThisClass/GetRuntimeClass), the DYNCREATE
// factory (CreateObject), and a well-known static data member for classes
// whose runtime-class machinery the repo headers define faithfully via
// DECLARE_DYNAMIC / DECLARE_DYNCREATE (backed by IMPLEMENT_* in the repo).
// These are unambiguous and safe to override.  Everything else in this shard
// (drawing / paint / view virtuals, Direct2D render-target methods, etc.)
// needs internal state or layout the headers do not model, so it is left as
// the existing weak stub.

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---------------------------------------------------------------------------
// CRgn  (DECLARE_DYNAMIC, IMPLEMENT_DYNAMIC(CRgn, CGdiObject))
// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------
// CWindowDC  (DECLARE_DYNAMIC, IMPLEMENT_DYNAMIC(CWindowDC, CDC))
// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------
// CRichEditView  (DECLARE_DYNCREATE, IMPLEMENT_DYNCREATE(CRichEditView, CView))
// ---------------------------------------------------------------------------




extern "C" CObject* MS_ABI impl__CreateObject_CTabView__SAPEAVCObject__XZ();
CRuntimeClass classCTabView = {
    "CTabView", 15976, 0xFFFF, &impl__CreateObject_CTabView__SAPEAVCObject__XZ,
    &CView::GetThisClass, nullptr, nullptr
};

// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 9 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afx.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxwin.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define CONTROLBAR_KEYFRAME_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
#define CONTROLBAR_KEYFRAME_DESC_CREATE(Cls, Size, Schema, BaseDesc) \
extern "C" CObject* MS_ABI impl__CreateObject_##Cls##__SAPEAVCObject__XZ(); \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), &impl__CreateObject_##Cls##__SAPEAVCObject__XZ, &_openmfc_gb_##Cls, nullptr, nullptr }
CONTROLBAR_KEYFRAME_DESC(CPreviewView, 536, 0xFFFF, &CScrollView::classCScrollView);
CONTROLBAR_KEYFRAME_DESC_CREATE(CPreviewViewEx, 5536, 0xFFFF, &classCPreviewView);
#undef CONTROLBAR_KEYFRAME_DESC

#define CONTROLBAR_KEYFRAME_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"

#include <cstring>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif








// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 9 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
#define FRAMES_DOCS_PREVIEW_DESC(Cls, Size, Schema, BaseDesc) \
    static CRuntimeClass* AFXAPI _openmfc_gb_##Cls() { return (BaseDesc); } \
    CRuntimeClass class##Cls = { #Cls, (Size), (Schema), nullptr, &_openmfc_gb_##Cls, nullptr, nullptr }
FRAMES_DOCS_PREVIEW_DESC(COleDBRecordView, 360, 0xFFFF, &CFormView::classCFormView);
#undef FRAMES_DOCS_PREVIEW_DESC

#define FRAMES_DOCS_PREVIEW_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

IMPLEMENT_DYNAMIC(CCtrlView, CView)





// OpenMFC: RTTI getters (GetThisClass / GetRuntimeClass) for 9 classes.
// File-internal CRuntimeClass descriptors; real m_nObjectSize / m_wSchema harvested
// from mfc140u.dll (tools/harvest). GetRuntimeClass returns the static descriptor
// directly (no self-dispatch). // Symbol: markers auto-exclude the weak stubs.
// Named global_*_rtti.cpp so build_phase4.sh's shard glob compiles it.

#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxinet.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// m_lpszClassName, m_nObjectSize, m_wSchema, m_pfnCreateObject,
// m_pfnGetBaseClass, m_pNextClass, m_pClassInit.
extern "C" CObject* MS_ABI impl__CreateObject_CHtmlEditView__SAPEAVCObject__XZ();
static CRuntimeClass* AFXAPI HtmlEditViewBase() { return &CHtmlView::classCHtmlView; }
CRuntimeClass classCHtmlEditView = { "CHtmlEditView", sizeof(CHtmlView), 0xFFFF,
    &impl__CreateObject_CHtmlEditView__SAPEAVCObject__XZ, &HtmlEditViewBase, nullptr, nullptr };

#define VIEWS_RENDERTARGET_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }

// Symbol: ?GetRuntimeClass@CRichEditView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CRichEditView__UEBAPEAUCRuntimeClass__XZ(
    const CRichEditView* pThis) {
    (void)pThis;
    return CRichEditView::GetThisClass();
}
// Symbol: ?GetThisClass@CRichEditView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CRichEditView__SAPEAUCRuntimeClass__XZ() {
    return CRichEditView::GetThisClass();
}
// Symbol: ?CreateObject@CRichEditView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CRichEditView__SAPEAVCObject__XZ() {
    return CRichEditView::CreateObject();
}
// Static data member: long CRichEditView::lMaxSize.  In MFC this is the default
// rich-edit text limit, 64 KB (afxrich.cpp: long CRichEditView::lMaxSize = 64*1024).
// Symbol: ?lMaxSize@CRichEditView@@2KA
extern "C" unsigned long impl__lMaxSize_CRichEditView__2KA = 64UL * 1024UL;
// Symbol: ?GetThisClass@CTabView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CTabView__SAPEAUCRuntimeClass__XZ() {
    return &classCTabView;
}
// Symbol: ?GetRuntimeClass@CTabView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CTabView__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return &classCTabView;
}
#define CONTROLBAR_KEYFRAME_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CPreviewView@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CPreviewView@@UEBAPEAUCRuntimeClass@@XZ
CONTROLBAR_KEYFRAME_GETTERS(CPreviewView,
           impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CPreviewView__UEBAPEAUCRuntimeClass__XZ)
// Symbol: ?GetThisClass@CPreviewViewEx@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CPreviewViewEx@@UEBAPEAUCRuntimeClass@@XZ
CONTROLBAR_KEYFRAME_GETTERS(CPreviewViewEx,
           impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CPreviewViewEx__UEBAPEAUCRuntimeClass__XZ)
#undef CONTROLBAR_KEYFRAME_GETTERS
#undef CONTROLBAR_KEYFRAME_GETTERS
// Symbol: ?GetThisClass@CHtmlView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CHtmlView__SAPEAUCRuntimeClass__XZ() {
    return CHtmlView::GetThisClass();
}
// Symbol: ?GetRuntimeClass@CHtmlView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CHtmlView__UEBAPEAUCRuntimeClass__XZ(
    const CHtmlView* pThis) {
    return CHtmlView::GetThisClass();
}
// Symbol: ?CreateObject@CHtmlView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CHtmlView__SAPEAVCObject__XZ() {
    return CHtmlView::CreateObject();
}
#define FRAMES_DOCS_PREVIEW_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@COleDBRecordView@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@COleDBRecordView@@UEBAPEAUCRuntimeClass@@XZ
FRAMES_DOCS_PREVIEW_GETTERS(COleDBRecordView,
           impl__GetThisClass_COleDBRecordView__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_COleDBRecordView__UEBAPEAUCRuntimeClass__XZ)
#undef FRAMES_DOCS_PREVIEW_GETTERS
#define OR_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CDHtmlDialog@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CDHtmlDialog@@UEBAPEAUCRuntimeClass@@XZ
OR_GETTERS(CDHtmlDialog,
           impl__GetThisClass_CDHtmlDialog__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CDHtmlDialog__UEBAPEAUCRuntimeClass__XZ)

// Symbol: ?GetThisClass@CMultiPageDHtmlDialog@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CMultiPageDHtmlDialog@@UEBAPEAUCRuntimeClass@@XZ
OR_GETTERS(CMultiPageDHtmlDialog,
           impl__GetThisClass_CMultiPageDHtmlDialog__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CMultiPageDHtmlDialog__UEBAPEAUCRuntimeClass__XZ)

#undef OR_GETTERS
// Symbol: ?GetThisClass@CCtrlView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CCtrlView__SAPEAUCRuntimeClass__XZ() {
    return CCtrlView::GetThisClass();
}
// Symbol: ?GetRuntimeClass@CCtrlView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CCtrlView__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return CCtrlView::GetThisClass();
}
#define VIEWS_RENDERTARGET_GETTERS(Cls, GetThisSym, GetRtSym) \
    extern "C" CRuntimeClass* MS_ABI GetThisSym() { return &class##Cls; } \
    extern "C" CRuntimeClass* MS_ABI GetRtSym(const void*) { return &class##Cls; }
// Symbol: ?GetThisClass@CHtmlEditView@@SAPEAUCRuntimeClass@@XZ
// Symbol: ?GetRuntimeClass@CHtmlEditView@@UEBAPEAUCRuntimeClass@@XZ
VIEWS_RENDERTARGET_GETTERS(CHtmlEditView,
           impl__GetThisClass_CHtmlEditView__SAPEAUCRuntimeClass__XZ,
           impl__GetRuntimeClass_CHtmlEditView__UEBAPEAUCRuntimeClass__XZ)
#undef VIEWS_RENDERTARGET_GETTERS
