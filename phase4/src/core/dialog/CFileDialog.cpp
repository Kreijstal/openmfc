// CFileDialog, release x64. Keep the OPENFILENAME owned by the dialog, including
// when the shell is providing the UI. Applications edit it directly via GetOFN.
#define OPENMFC_APPCORE_IMPL
#include "detail/CCmdTargetVirtualsSupport.h"
#include <propsys.h>
#include <memory>
#include <string>
#include <vector>

using openmfc::detail::CmdTargetModuleScope;

namespace {
struct ReleaseObject {
    void operator()(IUnknown* object) const { object->Release(); }
};
template<class T> using ComOwner = std::unique_ptr<T, ReleaseObject>;
using ShellString = std::unique_ptr<wchar_t, decltype(&::CoTaskMemFree)>;

template<class T>
T* Query(IUnknown* object) {
    T* result = nullptr;
    if (object) object->QueryInterface(IID_PPV_ARGS(&result));
    return result;
}

void CheckDialogResult(HRESULT hr) {
    if (hr == E_OUTOFMEMORY) AfxThrowMemoryException();
    if (FAILED(hr)) AfxThrowInvalidArgException();
}

ComOwner<IShellItem> ParseShellItem(const wchar_t* name) {
    IShellItem* item = nullptr;
    if (name && *name)
        ::SHCreateItemFromParsingName(name, nullptr, IID_PPV_ARGS(&item));
    return ComOwner<IShellItem>(item);
}

std::wstring ItemPath(IShellItem* item, BOOL allowVirtual) {
    wchar_t* text = nullptr;
    if (!item) AfxThrowInvalidArgException();
    HRESULT hr = item->GetDisplayName(SIGDN_FILESYSPATH, &text);
    if (FAILED(hr) && allowVirtual)
        hr = item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &text);
    ShellString path(text, ::CoTaskMemFree);
    CheckDialogResult(hr);
    if (!path) AfxThrowInvalidArgException();
    return path.get();
}

size_t NameOffset(const std::wstring& path) {
    const auto slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? 0 : slash + 1;
}

// A multi-selection uses the Explorer layout "directory\0name1\0name2\0\0".
// Build it separately so a short caller-provided buffer is never half updated.
void StorePaths(OPENFILENAMEW& ofn, const std::vector<std::wstring>& paths) {
    if (paths.empty()) return;
    const auto& first = paths.front();
    size_t fileOffset = NameOffset(first);
    const auto name = first.substr(fileOffset);
    std::wstring data;
    size_t extension = 0;
    if (paths.size() == 1) {
        data = first;
        const auto dot = name.find_last_of(L'.');
        if (dot != std::wstring::npos) extension = fileOffset + dot + 1;
    } else {
        const auto directory = first.substr(0, fileOffset);
        data = directory;
        if (data.size() > 1 && data[data.size()-2] != L':') data.pop_back();
        fileOffset = data.size() + 1;
        for (const auto& path : paths) {
            data.push_back(L'\0');
            // Shell libraries can contain files in several different directories.
            if (NameOffset(path) == directory.size() &&
                _wcsnicmp(directory.c_str(), path.c_str(), directory.size()) == 0)
                data.append(path, directory.size());
            else
                data.append(path);
        }
        data.push_back(L'\0');
    }
    if (!ofn.lpstrFile || data.size() >= ofn.nMaxFile ||
        fileOffset > USHRT_MAX || extension > USHRT_MAX)
        AfxThrowInvalidArgException();
    std::wmemcpy(ofn.lpstrFile, data.c_str(), data.size() + 1);
    if (data.size() + 1 < ofn.nMaxFile) ofn.lpstrFile[data.size() + 1] = 0;
    ofn.nFileOffset = static_cast<WORD>(fileOffset);
    ofn.nFileExtension = static_cast<WORD>(extension);
    if (ofn.lpstrFileTitle && ofn.nMaxFileTitle)
        wcsncpy_s(ofn.lpstrFileTitle, ofn.nMaxFileTitle, name.c_str(), _TRUNCATE);
}

// Keep a copy of the default extension without changing the public object
// layout. Extra bytes requested through dwSize follow the OPENFILENAME.
struct DialogData {
    CString extension;
    OPENFILENAMEW ofn;
    static DialogData* From(OPENFILENAMEW* ofn) {
        return reinterpret_cast<DialogData*>(reinterpret_cast<BYTE*>(ofn) - offsetof(DialogData, ofn));
    }
};

std::wstring FileBuffer(const OPENFILENAMEW& ofn) {
    if (!ofn.lpstrFile) return {};
    return {ofn.lpstrFile, wcsnlen(ofn.lpstrFile, ofn.nMaxFile)};
}
}

