#include "detail/CMFCDesktopAlertWndButtonSupport.h"
#include "detail/DialogExMembers.h"
#include "detail/DlgcoreSupport.h"
#include "detail/FeatureDialogTemplate.h"
#include <algorithm>
#include <cwchar>
#include <new>
#include "detail/MessageMapEntries.h"
#include "detail/VirtualCall.h"

using namespace openmfc::detail;
extern "C" BOOL MS_ABI impl__OnCommand_CDialogEx__MEAAH_K_J_Z(CDialogEx*, WPARAM, LPARAM);
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CDialogEx__UEAAHPEAUtagMSG___Z(CDialogEx*, MSG*);
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CDialogEx__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CDialogEx*, CDC*, CWnd*, UINT);
extern "C" void MS_ABI impl__OnFillPopupWindowBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z(
    CMFCVisualManager*, CDC*, CRect);

OPENMFC_BEGIN_MESSAGE_MAP(CMFCDesktopAlertDialog, CDialogEx)
    ON_WM_CREATE()
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_LBUTTONDOWN()
    ON_WM_SETFOCUS()
    ON_WM_CTLCOLOR()
    ON_MESSAGE(WM_PRINTCLIENT, &CMFCDesktopAlertDialog::Print)
END_MESSAGE_MAP()

namespace {
bool IsStatic(HWND hwnd) {
    wchar_t type[16];
    return ::GetClassNameW(hwnd, type, 16) && ::lstrcmpiW(type, L"Static") == 0;
}
bool IsIcon(HWND hwnd) {
    return IsStatic(hwnd) && (::GetWindowLongW(hwnd, GWL_STYLE) & SS_TYPEMASK) == SS_ICON;
}
HFONT TextFont() {
    return static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
}
} // namespace

CMFCDesktopAlertDialog::~CMFCDesktopAlertDialog() {
    if (m_hWnd) DestroyWindow();
    openmfc::detail::DestroyMembers(this);
}

CRuntimeClass* CMFCDesktopAlertDialog::GetRuntimeClass() const {
    return &classCMFCDesktopAlertDialog;
}

