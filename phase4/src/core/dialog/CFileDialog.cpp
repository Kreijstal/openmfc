// CFileDialog — OpenMFC implementation.
// Sources: dlgcommon.cpp, global_ctordtor_param.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"
#include "detail/WindowMessageSupport.h"
#include "detail/InterfaceMapsSupport.h"
#include <shlwapi.h>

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
#include <cerrno>
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Shell-dialog fields follow the retail layout, asserted in DlgcommonSupport.h.

// Thunks used by the bodies below (definitions seen in core/window/CWnd.cpp:590
// and core/window/Thunks.cpp:1148).
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" void MS_ABI impl__CenterWindow_CWnd__QEAAXPEAV1__Z(CWnd* pThis, void* pAlternateOwner);
// core/runtime/AFX_MAINTAIN_STATE2.cpp: the module-state scope used by the
// retail XFileDialogEvents callbacks at RVA 0x20ba70 (mfc140u).
extern "C" void* MS_ABI impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(
    void* pThis, AFX_MODULE_STATE* pState);
extern "C" void MS_ABI impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(void* pThis);

// Opaque COM interface types for the nested-class event sinks.  Only pointers
// are passed through, so forward declarations suffice (shobjidl.h is not
// included by this TU).
struct IFileDialog;
struct IFileDialogCustomize;
struct IShellItem;

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowNotSupportedException__YAXXZ();
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);

extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog*);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog*);
extern "C" int MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();
extern "C" void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" int MS_ABI impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(CWnd*,HWND);
extern "C" INT_PTR CALLBACK impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(HWND,UINT,WPARAM,LPARAM);
extern "C" void MS_ABI impl__ApplyOFNToShellDialog_CFileDialog__QEAAXXZ(CFileDialog*);
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CCommonDialog__MEBAPEBUAFX_MSGMAP__XZ(const void*);
extern "C" void MS_ABI impl__OnOK_CCommonDialog__MEAAXXZ(void*);
extern "C" void MS_ABI impl__OnCancel_CCommonDialog__MEAAXXZ(void*);
extern "C" int MS_ABI impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(CWnd*,WPARAM,LPARAM,LRESULT*);
namespace { UINT_PTR CALLBACK FileDialogHook(HWND,UINT,WPARAM,LPARAM); }
namespace {
using openmfc::detail::WindowSlot;
// Retail IID data: 0x34c5d8, 0x34c5e8, 0x34c5f8, 0x34c608, 0x2d9958.
const GUID fileSaveIID = {0x84bccd23,0x5fde,0x4cdb,{0xae,0xa4,0xaf,0x64,0xb8,0x3d,0x78,0xab}};
const GUID shellItemIID = {0x43826d1e,0xe718,0x42ee,{0xbc,0x55,0xa1,0xe2,0x61,0xc3,0x7b,0xfe}};
const GUID fileOpenIID = {0xd57c7288,0xd4ad,0x4768,{0xbe,0x02,0x9d,0x96,0x95,0x32,0xd9,0x60}};
const GUID customizeIID = {0xe6fdd21a,0x163f,0x4975,{0x9c,0x8c,0xa6,0x9f,0x1b,0xa3,0x70,0x34}};

void CheckFileDialogHR(HRESULT hr) {
    if (FAILED(hr)) impl__AfxThrowInvalidArgException__YAXXZ();
}
ULONG ReleaseFileDialogInterface(void* object) {
    return WindowSlot<ULONG (MS_ABI*)(void*)>(object, 2)(object);
}
HRESULT QueryFileDialogInterface(void* object, const GUID& iid, void** out) {
    return WindowSlot<HRESULT (MS_ABI*)(void*, const GUID&, void**)>(object, 0)(object, iid, out);
}
HRESULT SetFileDialogText(void* object, size_t slot, const wchar_t* text) {
    return WindowSlot<HRESULT (MS_ABI*)(void*, const wchar_t*)>(object, slot)(object, text);
}
// Retail helper RVA 0x1cab08: late bind, including the E_FAIL unavailable path.
HRESULT CreateFileDialogShellItem(const wchar_t* path, const GUID& iid, void** out) {
    using CreateItem = HRESULT (WINAPI*)(PCWSTR, IBindCtx*, REFIID, void**);
    static PVOID encoded = nullptr;
    CreateItem create;
    if (!encoded) {
        HMODULE module = GetModuleHandleW(L"shell32.dll");
        if (!module) return E_FAIL;
        create = reinterpret_cast<CreateItem>(GetProcAddress(module, "SHCreateItemFromParsingName"));
        encoded = EncodePointer(reinterpret_cast<PVOID>(create));
    } else {
        create = reinterpret_cast<CreateItem>(DecodePointer(encoded));
    }
    return create ? create(path, nullptr, iid, out) : E_FAIL;
}
struct FileDialogModuleScope {
    alignas(void*) void* storage[2];
    explicit FileDialogModuleScope(CFileDialog* outer) {
        auto* module = *reinterpret_cast<AFX_MODULE_STATE**>(reinterpret_cast<char*>(outer) + 0x38);
        impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(storage, module);
    }
    ~FileDialogModuleScope() { impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(storage); }
};
void InitializeFileDialogShell(CFileDialog* dialog);
void InstallFileDialogCallbacks(CFileDialog* dialog);
}

