// Symbol: ??0CFileDialog@@QEAA@HPEB_W0K0PEAVCWnd@@KH@Z
CFileDialog::CFileDialog(BOOL open, const wchar_t* defExt, const wchar_t* fileName,
                         DWORD flags, const wchar_t* filter, CWnd* parent,
                         DWORD size, BOOL vista)
    : m_pOFN(nullptr), m_bVistaStyle(FALSE), m_bPickFoldersMode(FALSE),
      m_bPickNonFileSysFoldersMode(FALSE), m_dwCookie(0), m_pIFileDialog(nullptr),
      m_pIFileDialogCustomize(nullptr), m_bOpenFileDialog(open), m_szFileTitle{},
      m_szFileName{}, m_pofnTemp(nullptr), m_bFileTypesSet(FALSE) {
    static_assert(offsetof(CFileDialog, m_pOFN) == 0x130);
    static_assert(offsetof(CFileDialog, m_pIFileDialog) == 0x148);
    static_assert(offsetof(CFileDialog, m_szFileTitle) == 0x168);
    static_assert(offsetof(CFileDialog, m_szFileName) == 0x368);
    static_assert(offsetof(CFileDialog, m_xFileDialogEvents) == 0x580);
    static_assert(offsetof(CFileDialog, m_xFileDialogControlEvents) == 0x588);

    if (size == 0) size = sizeof(OPENFILENAMEW);
    if (size < OPENFILENAME_SIZE_VERSION_400W) AfxThrowInvalidArgException();
    m_pParentWnd = parent;
    if (fileName) wcsncpy_s(m_szFileName, fileName, _TRUNCATE);
    if (filter && *filter) {
        m_strFilter = filter;
        m_strFilter += L'|';
        const int length = m_strFilter.GetLength();
        wchar_t* buffer = m_strFilter.GetBuffer();
        for (int i = 0; i < length; ++i)
            if (buffer[i] == L'|') buffer[i] = 0;
        m_strFilter.ReleaseBuffer(length);
    }

    const size_t extra = size > sizeof(OPENFILENAMEW) ? size - sizeof(OPENFILENAMEW) : 0;
    std::unique_ptr<void, decltype(&std::free)> storage(
        std::calloc(1, sizeof(DialogData) + extra), std::free);
    if (!storage) AfxThrowMemoryException();
    auto* data = ::new (storage.get()) DialogData{CString(defExt), {}};
    auto& ofn = data->ofn;
    ofn.lStructSize = size;
    ofn.hwndOwner = parent ? parent->GetSafeHwnd() : nullptr;
    ofn.hInstance = AfxGetResourceHandle();
    ofn.lpstrDefExt = defExt ? data->extension.GetString() : nullptr;
    ofn.lpstrFile = m_szFileName;
    ofn.nMaxFile = _countof(m_szFileName);
    ofn.lpstrFileTitle = m_szFileTitle;
    ofn.nMaxFileTitle = _countof(m_szFileTitle);
    ofn.lpstrFilter = m_strFilter.IsEmpty() ? nullptr : m_strFilter.GetString();
    ofn.nFilterIndex = 1;
    ofn.Flags = flags | OFN_EXPLORER | OFN_ENABLEHOOK | OFN_ENABLESIZING;
    ofn.lpfnHook = FileDialogHook;
    m_pOFN = &ofn;
    storage.release();

    if (!vista || FAILED(::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return;
    const CLSID& clsid = open ? CLSID_FileOpenDialog : CLSID_FileSaveDialog;
    if (SUCCEEDED(::CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER,
                                     IID_PPV_ARGS(&m_pIFileDialog)))) {
        if (SUCCEEDED(m_pIFileDialog->Advise(&m_xFileDialogEvents, &m_dwCookie))) {
            m_pIFileDialogCustomize = Query<IFileDialogCustomize>(m_pIFileDialog);
            m_bVistaStyle = TRUE;
            return;
        }
        m_pIFileDialog->Release();
        m_pIFileDialog = nullptr;
    }
    ::CoUninitialize();
}

CFileDialog::~CFileDialog() {
    if (m_bVistaStyle) {
        m_pIFileDialog->Unadvise(m_dwCookie);
        if (m_pIFileDialogCustomize) m_pIFileDialogCustomize->Release();
        m_pIFileDialog->Release();
        ::CoUninitialize();
    }
    auto* data = DialogData::From(m_pOFN);
    data->~DialogData();
    std::free(data);
}

// Symbol: ?GetOFN@CFileDialog@@QEAAAEAUtagOFNW@@XZ
OPENFILENAMEW& CFileDialog::GetOFN() { return *m_pOFN; }
// Symbol: ?GetOFN@CFileDialog@@QEBAAEBUtagOFNW@@XZ
const OPENFILENAMEW& CFileDialog::GetOFN() const { return *m_pOFN; }

void CFileDialog::SetDefExt(const wchar_t* extension) {
    auto& value = DialogData::From(m_pOFN)->extension;
    value = extension;
    m_pOFN->lpstrDefExt = extension ? value.GetString() : nullptr;
    if (m_bVistaStyle) m_pIFileDialog->SetDefaultExtension(value.GetString());
    else if (m_hWnd) ::SendMessageW(::GetParent(m_hWnd), CDM_SETDEFEXT, 0,
                                    reinterpret_cast<LPARAM>(m_pOFN->lpstrDefExt));
}

// Symbol: ?SetTemplate@CFileDialog@@QEAAXPEB_W0@Z
void CFileDialog::SetTemplate(const wchar_t* win3, const wchar_t* win4) {
    if (m_bVistaStyle) AfxThrowNotSupportedException();
    m_pOFN->lpTemplateName = (m_pOFN->Flags & OFN_EXPLORER) ? win4 : win3;
    m_pOFN->Flags |= OFN_ENABLETEMPLATE;
}

// Symbol: ?DoModal@CFileDialog@@UEAA_JXZ
INT_PTR CFileDialog::DoModal() {
    auto& ofn = *m_pOFN;
    if (!ofn.lpstrFile || !ofn.nMaxFile) return IDCANCEL;
    if (m_bVistaStyle) {
        ApplyOFNToShellDialog();
        // OnFileOk updates the caller's OFN before invoking OnFileNameOK.
        const HRESULT hr = m_pIFileDialog->Show(ofn.hwndOwner);
        m_hWnd = nullptr;
        return hr == S_OK ? IDOK : IDCANCEL;
    }
    if (m_bPickFoldersMode) return IDCANCEL;
    const auto savedData = ofn.lCustData;
    if (ofn.lpfnHook == FileDialogHook) ofn.lCustData = reinterpret_cast<LPARAM>(this);
    const BOOL chosen = m_bOpenFileDialog ? ::GetOpenFileNameW(&ofn) : ::GetSaveFileNameW(&ofn);
    ofn.lCustData = savedData;
    m_hWnd = nullptr;
    return chosen ? IDOK : IDCANCEL;
}

UINT_PTR CALLBACK CFileDialog::FileDialogHook(HWND window, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_INITDIALOG) {
        const auto* ofn = reinterpret_cast<OPENFILENAMEW*>(lParam);
        auto* self = reinterpret_cast<CFileDialog*>(ofn->lCustData);
        self->m_hWnd = window;
        ::SetWindowLongPtrW(window, DWLP_USER, ofn->lCustData);
        return TRUE;
    }
    auto* self = reinterpret_cast<CFileDialog*>(::GetWindowLongPtrW(window, DWLP_USER));
    if (self && msg == WM_NOTIFY) {
        LRESULT result = 0;
        if (self->OnNotify(wParam, lParam, &result)) {
            ::SetWindowLongPtrW(window, DWLP_MSGRESULT, result);
            return TRUE;
        }
    }
    return FALSE;
}

