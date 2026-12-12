// CMFCPropertyGridFileProperty — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/MfccoreSupport.h"

#include <cstring>

#include <new>

namespace {

// CMFCPropertyGridFileProperty is not declared in include/openmfc. Its retail
// constructors at RVA 0xc54b0 and 0xc55f0 (mfc140u) initialize the derived tail
// after the 0x160-byte property base:
// BOOL folder, BOOL open-dialog, DWORD dialog flags, then two CString members.
// The two CString offsets are also read by the retail destructor.
struct FilePropertyTail {
    BOOL m_bIsFolder;
    BOOL m_bOpenFileDialog;
    DWORD m_dwFileOpenFlags;
    DWORD m_padding;
    CString m_strDefExt;
    CString m_strFilter;
};
constexpr std::size_t kFilePropertyBaseSize = 0x160;
static_assert(sizeof(CString) == 8, "retail CString occupies one pointer");
static_assert(offsetof(FilePropertyTail, m_bIsFolder) == 0x00, "m_bIsFolder");
static_assert(offsetof(FilePropertyTail, m_bOpenFileDialog) == 0x04, "m_bOpenFileDialog");
static_assert(offsetof(FilePropertyTail, m_dwFileOpenFlags) == 0x08, "m_dwFileOpenFlags");
static_assert(offsetof(FilePropertyTail, m_strDefExt) == 0x10, "m_strDefExt");
static_assert(offsetof(FilePropertyTail, m_strFilter) == 0x18, "m_strFilter");
static_assert(sizeof(FilePropertyTail) == 0x20, "retail file-property tail size");
static_assert(kFilePropertyBaseSize + offsetof(FilePropertyTail, m_strDefExt) == 0x170,
              "retail m_strDefExt offset");
static_assert(kFilePropertyBaseSize + offsetof(FilePropertyTail, m_strFilter) == 0x178,
              "retail m_strFilter offset");
static_assert(sizeof(CMFCPropertyGridProperty) <= kFilePropertyBaseSize,
              "OpenMFC property base must fit before the retail derived tail");

inline FilePropertyTail* FileTail(void* pThis) {
    return reinterpret_cast<FilePropertyTail*>(
        static_cast<unsigned char*>(pThis) + kFilePropertyBaseSize);
}

} // namespace

// Verified in phase4/src/featurepack/propertygrid/Thunks.cpp.
extern "C" void MS_ABI impl___1CMFCPropertyGridProperty__UEAA_XZ(void* pThis);
// The corresponding base-constructor thunk is defined in
// featurepack/propertygrid/CMFCPropertyGridProperty.cpp.
extern "C" void* MS_ABI impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
    void* pThis, const CString* name, const COleVariant* value,
    const wchar_t* description, unsigned long long data,
    const wchar_t* editMask, const wchar_t* editTemplate, const wchar_t* validChars);
extern "C" void MS_ABI impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
    void* pThis, const wchar_t* text);
// OnClickButton's callees (each grepped to its definition): Redraw / SetValue in
// featurepack/propertygrid/Thunks.cpp; afxShellManager in featurepack/CMFC_misc_stubs.cpp;
// GetThisClass / InitShellManager in core/app/CWinAppEx.cpp; BrowseForFolder in
// core/app/CShellManager.cpp; IsKindOf in core/runtime/CObject.cpp; AfxGetApp in
// detail/RegcoreSupport.cpp; CFileDialog ctor/dtor in core/dialog/, DoModal /
// GetPathName in detail/DlgcommonSupport.cpp; SetFocus in core/window/CWndFocus.cpp.
extern "C" void MS_ABI impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(CMFCPropertyGridProperty* pThis);
extern "C" void MS_ABI impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z(
    CMFCPropertyGridProperty* pThis, const COleVariant* p0);
extern "C" void* MS_ABI impl__afxShellManager__3PEAVCShellManager__EA;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CWinAppEx__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__InitShellManager_CWinAppEx__QEAAHXZ(CWinAppEx* pThis);
extern "C" int MS_ABI impl__BrowseForFolder_CShellManager__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCWnd__PEB_W2IPEAH_Z(
    void* pThis, CString* strOutFolder, CWnd* pWndParent, const wchar_t* lpszInitialFolder,
    const wchar_t* lpszTitle, UINT ulFlags, int* piFolderImage);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" void* MS_ABI impl___0CFileDialog__QEAA_HPEB_W0K0PEAVCWnd__KH_Z(
    void* p, int bOpenFileDialog, const wchar_t* lpszDefExt, const wchar_t* lpszFileName,
    unsigned long dwFlags, const wchar_t* lpszFilter, CWnd* pParentWnd, unsigned long dwSize,
    int bVistaStyle);
