// CMFCToolBarDateTimeCtrl: a date and time control in a toolbar.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "ToolBarControlSupport.h"
#include "ToolBarDateTimeWindow.h"

#include <algorithm>
#include <climits>
#include <ctime>
#include <new>
#include <utility>

// The inherited functions.
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(void* button, const CMFCToolBarButton* source);
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(CMFCToolBarButton* button, CWnd* parent);
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarButton* button, CDC* dc, const RECT* bounds, CMFCToolBarImages* images,
    int horizontal, int customizing, int hot, int drawBorder, int grayDisabled);

extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC* dc, int image, const CRect& bounds, int state, const CSize& size);

extern "C" void MS_ABI impl__Initialize_CMFCToolBarDateTimeCtrl__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__AdjustRect_CMFCToolBarDateTimeCtrl__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnMove_CMFCToolBarDateTimeCtrl__UEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnSize_CMFCToolBarDateTimeCtrl__UEAAXH_Z(void* pThis, int iSize);

namespace {

namespace tabs = openmfc::detail::tabs;
using namespace openmfc::detail::toolbar;

static_assert(sizeof(CMFCToolBarDateTimeCtrl) == 168);

constexpr DWORD windowStyle = WS_CHILD | WS_VISIBLE;
constexpr int defaultWidth = 100;
// Free space between the button and the control.
constexpr int margin = 3;
constexpr int createMargin = 2;

CMFCToolBarDateTimeCtrl& Own(void* button) { return *static_cast<CMFCToolBarDateTimeCtrl*>(button); }
const CMFCToolBarDateTimeCtrl& Own(const void* button) { return *static_cast<const CMFCToolBarDateTimeCtrl*>(button); }

int ControlHeight() { return TextHeight() + 6; }

HWND WindowOf(const CMFCToolBarDateTimeCtrl& button) { return HandleOf(button.m_pWndDateTime); }

void MoveControl(const CMFCToolBarDateTimeCtrl& button, int top) {
    const CRect& bounds = button.m_rect;
    ::SetWindowPos(WindowOf(button), nullptr, bounds.left + margin, top, bounds.Width() - 2 * margin, ControlHeight(),
                   SWP_NOZORDER | SWP_NOACTIVATE);
}

void DestroyControl(CMFCToolBarDateTimeCtrl& button) {
    CWnd* control = std::exchange(button.m_pWndDateTime, nullptr);
    if (!control) return;
    if (control->m_hWnd) control->DestroyWindow();
    delete control;
}

// Conversions of ATL's CTime, which counts seconds and shows local time.
bool FieldsOf(__time64_t time, SYSTEMTIME& fields) {
    tm local{};
    if (_localtime64_s(&local, &time) != 0) return false;
    fields = {static_cast<WORD>(local.tm_year + 1900), static_cast<WORD>(local.tm_mon + 1), static_cast<WORD>(local.tm_wday),
              static_cast<WORD>(local.tm_mday), static_cast<WORD>(local.tm_hour), static_cast<WORD>(local.tm_min),
              static_cast<WORD>(local.tm_sec), 0};
    return true;
}

__time64_t TimeOf(const SYSTEMTIME& fields) {
    if (fields.wYear < 1900) return 0;
    tm local{};
    local.tm_year = fields.wYear - 1900;
    local.tm_mon = fields.wMonth - 1;
    local.tm_mday = fields.wDay;
    local.tm_hour = fields.wHour;
    local.tm_min = fields.wMinute;
    local.tm_sec = fields.wSecond;
    local.tm_isdst = -1;
    const __time64_t time = _mktime64(&local);
    // Before 1970 or after 3000.
    if (time == -1) AfxThrowOleException(E_INVALIDARG);
    return time;
}

DWORD ReadControl(HWND control, SYSTEMTIME& fields) {
    return static_cast<DWORD>(::SendMessageW(control, DTM_GETSYSTEMTIME, 0, reinterpret_cast<LPARAM>(&fields)));
}

BOOL WriteControl(HWND control, const SYSTEMTIME* fields) {
    return ::SendMessageW(control, DTM_SETSYSTEMTIME, fields ? GDT_VALID : GDT_NONE, reinterpret_cast<LPARAM>(fields)) != 0;
}

// The control shows that it has no time, if its style permits it.
BOOL ClearControl(HWND control) {
    SYSTEMTIME fields{};
    return ::SendMessageW(control, DTM_SETSYSTEMTIME, GDT_NONE, reinterpret_cast<LPARAM>(&fields)) != 0;
}

BOOL WriteControl(HWND control, __time64_t time) {
    SYSTEMTIME fields;
    return FieldsOf(time, fields) && WriteControl(control, &fields);
}

// CArchive writes this before a CTime. Older versions wrote only 32 bits.
constexpr DWORD time64Marker = 0x8000000a;

__time64_t ReadArchivedTime(CArchive& archive) {
    DWORD first;
    archive >> first;
    if (first != time64Marker) return static_cast<LONG>(first);
    LONGLONG time;
    archive >> time;
    return time;
}

// Sets the control. The button takes over what the control shows then.
template<class Set> BOOL ChangeTime(CMFCToolBarDateTimeCtrl& button, Set set) {
    const HWND control = WindowOf(button);
    if (!control) return FALSE;
    const BOOL result = set(control);
    button.NotifyCommand(static_cast<int>(DTN_DATETIMECHANGE));
    return result;
}

CMFCToolBarDateTimeCtrl* FirstWithWindow(UINT command) {
    auto* button = FirstButtonOf<CMFCToolBarDateTimeCtrl>(command);
    return button && WindowOf(*button) ? button : nullptr;
}

}  // namespace

