#include "detail/FrameVirtualCall.h"
#include <shellapi.h>
#include "detail/FrameFamilyVtables.h"
// CUserTool — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"

extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*, const wchar_t*);
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();
namespace {
void EnsureToolGlobalData() {
    if (!*reinterpret_cast<BOOL*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        *reinterpret_cast<BOOL*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A) = TRUE;
    }
}
HICON& SharedToolIcon() { EnsureToolGlobalData(); return *reinterpret_cast<HICON*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + 0x188); }
SIZE ToolIconSize() { EnsureToolGlobalData(); return *reinterpret_cast<SIZE*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + 0x1a0); }
HWND ToolOwner() {
    auto* thread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    auto* main = thread ? openmfc::detail::FrameCompatibleVirtualCall<0xf8>(thread, &CWinThread::GetMainWnd) : nullptr;
    return main ? main->m_hWnd : nullptr;
}
}
namespace {
struct UserToolMembers : CUserTool {
    static HICON& Icon(void* p) { return static_cast<CUserTool*>(p)->*(&UserToolMembers::m_hIcon); }
    static CString& Command(void* p) { return static_cast<CUserTool*>(p)->*(&UserToolMembers::m_strCommand); }
};
}
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT, UINT, UINT);
// Symbol: ?CopyIconToClipboard@CUserTool@@QEAAHXZ
extern "C" int MS_ABI impl__CopyIconToClipboard_CUserTool__QEAAHXZ(void* pThis) {
    // Retail 0x183000 renders into a compatible bitmap and publishes CF_BITMAP.
    const SIZE size = ToolIconSize();
    HDC screen = ::GetDC(nullptr), memory = ::CreateCompatibleDC(nullptr);
    HBITMAP bitmap = ::CreateCompatibleBitmap(screen, size.cx, size.cy);
    if (!memory || !bitmap) { if (memory) ::DeleteDC(memory); if (bitmap) ::DeleteObject(bitmap); ::ReleaseDC(nullptr, screen); return FALSE; }
    HGDIOBJ previous = ::SelectObject(memory, bitmap);
    RECT rect{0, 0, size.cx, size.cy};
    ::FillRect(memory, &rect, *reinterpret_cast<HBRUSH*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + 0xb0));
    CDC dc; dc.m_hDC = memory;
    static_cast<CUserTool*>(pThis)->DrawToolIcon(&dc, CRect(rect));
    dc.m_hDC = nullptr;
    ::SelectObject(memory, previous);
    ::DeleteDC(memory); ::ReleaseDC(nullptr, screen);
    if (!::OpenClipboard(ToolOwner())) { ::DeleteObject(bitmap); return FALSE; }
    if (!::EmptyClipboard()) { ::CloseClipboard(); ::DeleteObject(bitmap); return FALSE; }
    // Retail 0x1832e1 detaches before publishing; even failure retains this lifetime.
    if (!::SetClipboardData(CF_BITMAP, bitmap))
        impl__AfxMessageBox__YAHIII_Z(0x3e8a, 0, static_cast<UINT>(-1));
    ::CloseClipboard();
    return TRUE;
}
// Symbol: ?CreateObject@CUserTool@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CUserTool__SAPEAVCObject__XZ() {
    return new CUserTool();
}
// Symbol: ?DeleteIcon@CUserTool@@MEAAXXZ
extern "C" void MS_ABI impl__DeleteIcon_CUserTool__MEAAXXZ(void* pThis) {
    HICON& icon = UserToolMembers::Icon(pThis);
    if (icon && icon != SharedToolIcon()) ::DestroyIcon(icon);
    icon = nullptr;
}
// GetRuntimeClass/GetThisClass for CUserTool live in featurepack/customize/RuntimeClasses.cpp
// (classCUserTool from detail/COleControlModuleSupport.h: size 56, schema 0x80000001,
// base CObject). That matches the retail descriptor at 0x1803b17d8 in mfc140u.dll
// (0x1803aa7d8 in mfc140.dll): "CUserTool", 56, 0x80000001, base CObject. The copies
// that used to be here returned g_classCUserTool, sized sizeof(void*) = 8 with schema
// 0xFFFF; 0x80000001 is VERSIONABLE_SCHEMA|1, which only IMPLEMENT_SERIAL emits, so the
// 0xFFFF value would have mis-versioned CUserTool serialization.
// Symbol: ?Invoke@CUserTool@@UEAAHXZ
extern "C" int MS_ABI impl__Invoke_CUserTool__UEAAHXZ(void* pThis) {
    return static_cast<CUserTool*>(pThis)->CUserTool::Invoke();
}
// Symbol: ?LoadDefaultIcon@CUserTool@@MEAAPEAUHICON__@@XZ
extern "C" HICON MS_ABI impl__LoadDefaultIcon_CUserTool__MEAAPEAUHICON____XZ(void* pThis) {
    HICON& icon = SharedToolIcon();
    if (!icon) {
        SIZE size = ToolIconSize();
        HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(MAKEINTRESOURCEW(0x4223), RT_GROUP_ICON);
        icon = static_cast<HICON>(::LoadImageW(module, MAKEINTRESOURCEW(0x4223), IMAGE_ICON, size.cx, size.cy, LR_SHARED));
    }
    return icon;
}
// Symbol: ?Serialize@CUserTool@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CUserTool__UEAAXAEAVCArchive___Z(void* pThis, CArchive* ar) {
    if (ar) static_cast<CUserTool*>(pThis)->CUserTool::Serialize(*ar);
}
// Symbol: ?SetCommand@CUserTool@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetCommand_CUserTool__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszCmd) {
    // Retail 0x183390 refreshes the icon only when the command changes.
    if (!lpszCmd || UserToolMembers::Command(pThis) == lpszCmd) return;
    UserToolMembers::Command(pThis) = lpszCmd;
    auto** table = *static_cast<void***>(pThis);
    reinterpret_cast<void(*)(void*)>(table[8])(pThis);
    UserToolMembers::Icon(pThis) = reinterpret_cast<HICON(*)(void*)>(table[6])(pThis);
}
// Symbol: ?SetToolIcon@CUserTool@@UEAAPEAUHICON__@@XZ
extern "C" HICON MS_ABI impl__SetToolIcon_CUserTool__UEAAPEAUHICON____XZ(void* pThis) {
    CString command = UserToolMembers::Command(pThis);
    if (command.Find(L'\\') < 0 && command.Find(L'/') < 0 && command.Find(L':') < 0) {
        wchar_t resolved[MAX_PATH];
        if (!::SearchPathW(nullptr, command, nullptr, MAX_PATH, resolved, nullptr))
            return openmfc::detail::FrameSlotCall<0x38, HICON>(pThis);
        command = resolved;
    }
    SHFILEINFOW info{};
    if (::SHGetFileInfoW(command, 0, &info, sizeof(info), SHGFI_ICON | SHGFI_SMALLICON | SHGFI_SHELLICONSIZE)) return info.hIcon;
    return openmfc::detail::FrameSlotCall<0x38, HICON>(pThis);
}
// Symbol: ?DrawToolIcon@CUserTool@@QEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__DrawToolIcon_CUserTool__QEAAXPEAVCDC__AEBVCRect___Z(
    CUserTool* pThis, CDC* pDC, const CRect* pRect) {
    if (pThis && pRect) pThis->DrawToolIcon(pDC, *pRect);
}
// Symbol: ??0CUserTool@@QEAA@XZ
extern "C" void* MS_ABI impl___0CUserTool__QEAA_XZ(void* pThis) { return new (pThis) CUserTool(); }
// Symbol: ??1CUserTool@@UEAA@XZ
extern "C" void MS_ABI impl___1CUserTool__UEAA_XZ(CUserTool* pThis) { if (pThis) pThis->CUserTool::~CUserTool(); }
CUserTool::CUserTool() : m_uiCmdId(0), m_hIcon(nullptr) {
    // Retail 0x182b50 initializes the four strings, ID, icon and all nine slots.
    openmfc::detail::InstallRetailVft(this, g_retailVft_CUserTool);
}
CUserTool::~CUserTool() {
    openmfc::detail::InstallRetailVft(this, g_retailVft_CUserTool); impl__DeleteIcon_CUserTool__MEAAXXZ(this); }
