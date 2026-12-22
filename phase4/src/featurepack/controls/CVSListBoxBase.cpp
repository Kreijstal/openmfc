// Editable list control shared by CVSListBox and the customize Tools page.
#include "openmfc/afxstat_.h"
#define OPENMFC_APPCORE_IMPL
#include "detail/DlgcommonSupport.h"
#include <algorithm>
#include <memory>
#include "detail/MessageMapEntries.h"

extern "C" _AFX_THREAD_STATE* MS_ABI impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
extern "C" HINSTANCE MS_ABI impl__AfxGetResourceHandle__YAPEAUHINSTANCE____XZ();
extern "C" void MS_ABI impl__DrawItem_CStatic__UEAAXPEAUtagDRAWITEMSTRUCT___Z(CStatic*, DRAWITEMSTRUCT*);

namespace {
constexpr UINT newId = UINT(-11), deleteId = UINT(-12), upId = UINT(-13), downId = UINT(-14);
struct StandardButton {
    UINT flag, command, resource;
    WORD key;
    BYTE flags;
    const wchar_t* name;
    const wchar_t* glyph;
};
constexpr StandardButton standard[] = {
    {1, newId,    0x3e91, VK_INSERT, 0,    L"New",       L"+"},
    {2, deleteId, 0x3e94, VK_DELETE, 0,    L"Delete",    L"\x00d7"},
    {4, upId,     0x3e95, VK_UP,     FALT, L"Move up",   L"\x2191"},
    {8, downId,   0x3e96, VK_DOWN,   FALT, L"Move down", L"\x2193"},
};

class ListButton final : public CMFCButton {
public:
    ~ListButton() override {
        if (m_hWnd) DestroyWindow();
        if (image) ::DeleteObject(image);
    }
    HBITMAP image = nullptr;
};
} // namespace

OPENMFC_BEGIN_MESSAGE_MAP(CVSListBoxBase, CWnd)
    ON_WM_CREATE()
    ON_WM_PAINT()
    ON_WM_SIZE()
    ON_WM_ERASEBKGND()
    ON_WM_SETFOCUS()
    ON_WM_ENABLE()
    ON_WM_GETDLGCODE()
    ON_MESSAGE(WM_SETFONT, &CVSListBoxBase::SetFontMessage)
    ON_MESSAGE(WM_GETFONT, &CVSListBoxBase::GetFontMessage)
    ON_MESSAGE(WM_SETTEXT, &CVSListBoxBase::SetCaption)
END_MESSAGE_MAP()

CVSListBoxBase::~CVSListBoxBase() {
    while (!m_lstButtons.IsEmpty()) delete m_lstButtons.RemoveHead();
}

BOOL CVSListBoxBase::Create(const wchar_t* text, DWORD style, const RECT& rect, CWnd* parent, UINT id) {
    return CStatic::Create(text, style, rect, parent, id);
}

void CVSListBoxBase::DrawItem(DRAWITEMSTRUCT* item) {
    impl__DrawItem_CStatic__UEAAXPEAUtagDRAWITEMSTRUCT___Z(this, item);
}

void CVSListBoxBase::PreSubclassWindow() {
    const auto* thread = impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
    if (!thread || !thread->m_pWndInit) Init();
}

int CVSListBoxBase::OnCreate(CREATESTRUCTW* cs) {
    if (!m_hWnd) return -1;
    if (cs && cs->lpszName && !IS_INTRESOURCE(cs->lpszName)) m_strCaption = cs->lpszName;
    Init();
    return GetListHwnd() ? 0 : -1;
}

void CVSListBoxBase::Init() {
    if (!m_hWnd) return;
    if (m_strCaption.IsEmpty()) {
        const int length = ::GetWindowTextLengthW(m_hWnd);
        if (length > 0) {
            ::GetWindowTextW(m_hWnd, m_strCaption.GetBuffer(length + 1), length + 1);
            m_strCaption.ReleaseBuffer();
        }
    }
    const LONG_PTR style = ::GetWindowLongPtrW(m_hWnd, GWL_STYLE);
    ::SetWindowLongPtrW(m_hWnd, GWL_STYLE, style | SS_USERITEM);
    if (GetListHwnd() || OnCreateList()) AdjustLayout();
}