// ===========================================================================
// Construction / destruction
// ===========================================================================

IMPLEMENT_SERIAL(CMFCToolBarDateTimeCtrl, CMFCToolBarButton, 1)

CMFCToolBarDateTimeCtrl::CMFCToolBarDateTimeCtrl()
    : m_dwStyle(windowStyle), m_iWidth(defaultWidth) {
    impl__Initialize_CMFCToolBarDateTimeCtrl__IEAAXXZ(this);
}

CMFCToolBarDateTimeCtrl::CMFCToolBarDateTimeCtrl(UINT id, int image, DWORD style, int width)
    : CMFCToolBarButton(id, image, nullptr), m_dwStyle(style | windowStyle), m_iWidth(width ? width : defaultWidth) {
    impl__Initialize_CMFCToolBarDateTimeCtrl__IEAAXXZ(this);
}

// Symbol: ??0CMFCToolBarDateTimeCtrl@@QEAA@IHKH@Z
extern "C" void* MS_ABI impl___0CMFCToolBarDateTimeCtrl__QEAA_IHKH_Z(
    void* storage, unsigned int id, int image, unsigned long style, int width) {
    return storage ? new (storage) CMFCToolBarDateTimeCtrl(id, image, style, width) : nullptr;
}

// Symbol: ??0CMFCToolBarDateTimeCtrl@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCToolBarDateTimeCtrl__QEAA_XZ(void* storage) {
    return storage ? new (storage) CMFCToolBarDateTimeCtrl() : nullptr;
}

CMFCToolBarDateTimeCtrl::~CMFCToolBarDateTimeCtrl() { DestroyControl(*this); }

// Symbol: ??1CMFCToolBarDateTimeCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarDateTimeCtrl__UEAA_XZ(void* button) {
    if (button) Own(button).CMFCToolBarDateTimeCtrl::~CMFCToolBarDateTimeCtrl();
}

// Symbol: ?Initialize@CMFCToolBarDateTimeCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCToolBarDateTimeCtrl__IEAAXXZ(void* pThis) {
    auto& button = Own(pThis);
    button.m_pWndDateTime = nullptr;
    button.m_bHorz = TRUE;
    button.m_dwTimeStatus = GDT_VALID;
    button.m_time = _time64(nullptr);
}

// Symbol: ?CreateObject@CMFCToolBarDateTimeCtrl@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCToolBarDateTimeCtrl__SAPEAVCObject__XZ() { return new CMFCToolBarDateTimeCtrl; }