// Symbol: ?DoModal@CFileDialog@@UEAA_JXZ
intptr_t CFileDialog::DoModal() {
    // Retail RVA 0x20c0a0.
    size_t length = wcslen(m_pOFN->lpstrFile) + 1;
    memset(m_pOFN->lpstrFile + length,0,(m_pOFN->nMaxFile - length)*sizeof(wchar_t));
    HWND focus = ::GetFocus();
    m_pOFN->hwndOwner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    impl__AfxUnhookWindowCreate__YAHXZ();
    HWND owner = m_pOFN->hwndOwner;
    BOOL disabled = owner && ::IsWindowEnabled(owner);
    if (disabled) ::EnableWindow(owner,FALSE);
    auto* thread = impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
    if (m_bVistaStyle != TRUE && (m_pOFN->Flags & OFN_EXPLORER)) thread->m_pAlternateWndInit = this;
    else impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(this);
    INT_PTR result;
    if (m_bVistaStyle == TRUE) {
        impl__ApplyOFNToShellDialog_CFileDialog__QEAAXXZ(this);
        HRESULT hr = WindowSlot<HRESULT (MS_ABI*)(void*,HWND)>(m_pIFileDialog,3)(m_pIFileDialog,owner);
        result = hr == S_OK ? IDOK : IDCANCEL;
    } else result = m_bOpenFileDialog ? GetOpenFileNameW(m_pOFN) : GetSaveFileNameW(m_pOFN);
    thread->m_pAlternateWndInit = nullptr;
    if (disabled) ::EnableWindow(owner,TRUE);
    if (IsWindow(focus)) ::SetFocus(focus);
    impl__PostModal_CDialog__IEAAXXZ(this);
    return result ? result : IDCANCEL;
}
namespace {
CString LegacyFileDialogText(HWND window, UINT message, bool* succeeded = nullptr) {
    CString text;
    wchar_t* buffer = text.GetBuffer(260);
    LRESULT result = ::SendMessageW(::GetParent(window), message, 260, reinterpret_cast<LPARAM>(buffer));
    if (succeeded) *succeeded = result >= 0;
    if (result < 0) text.ReleaseBuffer(0); else text.ReleaseBuffer();
    return text;
}
}
// Symbol: ?GetPathName@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetPathName() const {
    // Retail RVA 0x20c350: live selection, then OFN fallback.
    if (m_bVistaStyle == TRUE) {
        if (!m_hWnd) return CString(m_pOFN->lpstrFile);
        void* item = nullptr;
        CString text;
        if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,void**)>(m_pIFileDialog,14)(m_pIFileDialog,&item))) {
            DWORD attributes = 0;
            HRESULT hr = WindowSlot<HRESULT (MS_ABI*)(void*,DWORD,DWORD*)>(item,6)(item,0x400000,&attributes);
            bool skip = false;
            if (hr == S_FALSE) skip = WindowSlot<HRESULT (MS_ABI*)(void*,DWORD,DWORD*)>(item,6)(item,0x20000000,&attributes) == S_OK;
            if (!skip) {
                wchar_t* path = nullptr;
                if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,DWORD,wchar_t**)>(item,5)(item,0x80058000,&path))) {
                    text = path; CoTaskMemFree(path);
                }
            }
            ReleaseFileDialogInterface(item);
        }
        return text;
    }
    if ((m_pOFN->Flags & OFN_EXPLORER) && m_hWnd) {
        CString text = LegacyFileDialogText(m_hWnd,0x464);
        if (!text.IsEmpty()) {
            bool ok;
            text = LegacyFileDialogText(m_hWnd,0x465,&ok);
            if (ok) return text;
        }
    }
    return CString(m_pOFN->lpstrFile);
}
// Symbol: ?GetFileName@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetFileName() const {
    // Retail RVA 0x20c7b0.
    if (m_bVistaStyle == TRUE) {
        if (m_hWnd) {
            wchar_t* name = nullptr;
            if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,wchar_t**)>(m_pIFileDialog,16)(m_pIFileDialog,&name))) {
                CString text(name); CoTaskMemFree(name); return text;
            }
        }
    } else if ((m_pOFN->Flags & OFN_EXPLORER) && m_hWnd) {
        bool ok;
        CString text = LegacyFileDialogText(m_hWnd,0x464,&ok);
        if (ok) return text;
    }
    return CString(m_pOFN->lpstrFileTitle);
}
// Symbol: ?GetFileExt@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetFileExt() const {
    // Retail RVA 0x20ca10.
    if (m_bVistaStyle == TRUE || ((m_pOFN->Flags & OFN_EXPLORER) && m_hWnd)) {
        CString text;
        if (m_bVistaStyle == TRUE) text = m_hWnd ? GetFileName() : GetPathName();
        else {
            bool ok; text = LegacyFileDialogText(m_hWnd,0x464,&ok);
            if (!ok) return CString();
        }
        const wchar_t* extension = PathFindExtensionW(text);
        return CString(extension && *extension == L'.' ? extension + 1 : L"");
    }
    auto* ofn = m_pofnTemp ? m_pofnTemp : m_pOFN;
    return CString(ofn->nFileExtension ? ofn->lpstrFile + ofn->nFileExtension : L"");
}
// Symbol: ?GetFileTitle@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetFileTitle() const {
    // Retail RVA 0x20ccf0.
    CString text = GetFileName();
    PathRemoveExtensionW(text.GetBuffer()); text.ReleaseBuffer(); return text;
}
// Symbol: ?GetFolderPath@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CFileDialog::GetFolderPath() const {
    // Retail RVA 0x20d190: failure yields an empty string.
    if (m_bVistaStyle != TRUE) return LegacyFileDialogText(m_hWnd,0x466);
    CString text; void* item = nullptr;
    if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,void**)>(m_pIFileDialog,13)(m_pIFileDialog,&item))) {
        wchar_t* name = nullptr;
        if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,DWORD,wchar_t**)>(item,5)(item,0x80058000,&name))) {
            text = name; CoTaskMemFree(name);
        }
        ReleaseFileDialogInterface(item);
    }
    return text;
}
// Symbol: ?GetNextPathName@CFileDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAPEAU__POSITION@@@Z
CString CFileDialog::GetNextPathName(void*& pos) const {
    // Retail RVA 0x20cd90..0x20d135: POSITION is a pointer into lpstrFile.
    const bool explorer = (m_pOFN->Flags & OFN_EXPLORER) != 0;
    const wchar_t separator = explorer ? L'\0' : L' ';
    const wchar_t* begin = m_pOFN->lpstrFile;
    const wchar_t* cursor = static_cast<const wchar_t*>(pos);
    if (cursor == begin) {
        if (!(m_pOFN->Flags & OFN_ALLOWMULTISELECT)) {
            pos = nullptr; return CString(begin);
        }
        while (*cursor && *cursor != separator) ++cursor;
        ++cursor;
        if (!*cursor) { pos = nullptr; return CString(begin); }
    }
    CString directory(begin);
    if (!explorer) {
        const wchar_t* end = begin;
        while (*end != separator) ++end;
        directory = directory.Left(static_cast<int>(end-begin));
    }
    const wchar_t* nameBegin = cursor;
    CString name(nameBegin);
    while (*cursor && *cursor != separator) ++cursor;
    if (!explorer && *cursor) name = name.Left(static_cast<int>(cursor-nameBegin));
    ++cursor;
    pos = *cursor ? const_cast<wchar_t*>(cursor) : nullptr;

    wchar_t drive[3], folder[256], filename[256], extension[256], path[260];
    auto checkCRT = [](errno_t error) {
        if (!error || error == 80) return;
        if (error == ENOMEM) impl__AfxThrowMemoryException__YAXXZ();
        impl__AfxThrowInvalidArgException__YAXXZ();
    };
    checkCRT(_wsplitpath_s(name,drive,3,folder,256,filename,256,extension,256));
    if (!*drive && !*folder) {
        if (!(directory.GetLength() == 3 && directory[1] == L':' && directory[2] == L'\\')) directory += L"\\";
        checkCRT(_wsplitpath_s(directory,drive,3,folder,256,nullptr,0,nullptr,0));
        checkCRT(_wmakepath_s(path,260,drive,folder,filename,extension));
    } else checkCRT(wcscpy_s(path,260,name));
    return CString(path);
}
// Symbol: ?GetInterfaceMap@CFileDialog@@MEBAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetInterfaceMap_CFileDialog__MEBAPEBUAFX_INTERFACEMAP__XZ(
    const CFileDialog* pThis) {
    return CFileDialog::GetThisInterfaceMap();
}
// Symbol: ?GetOFN@CFileDialog@@QEAAAEAUtagOFNW@@XZ
extern "C" OPENFILENAMEW* MS_ABI impl__GetOFN_CFileDialog__QEAAAEAUtagOFNW__XZ(CFileDialog* pThis) {
    return &OpenMfcGetOFNSnapshot(pThis);
}
// Symbol: ?GetOFN@CFileDialog@@QEBAAEBUtagOFNW@@XZ
extern "C" const OPENFILENAMEW* MS_ABI impl__GetOFN_CFileDialog__QEBAAEBUtagOFNW__XZ(const CFileDialog* pThis) {
    return &OpenMfcGetOFNSnapshot(pThis);
}
// Symbol: ?GetRuntimeClass@CFileDialog@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFileDialog__UEBAPEAUCRuntimeClass__XZ(
    const CFileDialog* pThis) {
    return CFileDialog::GetThisClass();
}
// Symbol: ?GetThisClass@CFileDialog@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFileDialog__SAPEAUCRuntimeClass__XZ() {
    return CFileDialog::GetThisClass();
}
// Symbol: ?GetThisInterfaceMap@CFileDialog@@KAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetThisInterfaceMap_CFileDialog__KAPEBUAFX_INTERFACEMAP__XZ() {
    return CFileDialog::GetThisInterfaceMap();
}
// Symbol: ?AddComboBox@CFileDialog@@QEAAJK@Z
extern "C" HRESULT MS_ABI impl__AddComboBox_CFileDialog__QEAAJK_Z(CFileDialog* pThis, unsigned long p0) {
    if (!pThis) return E_INVALIDARG;

    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) {
        return E_OUTOFMEMORY;
    }
    state->controlLabels.emplace(p0, CString());
    return S_OK;
}
// Symbol: ?AddCheckButton@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" HRESULT MS_ABI impl__AddCheckButton_CFileDialog__QEAAJKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    CFileDialog* pThis, unsigned long dwIDCtl, const CString* label, int bChecked) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    SetTextOrEmpty(&state->controlLabels[dwIDCtl], label);
    state->checkState[dwIDCtl] = bChecked ? TRUE : FALSE;
    return S_OK;
}
// Symbol: ?AddControlItem@CFileDialog@@QEAAJKKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__AddControlItem_CFileDialog__QEAAJKKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, unsigned long dwIDItem, const CString* label) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    CString itemLabel;
    SetTextOrEmpty(&itemLabel, label);
    auto& items = state->controlItems[dwIDCtl];
    items[dwIDItem].text = itemLabel;
    return S_OK;
}
// Symbol: ?AddEditBox@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__AddEditBox_CFileDialog__QEAAJKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, const CString* text) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    SetTextOrEmpty(&state->editText[dwIDCtl], text);
    return S_OK;
}
// Symbol: ?AddMenu@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__AddMenu_CFileDialog__QEAAJKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, const CString* label) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    SetTextOrEmpty(&state->controlLabels[dwIDCtl], label);
    return S_OK;
}
// Symbol: ?AddPushButton@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__AddPushButton_CFileDialog__QEAAJKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, const CString* label) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    SetTextOrEmpty(&state->controlLabels[dwIDCtl], label);
    return S_OK;
}
// Symbol: ?AddText@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__AddText_CFileDialog__QEAAJKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, const CString* text) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    SetTextOrEmpty(&state->controlLabels[dwIDCtl], text);
    return S_OK;
}
// Symbol: ?AddPlace@CFileDialog@@QEAAXPEAUIShellItem@@W4FDAP@@@Z
extern "C" void MS_ABI impl__AddPlace_CFileDialog__QEAAXPEAUIShellItem__W4FDAP___Z(
    CFileDialog* pThis, IShellItem* psi, int fdap) noexcept {
    // Retail RVA 0x20b840: any nonzero Vista flag enables AddPlace.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    if (self->m_bVistaStyle == 0) return;
    void* dialog = self->m_pIFileDialog;
    CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*, IShellItem*, int)>(dialog, 21)(dialog, psi, fdap));
}
// Symbol: ?AddPlace@CFileDialog@@QEAAXPEB_WW4FDAP@@@Z
extern "C" void MS_ABI impl__AddPlace_CFileDialog__QEAAXPEB_WW4FDAP___Z(
    CFileDialog* pThis, const wchar_t* lpszFolder, int fdap) noexcept {
    // Retail RVA 0x20b7c0: create, delegate, then release the temporary item.
    if (static_cast<CFileDialogAccess*>(pThis)->m_bVistaStyle == 0) return;
    void* item = nullptr;
    CheckFileDialogHR(CreateFileDialogShellItem(lpszFolder, shellItemIID, &item));
    impl__AddPlace_CFileDialog__QEAAXPEAUIShellItem__W4FDAP___Z(pThis, static_cast<IShellItem*>(item), fdap);
    if (item) ReleaseFileDialogInterface(item);
}
// Symbol: ?ApplyOFNToShellDialog@CFileDialog@@QEAAXXZ
extern "C" void MS_ABI impl__ApplyOFNToShellDialog_CFileDialog__QEAAXXZ(CFileDialog* pThis) {
    // Retail RVA 0x20af70: this method requires exactly TRUE, unlike AddPlace.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    if (self->m_bVistaStyle != TRUE) return;
    OPENFILENAMEW* ofn = self->m_pOFN;
    void* dialog = self->m_pIFileDialog;
    if (ofn->lpstrTitle) CheckFileDialogHR(SetFileDialogText(dialog, 17, ofn->lpstrTitle));
    if (ofn->lpstrDefExt) {
        CString extension(ofn->lpstrDefExt);
        CheckFileDialogHR(SetFileDialogText(dialog, 22, extension));
    }

    if (ofn->lpstrFilter) {
        unsigned int count = 0;
        const wchar_t* filter = ofn->lpstrFilter;
        while (*filter) {
            filter += wcslen(filter) + 1;
            filter += wcslen(filter) + 1;
            ++count;
        }
        if (count) {
            struct FilterSpec { wchar_t* name; wchar_t* spec; };
            auto* specs = static_cast<FilterSpec*>(impl___2_YAPEAX_K_Z(size_t(count) * sizeof(FilterSpec)));
            if (!specs) impl__AfxThrowMemoryException__YAXXZ();
            filter = ofn->lpstrFilter;
            for (unsigned int i = 0; i < count; ++i) {
                size_t length = wcslen(filter) + 1;
                specs[i].name = static_cast<wchar_t*>(impl___2_YAPEAX_K_Z(length * sizeof(wchar_t)));
                if (!specs[i].name) impl__AfxThrowMemoryException__YAXXZ();
                memcpy(specs[i].name, filter, length * sizeof(wchar_t));
                filter += length;
                length = wcslen(filter) + 1;
                specs[i].spec = static_cast<wchar_t*>(impl___2_YAPEAX_K_Z(length * sizeof(wchar_t)));
                if (!specs[i].spec) impl__AfxThrowMemoryException__YAXXZ();
                memcpy(specs[i].spec, filter, length * sizeof(wchar_t));
                filter += length;
            }
            if (!self->m_bFileTypesSet) {
                CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*, UINT, const FilterSpec*)>(dialog, 4)(dialog, count, specs));
                self->m_bFileTypesSet = TRUE;
            }
            for (unsigned int i = 0; i < count; ++i) {
                free(specs[i].name);
                free(specs[i].spec);
            }
            free(specs);
            UINT index = ofn->nFilterIndex > 1 ? ofn->nFilterIndex : 1;
            CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*, UINT)>(dialog, 5)(dialog, index));
        }
    }

    if (ofn->lpstrFile || ofn->lpstrInitialDir) {
        CString folder;
        if (ofn->lpstrFile) {
            CString path(ofn->lpstrFile);
            folder = path;
            wchar_t* buffer = folder.GetBuffer();
            PathRemoveFileSpecW(buffer);
            folder.ReleaseBuffer();
            int start = folder.GetLength();
            const wchar_t* file = path;
            if (file[start] == L'\\') ++start;
            CheckFileDialogHR(SetFileDialogText(dialog, 15, file + start));
        }
        if (ofn->lpstrInitialDir && folder.IsEmpty()) folder = ofn->lpstrInitialDir;
        if (!folder.IsEmpty()) {
            void* item = nullptr;
            // Failure to parse the initial directory is deliberately ignored.
            if (SUCCEEDED(CreateFileDialogShellItem(folder, shellItemIID, &item))) {
                CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*, void*)>(dialog, 12)(dialog, item));
                ReleaseFileDialogInterface(item);
            }
        }
    }

    DWORD options = 0;
    CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*, DWORD*)>(dialog, 10)(dialog, &options));
    // Retail 0x20b4f4..0x20b653 copies only these OFN bits into FOS.
    const DWORD copied = 0x200 | 0x2000 | 0x2000000 | 0x1000 | 0x10000000 |
                         0x8 | 0x100000 | 0x8000 | 0x10000 | 0x100 | 0x2 | 0x800 | 0x4000;
    options = (options & ~copied) | (ofn->Flags & copied);
    options &= ~DWORD(0x40000);
    if (ofn->FlagsEx & 1) options |= 0x40000;
    options &= ~DWORD(0x20);
    if (self->m_bPickFoldersMode || self->m_bPickNonFileSysFoldersMode) options |= 0x20;
    options |= 0x40;
    if (self->m_bPickNonFileSysFoldersMode) options &= ~DWORD(0x40);
    CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*, DWORD)>(dialog, 9)(dialog, options));
}
// Symbol: ?AddRadioButtonList@CFileDialog@@QEAAJK@Z
extern "C" HRESULT MS_ABI impl__AddRadioButtonList_CFileDialog__QEAAJK_Z(
    CFileDialog* pThis, unsigned long p0) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    state->controlLabels[p0] = L"";
    state->controlStates[p0] = 0;
    state->selectedItem[p0] = 0;
    return S_OK;
}
// Symbol: ?AddSeparator@CFileDialog@@QEAAJK@Z
extern "C" HRESULT MS_ABI impl__AddSeparator_CFileDialog__QEAAJK_Z(CFileDialog* pThis, unsigned long p0) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    state->controlLabels[p0] = L"---";
    return S_OK;
}
// Symbol: ?EnableOpenDropDown@CFileDialog@@QEAAJK@Z
extern "C" HRESULT MS_ABI impl__EnableOpenDropDown_CFileDialog__QEAAJK_Z(
    CFileDialog* pThis, unsigned long p0) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    state->openDropDownEnabled = TRUE;
    state->controlLabels[p0] = L"";
    return S_OK;
}
// Symbol: ?EndVisualGroup@CFileDialog@@QEAAJXZ
extern "C" HRESULT MS_ABI impl__EndVisualGroup_CFileDialog__QEAAJXZ(CFileDialog* pThis) {
    CFileDialogControlState* state = GetFileDialogState(pThis, false);
    if (!state) return S_FALSE;
    state->visualGroupActive = FALSE;
    state->activeVisualGroup = 0;
    return S_OK;
}
// Symbol: ?GetCheckButtonState@CFileDialog@@QEAAJKAEAH@Z
extern "C" HRESULT MS_ABI impl__GetCheckButtonState_CFileDialog__QEAAJKAEAH_Z(
    CFileDialog* pThis, unsigned long p0, int* p1) {
    CFileDialogControlState* state = GetFileDialogState(pThis, false);
    if (!state) {
        if (p1 != nullptr) {
            *p1 = FALSE;
        }
        return S_FALSE;
    }
    if (p1 != nullptr) {
        auto it = state->checkState.find(p0);
        *p1 = (it == state->checkState.end()) ? FALSE : it->second;
    }
    return S_OK;
}
// Symbol: ?GetEditBoxText@CFileDialog@@QEAAJKAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__GetEditBoxText_CFileDialog__QEAAJKAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, CString* text) {
    CFileDialogControlState* state = GetFileDialogState(pThis, false);
    if (!state) {
        if (text) text->Empty();
        return S_FALSE;
    }
    auto it = state->editText.find(dwIDCtl);
    if (it == state->editText.end()) {
        if (text) text->Empty();
        return S_FALSE;
    }
    if (text) {
        *text = it->second;
    }
    return S_OK;
}
// Symbol: ?GetControlItemState@CFileDialog@@QEAAJKKAEAW4CDCONTROLSTATEF@@@Z
extern "C" HRESULT MS_ABI impl__GetControlItemState_CFileDialog__QEAAJKKAEAW4CDCONTROLSTATEF___Z(
    CFileDialog* pThis, unsigned long p0, unsigned long p1, unsigned int* p2) {
    CFileDialogControlState* state = GetFileDialogState(pThis, false);
    if (!state) {
        if (p2 != nullptr) {
            *p2 = 0;
        }
        return S_FALSE;
    }
    auto itControl = state->controlItems.find(p0);
    if (itControl != state->controlItems.end()) {
        auto itItem = itControl->second.find(p1);
        if (itItem != itControl->second.end()) {
            if (p2 != nullptr) {
                *p2 = itItem->second.state;
            }
            return S_OK;
        }
    }
    if (p2 != nullptr) {
        *p2 = 0;
    }
    return S_FALSE;
}
// Symbol: ?GetControlState@CFileDialog@@QEAAJKAEAW4CDCONTROLSTATEF@@@Z
extern "C" HRESULT MS_ABI impl__GetControlState_CFileDialog__QEAAJKAEAW4CDCONTROLSTATEF___Z(
    CFileDialog* pThis, unsigned long p0, unsigned int* p1) {
    CFileDialogControlState* state = GetFileDialogState(pThis, false);
    if (!state) {
        if (p1 != nullptr) {
            *p1 = 0;
        }
        return S_FALSE;
    }
    auto it = state->controlStates.find(p0);
    if (p1 != nullptr) {
        *p1 = (it == state->controlStates.end()) ? 0 : it->second;
    }
    return (it == state->controlStates.end()) ? S_FALSE : S_OK;
}
// Symbol: ?GetIFileDialogCustomize@CFileDialog@@QEAAPEAUIFileDialogCustomize@@XZ
extern "C" void* MS_ABI impl__GetIFileDialogCustomize_CFileDialog__QEAAPEAUIFileDialogCustomize__XZ(
    CFileDialog* pThis) noexcept {
    // Retail RVA 0x20b780: ignore QI's HRESULT; caller owns its reference.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    void* result = nullptr;
    if (self->m_bVistaStyle == TRUE) QueryFileDialogInterface(self->m_pIFileDialog, customizeIID, &result);
    return result;
}
// Symbol: ?GetIFileOpenDialog@CFileDialog@@QEAAPEAUIFileOpenDialog@@XZ
extern "C" void* MS_ABI impl__GetIFileOpenDialog_CFileDialog__QEAAPEAUIFileOpenDialog__XZ(CFileDialog* pThis) noexcept {
    // Retail RVA 0x20b700.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    void* result = nullptr;
    if (self->m_bVistaStyle == TRUE) QueryFileDialogInterface(self->m_pIFileDialog, fileOpenIID, &result);
    return result;
}
// Symbol: ?GetIFileSaveDialog@CFileDialog@@QEAAPEAUIFileSaveDialog@@XZ
extern "C" void* MS_ABI impl__GetIFileSaveDialog_CFileDialog__QEAAPEAUIFileSaveDialog__XZ(CFileDialog* pThis) noexcept {
    // Retail RVA 0x20b740.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    void* result = nullptr;
    if (self->m_bVistaStyle == TRUE) QueryFileDialogInterface(self->m_pIFileDialog, fileSaveIID, &result);
    return result;
}
// Symbol: ?GetResult@CFileDialog@@QEAAPEAUIShellItem@@XZ
extern "C" void* MS_ABI impl__GetResult_CFileDialog__QEAAPEAUIShellItem__XZ(CFileDialog* pThis) noexcept {
    // Retail RVA 0x20c220: fall back to parsing GetPathName on COM failure.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    if (self->m_bVistaStyle == 0) return nullptr;
    void* result = nullptr;
    if (FAILED(WindowSlot<HRESULT (MS_ABI*)(void*, void**)>(self->m_pIFileDialog, 20)(self->m_pIFileDialog, &result))) {
        alignas(CString) char storage[sizeof(CString)];
        auto* path = reinterpret_cast<CString*>(storage);
        impl__GetPathName_CFileDialog__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(pThis, path);
        HRESULT hr = CreateFileDialogShellItem(*path, shellItemIID, &result);
        path->~CString();
        CheckFileDialogHR(hr);
    }
    return result;
}
// Symbol: ?GetResults@CFileDialog@@QEAAPEAUIShellItemArray@@XZ
extern "C" void* MS_ABI impl__GetResults_CFileDialog__QEAAPEAUIShellItemArray__XZ(CFileDialog* pThis) noexcept {
    // Retail RVA 0x20c2c0: release IFileOpenDialog before testing GetResults.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    if (self->m_bVistaStyle == 0) return nullptr;
    void* open = nullptr;
    void* results = nullptr;
    CheckFileDialogHR(QueryFileDialogInterface(self->m_pIFileDialog, fileOpenIID, &open));
    HRESULT hr = WindowSlot<HRESULT (MS_ABI*)(void*, void**)>(open, 27)(open, &results);
    ReleaseFileDialogInterface(open);
    CheckFileDialogHR(hr);
    return results;
}
// Symbol: ?GetSelectedControlItem@CFileDialog@@QEAAJKAEAK@Z
extern "C" HRESULT MS_ABI impl__GetSelectedControlItem_CFileDialog__QEAAJKAEAK_Z(
    CFileDialog* pThis, unsigned long p0, unsigned long* p1) {
    CFileDialogControlState* state = GetFileDialogState(pThis, false);
    if (!state) {
        if (p1 != nullptr) {
            *p1 = 0;
        }
        return S_FALSE;
    }
    auto it = state->selectedItem.find(p0);
    if (p1 != nullptr) {
        *p1 = (it == state->selectedItem.end()) ? 0 : it->second;
    }
    return (it == state->selectedItem.end()) ? S_FALSE : S_OK;
}
// Symbol: ?HideControl@CFileDialog@@QEAAXH@Z
extern "C" void MS_ABI impl__HideControl_CFileDialog__QEAAXH_Z(CFileDialog* pThis, int p0) {
    if (!pThis || !pThis->GetSafeHwnd()) return;
    HWND hControl = ::GetDlgItem(pThis->GetSafeHwnd(), p0);
    if (hControl) {
        ::ShowWindow(hControl, SW_HIDE);
    }
}
// Symbol: ?MakeProminent@CFileDialog@@QEAAJK@Z
// Retail (RVA 0x20e2a0, mfc140u): if m_bVistaStyle (+0x138) is 0 returns
// E_NOTIMPL (0x80004001).  Otherwise p = GetIFileDialogCustomize() (0x20b780),
// hr = p->MakeProminent(dwIDCtl) (slot 0xe0/8 = 28), p->Release(), return hr.
// Note retail does not null-check p on the Vista path; on that path the result
// is whatever IFileDialogCustomize::MakeProminent returned (S_OK on success).
// without calling the shell customization interface.
extern "C" HRESULT MS_ABI impl__MakeProminent_CFileDialog__QEAAJK_Z(CFileDialog* pThis, unsigned long dwIDCtl) {
    // Retail RVA 0x20e2a0.
    if (!static_cast<CFileDialogAccess*>(pThis)->m_bVistaStyle) return E_NOTIMPL;
    void* customize = impl__GetIFileDialogCustomize_CFileDialog__QEAAPEAUIFileDialogCustomize__XZ(pThis);
    HRESULT hr = WindowSlot<HRESULT (MS_ABI*)(void*,DWORD)>(customize,28)(customize,dwIDCtl);
    ReleaseFileDialogInterface(customize); return hr;
}
// The eight overridables below share one retail body: export RVA 0x27d0 in
// mfc140u, resolved through the mfc140u export address table (ordinals 8708
// OnButtonClicked, 8811 OnCheckButtonToggled, 8983 OnControlActivating, 9832
// OnFileNameChange, 9955 OnFolderChange, 10221 OnItemSelected, 10285
// OnLBSelChangedNotify, 11424 OnTypeChange -- none of them is in the RVA symbol
// map because the body is COMDAT-folded; the map names 0x27d0 as
// CFrameWndEx::AddDockSite).  The body is the single instruction `ret 0`
// (bytes c2 00 00): the base class does nothing, only application overrides
// add behavior. These cast-only bodies are intentionally reported as stubs,
// not substantive implementations, because retail has no behavior to transcribe.
// (OnFileNameOK, OnInitDone, OnNotify and OnShareViolation
// are interleaved among them alphabetically; they are NOT part of this fold
// and carry their own comments.)
// Symbol: ?OnButtonClicked@CFileDialog@@MEAAXK@Z
extern "C" void MS_ABI impl__OnButtonClicked_CFileDialog__MEAAXK_Z(CFileDialog* pThis, unsigned long dwIDCtl) {
    // Retail RVA 0x27d0 (mfc140u): `ret`.
    (void)pThis;
    (void)dwIDCtl;
}
// Symbol: ?OnCheckButtonToggled@CFileDialog@@MEAAXKH@Z
extern "C" void MS_ABI impl__OnCheckButtonToggled_CFileDialog__MEAAXKH_Z(
    CFileDialog* pThis, unsigned long dwIDCtl, int bChecked) {
    // Retail RVA 0x27d0 (mfc140u): `ret`.
    (void)pThis;
    (void)dwIDCtl;
    (void)bChecked;
}
// Symbol: ?OnControlActivating@CFileDialog@@MEAAXK@Z
extern "C" void MS_ABI impl__OnControlActivating_CFileDialog__MEAAXK_Z(
    CFileDialog* pThis, unsigned long dwIDCtl) {
    // Retail RVA 0x27d0 (mfc140u): `ret`.
    (void)pThis;
    (void)dwIDCtl;
}
// Symbol: ?OnFileNameChange@CFileDialog@@MEAAXXZ
extern "C" void MS_ABI impl__OnFileNameChange_CFileDialog__MEAAXXZ(CFileDialog* pThis) {
    // Retail RVA 0x27d0 (mfc140u): `ret`.
    (void)pThis;
}
// Symbol: ?OnFileNameOK@CFileDialog@@MEAAHXZ
// Retail RVA 0x71e0 (mfc140u, COMDAT-folded onto COleUILinkInfo::AddRef):
// `xor eax,eax; ret` -- the base class accepts every file name (FALSE).
extern "C" int MS_ABI impl__OnFileNameOK_CFileDialog__MEAAHXZ(CFileDialog* pThis) {
    (void)pThis;
    return FALSE;
}
// Symbol: ?OnFolderChange@CFileDialog@@MEAAXXZ
extern "C" void MS_ABI impl__OnFolderChange_CFileDialog__MEAAXXZ(CFileDialog* pThis) {
    // Retail RVA 0x27d0 (mfc140u): `ret`.
    (void)pThis;
}
// Symbol: ?OnInitDone@CFileDialog@@MEAAXXZ
// Retail (RVA 0x20d540, mfc140u):
//     CWnd::FromHandle(::GetParent(m_hWnd))->CenterWindow(NULL);
// (GetParent via the IAT, FromHandle at 0x28ad70, tail-jump to CenterWindow at
// 0x291180 with rdx = 0).  m_hWnd is the explorer-style hook child; its parent
// is the actual file dialog, which gets centred over its owner.
// Deviations: retail tests neither `this` nor the FromHandle result
// (CHandleMap::FromHandle at 0x2a6080 returns NULL for a NULL handle, and
// CenterWindow would then fault reading m_hWnd); we return early in both cases.
extern "C" void MS_ABI impl__OnInitDone_CFileDialog__MEAAXXZ(CFileDialog* pThis) {
    if (!pThis) return;
    CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (pParent) {
        impl__CenterWindow_CWnd__QEAAXPEAV1__Z(pParent, nullptr);
    }
}
// Symbol: ?OnItemSelected@CFileDialog@@MEAAXKK@Z
extern "C" void MS_ABI impl__OnItemSelected_CFileDialog__MEAAXKK_Z(
    CFileDialog* pThis, unsigned long dwIDCtl, unsigned long dwIDItem) {
    // Retail RVA 0x27d0 (mfc140u): `ret`.
    (void)pThis;
    (void)dwIDCtl;
    (void)dwIDItem;
}
// Symbol: ?OnLBSelChangedNotify@CFileDialog@@MEAAXIII@Z
extern "C" void MS_ABI impl__OnLBSelChangedNotify_CFileDialog__MEAAXIII_Z(
    CFileDialog* pThis, unsigned int nIDBox, unsigned int iCurSel, unsigned int nCode) {
    // Retail RVA 0x27d0 (mfc140u): `ret`.
    (void)pThis;
    (void)nIDBox;
    (void)iCurSel;
    (void)nCode;
}
// Symbol: ?OnNotify@CFileDialog@@MEAAH_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnNotify_CFileDialog__MEAAH_K_JPEA_J_Z(
    CFileDialog* pThis, uintptr_t wParam, intptr_t lParam, intptr_t* result) {
    // Retail RVA 0x20e370: let CWnd handle notifications before CDN dispatch.
    if (impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(pThis,wParam,lParam,result)) return TRUE;
    const auto* notification = reinterpret_cast<const OFNOTIFYW*>(lParam);
    switch (notification->hdr.code) {
    case CDN_INITDONE: WindowSlot<void (MS_ABI*)(CFileDialog*)>(pThis,105)(pThis); break;
    case CDN_SELCHANGE: WindowSlot<void (MS_ABI*)(CFileDialog*)>(pThis,106)(pThis); break;
    case CDN_FOLDERCHANGE: WindowSlot<void (MS_ABI*)(CFileDialog*)>(pThis,107)(pThis); break;
    case CDN_SHAREVIOLATION:
        *result = WindowSlot<UINT (MS_ABI*)(CFileDialog*,const wchar_t*)>(pThis,102)(pThis,notification->pszFile); break;
    case CDN_HELP:
        if (!::SendMessageW(pThis->m_hWnd,WM_COMMAND,0xe146,0)) ::SendMessageW(pThis->m_hWnd,0x365,0,0);
        break;
    case CDN_FILEOK: *result = WindowSlot<BOOL (MS_ABI*)(CFileDialog*)>(pThis,103)(pThis); break;
    case CDN_TYPECHANGE: WindowSlot<void (MS_ABI*)(CFileDialog*)>(pThis,108)(pThis); break;
    default: return FALSE;
    }
    return TRUE;
}
// Symbol: ?OnShareViolation@CFileDialog@@MEAAIPEB_W@Z
// Retail RVA 0x71e0 (mfc140u): `xor eax,eax; ret` == OFN_SHAREWARN (0), i.e. let
// the common dialog show its own sharing-violation warning.
extern "C" unsigned int MS_ABI impl__OnShareViolation_CFileDialog__MEAAIPEB_W_Z(
    CFileDialog* pThis, const wchar_t* lpszPathName) {
    (void)pThis;
    (void)lpszPathName;
    return OFN_SHAREWARN;
}
// Symbol: ?OnTypeChange@CFileDialog@@MEAAXXZ
extern "C" void MS_ABI impl__OnTypeChange_CFileDialog__MEAAXXZ(CFileDialog* pThis) {
    // Retail RVA 0x27d0 (mfc140u): `ret`.
    (void)pThis;
}
// Symbol: ?RemoveControlItem@CFileDialog@@QEAAJKK@Z
extern "C" HRESULT MS_ABI impl__RemoveControlItem_CFileDialog__QEAAJKK_Z(
    CFileDialog* pThis, unsigned long p0, unsigned long p1) {
    CFileDialogControlState* state = GetFileDialogState(pThis, false);
    if (!state) {
        return S_FALSE;
    }
    auto it = state->controlItems.find(p0);
    if (it == state->controlItems.end()) {
        return S_FALSE;
    }
    it->second.erase(p1);
    if (it->second.empty()) {
        state->controlItems.erase(it);
    }
    auto selected = state->selectedItem.find(p0);
    if (selected != state->selectedItem.end() && selected->second == p1) {
        selected->second = 0;
    }
    return S_OK;
}
// Symbol: ?SetCheckButtonState@CFileDialog@@QEAAJKH@Z
extern "C" HRESULT MS_ABI impl__SetCheckButtonState_CFileDialog__QEAAJKH_Z(
    CFileDialog* pThis, unsigned long p0, int p1) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    state->checkState[p0] = p1 ? TRUE : FALSE;
    return S_OK;
}
// Symbol: ?SetControlItemText@CFileDialog@@QEAAJKKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__SetControlItemText_CFileDialog__QEAAJKKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, unsigned long dwIDItem, const CString* text) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    CString itemText;
    SetTextOrEmpty(&itemText, text);
    state->controlItems[dwIDCtl][dwIDItem].text = itemText;
    return S_OK;
}
// Symbol: ?SetControlLabel@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__SetControlLabel_CFileDialog__QEAAJKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, const CString* text) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    SetTextOrEmpty(&state->controlLabels[dwIDCtl], text);
    return S_OK;
}
// Symbol: ?SetEditBoxText@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__SetEditBoxText_CFileDialog__QEAAJKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, const CString* text) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    SetTextOrEmpty(&state->editText[dwIDCtl], text);
    return S_OK;
}
// Symbol: ?SetControlItemState@CFileDialog@@QEAAJKKW4CDCONTROLSTATEF@@@Z
extern "C" HRESULT MS_ABI impl__SetControlItemState_CFileDialog__QEAAJKKW4CDCONTROLSTATEF___Z(
    CFileDialog* pThis, unsigned long p0, unsigned long p1, unsigned int p2) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    state->controlItems[p0][p1].state = p2;
    return S_OK;
}
// Symbol: ?SetControlState@CFileDialog@@QEAAJKW4CDCONTROLSTATEF@@@Z
extern "C" HRESULT MS_ABI impl__SetControlState_CFileDialog__QEAAJKW4CDCONTROLSTATEF___Z(
    CFileDialog* pThis, unsigned long p0, unsigned int p1) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    state->controlStates[p0] = p1;
    return S_OK;
}
// Symbol: ?SetControlText@CFileDialog@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetControlText_CFileDialog__QEAAXHPEB_W_Z(
    CFileDialog* pThis, int p0, const wchar_t* p1) {
    if (!pThis) return;
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (state) {
        state->controlLabels[static_cast<unsigned long>(p0)] = p1 ? p1 : L"";
    }
    if (pThis->GetSafeHwnd()) {
        ::SetDlgItemTextW(pThis->GetSafeHwnd(), p0, p1 ? p1 : L"");
    }
}
// Symbol: ?SetProperties@CFileDialog@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__SetProperties_CFileDialog__QEAAHPEB_W_Z(
    CFileDialog* pThis, const wchar_t* p0) {
    if (!pThis) return FALSE;
    if (!p0 || !p0[0]) {
        return FALSE;
    }
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return FALSE;
    state->properties = p0;
    return TRUE;
}
// Symbol: ?SetSelectedControlItem@CFileDialog@@QEAAJKK@Z
extern "C" HRESULT MS_ABI impl__SetSelectedControlItem_CFileDialog__QEAAJKK_Z(
    CFileDialog* pThis, unsigned long p0, unsigned long p1) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    state->selectedItem[p0] = p1;
    return S_OK;
}
// Symbol: ?SetTemplate@CFileDialog@@QEAAXPEB_W0@Z
// Retail (RVA 0x20d140, mfc140u):
//     if (m_bVistaStyle == 1) AfxThrowNotSupportedException();
//     m_pOFN->lpTemplateName = (m_pOFN->Flags & OFN_EXPLORER) ? lpWin4ID : lpWin3ID;
//     m_pOFN->Flags |= OFN_ENABLETEMPLATE;
// (+0x138 m_bVistaStyle, +0x130 m_pOFN, OFN +0x60 Flags, +0x80 lpTemplateName.)
extern "C" void MS_ABI impl__SetTemplate_CFileDialog__QEAAXPEB_W0_Z(
    CFileDialog* pThis, const wchar_t* lpWin3ID, const wchar_t* lpWin4ID) {
    // Retail RVA 0x20d140.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    if (self->m_bVistaStyle == TRUE) impl__AfxThrowNotSupportedException__YAXXZ();
    self->m_pOFN->lpTemplateName = (self->m_pOFN->Flags & OFN_EXPLORER) ? lpWin4ID : lpWin3ID;
    self->m_pOFN->Flags |= OFN_ENABLETEMPLATE;
}
// Symbol: ?StartVisualGroup@CFileDialog@@QEAAJKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" HRESULT MS_ABI impl__StartVisualGroup_CFileDialog__QEAAJKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CFileDialog* pThis, unsigned long dwIDCtl, const CString* label) {
    CFileDialogControlState* state = GetFileDialogState(pThis, true);
    if (!state) return E_OUTOFMEMORY;
    state->visualGroupActive = TRUE;
    state->activeVisualGroup = dwIDCtl;
    SetTextOrEmpty(&state->controlLabels[dwIDCtl], label);
    return S_OK;
}
// Symbol: ?UpdateOFNFromShellDialog@CFileDialog@@UEAAXXZ
extern "C" void MS_ABI impl__UpdateOFNFromShellDialog_CFileDialog__UEAAXXZ(CFileDialog* pThis) {
    // Retail RVA 0x20a680..0x20af33.
    auto* self = static_cast<CFileDialogAccess*>(pThis);
    if (self->m_bVistaStyle != TRUE) return;
    auto* ofn = self->m_pOFN;
    void* dialog = self->m_pIFileDialog;
    void* item = nullptr;
    HRESULT hr = WindowSlot<HRESULT (MS_ABI*)(void*,void**)>(dialog,20)(dialog,&item);
    if (SUCCEEDED(hr)) {
        void* save = impl__GetIFileSaveDialog_CFileDialog__QEAAPEAUIFileSaveDialog__XZ(pThis);
        if (save) {
            void* properties = nullptr;
            if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,void**)>(save,30)(save,&properties))) {
                WindowSlot<HRESULT (MS_ABI*)(void*,void*,void*,HWND,void*)>(save,31)(save,item,properties,pThis->m_hWnd,nullptr);
                ReleaseFileDialogInterface(properties);
            }
            ReleaseFileDialogInterface(save);
        }
        wchar_t* name = nullptr;
        if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,DWORD,wchar_t**)>(item,5)(item,0x80058000,&name))) {
            CString folder(name); PathRemoveFileSpecW(folder.GetBuffer()); folder.ReleaseBuffer();
            size_t start = folder.GetLength(); if (name[start] == L'\\') ++start;
            wcsncpy_s(ofn->lpstrFile,ofn->nMaxFile,name,_TRUNCATE);
            wcsncpy_s(ofn->lpstrFileTitle,ofn->nMaxFileTitle,name+start,_TRUNCATE);
            ofn->lpstrFile[wcslen(ofn->lpstrFile)+1] = 0;
            CoTaskMemFree(name);
        }
        ReleaseFileDialogInterface(item);
    } else if (ofn->Flags & OFN_ALLOWMULTISELECT) {
        void* open = nullptr;
        if (SUCCEEDED(QueryFileDialogInterface(dialog,fileOpenIID,&open))) {
            void* array = nullptr;
            if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,void**)>(open,27)(open,&array))) {
                void* enumerator = nullptr;
                if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,void**)>(array,9)(array,&enumerator))) {
                    ULONG fetched = 0;
                    void* selected = nullptr;
                    auto next = [&]() { return WindowSlot<HRESULT (MS_ABI*)(void*,ULONG,void**,ULONG*)>(enumerator,3)(enumerator,1,&selected,&fetched); };
                    if (next() == S_OK) {
                        wchar_t* cursor = ofn->lpstrFile;
                        wchar_t* name = nullptr;
                        if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,DWORD,wchar_t**)>(selected,5)(selected,0x80058000,&name))) {
                            PathRemoveFileSpecW(name);
                            wcsncpy_s(cursor,ofn->nMaxFile,name,_TRUNCATE);
                            cursor += wcslen(name)+1; CoTaskMemFree(name);
                        }
                        do {
                            name = nullptr;
                            if (SUCCEEDED(WindowSlot<HRESULT (MS_ABI*)(void*,DWORD,wchar_t**)>(selected,5)(selected,0x80058000,&name))) {
                                CString folder(name); PathRemoveFileSpecW(folder.GetBuffer()); folder.ReleaseBuffer();
                                size_t start = folder.GetLength(); if (name[start] == L'\\') ++start;
                                size_t remaining = ofn->nMaxFile - (cursor-ofn->lpstrFile) - 1;
                                wcsncpy_s(cursor,remaining,name+start,_TRUNCATE);
                                cursor += wcslen(name+start)+1; CoTaskMemFree(name);
                            }
                            ReleaseFileDialogInterface(selected);
                        } while (cursor < ofn->lpstrFile+ofn->nMaxFile-1 && next() == S_OK);
                        if (cursor < ofn->lpstrFile+ofn->nMaxFile-1) *cursor = 0;
                        else ofn->lpstrFile[ofn->nMaxFile-2] = ofn->lpstrFile[ofn->nMaxFile-1] = 0;
                    }
                    ReleaseFileDialogInterface(enumerator);
                }
                ReleaseFileDialogInterface(array);
            }
            ReleaseFileDialogInterface(open);
        }
    }
    CString path = pThis->CFileDialog::GetPathName();
    const wchar_t* file = PathFindFileNameW(path);
    const wchar_t* extension = PathFindExtensionW(path);
    ofn->nFileOffset = static_cast<WORD>(path.GetLength() - wcslen(file));
    ofn->nFileExtension = static_cast<WORD>(path.GetLength() - ((extension && *extension == L'.') ? wcslen(extension+1) : 0));

}
CFileDialog::CFileDialog(int bOpenFileDialog,
                         const wchar_t* lpszDefExt,
                         const wchar_t* lpszFileName,
                         unsigned long dwFlags,
                         const wchar_t* lpszFilter,
                         CWnd* pParentWnd,
                         unsigned long dwSize,
                         int bVistaStyle)
    : CDialog(UINT(0), pParentWnd), m_pOFN(nullptr), m_bVistaStyle(FALSE), m_bPickFoldersMode(FALSE),
      m_bPickNonFileSysFoldersMode(FALSE), m_dwCookie(0), m_pIFileDialog(nullptr),
      m_pIFileDialogCustomize(nullptr), m_bOpenFileDialog(bOpenFileDialog),
      m_pofnTemp(nullptr), m_bFileTypesSet(FALSE), m_xFileDialogEvents(nullptr),
      m_xFileDialogControlEvents(nullptr) {

    InstallFileDialogCallbacks(this);
    CFileDialogControlState* state = GetFileDialogState(this, true);
    if (state) {
        state->owner = pParentWnd ? pParentWnd->GetSafeHwnd() : nullptr;
        state->flags = dwFlags;
        state->defExt = lpszDefExt;
        state->fileName = lpszFileName;
    }
    // Persistent OFN and buffers: retail constructor RVA 0x20a2a2..0x20a446.
    DWORD size = dwSize ? dwSize : sizeof(OPENFILENAMEW);
    m_pOFN = static_cast<OPENFILENAMEW*>(calloc(1, size));
    if (!m_pOFN) impl__AfxThrowMemoryException__YAXXZ();
    m_szFileName[0] = m_szFileTitle[0] = 0;
    if (lpszFileName) wcsncpy_s(m_szFileName, 260, lpszFileName, _TRUNCATE);
    m_nIDHelp = bOpenFileDialog ? 0x7004 : 0x7005;
    m_pOFN->hInstance = AfxGetInstanceHandle();
    m_pOFN->lpfnHook = FileDialogHook;
    m_pOFN->lStructSize = size;
    m_pOFN->lpstrFile = m_szFileName;
    m_pOFN->nMaxFile = 260;
    m_pOFN->lpstrFileTitle = m_szFileTitle;
    m_pOFN->nMaxFileTitle = 256;
    m_pOFN->lpstrDefExt = lpszDefExt;
    m_pOFN->Flags = dwFlags | 0x80020;
    if (dwFlags & 0x40) m_pOFN->Flags &= ~DWORD(0x800000);
    if (lpszFilter != nullptr) {
        m_strFilter = lpszFilter;
        wchar_t* filter = m_strFilter.GetBuffer();
        for (wchar_t* p = filter; *p; ++p) if (*p == L'|') *p = 0;
        // Keep CString's original length: the filter contains embedded NULs.
        m_strFilter.ReleaseBuffer(m_strFilter.GetLength());
        m_pOFN->lpstrFilter = m_strFilter;
    }
    OSVERSIONINFOW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    GetVersionExW(&version);
    m_bVistaStyle = version.dwMajorVersion >= 6 ? bVistaStyle : FALSE;
    if (m_bVistaStyle == TRUE) InitializeFileDialogShell(this);
}
namespace {
void FileDialogTeardown(CFileDialogAccess* self) {
    // Retail RVA 0x20a5b0.
    free(self->m_pOFN);
    if (self->m_bVistaStyle == TRUE) {
        CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*,DWORD)>(self->m_pIFileDialog,8)(self->m_pIFileDialog,self->m_dwCookie));
        ReleaseFileDialogInterface(self->m_pIFileDialogCustomize);
        ReleaseFileDialogInterface(self->m_pIFileDialog);
        CoUninitialize();
    }
}
}
CFileDialog::~CFileDialog() {
    FileDialogTeardown(static_cast<CFileDialogAccess*>(this));
    EraseFileDialogState(this);
}
void CFileDialog::SetDefExt(const wchar_t* extension) {
    // Retail RVA 0x20d4d0: update the active dialog only.
    if (m_bVistaStyle == TRUE) CheckFileDialogHR(SetFileDialogText(m_pIFileDialog,22,extension));
    else ::SendMessageW(::GetParent(m_hWnd),0x46a,0,reinterpret_cast<LPARAM>(extension));
}
// Symbol: ??0CFileDialog@@QEAA@HPEB_W0K0PEAVCWnd@@KH@Z
extern "C" void* MS_ABI impl___0CFileDialog__QEAA_HPEB_W0K0PEAVCWnd__KH_Z(
        void* p, int bOpenFileDialog, const wchar_t* lpszDefExt,
        const wchar_t* lpszFileName, unsigned long dwFlags,
        const wchar_t* lpszFilter, CWnd* pParentWnd, unsigned long dwSize,
        int bVistaStyle) {
    return new (p) CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags,
                               lpszFilter, pParentWnd, dwSize, bVistaStyle);
}

