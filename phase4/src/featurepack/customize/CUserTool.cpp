#include "detail/FrameFamilyVtables.h"
// CUserTool — OpenMFC implementation.
// Sources: cbarcore.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"

namespace {
struct UserToolMembers : CUserTool {
    static HICON& Icon(void* p) { return static_cast<CUserTool*>(p)->*(&UserToolMembers::m_hIcon); }
    static CString& Command(void* p) { return static_cast<CUserTool*>(p)->*(&UserToolMembers::m_strCommand); }
};
}
// Symbol: ?CopyIconToClipboard@CUserTool@@QEAAHXZ
extern "C" int MS_ABI impl__CopyIconToClipboard_CUserTool__QEAAHXZ(void* pThis) {
    HICON icon = UserToolMembers::Icon(pThis);
    if (!icon || !::OpenClipboard(nullptr)) return FALSE;
    ::EmptyClipboard();
    HICON copy = (HICON)::CopyImage(icon, IMAGE_ICON, 0, 0, LR_COPYFROMRESOURCE);
    if (!copy) {
        ::CloseClipboard();
        return FALSE;
    }
    BOOL ok = ::SetClipboardData(CF_ENHMETAFILE, copy) != nullptr;
    ::CloseClipboard();
    return ok;
}
// Symbol: ?CreateObject@CUserTool@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CUserTool__SAPEAVCObject__XZ() {
    return new CUserTool();
}
// Symbol: ?DeleteIcon@CUserTool@@MEAAXXZ
extern "C" void MS_ABI impl__DeleteIcon_CUserTool__MEAAXXZ(void* pThis) {
    HICON& icon = UserToolMembers::Icon(pThis);
    if (icon) {
        HICON shared = ::LoadIconW(nullptr, MAKEINTRESOURCEW(IDI_APPLICATION));
        if (icon != shared) ::DestroyIcon(icon);
        icon = nullptr;
    }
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
    return ::LoadIconW(nullptr, MAKEINTRESOURCEW(IDI_APPLICATION));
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
    return reinterpret_cast<HICON(*)(void*)>((*static_cast<void***>(pThis))[7])(pThis);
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
    if (m_strCommand.IsEmpty()) return 0;

    HINSTANCE result = ::ShellExecuteW(
        nullptr,
        L"open",
        m_strCommand.GetString(),
        m_strArguments.IsEmpty() ? nullptr : m_strArguments.GetString(),
        m_strInitialDirectory.IsEmpty() ? nullptr : m_strInitialDirectory.GetString(),
        SW_SHOWNORMAL);

    return (UINT_PTR)result > 32;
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

    const int cx = ::GetSystemMetrics(SM_CXSMICON);
    const int cy = ::GetSystemMetrics(SM_CYSMICON);

    int dx = (rectImage.right - rectImage.left - cx) / 2;
    int dy = (rectImage.bottom - rectImage.top - cy) / 2;
    if (dx < 0) dx = 0;
    if (dy < 0) dy = 0;

    ::DrawIconEx(pDC->m_hDC, rectImage.left + dx, rectImage.top + dy,
                 m_hIcon, 0, 0, 0, nullptr, DI_NORMAL);
}