// Symbol: ?CopyFrom@CMFCToolBarDateTimeCtrl@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarDateTimeCtrl__UEAAXAEBVCMFCToolBarButton___Z(void* target, const CMFCToolBarButton* source) {
    impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(target, source);
    if (!source->IsKindOf(RUNTIME_CLASS(CMFCToolBarDateTimeCtrl))) return;
    // The copy keeps its time.
    Own(target).m_dwStyle = Own(source).m_dwStyle;
    Own(target).m_iWidth = Own(source).m_iWidth;
}

void CMFCToolBarDateTimeCtrl::Serialize(CArchive& archive) {
    CMFCToolBarButton::Serialize(archive);
    if (archive.IsLoading()) {
        archive >> m_iWidth;
        m_rect.right = m_rect.left + m_iWidth;
        archive >> m_dwStyle >> m_dwTimeStatus;
        m_time = ReadArchivedTime(archive);
        const HWND control = WindowOf(*this);
        if (control && m_dwTimeStatus == GDT_VALID) WriteControl(control, m_time);
    } else {
        archive << m_iWidth << m_dwStyle << m_dwTimeStatus << time64Marker << m_time;
    }
}

// Symbol: ?Serialize@CMFCToolBarDateTimeCtrl@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarDateTimeCtrl__UEAAXAEAVCArchive___Z(void* button, CArchive* archive) {
    if (button && archive) Own(button).CMFCToolBarDateTimeCtrl::Serialize(*archive);
}

// ===========================================================================
// Layout
// ===========================================================================

// Symbol: ?AdjustRect@CMFCToolBarDateTimeCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__AdjustRect_CMFCToolBarDateTimeCtrl__IEAAXXZ(void* pThis) {
    auto& button = Own(pThis);
    if (button.m_rect.IsRectEmpty() || !IsShown(button.m_pWndDateTime)) return;
    button.m_rect = BoundsInParent(WindowOf(button));
    button.m_rect.InflateRect(margin, margin);
}

// Symbol: ?OnMove@CMFCToolBarDateTimeCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnMove_CMFCToolBarDateTimeCtrl__UEAAXXZ(void* pThis) {
    auto& button = Own(pThis);
    if (!IsShown(button.m_pWndDateTime)) return;
    // The control goes over the edges of a button that is not high enough.
    const int free = button.m_rect.Height() - static_cast<int>(button.m_sizeText.cy) - ControlHeight();
    MoveControl(button, button.m_rect.top + free / 2);
    impl__AdjustRect_CMFCToolBarDateTimeCtrl__IEAAXXZ(pThis);
}

// Symbol: ?OnSize@CMFCToolBarDateTimeCtrl@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSize_CMFCToolBarDateTimeCtrl__UEAAXH_Z(void* pThis, int iSize) {
    auto& button = Own(pThis);
    button.m_iWidth = iSize;
    button.m_rect.right = button.m_rect.left + iSize;
    if (!IsShown(button.m_pWndDateTime)) return;
    MoveControl(button, button.m_rect.top);
    impl__AdjustRect_CMFCToolBarDateTimeCtrl__IEAAXXZ(pThis);
}

void CMFCToolBarDateTimeCtrl::OnMove() {
    impl__OnMove_CMFCToolBarDateTimeCtrl__UEAAXXZ(this);
}

void CMFCToolBarDateTimeCtrl::OnSize(int width) {
    impl__OnSize_CMFCToolBarDateTimeCtrl__UEAAXH_Z(this, width);
}

HWND CMFCToolBarDateTimeCtrl::GetHwnd() {
    return WindowOf(*this);
}

// Symbol: ?OnCalculateSize@CMFCToolBarDateTimeCtrl@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarDateTimeCtrl__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    void* pThis, SIZE* pRet, CDC* pDC, const SIZE* pSizeDefault, int bHorz)
{
    auto& button = Own(pThis);
    if (!button.IsVisible()) {
        *pRet = CSize(0, 0);
        return pRet;
    }
    const HWND control = WindowOf(button);
    button.m_bHorz = bHorz;
    button.m_sizeText = CSize(0, 0);
    if (bHorz) {
        if (control && !button.IsHidden()) ::ShowWindow(control, SW_SHOWNOACTIVATE);
        if (HasLabelBelow(button, bHorz)) button.m_sizeText = MeasureLabel(*pDC, button.m_strText, button.m_iWidth);
        *pRet = CSize(button.m_iWidth, pSizeDefault->cy + button.m_sizeText.cy);
    } else {
        if (control) ::ShowWindow(control, SW_HIDE);
        impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(&button, pRet, pDC, pSizeDefault, bHorz);
    }
    return pRet;
}