// ---------------------------------------------------------------------------
// Nested interface parts: CFileDialog::XFileDialogEvents (IFileDialogEvents) and
// CFileDialog::XFileDialogControlEvents (IFileDialogControlEvents).
//
// In retail these are the two interface-part sub-objects that the ctor
// (RVA 0x20a1c0, mfc140u) installs at +0x580 / +0x588 of CFileDialog and hands
// to IFileDialog::Advise.  Every method starts with METHOD_PROLOGUE:
//     CFileDialog* pThis = (CFileDialog*)((char*)this - 0x580 /* or 0x588 */);
//     AFX_MAINTAIN_STATE2 state(pThis->m_pModuleState /* CCmdTarget +0x38 */);
// and then dispatches to a CFileDialog virtual by vtable slot:
//     0x328/8 = 101 UpdateOFNFromShellDialog   0x330/8 = 102 OnShareViolation
//     0x338/8 = 103 OnFileNameOK               0x350/8 = 106 OnFileNameChange
//     0x358/8 = 107 OnFolderChange             0x360/8 = 108 OnTypeChange
//     0x368/8 = 109 OnItemSelected             0x370/8 = 110 OnButtonClicked
//     0x378/8 = 111 OnCheckButtonToggled       0x380/8 = 112 OnControlActivating
// Primary callback slots 101..112 follow the retail order in afxdlgs.h.
// ---------------------------------------------------------------------------