int CUserTool::Invoke() {
    if (m_strCommand.IsEmpty()) return FALSE;
    return reinterpret_cast<UINT_PTR>(::ShellExecuteW(ToolOwner(), nullptr, m_strCommand,
        m_strArguments, m_strInitialDirectory, SW_SHOWNORMAL)) >= 32;
}
void CUserTool::Serialize(CArchive& ar) {
    // Retail 0x182d10.
    if (ar.IsStoring()) ar << m_strLabel << m_strCommand << m_strArguments << m_strInitialDirectory << m_uiCmdId;
    else {
        CString command;
        ar >> m_strLabel >> command;
        impl__SetCommand_CUserTool__QEAAXPEB_W_Z(this, command);
        ar >> m_strArguments >> m_strInitialDirectory >> m_uiCmdId;
    }
}

void CUserTool::DrawToolIcon(CDC* pDC, const CRect& rectImage) {
    if (pDC == nullptr || m_hIcon == nullptr) return;

    const SIZE iconSize = ToolIconSize();
    const int cx = iconSize.cx;
    const int cy = iconSize.cy;

    int dx = (rectImage.right - rectImage.left - cx) / 2;
    int dy = (rectImage.bottom - rectImage.top - cy) / 2;
    if (dx < 0) dx = 0;
    if (dy < 0) dy = 0;

    ::DrawIconEx(pDC->m_hDC, rectImage.left + dx, rectImage.top + dy,
                 m_hIcon, 0, 0, 0, nullptr, DI_NORMAL);
}