// ===========================================================================
// Window creation / parent changes
// ===========================================================================

// Symbol: ?CreateDateTimeCtrl@CMFCToolBarDateTimeCtrl@@MEAAPEAVCMFCToolBarDateTimeCtrlImpl@@PEAVCWnd@@AEBVCRect@@@Z
extern "C" void* MS_ABI impl__CreateDateTimeCtrl_CMFCToolBarDateTimeCtrl__MEAAPEAVCMFCToolBarDateTimeCtrlImpl__PEAVCWnd__AEBVCRect___Z(
    void* pThis, CWnd* pWndParent, const RECT* pRect)
{
    auto* control = new CMFCToolBarDateTimeCtrlImpl;
    if (!control->Create(Own(pThis).m_dwStyle, *pRect, pWndParent, Own(pThis).m_nID)) {
        delete control;
        return nullptr;
    }
    return control;
}

// Symbol: ?OnChangeParentWnd@CMFCToolBarDateTimeCtrl@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarDateTimeCtrl__UEAAXPEAVCWnd___Z(void* pThis, CWnd* pWndParent) {
    auto& button = Own(pThis);
    impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(&button, pWndParent);
    const HWND parent = HandleOf(pWndParent);
    const HWND previous = WindowOf(button);
    if (previous && parent && ::GetParent(previous) == parent) return;
    DestroyControl(button);
    if (!parent) return;

    CRect bounds = button.m_rect;
    bounds.left += createMargin;
    bounds.right -= createMargin;
    bounds.bottom = bounds.top + ControlHeight();
    button.m_pWndDateTime = button.CreateDateTimeCtrl(pWndParent, bounds);
    const HWND control = WindowOf(button);
    if (!control) return;
    impl__AdjustRect_CMFCToolBarDateTimeCtrl__IEAAXXZ(pThis);
    UseRegularFont(control);
    if (button.m_dwTimeStatus == GDT_VALID) WriteControl(control, button.m_time);
    else ClearControl(control);
}

// ===========================================================================
// Painting
// ===========================================================================

// Symbol: ?OnDraw@CMFCToolBarDateTimeCtrl@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarDateTimeCtrl__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, CDC* pDC, const RECT* pRect, CMFCToolBarImages* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons)
{
    auto& button = Own(pThis);
    if (!IsShown(button.m_pWndDateTime)) {
        impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
            &button, pDC, pRect, pImages, bHorz, bCustomizeMode, bHighlight, bDrawBorder, bGrayDisabledButtons);
        return;
    }
    // The control draws itself.
    if (!HasLabelBelow(button, bHorz)) return;
    const CSize size = button.m_sizeText;
    const CPoint corner((pRect->left + pRect->right - size.cx) / 2, pRect->top + pRect->bottom);
    DrawLabel(button, *pDC, CRect(corner, size), LooksDisabled(button, bCustomizeMode != FALSE), bHighlight != FALSE);
}

// Symbol: ?OnDrawOnCustomizeList@CMFCToolBarDateTimeCtrl@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarDateTimeCtrl__UEAAHPEAVCDC__AEBVCRect__H_Z(
    void* pThis, CDC* pDC, const RECT* pRect, int bSelected)
{
    const auto& global = tabs::Global();
    const auto frame = [&](const CRect& bounds, COLORREF topLeft, COLORREF bottomRight) {
        impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, bounds, topLeft, bottomRight);
    };
    const auto fill = [&](const CRect& bounds, COLORREF color) {
        impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(pDC, bounds, color);
    };
    const int labelWidth = impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(&Own(pThis), pDC, pRect, bSelected);

    // A picture of the control behind the label.
    CRect box = *pRect;
    box.left = std::min(box.left + labelWidth + 10, box.right - 20);
    box.InflateRect(-2, -3);
    fill(box, global.clrWindow);
    frame(box, global.clrBarDkShadow, global.clrBarHilite);
    box.InflateRect(-1, -1);
    frame(box, global.clrBarShadow, global.clrBarLight);
    box.InflateRect(-1, -1);
    box.left = box.right - box.Height();
    fill(box, global.clrBarFace);
    frame(box, global.clrBarHilite, global.clrBarDkShadow);
    constexpr int arrowDown = 0, black = 0;
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(pDC, arrowDown, box, black, CSize(0, 0));
    return pRect->right - pRect->left;
}