// Symbol: ?OnNotify@CFileDialog@@MEAAH_K_JPEA_J@Z
BOOL CFileDialog::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* result) {
    const auto* notify = reinterpret_cast<OFNOTIFYW*>(lParam);
    if (!notify || !result) return FALSE;
    *result = 0;
    switch (notify->hdr.code) {
    case CDN_INITDONE: OnInitDone(); break;
    case CDN_SELCHANGE: OnFileNameChange(); break;
    case CDN_FOLDERCHANGE: OnFolderChange(); break;
    case CDN_TYPECHANGE: OnTypeChange(); break;
    case CDN_SHAREVIOLATION: *result = OnShareViolation(notify->pszFile); break;
    case CDN_FILEOK: {
        m_pofnTemp = notify->lpOFN;
        *result = OnFileNameOK();
        m_pofnTemp = nullptr;
        break;
    }
    default: return CDialog::OnNotify(wParam, lParam, result);
    }
    return TRUE;
}

// Symbol: ?OnInitDone@CFileDialog@@MEAAXXZ
void CFileDialog::OnInitDone() {
    if (auto* parent = CWnd::FromHandle(::GetParent(m_hWnd))) parent->CenterWindow(nullptr);
}

// Symbol: ?SetControlText@CFileDialog@@QEAAXHPEB_W@Z
void CFileDialog::SetControlText(int id, const wchar_t* text) {
    if (m_pIFileDialogCustomize) m_pIFileDialogCustomize->SetControlLabel(id, text);
    else if (m_hWnd) ::SendMessageW(::GetParent(m_hWnd), CDM_SETCONTROLTEXT, id, reinterpret_cast<LPARAM>(text));
}

// Symbol: ?HideControl@CFileDialog@@QEAAXH@Z
void CFileDialog::HideControl(int id) {
    if (m_pIFileDialogCustomize) {
        CDCONTROLSTATEF state;
        if (SUCCEEDED(m_pIFileDialogCustomize->GetControlState(id, &state)))
            m_pIFileDialogCustomize->SetControlState(id, state & ~CDCS_VISIBLE);
    } else if (m_hWnd) {
        ::SendMessageW(::GetParent(m_hWnd), CDM_HIDECONTROL, id, 0);
    }
}

// Symbol: ?GetNextPathName@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAPEAU__POSITION@@@Z
CString CFileDialog::GetNextPathName(__POSITION*& pos) const {
    const auto& ofn = m_pofnTemp ? *m_pofnTemp : *m_pOFN;
    const auto* begin = ofn.lpstrFile;
    auto* next = reinterpret_cast<const wchar_t*>(pos);
    pos = nullptr;
    if (!begin || !next || next < begin || next >= begin + ofn.nMaxFile) return {};
    const auto* end = begin + ofn.nMaxFile;
    const size_t first = wcsnlen(begin, ofn.nMaxFile);
    if (first == ofn.nMaxFile) return {};
    if (!(ofn.Flags & OFN_ALLOWMULTISELECT)) return CString(begin);
    // Pre-Explorer common dialogs return short names separated by spaces.
    const bool explorer = (ofn.Flags & OFN_EXPLORER) != 0;
    const auto* separator = explorer ? begin + first : std::wcschr(begin, L' ');
    if (!separator || separator + 1 >= end || !separator[1]) return CString(begin);
    if (next == begin) next = separator + 1;
    const size_t available = wcsnlen(next, end - next);
    if (!available || next + available == end) return {};
    const auto* space = explorer ? nullptr : std::wcschr(next, L' ');
    const size_t length = space ? space - next : available;
    std::wstring path;
    if (next[0] != L'\\' && next[0] != L'/' && (length < 2 || next[1] != L':')) {
        path.assign(begin, separator);
        if (!path.empty() && path.back() != L'\\' && path.back() != L'/') path += L'\\';
    }
    path.append(next, length);
    next += length + 1;
    if ((explorer || space) && next < end && *next) pos = reinterpret_cast<__POSITION*>(const_cast<wchar_t*>(next));
    return CString(path.c_str());
}

