#include "detail/CMFCDesktopAlertWndButtonSupport.h"
#include <algorithm>
#include <memory>
#include "detail/MessageMapEntries.h"

using namespace openmfc::detail;
extern "C" UINT impl__AFX_WM_ON_CLOSEPOPUPWINDOW__3IA;
extern "C" SIZE* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(SIZE*);
extern "C" int MS_ABI impl__Load_CDialogTemplate__QEAAHPEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl__GetSizeInPixels_CDialogTemplate__QEBAXPEAUtagSIZE___Z(const void*, SIZE*);

OPENMFC_BEGIN_MESSAGE_MAP(CMFCDesktopAlertWnd, CWnd)
    ON_WM_TIMER()
    ON_WM_NCDESTROY()
    ON_WM_ERASEBKGND()
    ON_WM_PAINT()
    ON_WM_DESTROY()
    ON_WM_CLOSE()
    ON_WM_WINDOWPOSCHANGED()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONUP()
    ON_WM_LBUTTONDOWN()
    OPENMFC_MAP_ENTRY(WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, &CMFCDesktopAlertWnd::OnCancelMode)
    ON_MESSAGE(WM_PRINTCLIENT, &CMFCDesktopAlertWnd::Print)
END_MESSAGE_MAP()

namespace {
constexpr UINT_PTR autoCloseTimer = 0xec0e, animationTimer = 0xec0f, activeTimer = 0xec10;
enum Animation { None, Unfold, Slide, Fade, System = 999 };

int AnimationType(const CMFCDesktopAlertWnd& wnd) {
    if (wnd.m_AnimationType != System) return wnd.m_AnimationType;
    BOOL animate = FALSE, fade = FALSE;
    ::SystemParametersInfoW(SPI_GETMENUANIMATION, 0, &animate, 0);
    ::SystemParametersInfoW(SPI_GETMENUFADE, 0, &fade, 0);
    return !animate ? None : fade ? Fade : Slide;
}

int Bounded(int coordinate, int lower, int upper) {
    return (std::max)(lower, (std::min)(coordinate, upper));
}

void SetCloseTimer(CMFCDesktopAlertWnd& wnd) {
    if (wnd.m_nAutoCloseTime > 0) ::SetTimer(wnd.m_hWnd, autoCloseTimer, wnd.m_nAutoCloseTime, nullptr);
}

void StopMoving(CMFCDesktopAlertWnd& wnd) {
    if (!wnd.m_bMoving) return;
    wnd.m_bMoving = FALSE;
    if (::GetCapture() == wnd.m_hWnd) ::ReleaseCapture();
    SetCloseTimer(wnd);
    RECT bounds{};
    ::GetWindowRect(wnd.m_hWnd, &bounds);
    wnd.m_ptLastPos = CPoint(bounds.left, bounds.top);
}

void ShowChildren(CMFCDesktopAlertWnd& wnd, BOOL show) {
    const int command = show ? SW_SHOWNOACTIVATE : SW_HIDE;
    if (wnd.m_pWndDlg) ::ShowWindow(wnd.m_pWndDlg->m_hWnd, command);
    if (wnd.m_btnClose.m_hWnd) ::ShowWindow(wnd.m_btnClose.m_hWnd, command);
    if (wnd.m_btnMenu.m_hWnd) ::ShowWindow(wnd.m_btnMenu.m_hWnd, command);
}

void FinishAnimation(CMFCDesktopAlertWnd& wnd) {
    ::KillTimer(wnd.m_hWnd, animationTimer);
    wnd.m_bAnimationIsDone = TRUE;
    ShowChildren(wnd, TRUE);
    if (wnd.m_nTransparency < 255)
        ::SetLayeredWindowAttributes(wnd.m_hWnd, 0, wnd.m_bIsActive ? 255 : wnd.m_nTransparency, LWA_ALPHA);
    SetCloseTimer(wnd);
    ::RedrawWindow(wnd.m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

bool MakeBitmap(CBitmap& bitmap, COLORREF*& pixels, CSize size) {
    if (bitmap.m_hObject) bitmap.DeleteObject();
    BITMAPINFO info{};
    auto& header = info.bmiHeader;
    header.biSize = sizeof(header);
    header.biWidth = size.cx;
    header.biHeight = -size.cy;
    header.biPlanes = 1;
    header.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP image = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    pixels = static_cast<COLORREF*>(bits);
    return image && bitmap.Attach(image);
}

void PrintChild(HWND window, HWND child, HDC dc) {
    if (!child) return;
    RECT rect{};
    ::GetWindowRect(child, &rect);
    ::MapWindowPoints(nullptr, window, reinterpret_cast<POINT*>(&rect), 2);
    int saved = ::SaveDC(dc);
    ::SetViewportOrgEx(dc, rect.left, rect.top, nullptr);
    ::SendMessageW(child, WM_PRINT, reinterpret_cast<WPARAM>(dc), PRF_CLIENT | PRF_CHILDREN | PRF_ERASEBKGND);
    ::RestoreDC(dc, saved);
}

bool PrepareBitmaps(CMFCDesktopAlertWnd& wnd, BOOL show, RECT rect) {
    CSize size = wnd.m_FinalSize;
    if (!wnd.m_bmpScreenSrc.m_hObject) {
        if (!MakeBitmap(wnd.m_bmpScreenSrc, wnd.m_cFadeSrcBits, size) ||
            !MakeBitmap(wnd.m_bmpScreenDst, wnd.m_cFadeDstBits, size) ||
            !MakeBitmap(wnd.m_bmpScreenTmp, wnd.m_cFadeTmpBits, size)) return false;
    }
    HDC screen = ::GetDC(nullptr);
    HDC memory = ::CreateCompatibleDC(screen);
    if (!screen || !memory) {
        if (screen) ::ReleaseDC(nullptr, screen);
        if (memory) ::DeleteDC(memory);
        return false;
    }
    auto old = ::SelectObject(memory, wnd.m_bmpScreenSrc.m_hObject);
    if (show) ::BitBlt(memory, 0, 0, size.cx, size.cy, screen, rect.left, rect.top, SRCCOPY);
    ::SelectObject(memory, wnd.m_bmpScreenDst.m_hObject);
    RECT bounds{0, 0, size.cx, size.cy};
    ::FillRect(memory, &bounds, ::GetSysColorBrush(COLOR_BTNFACE));
    wnd.OnDraw(impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(memory));
    if (wnd.m_pWndDlg) PrintChild(wnd.m_hWnd, wnd.m_pWndDlg->m_hWnd, memory);
    PrintChild(wnd.m_hWnd, wnd.m_btnClose.m_hWnd, memory);
    PrintChild(wnd.m_hWnd, wnd.m_btnMenu.m_hWnd, memory);
    ::GdiFlush();
    ::SelectObject(memory, old);
    ::DeleteDC(memory);
    ::ReleaseDC(nullptr, screen);
    return true;
}
} // namespace

CMFCDesktopAlertWnd::~CMFCDesktopAlertWnd() {
    m_pWndOwner = nullptr;
    if (m_hWnd) DestroyWindow();
    delete m_pWndDlg;
}

CRuntimeClass* CMFCDesktopAlertWnd::GetRuntimeClass() const { return &classCMFCDesktopAlertWnd; }

BOOL CMFCDesktopAlertWnd::Create(CWnd* owner, CMFCDesktopAlertWndInfo& info, HMENU menu, CPoint point) {
    if (m_hWnd || !owner || !owner->m_hWnd) return FALSE;
    m_uiDlgResID = 0;
    m_hMenu = menu;
    m_pWndOwner = owner;
    m_pWndDlg = new CMFCDesktopAlertDialog;
    return CommonCreate(point, &info);
}

BOOL CMFCDesktopAlertWnd::Create(CWnd* owner, UINT id, HMENU menu, CPoint point, CRuntimeClass* runtime) {
    if (m_hWnd || !owner || !owner->m_hWnd || !runtime || !runtime->IsDerivedFrom(&classCMFCDesktopAlertDialog))
        return FALSE;
    m_pWndDlg = static_cast<CMFCDesktopAlertDialog*>(runtime->CreateObject());
    if (!m_pWndDlg) return FALSE;
    m_uiDlgResID = id;
    m_hMenu = menu;
    m_pWndOwner = owner;
    return CommonCreate(point, nullptr);
}

BOOL CMFCDesktopAlertWnd::CommonCreate(CPoint point, CMFCDesktopAlertWndInfo* params) {
    if (!m_pWndOwner || !m_pWndDlg || m_hWnd) return FALSE;
    auto fail = [&]() {
        // The caller retains ownership when creation fails.
        m_pWndOwner = nullptr;
        if (m_hWnd) DestroyWindow();
        delete m_pWndDlg;
        m_pWndDlg = nullptr;
        return FALSE;
    };
    DWORD ex = WS_EX_TOOLWINDOW | WS_EX_TOPMOST;
    if (m_nTransparency < 255) ex |= WS_EX_LAYERED;
    RECT empty{};
    if (!CWnd::CreateEx(ex, L"STATIC", L"", WS_POPUP | WS_CLIPSIBLINGS, empty, m_pWndOwner, 0, nullptr))
        return fail();
    m_pWndDlg->m_pParentPopup = this;
    m_pWndDlg->m_bDontSetFocus = TRUE;
    if (params ? !m_pWndDlg->CreateFromParams(*params, this) : !m_pWndDlg->Create(m_uiDlgResID, this))
        return fail();
    CSize size = params ? m_pWndDlg->GetDlgSize() : GetDialogSize();
    if (size.cx <= 0 || size.cy <= 0) {
        RECT dialog{};
        ::GetWindowRect(m_pWndDlg->m_hWnd, &dialog);
        size = CSize(dialog.right - dialog.left, dialog.bottom - dialog.top);
    }
    SIZE image{};
    impl__Size_CMenuImages__SA_AVCSize__XZ(&image);
    int buttonWidth = image.cx + 6, buttonHeight = image.cy + 6;
    int count = !!m_bHasCloseButton + !!m_hMenu;
    int extra = count * (buttonWidth + m_nBtnMarginHorz);
    if (m_bSmallCaption) size.cx += extra;
    else size.cx = (std::max)(size.cx, extra + 2 * m_nBtnMarginHorz);
    const int caption = GetCaptionHeight();
    m_FinalSize = CSize(size.cx + 2, size.cy + caption + 2);
    int x = size.cx - m_nBtnMarginHorz - buttonWidth;
    int y = m_bSmallCaption ? m_nBtnMarginVert : (caption - buttonHeight) / 2 + 1;
    auto button = [&](CMFCDesktopAlertWndButton& target, BOOL close) {
        target.m_bIsCaptionButton = !m_bSmallCaption;
        target.m_bIsCloseButton = close;
        target.m_nFlatStyle = 3;
        target.m_bDrawFocus = FALSE;
        RECT rect{x, y, x + buttonWidth, y + buttonHeight};
        x -= buttonWidth + m_nBtnMarginHorz;
        return target.Create(L"", WS_CHILD, rect, m_bSmallCaption ? static_cast<CWnd*>(m_pWndDlg) : this,
                             static_cast<UINT>(-1));
    };
    if ((m_bHasCloseButton && !button(m_btnClose, TRUE)) || (m_hMenu && !button(m_btnMenu, FALSE))) return fail();
    ::SetWindowPos(m_pWndDlg->m_hWnd, nullptr, 1, caption + 1, size.cx, size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
    if (!OnBeforeShow(point)) return fail();
    RECT work = alert::WorkArea({point.x, point.y});
    if (point.x == -1 && point.y == -1) {
        point.x = work.right - m_FinalSize.cx;
        point.y = work.bottom - m_FinalSize.cy;
    }
    point.x = Bounded(point.x, work.left, work.right - m_FinalSize.cx);
    point.y = Bounded(point.y, work.top, work.bottom - m_FinalSize.cy);
    m_ptLastPos = point;
    ::SetWindowPos(m_hWnd, HWND_TOPMOST, point.x, point.y, m_FinalSize.cx, m_FinalSize.cy, SWP_NOACTIVATE);
    StartAnimation(TRUE);
    ::SetTimer(m_hWnd, activeTimer, 100, nullptr);
    ::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
    ::UpdateWindow(m_hWnd);
    return TRUE;
}

int CMFCDesktopAlertWnd::GetCaptionHeight() {
    if (m_bSmallCaption) return 7;
    SIZE image{};
    impl__Size_CMenuImages__SA_AVCSize__XZ(&image);
    return (std::max)(static_cast<int>(image.cy + 8), ::GetSystemMetrics(SM_CYSMCAPTION));
}

CRect CMFCDesktopAlertWnd::GetCaptionRect() {
    RECT rect{};
    ::GetClientRect(m_hWnd, &rect);
    return CRect(1, 1, rect.right - 1, 1 + GetCaptionHeight());
}

CSize CMFCDesktopAlertWnd::GetDialogSize() {
    if (!m_uiDlgResID) return CSize(0, 0);
    struct Template { HGLOBAL data; UINT size; BOOL systemFont; } data{};
    SIZE size{};
    if (impl__Load_CDialogTemplate__QEAAHPEB_W_Z(&data, MAKEINTRESOURCEW(m_uiDlgResID)))
        impl__GetSizeInPixels_CDialogTemplate__QEBAXPEAUtagSIZE___Z(&data, &size);
    if (data.data) ::GlobalFree(data.data);
    return CSize(size.cx, size.cy);
}

void CMFCDesktopAlertWnd::SetAnimationSpeed(UINT speed) {
    if (speed && speed <= 200) m_AnimationSpeed = (std::max)(2u, speed);
}

void CMFCDesktopAlertWnd::StartAnimation(BOOL show) {
    if (!m_hWnd) return;
    RECT rect{};
    ::GetWindowRect(m_hWnd, &rect);
    int type = AnimationType(*this);
    if (type == None || ::GetSystemMetrics(SM_REMOTESESSION) ||
        !PrepareBitmaps(*this, show, rect)) {
        if (show) FinishAnimation(*this);
        else ::SendMessageW(m_hWnd, WM_CLOSE, 0, 0);
        return;
    }
    RECT work = alert::WorkArea({rect.left, rect.top});
    m_bIsAnimRight = rect.left < (work.left + work.right) / 2;
    m_bIsAnimDown = rect.top < (work.top + work.bottom) / 2;
    m_bAnimationIsDone = FALSE;
    m_bFadeOutAnimation = !show;
    m_iFadePercent = show ? 0 : 100;
    m_iFadeStep = show ? 10 : -10;
    int shorter = (std::max)(1, (std::min)(m_FinalSize.cx, m_FinalSize.cy));
    m_nAnimStepX = m_FinalSize.cx * 10 / shorter;
    m_nAnimStepY = m_FinalSize.cy * 10 / shorter;
    m_AnimSize = m_FinalSize;
    if (show && type == Unfold) m_AnimSize.cx = m_nAnimStepX;
    if (show && (type == Unfold || type == Slide)) m_AnimSize.cy = m_nAnimStepY;
    ShowChildren(*this, FALSE);
    ::SetTimer(m_hWnd, animationTimer, m_AnimationSpeed, nullptr);
    ::InvalidateRect(m_hWnd, nullptr, FALSE);
}

void CMFCDesktopAlertWnd::DrawAnimation(CDC* dc) {
    if (!dc || !dc->m_hDC) return;
    if (m_bAnimationIsDone || !m_cFadeSrcBits || !m_cFadeDstBits || !m_cFadeTmpBits) {
        OnDraw(dc);
        return;
    }
    const int width = m_FinalSize.cx, height = m_FinalSize.cy;
    HDC memory = ::CreateCompatibleDC(dc->m_hDC);
    if (!memory) return;
    HGDIOBJ old = ::SelectObject(memory, m_bmpScreenSrc.m_hObject);
    if (AnimationType(*this) == Fade) {
        const int percent = Bounded(m_iFadePercent, 0, 100);
        for (size_t i = 0; i < static_cast<size_t>(width) * height; ++i) {
            COLORREF from = m_cFadeSrcBits[i], to = m_cFadeDstBits[i];
            auto blend = [percent](int a, int b) { return (a * (100 - percent) + b * percent) / 100; };
            m_cFadeTmpBits[i] = RGB(blend(GetRValue(from), GetRValue(to)),
                                    blend(GetGValue(from), GetGValue(to)),
                                    blend(GetBValue(from), GetBValue(to)));
        }
        ::SelectObject(memory, m_bmpScreenTmp.m_hObject);
        ::BitBlt(dc->m_hDC, 0, 0, width, height, memory, 0, 0, SRCCOPY);
        ::GdiFlush();
    } else {
        ::BitBlt(dc->m_hDC, 0, 0, width, height, memory, 0, 0, SRCCOPY);
        int cx = Bounded(m_AnimSize.cx, 0, width), cy = Bounded(m_AnimSize.cy, 0, height);
        ::SelectObject(memory, m_bmpScreenDst.m_hObject);
        ::BitBlt(dc->m_hDC, m_bIsAnimRight ? 0 : width - cx, m_bIsAnimDown ? 0 : height - cy,
                 cx, cy, memory, m_bIsAnimRight ? width - cx : 0, m_bIsAnimDown ? height - cy : 0, SRCCOPY);
    }
    ::SelectObject(memory, old);
    ::DeleteDC(memory);
}

void CMFCDesktopAlertWnd::OnDraw(CDC* dc) {
    if (!dc || !dc->m_hDC) return;
    CRect rect;
    ::GetClientRect(m_hWnd, rect);
    auto* manager = CMFCVisualManager::GetInstance();
    manager->OnDrawPopupWindowBorder(dc, rect);
    rect = GetCaptionRect();
    COLORREF text = manager->OnDrawPopupWindowCaption(dc, rect, this);
    if (m_bSmallCaption) return;
    rect.left += 4;
    if (HWND button = m_btnMenu.m_hWnd ? m_btnMenu.m_hWnd : m_btnClose.m_hWnd) {
        RECT area{};
        ::GetWindowRect(button, &area);
        ::MapWindowPoints(nullptr, m_hWnd, reinterpret_cast<POINT*>(&area), 2);
        rect.right = area.left - 4;
    }
    if (HICON icon = reinterpret_cast<HICON>(::SendMessageW(m_hWnd, WM_GETICON, ICON_SMALL, 0))) {
        int cx = ::GetSystemMetrics(SM_CXSMICON), cy = ::GetSystemMetrics(SM_CYSMICON);
        ::DrawIconEx(dc->m_hDC, rect.left, rect.top + (rect.Height() - cy) / 2, icon, cx, cy, 0, nullptr, DI_NORMAL);
        rect.left += cx + 4;
    }
    CString title;
    const int length = ::GetWindowTextLengthW(m_hWnd);
    ::GetWindowTextW(m_hWnd, title.GetBuffer(length + 1), length + 1);
    title.ReleaseBuffer();
    int saved = ::SaveDC(dc->m_hDC);
    ::SetTextColor(dc->m_hDC, text);
    ::SetBkMode(dc->m_hDC, TRANSPARENT);
    ::SelectObject(dc->m_hDC, ::GetStockObject(DEFAULT_GUI_FONT));
    ::DrawTextW(dc->m_hDC, title, -1, rect, DT_NOPREFIX | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::RestoreDC(dc->m_hDC, saved);
}

BOOL CMFCDesktopAlertWnd::OnEraseBkgnd(CDC*) { return TRUE; }
void CMFCDesktopAlertWnd::OnPaint() { alert::Paint(this, FALSE); }
LRESULT CMFCDesktopAlertWnd::Print(WPARAM wp, LPARAM lp) { return alert::Print(this, wp, lp, FALSE); }
LRESULT CMFCDesktopAlertWnd::OnPrintClient(CDC* dc, UINT flags) {
    if (flags & PRF_CLIENT) OnDraw(dc);
    return 0;
}

void CMFCDesktopAlertWnd::OnClose() {
    HWND hwnd = m_hWnd;
    if (m_pWndOwner && m_pWndOwner->m_hWnd)
        ::SendMessageW(m_pWndOwner->m_hWnd, impl__AFX_WM_ON_CLOSEPOPUPWINDOW__3IA, 0, reinterpret_cast<LPARAM>(this));
    if (::IsWindow(hwnd)) ::DestroyWindow(hwnd);
}

void CMFCDesktopAlertWnd::OnDestroy() {
    ::KillTimer(m_hWnd, animationTimer);
    ::KillTimer(m_hWnd, autoCloseTimer);
    ::KillTimer(m_hWnd, activeTimer);
    if (m_pWndDlg && m_pWndDlg->m_hWnd) m_pWndDlg->DestroyWindow();
    delete m_pWndDlg;
    m_pWndDlg = nullptr;
    CWnd::OnDestroy();
}

void CMFCDesktopAlertWnd::OnNcDestroy() {
    const bool owned = m_pWndOwner != nullptr;
    CWnd::OnNcDestroy();
    if (owned) delete this;
}

BOOL CMFCDesktopAlertWnd::ProcessCommand(HWND control) {
    if (!control) return FALSE;
    if (control == m_btnClose.m_hWnd) {
        ::SendMessageW(m_hWnd, WM_CLOSE, 0, 0);
        return TRUE;
    }
    if (control != m_btnMenu.m_hWnd || !m_hMenu) return FALSE;
    RECT rect{};
    ::GetWindowRect(control, &rect);
    HWND hwnd = m_hWnd;
    m_pWndDlg->m_bMenuIsActive = TRUE;
    UINT cmd = ::TrackPopupMenu(m_hMenu, TPM_NONOTIFY | TPM_RETURNCMD,
                                rect.left, rect.bottom, 0, hwnd, nullptr);
    if (::IsWindow(hwnd)) {
        m_pWndDlg->m_bMenuIsActive = FALSE;
        if (cmd) ::PostMessageW(m_pWndOwner->m_hWnd, WM_COMMAND, cmd, 0);
        StopMoving(*this);
    }
    return TRUE;
}

BOOL CMFCDesktopAlertWnd::OnCommand(WPARAM wp, LPARAM lp) {
    return ProcessCommand(reinterpret_cast<HWND>(lp)) || CWnd::OnCommand(wp, lp);
}

void CMFCDesktopAlertWnd::StartWindowMove() {
    if (!m_hWnd || m_bMoving) return;
    POINT pt{};
    ::GetCursorPos(&pt);
    m_ptStartMove = CPoint(pt.x, pt.y);
    m_bMoving = TRUE;
    ::SetCapture(m_hWnd);
    ::KillTimer(m_hWnd, autoCloseTimer);
}

void CMFCDesktopAlertWnd::OnLButtonDown(UINT, CPoint) { StartWindowMove(); }
void CMFCDesktopAlertWnd::OnLButtonUp(UINT, CPoint) {
    StopMoving(*this);
    Default();
}
void CMFCDesktopAlertWnd::OnCancelMode() {
    Default();
    StopMoving(*this);
}

void CMFCDesktopAlertWnd::OnMouseMove(UINT, CPoint) {
    if (m_bMoving) {
        POINT cursor{};
        ::GetCursorPos(&cursor);
        RECT rect{}, work = alert::WorkArea(cursor);
        ::GetWindowRect(m_hWnd, &rect);
        int x = Bounded(rect.left + cursor.x - m_ptStartMove.x, work.left, work.right - m_FinalSize.cx);
        int y = Bounded(rect.top + cursor.y - m_ptStartMove.y, work.top, work.bottom - m_FinalSize.cy);
        m_ptStartMove = CPoint(cursor.x, cursor.y);
        ::SetWindowPos(m_hWnd, nullptr, x, y, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    Default();
}
void CMFCDesktopAlertWnd::OnWindowPosChanged(WINDOWPOS*) { Default(); }

void CMFCDesktopAlertWnd::OnTimer(UINT_PTR id) {
    if (id == autoCloseTimer) {
        if (!m_bMoving && !m_bIsActive) {
            ::KillTimer(m_hWnd, autoCloseTimer);
            StartAnimation(FALSE);
        }
        return;
    }
    if (id == activeTimer && !m_bMoving) {
        POINT cursor{};
        RECT rect{};
        ::GetCursorPos(&cursor);
        ::GetWindowRect(m_hWnd, &rect);
        BOOL active = ::PtInRect(&rect, cursor) || (m_pWndDlg && m_pWndDlg->HasFocus());
        if (active != m_bIsActive && m_nTransparency < 255)
            ::SetLayeredWindowAttributes(m_hWnd, 0, active ? 255 : m_nTransparency, LWA_ALPHA);
        m_bIsActive = active;
    }
    if (id != animationTimer || m_bAnimationIsDone) {
        Default();
        return;
    }
    int type = AnimationType(*this);
    int direction = m_bFadeOutAnimation ? -1 : 1;
    if (type == Fade) m_iFadePercent += m_iFadeStep;
    if (type == Unfold) m_AnimSize.cx += direction * m_nAnimStepX;
    if (type == Slide || type == Unfold) m_AnimSize.cy += direction * m_nAnimStepY;
    m_AnimSize.cx = Bounded(m_AnimSize.cx, 0, m_FinalSize.cx);
    m_AnimSize.cy = Bounded(m_AnimSize.cy, 0, m_FinalSize.cy);
    if (m_bFadeOutAnimation && !m_bIsActive &&
        (!m_AnimSize.cx || !m_AnimSize.cy || (type == Fade && m_iFadePercent <= 0))) {
        ::SendMessageW(m_hWnd, WM_CLOSE, 0, 0);
        return;
    }
    if (m_bIsActive || type == None || (!m_bFadeOutAnimation &&
        (type == Fade ? m_iFadePercent >= 100 :
            m_AnimSize.cx == m_FinalSize.cx && m_AnimSize.cy == m_FinalSize.cy))) {
        m_AnimSize = m_FinalSize;
        FinishAnimation(*this);
        return;
    }
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}

// SDK export adapters
// Symbol: ?Create@CMFCDesktopAlertWnd@@UEAAHPEAVCWnd@@IPEAUHMENU__@@VCPoint@@PEAUCRuntimeClass@@@Z
extern "C" BOOL MS_ABI impl__Create_CMFCDesktopAlertWnd__UEAAHPEAVCWnd__IPEAUHMENU____VCPoint__PEAUCRuntimeClass___Z(
    CMFCDesktopAlertWnd* self, CWnd* owner, UINT id, HMENU menu, CPoint point, CRuntimeClass* runtime) {
    return self->CMFCDesktopAlertWnd::Create(owner, id, menu, point, runtime);
}
// Symbol: ?Create@CMFCDesktopAlertWnd@@UEAAHPEAVCWnd@@AEAVCMFCDesktopAlertWndInfo@@PEAUHMENU__@@VCPoint@@@Z
extern "C" BOOL MS_ABI impl__Create_CMFCDesktopAlertWnd__UEAAHPEAVCWnd__AEAVCMFCDesktopAlertWndInfo__PEAUHMENU____VCPoint___Z(
    CMFCDesktopAlertWnd* self, CWnd* owner, CMFCDesktopAlertWndInfo& info, HMENU menu, CPoint point) {
    return self->CMFCDesktopAlertWnd::Create(owner, info, menu, point);
}
// Symbol: ?CommonCreate@CMFCDesktopAlertWnd@@IEAAHVCPoint@@PEAVCMFCDesktopAlertWndInfo@@@Z
extern "C" BOOL MS_ABI impl__CommonCreate_CMFCDesktopAlertWnd__IEAAHVCPoint__PEAVCMFCDesktopAlertWndInfo___Z(
    CMFCDesktopAlertWnd* self, CPoint point, CMFCDesktopAlertWndInfo* params) {
    return self->CMFCDesktopAlertWnd::CommonCreate(point, params);
}
// Symbol: ?GetDialogSize@CMFCDesktopAlertWnd@@UEAA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetDialogSize_CMFCDesktopAlertWnd__UEAA_AVCSize__XZ(
    CMFCDesktopAlertWnd* self, CSize* out) {
    *out = self->CMFCDesktopAlertWnd::GetDialogSize();
    return out;
}
// Symbol: ?GetCaptionRect@CMFCDesktopAlertWnd@@IEAA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetCaptionRect_CMFCDesktopAlertWnd__IEAA_AVCRect__XZ(
    CMFCDesktopAlertWnd* self, CRect* out) {
    *out = self->GetCaptionRect();
    return out;
}
// Symbol: ?GetCaptionHeight@CMFCDesktopAlertWnd@@UEAAHXZ
extern "C" int MS_ABI impl__GetCaptionHeight_CMFCDesktopAlertWnd__UEAAHXZ(CMFCDesktopAlertWnd* self) {
    return self->CMFCDesktopAlertWnd::GetCaptionHeight();
}
// Symbol: ?SetAnimationSpeed@CMFCDesktopAlertWnd@@QEAAXI@Z
extern "C" void MS_ABI impl__SetAnimationSpeed_CMFCDesktopAlertWnd__QEAAXI_Z(
    CMFCDesktopAlertWnd* self, UINT speed) {
    self->CMFCDesktopAlertWnd::SetAnimationSpeed(speed);
}
// Symbol: ?StartAnimation@CMFCDesktopAlertWnd@@IEAAXH@Z
extern "C" void MS_ABI impl__StartAnimation_CMFCDesktopAlertWnd__IEAAXH_Z(
    CMFCDesktopAlertWnd* self, BOOL show) {
    self->CMFCDesktopAlertWnd::StartAnimation(show);
}
// Symbol: ?DrawAnimation@CMFCDesktopAlertWnd@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DrawAnimation_CMFCDesktopAlertWnd__IEAAXPEAVCDC___Z(
    CMFCDesktopAlertWnd* self, CDC* dc) {
    self->CMFCDesktopAlertWnd::DrawAnimation(dc);
}
// Symbol: ?OnCommand@CMFCDesktopAlertWnd@@UEAAH_K_J@Z
extern "C" BOOL MS_ABI impl__OnCommand_CMFCDesktopAlertWnd__UEAAH_K_J_Z(
    CMFCDesktopAlertWnd* self, WPARAM wp, LPARAM lp) {
    return self->CMFCDesktopAlertWnd::OnCommand(wp, lp);
}
// Symbol: ?ProcessCommand@CMFCDesktopAlertWnd@@QEAAHPEAUHWND__@@@Z
extern "C" BOOL MS_ABI impl__ProcessCommand_CMFCDesktopAlertWnd__QEAAHPEAUHWND_____Z(
    CMFCDesktopAlertWnd* self, HWND control) {
    return self->CMFCDesktopAlertWnd::ProcessCommand(control);
}
// Symbol: ?OnDraw@CMFCDesktopAlertWnd@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCDesktopAlertWnd__UEAAXPEAVCDC___Z(
    CMFCDesktopAlertWnd* self, CDC* dc) {
    self->CMFCDesktopAlertWnd::OnDraw(dc);
}
// Symbol: ?OnEraseBkgnd@CMFCDesktopAlertWnd@@IEAAHPEAVCDC@@@Z
extern "C" BOOL MS_ABI impl__OnEraseBkgnd_CMFCDesktopAlertWnd__IEAAHPEAVCDC___Z(
    CMFCDesktopAlertWnd* self, CDC* dc) {
    return self->CMFCDesktopAlertWnd::OnEraseBkgnd(dc);
}
// Symbol: ?OnMouseMove@CMFCDesktopAlertWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCDesktopAlertWnd__IEAAXIVCPoint___Z(
    CMFCDesktopAlertWnd* self, UINT flags, CPoint point) {
    self->CMFCDesktopAlertWnd::OnMouseMove(flags, point);
}
// Symbol: ?OnLButtonUp@CMFCDesktopAlertWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCDesktopAlertWnd__IEAAXIVCPoint___Z(
    CMFCDesktopAlertWnd* self, UINT flags, CPoint point) {
    self->CMFCDesktopAlertWnd::OnLButtonUp(flags, point);
}
// Symbol: ?OnLButtonDown@CMFCDesktopAlertWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCDesktopAlertWnd__IEAAXIVCPoint___Z(
    CMFCDesktopAlertWnd* self, UINT flags, CPoint point) {
    self->CMFCDesktopAlertWnd::OnLButtonDown(flags, point);
}
// Symbol: ?OnPaint@CMFCDesktopAlertWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCDesktopAlertWnd__IEAAXXZ(CMFCDesktopAlertWnd* self) {
    self->CMFCDesktopAlertWnd::OnPaint();
}
// Symbol: ?OnClose@CMFCDesktopAlertWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CMFCDesktopAlertWnd__IEAAXXZ(CMFCDesktopAlertWnd* self) {
    self->CMFCDesktopAlertWnd::OnClose();
}
// Symbol: ?OnDestroy@CMFCDesktopAlertWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCDesktopAlertWnd__IEAAXXZ(CMFCDesktopAlertWnd* self) {
    self->CMFCDesktopAlertWnd::OnDestroy();
}
// Symbol: ?OnNcDestroy@CMFCDesktopAlertWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CMFCDesktopAlertWnd__IEAAXXZ(CMFCDesktopAlertWnd* self) {
    self->CMFCDesktopAlertWnd::OnNcDestroy();
}
// Symbol: ?OnCancelMode@CMFCDesktopAlertWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCDesktopAlertWnd__IEAAXXZ(CMFCDesktopAlertWnd* self) {
    self->CMFCDesktopAlertWnd::OnCancelMode();
}
// Symbol: ?StartWindowMove@CMFCDesktopAlertWnd@@IEAAXXZ
extern "C" void MS_ABI impl__StartWindowMove_CMFCDesktopAlertWnd__IEAAXXZ(CMFCDesktopAlertWnd* self) {
    self->CMFCDesktopAlertWnd::StartWindowMove();
}
// Symbol: ?OnWindowPosChanged@CMFCDesktopAlertWnd@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCDesktopAlertWnd__IEAAXPEAUtagWINDOWPOS___Z(
    CMFCDesktopAlertWnd* self, WINDOWPOS* pos) {
    self->CMFCDesktopAlertWnd::OnWindowPosChanged(pos);
}
// Symbol: ?OnPrintClient@CMFCDesktopAlertWnd@@IEAA_JPEAVCDC@@I@Z
extern "C" LRESULT MS_ABI impl__OnPrintClient_CMFCDesktopAlertWnd__IEAA_JPEAVCDC__I_Z(
    CMFCDesktopAlertWnd* self, CDC* dc, UINT flags) {
    return self->CMFCDesktopAlertWnd::OnPrintClient(dc, flags);
}
// Symbol: ?OnTimer@CMFCDesktopAlertWnd@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCDesktopAlertWnd__IEAAX_K_Z(CMFCDesktopAlertWnd* self, UINT_PTR id) {
    self->CMFCDesktopAlertWnd::OnTimer(id);
}
