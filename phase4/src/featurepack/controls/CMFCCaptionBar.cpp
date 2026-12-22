// CMFCCaptionBar — OpenMFC implementation.
//
// The class is declared natively in detail/CMFCCaptionBarSupport.h. Behaviour
// follows the public documentation and measurements of the shipping control:
// tests/test_caption_bar.cpp runs the same checks against both libraries.

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCCaptionBarSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/SdkVirtual.h"

#include <commctrl.h>

#include <algorithm>
#include <cstdlib>
#include <new>
#include <type_traits>
#include <utility>

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOfficeXP__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(CFrameWndEx*, CBasePane*, int);
extern "C" int MS_ABI impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(CMDIFrameWndEx*, CBasePane*, int);
extern "C" int MS_ABI impl__AddPane_CMDIChildWndEx__QEAAHPEAVCBasePane__H_Z(CMDIChildWndEx*, CBasePane*, int);
extern "C" int MS_ABI impl__AddPane_COleIPFrameWndEx__QEAAHPEAVCBasePane__H_Z(void*, CBasePane*, int);
extern "C" int MS_ABI impl__AddPane_COleDocIPFrameWndEx__QEAAHPEAVCBasePane__H_Z(void*, CBasePane*, int);
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ();
extern "C" void MS_ABI impl__OnDestroy_CPane__IEAAXXZ(CPane*);
extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane*, UINT, int, int);
extern "C" int MS_ABI impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(CBasePane*, MSG*);
extern "C" void MS_ABI impl__ShowPane_CBasePane__UEAAXHHH_Z(CBasePane*, int, int, int);
extern "C" void MS_ABI impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z(CBasePane*, CWnd*, long long);
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" UINT impl__AFX_WM_UPDATETOOLTIPS__3IA;
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);

extern "C" COLORREF MS_ABI impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z(
    CMFCVisualManager*, CMFCCaptionBar*);
extern "C" COLORREF MS_ABI impl__GetCaptionBarTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCCaptionBar___Z(
    CMFCVisualManager*, CMFCCaptionBar*);
extern "C" void MS_ABI impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect);
extern "C" void MS_ABI impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect);
extern "C" void MS_ABI impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect);
extern "C" void MS_ABI impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect, COLORREF, int);
extern "C" void MS_ABI impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect, COLORREF, int);
extern "C" COLORREF MS_ABI impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect, int, int, int, int, int);
extern "C" COLORREF MS_ABI impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect, int, int, int, int, int);
extern "C" COLORREF MS_ABI impl__OnFillCaptionBarButton_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect, int, int, int, int, int);
extern "C" void MS_ABI impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect, int, int, int, int, int);
extern "C" void MS_ABI impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z(
    CMFCVisualManager*, CDC*, CMFCCaptionBar*, CRect, int, int, int, int, int);

namespace {
using openmfc::detail::sdk::Callback;

constexpr COLORREF defaultColor = static_cast<COLORREF>(-1);
constexpr UINT captionBarTooltipType = 0x0400;   // AFX_TOOLTIP_TYPE_CAPTIONBAR
constexpr UINT closeStringId = 16105;            // IDS_AFXBARRES_CLOSE
constexpr int maxTipWidth = 640;
constexpr int messageBarInset = 4;
constexpr int buttonInset = 9;                   // message bar mode only
constexpr int arrowWidth = 10;
constexpr UINT_PTR closeTool = 1, textTool = 2, imageTool = 3, buttonTool = 4;

// Positions in the vtable of the public headers, in bytes.
namespace slot {
constexpr unsigned frameRecalcLayout = 0x300;
constexpr unsigned setPaneStyle = 0x3d8, adjustLayout = 0x428, recalcLayout = 0x430, showPane = 0x458,
    onPaneContextMenu = 0x4a0, calcFixedLayout = 0x4d0, onDrawBackground = 0x650, onDrawBorder = 0x658,
    onDrawText = 0x660, onDrawImage = 0x668, onDrawButton = 0x670, getTextSize = 0x678;
constexpr unsigned fillBackground = 0x78, textColor = 0x1a8, infoArea = 0x1b0, border = 0x1b8, fillButton = 0x1c0, buttonBorder = 0x1c8;
}

// An object of a class derived outside this DLL is called through its own
// vtable, which has more entries than the native one.
template<class Object, class Base, class Result, class... Parameters, class... Arguments>
Result Dispatch(Object* self, unsigned offset, Result (Base::*own)(Parameters...), Arguments&&... arguments) {
    if constexpr (std::is_class_v<Result>) {
        using Function = Result* (*)(Object*, Result*, Parameters...);
        if (Function function = Callback<Function>(self, offset, nullptr)) {
            Result result;
            function(self, &result, std::forward<Arguments>(arguments)...);
            return result;
        }
    } else {
        using Function = Result (*)(Object*, Parameters...);
        if (Function function = Callback<Function>(self, offset, nullptr))
            return function(self, std::forward<Arguments>(arguments)...);
    }
    return (self->*own)(std::forward<Arguments>(arguments)...);
}

int CloseButtonSize() {
    CSize image;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&image);
    return image.cx + 8;
}

HFONT GlobalFont(bool bold) {
    using namespace openmfc::detail::mfccore;
    auto* data = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    int ready;
    std::memcpy(&ready, data, sizeof ready);
    if (!ready) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
        ready = 1;
        std::memcpy(data, &ready, sizeof ready);
    }
    HFONT font;
    std::memcpy(&font, data + (bold ? 0x1d0 : 0x1b0), sizeof font);   // fontBold, fontRegular
    return font;
}

// A CDC over a handle that somebody else owns.
class BorrowedDC : public CDC {
public:
    explicit BorrowedDC(HDC handle) { Attach(handle); }
    ~BorrowedDC() override { Detach(); }
};

class SelectFont {
public:
    SelectFont(HDC dc, HFONT font) : m_dc(dc), m_old(font ? ::SelectObject(dc, font) : nullptr) {}
    ~SelectFont() { if (m_old) ::SelectObject(m_dc, m_old); }
private:
    HDC m_dc;
    HGDIOBJ m_old;
};

CSize TextExtent(HDC dc, const CString& text) {
    SIZE size{};
    ::GetTextExtentPoint32W(dc, text.GetString(), text.GetLength(), &size);
    return CSize(size.cx, size.cy);
}