// Symbol: ?GetPathName@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetPathName() const {
    if (m_hWnd && !m_bVistaStyle && !m_pofnTemp) {
        wchar_t path[MAX_PATH]{};
        if (::SendMessageW(::GetParent(m_hWnd), CDM_GETFILEPATH, _countof(path),
                           reinterpret_cast<LPARAM>(path)) > 0) return CString(path);
    }
    auto* pos = reinterpret_cast<__POSITION*>((m_pofnTemp ? m_pofnTemp : m_pOFN)->lpstrFile);
    return GetNextPathName(pos);
}

// Symbol: ?GetFileName@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetFileName() const {
    if (m_hWnd && !m_pofnTemp) {
        if (m_bVistaStyle) {
            wchar_t* name = nullptr;
            if (SUCCEEDED(m_pIFileDialog->GetFileName(&name))) {
                ShellString result(name, ::CoTaskMemFree);
                return CString(result.get());
            }
        } else {
            const std::wstring path = GetPathName().GetString();
            return CString(path.c_str() + NameOffset(path));
        }
    }
    const auto& ofn = m_pofnTemp ? *m_pofnTemp : *m_pOFN;
    if (!ofn.lpstrFileTitle) return {};
    return CString(ofn.lpstrFileTitle, static_cast<int>(wcsnlen(ofn.lpstrFileTitle, ofn.nMaxFileTitle)));
}

// Symbol: ?GetFileExt@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetFileExt() const {
    const auto& ofn = m_pofnTemp ? *m_pofnTemp : *m_pOFN;
    if (!m_bVistaStyle && (!m_hWnd || m_pofnTemp)) {
        const auto path = FileBuffer(ofn);
        return ofn.nFileExtension && ofn.nFileExtension < path.size()
            ? CString(path.c_str() + ofn.nFileExtension) : CString();
    }
    const std::wstring path = (m_hWnd ? GetFileName() : GetPathName()).GetString();
    const auto dot = path.find_last_of(L'.');
    return dot != std::wstring::npos && dot >= NameOffset(path) ? CString(path.c_str() + dot + 1) : CString();
}

// Symbol: ?GetFileTitle@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetFileTitle() const {
    const CString name = GetFileName();
    const auto* dot = std::wcsrchr(name.GetString(), L'.');
    return dot ? name.Left(static_cast<int>(dot - name.GetString())) : name;
}

// Symbol: ?GetFolderPath@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetFolderPath() const {
    if (m_hWnd && m_bVistaStyle) {
        IShellItem* folder = nullptr;
        if (SUCCEEDED(m_pIFileDialog->GetFolder(&folder)) && folder) {
            ComOwner<IShellItem> owner(folder);
            return CString(ItemPath(folder, m_bPickNonFileSysFoldersMode).c_str());
        }
    } else if (m_hWnd) {
        wchar_t folder[MAX_PATH]{};
        if (::SendMessageW(::GetParent(m_hWnd), CDM_GETFOLDERPATH, _countof(folder),
                           reinterpret_cast<LPARAM>(folder)) > 0) return CString(folder);
    }
    const std::wstring path = GetPathName().GetString();
    size_t offset = NameOffset(path);
    if (offset > 1 && path[offset - 2] != L':') --offset;
    return CString(path.c_str(), static_cast<int>(offset));
}

// Symbol: ?GetIFileDialogCustomize@CFileDialog@@QEAAPEAUIFileDialogCustomize@@XZ
IFileDialogCustomize* CFileDialog::GetIFileDialogCustomize() {
    return Query<IFileDialogCustomize>(m_pIFileDialog);
}

// Symbol: ?GetIFileOpenDialog@CFileDialog@@QEAAPEAUIFileOpenDialog@@XZ
IFileOpenDialog* CFileDialog::GetIFileOpenDialog() {
    return Query<IFileOpenDialog>(m_pIFileDialog);
}

// Symbol: ?GetIFileSaveDialog@CFileDialog@@QEAAPEAUIFileSaveDialog@@XZ
IFileSaveDialog* CFileDialog::GetIFileSaveDialog() {
    return Query<IFileSaveDialog>(m_pIFileDialog);
}

// Symbol: ?AddPlace@CFileDialog@@QEAAXPEAUIShellItem@@W4FDAP@@@Z
void CFileDialog::AddPlace(IShellItem* item, FDAP where) {
    if (!m_bVistaStyle) return;
    if (!item) AfxThrowInvalidArgException();
    CheckDialogResult(m_pIFileDialog->AddPlace(item, where));
}

// Symbol: ?AddPlace@CFileDialog@@QEAAXPEB_WW4FDAP@@@Z
void CFileDialog::AddPlace(const wchar_t* folder, FDAP where) {
    if (m_bVistaStyle) AddPlace(ParseShellItem(folder).get(), where);
}

// Symbol: ?GetResult@CFileDialog@@QEAAPEAUIShellItem@@XZ
IShellItem* CFileDialog::GetResult() {
    if (!m_bVistaStyle) return nullptr;
    IShellItem* result = nullptr;
    if (SUCCEEDED(m_pIFileDialog->GetResult(&result))) return result;
    auto item = ParseShellItem(GetPathName().GetString());
    if (!item) AfxThrowInvalidArgException();
    return item.release();
}

