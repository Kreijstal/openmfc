#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCButtonSupport.h"
#include <memory>
#include "detail/MessageMapEntries.h"

extern CRuntimeClass classCMFCMenuButton;
extern "C" int impl__m_bWinXPTheme_CMFCButton__1HA;
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC*, int, const CRect*, int, const CSize*);
extern "C" int MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const char*, CString*, int);
extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void*);
extern "C" int MS_ABI impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(void*, const wchar_t*, int*);

OPENMFC_BEGIN_MESSAGE_MAP(CMFCMenuButton, CMFCButton)
    ON_MESSAGE(0x37c, &CMFCMenuButton::OnInitControl)
    ON_WM_GETDLGCODE()
    ON_WM_KEYDOWN()
    ON_WM_KILLFOCUS()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

// Symbol: ?GetMessageMap@CMFCMenuButton@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCMenuButton__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CMFCMenuButton::GetThisMessageMap();
}
// Symbol: ?GetThisMessageMap@CMFCMenuButton@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCMenuButton__KAPEBUAFX_MSGMAP__XZ() {
    return CMFCMenuButton::GetThisMessageMap();
}

CRuntimeClass* CMFCMenuButton::GetRuntimeClass() const { return &classCMFCMenuButton; }

namespace {
int ArrowWidth() {
    CSize size;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    return size.cx;
}
}

void CMFCMenuButton::OnDraw(CDC* dc, const CRect& rect, UINT state) {
    CRect body(rect);
    body.right -= 10 + ArrowWidth();
    CMFCButton::OnDraw(dc, body, state);
    CRect arrow(rect);
    arrow.left = body.right;
    const CSize size(0, 0);
    constexpr int down = 13, right = 14;
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
        dc, m_bRightArrow ? right : down, &arrow, (state & ODS_DISABLED) ? 1 : 0, &size);
    if (m_bDefaultClick) {
        arrow.right = arrow.left + 2;
        ::InflateRect(arrow, 0, -2);
        if (!impl__m_bWinXPTheme_CMFCButton__1HA || m_bDontUseWinXPTheme) {
            arrow.left += m_sizePushOffset.cx;
            arrow.top += m_sizePushOffset.cy;
        }
        ::DrawEdge(dc->GetSafeHdc(), arrow, EDGE_ETCHED, BF_LEFT);
    }
}

LRESULT CMFCMenuButton::OnInitControl(WPARAM size, LPARAM data) {
    if (!data || size > INT_MAX) return 0;
    CString xml;
    impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
        reinterpret_cast<const char*>(data), &xml, static_cast<int>(size));
    alignas(CTagManager) BYTE properties[sizeof(CTagManager)]{};
    impl___0CTagManager__QEAA_PEB_W_Z(properties, xml.GetString());
    const std::unique_ptr<void, decltype(&impl___1CTagManager__UEAA_XZ)> release(properties, impl___1CTagManager__UEAA_XZ);
    auto read = [&](const wchar_t* name, BOOL& flag) {
        BOOL value;
        if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(properties, name, &value)) flag = value;
    };
    read(L"MFCMenuButton_OSMenu", m_bOSMenu);
    read(L"MFCMenuButton_RightArrow", m_bRightArrow);
    read(L"MFCMenuButton_StayPressed", m_bStayPressed);
    read(L"MFCMenuButton_DefaultClick", m_bDefaultClick);
    BOOL autosize = FALSE;
    read(L"MFCMenuButton_Autosize", autosize);
    if (autosize) SizeToContent(FALSE);
    return 0;
}

void CMFCMenuButton::OnKeyDown(UINT key, UINT, UINT) {
    if (key == VK_SPACE || key == VK_DOWN) {
        m_bClickOnMenu = TRUE;
        OnShowMenu();
    } else Default();
}

void CMFCMenuButton::ReleaseButtonCapture() {
    if (m_bCaptured) {
        ::ReleaseCapture();
        m_bCaptured = FALSE;
    }
}