// Symbol: ?OnButtonClicked@XFileDialogControlEvents@CFileDialog@@UEAAJPEAUIFileDialogCustomize@@K@Z
// Retail (RVA 0x20bf70, mfc140u): METHOD_PROLOGUE(-0x588); pThis->OnButtonClicked(dwIDCtl)
extern "C" HRESULT MS_ABI impl__OnButtonClicked_XFileDialogControlEvents_CFileDialog__UEAAJPEAUIFileDialogCustomize__K_Z(
    void* pInner, IFileDialogCustomize* pfdc, unsigned long dwIDCtl) {
    auto* outer = reinterpret_cast<CFileDialog*>(static_cast<char*>(pInner) - 1416);
    FileDialogModuleScope scope(outer);
    WindowSlot<void (MS_ABI*)(CFileDialog*, DWORD)>(outer,110)(outer, dwIDCtl);
    return S_OK;
}

// Symbol: ?OnCheckButtonToggled@XFileDialogControlEvents@CFileDialog@@UEAAJPEAUIFileDialogCustomize@@KH@Z
// Retail (RVA 0x20bfd0, mfc140u): METHOD_PROLOGUE(-0x588);
// pThis->OnCheckButtonToggled(dwIDCtl, bChecked) via slot 111; return S_OK.
extern "C" HRESULT MS_ABI impl__OnCheckButtonToggled_XFileDialogControlEvents_CFileDialog__UEAAJPEAUIFileDialogCustomize__KH_Z(
    void* pInner, IFileDialogCustomize* pfdc, unsigned long dwIDCtl, int bChecked) {
    auto* outer = reinterpret_cast<CFileDialog*>(static_cast<char*>(pInner) - 1416);
    FileDialogModuleScope scope(outer);
    WindowSlot<void (MS_ABI*)(CFileDialog*, DWORD, BOOL)>(outer,111)(outer, dwIDCtl, bChecked);
    return S_OK;
}