CSize CMFCDesktopAlertDialog::GetOptimalTextSize(const CString& str) {
    if (str.IsEmpty()) return CSize(0, 0);
    RECT window{};
    ::GetWindowRect(m_hWnd, &window);
    RECT work = alert::WorkArea({window.left, window.top});
    HDC dc = ::GetDC(m_hWnd);
    if (!dc) return CSize(0, 0);
    auto previous = ::SelectObject(dc, TextFont());
    TEXTMETRICW metrics{};
    ::GetTextMetricsW(dc, &metrics);
    int line = metrics.tmHeight ? metrics.tmHeight : 16;
    RECT rect{};
    for (int rows = 1; ; ++rows) {
        int width = rows * line * 3, height = rows * line;
        rect = {0, 0, width, height};
        int actual = ::DrawTextW(dc, str.GetString(), str.GetLength(), &rect,
                                 DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        if (actual <= height || width > work.right - work.left || height > work.bottom - work.top) break;
    }
    ::SelectObject(dc, previous);
    ::ReleaseDC(m_hWnd, dc);
    return CSize(rect.right + 5, rect.bottom + 5);
}

BOOL CMFCDesktopAlertDialog::CreateFromParams(CMFCDesktopAlertWndInfo& info, CMFCDesktopAlertWnd* parent) {
    if (!parent || !parent->m_hWnd || m_hWnd) return FALSE;
    m_pParentPopup = parent;
    m_bDefault = TRUE;
    m_Params = info;
    static const FeatureDialogTemplate empty(L"", 20, 20, DS_CONTROL | WS_CHILD | WS_CLIPSIBLINGS);
    if (::FindResourceW(AfxGetResourceHandle(), MAKEINTRESOURCEW(0x42a2), RT_DIALOG)) {
        if (!CDialog::Create(0x42a2u, parent)) return FALSE;
    } else if (!CDialog::CreateIndirect(empty.Data(), parent, nullptr)) return FALSE;

    int margin = 10;
    CString text = info.m_strText.GetLength() > 512 ? info.m_strText.Left(511) : info.m_strText;
    CString link = info.m_strURL.GetLength() > 512 ? info.m_strURL.Left(511) : info.m_strURL;
    CSize textSize = GetOptimalTextSize(text), linkSize = GetOptimalTextSize(link);
    const int width = (std::max)(textSize.cx, linkSize.cx);
    int x = margin, y = margin, iconHeight = 0;
    if (info.m_hIcon) {
        ICONINFO ii{};
        BITMAP bitmap{};
        if (::GetIconInfo(info.m_hIcon, &ii)) {
            ::GetObjectW(ii.hbmColor ? ii.hbmColor : ii.hbmMask, sizeof(bitmap), &bitmap);
            if (!ii.hbmColor) bitmap.bmHeight /= 2;
            if (ii.hbmColor) ::DeleteObject(ii.hbmColor);
            if (ii.hbmMask) ::DeleteObject(ii.hbmMask);
        }
        RECT icon{x, y, x + bitmap.bmWidth, y + bitmap.bmHeight};
        if (!m_wndIcon.Create(L"", WS_CHILD | SS_ICON | SS_REALSIZEIMAGE, icon, this, 0xffff)) return FALSE;
        ::SendMessageW(m_wndIcon.m_hWnd, STM_SETICON, reinterpret_cast<WPARAM>(info.m_hIcon), 0);
        x += bitmap.bmWidth + margin;
        iconHeight = bitmap.bmHeight + 2 * margin;
    }
    if (!text.IsEmpty()) {
        RECT rect{x, y, x + width, y + textSize.cy};
        if (!m_wndText.Create(text, WS_CHILD | WS_VISIBLE, rect, this, 0xffff)) return FALSE;
        ::SendMessageW(m_wndText.m_hWnd, WM_SETFONT, reinterpret_cast<WPARAM>(TextFont()), TRUE);
        y = rect.bottom + margin;
    }
    if (!link.IsEmpty()) {
        m_btnURL.m_bMultilineText = TRUE;
        m_btnURL.m_bAlwaysUnderlineText = FALSE;
        m_btnURL.m_bDefaultClickProcess = TRUE;
        m_btnURL.m_bDrawFocus = FALSE;
        RECT rect{x, y, x + width, y + linkSize.cy};
        if (!m_btnURL.Create(link, WS_CHILD | WS_VISIBLE, rect, this, info.m_nURLCmdID)) return FALSE;
        y = rect.bottom + margin;
    }
    m_sizeDlg = CSize(x + width + margin, (std::max)(y, iconHeight));
    return TRUE;
}

CSize CMFCDesktopAlertDialog::GetDlgSize() { return m_bDefault ? m_sizeDlg : CSize(0, 0); }
BOOL CMFCDesktopAlertDialog::HasFocus() const {
    if (m_bMenuIsActive) return TRUE;
    CWnd* main = AfxGetMainWnd();
    if (!main || !main->m_hWnd || ::IsIconic(main->m_hWnd) || !::IsWindowVisible(main->m_hWnd) ||
        ::GetForegroundWindow() != main->m_hWnd) return FALSE;
    HWND focus = ::GetFocus();
    return focus && (focus == m_hWnd || ::IsChild(m_hWnd, focus));
}

BOOL CMFCDesktopAlertDialog::OnCommand(WPARAM wp, LPARAM lp) {
    HWND control = reinterpret_cast<HWND>(lp);
    if (m_pParentPopup && control) {
        if (m_pParentPopup->ProcessCommand(control)) return TRUE;
        if (control == m_btnURL.m_hWnd && LOWORD(wp) == ::GetDlgCtrlID(control) &&
            m_pParentPopup->OnClickLinkButton(LOWORD(wp))) return TRUE;
    }
    return impl__OnCommand_CDialogEx__MEAAH_K_J_Z(this, wp, lp);
}

int CMFCDesktopAlertDialog::OnCreate(CREATESTRUCTW*) {
    if (Default() == -1) return -1;
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(m_hWnd)));
    if (parent && parent->IsKindOf(&classCMFCDesktopAlertWnd))
        m_pParentPopup = static_cast<CMFCDesktopAlertWnd*>(parent);
    return 0;
}

HBRUSH CMFCDesktopAlertDialog::OnCtlColor(CDC* dc, CWnd* wnd, UINT kind) {
    if (kind != CTLCOLOR_STATIC)
        return impl__OnCtlColor_CDialogEx__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(this, dc, wnd, kind);
    ::SetBkMode(dc->m_hDC, TRANSPARENT);
    ::SetTextColor(dc->m_hDC, ::GetSysColor(COLOR_WINDOWTEXT));
    return static_cast<HBRUSH>(::GetStockObject(NULL_BRUSH));
}