void CMFCMenuButton::OnKillFocus(CWnd* wnd) {
    if (m_bStayPressed && m_bMenuIsActive && m_bPushed) {
        Default();
        ReleaseButtonCapture();
        m_bClickedInside = m_bHover = FALSE;
    } else CMFCButton::OnKillFocus(wnd);
}

void CMFCMenuButton::OnLButtonDblClk(UINT flags, CPoint point) {
    if (!m_bMenuIsActive) {
        CMFCButton::OnLButtonDblClk(flags, point);
        m_bClickOnMenu = FALSE;
    }
    ReleaseButtonCapture();
}

void CMFCMenuButton::OnLButtonDown(UINT flags, CPoint point) {
    if (m_bMenuIsActive) {
        Default();
        return;
    }
    m_bClickOnMenu = TRUE;
    if (m_bDefaultClick) {
        CRect arrow{};
        ::GetClientRect(m_hWnd, arrow);
        arrow.left = arrow.right - ArrowWidth() - 10;
        if (!::PtInRect(arrow, POINT{point.x, point.y})) {
            m_bClickOnMenu = FALSE;
            m_nMenuResult = 0;
            CMFCButton::OnLButtonDown(flags, point);
            return;
        }
    }
    ::SetFocus(m_hWnd);
    OnShowMenu();
}

void CMFCMenuButton::OnLButtonUp(UINT flags, CPoint point) {
    if (m_bStayPressed && m_bMenuIsActive && m_bPushed) {
        m_bClickedInside = FALSE;
        Default();
        ReleaseButtonCapture();
    } else if (!m_bClickOnMenu) CMFCButton::OnLButtonUp(flags, point);
}

void CMFCMenuButton::OnShowMenu() {
    if (!m_hMenu || m_bMenuIsActive) return;
    HWND button = m_hWnd;
    CRect rect;
    if (!::GetWindowRect(button, rect)) return;
    const int x = m_bRightArrow ? rect.right : rect.left;
    const int y = m_bRightArrow ? rect.top : rect.bottom;
    if (m_bStayPressed) m_bPushed = m_bHighlighted = TRUE;
    m_bMenuIsActive = TRUE;
    ::InvalidateRect(button, nullptr, TRUE);
    auto* manager = CWinAppEx::m_pContextMenuManager;
    if (!m_bOSMenu && manager) {
        UINT result = manager->TrackPopupMenu(m_hMenu, x, y, this, FALSE);
        if (!::IsWindow(button)) return;
        m_nMenuResult = result;
        ::SetFocus(button);
    } else {
        int result = ::TrackPopupMenu(m_hMenu, TPM_RIGHTBUTTON | TPM_RETURNCMD, x, y, 0, button, nullptr);
        if (!::IsWindow(button)) return;
        m_nMenuResult = result;
    }
    if (m_nMenuResult) {
        ::SendMessageW(::GetParent(button), WM_COMMAND, MAKEWPARAM(::GetDlgCtrlID(button), BN_CLICKED),
                       reinterpret_cast<LPARAM>(button));
        if (!::IsWindow(button)) return;
    }
    m_bPushed = m_bHighlighted = m_bMenuIsActive = FALSE;
    ::InvalidateRect(button, nullptr, TRUE);
    ::UpdateWindow(button);
    ReleaseButtonCapture();
}

BOOL CMFCMenuButton::PreTranslateMessage(MSG* message) {
    if (message && message->message == WM_KEYDOWN && message->wParam == VK_RETURN &&
        !impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA) {
        m_bClickOnMenu = TRUE;
        OnShowMenu();
        return TRUE;
    }
    return CMFCButton::PreTranslateMessage(message);
}