// Symbol: ?GetResults@CFileDialog@@QEAAPEAUIShellItemArray@@XZ
IShellItemArray* CFileDialog::GetResults() {
    if (!m_bVistaStyle) return nullptr;
    ComOwner<IFileOpenDialog> open(GetIFileOpenDialog());
    if (!open) AfxThrowInvalidArgException();
    IShellItemArray* results = nullptr;
    CheckDialogResult(open->GetResults(&results));
    return results;
}

// Symbol: ?SetProperties@CFileDialog@@QEAAHPEB_W@Z
BOOL CFileDialog::SetProperties(const wchar_t* list) {
    if (!list || !*list) return FALSE;
    ComOwner<IFileSaveDialog> save(GetIFileSaveDialog());
    if (!save) return FALSE;
    IPropertyDescriptionList* properties = nullptr;
    if (FAILED(::PSGetPropertyDescriptionListFromString(list, IID_PPV_ARGS(&properties)))) return FALSE;
    ComOwner<IPropertyDescriptionList> owner(properties);
    return SUCCEEDED(save->SetCollectedProperties(properties, TRUE));
}

// Symbol: ?ApplyOFNToShellDialog@CFileDialog@@QEAAXXZ
void CFileDialog::ApplyOFNToShellDialog() {
    if (!m_bVistaStyle) return;
    const auto& ofn = *m_pOFN;
    auto& dialog = *m_pIFileDialog;
    if (ofn.lpstrTitle) CheckDialogResult(dialog.SetTitle(ofn.lpstrTitle));
    if (ofn.lpstrDefExt) CheckDialogResult(dialog.SetDefaultExtension(ofn.lpstrDefExt));

    if (!m_bPickFoldersMode && ofn.lpstrFilter && *ofn.lpstrFilter) {
        if (!m_bFileTypesSet) {
            std::vector<COMDLG_FILTERSPEC> types;
            for (auto* name = ofn.lpstrFilter; *name; ) {
                const auto* spec = name + std::wcslen(name) + 1;
                if (!*spec) AfxThrowInvalidArgException();
                types.push_back({name, spec});
                name = spec + std::wcslen(spec) + 1;
            }
            CheckDialogResult(dialog.SetFileTypes(static_cast<UINT>(types.size()), types.data()));
            m_bFileTypesSet = TRUE;
        }
        CheckDialogResult(dialog.SetFileTypeIndex(ofn.nFilterIndex ? ofn.nFilterIndex : 1));
    }

    // Only the matching OFN flags have the same meaning in FILEOPENDIALOGOPTIONS.
    constexpr DWORD shared = OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR | OFN_NOVALIDATE |
        OFN_ALLOWMULTISELECT | OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_CREATEPROMPT |
        OFN_SHAREAWARE | OFN_NOREADONLYRETURN | OFN_NOTESTFILECREATE | OFN_NODEREFERENCELINKS |
        OFN_DONTADDTORECENT | OFN_FORCESHOWHIDDEN;
    FILEOPENDIALOGOPTIONS options = 0;
    CheckDialogResult(dialog.GetOptions(&options));
    options = (options & ~shared) | (ofn.Flags & shared);
    if (!m_bOpenFileDialog) options &= ~FOS_ALLOWMULTISELECT;
    if (m_bPickFoldersMode) options |= FOS_PICKFOLDERS;
    if (m_bPickNonFileSysFoldersMode) options &= ~FOS_FORCEFILESYSTEM;
    else options |= FOS_FORCEFILESYSTEM;
    CheckDialogResult(dialog.SetOptions(options));

    const auto path = FileBuffer(ofn);
    const auto offset = NameOffset(path);
    auto folder = ParseShellItem(ofn.lpstrInitialDir);
    const bool multiple = (ofn.Flags & OFN_ALLOWMULTISELECT) && ofn.nFileOffset > path.size();
    if (!folder && !path.empty()) {
        if (m_bPickFoldersMode || multiple) folder = ParseShellItem(path.c_str());
        else if (offset) folder = ParseShellItem(path.substr(0, offset).c_str());
    }
    if (folder) CheckDialogResult(dialog.SetFolder(folder.get()));
    if (!path.empty() && !multiple && !m_bPickFoldersMode)
        CheckDialogResult(dialog.SetFileName(path.c_str() + offset));
}

// Symbol: ?UpdateOFNFromShellDialog@CFileDialog@@UEAAXXZ
void CFileDialog::UpdateOFNFromShellDialog() {
    if (!m_bVistaStyle) return;
    std::vector<std::wstring> paths;
    IShellItem* item = nullptr;
    if (SUCCEEDED(m_pIFileDialog->GetResult(&item)) && item) {
        ComOwner<IShellItem> owner(item);
        if (ComOwner<IFileSaveDialog> save{GetIFileSaveDialog()}) {
            IPropertyStore* properties = nullptr;
            if (SUCCEEDED(save->GetProperties(&properties)) && properties) {
                ComOwner<IPropertyStore> store(properties);
                save->ApplyProperties(item, properties, m_hWnd, nullptr);
            }
        }
        paths.push_back(ItemPath(item, m_bPickNonFileSysFoldersMode));
    } else if (m_pOFN->Flags & OFN_ALLOWMULTISELECT) {
        ComOwner<IFileOpenDialog> open(GetIFileOpenDialog());
        IShellItemArray* array = nullptr;
        if (!open || FAILED(open->GetResults(&array)) || !array) return;
        ComOwner<IShellItemArray> results(array);
        DWORD count = 0;
        CheckDialogResult(results->GetCount(&count));
        for (DWORD i = 0; i < count; ++i) {
            IShellItem* selected = nullptr;
            CheckDialogResult(results->GetItemAt(i, &selected));
            ComOwner<IShellItem> owner(selected);
            paths.push_back(ItemPath(selected, m_bPickNonFileSysFoldersMode));
        }
    }
    StorePaths(*m_pOFN, paths);
}