extern "C" void MS_ABI impl___1CFileDialog__UEAA_XZ(CFileDialog* pThis);
extern "C" intptr_t MS_ABI impl__DoModal_CFileDialog__UEAA_JXZ(CFileDialog* pThis);
extern "C" void MS_ABI impl__GetPathName_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CFileDialog* pThis, CString* __ret);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);

// Symbol: ??0CMFCPropertyGridFileProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@0_KPEB_W@Z
// Transcribed from retail entry RVA 0xc54b0 (mfc140u): make a VT_BSTR value
// from the second CString, call the base constructor with the name, description
// and data, initialize the two empty tail strings, then set the folder flag.
// OpenMFC has no derived MSVC vftable or equivalent base m_dwFlags storage, so
// the retail vfptr and +0x40 value 2 are not reproduced.
extern "C" void* MS_ABI impl___0CMFCPropertyGridFileProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__0_KPEB_W_Z(
    void* pThis, const CString* name, const CString* value, unsigned long long data,
    const wchar_t* description) {
    COleVariant varValue(value->GetString());
    impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
        pThis, name, &varValue, description, data, nullptr, nullptr, nullptr);

    FilePropertyTail* tail = FileTail(pThis);
    new (&tail->m_strDefExt) CString();
    new (&tail->m_strFilter) CString();
    tail->m_bIsFolder = TRUE;
    return pThis;
}
// Symbol: ??0CMFCPropertyGridFileProperty@@QEAA@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H0PEB_WK11_K@Z
// Transcribed from retail entry RVA 0xc55f0 (mfc140u): initialize the base
// from the second CString and initial-directory string, then initialize the
// dialog type, flags, default extension, and filter at their verified tail
// offsets. The retail derived vfptr and base +0x40 value 2 are not reproduced:
// OpenMFC has no matching MSVC vftable or m_dwFlags storage.
extern "C" void* MS_ABI impl___0CMFCPropertyGridFileProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H0PEB_WK11_K_Z(
    void* pThis, const CString* name, int openFileDialog, const CString* value,
    const wchar_t* defaultExtension, unsigned long dialogFlags,
    const wchar_t* filter, const wchar_t* initialDirectory,
    unsigned long long data) {
    COleVariant varValue(value->GetString());
    impl___0CMFCPropertyGridProperty__QEAA_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBVCOleVariant__PEB_W_K222_Z(
        pThis, name, &varValue, initialDirectory, data, nullptr, nullptr, nullptr);

    FilePropertyTail* tail = FileTail(pThis);
    new (&tail->m_strDefExt) CString();
    new (&tail->m_strFilter) CString();
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(&tail->m_strDefExt, defaultExtension);
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(&tail->m_strFilter, filter);
    tail->m_bIsFolder = FALSE;
    tail->m_bOpenFileDialog = openFileDialog;
    tail->m_dwFileOpenFlags = dialogFlags;
    return pThis;
}
// Symbol: ??1CMFCPropertyGridFileProperty@@UEAA@XZ
// Transcribed from retail entry RVA 0xc5760 (mfc140u): the destructor releases
// m_strFilter (+0x178), then m_strDefExt (+0x170), and tail-calls the
// CMFCPropertyGridProperty destructor. The retail vftable store is omitted:
// OpenMFC has no MSVC-layout vftable for this undeclared derived class.
extern "C" void MS_ABI impl___1CMFCPropertyGridFileProperty__UEAA_XZ(void* pThis) {
    FilePropertyTail* tail = FileTail(pThis);
    tail->m_strFilter.~CString();
    tail->m_strDefExt.~CString();
    impl___1CMFCPropertyGridProperty__UEAA_XZ(pThis);
}
// Symbol: ?OnClickButton@CMFCPropertyGridFileProperty@@UEAAXVCPoint@@@Z
// Transcribed from retail entry RVA 0xc57d0 (mfc140u):
//     m_bButtonIsDown = TRUE;  Redraw();                                // +0x64; 0xc1730
//     CString strPath = m_varValue.bstrVal;                             // +0x10 (VARIANT at +0x08)
//     BOOL bUpdate = FALSE;
//     if (m_bIsFolder) {                                                // +0x160
//         if (afxShellManager == NULL) {                                // ?afxShellManager@@ 0x3be2c0
//             CWinAppEx* pApp = DYNAMIC_DOWNCAST(CWinAppEx, AfxGetApp());   // IsKindOf 0x234cf0
//             if (pApp != NULL) pApp->InitShellManager();               // 0x1c7740
//         }
//         if (afxShellManager == NULL) goto done;                       // skips the update only
//         bUpdate = afxShellManager->BrowseForFolder(strPath, m_pWndList, strPath,
//                                                    NULL, BIF_RETURNONLYFSDIRS, NULL);   // 0x12cae0
//     } else {
//         CFileDialog dlg(m_bOpenFileDialog, m_strDefExt, strPath, m_dwFileOpenFlags,    // +0x164, +0x170, +0x168
//                         m_strFilter, m_pWndList, 0, TRUE);            // +0x178, +0x118; ctor 0x20a1c0
//         if (dlg.DoModal() == IDOK) { bUpdate = TRUE; strPath = dlg.GetPathName(); }   // 0x20c0a0, 0x20c350
//     }                                                                 // ~CFileDialog 0x20a5b0
//     if (bUpdate) {
//         if (m_pWndInPlace != NULL) m_pWndInPlace->SetWindowText(strPath);   // +0x100
//         m_varValue = (LPCTSTR)strPath;                                // ??4COleVariant@@ (PEB_W) 0x26dcd0
//     }
// done:
//     m_bButtonIsDown = FALSE;  Redraw();
//     (m_pWndInPlace != NULL ? m_pWndInPlace : m_pWndList)->SetFocus();   // 0x2a9b60
// Model substitutions: m_pWndList is the owner the CMFCPropertyGridProperty
// side table records; OpenMFC never creates an in-place edit window, so
// m_pWndInPlace is NULL; m_varValue is the base's GetValue().
// DEVIATIONS: (1) m_bButtonIsDown (+0x64) has no OpenMFC home and is not stored.
// (2) m_varValue is protected in OpenMFC's differently laid-out base, so the
// new path is stored through the base SetValue thunk (as SetColor in
// CMFCPropertyGridColorProperty.cpp does), which also refreshes the grid.
// (3) SetFocus is skipped when there is no owner (retail would call it on NULL).
// BrowseForFolder is called with retail's argument order (strOutFolder,
// pWndParent, lpszInitialFolder, lpszTitle, ulFlags, piFolderImage).
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridFileProperty__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    (void)point;
    CMFCPropertyGridProperty* pProp = static_cast<CMFCPropertyGridProperty*>(pThis);
    FilePropertyTail* t = FileTail(pThis);
    impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pProp);

    const CMFCPropertyGridProperty* state = FindPropertyGridPropertyState(pProp);
    CWnd* pWndList = state ? reinterpret_cast<CWnd*>(state->m_pWndList) : nullptr;
    CString strPath(pProp->GetValue().bstrVal);
    BOOL bUpdate = FALSE;
    bool bSkip = false;
    if (t->m_bIsFolder) {
        if (impl__afxShellManager__3PEAVCShellManager__EA == nullptr) {
            CWinApp* pApp = impl__AfxGetApp__YAPEAVCWinApp__XZ();
            if (pApp != nullptr &&
                impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pApp, impl__GetThisClass_CWinAppEx__SAPEAUCRuntimeClass__XZ())) {
                impl__InitShellManager_CWinAppEx__QEAAHXZ(static_cast<CWinAppEx*>(pApp));
            }
        }
        if (impl__afxShellManager__3PEAVCShellManager__EA == nullptr) {
            bSkip = true;
        } else {
            bUpdate = impl__BrowseForFolder_CShellManager__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCWnd__PEB_W2IPEAH_Z(
                impl__afxShellManager__3PEAVCShellManager__EA, &strPath, pWndList,
                strPath.GetString(), nullptr, BIF_RETURNONLYFSDIRS, nullptr);
        }
    } else {
        alignas(CFileDialog) unsigned char dlgStorage[sizeof(CFileDialog)];
        std::memset(dlgStorage, 0, sizeof dlgStorage);
        CFileDialog* pDlg = reinterpret_cast<CFileDialog*>(dlgStorage);
        impl___0CFileDialog__QEAA_HPEB_W0K0PEAVCWnd__KH_Z(
            pDlg, t->m_bOpenFileDialog, t->m_strDefExt.GetString(), strPath.GetString(),
            t->m_dwFileOpenFlags, t->m_strFilter.GetString(), pWndList, 0, TRUE);
        if (impl__DoModal_CFileDialog__UEAA_JXZ(pDlg) == IDOK) {
            bUpdate = TRUE;
            alignas(CString) unsigned char pathStorage[sizeof(CString)];
            CString* pPath = reinterpret_cast<CString*>(pathStorage);
            impl__GetPathName_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(pDlg, pPath);
            strPath = *pPath;
            pPath->~CString();
        }
        impl___1CFileDialog__UEAA_XZ(pDlg);
    }
    if (!bSkip && bUpdate) {
        COleVariant varPath(strPath.GetString());
        impl__SetValue_CMFCPropertyGridProperty__UEAAXAEBVCOleVariant___Z(pProp, &varPath);
    }
    impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pProp);
    if (pWndList != nullptr) impl__SetFocus_CWnd__QEAAPEAV1_XZ(pWndList);
}