void CVSListBoxBase::AdjustLayout() {
    if (!m_hWnd) return;
    CRect client;
    ::GetClientRect(m_hWnd, client);
    auto hdc = ::GetDC(m_hWnd);
    auto font = OnGetFont();
    const auto old = ::SelectObject(hdc, font ? font : ::GetStockObject(DEFAULT_GUI_FONT));
    TEXTMETRICW tm{};
    ::GetTextMetricsW(hdc, &tm);
    ::SelectObject(hdc, old);
    ::ReleaseDC(m_hWnd, hdc);
    const int height = (std::max)(m_sizeButton.cy, int(tm.tmHeight + 8));
    m_rectCaption = CRect(0, 0, client.right, height);
    int x = client.right - static_cast<int>(m_lstButtons.GetCount()) * m_sizeButton.cx;
    auto pos = m_lstButtons.GetHeadPosition();
    while (pos.pNode) {
        auto* button = m_lstButtons.GetNext(pos);
        ::MoveWindow(button->m_hWnd, x, height - m_sizeButton.cy, m_sizeButton.cx, m_sizeButton.cy, TRUE);
        x += m_sizeButton.cx;
    }
    if (const auto list = GetListHwnd()) {
        ::MoveWindow(list, 0, height, client.Width(), (std::max)(0, client.Height() - height), TRUE);
        OnSizeList();
    }
    ::InvalidateRect(m_hWnd, nullptr, TRUE);
}

BOOL CVSListBoxBase::AddButton(UINT image, const wchar_t* tip, WORD key, BYTE flags, UINT id) {
    if (!m_hWnd) return FALSE;
    auto button = std::make_unique<ListButton>();
    const int index = static_cast<int>(m_lstButtons.GetCount());
    const wchar_t* text = tip ? tip : L"";
    for (const auto& entry : standard) if (entry.command == id) text = entry.glyph;
    if (image) {
        auto module = impl__AfxGetResourceHandle__YAPEAUHINSTANCE____XZ();
        button->image = static_cast<HBITMAP>(::LoadImageW(module, MAKEINTRESOURCEW(image), IMAGE_BITMAP,
                                                         0, 0, LR_CREATEDIBSECTION | LR_LOADMAP3DCOLORS));
    }
    const DWORD style = WS_CHILD | WS_VISIBLE | BS_FLAT | (button->image ? BS_BITMAP : BS_PUSHBUTTON);
    if (!button->CButton::Create(text, style, RECT{}, this, index + 2)) return FALSE;
    button->m_nFlatStyle = 1;
    button->m_bGrayDisabled = m_bGrayDisabledButtons;
    button->m_bDrawFocus = FALSE;
    BITMAP bm{};
    if (button->image) {
        ::GetObjectW(button->image, sizeof(bm), &bm);
        ::SendMessageW(button->m_hWnd, BM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(button->image));
    }
    if (tip && *tip) button->SetTooltip(tip);
    m_sizeButton.cx = (std::max)({m_sizeButton.cx, 23, int(bm.bmWidth + 7)});
    m_sizeButton.cy = (std::max)({m_sizeButton.cy, 22, int(bm.bmHeight + 6)});
    m_mapButtonIDs.Add(index, static_cast<int>(id));
    m_lstKeyAccell.AddTail(MAKELONG(key, flags));
    m_lstButtons.AddTail(button.release());
    AdjustLayout();
    return TRUE;
}

BOOL CVSListBoxBase::SetStandardButtons(UINT mask) {
    for (const auto& entry : standard) {
        if ((mask & entry.flag) && !AddButton(entry.resource, entry.name, entry.key, entry.flags, entry.command))
            return FALSE;
    }
    m_uiStandardBtns = mask;
    return TRUE;
}