// IFileDialogCustomize owns controls and their state across calls to Show.
// A classic dialog has no shell controls.
// Symbol: ?AddCheckButton@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
HRESULT CFileDialog::AddCheckButton(DWORD id, const CString& label, BOOL checked) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddCheckButton(id, label.GetString(), checked) : E_NOTIMPL;
}

// Symbol: ?AddComboBox@CFileDialog@@QEAAJK@Z
HRESULT CFileDialog::AddComboBox(DWORD id) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddComboBox(id) : E_NOTIMPL;
}

// Symbol: ?AddControlItem@CFileDialog@@QEAAJKKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::AddControlItem(DWORD id, DWORD item, const CString& label) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddControlItem(id, item, label.GetString()) : E_NOTIMPL;
}

// Symbol: ?AddEditBox@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::AddEditBox(DWORD id, const CString& text) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddEditBox(id, text.GetString()) : E_NOTIMPL;
}

// Symbol: ?AddMenu@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::AddMenu(DWORD id, const CString& label) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddMenu(id, label.GetString()) : E_NOTIMPL;
}

// Symbol: ?AddPushButton@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::AddPushButton(DWORD id, const CString& label) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddPushButton(id, label.GetString()) : E_NOTIMPL;
}

// Symbol: ?AddRadioButtonList@CFileDialog@@QEAAJK@Z
HRESULT CFileDialog::AddRadioButtonList(DWORD id) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddRadioButtonList(id) : E_NOTIMPL;
}

// Symbol: ?AddSeparator@CFileDialog@@QEAAJK@Z
HRESULT CFileDialog::AddSeparator(DWORD id) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddSeparator(id) : E_NOTIMPL;
}

// Symbol: ?AddText@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::AddText(DWORD id, const CString& text) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->AddText(id, text.GetString()) : E_NOTIMPL;
}

// Symbol: ?EnableOpenDropDown@CFileDialog@@QEAAJK@Z
HRESULT CFileDialog::EnableOpenDropDown(DWORD id) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->EnableOpenDropDown(id) : E_NOTIMPL;
}

// Symbol: ?EndVisualGroup@CFileDialog@@QEAAJXZ
HRESULT CFileDialog::EndVisualGroup() {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->EndVisualGroup() : E_NOTIMPL;
}

// Symbol: ?GetCheckButtonState@CFileDialog@@QEAAJKAEAH@Z
HRESULT CFileDialog::GetCheckButtonState(DWORD id, BOOL& checked) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->GetCheckButtonState(id, &checked) : E_NOTIMPL;
}

// Symbol: ?GetControlItemState@CFileDialog@@QEAAJKKAEAW4CDCONTROLSTATEF@@@Z
HRESULT CFileDialog::GetControlItemState(DWORD id, DWORD item, CDCONTROLSTATEF& state) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->GetControlItemState(id, item, &state) : E_NOTIMPL;
}

// Symbol: ?GetControlState@CFileDialog@@QEAAJKAEAW4CDCONTROLSTATEF@@@Z
HRESULT CFileDialog::GetControlState(DWORD id, CDCONTROLSTATEF& state) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->GetControlState(id, &state) : E_NOTIMPL;
}

// Symbol: ?GetSelectedControlItem@CFileDialog@@QEAAJKAEAK@Z
HRESULT CFileDialog::GetSelectedControlItem(DWORD id, DWORD& item) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->GetSelectedControlItem(id, &item) : E_NOTIMPL;
}

// Symbol: ?MakeProminent@CFileDialog@@QEAAJK@Z
HRESULT CFileDialog::MakeProminent(DWORD id) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->MakeProminent(id) : E_NOTIMPL;
}

// Symbol: ?RemoveControlItem@CFileDialog@@QEAAJKK@Z
HRESULT CFileDialog::RemoveControlItem(DWORD id, DWORD item) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->RemoveControlItem(id, item) : E_NOTIMPL;
}

// Symbol: ?SetCheckButtonState@CFileDialog@@QEAAJKH@Z
HRESULT CFileDialog::SetCheckButtonState(DWORD id, BOOL checked) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->SetCheckButtonState(id, checked) : E_NOTIMPL;
}

// Symbol: ?SetControlItemState@CFileDialog@@QEAAJKKW4CDCONTROLSTATEF@@@Z
HRESULT CFileDialog::SetControlItemState(DWORD id, DWORD item, CDCONTROLSTATEF state) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->SetControlItemState(id, item, state) : E_NOTIMPL;
}

// Symbol: ?SetControlItemText@CFileDialog@@QEAAJKKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::SetControlItemText(DWORD id, DWORD item, const CString& text) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->SetControlItemText(id, item, text.GetString()) : E_NOTIMPL;
}