HBITMAP CopyWithoutAlpha(HBITMAP source, const BITMAP& info) {
    BITMAPINFO format{};
    format.bmiHeader.biSize = sizeof format.bmiHeader;
    format.bmiHeader.biWidth = info.bmWidth;
    format.bmiHeader.biHeight = info.bmHeight;
    format.bmiHeader.biPlanes = 1;
    format.bmiHeader.biBitCount = 24;
    const HDC screen = ::GetDC(nullptr);
    void* bits = nullptr;
    HBITMAP copy = ::CreateDIBSection(screen, &format, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (copy && !::GetDIBits(screen, source, 0, info.bmHeight, bits, &format, DIB_RGB_COLORS)) {
        ::DeleteObject(copy);
        copy = nullptr;
    }
    ::ReleaseDC(nullptr, screen);
    return copy;
}

// A visual manager of this DLL has a shorter vtable, so its class selects the function.
template<class Function>
struct ManagerFunctions {
    Function base, xp, office2003, office2007;
};
template<class Function>
Function ManagerCall(CMFCVisualManager* manager, unsigned offset, const ManagerFunctions<Function>& functions) {
    Function own = functions.base;
    if (functions.xp && manager->IsKindOf(impl__GetThisClass_CMFCVisualManagerOfficeXP__SAPEAUCRuntimeClass__XZ()))
        own = functions.xp;
    if (functions.office2003 &&
        manager->IsKindOf(impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ()))
        own = functions.office2003;
    if (functions.office2007 &&
        manager->IsKindOf(impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ()))
        own = functions.office2007;
    return Callback(manager, offset, own);
}

struct ButtonState {
    BOOL pressed, highlighted, disabled, dropDownArrow, system;
};

COLORREF FillButton(CMFCVisualManager* manager, CDC* dc, CMFCCaptionBar* bar, const CRect& rect, const ButtonState& state) {
    const ManagerFunctions<decltype(&impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z)> functions{
        &impl__OnFillCaptionBarButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,
        &impl__OnFillCaptionBarButton_CMFCVisualManagerOfficeXP__MEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z, nullptr,
        &impl__OnFillCaptionBarButton_CMFCVisualManagerOffice2007__UEAAKPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z};
    return ManagerCall(manager, slot::fillButton, functions)(manager, dc, bar, rect, state.pressed,
        state.highlighted, state.disabled, state.dropDownArrow, state.system);
}

void DrawButtonBorder(CMFCVisualManager* manager, CDC* dc, CMFCCaptionBar* bar, const CRect& rect, const ButtonState& state) {
    const ManagerFunctions<decltype(&impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z)> functions{
        &impl__OnDrawCaptionBarButtonBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z,
        &impl__OnDrawCaptionBarButtonBorder_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__HHHHH_Z, nullptr, nullptr};
    ManagerCall(manager, slot::buttonBorder, functions)(manager, dc, bar, rect, state.pressed,
        state.highlighted, state.disabled, state.dropDownArrow, state.system);
}

// Whether an element with one alignment is laid out to the left of another.
bool IsLeftOf(CMFCCaptionBar::BarElementAlignment first, CMFCCaptionBar::BarElementAlignment second) {
    return second == CMFCCaptionBar::ALIGN_RIGHT ||
        (first == CMFCCaptionBar::ALIGN_LEFT && second != CMFCCaptionBar::ALIGN_LEFT);
}
} // namespace

CMFCCaptionBar::CMFCCaptionBar()
    : m_clrBarText(defaultColor), m_clrBarBackground(defaultColor), m_clrBarBorder(defaultColor),
      m_bIsMessageBarMode(FALSE), m_pToolTip(nullptr), m_hIcon(nullptr), m_bStretchImage(FALSE),
      m_iconAlignment(ALIGN_LEFT), m_rectImage(0, 0, 0, 0), m_hFont(nullptr), m_textAlignment(ALIGN_LEFT),
      m_rectText(0, 0, 0, 0), m_rectDrawText(0, 0, 0, 0), m_bTextIsTruncated(FALSE), m_uiBtnID(0),
      m_btnAlignnment(ALIGN_LEFT), m_rectButton(0, 0, 0, 0), m_bIsBtnPressed(FALSE), m_bIsBtnHighlighted(FALSE),
      m_bIsBtnForcePressed(FALSE), m_bTracked(FALSE), m_bBtnEnabled(TRUE), m_bBtnHasDropDownArrow(TRUE),
      m_bFlatBorder(FALSE), m_nBorderSize(4), m_nMargin(4), m_nHorzElementOffset(4), m_nDefaultHeight(-1),
      m_nCurrentHeight(0), m_bIsCloseBtnPressed(FALSE), m_bIsCloseBtnHighlighted(FALSE), m_bCloseTracked(FALSE),
      m_rectClose(0, 0, 0, 0) {}

CMFCCaptionBar::~CMFCCaptionBar() = default;

CRuntimeClass* CMFCCaptionBar::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ();
}

const AFX_MSGMAP* CMFCCaptionBar::GetMessageMap() const { return GetThisMessageMap(); }

const AFX_MSGMAP* AFXAPI CMFCCaptionBar::GetThisMessageMap() {
    using ThisClass = CMFCCaptionBar;
    static const AFX_MSGMAP_ENTRY entries[] = {
        ON_WM_CREATE()
        ON_WM_DESTROY()
        ON_WM_PAINT()
        ON_WM_ERASEBKGND()
        ON_WM_SIZE()
        OPENMFC_MAP_ENTRY(WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnSysColorChange)
        ON_WM_NCCALCSIZE()
        OPENMFC_MAP_ENTRY(WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnNcPaint)
        ON_WM_LBUTTONDOWN()
        ON_WM_LBUTTONUP()
        ON_WM_MOUSEMOVE()
        ON_WM_RBUTTONUP()
        OPENMFC_MAP_ENTRY(WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnMouseLeave)
        OPENMFC_MAP_ENTRY(WM_SETFONT, 0, 0, 0, AfxSig_v_F_b, &ThisClass::OnSetFont)
        OPENMFC_MAP_ENTRY(WM_GETFONT, 0, 0, 0, AfxSig_h_v_v, &ThisClass::OnGetFont)
        ON_REGISTERED_MESSAGE(impl__AFX_WM_UPDATETOOLTIPS__3IA, &ThisClass::OnUpdateToolTips)
        ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTW, 0, 0xffff, &ThisClass::OnNeedTipText)
        {0, 0, 0, 0, AfxSig_end, nullptr}
    };
    static const AFX_MSGMAP map = {
        [] () -> const AFX_MSGMAP* { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }, entries};
    return &map;
}

// ---------------------------------------------------------------------------
// Creation
// ---------------------------------------------------------------------------
BOOL CMFCCaptionBar::Create(DWORD style, CWnd* parent, UINT id, int height, BOOL messageBarMode) {
    using Add = BOOL (*)(CWnd*, CBasePane*);
    const std::pair<CRuntimeClass*, Add> hosts[] = {
        {impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ(), [](CWnd* host, CBasePane* pane) -> BOOL {
            return impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(reinterpret_cast<CFrameWndEx*>(host), pane, TRUE); }},
        {impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ(), [](CWnd* host, CBasePane* pane) -> BOOL {
            return impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(reinterpret_cast<CMDIFrameWndEx*>(host), pane, TRUE); }},
        {impl__GetThisClass_CMDIChildWndEx__SAPEAUCRuntimeClass__XZ(), [](CWnd* host, CBasePane* pane) -> BOOL {
            return impl__AddPane_CMDIChildWndEx__QEAAHPEAVCBasePane__H_Z(reinterpret_cast<CMDIChildWndEx*>(host), pane, TRUE); }},
        {impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ(), [](CWnd* host, CBasePane* pane) -> BOOL {
            return impl__AddPane_COleIPFrameWndEx__QEAAHPEAVCBasePane__H_Z(host, pane, TRUE); }},
        {impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ(), [](CWnd* host, CBasePane* pane) -> BOOL {
            return impl__AddPane_COleDocIPFrameWndEx__QEAAHPEAVCBasePane__H_Z(host, pane, TRUE); }},
    };
    const auto host = std::find_if(std::begin(hosts), std::end(hosts), [parent](const auto& entry) {
        return parent && parent->IsKindOf(entry.first);
    });
    if (host == std::end(hosts)) impl__AfxThrowInvalidArgException__YAXXZ();

    m_nDefaultHeight = height;
    const DWORD window = style | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    using SetStyle = void (*)(CBasePane*, DWORD);
    const auto setStyle = [this](DWORD value) {
        Callback<SetStyle>(this, slot::setPaneStyle, [](CBasePane* pane, DWORD bits) { pane->m_dwStyle = bits; })(this, value);
    };
    setStyle((CBasePane::m_dwStyle & ~static_cast<DWORD>(CBRS_ALIGN_ANY)) | CBRS_ALIGN_TOP);
    setStyle(CBasePane::m_dwStyle | window | (messageBarMode ? CBRS_HIDE_INPLACE : 0));

    const CString className = openmfc::detail::mfccore::RegisterWindowClass(L"Afx:ControlBar");
    if (!CWnd::Create(className.GetString(), nullptr, window, RECT{}, parent, id)) return FALSE;

    m_bIsMessageBarMode = messageBarMode;
    // The message bar draws its own frame inside the client area.
    if (messageBarMode) m_nBorderSize = 0;
    host->second(parent, this);
    Dispatch(this, slot::calcFixedLayout, &CMFCCaptionBar::CalcFixedLayout, FALSE, TRUE);
    return TRUE;
}

