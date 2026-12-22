#include "DlgcommonSupport.h"

// CCommonDialog has the same layout as CDialog but has its own runtime
// class record. All common dialogs must share it for IsKindOf to work.
extern CRuntimeClass classCCommonDialog;
namespace {
struct CommonDialogBase {
    static CRuntimeClass* GetThisClass() { return &classCCommonDialog; }
};
}

IMPLEMENT_DYNAMIC(CColorDialog, CommonDialogBase)
IMPLEMENT_DYNAMIC(CFontDialog, CommonDialogBase)
IMPLEMENT_DYNAMIC(CPrintDialog, CommonDialogBase)
IMPLEMENT_DYNAMIC(CPageSetupDialog, CommonDialogBase)
IMPLEMENT_DYNAMIC(CFindReplaceDialog, CommonDialogBase)
IMPLEMENT_DYNAMIC(CFileDialog, CommonDialogBase)
IMPLEMENT_DYNAMIC(CPrintDialogEx, CommonDialogBase)
IMPLEMENT_DYNAMIC(CVSListBoxBase, CStatic)
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCEditBrowseCtrl__SAPEAUCRuntimeClass__XZ();
namespace {
struct BrowseEditBase {
    static CRuntimeClass* GetThisClass() { return impl__GetThisClass_CMFCEditBrowseCtrl__SAPEAUCRuntimeClass__XZ(); }
};
}
IMPLEMENT_DYNAMIC(CVSListBoxEditCtrl, BrowseEditBase)
IMPLEMENT_DYNAMIC(CVSListBox, CVSListBoxBase)
namespace openmfc { namespace detail { namespace dlgcommon {
COLORREF s_acrCustClr[16] = {
    RGB(255,255,255), RGB(255,255,255), RGB(255,255,255), RGB(255,255,255),
    RGB(255,255,255), RGB(255,255,255), RGB(255,255,255), RGB(255,255,255),
    RGB(255,255,255), RGB(255,255,255), RGB(255,255,255), RGB(255,255,255),
    RGB(255,255,255), RGB(255,255,255), RGB(255,255,255), RGB(255,255,255)
};
extern "C" void MS_ABI impl__GetDeviceName_CPrintDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CPrintDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetDeviceName());
}
extern "C" void MS_ABI impl__GetDriverName_CPrintDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CPrintDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetDriverName());
}
extern "C" void MS_ABI impl__GetPortName_CPrintDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CPrintDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetPortName());
}
extern "C" intptr_t MS_ABI impl__DoModal_CPageSetupDialog__UEAA_JXZ(CPageSetupDialog* pThis) {
    return pThis ? pThis->DoModal() : IDCANCEL;
}
extern "C" void MS_ABI impl__GetDeviceName_CPageSetupDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CPageSetupDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetDeviceName());
}
extern "C" void MS_ABI impl__GetDriverName_CPageSetupDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CPageSetupDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetDriverName());
}
extern "C" void MS_ABI impl__GetPortName_CPageSetupDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CPageSetupDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetPortName());
}
UINT s_nFindReplaceMsg = 0;
extern "C" int MS_ABI impl__Create_CFindReplaceDialog__UEAAHHPEB_W0KPEAVCWnd___Z(
    CFindReplaceDialog* pThis,
    int bFindDialogOnly,
    const wchar_t* lpszFindWhat,
    const wchar_t* lpszReplaceWith,
    unsigned long dwFlags,
    CWnd* pParentWnd) {
    return pThis->Create(bFindDialogOnly, lpszFindWhat, lpszReplaceWith, dwFlags, pParentWnd);
}
} } }  // namespace openmfc::detail::dlgcommon