UINT CVSListBoxBase::GetButtonID(int index) const {
    return static_cast<UINT>(m_mapButtonIDs.Lookup(index, 0));
}

int CVSListBoxBase::GetButtonNum(UINT id) const {
    for (int i = 0; i < m_lstButtons.GetCount(); ++i)
        if (GetButtonID(i) == id) return i;
    return -1;
}

int CVSListBoxBase::GetStdButtonNum(UINT flag) const {
    if (m_uiStandardBtns & flag)
        for (const auto& entry : standard) if (entry.flag == flag) return GetButtonNum(entry.command);
    return -1;
}

BOOL CVSListBoxBase::EnableButton(int index, BOOL enable) {
    const auto pos = m_lstButtons.FindIndex(index);
    if (!pos.pNode) return FALSE;
    const auto button = m_lstButtons.GetAt(pos);
    if (!button || !button->m_hWnd) return FALSE;
    ::EnableWindow(button->m_hWnd, enable);
    return TRUE;
}

void CVSListBoxBase::SetGrayDisabledButtons(BOOL enable) {
    m_bGrayDisabledButtons = enable;
}

BOOL CVSListBoxBase::OnCommand(WPARAM wp, LPARAM lp) {
    int index = 0;
    auto pos = m_lstButtons.GetHeadPosition();
    while (pos.pNode) {
        auto* button = m_lstButtons.GetNext(pos);
        if (button && lp && button->m_hWnd == reinterpret_cast<HWND>(lp)) {
            if (auto list = GetListHwnd()) ::SetFocus(list);
            OnClickButton(index);
            return TRUE;
        }
        ++index;
    }
    return CWnd::OnCommand(wp, lp);
}

void CVSListBoxBase::OnClickButton(int index) {
    if (!m_uiStandardBtns) return;
    const auto id = GetButtonID(index);
    const int selected = GetSelItem();
    if (id == newId) {
        CreateNewItem();
        return;
    }
    if (selected < 0) return;
    if (id == deleteId) {
        if (OnBeforeRemoveItem(selected)) RemoveItem(selected);
        return;
    }
    if (id != upId && id != downId) return;
    const int target = selected + (id == upId ? -1 : 1);
    if (target < 0 || target >= GetCount()) return;

    const CString text = GetItemText(selected);
    const DWORD_PTR data = GetItemData(selected);
    if (m_hWnd) ::SendMessageW(m_hWnd, WM_SETREDRAW, FALSE, 0);
    m_bIsActualDelete = FALSE;
    RemoveItem(selected);
    m_bIsActualDelete = TRUE;
    const int moved = AddItem(text, data, target);
    if (moved >= 0) SelectItem(moved);
    if (m_hWnd) ::SendMessageW(m_hWnd, WM_SETREDRAW, TRUE, 0);
    if (auto list = GetListHwnd()) ::InvalidateRect(list, nullptr, TRUE);
    if (moved >= 0) {
        if (id == upId) OnAfterMoveItemUp(moved);
        else OnAfterMoveItemDown(moved);
    }
}

void CVSListBoxBase::OnKey(WORD key, BYTE flags) {
    const int item = GetSelItem();
    if (!flags && item >= 0 && (key == VK_F2 || ::MapVirtualKeyW(key, MAPVK_VK_TO_CHAR) == L' ')) EditItem(item);
}

void CVSListBoxBase::CreateNewItem() {
    const int item = AddItem(CString(), 0, -1);
    if (item < 0) return;
    m_bNewItem = TRUE;
    if (!EditItem(item)) {
        m_bNewItem = FALSE;
        RemoveItem(item);
    }
}

void CVSListBoxBase::OnEndEditLabel(const wchar_t* label) {
    int index = GetSelItem();
    if (index < 0) return;
    if (label && *label) {
        SetItemText(index, CString(label));
        if (m_bNewItem) OnAfterAddItem(index);
        else OnAfterRenameItem(index);
    } else if (m_bNewItem) {
        RemoveItem(index);
    }
    m_bNewItem = FALSE;
}