BOOL CMFCDesktopAlertDialog::OnInitDialog() {
    CDialog::OnInitDialog();
    for (HWND child = ::GetTopWindow(m_hWnd); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        auto* wnd = static_cast<CWnd*>(CWnd::FromHandlePermanent(child));
        if (wnd && wnd->IsKindOf(&CMFCButton::classCMFCButton)) static_cast<CMFCButton*>(wnd)->m_bDrawFocus = FALSE;
        else if (IsIcon(child)) ::ShowWindow(child, SW_HIDE);
    }
    return TRUE;
}

void CMFCDesktopAlertDialog::OnDraw(CDC* dc) {
    if (!dc || !dc->m_hDC) return;
    CRect rect;
    ::GetClientRect(m_hWnd, rect);
    openmfc::detail::Virtual<121>(impl__OnFillPopupWindowBackground_CMFCVisualManager__UEAAXPEAVCDC__VCRect___Z)(
        CMFCVisualManager::GetInstance(), dc, rect);
    for (HWND child = ::GetTopWindow(m_hWnd); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
        if (!IsIcon(child)) continue;
        RECT icon{};
        ::GetWindowRect(child, &icon);
        ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<POINT*>(&icon), 2);
        HICON image = reinterpret_cast<HICON>(::SendMessageW(child, STM_GETICON, 0, 0));
        if (image) ::DrawIconEx(dc->m_hDC, icon.left, icon.top, image, icon.right - icon.left,
                                icon.bottom - icon.top, 0, nullptr, DI_NORMAL);
    }
}

BOOL CMFCDesktopAlertDialog::OnEraseBkgnd(CDC*) { return TRUE; }
void CMFCDesktopAlertDialog::OnPaint() { alert::Paint(this, TRUE); }
LRESULT CMFCDesktopAlertDialog::Print(WPARAM wp, LPARAM lp) { return alert::Print(this, wp, lp, TRUE); }
LRESULT CMFCDesktopAlertDialog::OnPrintClient(CDC* dc, UINT flags) {
    if (flags & PRF_CLIENT) OnDraw(dc);
    return 0;
}

void CMFCDesktopAlertDialog::OnLButtonDown(UINT, CPoint point) {
    Default();
    ::SendMessageW(::GetParent(m_hWnd), WM_LBUTTONDOWN, 0, MAKELPARAM(point.x, point.y));
    ::SetFocus(m_hWnd);
}

void CMFCDesktopAlertDialog::OnSetFocus(CWnd* old) {
    if (m_bDontSetFocus && old && old->m_hWnd) ::SetFocus(old->m_hWnd);
    else Default();
}

BOOL CMFCDesktopAlertDialog::PreTranslateMessage(MSG* message) {
    if (message && message->message == WM_LBUTTONDOWN && m_pParentPopup &&
        (message->hwnd == m_hWnd || IsStatic(message->hwnd))) m_pParentPopup->StartWindowMove();
    return impl__PreTranslateMessage_CDialogEx__UEAAHPEAUtagMSG___Z(this, message);
}