int CMFCCaptionBar::OnCreate(CREATESTRUCTW*) {
    if (Default() == -1) return -1;
    if (CTooltipManager::CreateToolTip(m_pToolTip, this, captionBarTooltipType)) AddTools();
    SetWindowTextW(L"Caption Bar");
    return 0;
}

void CMFCCaptionBar::OnDestroy() {
    CTooltipManager::DeleteToolTip(m_pToolTip);
    impl__OnDestroy_CPane__IEAAXXZ(this);
}

// ---------------------------------------------------------------------------
// Elements
// ---------------------------------------------------------------------------
void CMFCCaptionBar::SetText(const CString& text, BarElementAlignment alignment) {
    const bool wasEmpty = m_strText.IsEmpty();
    m_textAlignment = alignment;

    // A backspace character switches between the regular and the bold font.
    m_strText = text;
    const wchar_t* begin = m_strText.GetString();
    const wchar_t* const end = begin + m_strText.GetLength();
    m_arTextParts.array.RemoveAll();
    for (;;) {
        const wchar_t* stop = std::find(begin, end, L'\b');
        m_arTextParts.array.Add(CString(begin, static_cast<int>(stop - begin)));
        if (stop == end) break;
        begin = stop + 1;
    }
    m_arTextParts.size = m_arTextParts.capacity = m_arTextParts.array.GetSize();
    m_arTextParts.data = m_arTextParts.array.GetData();

    if (!m_hWnd || wasEmpty || m_strText.IsEmpty()) {
        NotifyLayoutChanged();
        return;
    }
    LayOut();
    CWnd::Invalidate();
    CWnd::UpdateWindow();
}

void CMFCCaptionBar::RemoveText() {
    m_strText.Empty();
    NotifyLayoutChanged();
}

void CMFCCaptionBar::SetButton(const wchar_t* label, UINT command, BarElementAlignment alignment, BOOL dropDownArrow) {
    if (!label) impl__AfxThrowInvalidArgException__YAXXZ();
    m_strBtnText = label;
    m_uiBtnID = command;
    m_btnAlignnment = alignment;
    m_bBtnHasDropDownArrow = dropDownArrow;
    NotifyLayoutChanged();
}

void CMFCCaptionBar::RemoveButton() {
    m_strBtnText.Empty();
    NotifyLayoutChanged();
}

void CMFCCaptionBar::EnableButton(BOOL enable) {
    m_bBtnEnabled = enable;
    if (!m_hWnd) return;
    LayOut();   // a disabled button has no arrow and is narrower
    CWnd::InvalidateRect(m_rectButton);
    CWnd::UpdateWindow();
}

void CMFCCaptionBar::SetButtonPressed(BOOL pressed) {
    m_bIsBtnForcePressed = pressed;
    RedrawPart(m_rectButton);
}

void CMFCCaptionBar::SetButtonToolTip(const wchar_t* tip, const wchar_t* description) {
    m_strButtonToolTip = tip ? tip : L"";
    m_strButtonDescription = description ? description : L"";
    UpdateTooltips();
}

void CMFCCaptionBar::SetIcon(HICON icon, BarElementAlignment alignment) {
    m_Bitmap.Clear();
    m_hIcon = icon;
    m_iconAlignment = alignment;
    NotifyLayoutChanged();
}

void CMFCCaptionBar::RemoveIcon() {
    m_hIcon = nullptr;
    NotifyLayoutChanged();
}

void CMFCCaptionBar::SetBitmap(HBITMAP bitmap, COLORREF transparent, BOOL stretch, BarElementAlignment alignment) {
    if (!bitmap) impl__AfxThrowInvalidArgException__YAXXZ();
    m_hIcon = nullptr;
    m_Bitmap.Clear();
    m_Bitmap.SetTransparentColor(transparent);
    BITMAP info{};
    ::GetObjectW(bitmap, sizeof info, &info);
    m_Bitmap.SetImageSize(CSize(info.bmWidth, info.bmHeight));
    if (transparent != defaultColor && info.bmBitsPixel == 32) {
        // Images with 32 bits are drawn with their alpha channel. A picture that
        // names a transparent color has none, so it is stored without the channel.
        const HBITMAP converted = CopyWithoutAlpha(bitmap, info);
        m_Bitmap.AddImage(converted ? converted : bitmap);
        if (converted) ::DeleteObject(converted);
    } else {
        m_Bitmap.AddImage(bitmap);
    }
    m_bStretchImage = stretch;
    m_iconAlignment = alignment;
    NotifyLayoutChanged();
}

void CMFCCaptionBar::SetBitmap(UINT resource, COLORREF transparent, BOOL stretch, BarElementAlignment alignment) {
    m_hIcon = nullptr;
    m_Bitmap.Clear();
    m_Bitmap.SetTransparentColor(transparent);
    if (m_Bitmap.Load(LOWORD(resource))) {
        // The resource is one picture, not a strip of toolbar images.
        BITMAP info{};
        if (::GetObjectW(m_Bitmap.GetImageWell(), sizeof info, &info))
            m_Bitmap.SetImageSize(CSize(info.bmWidth, info.bmHeight), TRUE);
    }
    m_bStretchImage = stretch;
    m_iconAlignment = alignment;
    NotifyLayoutChanged();
}

void CMFCCaptionBar::RemoveBitmap() {
    m_Bitmap.Clear();
    NotifyLayoutChanged();
}

void CMFCCaptionBar::SetImageToolTip(const wchar_t* tip, const wchar_t* description) {
    m_strImageToolTip = tip ? tip : L"";
    m_strImageDescription = description ? description : L"";
    UpdateTooltips();
}