void CVSListBoxBase::OnPaint() {
    if (!m_hWnd) return;
    PAINTSTRUCT ps{};
    auto hdc = ::BeginPaint(m_hWnd, &ps);
    if (!hdc) return;
    auto caption = m_rectCaption;
    ::FillRect(hdc, caption, ::GetSysColorBrush(COLOR_BTNFACE));
    ::DrawEdge(hdc, caption, EDGE_RAISED, BF_RECT | BF_SOFT);
    caption.right -= static_cast<int>(m_lstButtons.GetCount()) * m_sizeButton.cx;
    caption.DeflateRect(4, 1);
    auto font = OnGetFont();
    const auto old = ::SelectObject(hdc, font ? font : ::GetStockObject(DEFAULT_GUI_FONT));
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, ::GetSysColor(::IsWindowEnabled(m_hWnd) ? COLOR_BTNTEXT : COLOR_GRAYTEXT));
    ::DrawTextW(hdc, m_strCaption.GetString(), m_strCaption.GetLength(), caption,
                DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    ::SelectObject(hdc, old);
    ::EndPaint(m_hWnd, &ps);
}

void CVSListBoxBase::OnSetFont(HFONT font, BOOL redraw) {
    LOGFONTW lf{};
    HFONT copy = font && ::GetObjectW(font, sizeof(lf), &lf) ? ::CreateFontIndirectW(&lf) : nullptr;
    if (m_font.GetSafeHandle()) m_font.DeleteObject();
    if (copy) m_font.Attach(copy);
    if (auto child = GetListHwnd()) ::SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(copy), redraw);
    if (redraw) AdjustLayout();
}

LRESULT CVSListBoxBase::SetFontMessage(WPARAM wp, LPARAM lp) {
    OnSetFont(reinterpret_cast<HFONT>(wp), LOWORD(lp));
    return 0;
}
LRESULT CVSListBoxBase::GetFontMessage(WPARAM, LPARAM) { return reinterpret_cast<LRESULT>(OnGetFont()); }

LRESULT CVSListBoxBase::SetCaption(WPARAM wp, LPARAM lp) {
    const auto text = reinterpret_cast<const wchar_t*>(lp);
    m_strCaption = text ? text : L"";
    if (!m_hWnd) return FALSE;
    const auto result = DefWindowProcW(WM_SETTEXT, wp, lp);
    ::InvalidateRect(m_hWnd, m_rectCaption, FALSE);
    return result;
}

BOOL CVSListBoxBase::OnEraseBkgnd(CDC*) { return TRUE; }
UINT CVSListBoxBase::OnGetDlgCode() { return DLGC_WANTARROWS | DLGC_WANTCHARS; }
void CVSListBoxBase::OnSize(UINT, int, int) { AdjustLayout(); }
void CVSListBoxBase::OnSetFocus(CWnd*) {
    if (auto list = GetListHwnd()) ::SetFocus(list);
}
void CVSListBoxBase::OnEnable(BOOL enable) {
    if (auto list = GetListHwnd()) ::EnableWindow(list, enable);
    auto pos = m_lstButtons.GetHeadPosition();
    while (pos.pNode) ::EnableWindow(m_lstButtons.GetNext(pos)->m_hWnd, enable);
    if (m_hWnd) ::InvalidateRect(m_hWnd, m_rectCaption, FALSE);
}