// Symbol: ?OnControlActivating@XFileDialogControlEvents@CFileDialog@@UEAAJPEAUIFileDialogCustomize@@K@Z
// Retail (RVA 0x20c040, mfc140u): METHOD_PROLOGUE(-0x588); pThis->OnControlActivating(dwIDCtl)
extern "C" HRESULT MS_ABI impl__OnControlActivating_XFileDialogControlEvents_CFileDialog__UEAAJPEAUIFileDialogCustomize__K_Z(
    void* pInner, IFileDialogCustomize* pfdc, unsigned long dwIDCtl) {
    auto* outer = reinterpret_cast<CFileDialog*>(static_cast<char*>(pInner) - 1416);
    FileDialogModuleScope scope(outer);
    WindowSlot<void (MS_ABI*)(CFileDialog*, DWORD)>(outer,112)(outer, dwIDCtl);
    return S_OK;
}

// Symbol: ?OnFileOk@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
// Retail (RVA 0x20b9b0, mfc140u): METHOD_PROLOGUE(-0x580);
// pThis->UpdateOFNFromShellDialog() (slot 101); return pThis->OnFileNameOK()
extern "C" HRESULT MS_ABI impl__OnFileOk_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z(
    void* pInner, IFileDialog* pfd) {
    auto* outer = reinterpret_cast<CFileDialog*>(static_cast<char*>(pInner) - 0x580);
    FileDialogModuleScope scope(outer);
    WindowSlot<void (MS_ABI*)(CFileDialog*)>(outer,101)(outer);
    return WindowSlot<BOOL (MS_ABI*)(CFileDialog*)>(outer,103)(outer) ? S_FALSE : S_OK;
}