CMFCCaptionBar::BarElementAlignment CMFCCaptionBar::GetAlignment(BarElement element) const {
    switch (element) {
    case ELEM_BUTTON: return m_btnAlignnment;
    case ELEM_TEXT: return m_textAlignment;
    case ELEM_ICON: return m_iconAlignment;
    }
    return ALIGN_INVALID;
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------
void CMFCCaptionBar::NotifyLayoutChanged() {
    Dispatch(this, slot::adjustLayout, &CMFCCaptionBar::AdjustLayout);
}

void CMFCCaptionBar::LayOut() {
    Dispatch(this, slot::recalcLayout, &CMFCCaptionBar::RecalcLayout);
}

// The bar can need another height, so its frame lays out all bars.
void CMFCCaptionBar::AdjustLayout() {
    if (!m_hWnd) return;
    if (CFrameWnd* frame = GetParentFrame())
        Dispatch(frame, slot::frameRecalcLayout, &CFrameWnd::RecalcLayout, TRUE);
    LayOut();
    CWnd::Invalidate();
}

CSize CMFCCaptionBar::CalcFixedLayout(BOOL, BOOL) {
    LayOut();
    return CSize(32767, m_nCurrentHeight);
}

CSize CMFCCaptionBar::GetImageSize() const {
    if (m_Bitmap.GetCount() > 0) return m_Bitmap.GetImageSize();
    ICONINFO icon{};
    if (!m_hIcon || !::GetIconInfo(m_hIcon, &icon)) return CSize(0, 0);
    BITMAP bitmap{};
    CSize size(0, 0);
    if (::GetObjectW(icon.hbmColor ? icon.hbmColor : icon.hbmMask, sizeof bitmap, &bitmap))
        size = CSize(bitmap.bmWidth, icon.hbmColor ? bitmap.bmHeight : bitmap.bmHeight / 2);
    if (icon.hbmColor) ::DeleteObject(icon.hbmColor);
    if (icon.hbmMask) ::DeleteObject(icon.hbmMask);
    return size;
}

CSize CMFCCaptionBar::GetTextSize(CDC* dc, const CString& text) {
    if (!dc) return CSize(0, 0);
    const INT_PTR count = m_arTextParts.array.GetSize();
    if (count <= 1) return TextExtent(dc->m_hDC, text);
    CSize total(0, 0);
    for (INT_PTR i = 0; i < count; ++i) {
        const SelectFont font(dc->m_hDC, i % 2 ? GlobalFont(true) : nullptr);
        const CSize part = TextExtent(dc->m_hDC, m_arTextParts.array.GetAt(i));
        total.cx += part.cx;
        total.cy = (std::max)(total.cy, part.cy);
    }
    return total;
}

CSize CMFCCaptionBar::MeasureText(CDC& dc) {
    return Dispatch(this, slot::getTextSize, &CMFCCaptionBar::GetTextSize, &dc, m_strText);
}

void CMFCCaptionBar::AdjustRectToMargin(CRect& source, const CRect& client, int margin, BOOL retainSize) {
    const int width = source.Width();
    const int left = client.left + margin, right = client.right - margin;
    const bool beyondLeft = source.left < left, beyondRight = source.right > right;
    if (beyondLeft) source.left = left;
    if (beyondRight) source.right = right;
    if (!retainSize) return;
    if (beyondLeft) source.right = source.left + width;
    else if (beyondRight) source.left = source.right - width;
}

// Cuts the part of source that comes within the element spacing of other.
// What cannot stay on the requested side becomes empty.
BOOL CMFCCaptionBar::CheckRectangle(CRect& source, const CRect& other, BOOL leftOf) {
    if (source.IsRectEmpty() || other.IsRectEmpty()) return FALSE;
    const int left = other.left - m_nHorzElementOffset, right = other.right + m_nHorzElementOffset;
    if (source.left >= left && source.left <= right) source.left = right;
    if (source.right >= left && source.right <= right) source.right = left;
    if (leftOf && source.right >= right) {
        if (source.left <= left) source.right = left;
        else source.left = source.right;
    } else if (!leftOf && source.left <= left) {
        source.left = source.right >= right ? right : source.right;
    }
    if (source.left > source.right) source.right = source.left;
    return FALSE;
}

void CMFCCaptionBar::RecalcLayout() {
    if (const HDC handle = ::GetDC(m_hWnd)) {
        {
            BorrowedDC dc(handle);
            const SelectFont font(handle, m_hFont ? m_hFont : GlobalFont(false));
            LayOutElements(dc);
        }
        ::ReleaseDC(m_hWnd, handle);
    }
    UpdateTooltips();
}

void CMFCCaptionBar::LayOutElements(CDC& dc) {
    const bool image = IsImageSet() != FALSE, text = !m_strText.IsEmpty(), button = !m_strBtnText.IsEmpty();
    const bool messageBar = m_bIsMessageBarMode != FALSE;
    const CSize imageSize = image ? GetImageSize() : CSize(0, 0);
    const int inset = messageBar ? messageBarInset : 0;

    if (m_nDefaultHeight == -1) {
        TEXTMETRICW metrics{};
        ::GetTextMetricsW(dc.m_hDC, &metrics);
        int content = (std::max)(static_cast<int>(metrics.tmHeight) + 2, static_cast<int>(imageSize.cy));
        if (messageBar && button) content = (std::max)(content, static_cast<int>(metrics.tmHeight) + 12);
        m_nCurrentHeight = content + m_nBorderSize + 2 * m_nMargin;
    } else {
        m_nCurrentHeight = m_nDefaultHeight;
    }
    m_nCurrentHeight += 2 * inset;
    if (!m_hWnd) return;

    CRect client;
    CWnd::GetClientRect(client);
    const int middle = client.Height() / 2;
    if (messageBar) {
        const int size = CloseButtonSize();
        m_rectClose = CRect(CPoint(client.right - imageSize.cx, messageBarInset), CSize(size, size));
        client.DeflateRect(inset, inset);
        client.right -= size;
    } else {
        m_rectClose.SetRectEmpty();
    }
    const CSize textSize = text ? MeasureText(dc) : CSize(0, 0);
    int buttonWidth = 0;
    if (button) {
        buttonWidth = TextExtent(dc.m_hDC, m_strBtnText).cx + 2 * m_nHorzElementOffset;
        if (m_bBtnHasDropDownArrow && m_bBtnEnabled) buttonWidth += arrowWidth;
        if (messageBar) buttonWidth += 20;
    }

    // Elements that share an alignment are placed one after another, from the
    // edge inwards or as one centered group.
    int fromLeft = client.left + m_nMargin, fromRight = client.right - m_nMargin;
    int fromCenter = (client.left + client.right) / 2;
    if (image && m_iconAlignment == ALIGN_CENTER) fromCenter -= imageSize.cx / 2;
    if (button && m_btnAlignnment == ALIGN_CENTER) fromCenter -= buttonWidth / 2;
    if (text && m_textAlignment == ALIGN_CENTER) fromCenter -= textSize.cx / 2;
    const auto place = [&](BarElementAlignment alignment, int width) {
        const int step = width + m_nHorzElementOffset;
        if (alignment == ALIGN_LEFT) return (fromLeft += step) - step;
        if (alignment == ALIGN_RIGHT) return (fromRight -= step) + m_nHorzElementOffset;
        return (fromCenter += step) - step;
    };

    m_rectImage.SetRectEmpty();
    if (image) {
        const int top = imageSize.cy >= client.Height() ? client.top + m_nMargin : middle - imageSize.cy / 2;
        m_rectImage = CRect(CPoint(place(m_iconAlignment, imageSize.cx), top), imageSize);
        if (m_bStretchImage) m_rectImage.bottom = client.bottom - m_nMargin;
        AdjustRectToMargin(m_rectImage, client, m_nMargin, !m_bStretchImage);
        if (!m_bStretchImage && (m_rectImage.left < client.left || m_rectImage.right > client.right))
            m_rectImage.SetRectEmpty();
    }

    const auto placeText = [&] {
        const int left = place(m_textAlignment, textSize.cx);
        m_rectText = CRect(CPoint(left, middle - textSize.cy / 2), textSize);
        AdjustRectToMargin(m_rectText, client, m_nMargin, FALSE);
    };
    const auto placeButton = [&] {
        const int border = messageBar ? buttonInset : 0;
        const int left = place(m_btnAlignnment, buttonWidth);
        CRect whole;
        CWnd::GetClientRect(whole);
        m_rectButton = CRect(left, border, left + buttonWidth, whole.bottom - border);
    };
    m_rectButton.SetRectEmpty();
    m_rectText.SetRectEmpty();
    // In a message bar the button follows the message it belongs to.
    const bool buttonFollowsText = messageBar && button && text &&
        m_btnAlignnment == ALIGN_LEFT && m_textAlignment == ALIGN_LEFT;
    if (buttonFollowsText) {
        placeText();
        fromLeft = m_rectText.right + 2 * m_nMargin;
        placeButton();
        AdjustRectToMargin(m_rectButton, client, m_nMargin, TRUE);
    } else {
        if (button) placeButton();
        if (text) placeText();
    }

    const bool buttonFits = m_rectImage.Width() + buttonWidth <= client.Width() - 2 * m_nMargin;
    m_rectDrawText = m_rectText;
    if (text) {
        if (image) CheckRectangle(m_rectDrawText, m_rectImage, IsLeftOf(m_textAlignment, m_iconAlignment));
        // A centered image between the text and the button already separates them.
        const bool separated = image && m_iconAlignment == ALIGN_CENTER &&
            ((m_btnAlignnment == ALIGN_LEFT && m_textAlignment != ALIGN_LEFT) ||
             (m_btnAlignnment == ALIGN_RIGHT && m_textAlignment == ALIGN_LEFT));
        if (button && !(buttonFits && separated)) {
            CRect occupied = m_rectButton;
            AdjustRectToMargin(occupied, client, m_nMargin, FALSE);
            if (!buttonFits && image) CheckRectangle(occupied, m_rectImage, IsLeftOf(m_btnAlignnment, m_iconAlignment));
            CheckRectangle(m_rectDrawText, occupied,
                           buttonFollowsText || IsLeftOf(m_textAlignment, m_btnAlignnment));
        }
    }
    if (!buttonFits) m_rectButton.SetRectEmpty();
    m_bTextIsTruncated = text && m_rectDrawText.Width() < textSize.cx;
}

void CMFCCaptionBar::OnSize(UINT type, int cx, int cy) {
    impl__OnSize_CBasePane__IEAAXIHH_Z(this, type, cx, cy);
    LayOut();
    CWnd::Invalidate();
}

void CMFCCaptionBar::OnNcCalcSize(BOOL, NCCALCSIZE_PARAMS* params) {
    if (!params) return;
    params->rgrc[0].top += m_nBorderSize;
    params->rgrc[0].bottom -= m_nBorderSize;
}

void CMFCCaptionBar::OnSetFont(CFont* font, BOOL) {
    m_hFont = font ? static_cast<HFONT>(font->m_hObject) : nullptr;
    NotifyLayoutChanged();
}

// ---------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------
void CMFCCaptionBar::OnNcPaint() {
    const HDC handle = ::GetWindowDC(m_hWnd);
    if (!handle) return;
    CRect window;
    CWnd::GetWindowRect(window);
    window.OffsetRect(-window.left, -window.top);
    CRect bottom = window, top = window;
    bottom.top = bottom.bottom - m_nBorderSize;
    top.bottom = top.top + m_nBorderSize;
    {
        BorrowedDC dc(handle);
        for (const CRect& edge : {bottom, top})
            Dispatch(this, slot::onDrawBorder, &CMFCCaptionBar::OnDrawBorder, &dc, edge);
    }
    ::ReleaseDC(m_hWnd, handle);
}

void CMFCCaptionBar::OnPaint() {
    PAINTSTRUCT paint;
    const HDC target = ::BeginPaint(m_hWnd, &paint);
    if (!target) return;
    CRect client;
    CWnd::GetClientRect(client);
    const HDC memory = ::CreateCompatibleDC(target);
    const HBITMAP surface = memory ? ::CreateCompatibleBitmap(target, client.Width(), client.Height()) : nullptr;
    const HGDIOBJ oldSurface = surface ? ::SelectObject(memory, surface) : nullptr;
    const HDC canvas = surface ? memory : target;
    {
        BorrowedDC dc(canvas);
        Dispatch(this, slot::onDrawBackground, &CMFCCaptionBar::OnDrawBackground, &dc, client);

        COLORREF color = m_clrBarText;
        if (color == defaultColor) {
            CMFCVisualManager* manager = CMFCVisualManager::GetInstance();
            const ManagerFunctions<decltype(&impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z)> functions{
                &impl__GetCaptionBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCCaptionBar___Z, nullptr, nullptr,
                &impl__GetCaptionBarTextColor_CMFCVisualManagerOffice2007__UEAAKPEAVCMFCCaptionBar___Z};
            color = ManagerCall(manager, slot::textColor, functions)(manager, this);
        }
        const SelectFont font(canvas, m_hFont ? m_hFont : GlobalFont(false));
        const COLORREF oldColor = ::SetTextColor(canvas, color);
        const int oldMode = ::SetBkMode(canvas, TRANSPARENT);
        Dispatch(this, slot::onDrawButton, &CMFCCaptionBar::OnDrawButton, &dc, m_rectButton, m_strBtnText, m_bBtnEnabled);
        Dispatch(this, slot::onDrawText, &CMFCCaptionBar::OnDrawText, &dc, m_rectDrawText, m_strText);
        if (IsImageSet())
            Dispatch(this, slot::onDrawImage, &CMFCCaptionBar::OnDrawImage, &dc, m_rectImage);
        if (m_bIsMessageBarMode) DrawCloseButton(dc);
        ::SetBkMode(canvas, oldMode);
        ::SetTextColor(canvas, oldColor);
    }
    if (surface) {
        ::BitBlt(target, 0, 0, client.Width(), client.Height(), memory, 0, 0, SRCCOPY);
        ::SelectObject(memory, oldSurface);
        ::DeleteObject(surface);
    }
    if (memory) ::DeleteDC(memory);
    ::EndPaint(m_hWnd, &paint);
}

void CMFCCaptionBar::OnDrawBackground(CDC* dc, CRect rect) {
    CMFCVisualManager* manager = CMFCVisualManager::GetInstance();
    using Fill = void (*)(CMFCVisualManager*, CDC*, CBasePane*, CRect, CRect, BOOL);
    if (auto fill = Callback<Fill>(manager, slot::fillBackground, nullptr))
        fill(manager, dc, this, rect, rect, FALSE);
    else
        manager->OnFillBarBackground(dc, this, rect, rect);
    if (!m_bIsMessageBarMode) return;
    rect.DeflateRect(messageBarInset, messageBarInset);
    rect.right -= CloseButtonSize();
    const ManagerFunctions<decltype(&impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z)> functions{
        &impl__OnDrawCaptionBarInfoArea_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z,
        &impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOfficeXP__MEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z, nullptr,
        &impl__OnDrawCaptionBarInfoArea_CMFCVisualManagerOffice2007__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect___Z};
    ManagerCall(manager, slot::infoArea, functions)(manager, dc, this, rect);
}

void CMFCCaptionBar::OnDrawBorder(CDC* dc, CRect rect) {
    rect.InflateRect(2, 0);   // the vertical sides of the frame stay outside the bar
    CMFCVisualManager* manager = CMFCVisualManager::GetInstance();
    const ManagerFunctions<decltype(&impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z)> functions{
        &impl__OnDrawCaptionBarBorder_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z, nullptr,
        &impl__OnDrawCaptionBarBorder_CMFCVisualManagerOffice2003__UEAAXPEAVCDC__PEAVCMFCCaptionBar__VCRect__KH_Z, nullptr};
    ManagerCall(manager, slot::border, functions)(manager, dc, this, rect, m_clrBarBorder, m_bFlatBorder);
}

void CMFCCaptionBar::OnDrawText(CDC* dc, CRect rect, const CString& text) {
    if (!dc) return;
    constexpr UINT format = DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS;
    const INT_PTR count = m_arTextParts.array.GetSize();
    if (count <= 1) {
        ::DrawTextW(dc->m_hDC, text.GetString(), text.GetLength(), rect, format);
        return;
    }
    for (INT_PTR i = 0; i < count && rect.left < rect.right; ++i) {
        const SelectFont font(dc->m_hDC, i % 2 ? GlobalFont(true) : nullptr);
        const CString part = m_arTextParts.array.GetAt(i);
        ::DrawTextW(dc->m_hDC, part.GetString(), part.GetLength(), rect, format);
        rect.left += TextExtent(dc->m_hDC, part).cx;
    }
}

void CMFCCaptionBar::OnDrawImage(CDC* dc, CRect rect) {
    if (!dc) return;
    if (m_hIcon) {
        ::DrawIconEx(dc->m_hDC, rect.left, rect.top, m_hIcon, rect.Width(), rect.Height(), 0, nullptr, DI_NORMAL);
    } else {
        constexpr int start = 0, stretch = 3;   // CMFCToolBarImages alignments
        m_Bitmap.DrawEx(dc, rect, 0, m_bStretchImage ? stretch : start, m_bStretchImage ? stretch : start);
    }
}

void CMFCCaptionBar::OnDrawButton(CDC* dc, CRect rect, const CString& label, BOOL enabled) {
    if (!dc) return;
    CMFCVisualManager* manager = CMFCVisualManager::GetInstance();
    const ButtonState state{m_bIsBtnPressed || m_bIsBtnForcePressed, m_bIsBtnHighlighted, !enabled,
                            m_bBtnHasDropDownArrow, FALSE};
    const COLORREF color = FillButton(manager, dc, this, rect, state);
    if (rect.IsRectEmpty()) return;

    CRect labelRect = rect;
    labelRect.left += m_nHorzElementOffset + (m_bIsMessageBarMode ? 10 : 0);
    if (m_bBtnHasDropDownArrow && enabled) {
        // The arrow is in the lower right corner, in the text color of the bar.
        const int right = rect.right - (m_nHorzElementOffset + 1) / 2 - (m_bIsMessageBarMode ? 7 : 2);
        const int top = rect.bottom - m_nMargin - 6;
        const HBRUSH brush = ::CreateSolidBrush(::GetTextColor(dc->m_hDC));
        for (int row = 0; row < 3; ++row) {
            const RECT line{right - 6 + row, top + row, right - row, top + row + 1};
            ::FillRect(dc->m_hDC, &line, brush);
        }
        ::DeleteObject(brush);
    }
    const COLORREF oldColor = color != defaultColor ? ::SetTextColor(dc->m_hDC, color) : defaultColor;
    ::DrawTextW(dc->m_hDC, label.GetString(), label.GetLength(), labelRect, DT_SINGLELINE | DT_VCENTER);
    if (color != defaultColor) ::SetTextColor(dc->m_hDC, oldColor);
    if (enabled) DrawButtonBorder(manager, dc, this, rect, state);
}

void CMFCCaptionBar::DrawCloseButton(CDC& dc) {
    CMFCVisualManager* manager = CMFCVisualManager::GetInstance();
    const ButtonState state{m_bIsCloseBtnPressed, m_bIsCloseBtnHighlighted, FALSE, FALSE, TRUE};
    FillButton(manager, &dc, this, m_rectClose, state);
    // A cross, eight pixels wide and seven high.
    const int left = m_rectClose.left + (m_rectClose.Width() - 8) / 2;
    const int top = m_rectClose.top + (m_rectClose.Height() - 7) / 2;
    const HBRUSH brush = static_cast<HBRUSH>(::GetStockObject(BLACK_BRUSH));
    for (int row = 0; row < 7; ++row) {
        const int indent = (std::min)(row, 6 - row);
        for (int x : {left + indent, left + 6 - indent}) {
            const RECT stroke{x, top + row, x + 2, top + row + 1};
            ::FillRect(dc.m_hDC, &stroke, brush);
        }
    }
    DrawButtonBorder(manager, &dc, this, m_rectClose, state);
}

// ---------------------------------------------------------------------------
// Mouse
// ---------------------------------------------------------------------------
void CMFCCaptionBar::RedrawPart(const CRect& rect) {
    if (!m_hWnd) return;
    CWnd::InvalidateRect(rect);
    CWnd::UpdateWindow();
}

void CMFCCaptionBar::SendButtonCommand() {
    if (const HWND owner = m_hWndOwner ? m_hWndOwner : ::GetParent(m_hWnd))
        ::SendMessageW(owner, WM_COMMAND, m_uiBtnID, 0);
}

void CMFCCaptionBar::OnMouseMove(UINT flags, CPoint point) {
    Default();
    const auto track = [&](const CRect& rect, BOOL& highlighted, BOOL& pressed) {
        const BOOL hit = rect.PtInRect(point);
        if (hit == highlighted) return;
        highlighted = hit;
        pressed = hit && (flags & MK_LBUTTON);
        RedrawPart(rect);
    };
    if (m_uiBtnID && m_bBtnEnabled) track(m_rectButton, m_bIsBtnHighlighted, m_bIsBtnPressed);
    if (!m_rectClose.IsRectEmpty()) track(m_rectClose, m_bIsCloseBtnHighlighted, m_bIsCloseBtnPressed);
    if (!m_bTracked) {
        m_bTracked = TRUE;
        TRACKMOUSEEVENT leave{sizeof leave, TME_LEAVE, m_hWnd, 0};
        ::TrackMouseEvent(&leave);
    }
}

void CMFCCaptionBar::OnMouseLeave() {
    m_bTracked = FALSE;
    const auto clear = [this](const CRect& rect, BOOL& highlighted, BOOL& pressed) {
        if (!highlighted && !pressed) return;
        highlighted = pressed = FALSE;
        RedrawPart(rect);
    };
    clear(m_rectButton, m_bIsBtnHighlighted, m_bIsBtnPressed);
    clear(m_rectClose, m_bIsCloseBtnHighlighted, m_bIsCloseBtnPressed);
}

void CMFCCaptionBar::OnLButtonDown(UINT, CPoint) {
    Default();
    if (m_uiBtnID && m_bBtnEnabled && m_bIsBtnHighlighted) {
        m_bIsBtnPressed = TRUE;
        RedrawPart(m_rectButton);
        // A drop-down button opens its menu while the mouse is down.
        if (m_bBtnHasDropDownArrow) SendButtonCommand();
    }
    if (m_bIsCloseBtnHighlighted) {
        m_bIsCloseBtnPressed = TRUE;
        RedrawPart(m_rectClose);
    }
}

void CMFCCaptionBar::OnLButtonUp(UINT, CPoint) {
    Default();
    if (m_bIsBtnPressed) {
        m_bIsBtnPressed = FALSE;
        RedrawPart(m_rectButton);
        if (!m_bBtnHasDropDownArrow && m_uiBtnID) SendButtonCommand();
    } else if (m_bIsCloseBtnPressed) {
        m_bIsCloseBtnPressed = FALSE;
        RedrawPart(m_rectClose);
        Callback(this, slot::showPane, &impl__ShowPane_CBasePane__UEAAXHHH_Z)(this, FALSE, FALSE, FALSE);
    }
}

void CMFCCaptionBar::OnRButtonUp(UINT, CPoint point) {
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA) {
        Default();
        return;
    }
    POINT position{point.x, point.y};
    ::ClientToScreen(m_hWnd, &position);
    point = CPoint(position.x, position.y);
    CWnd* frame = GetParentFrame();
    long long packed;
    std::memcpy(&packed, &point, sizeof packed);
    Callback(this, slot::onPaneContextMenu, &impl__OnPaneContextMenu_CBasePane__UEAAXPEAVCWnd__VCPoint___Z)(
        this, frame, packed);
}