// Symbol: ?SetControlLabel@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::SetControlLabel(DWORD id, const CString& label) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->SetControlLabel(id, label.GetString()) : E_NOTIMPL;
}

// Symbol: ?SetControlState@CFileDialog@@QEAAJKW4CDCONTROLSTATEF@@@Z
HRESULT CFileDialog::SetControlState(DWORD id, CDCONTROLSTATEF state) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->SetControlState(id, state) : E_NOTIMPL;
}

// Symbol: ?SetEditBoxText@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::SetEditBoxText(DWORD id, const CString& text) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->SetEditBoxText(id, text.GetString()) : E_NOTIMPL;
}

// Symbol: ?SetSelectedControlItem@CFileDialog@@QEAAJKK@Z
HRESULT CFileDialog::SetSelectedControlItem(DWORD id, DWORD item) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->SetSelectedControlItem(id, item) : E_NOTIMPL;
}

// Symbol: ?StartVisualGroup@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::StartVisualGroup(DWORD id, const CString& label) {
    return m_pIFileDialogCustomize ? m_pIFileDialogCustomize->StartVisualGroup(id, label.GetString()) : E_NOTIMPL;
}

// Symbol: ?GetEditBoxText@CFileDialog@@QEAAJKAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
HRESULT CFileDialog::GetEditBoxText(DWORD id, CString& text) {
    if (!m_pIFileDialogCustomize) return E_NOTIMPL;
    wchar_t* value = nullptr;
    HRESULT hr = m_pIFileDialogCustomize->GetEditBoxText(id, &value);
    ShellString owner(value, ::CoTaskMemFree);
    if (SUCCEEDED(hr)) text = value;
    return hr;
}

// Both interface parts share CCmdTarget's identity and controlling unknown.
// Symbol: ?GetThisInterfaceMap@CFileDialog@@KAPEBUAFX_INTERFACEMAP@@XZ
const AFX_INTERFACEMAP* AFXAPI CFileDialog::GetThisInterfaceMap() {
    static const AFX_INTERFACEMAP_ENTRY entries[] = {
        {&__uuidof(IFileDialogEvents), offsetof(CFileDialog, m_xFileDialogEvents)},
        {&__uuidof(IFileDialogControlEvents), offsetof(CFileDialog, m_xFileDialogControlEvents)},
        {nullptr, SIZE_MAX}
    };
    static const AFX_INTERFACEMAP map = {CWnd::GetThisInterfaceMap, entries};
    return &map;
}

// Symbol: ?GetInterfaceMap@CFileDialog@@MEBAPEBUAFX_INTERFACEMAP@@XZ
const AFX_INTERFACEMAP* CFileDialog::GetInterfaceMap() const { return GetThisInterfaceMap(); }

CFileDialog* CFileDialog::XFileDialogEvents::Owner() {
    return CONTAINING_RECORD(this, CFileDialog, m_xFileDialogEvents);
}

STDMETHODIMP CFileDialog::XFileDialogEvents::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Owner(), &iid, result);
}
STDMETHODIMP_(ULONG) CFileDialog::XFileDialogEvents::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Owner());
}
STDMETHODIMP_(ULONG) CFileDialog::XFileDialogEvents::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Owner());
}

CFileDialog* CFileDialog::XFileDialogControlEvents::Owner() {
    return CONTAINING_RECORD(this, CFileDialog, m_xFileDialogControlEvents);
}

STDMETHODIMP CFileDialog::XFileDialogControlEvents::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Owner(), &iid, result);
}
STDMETHODIMP_(ULONG) CFileDialog::XFileDialogControlEvents::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Owner());
}
STDMETHODIMP_(ULONG) CFileDialog::XFileDialogControlEvents::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Owner());
}

// Symbol: ?OnFileOk@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
STDMETHODIMP CFileDialog::XFileDialogEvents::OnFileOk(IFileDialog*) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    try {
        self->UpdateOFNFromShellDialog();
        return self->OnFileNameOK() ? S_FALSE : S_OK;
    } catch (CException* error) {
        // Do not accept a selection that does not fit the caller's buffer.
        if (error) error->Delete();
        return S_FALSE;
    } catch (const std::bad_alloc&) {
        return E_OUTOFMEMORY;
    }
}

// Symbol: ?OnFolderChange@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
STDMETHODIMP CFileDialog::XFileDialogEvents::OnFolderChange(IFileDialog* dialog) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    if (!self->m_hWnd) {
        if (ComOwner<IOleWindow> window{Query<IOleWindow>(dialog)})
            window->GetWindow(&self->m_hWnd);
    }
    self->OnFolderChange();
    return S_OK;
}

// Symbol: ?OnSelectionChange@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
STDMETHODIMP CFileDialog::XFileDialogEvents::OnSelectionChange(IFileDialog*) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    self->OnFileNameChange();
    return S_OK;
}

// Symbol: ?OnShareViolation@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@PEAUIShellItem@@PEAW4FDE_SHAREVIOLATION_RESPONSE@@@Z
STDMETHODIMP CFileDialog::XFileDialogEvents::OnShareViolation(
        IFileDialog*, IShellItem* item, FDE_SHAREVIOLATION_RESPONSE* response) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    if (!item || !response) return E_POINTER;
    wchar_t* text = nullptr;
    HRESULT hr = item->GetDisplayName(SIGDN_FILESYSPATH, &text);
    if (FAILED(hr)) return hr;
    ShellString path(text, ::CoTaskMemFree);
    const UINT action = self->OnShareViolation(path.get());
    *response = action <= FDESVR_REFUSE ? static_cast<FDE_SHAREVIOLATION_RESPONSE>(action) : FDESVR_DEFAULT;
    return S_OK;
}

