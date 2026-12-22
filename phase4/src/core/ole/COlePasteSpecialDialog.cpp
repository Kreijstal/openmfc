// COlePasteSpecialDialog — OpenMFC implementation.
// Sources: global_ctordtor_param.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"

// Real parameterized-constructor export thunks for header-defined, publicly
// constructible MFC classes. Each viewed-as MS_ABI thunk placement-constructs
// the object with its real constructor body (defined in this file, in companion
// implementation files, or inline in headers) -- NOT a stub. Completes classes
// that were one export short of full coverage.
#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxinet.h"
#include <new>
#include <cstdlib>
#include <memory>
#include <cwchar>
#include "detail/OleClientCreation.h"

namespace {
CLIPFORMAT EmbeddedObjectFormat() { return static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(L"Embedded Object")); }
CLIPFORMAT EmbedSourceFormat() { return static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(L"Embed Source")); }
CLIPFORMAT LinkSourceFormat() { return static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(L"Link Source")); }

FORMATETC* SelectedFormat(const OLEUIPASTESPECIALW& ps) {
    if (!ps.arrPasteEntries || ps.nSelectedIndex < 0 || ps.nSelectedIndex >= ps.cPasteEntries) return nullptr;
    return &ps.arrPasteEntries[ps.nSelectedIndex].fmtetc;
}
}