// ---------------------------------------------------------------------------
// Tooltips
// ---------------------------------------------------------------------------
void CMFCCaptionBar::AddTools() {
    if (!m_pToolTip || !m_pToolTip->GetSafeHwnd()) return;
    m_pToolTip->SetMaxTipWidth(maxTipWidth);
    const RECT empty{};
    for (UINT_PTR id : {closeTool, textTool, imageTool, buttonTool})
        m_pToolTip->AddTool(this, LPSTR_TEXTCALLBACKW, &empty, id);
}

LRESULT CMFCCaptionBar::OnUpdateToolTips(WPARAM types, LPARAM) {
    if ((types & captionBarTooltipType) &&
        CTooltipManager::CreateToolTip(m_pToolTip, this, captionBarTooltipType)) AddTools();
    return 0;
}

// Elements without a tip get an empty area. The text has one only while part of it is hidden.
void CMFCCaptionBar::UpdateTooltips() {
    if (!m_pToolTip || !m_pToolTip->GetSafeHwnd()) return;
    const auto setArea = [this](UINT_PTR id, const CRect& rect, bool active) {
        TOOLINFOW info{};
        info.cbSize = sizeof info;
        info.hwnd = m_hWnd;
        info.uId = id;
        if (active) info.rect = {rect.left, rect.top, rect.right, rect.bottom};
        ::SendMessageW(m_pToolTip->m_hWnd, TTM_NEWTOOLRECTW, 0, reinterpret_cast<LPARAM>(&info));
    };
    setArea(closeTool, m_rectClose, true);
    setArea(textTool, m_rectDrawText, m_bTextIsTruncated != FALSE);
    setArea(imageTool, m_rectImage, !m_strImageToolTip.IsEmpty());
    setArea(buttonTool, m_rectButton, !m_strButtonToolTip.IsEmpty());
}