// Symbol: ?OnCtlColor@CMFCToolBarDateTimeCtrl@@UEAAPEAUHBRUSH__@@PEAVCDC@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCToolBarDateTimeCtrl__UEAAPEAUHBRUSH____PEAVCDC__I_Z(void* pThis, CDC* pDC, unsigned int nCtlColor) {
    const auto& global = tabs::Global();
    pDC->SetTextColor(global.clrWindowText);
    pDC->SetBkColor(global.clrWindow);
    return static_cast<HBRUSH>(global.brWindow.m_hObject);
}

// ===========================================================================
// Input / notifications / state
// ===========================================================================

// Symbol: ?OnClick@CMFCToolBarDateTimeCtrl@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__OnClick_CMFCToolBarDateTimeCtrl__UEAAHPEAVCWnd__H_Z(void* pThis, CWnd* pWnd, int bDelay) { return IsShown(Own(pThis).m_pWndDateTime); }

// Symbol: ?NotifyCommand@CMFCToolBarDateTimeCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__NotifyCommand_CMFCToolBarDateTimeCtrl__UEAAHH_Z(void* pThis, int code) {
    auto& button = Own(pThis);
    const HWND control = WindowOf(button);
    if (!control) return FALSE;
    if (code != static_cast<int>(DTN_DATETIMECHANGE)) return TRUE;
    SYSTEMTIME fields{};
    const DWORD status = ReadControl(control, fields);
    if (status == GDT_VALID) button.m_time = TimeOf(fields);
    button.m_dwTimeStatus = status;

    CObList others;
    impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(button.m_nID, &others);
    const __time64_t time = button.m_time;
    for (auto position = others.GetHeadPosition(); position != nullptr;) {
        CObject* other = others.GetNext(position);
        if (!other || !other->IsKindOf(RUNTIME_CLASS(CMFCToolBarDateTimeCtrl))) AfxThrowInvalidArgException();
        const HWND window = WindowOf(*static_cast<CMFCToolBarDateTimeCtrl*>(other));
        if (window && window != control && status == GDT_VALID) WriteControl(window, time);
    }
    return TRUE;
}

// Symbol: ?OnAddToCustomizePage@CMFCToolBarDateTimeCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnAddToCustomizePage_CMFCToolBarDateTimeCtrl__UEAAXXZ(void* pThis) {
    CMFCToolBarDateTimeCtrl* first = nullptr;
    ForButtonsOf<CMFCToolBarDateTimeCtrl>(Own(pThis).m_nID, [&](CMFCToolBarDateTimeCtrl& button) {
        if (!first) first = &button;
    });
    if (first) Own(pThis).CopyFrom(*first);
}

// Symbol: ?OnShow@CMFCToolBarDateTimeCtrl@@UEAAXH@Z
extern "C" void MS_ABI impl__OnShow_CMFCToolBarDateTimeCtrl__UEAAXH_Z(void* pThis, int bShow) {
    auto& button = Own(pThis);
    const HWND control = WindowOf(button);
    if (!control) return;
    // A vertical toolbar shows only an image.
    const bool show = bShow && button.m_bHorz;
    ::ShowWindow(control, show ? SW_SHOWNOACTIVATE : SW_HIDE);
    if (show) button.OnMove();
}

// Symbol: ?SetStyle@CMFCToolBarDateTimeCtrl@@UEAAXI@Z
extern "C" void MS_ABI impl__SetStyle_CMFCToolBarDateTimeCtrl__UEAAXI_Z(void* pThis, unsigned int nStyle) {
    auto& button = Own(pThis);
    button.m_nStyle = nStyle;
    if (const HWND control = WindowOf(button)) ::EnableWindow(control, !LooksDisabled(button, IsCustomizing()));
}

