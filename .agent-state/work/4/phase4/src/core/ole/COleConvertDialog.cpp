// COleConvertDialog — OpenMFC implementation.
// Sources: global_ctordtor_param.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/OleStorage.h"

extern "C" int __cdecl impl__AfxMessageBox__YAHIII_Z(UINT id, UINT type, UINT help);

// Real parameterized-constructor export thunks for header-defined, publicly
// constructible MFC classes. Each viewed-as MS_ABI thunk placement-constructs
// the object with the real ctor body (defined in filecore/olecore/dlgcommon/
// inetcore or inline in headers) -- NOT a stub. Completes classes that were one
// export short of full coverage.
#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxinet.h"
#include <new>
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


















// Symbol: ??0COleConvertDialog@@QEAA@PEAVCOleClientItem@@KPEAU_GUID@@PEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0COleConvertDialog__QEAA_PEAVCOleClientItem__KPEAU_GUID__PEAVCWnd___Z(
        void* p, COleClientItem* pItem, unsigned long dwFlags, GUID* pClassID,
        CWnd* pParentWnd) {
    return new (p) COleConvertDialog(pItem, dwFlags, pClassID, pParentWnd);
}
COleConvertDialog::COleConvertDialog(COleClientItem* pItem, DWORD dwFlags,
                                      CLSID* pClassID, CWnd* pParentWnd)
    : COleDialog(0, pParentWnd) {
    memset(&m_cv, 0, sizeof(m_cv));
    m_cv.cbStruct = sizeof(OLEUICONVERTW);
    m_cv.hWndOwner = pParentWnd ? pParentWnd->GetSafeHwnd() : nullptr;
    m_cv.dwFlags = dwFlags;
    m_cv.dvAspect = DVASPECT_CONTENT;
    if (pClassID) m_cv.clsid = *pClassID;
    if (!pItem) return;
    if (!pClassID) {
        pItem->GetClassID(&m_cv.clsid);
        // The storage knows the name of a class that is not registered here.
        CLIPFORMAT format = 0;
        if (pItem->m_lpStorage && SUCCEEDED(::ReadFmtUserTypeStg(pItem->m_lpStorage, &format, &m_cv.lpszUserType)))
            m_cv.wFormat = format;
        else m_cv.lpszUserType = nullptr;
    }
    if (!m_cv.lpszUserType && FAILED(::OleRegGetUserType(m_cv.clsid, USERCLASSTYPE_FULL, &m_cv.lpszUserType)))
        m_cv.lpszUserType = nullptr;
    m_cv.dvAspect = pItem->m_nDrawAspect;
    m_cv.fIsLinkedObject = openmfc::detail::storage::Query<IOleLink>(pItem->m_lpObject) != nullptr;
    m_cv.hMetaPict = pItem->GetIconicMetafile();
}
COleConvertDialog::~COleConvertDialog() {
    if (m_cv.hMetaPict) {
        STGMEDIUM icon{};
        icon.tymed = TYMED_MFPICT;
        icon.hMetaFilePict = m_cv.hMetaPict;
        ::ReleaseStgMedium(&icon);
    }
    ::CoTaskMemFree(m_cv.lpszUserType);
}
intptr_t COleConvertDialog::DoModal() {
    UINT result = OleUIConvertW(&m_cv);
    return (result == OLEUI_OK) ? IDOK : IDCANCEL;
}
CLSID COleConvertDialog::GetClassID() const {
    return m_cv.clsidNew;
}
BOOL COleConvertDialog::IsConvertTo() const {
    return GetSelectionType() == 1;
}
BOOL COleConvertDialog::IsActivateAs() const {
    return GetSelectionType() == 2;
}
CString COleConvertDialog::GetDisplayIcon() const {
    return L"";
}
int COleConvertDialog::DoConvert(COleClientItem* pItem) {
    // This is for the time after DoModal: it applies what the user has chosen.
    if (!pItem) return FALSE;
    BOOL converted = TRUE;
    if (m_cv.clsidNew != CLSID_NULL) {
        if (IsConvertTo()) converted = pItem->ConvertTo(m_cv.clsidNew);
        else if (IsActivateAs()) converted = pItem->ActivateAs(m_cv.lpszUserType, m_cv.clsid, m_cv.clsidNew);
    }
    if (!converted) {
        impl__AfxMessageBox__YAHIII_Z(0xF18B, MB_OK, static_cast<UINT>(-1));   // AFX_IDP_FAILED_TO_CONVERT
        return FALSE;
    }
    const DWORD aspect = m_cv.dvAspect;
    if (static_cast<DWORD>(pItem->m_nDrawAspect) != aspect) {
        pItem->OnChange(OLE_CHANGED_ASPECT, aspect);
        pItem->SetDrawAspect(static_cast<DVASPECT>(aspect));
    }
    if (m_cv.fObjectsIconChanged) {
        if (m_cv.hMetaPict) pItem->SetIconicMetafile(m_cv.hMetaPict);
        pItem->OnChange(OLE_CHANGED, aspect);
    }
    return TRUE;
}
UINT COleConvertDialog::GetSelectionType() const {
    enum : UINT { noConversion, convertItem, activateAs };
    if (m_cv.clsid == m_cv.clsidNew) return noConversion;
    if (m_cv.dwFlags & CF_SELECTCONVERTTO) return convertItem;
    if (m_cv.dwFlags & CF_SELECTACTIVATEAS) return activateAs;
    return noConversion;
}
