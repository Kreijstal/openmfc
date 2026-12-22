#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"

extern CRuntimeClass classCFolderPickerDialog;

// Symbol: ??0CFolderPickerDialog@@QEAA@PEB_WKPEAVCWnd@@KH@Z
CFolderPickerDialog::CFolderPickerDialog(const wchar_t* folder, DWORD flags,
                                         CWnd* parent, DWORD size, BOOL nonFileSystemFolders)
    : CFileDialog(TRUE, nullptr, folder, OFN_HIDEREADONLY | flags, nullptr, parent, size, TRUE) {
    m_bPickFoldersMode = TRUE;
    m_bPickNonFileSysFoldersMode = nonFileSystemFolders;
}

// Symbol: ?GetRuntimeClass@CFolderPickerDialog@@UEBAPEAUCRuntimeClass@@XZ
CRuntimeClass* CFolderPickerDialog::GetRuntimeClass() const {
    return GetThisClass();
}

// Symbol: ?GetThisClass@CFolderPickerDialog@@SAPEAUCRuntimeClass@@XZ
CRuntimeClass* CFolderPickerDialog::GetThisClass() {
    return &classCFolderPickerDialog;
}