// Symbol: ?OnTypeChange@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
STDMETHODIMP CFileDialog::XFileDialogEvents::OnTypeChange(IFileDialog* dialog) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    UINT index = 0;
    if (self->m_pIFileDialog) dialog = self->m_pIFileDialog;
    if (dialog) dialog->GetFileTypeIndex(&index);
    self->m_pOFN->nFilterIndex = index;
    self->OnTypeChange();
    return S_OK;
}

// Symbol: ?OnFolderChanging@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@PEAUIShellItem@@@Z
STDMETHODIMP CFileDialog::XFileDialogEvents::OnFolderChanging(IFileDialog*, IShellItem*) {
    CmdTargetModuleScope module(Owner()->m_pModuleState);
    return S_OK;
}

// Symbol: ?OnHelp@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
STDMETHODIMP CFileDialog::XFileDialogEvents::OnHelp(IFileDialog*) {
    CmdTargetModuleScope module(Owner()->m_pModuleState);
    return S_OK;
}

// Symbol: ?OnOverwrite@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@PEAUIShellItem@@PEAW4FDE_OVERWRITE_RESPONSE@@@Z
STDMETHODIMP CFileDialog::XFileDialogEvents::OnOverwrite(
        IFileDialog*, IShellItem*, FDE_OVERWRITE_RESPONSE*) {
    CmdTargetModuleScope module(Owner()->m_pModuleState);
    return S_OK;
}

// Symbol: ?OnItemSelected@XFileDialogControlEvents@CFileDialog@@UEAAJPEAUIFileDialogCustomize@@KK@Z
STDMETHODIMP CFileDialog::XFileDialogControlEvents::OnItemSelected(
        IFileDialogCustomize*, DWORD id, DWORD item) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    self->OnItemSelected(id, item);
    return S_OK;
}

// Symbol: ?OnButtonClicked@XFileDialogControlEvents@CFileDialog@@UEAAJPEAUIFileDialogCustomize@@K@Z
STDMETHODIMP CFileDialog::XFileDialogControlEvents::OnButtonClicked(
        IFileDialogCustomize*, DWORD id) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    self->OnButtonClicked(id);
    return S_OK;
}

// Symbol: ?OnCheckButtonToggled@XFileDialogControlEvents@CFileDialog@@UEAAJPEAUIFileDialogCustomize@@KH@Z
STDMETHODIMP CFileDialog::XFileDialogControlEvents::OnCheckButtonToggled(
        IFileDialogCustomize*, DWORD id, BOOL checked) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    self->OnCheckButtonToggled(id, checked);
    return S_OK;
}

// Symbol: ?OnControlActivating@XFileDialogControlEvents@CFileDialog@@UEAAJPEAUIFileDialogCustomize@@K@Z
STDMETHODIMP CFileDialog::XFileDialogControlEvents::OnControlActivating(
        IFileDialogCustomize*, DWORD id) {
    auto* self = Owner();
    CmdTargetModuleScope module(self->m_pModuleState);
    self->OnControlActivating(id);
    return S_OK;
}

// The base dialog accepts the file and uses the system share warning.
// Applications override the notification hooks to perform their own work.
// Symbol: ?OnFileNameOK@CFileDialog@@MEAAHXZ
BOOL CFileDialog::OnFileNameOK() { return FALSE; }
// Symbol: ?OnShareViolation@CFileDialog@@MEAAIPEB_W@Z
UINT CFileDialog::OnShareViolation(const wchar_t*) { return OFN_SHAREWARN; }
// Symbol: ?OnLBSelChangedNotify@CFileDialog@@MEAAXIII@Z
void CFileDialog::OnLBSelChangedNotify(UINT, UINT, UINT) {}
// Symbol: ?OnFileNameChange@CFileDialog@@MEAAXXZ
void CFileDialog::OnFileNameChange() {}
// Symbol: ?OnFolderChange@CFileDialog@@MEAAXXZ
void CFileDialog::OnFolderChange() {}
// Symbol: ?OnTypeChange@CFileDialog@@MEAAXXZ
void CFileDialog::OnTypeChange() {}
// Symbol: ?OnItemSelected@CFileDialog@@MEAAXKK@Z
void CFileDialog::OnItemSelected(DWORD, DWORD) {}
// Symbol: ?OnButtonClicked@CFileDialog@@MEAAXK@Z
void CFileDialog::OnButtonClicked(DWORD) {}
// Symbol: ?OnCheckButtonToggled@CFileDialog@@MEAAXKH@Z
void CFileDialog::OnCheckButtonToggled(DWORD, BOOL) {}
// Symbol: ?OnControlActivating@CFileDialog@@MEAAXK@Z
void CFileDialog::OnControlActivating(DWORD) {}

// Symbol: ?GetRuntimeClass@CFileDialog@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* AFXAPI impl__GetRuntimeClass_CFileDialog__UEBAPEAUCRuntimeClass__XZ(
        const CFileDialog*) {
    return CFileDialog::GetThisClass();
}

// Symbol: ?GetThisClass@CFileDialog@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* AFXAPI impl__GetThisClass_CFileDialog__SAPEAUCRuntimeClass__XZ() {
    return CFileDialog::GetThisClass();
}