// Symbol: ?OnUpdateToolTip@CMFCToolBarDateTimeCtrl@@UEAAHPEAVCWnd@@HAEAVCToolTipCtrl@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__OnUpdateToolTip_CMFCToolBarDateTimeCtrl__UEAAHPEAVCWnd__HAEAVCToolTipCtrl__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, CWnd* pWndParent, int iButtonIndex, CToolTipCtrl* pWndToolTip, CString* pStr)
{
    CWnd* control = Own(pThis).m_pWndDateTime;
    if (!HandleOf(control)) return FALSE;
    impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(pWndToolTip, control, *pStr, nullptr, 0);
    return TRUE;
}

// Symbol: ?OnGlobalFontsChanged@CMFCToolBarDateTimeCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnGlobalFontsChanged_CMFCToolBarDateTimeCtrl__UEAAXXZ(void* pThis) {
    if (const HWND control = WindowOf(Own(pThis))) UseRegularFont(control);
}

// Symbol: ?ExportToMenuButton@CMFCToolBarDateTimeCtrl@@UEBAHAEAVCMFCToolBarMenuButton@@@Z
extern "C" int MS_ABI impl__ExportToMenuButton_CMFCToolBarDateTimeCtrl__UEBAHAEAVCMFCToolBarMenuButton___Z(
    const void* pThis, CMFCToolBarMenuButton* pMenuButton)
{
    // The text of the menu item is the tooltip of the command, after the
    // prompt for the status bar.
    CString text;
    if (Own(pThis).m_nID && text.LoadStringW(Own(pThis).m_nID)) {
        const int separator = text.Find(L'\n');
        if (separator >= 0) {
            text = text.Mid(separator + 1);
            const int next = text.Find(L'\n');
            pMenuButton->m_strText = next < 0 ? text : text.Left(next);
        }
    }
    return TRUE;
}

// ===========================================================================
// Time access
// ===========================================================================

BOOL CMFCToolBarDateTimeCtrl::SetTime(SYSTEMTIME* system) {
    return ChangeTime(*this, [&](HWND control) { return WriteControl(control, system); });
}

DWORD CMFCToolBarDateTimeCtrl::GetTime(SYSTEMTIME* system) const {
    const HWND control = WindowOf(*this);
    return control ? ReadControl(control, *system) : GDT_NONE;
}

// Symbol: ?SetTime@CMFCToolBarDateTimeCtrl@@QEAAHPEAU_SYSTEMTIME@@@Z
extern "C" int MS_ABI impl__SetTime_CMFCToolBarDateTimeCtrl__QEAAHPEAU_SYSTEMTIME___Z(void* button, SYSTEMTIME* system) {
    return button && Own(button).SetTime(system);
}

// Symbol: ?SetTime@CMFCToolBarDateTimeCtrl@@QEAAHAEBVCOleDateTime@ATL@@@Z
extern "C" int MS_ABI impl__SetTime_CMFCToolBarDateTimeCtrl__QEAAHAEBVCOleDateTime_ATL___Z(void* button, const COleDateTime* time) {
    return ChangeTime(Own(button), [&](HWND control) {
        SYSTEMTIME fields;
        const bool valid = time->m_status == COleDateTime::DT_VALID && ::VariantTimeToSystemTime(time->m_dt, &fields);
        return valid ? WriteControl(control, &fields) : ClearControl(control);
    });
}

// Symbol: ?SetTime@CMFCToolBarDateTimeCtrl@@QEAAHPEBVCTime@ATL@@@Z
extern "C" int MS_ABI impl__SetTime_CMFCToolBarDateTimeCtrl__QEAAHPEBVCTime_ATL___Z(void* button, const void* time) {
    return ChangeTime(Own(button), [&](HWND control) {
        return time ? WriteControl(control, *static_cast<const __time64_t*>(time)) : ClearControl(control);
    });
}

// ===========================================================================
// Statics
// ===========================================================================

// Symbol: ?GetByCmd@CMFCToolBarDateTimeCtrl@@SAPEAV1@I@Z
extern "C" void* MS_ABI impl__GetByCmd_CMFCToolBarDateTimeCtrl__SAPEAV1_I_Z(unsigned int uiCmd) { return FirstButtonOf<CMFCToolBarDateTimeCtrl>(uiCmd); }