CSize CMFCMenuButton::SizeToContent(BOOL calcOnly) {
    CSize size = CMFCButton::SizeToContent(FALSE);
    size.cx += ArrowWidth();
    if (!calcOnly) ::SetWindowPos(m_hWnd, nullptr, 0, 0, size.cx, size.cy,
                                  SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    return size;
}

// SDK export adapters
// Symbol: ??0CMFCMenuButton@@QEAA@XZ
extern "C" CMFCMenuButton* MS_ABI impl___0CMFCMenuButton__QEAA_XZ(CMFCMenuButton* self) {
    return new (self) CMFCMenuButton();
}
// Symbol: ??1CMFCMenuButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCMenuButton__UEAA_XZ(CMFCMenuButton* self) {
    self->CMFCMenuButton::~CMFCMenuButton();
}
// Symbol: ?OnDraw@CMFCMenuButton@@MEAAXPEAVCDC@@AEBVCRect@@I@Z
extern "C" void MS_ABI impl__OnDraw_CMFCMenuButton__MEAAXPEAVCDC__AEBVCRect__I_Z(
    CMFCMenuButton* self, CDC* dc, const CRect& rect, UINT state) {
    self->CMFCMenuButton::OnDraw(dc, rect, state);
}
// Symbol: ?OnGetDlgCode@CMFCMenuButton@@IEAAIXZ
extern "C" UINT MS_ABI impl__OnGetDlgCode_CMFCMenuButton__IEAAIXZ(CMFCMenuButton* self) {
    return self->CMFCMenuButton::OnGetDlgCode();
}
// Symbol: ?OnInitControl@CMFCMenuButton@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnInitControl_CMFCMenuButton__IEAA_J_K_J_Z(
    CMFCMenuButton* self, WPARAM size, LPARAM data) {
    return self->CMFCMenuButton::OnInitControl(size, data);
}
// Symbol: ?OnKeyDown@CMFCMenuButton@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCMenuButton__IEAAXIII_Z(
    CMFCMenuButton* self, UINT key, UINT repeat, UINT flags) {
    self->CMFCMenuButton::OnKeyDown(key, repeat, flags);
}
// Symbol: ?OnKillFocus@CMFCMenuButton@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCMenuButton__IEAAXPEAVCWnd___Z(CMFCMenuButton* self, CWnd* wnd) {
    self->CMFCMenuButton::OnKillFocus(wnd);
}
// Symbol: ?OnLButtonDblClk@CMFCMenuButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCMenuButton__IEAAXIVCPoint___Z(
    CMFCMenuButton* self, UINT flags, CPoint point) {
    self->CMFCMenuButton::OnLButtonDblClk(flags, point);
}
// Symbol: ?OnLButtonDown@CMFCMenuButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCMenuButton__IEAAXIVCPoint___Z(
    CMFCMenuButton* self, UINT flags, CPoint point) {
    self->CMFCMenuButton::OnLButtonDown(flags, point);
}
// Symbol: ?OnLButtonUp@CMFCMenuButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCMenuButton__IEAAXIVCPoint___Z(
    CMFCMenuButton* self, UINT flags, CPoint point) {
    self->CMFCMenuButton::OnLButtonUp(flags, point);
}
// Symbol: ?OnShowMenu@CMFCMenuButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowMenu_CMFCMenuButton__MEAAXXZ(CMFCMenuButton* self) {
    self->CMFCMenuButton::OnShowMenu();
}
// Symbol: ?PreTranslateMessage@CMFCMenuButton@@UEAAHPEAUtagMSG@@@Z
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CMFCMenuButton__UEAAHPEAUtagMSG___Z(
    CMFCMenuButton* self, MSG* message) {
    return self->CMFCMenuButton::PreTranslateMessage(message);
}
// Symbol: ?SizeToContent@CMFCMenuButton@@UEAA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__SizeToContent_CMFCMenuButton__UEAA_AVCSize__H_Z(
    CMFCMenuButton* self, CSize* out, BOOL calcOnly) {
    if (out) *out = self->CMFCMenuButton::SizeToContent(calcOnly);
    return out;
}