// Symbol: ?OnFolderChange@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
// Retail (RVA 0x20ba20, mfc140u): METHOD_PROLOGUE(-0x580); pThis->OnFolderChange()
extern "C" HRESULT MS_ABI impl__OnFolderChange_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z(
    void* pInner, IFileDialog* pfd) {
    auto* outer = reinterpret_cast<CFileDialog*>(static_cast<char*>(pInner) - 1408);
    FileDialogModuleScope scope(outer);
    WindowSlot<void (MS_ABI*)(CFileDialog*)>(outer,107)(outer);
    return S_OK;
}

// OnFolderChanging, OnHelp and OnOverwrite share one retail body (RVA 0x20ba70,
// mfc140u, reached through export ordinals 9957 / 10072 / 10721; the RVA symbol
// map has no name for it because of the folding).  It reads the outer object's
// m_pModuleState (rcx - 0x548 == (this - 0x580) + 0x38), calls
// AFX_MAINTAIN_STATE2::AFX_MAINTAIN_STATE2(AFX_MODULE_STATE*) (RVA 0x133170,
// mfc140u: fetches the thread state, saves its m_pModuleState and installs the
// new one), then runs the inlined destructor (if the saved thread-state pointer
// is non-null, restore thread-state +0x8 from the saved module state) and
// returns 0 (S_OK).  Only rcx (the interface-part `this`) is read; the
// interface arguments in rdx/r8/r9 are never read (rdx is overwritten with
// the module state before the ctor call). The callbacks below use the existing
// AFX_MAINTAIN_STATE2 ctor/dtor thunks, preserving the lazy thread-state lookup
// and invalid-argument throw path. CFileDialog creates these interface parts
// at the retail offsets.