// Symbol: ?GetTimeAll@CMFCToolBarDateTimeCtrl@@SAKIPEAU_SYSTEMTIME@@@Z
extern "C" unsigned long MS_ABI impl__GetTimeAll_CMFCToolBarDateTimeCtrl__SAKIPEAU_SYSTEMTIME___Z(unsigned int uiCmd, SYSTEMTIME* pTimeDest) {
    const auto* button = FirstWithWindow(uiCmd);
    return button ? button->GetTime(pTimeDest) : GDT_NONE;
}

// Symbol: ?GetTimeAll@CMFCToolBarDateTimeCtrl@@SAHIAEAVCOleDateTime@ATL@@@Z
extern "C" int MS_ABI impl__GetTimeAll_CMFCToolBarDateTimeCtrl__SAHIAEAVCOleDateTime_ATL___Z(unsigned int uiCmd, COleDateTime* pTimeDest) {
    const auto* button = FirstWithWindow(uiCmd);
    if (!button) return FALSE;
    SYSTEMTIME fields{};
    if (button->GetTime(&fields) != GDT_VALID) {
        pTimeDest->m_status = COleDateTime::DT_NULL;
        return TRUE;
    }
    const bool valid = ::SystemTimeToVariantTime(&fields, &pTimeDest->m_dt) != 0;
    pTimeDest->m_status = valid ? COleDateTime::DT_VALID : COleDateTime::DT_INVALID;
    return valid;
}

// Symbol: ?GetTimeAll@CMFCToolBarDateTimeCtrl@@SAKIAEAVCTime@ATL@@@Z
extern "C" unsigned long MS_ABI impl__GetTimeAll_CMFCToolBarDateTimeCtrl__SAKIAEAVCTime_ATL___Z(unsigned int uiCmd, void* pTimeDest) {
    const auto* button = FirstWithWindow(uiCmd);
    if (!button) return GDT_NONE;
    SYSTEMTIME fields{};
    const DWORD status = button->GetTime(&fields);
    if (status == GDT_VALID) *static_cast<__time64_t*>(pTimeDest) = TimeOf(fields);
    return status;
}

// Symbol: ?SetTimeAll@CMFCToolBarDateTimeCtrl@@SAHIPEAU_SYSTEMTIME@@@Z
extern "C" int MS_ABI impl__SetTimeAll_CMFCToolBarDateTimeCtrl__SAHIPEAU_SYSTEMTIME___Z(unsigned int uiCmd, SYSTEMTIME* pTimeNew) {
    auto* button = FirstButtonOf<CMFCToolBarDateTimeCtrl>(uiCmd);
    if (button) button->SetTime(pTimeNew);
    return button != nullptr;
}

// Symbol: ?SetTimeAll@CMFCToolBarDateTimeCtrl@@SAHIAEBVCOleDateTime@ATL@@@Z
extern "C" int MS_ABI impl__SetTimeAll_CMFCToolBarDateTimeCtrl__SAHIAEBVCOleDateTime_ATL___Z(unsigned int uiCmd, const COleDateTime* pTimeNew) {
    auto* button = FirstButtonOf<CMFCToolBarDateTimeCtrl>(uiCmd);
    if (button) impl__SetTime_CMFCToolBarDateTimeCtrl__QEAAHAEBVCOleDateTime_ATL___Z(button, pTimeNew);
    return button != nullptr;
}

// Symbol: ?SetTimeAll@CMFCToolBarDateTimeCtrl@@SAHIPEBVCTime@ATL@@@Z
extern "C" int MS_ABI impl__SetTimeAll_CMFCToolBarDateTimeCtrl__SAHIPEBVCTime_ATL___Z(unsigned int uiCmd, const void* pTimeNew) {
    auto* button = FirstButtonOf<CMFCToolBarDateTimeCtrl>(uiCmd);
    if (button) impl__SetTime_CMFCToolBarDateTimeCtrl__QEAAHPEBVCTime_ATL___Z(button, pTimeNew);
    return button != nullptr;
}