BOOL CMFCCaptionBar::OnNeedTipText(UINT, NMHDR* header, LRESULT*) {
    // The notification keeps a pointer to the text after this function returns.
    static thread_local CString tip;
    if (!header || !m_pToolTip || !m_pToolTip->GetSafeHwnd() || header->hwndFrom != m_pToolTip->m_hWnd ||
        impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA) return FALSE;

    CString description;
    switch (header->idFrom) {
    case closeTool:
        if (!tip.LoadString(static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(closeStringId)),
                            closeStringId)) tip = L"Close";
        break;
    case textTool:
        tip = m_strText;
        tip.Remove(L'\b');
        break;
    case imageTool:
        tip = m_strImageToolTip;
        description = m_strImageDescription;
        break;
    case buttonTool:
        tip = m_strButtonToolTip;
        description = m_strButtonDescription;
        break;
    }
    if (!tip.IsEmpty()) {
        TOOLINFOW info{};
        CTooltipManager::SetTooltipText(&info, m_pToolTip, captionBarTooltipType, tip, description.GetString());
        if (info.lpszText) {
            tip = info.lpszText;
            std::free(info.lpszText);
        }
        reinterpret_cast<NMTTDISPINFOW*>(header)->lpszText = const_cast<wchar_t*>(tip.GetString());
    }
    return TRUE;
}