// Symbol: ?OnFolderChanging@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@PEAUIShellItem@@@Z
extern "C" HRESULT MS_ABI impl__OnFolderChanging_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog__PEAUIShellItem___Z(
    void* pInner, IFileDialog* pfd, IShellItem* psiFolder) {
    // Retail RVA 0x20ba70 (mfc140u): module-state guard only; S_OK.
    void* moduleState = *reinterpret_cast<void**>(reinterpret_cast<char*>(pInner) - 0x548);
    alignas(void*) void* state[2];
    impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(
        state, reinterpret_cast<AFX_MODULE_STATE*>(moduleState));
    impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(state);
    (void)pfd;
    (void)psiFolder;
    return S_OK;
}

// Symbol: ?OnHelp@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
extern "C" HRESULT MS_ABI impl__OnHelp_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z(
    void* pInner, IFileDialog* pfd) {
    // Retail RVA 0x20ba70 (mfc140u): module-state guard only; S_OK.
    void* moduleState = *reinterpret_cast<void**>(reinterpret_cast<char*>(pInner) - 0x548);
    alignas(void*) void* state[2];
    impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(
        state, reinterpret_cast<AFX_MODULE_STATE*>(moduleState));
    impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(state);
    (void)pfd;
    return S_OK;
}

// Symbol: ?OnItemSelected@XFileDialogControlEvents@CFileDialog@@UEAAJPEAUIFileDialogCustomize@@KK@Z
// Retail (RVA 0x20bf00, mfc140u): METHOD_PROLOGUE(-0x588);
// pThis->OnItemSelected(dwIDCtl, dwIDItem) via slot 109; return S_OK.
extern "C" HRESULT MS_ABI impl__OnItemSelected_XFileDialogControlEvents_CFileDialog__UEAAJPEAUIFileDialogCustomize__KK_Z(
    void* pInner, IFileDialogCustomize* pfdc, unsigned long dwIDCtl, unsigned long dwIDItem) {
    auto* outer = reinterpret_cast<CFileDialog*>(static_cast<char*>(pInner) - 1416);
    FileDialogModuleScope scope(outer);
    WindowSlot<void (MS_ABI*)(CFileDialog*, DWORD, DWORD)>(outer,109)(outer, dwIDCtl, dwIDItem);
    return S_OK;
}

// Symbol: ?OnOverwrite@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@PEAUIShellItem@@PEAW4FDE_OVERWRITE_RESPONSE@@@Z
extern "C" HRESULT MS_ABI impl__OnOverwrite_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog__PEAUIShellItem__PEAW4FDE_OVERWRITE_RESPONSE___Z(
    void* pInner, IFileDialog* pfd, IShellItem* psi, int* pResponse) {
    // Retail RVA 0x20ba70 (mfc140u): module-state guard only; response is
    // untouched; S_OK.
    void* moduleState = *reinterpret_cast<void**>(reinterpret_cast<char*>(pInner) - 0x548);
    alignas(void*) void* state[2];
    impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(
        state, reinterpret_cast<AFX_MODULE_STATE*>(moduleState));
    impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(state);
    (void)pfd;
    (void)psi;
    (void)pResponse;
    return S_OK;
}

// Symbol: ?OnSelectionChange@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
// Retail (RVA 0x20baa0, mfc140u): METHOD_PROLOGUE(-0x580); pThis->OnFileNameChange()
extern "C" HRESULT MS_ABI impl__OnSelectionChange_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z(
    void* pInner, IFileDialog* pfd) {
    auto* outer = reinterpret_cast<CFileDialog*>(static_cast<char*>(pInner) - 1408);
    FileDialogModuleScope scope(outer);
    WindowSlot<void (MS_ABI*)(CFileDialog*)>(outer,106)(outer);
    return S_OK;
}

// Symbol: ?OnShareViolation@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@PEAUIShellItem@@PEAW4FDE_SHAREVIOLATION_RESPONSE@@@Z
// Retail (RVA 0x20bb70, mfc140u): METHOD_PROLOGUE(-0x580); if psi == NULL or
// psi->GetDisplayName(SIGDN_FILESYSPATH = 0x80058000, &pszPath) fails ->
// AfxThrowInvalidArgException; CString strPath(pszPath) (the inlined CString
// ctor, including its MAKEINTRESOURCE branch), CoTaskMemFree(pszPath);
// r = pThis->OnShareViolation(strPath) via slot 102; if pResponse == NULL ->
// AfxThrowInvalidArgException; if r is 0, 1 or 2 (FDESVR_DEFAULT / ACCEPT /
// REFUSE) *pResponse = r, any other value leaves *pResponse untouched; S_OK.
extern "C" HRESULT MS_ABI impl__OnShareViolation_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog__PEAUIShellItem__PEAW4FDE_SHAREVIOLATION_RESPONSE___Z(
    void* pInner, IFileDialog* pfd, IShellItem* psi, int* pResponse) {
    auto* outer = reinterpret_cast<CFileDialog*>(static_cast<char*>(pInner) - 0x580);
    FileDialogModuleScope scope(outer);
    if (!psi) impl__AfxThrowInvalidArgException__YAXXZ();
    wchar_t* name = nullptr;
    CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*,DWORD,wchar_t**)>(psi,5)(psi,0x80058000,&name));
    CString path(name); CoTaskMemFree(name);
    UINT response = WindowSlot<UINT (MS_ABI*)(CFileDialog*,const wchar_t*)>(outer,102)(outer,path);
    if (!pResponse) impl__AfxThrowInvalidArgException__YAXXZ();
    if (response <= 2) *pResponse = response;
    return S_OK;
}

// Symbol: ?OnTypeChange@XFileDialogEvents@CFileDialog@@UEAAJPEAUIFileDialog@@@Z
// Retail (RVA 0x20baf0, mfc140u): METHOD_PROLOGUE(-0x580);
// pThis->m_pIFileDialog->GetFileTypeIndex(&idx) (IFileDialog slot 6, idx
// preset to 0, HRESULT ignored); pThis->m_pOFN->nFilterIndex (+0x2c) = idx;
// pThis->OnTypeChange() via slot 108; return S_OK.
extern "C" HRESULT MS_ABI impl__OnTypeChange_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z(
    void* pInner, IFileDialog* pfd) {
    auto* outer = reinterpret_cast<CFileDialogAccess*>(static_cast<char*>(pInner) - 0x580);
    FileDialogModuleScope scope(outer); UINT index = 0;
    WindowSlot<HRESULT (MS_ABI*)(void*,UINT*)>(outer->m_pIFileDialog,6)(outer->m_pIFileDialog,&index);
    outer->m_pOFN->nFilterIndex = index;
    WindowSlot<void (MS_ABI*)(CFileDialog*)>(outer,108)(outer);
    return S_OK;
}

extern "C" ULONG MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget*);
extern "C" ULONG MS_ABI impl__ExternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget*);
extern "C" ULONG MS_ABI impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(CCmdTarget*, const void*, void**);