// Symbol: ??0COlePasteSpecialDialog@@QEAA@KPEAVCOleDataObject@@PEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0COlePasteSpecialDialog__QEAA_KPEAVCOleDataObject__PEAVCWnd___Z(
        void* p, unsigned long dwFlags, COleDataObject* pDataObject, CWnd* pParentWnd) {
    return new (p) COlePasteSpecialDialog(dwFlags, pDataObject, pParentWnd);
}
COlePasteSpecialDialog::COlePasteSpecialDialog(DWORD dwFlags, COleDataObject* pDataObject, CWnd* pParentWnd)
    : COleDialog(0, pParentWnd), m_ps{} {
    m_nIDHelp = 0x7807;
    m_ps.cbStruct = sizeof(m_ps);
    m_ps.hWndOwner = pParentWnd ? pParentWnd->GetSafeHwnd() : nullptr;
    m_ps.dwFlags = dwFlags | PSF_STAYONCLIPBOARDCHANGE;
    m_ps.arrLinkTypes = m_arrLinkTypes;
    if (pDataObject) m_ps.lpSrcDataObj = pDataObject->GetIDataObject(TRUE);
    else ::OleGetClipboard(&m_ps.lpSrcDataObj);
}
COlePasteSpecialDialog::~COlePasteSpecialDialog() {
    if (m_ps.lpSrcDataObj) m_ps.lpSrcDataObj->Release();
    for (int i = 0; i < m_ps.cPasteEntries; ++i) {
        std::free(const_cast<LPWSTR>(m_ps.arrPasteEntries[i].lpstrFormatName));
        std::free(const_cast<LPWSTR>(m_ps.arrPasteEntries[i].lpstrResultText));
    }
    std::free(m_ps.arrPasteEntries);
}
intptr_t COlePasteSpecialDialog::DoModal() {
    if (!m_ps.cPasteEntries) AddStandardFormats();
    UINT result = ::OleUIPasteSpecialW(&m_ps);
    return result == OLEUI_OK ? IDOK : IDCANCEL;
}
CLSID COlePasteSpecialDialog::GetClassID() const {
    CLSID clsid = CLSID_NULL;
    if (!m_ps.lpSrcDataObj) return clsid;
    FORMATETC format{static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(
        IsPasteLink() ? L"Link Source Descriptor" : L"Object Descriptor")), nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM data{};
    if (SUCCEEDED(m_ps.lpSrcDataObj->GetData(&format, &data))) {
        if (data.tymed == TYMED_HGLOBAL && ::GlobalSize(data.hGlobal) >= sizeof(OBJECTDESCRIPTOR)) {
            if (auto* object = static_cast<OBJECTDESCRIPTOR*>(::GlobalLock(data.hGlobal))) {
                clsid = object->clsid;
                ::GlobalUnlock(data.hGlobal);
            }
        }
        ::ReleaseStgMedium(&data);
    }
    return clsid;
}
BOOL COlePasteSpecialDialog::IsPasteLink() const {
    return (m_ps.dwFlags & PSF_SELECTPASTELINK) != 0;
}
int COlePasteSpecialDialog::CreateItem(COleClientItem* item) {
    if (!item || !m_ps.lpSrcDataObj) return FALSE;
    COleDataObject source;
    source.Attach(m_ps.lpSrcDataObj, FALSE);
    auto* format = SelectedFormat(m_ps);
    BOOL created = FALSE;
    switch (GetSelectionType()) {
    case pasteLink:
        created = impl__CreateLinkFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
            item, &source, OLERENDER_DRAW, 0, nullptr);
        break;
    case pasteNormal:
        created = item->CreateFromData(&source);
        break;
    case pasteStatic:
        created = impl__CreateStaticFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
            item, &source, OLERENDER_FORMAT, format->cfFormat, format);
        break;
    }
    if (created && (m_ps.dwFlags & PSF_CHECKDISPLAYASICON) && m_ps.hMetaPict)
        item->SetIconicMetafile(m_ps.hMetaPict);
    return created;
}
COleClientItem* COlePasteSpecialDialog::CreateItem(COleDocument* doc) {
    auto item = std::make_unique<COleClientItem>(doc);
    return CreateItem(item.get()) ? item.release() : nullptr;
}
UINT COlePasteSpecialDialog::GetSelectionType() const {
    if (IsPasteLink()) return pasteLink;
    auto* format = SelectedFormat(m_ps);
    if (!format) return pasteOther;
    const auto cf = format->cfFormat;
    if (cf == EmbeddedObjectFormat() || cf == EmbedSourceFormat() || cf == LinkSourceFormat()) return pasteNormal;
    if (cf == CF_METAFILEPICT || cf == CF_DIB || cf == CF_BITMAP) return pasteStatic;
    return pasteOther;
}
void COlePasteSpecialDialog::AddFormat(const FORMATETC& format, LPWSTR name, LPWSTR description, DWORD flags) {
    if (m_ps.cPasteEntries < 0 || m_ps.cPasteEntries == INT_MAX) AfxThrowInvalidArgException();
    auto* entries = static_cast<OLEUIPASTEENTRYW*>(std::realloc(m_ps.arrPasteEntries,
        sizeof(OLEUIPASTEENTRYW) * (m_ps.cPasteEntries + 1)));
    if (!entries) AfxThrowMemoryException();
    m_ps.arrPasteEntries = entries;
    auto& entry = entries[m_ps.cPasteEntries];
    entry = {};
    entry.fmtetc = format;
    entry.dwFlags = flags;
    entry.lpstrFormatName = _wcsdup(name ? name : L"");
    entry.lpstrResultText = _wcsdup(description ? description : L"");
    if (!entry.lpstrFormatName || !entry.lpstrResultText) {
        std::free(const_cast<LPWSTR>(entry.lpstrFormatName));
        std::free(const_cast<LPWSTR>(entry.lpstrResultText));
        AfxThrowMemoryException();
    }
    ++m_ps.cPasteEntries;
}
void COlePasteSpecialDialog::AddFormat(UINT cf, TYMED tymed, UINT id, BOOL icon, BOOL link) {
    WCHAR label[256]{}, desc[256]{};
    if (!::LoadStringW(::GetModuleHandleW(nullptr), id, label, _countof(label))) {
        if (!::GetClipboardFormatNameW(cf, label, _countof(label))) wcscpy_s(label, L"Data");
    }
    LPWSTR result = wcschr(label, L'\n');
    if (result) *result++ = 0;
    else {
        wcscpy_s(desc, label);
        result = desc;
    }
    FORMATETC format{static_cast<CLIPFORMAT>(cf), nullptr, DVASPECT_CONTENT, -1, static_cast<DWORD>(tymed)};
    DWORD flags = icon ? OLEUIPASTE_PASTE | OLEUIPASTE_ENABLEICON : OLEUIPASTE_PASTEONLY;
    if (link) flags |= OLEUIPASTE_PASTE | AddLinkEntry(cf);
    AddFormat(format, label, result, flags);
}
OLEUIPASTEFLAG COlePasteSpecialDialog::AddLinkEntry(UINT cf) {
    if (!m_ps.arrLinkTypes || m_ps.cLinkTypes < 0 || m_ps.cLinkTypes > 8) return OLEUIPASTE_PASTEONLY;
    int index = 0;
    while (index < m_ps.cLinkTypes && m_ps.arrLinkTypes[index] != cf) ++index;
    if (index == 8) return OLEUIPASTE_PASTEONLY;
    if (index == m_ps.cLinkTypes) m_ps.arrLinkTypes[m_ps.cLinkTypes++] = cf;
    return static_cast<OLEUIPASTEFLAG>(1u << index);
}
void COlePasteSpecialDialog::AddStandardFormats(BOOL link) {
    auto add = [this](CLIPFORMAT cf, DWORD medium, LPCWSTR name, LPCWSTR result, DWORD flags) {
        FORMATETC format{cf, nullptr, DVASPECT_CONTENT, -1, medium};
        AddFormat(format, const_cast<LPWSTR>(name), const_cast<LPWSTR>(result), flags);
    };
    constexpr DWORD objectFlags = OLEUIPASTE_PASTE | OLEUIPASTE_ENABLEICON;
    add(EmbeddedObjectFormat(), TYMED_ISTORAGE, L"%Ts", L"%Ts", objectFlags);
    if (link) add(LinkSourceFormat(), TYMED_ISTREAM, L"%Ts", L"%Ts", objectFlags | AddLinkEntry(LinkSourceFormat()));
    add(CF_METAFILEPICT, TYMED_MFPICT, L"Picture (Metafile)", L"a picture", OLEUIPASTE_PASTEONLY);
    add(CF_DIB, TYMED_HGLOBAL, L"Device Independent Bitmap", L"a device independent bitmap", OLEUIPASTE_PASTEONLY);
    add(CF_BITMAP, TYMED_GDI, L"Bitmap", L"a bitmap", OLEUIPASTE_PASTEONLY);
}

// Symbol: ?AddFormat@COlePasteSpecialDialog@@QEAAXIKIHH@Z
extern "C" void MS_ABI impl__AddFormat_COlePasteSpecialDialog__QEAAXIKIHH_Z(
        COlePasteSpecialDialog* dialog, UINT cf, DWORD tymed, UINT id, BOOL icon, BOOL link) {
    dialog->AddFormat(cf, static_cast<TYMED>(tymed), id, icon, link);
}