BOOL CMFCCaptionBar::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    switch (message->message) {
    case WM_KEYDOWN: case WM_SYSKEYDOWN: case WM_MOUSEMOVE:
    case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_RBUTTONDOWN:
    case WM_RBUTTONUP: case WM_MBUTTONDOWN: case WM_MBUTTONUP:
        if (m_pToolTip && m_pToolTip->GetSafeHwnd())
            ::SendMessageW(m_pToolTip->m_hWnd, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(message));
        break;
    }
    return impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(this, message);
}

// ---------------------------------------------------------------------------
// Exports
// ---------------------------------------------------------------------------

// Symbol: ??0CMFCCaptionBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCCaptionBar__QEAA_XZ(
    void* self) {
    return self ? ::new (self) CMFCCaptionBar() : nullptr;
}
// Symbol: ??1CMFCCaptionBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCCaptionBar__UEAA_XZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::~CMFCCaptionBar();
}
// Symbol: ?CreateObject@CMFCCaptionBar@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCCaptionBar__SAPEAVCObject__XZ() {
    return new CMFCCaptionBar();
}
// Symbol: ?Create@CMFCCaptionBar@@QEAAHKPEAVCWnd@@IHH@Z
extern "C" int MS_ABI impl__Create_CMFCCaptionBar__QEAAHKPEAVCWnd__IHH_Z(
    CMFCCaptionBar* self, DWORD style, CWnd* parent, UINT id, int height, int messageBarMode) {
    return self && self->CMFCCaptionBar::Create(style, parent, id, height, messageBarMode);
}
// Symbol: ?SetText@CMFCCaptionBar@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@W4BarElementAlignment@1@@Z
extern "C" void MS_ABI impl__SetText_CMFCCaptionBar__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__W4BarElementAlignment_1__Z(
    CMFCCaptionBar* self, const CString& text, CMFCCaptionBar::BarElementAlignment alignment) {
    if (self) self->CMFCCaptionBar::SetText(text, alignment);
}
// Symbol: ?RemoveText@CMFCCaptionBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveText_CMFCCaptionBar__QEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::RemoveText();
}
// Symbol: ?SetButton@CMFCCaptionBar@@QEAAXPEB_WIW4BarElementAlignment@1@H@Z
extern "C" void MS_ABI impl__SetButton_CMFCCaptionBar__QEAAXPEB_WIW4BarElementAlignment_1_H_Z(
    CMFCCaptionBar* self, const wchar_t* label, UINT command, CMFCCaptionBar::BarElementAlignment alignment, int dropDownArrow) {
    if (self) self->CMFCCaptionBar::SetButton(label, command, alignment, dropDownArrow);
}
// Symbol: ?RemoveButton@CMFCCaptionBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveButton_CMFCCaptionBar__QEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::RemoveButton();
}
// Symbol: ?EnableButton@CMFCCaptionBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableButton_CMFCCaptionBar__QEAAXH_Z(
    CMFCCaptionBar* self, int enable) {
    if (self) self->CMFCCaptionBar::EnableButton(enable);
}
// Symbol: ?SetButtonPressed@CMFCCaptionBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetButtonPressed_CMFCCaptionBar__QEAAXH_Z(
    CMFCCaptionBar* self, int pressed) {
    if (self) self->CMFCCaptionBar::SetButtonPressed(pressed);
}
// Symbol: ?SetButtonToolTip@CMFCCaptionBar@@QEAAXPEB_W0@Z
extern "C" void MS_ABI impl__SetButtonToolTip_CMFCCaptionBar__QEAAXPEB_W0_Z(
    CMFCCaptionBar* self, const wchar_t* tip, const wchar_t* description) {
    if (self) self->CMFCCaptionBar::SetButtonToolTip(tip, description);
}
// Symbol: ?SetIcon@CMFCCaptionBar@@QEAAXPEAUHICON__@@W4BarElementAlignment@1@@Z
extern "C" void MS_ABI impl__SetIcon_CMFCCaptionBar__QEAAXPEAUHICON____W4BarElementAlignment_1__Z(
    CMFCCaptionBar* self, HICON icon, CMFCCaptionBar::BarElementAlignment alignment) {
    if (self) self->CMFCCaptionBar::SetIcon(icon, alignment);
}
// Symbol: ?RemoveIcon@CMFCCaptionBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveIcon_CMFCCaptionBar__QEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::RemoveIcon();
}
// Symbol: ?SetBitmap@CMFCCaptionBar@@QEAAXPEAUHBITMAP__@@KHW4BarElementAlignment@1@@Z
extern "C" void MS_ABI impl__SetBitmap_CMFCCaptionBar__QEAAXPEAUHBITMAP____KHW4BarElementAlignment_1__Z(
    CMFCCaptionBar* self, HBITMAP bitmap, COLORREF transparent, int stretch, CMFCCaptionBar::BarElementAlignment alignment) {
    if (self) self->CMFCCaptionBar::SetBitmap(bitmap, transparent, stretch, alignment);
}
// Symbol: ?SetBitmap@CMFCCaptionBar@@QEAAXIKHW4BarElementAlignment@1@@Z
extern "C" void MS_ABI impl__SetBitmap_CMFCCaptionBar__QEAAXIKHW4BarElementAlignment_1__Z(
    CMFCCaptionBar* self, UINT resource, COLORREF transparent, int stretch, CMFCCaptionBar::BarElementAlignment alignment) {
    if (self) self->CMFCCaptionBar::SetBitmap(resource, transparent, stretch, alignment);
}
// Symbol: ?RemoveBitmap@CMFCCaptionBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveBitmap_CMFCCaptionBar__QEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::RemoveBitmap();
}
// Symbol: ?SetImageToolTip@CMFCCaptionBar@@QEAAXPEB_W0@Z
extern "C" void MS_ABI impl__SetImageToolTip_CMFCCaptionBar__QEAAXPEB_W0_Z(
    CMFCCaptionBar* self, const wchar_t* tip, const wchar_t* description) {
    if (self) self->CMFCCaptionBar::SetImageToolTip(tip, description);
}
// Symbol: ?GetAlignment@CMFCCaptionBar@@QEAA?AW4BarElementAlignment@1@W4BarElement@1@@Z
extern "C" int MS_ABI impl__GetAlignment_CMFCCaptionBar__QEAA_AW4BarElementAlignment_1_W4BarElement_1__Z(
    CMFCCaptionBar* self, CMFCCaptionBar::BarElement element) {
    return self ? self->CMFCCaptionBar::GetAlignment(element) : CMFCCaptionBar::ALIGN_INVALID;
}
// Symbol: ?OnCreate@CMFCCaptionBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCCaptionBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCCaptionBar* self, CREATESTRUCTW* create) {
    return self ? self->CMFCCaptionBar::OnCreate(create) : -1;
}
// Symbol: ?OnDestroy@CMFCCaptionBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCCaptionBar__IEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::OnDestroy();
}
// Symbol: ?OnPaint@CMFCCaptionBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCCaptionBar__IEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::OnPaint();
}
// Symbol: ?OnNcPaint@CMFCCaptionBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMFCCaptionBar__IEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::OnNcPaint();
}
// Symbol: ?OnEraseBkgnd@CMFCCaptionBar@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCCaptionBar__IEAAHPEAVCDC___Z(
    CMFCCaptionBar* self, CDC*) {
    (void)self;
    return TRUE;
}
// Symbol: ?OnSize@CMFCCaptionBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCCaptionBar__IEAAXIHH_Z(
    CMFCCaptionBar* self, UINT type, int cx, int cy) {
    if (self) self->CMFCCaptionBar::OnSize(type, cx, cy);
}
// Symbol: ?OnSysColorChange@CMFCCaptionBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCCaptionBar__IEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::OnSysColorChange();
}
// Symbol: ?OnNcCalcSize@CMFCCaptionBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCCaptionBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCCaptionBar* self, int validRects, NCCALCSIZE_PARAMS* params) {
    if (self) self->CMFCCaptionBar::OnNcCalcSize(validRects, params);
}
// Symbol: ?OnLButtonDown@CMFCCaptionBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCCaptionBar__IEAAXIVCPoint___Z(
    CMFCCaptionBar* self, UINT flags, CPoint point) {
    if (self) self->CMFCCaptionBar::OnLButtonDown(flags, point);
}
// Symbol: ?OnLButtonUp@CMFCCaptionBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCCaptionBar__IEAAXIVCPoint___Z(
    CMFCCaptionBar* self, UINT flags, CPoint point) {
    if (self) self->CMFCCaptionBar::OnLButtonUp(flags, point);
}
// Symbol: ?OnMouseMove@CMFCCaptionBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCCaptionBar__IEAAXIVCPoint___Z(
    CMFCCaptionBar* self, UINT flags, CPoint point) {
    if (self) self->CMFCCaptionBar::OnMouseMove(flags, point);
}
// Symbol: ?OnRButtonUp@CMFCCaptionBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonUp_CMFCCaptionBar__IEAAXIVCPoint___Z(
    CMFCCaptionBar* self, UINT flags, CPoint point) {
    if (self) self->CMFCCaptionBar::OnRButtonUp(flags, point);
}
// Symbol: ?OnMouseLeave@CMFCCaptionBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCCaptionBar__IEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::OnMouseLeave();
}
// Symbol: ?OnSetFont@CMFCCaptionBar@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCCaptionBar__IEAAXPEAVCFont__H_Z(
    CMFCCaptionBar* self, CFont* font, int redraw) {
    if (self) self->CMFCCaptionBar::OnSetFont(font, redraw);
}
// Symbol: ?OnGetFont@CMFCCaptionBar@@IEAAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__OnGetFont_CMFCCaptionBar__IEAAPEAUHFONT____XZ(
    CMFCCaptionBar* self) {
    return self ? self->CMFCCaptionBar::OnGetFont() : nullptr;
}
// Symbol: ?OnUpdateToolTips@CMFCCaptionBar@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnUpdateToolTips_CMFCCaptionBar__IEAA_J_K_J_Z(
    CMFCCaptionBar* self, WPARAM types, LPARAM parameter) {
    return self ? self->CMFCCaptionBar::OnUpdateToolTips(types, parameter) : 0;
}
// Symbol: ?OnNeedTipText@CMFCCaptionBar@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCCaptionBar__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCCaptionBar* self, UINT id, NMHDR* header, LRESULT* result) {
    return self && self->CMFCCaptionBar::OnNeedTipText(id, header, result);
}
// Symbol: ?OnUpdateCmdUI@CMFCCaptionBar@@MEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCCaptionBar__MEAAXPEAVCFrameWnd__H_Z(
    CMFCCaptionBar*, CFrameWnd*, int) {
    // A caption bar has no command items to update.
}
// Symbol: ?PreTranslateMessage@CMFCCaptionBar@@MEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCCaptionBar__MEAAHPEAUtagMSG___Z(
    CMFCCaptionBar* self, MSG* message) {
    return self && self->CMFCCaptionBar::PreTranslateMessage(message);
}
// Symbol: ?OnDrawBackground@CMFCCaptionBar@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawBackground_CMFCCaptionBar__MEAAXPEAVCDC__VCRect___Z(
    CMFCCaptionBar* self, CDC* dc, CRect rect) {
    if (self) self->CMFCCaptionBar::OnDrawBackground(dc, rect);
}
// Symbol: ?OnDrawBorder@CMFCCaptionBar@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCCaptionBar__MEAAXPEAVCDC__VCRect___Z(
    CMFCCaptionBar* self, CDC* dc, CRect rect) {
    if (self) self->CMFCCaptionBar::OnDrawBorder(dc, rect);
}
// Symbol: ?OnDrawText@CMFCCaptionBar@@MEAAXPEAVCDC@@VCRect@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__OnDrawText_CMFCCaptionBar__MEAAXPEAVCDC__VCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCCaptionBar* self, CDC* dc, CRect rect, const CString& text) {
    if (self) self->CMFCCaptionBar::OnDrawText(dc, rect, text);
}
// Symbol: ?OnDrawImage@CMFCCaptionBar@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawImage_CMFCCaptionBar__MEAAXPEAVCDC__VCRect___Z(
    CMFCCaptionBar* self, CDC* dc, CRect rect) {
    if (self) self->CMFCCaptionBar::OnDrawImage(dc, rect);
}
// Symbol: ?OnDrawButton@CMFCCaptionBar@@MEAAXPEAVCDC@@VCRect@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__OnDrawButton_CMFCCaptionBar__MEAAXPEAVCDC__VCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    CMFCCaptionBar* self, CDC* dc, CRect rect, const CString& label, int enabled) {
    if (self) self->CMFCCaptionBar::OnDrawButton(dc, rect, label, enabled);
}
// Symbol: ?CalcFixedLayout@CMFCCaptionBar@@MEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCCaptionBar__MEAA_AVCSize__HH_Z(
    CMFCCaptionBar* self, CSize* result, int stretch, int horizontal) {
    if (result) *result = self ? self->CMFCCaptionBar::CalcFixedLayout(stretch, horizontal) : CSize(0, 0);
    return result;
}
// Symbol: ?GetTextSize@CMFCCaptionBar@@MEAA?AVCSize@@PEAVCDC@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" CSize* MS_ABI impl__GetTextSize_CMFCCaptionBar__MEAA_AVCSize__PEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CMFCCaptionBar* self, CSize* result, CDC* dc, const CString& text) {
    if (result) *result = self ? self->CMFCCaptionBar::GetTextSize(dc, text) : CSize(0, 0);
    return result;
}
// Symbol: ?AdjustLayout@CMFCCaptionBar@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustLayout_CMFCCaptionBar__MEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::AdjustLayout();
}
// Symbol: ?RecalcLayout@CMFCCaptionBar@@MEAAXXZ
extern "C" void MS_ABI impl__RecalcLayout_CMFCCaptionBar__MEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::RecalcLayout();
}
// Symbol: ?GetImageSize@CMFCCaptionBar@@IEBA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetImageSize_CMFCCaptionBar__IEBA_AVCSize__XZ(
    const CMFCCaptionBar* self, CSize* result) {
    if (result) *result = self ? self->CMFCCaptionBar::GetImageSize() : CSize(0, 0);
    return result;
}
// Symbol: ?CheckRectangle@CMFCCaptionBar@@IEAAHAEAVCRect@@AEBV2@H@Z
extern "C" int MS_ABI impl__CheckRectangle_CMFCCaptionBar__IEAAHAEAVCRect__AEBV2_H_Z(
    CMFCCaptionBar* self, CRect& source, const CRect& other, int leftOf) {
    return self && self->CMFCCaptionBar::CheckRectangle(source, other, leftOf);
}
// Symbol: ?AdjustRectToMargin@CMFCCaptionBar@@IEAAXAEAVCRect@@AEBV2@HH@Z
extern "C" void MS_ABI impl__AdjustRectToMargin_CMFCCaptionBar__IEAAXAEAVCRect__AEBV2_HH_Z(
    CMFCCaptionBar* self, CRect& source, const CRect& client, int margin, int retainSize) {
    if (self) self->CMFCCaptionBar::AdjustRectToMargin(source, client, margin, retainSize);
}
// Symbol: ?UpdateTooltips@CMFCCaptionBar@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateTooltips_CMFCCaptionBar__IEAAXXZ(
    CMFCCaptionBar* self) {
    if (self) self->CMFCCaptionBar::UpdateTooltips();
}