namespace {
// Retail sink IUnknown wrappers: 0x20b890/0x20b8d0/0x20b930 and
// 0x20bdd0/0x20be10/0x20be70, using the outer CCmdTarget's lifetime.
template<size_t Offset> CFileDialog* FileDialogOuter(void* part) {
    return reinterpret_cast<CFileDialog*>(static_cast<char*>(part) - Offset);
}
template<size_t Offset> ULONG MS_ABI FileDialogSinkAddRef(void* part) {
    auto* outer = FileDialogOuter<Offset>(part);
    FileDialogModuleScope scope(outer);
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(outer);
}
template<size_t Offset> ULONG MS_ABI FileDialogSinkRelease(void* part) {
    auto* outer = FileDialogOuter<Offset>(part);
    FileDialogModuleScope scope(outer);
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(outer);
}
template<size_t Offset> HRESULT MS_ABI FileDialogSinkQuery(void* part, const GUID& iid, void** out) {
    auto* outer = FileDialogOuter<Offset>(part);
    FileDialogModuleScope scope(outer);
    // Retail control-event QI RVA 0x20be9b/0x20beec; event QI has no such check.
    if constexpr (Offset == 0x588) {
        if (!out) impl__AfxThrowInvalidArgException__YAXXZ();
    }
    return static_cast<HRESULT>(impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(outer, &iid, out));
}
const void* fileDialogEventsVtable[] = {
    reinterpret_cast<const void*>(&FileDialogSinkQuery<0x580>),
    reinterpret_cast<const void*>(&FileDialogSinkAddRef<0x580>),
    reinterpret_cast<const void*>(&FileDialogSinkRelease<0x580>),
    reinterpret_cast<const void*>(&impl__OnFileOk_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z),
    reinterpret_cast<const void*>(&impl__OnFolderChanging_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog__PEAUIShellItem___Z),
    reinterpret_cast<const void*>(&impl__OnFolderChange_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z),
    reinterpret_cast<const void*>(&impl__OnSelectionChange_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z),
    reinterpret_cast<const void*>(&impl__OnShareViolation_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog__PEAUIShellItem__PEAW4FDE_SHAREVIOLATION_RESPONSE___Z),
    reinterpret_cast<const void*>(&impl__OnTypeChange_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog___Z),
    reinterpret_cast<const void*>(&impl__OnOverwrite_XFileDialogEvents_CFileDialog__UEAAJPEAUIFileDialog__PEAUIShellItem__PEAW4FDE_OVERWRITE_RESPONSE___Z)
};
const void* fileDialogControlsVtable[] = {
    reinterpret_cast<const void*>(&FileDialogSinkQuery<0x588>),
    reinterpret_cast<const void*>(&FileDialogSinkAddRef<0x588>),
    reinterpret_cast<const void*>(&FileDialogSinkRelease<0x588>),
    reinterpret_cast<const void*>(&impl__OnItemSelected_XFileDialogControlEvents_CFileDialog__UEAAJPEAUIFileDialogCustomize__KK_Z),
    reinterpret_cast<const void*>(&impl__OnButtonClicked_XFileDialogControlEvents_CFileDialog__UEAAJPEAUIFileDialogCustomize__K_Z),
    reinterpret_cast<const void*>(&impl__OnCheckButtonToggled_XFileDialogControlEvents_CFileDialog__UEAAJPEAUIFileDialogCustomize__KH_Z),
    reinterpret_cast<const void*>(&impl__OnControlActivating_XFileDialogControlEvents_CFileDialog__UEAAJPEAUIFileDialogCustomize__K_Z)
};

void InitializeFileDialogShell(CFileDialog* dialog) {
    // Retail constructor 0x20a446..0x20a518: STA, create, QI, advise.
    auto* self = static_cast<CFileDialogAccess*>(dialog);
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) {
        self->m_bVistaStyle = FALSE;
        return;
    }
    self->m_xFileDialogEvents = const_cast<void*>(static_cast<const void*>(fileDialogEventsVtable));
    self->m_xFileDialogControlEvents = const_cast<void*>(static_cast<const void*>(fileDialogControlsVtable));
    const GUID openClass = {0xdc1c5a9c,0xe88a,0x4dde,{0xa5,0xa1,0x60,0xf8,0x2a,0x20,0xae,0xf7}};
    const GUID saveClass = {0xc0b4e2f3,0xba21,0x4773,{0x8d,0xba,0x33,0x5e,0xc9,0x46,0xeb,0x8b}};
    const GUID dialogIID = {0x42f85136,0xdb7e,0x439c,{0x85,0xf1,0xe4,0x07,0x5d,0x13,0x5f,0xc8}};
    void* shell = nullptr;
    if (FAILED(CoCreateInstance(self->m_bOpenFileDialog ? openClass : saveClass,
                               nullptr, CLSCTX_INPROC_SERVER, dialogIID, &shell))) {
        self->m_bVistaStyle = FALSE;
        return;
    }
    void* customize = nullptr;
    CheckFileDialogHR(QueryFileDialogInterface(shell, customizeIID, &customize));
    CheckFileDialogHR(WindowSlot<HRESULT (MS_ABI*)(void*, void*, DWORD*)>(shell, 7)(shell, &self->m_xFileDialogEvents, &self->m_dwCookie));
    self->m_pIFileDialog = shell;
    self->m_pIFileDialogCustomize = customize;
}
}

const AFX_INTERFACEMAP* CFileDialog::GetThisInterfaceMap() {
    // Retail map at 0x325ef0, entries at 0x34c5a8.
    static const AFX_INTERFACEMAP_ENTRY entries[] = {
        {&IID_IFileDialogEvents, 0x580}, {&IID_IFileDialogControlEvents, 0x588},
        {nullptr, size_t(-1)}
    };
    static const AFX_INTERFACEMAP map = {&CWnd::GetThisInterfaceMap, entries};
    return &map;
}
const AFX_INTERFACEMAP* CFileDialog::GetInterfaceMap() const {
    return CFileDialog::GetThisInterfaceMap();
}

namespace {
UINT_PTR CALLBACK FileDialogHook(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    // Retail RVA 0x207940.
    static UINT share, fileOK, lbChanged, help, colorOK;
    if (!window) return 0;
    auto* thread = impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
    if (!thread) impl__AfxThrowInvalidArgException__YAXXZ();
    if (thread->m_pAlternateWndInit && !impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(window)) {
        impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(thread->m_pAlternateWndInit,window);
        thread->m_pAlternateWndInit = nullptr;
    }
    if (message == WM_INITDIALOG) {
        lbChanged = RegisterWindowMessageW(L"commdlg_LBSelChangedNotify");
        share = RegisterWindowMessageW(L"commdlg_ShareViolation");
        fileOK = RegisterWindowMessageW(L"commdlg_FileNameOK");
        colorOK = RegisterWindowMessageW(L"commdlg_ColorOK");
        help = RegisterWindowMessageW(L"commdlg_help");
        RegisterWindowMessageW(L"commdlg_SetRGBColor");
        return impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(window,message,wParam,lParam);
    }
    if (message == help || (message == WM_COMMAND && LOWORD(wParam) == 0x40e)) {
        ::SendMessageW(window,WM_COMMAND,0xe146,0); return 1;
    }
    if (message < 0xc000) return 0;
    auto* outer = static_cast<CFileDialogAccess*>(impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(window));
    if (!outer || (outer->m_pOFN->Flags & OFN_EXPLORER)) return 0;
    if (message == share) return WindowSlot<UINT (MS_ABI*)(CFileDialog*,const wchar_t*)>(outer,102)(outer,reinterpret_cast<const wchar_t*>(lParam));
    if (message == fileOK) {
        outer->m_pofnTemp = reinterpret_cast<OPENFILENAMEW*>(lParam);
        BOOL result = WindowSlot<BOOL (MS_ABI*)(CFileDialog*)>(outer,103)(outer);
        outer->m_pofnTemp = nullptr; return result;
    }
    if (message == lbChanged) WindowSlot<void (MS_ABI*)(CFileDialog*,UINT,UINT,UINT)>(outer,104)(outer,static_cast<UINT>(wParam),LOWORD(lParam),HIWORD(lParam));
    if (message == colorOK) return WindowSlot<BOOL (MS_ABI*)(CFileDialog*)>(outer,101)(outer);
    return 0;
}
}

namespace {
void InstallFileDialogCallbacks(CFileDialog* dialog) {
    // Preserve the native prefix, replacing the common-dialog overrides and
    // appending callback slots 101..112 (retail vftable RVA 0x325fa8).
    struct CallbackTable {
        void* entries[114]; // RTTI locator, then 113 function pointers.
        explicit CallbackTable(void** native) {
            memcpy(entries,native-1,102*sizeof(void*));
            entries[13] = reinterpret_cast<void*>(&impl__GetMessageMap_CCommonDialog__MEBAPEBUAFX_MSGMAP__XZ);
            entries[65] = reinterpret_cast<void*>(&impl__OnNotify_CFileDialog__MEAAH_K_JPEA_J_Z);
            entries[99] = reinterpret_cast<void*>(&impl__OnOK_CCommonDialog__MEAAXXZ);
            entries[100] = reinterpret_cast<void*>(&impl__OnCancel_CCommonDialog__MEAAXXZ);
            entries[102] = reinterpret_cast<void*>(&impl__UpdateOFNFromShellDialog_CFileDialog__UEAAXXZ);
            entries[103] = reinterpret_cast<void*>(&impl__OnShareViolation_CFileDialog__MEAAIPEB_W_Z);
            entries[104] = reinterpret_cast<void*>(&impl__OnFileNameOK_CFileDialog__MEAAHXZ);
            entries[105] = reinterpret_cast<void*>(&impl__OnLBSelChangedNotify_CFileDialog__MEAAXIII_Z);
            entries[106] = reinterpret_cast<void*>(&impl__OnInitDone_CFileDialog__MEAAXXZ);
            entries[107] = reinterpret_cast<void*>(&impl__OnFileNameChange_CFileDialog__MEAAXXZ);
            entries[108] = reinterpret_cast<void*>(&impl__OnFolderChange_CFileDialog__MEAAXXZ);
            entries[109] = reinterpret_cast<void*>(&impl__OnTypeChange_CFileDialog__MEAAXXZ);
            entries[110] = reinterpret_cast<void*>(&impl__OnItemSelected_CFileDialog__MEAAXKK_Z);
            entries[111] = reinterpret_cast<void*>(&impl__OnButtonClicked_CFileDialog__MEAAXK_Z);
            entries[112] = reinterpret_cast<void*>(&impl__OnCheckButtonToggled_CFileDialog__MEAAXKH_Z);
            entries[113] = reinterpret_cast<void*>(&impl__OnControlActivating_CFileDialog__MEAAXK_Z);
        }
    };
    auto** object = reinterpret_cast<void***>(dialog);
    static const CallbackTable table(*object);
    *object = const_cast<void**>(table.entries+1);
}
}
