#include "DlgcommonSupport.h"

extern "C" CRuntimeClass* __cdecl impl__GetThisClass_CCommonDialog__SAPEAUCRuntimeClass__XZ();

CRuntimeClass* AFXAPI CColorDialog::_GetBaseClass() { return impl__GetThisClass_CCommonDialog__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass CColorDialog::classCColorDialog = { "CColorDialog", sizeof(CColorDialog), 0xFFFF, nullptr,
    &CColorDialog::_GetBaseClass, nullptr, nullptr };
IMPLEMENT_DYNAMIC(CFontDialog, CDialog)
IMPLEMENT_DYNAMIC(CPrintDialog, CDialog)
CRuntimeClass* AFXAPI CPageSetupDialog::_GetBaseClass() { return impl__GetThisClass_CCommonDialog__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass CPageSetupDialog::classCPageSetupDialog = { "CPageSetupDialog", sizeof(CPageSetupDialog), 0xFFFF, nullptr,
    &CPageSetupDialog::_GetBaseClass, nullptr, nullptr };
CRuntimeClass* AFXAPI CFindReplaceDialog::_GetBaseClass() { return impl__GetThisClass_CCommonDialog__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass CFindReplaceDialog::classCFindReplaceDialog = { "CFindReplaceDialog", sizeof(CFindReplaceDialog), 0xFFFF, nullptr,
    &CFindReplaceDialog::_GetBaseClass, nullptr, nullptr };
IMPLEMENT_DYNAMIC(CFileDialog, CDialog)
IMPLEMENT_DYNAMIC(CPrintDialogEx, CDialog)
IMPLEMENT_DYNAMIC(CVSListBoxBase, CStatic)
IMPLEMENT_DYNAMIC(CVSListBoxEditCtrl, CMFCEditBrowseCtrl)
IMPLEMENT_DYNAMIC(CVSListBox, CVSListBoxBase)
namespace openmfc { namespace detail { namespace dlgcommon {
std::unordered_map<const CFileDialog*, CFileDialogControlState> g_fileDialogStates;
CFileDialogControlState* GetFileDialogState(const CFileDialog* pThis, bool createIfMissing) {
    if (!pThis) {
        return nullptr;
    }

    auto it = g_fileDialogStates.find(pThis);
    if (it == g_fileDialogStates.end()) {
        if (!createIfMissing) {
            return nullptr;
        }
        it = g_fileDialogStates.emplace(pThis, CFileDialogControlState()).first;
    }

    return &it->second;
}
void EraseFileDialogState(const CFileDialog* pThis) {
    g_fileDialogStates.erase(pThis);
}
void SetTextOrEmpty(CString* dst, const CString* src) {
    if (!dst) {
        return;
    }
    if (src) {
        *dst = *src;
    } else {
        dst->Empty();
    }
}
OPENFILENAMEW& OpenMfcGetOFNSnapshot(const CFileDialog* pThis) {
    if (pThis) return *pThis->m_pOFN;
    static thread_local OPENFILENAMEW empty{};
    return empty;
}

extern "C" intptr_t MS_ABI impl__DoModal_CFileDialog__UEAA_JXZ(CFileDialog* pThis) {
    return pThis ? pThis->CFileDialog::DoModal() : IDCANCEL;
}
extern "C" void MS_ABI impl__GetPathName_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetPathName());
}
extern "C" void MS_ABI impl__GetFileName_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetFileName());
}
extern "C" void MS_ABI impl__GetFileExt_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetFileExt());
}
extern "C" void MS_ABI impl__GetFileTitle_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetFileTitle());
}
extern "C" void MS_ABI impl__GetFolderPath_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileDialog* pThis, CString* __ret) {
    new(__ret) CString(pThis->GetFolderPath());
}
extern "C" void MS_ABI impl__GetNextPathName_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAPEAU__POSITION___Z(
    const CFileDialog* pThis, CString* __ret, void** p0) {
    new(__ret) CString(pThis->GetNextPathName(*p0));
}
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
    // Retail 0x20f430 is the body of slot 101; redispatch would reenter this thunk.
    return pThis->CFindReplaceDialog::Create(bFindDialogOnly, lpszFindWhat, lpszReplaceWith, dwFlags, pParentWnd);
}
} } }  // namespace openmfc::detail::dlgcommon