// Symbol: ?AddButton@CVSListBoxBase@@QEAAHIPEB_WGEI@Z
extern "C" int MS_ABI impl__AddButton_CVSListBoxBase__QEAAHIPEB_WGEI_Z(CVSListBoxBase* self, UINT image, const wchar_t* tip, WORD key, BYTE flags, UINT id) {
    return self ? self->CVSListBoxBase::AddButton(image, tip, key, flags, id) : FALSE;
}
// Symbol: ?AdjustLayout@CVSListBoxBase@@IEAAXXZ
extern "C" void MS_ABI impl__AdjustLayout_CVSListBoxBase__IEAAXXZ(CVSListBoxBase* self) {
    if (self) self->CVSListBoxBase::AdjustLayout();
}
// Symbol: ?CreateNewItem@CVSListBoxBase@@MEAAXXZ
extern "C" void MS_ABI impl__CreateNewItem_CVSListBoxBase__MEAAXXZ(CVSListBoxBase* self) {
    if (self) self->CVSListBoxBase::CreateNewItem();
}
// Symbol: ?EnableBrowseButton@CVSListBoxBase@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableBrowseButton_CVSListBoxBase__QEAAXH_Z(CVSListBoxBase* self, BOOL enable) {
    if (self) self->CVSListBoxBase::EnableBrowseButton(enable);
}
// Symbol: ?EnableButton@CVSListBoxBase@@QEAAHHH@Z
extern "C" int MS_ABI impl__EnableButton_CVSListBoxBase__QEAAHHH_Z(CVSListBoxBase* self, int index, BOOL enable) {
    return self ? self->CVSListBoxBase::EnableButton(index, enable) : FALSE;
}
// Symbol: ?GetButtonID@CVSListBoxBase@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetButtonID_CVSListBoxBase__QEBAIH_Z(const CVSListBoxBase* self, int index) {
    return self ? self->CVSListBoxBase::GetButtonID(index) : 0;
}
// Symbol: ?GetButtonNum@CVSListBoxBase@@QEBAHI@Z
extern "C" int MS_ABI impl__GetButtonNum_CVSListBoxBase__QEBAHI_Z(const CVSListBoxBase* self, UINT id) {
    return self ? self->CVSListBoxBase::GetButtonNum(id) : -1;
}
// Symbol: ?GetStdButtonNum@CVSListBoxBase@@IEBAHI@Z
extern "C" int MS_ABI impl__GetStdButtonNum_CVSListBoxBase__IEBAHI_Z(const CVSListBoxBase* self, UINT flag) {
    return self ? self->CVSListBoxBase::GetStdButtonNum(flag) : -1;
}
// Symbol: ?Init@CVSListBoxBase@@IEAAXXZ
extern "C" void MS_ABI impl__Init_CVSListBoxBase__IEAAXXZ(CVSListBoxBase* self) {
    if (self) self->CVSListBoxBase::Init();
}
// Symbol: ?OnClickButton@CVSListBoxBase@@UEAAXH@Z
extern "C" void MS_ABI impl__OnClickButton_CVSListBoxBase__UEAAXH_Z(CVSListBoxBase* self, int index) {
    if (self) self->CVSListBoxBase::OnClickButton(index);
}
// Symbol: ?OnCommand@CVSListBoxBase@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CVSListBoxBase__MEAAH_K_J_Z(CVSListBoxBase* self, WPARAM wp, LPARAM lp) {
    return self ? self->CVSListBoxBase::OnCommand(wp, lp) : FALSE;
}
// Symbol: ?OnCreate@CVSListBoxBase@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CVSListBoxBase__IEAAHPEAUtagCREATESTRUCTW___Z(CVSListBoxBase* self, CREATESTRUCTW* cs) {
    return self ? self->CVSListBoxBase::OnCreate(cs) : -1;
}
// Symbol: ?OnEnable@CVSListBoxBase@@IEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CVSListBoxBase__IEAAXH_Z(CVSListBoxBase* self, BOOL enable) {
    if (self) self->CVSListBoxBase::OnEnable(enable);
}
// Symbol: ?OnEndEditLabel@CVSListBoxBase@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnEndEditLabel_CVSListBoxBase__UEAAXPEB_W_Z(CVSListBoxBase* self, const wchar_t* label) {
    if (self) self->CVSListBoxBase::OnEndEditLabel(label);
}
// Symbol: ?OnEraseBkgnd@CVSListBoxBase@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CVSListBoxBase__IEAAHPEAVCDC___Z(CVSListBoxBase* self, CDC* dc) {
    return self ? self->CVSListBoxBase::OnEraseBkgnd(dc) : TRUE;
}
// Symbol: ?OnGetDlgCode@CVSListBoxBase@@IEAAIXZ
extern "C" unsigned int MS_ABI impl__OnGetDlgCode_CVSListBoxBase__IEAAIXZ(CVSListBoxBase* self) {
    return self ? self->CVSListBoxBase::OnGetDlgCode() : 0;
}
// Symbol: ?OnKey@CVSListBoxBase@@UEAAXGE@Z
extern "C" void MS_ABI impl__OnKey_CVSListBoxBase__UEAAXGE_Z(CVSListBoxBase* self, WORD key, BYTE flags) {
    if (self) self->CVSListBoxBase::OnKey(key, flags);
}
// Symbol: ?OnSetFocus@CVSListBoxBase@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CVSListBoxBase__IEAAXPEAVCWnd___Z(CVSListBoxBase* self, CWnd* old) {
    if (self) self->CVSListBoxBase::OnSetFocus(old);
}
// Symbol: ?OnSize@CVSListBoxBase@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CVSListBoxBase__IEAAXIHH_Z(CVSListBoxBase* self, UINT type, int cx, int cy) {
    if (self) self->CVSListBoxBase::OnSize(type, cx, cy);
}
// Symbol: ?PreSubclassWindow@CVSListBoxBase@@MEAAXXZ
extern "C" void MS_ABI impl__PreSubclassWindow_CVSListBoxBase__MEAAXXZ(CVSListBoxBase* self) {
    if (self) self->CVSListBoxBase::PreSubclassWindow();
}
// Symbol: ?SetGrayDisabledButtons@CVSListBoxBase@@QEAAXH@Z
extern "C" void MS_ABI impl__SetGrayDisabledButtons_CVSListBoxBase__QEAAXH_Z(CVSListBoxBase* self, BOOL enable) {
    if (self) self->CVSListBoxBase::SetGrayDisabledButtons(enable);
}
// Symbol: ?SetStandardButtons@CVSListBoxBase@@QEAAHI@Z
extern "C" int MS_ABI impl__SetStandardButtons_CVSListBoxBase__QEAAHI_Z(CVSListBoxBase* self, UINT mask) {
    return self ? self->CVSListBoxBase::SetStandardButtons(mask) : FALSE;
}
// Symbol: ?OnGetFont@CVSListBoxBase@@IEAAPEAUHFONT__@@XZ
extern "C" void* MS_ABI impl__OnGetFont_CVSListBoxBase__IEAAPEAUHFONT____XZ(const CVSListBoxBase* self) {
    return self ? self->CVSListBoxBase::OnGetFont() : nullptr;
}
// Symbol: ?OnPaint@CVSListBoxBase@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CVSListBoxBase__IEAAXXZ(CVSListBoxBase* self) {
    if (self) self->CVSListBoxBase::OnPaint();
}
// Symbol: ?OnSetFont@CVSListBoxBase@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CVSListBoxBase__IEAAXPEAVCFont__H_Z(CVSListBoxBase* self, CFont* font, BOOL redraw) {
    if (self) self->CVSListBoxBase::OnSetFont(font ? static_cast<HFONT>(font->GetSafeHandle()) : nullptr, redraw);
}
// Symbol: ?GetRuntimeClass@CVSListBoxBase@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CVSListBoxBase__UEBAPEAUCRuntimeClass__XZ(const CVSListBoxBase*) {
    return CVSListBoxBase::GetThisClass();
}
// Symbol: ?GetThisClass@CVSListBoxBase@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CVSListBoxBase__SAPEAUCRuntimeClass__XZ() {
    return CVSListBoxBase::GetThisClass();
}
// Symbol: ?OnSetText@CVSListBoxBase@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CVSListBoxBase__IEAAHPEB_W_Z(CVSListBoxBase* self, const wchar_t* text) {
    return self ? static_cast<int>(self->SetCaption(0, reinterpret_cast<LPARAM>(text))) : FALSE;
}