// SDK export adapters
// Symbol: ??0CMFCDesktopAlertDialog@@QEAA@XZ
extern "C" CMFCDesktopAlertDialog* MS_ABI impl___0CMFCDesktopAlertDialog__QEAA_XZ(CMFCDesktopAlertDialog* self) {
    return new (self) CMFCDesktopAlertDialog();
}
// Symbol: ??1CMFCDesktopAlertDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCDesktopAlertDialog__UEAA_XZ(CMFCDesktopAlertDialog* self) {
    self->CMFCDesktopAlertDialog::~CMFCDesktopAlertDialog();
}
// Symbol: ?CreateObject@CMFCDesktopAlertDialog@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCDesktopAlertDialog__SAPEAVCObject__XZ() {
    return new CMFCDesktopAlertDialog();
}
// Symbol: ?CreateFromParams@CMFCDesktopAlertDialog@@QEAAHAEAVCMFCDesktopAlertWndInfo@@PEAVCMFCDesktopAlertWnd@@@Z
extern "C" BOOL MS_ABI impl__CreateFromParams_CMFCDesktopAlertDialog__QEAAHAEAVCMFCDesktopAlertWndInfo__PEAVCMFCDesktopAlertWnd___Z(
    CMFCDesktopAlertDialog* self, CMFCDesktopAlertWndInfo& info, CMFCDesktopAlertWnd* parent) {
    return self->CMFCDesktopAlertDialog::CreateFromParams(info, parent);
}
// Symbol: ?GetDlgSize@CMFCDesktopAlertDialog@@QEAA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetDlgSize_CMFCDesktopAlertDialog__QEAA_AVCSize__XZ(
    CMFCDesktopAlertDialog* self, CSize* out) {
    *out = self->GetDlgSize();
    return out;
}
// Symbol: ?GetOptimalTextSize@CMFCDesktopAlertDialog@@IEAA?AVCSize@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" CSize* MS_ABI impl__GetOptimalTextSize_CMFCDesktopAlertDialog__IEAA_AVCSize__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCDesktopAlertDialog* self, CSize* out, CString text) {
    *out = self->GetOptimalTextSize(text);
    return out;
}
// Symbol: ?HasFocus@CMFCDesktopAlertDialog@@QEBAHXZ
extern "C" BOOL MS_ABI impl__HasFocus_CMFCDesktopAlertDialog__QEBAHXZ(const CMFCDesktopAlertDialog* self) {
    return self->CMFCDesktopAlertDialog::HasFocus();
}
// Symbol: ?OnCommand@CMFCDesktopAlertDialog@@MEAAH_K_J@Z
extern "C" BOOL MS_ABI impl__OnCommand_CMFCDesktopAlertDialog__MEAAH_K_J_Z(
    CMFCDesktopAlertDialog* self, WPARAM wp, LPARAM lp) {
    return self->CMFCDesktopAlertDialog::OnCommand(wp, lp);
}
// Symbol: ?OnCreate@CMFCDesktopAlertDialog@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCDesktopAlertDialog__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCDesktopAlertDialog* self, CREATESTRUCTW* params) {
    return self->CMFCDesktopAlertDialog::OnCreate(params);
}
// Symbol: ?OnCtlColor@CMFCDesktopAlertDialog@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCDesktopAlertDialog__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CMFCDesktopAlertDialog* self, CDC* dc, CWnd* wnd, UINT kind) {
    return self->CMFCDesktopAlertDialog::OnCtlColor(dc, wnd, kind);
}
// Symbol: ?OnDraw@CMFCDesktopAlertDialog@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCDesktopAlertDialog__MEAAXPEAVCDC___Z(
    CMFCDesktopAlertDialog* self, CDC* dc) {
    self->CMFCDesktopAlertDialog::OnDraw(dc);
}
// Symbol: ?OnEraseBkgnd@CMFCDesktopAlertDialog@@IEAAHPEAVCDC@@@Z
extern "C" BOOL MS_ABI impl__OnEraseBkgnd_CMFCDesktopAlertDialog__IEAAHPEAVCDC___Z(
    CMFCDesktopAlertDialog* self, CDC* dc) {
    return self->CMFCDesktopAlertDialog::OnEraseBkgnd(dc);
}
// Symbol: ?OnInitDialog@CMFCDesktopAlertDialog@@MEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCDesktopAlertDialog__MEAAHXZ(CMFCDesktopAlertDialog* self) {
    return self->CMFCDesktopAlertDialog::OnInitDialog();
}
// Symbol: ?OnLButtonDown@CMFCDesktopAlertDialog@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCDesktopAlertDialog__IEAAXIVCPoint___Z(
    CMFCDesktopAlertDialog* self, UINT flags, CPoint point) {
    self->CMFCDesktopAlertDialog::OnLButtonDown(flags, point);
}
// Symbol: ?OnPaint@CMFCDesktopAlertDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCDesktopAlertDialog__IEAAXXZ(CMFCDesktopAlertDialog* self) {
    self->CMFCDesktopAlertDialog::OnPaint();
}
// Symbol: ?OnPrintClient@CMFCDesktopAlertDialog@@IEAA_JPEAVCDC@@I@Z
extern "C" LRESULT MS_ABI impl__OnPrintClient_CMFCDesktopAlertDialog__IEAA_JPEAVCDC__I_Z(
    CMFCDesktopAlertDialog* self, CDC* dc, UINT flags) {
    return self->CMFCDesktopAlertDialog::OnPrintClient(dc, flags);
}
// Symbol: ?OnSetFocus@CMFCDesktopAlertDialog@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCDesktopAlertDialog__IEAAXPEAVCWnd___Z(
    CMFCDesktopAlertDialog* self, CWnd* old) {
    self->CMFCDesktopAlertDialog::OnSetFocus(old);
}
// Symbol: ?PreTranslateMessage@CMFCDesktopAlertDialog@@UEAAHPEAUtagMSG@@@Z
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CMFCDesktopAlertDialog__UEAAHPEAUtagMSG___Z(
    CMFCDesktopAlertDialog* self, MSG* message) {
    return self->CMFCDesktopAlertDialog::PreTranslateMessage(message);
}
