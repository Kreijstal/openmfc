// CUserTool — a serializable external command and its small toolbar icon.
#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"

#include <shellapi.h>

static_assert(sizeof(CUserTool) == 0x38);

namespace {
HICON DefaultIcon() {
    // MFC's tool icon is shared. Only shell-extracted icons belong to the tool.
    static HICON icon = [] {
        auto result = static_cast<HICON>(::LoadImageW(AfxGetResourceHandle(), MAKEINTRESOURCEW(0x4223),
            IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_SHARED));
        return result ? result : ::LoadIconW(nullptr, IDI_APPLICATION);
    }();
    return icon;
}
}

CUserTool::CUserTool() : m_uiCmdId(0), m_hIcon(nullptr) {}
CUserTool::~CUserTool() { DeleteIcon(); }

void CUserTool::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        ar << m_strLabel << m_strCommand << m_strArguments << m_strInitialDirectory << m_uiCmdId;
    } else {
        CString command;
        ar >> m_strLabel >> command;
        SetCommand(command.GetString());
        ar >> m_strArguments >> m_strInitialDirectory >> m_uiCmdId;
    }
}

BOOL CUserTool::Invoke() {
    if (m_strCommand.IsEmpty()) return FALSE;
    auto* owner = AfxGetMainWnd();
    const auto result = ::ShellExecuteW(owner ? owner->GetSafeHwnd() : nullptr, nullptr,
        m_strCommand.GetString(), m_strArguments.GetString(), m_strInitialDirectory.GetString(), SW_SHOWNORMAL);
    return reinterpret_cast<INT_PTR>(result) >= 32;
}

void CUserTool::SetCommand(const wchar_t* command) {
    if (!command || !wcscmp(command, m_strCommand.GetString())) return;
    m_strCommand = command;
    DeleteIcon();
    m_hIcon = SetToolIcon();
}

HICON CUserTool::SetToolIcon() {
    const auto* path = m_strCommand.GetString();
    wchar_t found[MAX_PATH];
    if (!wcspbrk(path, L"\\/:")) {
        const auto length = ::SearchPathW(nullptr, path, nullptr, MAX_PATH, found, nullptr);
        if (length && length < MAX_PATH) path = found;
    }
    SHFILEINFOW info{};
    if (*path && ::SHGetFileInfoW(path, 0, &info, sizeof(info), SHGFI_ICON | SHGFI_SMALLICON | SHGFI_SHELLICONSIZE))
        return info.hIcon;
    return LoadDefaultIcon();
}

HICON CUserTool::LoadDefaultIcon() { return DefaultIcon(); }

void CUserTool::DeleteIcon() {
    if (m_hIcon && m_hIcon != DefaultIcon()) ::DestroyIcon(m_hIcon);
    m_hIcon = nullptr;
}

void CUserTool::DrawToolIcon(CDC* dc, const CRect& rect) {
    if (!dc || !dc->m_hDC || !m_hIcon) return;
    const auto dx = std::max<int>(0, (rect.Width() - ::GetSystemMetrics(SM_CXSMICON)) / 2);
    const auto dy = std::max<int>(0, (rect.Height() - ::GetSystemMetrics(SM_CYSMICON)) / 2);
    ::DrawIconEx(dc->m_hDC, rect.left + dx, rect.top + dy, m_hIcon, 0, 0, 0, nullptr, DI_NORMAL);
}

BOOL CUserTool::CopyIconToClipboard() {
    if (!m_hIcon) return FALSE;
    const int width = ::GetSystemMetrics(SM_CXSMICON), height = ::GetSystemMetrics(SM_CYSMICON);
    HDC screen = ::GetDC(nullptr);
    if (!screen) return FALSE;
    const auto dc = ::CreateCompatibleDC(screen);
    const auto bitmap = ::CreateCompatibleBitmap(screen, width, height);
    ::ReleaseDC(nullptr, screen);
    bool drawn = false;
    if (dc && bitmap) {
        const auto old = ::SelectObject(dc, bitmap);
        RECT rect{0, 0, width, height};
        ::FillRect(dc, &rect, ::GetSysColorBrush(COLOR_BTNFACE));
        drawn = ::DrawIconEx(dc, 0, 0, m_hIcon, 0, 0, 0, nullptr, DI_NORMAL) != FALSE;
        ::SelectObject(dc, old);
    }
    if (dc) ::DeleteDC(dc);
    bool copied = false;
    if (drawn && ::OpenClipboard(nullptr)) {
        copied = ::EmptyClipboard() && ::SetClipboardData(CF_BITMAP, bitmap);
        ::CloseClipboard();
    }
    if (!copied && bitmap) ::DeleteObject(bitmap);
    return copied;
}

// Symbol: ??0CUserTool@@QEAA@XZ
extern "C" void* MS_ABI impl___0CUserTool__QEAA_XZ(void* self) { return new (self) CUserTool; }
// Symbol: ??1CUserTool@@UEAA@XZ
extern "C" void MS_ABI impl___1CUserTool__UEAA_XZ(CUserTool* self) { if (self) self->CUserTool::~CUserTool(); }
// Symbol: ?CreateObject@CUserTool@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CUserTool__SAPEAVCObject__XZ() {
    return CUserTool::CreateObject();
}
// Symbol: ?CopyIconToClipboard@CUserTool@@QEAAHXZ
extern "C" int MS_ABI impl__CopyIconToClipboard_CUserTool__QEAAHXZ(CUserTool* self) {
    return self && self->CopyIconToClipboard();
}
// Symbol: ?DeleteIcon@CUserTool@@MEAAXXZ
extern "C" void MS_ABI impl__DeleteIcon_CUserTool__MEAAXXZ(CUserTool* self) {
    if (self) self->CUserTool::DeleteIcon();
}
// Symbol: ?Invoke@CUserTool@@UEAAHXZ
extern "C" int MS_ABI impl__Invoke_CUserTool__UEAAHXZ(CUserTool* self) {
    return self && self->CUserTool::Invoke();
}
// Symbol: ?LoadDefaultIcon@CUserTool@@MEAAPEAUHICON__@@XZ
extern "C" HICON MS_ABI impl__LoadDefaultIcon_CUserTool__MEAAPEAUHICON____XZ(CUserTool* self) {
    return self ? self->CUserTool::LoadDefaultIcon() : nullptr;
}
// Symbol: ?Serialize@CUserTool@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CUserTool__UEAAXAEAVCArchive___Z(CUserTool* self, CArchive* ar) {
    if (self && ar) self->CUserTool::Serialize(*ar);
}
// Symbol: ?SetCommand@CUserTool@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetCommand_CUserTool__QEAAXPEB_W_Z(CUserTool* self, const wchar_t* command) {
    if (self) self->SetCommand(command);
}
// Symbol: ?SetToolIcon@CUserTool@@UEAAPEAUHICON__@@XZ
extern "C" HICON MS_ABI impl__SetToolIcon_CUserTool__UEAAPEAUHICON____XZ(CUserTool* self) {
    return self ? self->CUserTool::SetToolIcon() : nullptr;
}
// Symbol: ?DrawToolIcon@CUserTool@@QEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__DrawToolIcon_CUserTool__QEAAXPEAVCDC__AEBVCRect___Z(
    CUserTool* self, CDC* dc, const CRect* rect) {
    if (self && rect) self->DrawToolIcon(dc, *rect);
}
