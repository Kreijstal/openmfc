// CMFCReBar — OpenMFC implementation.
// CMenuImages, the pictures of menus, caption buttons and arrows, is here as well.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <commctrl.h>
#include <cstdlib>
#include "detail/ClassTables.h"
#include "detail/CMFCToolBarImagesSupport.h"
#include "detail/MfccoreSupport.h"
#include "GlobalDisplayData.h"
#include "MenuImageSigns.h"

extern "C" void* MS_ABI impl___0CMFCControlBarImpl__QEAA_PEAVCPane___Z(void* pThis, void* pBar);
extern "C" long MS_ABI impl__GetCommCtrlVersion__YAJPEAK0_Z(unsigned long* pdwMajor, unsigned long* pdwMinor);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long fToRegister);
extern "C" void MS_ABI impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(CWnd* pThis, CCmdTarget* pTarget, int bDisableIfNoHndler);
extern "C" LONGLONG MS_ABI impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(const CWnd* pThis, CPoint point, TOOLINFOW* pTI);
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd);
extern "C" void* MS_ABI impl__ChWindowFromPoint__YAPEAUHWND____PEAU1_UtagPOINT___Z(void* hWnd, POINT pt);
extern "C" __int64 MS_ABI impl__WindowProc_CBasePane__MEAA_JI_K_J_Z(CBasePane* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam);
extern "C" void MS_ABI impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(const CPane* pThis, RECT* pRect, int bHorz);
extern "C" std::int32_t impl__m_bIsRTL_CMFCToolBarImages__1HA;
extern "C" int MS_ABI impl__MapTo3dColors_CMFCToolBarImages__QEAAHHKK_Z(CMFCToolBarImages* pThis, int bUseRGBQUAD, unsigned long clrSrc, unsigned long clrDest);

// Defined below.
extern "C" int MS_ABI impl__Initialize_CMenuImages__KAHXZ();
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize* pRet);

// ===========================================================================
// CMFCReBar
// ===========================================================================

class CReBarCtrl;

// The virtual functions are in the table that the constructor installs.
class CMFCReBar : public CPane {
public:
    CMFCReBar();

    BOOL Create(CWnd* parent, DWORD controlStyle, DWORD style, UINT id);
    BOOL AddBar(CWnd* bar, REBARBANDINFOW& band, const wchar_t* text, DWORD style);
    CSize LayoutSize(BOOL horizontal) const;
    CSize Borders() const;
    template<class Function> void ForEachBand(UINT mask, Function function) const;
    void AlignChildren(DWORD alignment);
    void PaintFrame();
    INT_PTR HitTest(CPoint point, TOOLINFOW* info) const;
    void RecalcFrame();
    HWND Owner() const { return m_hWndOwner ? m_hWndOwner : ::GetParent(m_hWnd); }

    // Sent to the control, not to the overridable window procedure of this object.
    LRESULT Ask(UINT message, WPARAM wParam = 0, LPARAM lParam = 0) const {
        return const_cast<CMFCReBar*>(this)->DefWindowProcW(message, wParam, lParam);
    }

private:
    static UINT BandInfoSize();

    CMFCControlBarImpl m_Impl;
    UINT m_nReBarBandInfoSize;
};
static_assert(sizeof(CMFCReBar) == 1040, "size of CMFCReBar, as its runtime class says");

namespace {
constexpr int kUnlimited = 32767;                // a bar takes all the space along its edge
constexpr UINT kReBarID = 0xE804;                // AFX_IDW_REBAR
constexpr long kRegisterReBarClass = 0x8000;     // AFX_WNDCOMMCTL_COOL_REG

CMFCReBar& Bar(void* bar) { return *static_cast<CMFCReBar*>(static_cast<CPane*>(bar)); }
const CMFCReBar& Bar(const void* bar) { return *static_cast<const CMFCReBar*>(static_cast<const CPane*>(bar)); }
}

CMFCReBar::CMFCReBar() : m_nReBarBandInfoSize(BandInfoSize()) {
    impl___0CMFCControlBarImpl__QEAA_PEAVCPane___Z(&m_Impl, this);
    // The bands reach to the edges of the bar.
    m_cxLeftBorder = m_cxRightBorder = m_cyTopBorder = m_cyBottomBorder = 0;
}

// Only version 6 of the common controls on Windows Vista and later knows the
// last members. The older structure ends before them, padded like any other.
UINT CMFCReBar::BandInfoSize() {
    DWORD major = 0, minor = 0;
    const bool current = SUCCEEDED(impl__GetCommCtrlVersion__YAJPEAK0_Z(&major, &minor)) &&
                         (major > 6 || (major == 6 && minor >= 1));
    const UINT alignment = alignof(REBARBANDINFOW);
    const UINT oldSize = (REBARBANDINFOW_V6_SIZE + alignment - 1) / alignment * alignment;
    return current ? sizeof(REBARBANDINFOW) : oldSize;
}

BOOL CMFCReBar::Create(CWnd* parent, DWORD controlStyle, DWORD style, UINT id) {
    // Only the frames of the feature pack have a place for the bar.
    if (!parent || !openmfc::detail::mfccore::DockingManagerForFrame(parent)) AfxThrowInvalidArgException();
    if (!impl__AfxEndDeferRegisterClass__YAHJ_Z(kRegisterReBarClass)) return FALSE;

    m_pDockSite = reinterpret_cast<CDockSite*>(parent);
    m_dwStyle = style & CBRS_ALL;
    if (id == kReBarID) m_dwStyle |= CBRS_HIDE_INPLACE;

    // The frame moves the bar, not the control itself.
    style = (style & ~CBRS_ALL) | controlStyle | WS_CHILD | WS_CLIPCHILDREN | CCS_NOPARENTALIGN | CCS_NOMOVEY | CCS_NODIVIDER | CCS_NORESIZE | RBS_VARHEIGHT;
    const RECT empty{};
    return CWnd::Create(REBARCLASSNAMEW, nullptr, style, empty, parent, id);
}

BOOL CMFCReBar::AddBar(CWnd* bar, REBARBANDINFOW& band, const wchar_t* text, DWORD style) {
    if (!::IsWindow(m_hWnd) || !bar || !::IsWindow(bar->m_hWnd)) AfxThrowInvalidArgException();
    band.cbSize = m_nReBarBandInfoSize;
    band.fMask |= RBBIM_STYLE | RBBIM_CHILD | RBBIM_CHILDSIZE;
    band.fStyle = style;
    band.hwndChild = bar->m_hWnd;
    if (text) {
        band.fMask |= RBBIM_TEXT;
        band.lpText = const_cast<wchar_t*>(text);
    }

    CSize size;
    if (bar->IsKindOf(RUNTIME_CLASS(CBasePane))) {
        size = static_cast<CBasePane*>(bar)->CalcFixedLayout(FALSE, m_dwStyle & CBRS_ORIENT_HORZ);
        if (bar->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) {
            // A narrower band shows its remaining buttons with a chevron.
            band.fMask |= RBBIM_IDEALSIZE;
            band.cxIdeal = size.cx;
        }
    } else {
        CRect bounds;
        bar->GetWindowRect(bounds);
        size = bounds.Size();
    }
    band.cxMinChild = size.cx;
    band.cyMinChild = size.cy;
    if (!Ask(RB_INSERTBANDW, static_cast<WPARAM>(-1), reinterpret_cast<LPARAM>(&band))) return FALSE;
    RecalcFrame();
    return TRUE;
}

template<class Function>
void CMFCReBar::ForEachBand(UINT mask, Function function) const {
    // The number of bands may change while a child is called.
    for (WPARAM i = 0; i < static_cast<WPARAM>(Ask(RB_GETBANDCOUNT)); ++i) {
        REBARBANDINFOW band{};
        band.cbSize = m_nReBarBandInfoSize;
        band.fMask = mask;
        if (Ask(RB_GETBANDINFOW, i, reinterpret_cast<LPARAM>(&band))) function(i, band);
    }
}

CSize CMFCReBar::Borders() const {
    const auto count = [this](DWORD first, DWORD second) { return !!(m_dwStyle & first) + !!(m_dwStyle & second); };
    return CSize(count(CBRS_BORDER_LEFT, CBRS_BORDER_RIGHT), count(CBRS_BORDER_TOP, CBRS_BORDER_BOTTOM));
}

CSize CMFCReBar::LayoutSize(BOOL horizontal) const {
    CRect bands(0, 0, 0, 0);
    ForEachBand(RBBIM_STYLE, [&](WPARAM index, const REBARBANDINFOW& band) {
        CRect rect(0, 0, 0, 0);
        if (!(band.fStyle & RBBS_HIDDEN) && Ask(RB_GETRECT, index, reinterpret_cast<LPARAM>(static_cast<RECT*>(rect))))
            ::UnionRect(bands, bands, rect);
    });
    CSize size = bands.Size();
    if (!bands.IsRectEmpty()) {
        const CSize borders = Borders();
        size.cx += borders.cx;
        size.cy += borders.cy;
    }
    (horizontal ? size.cx : size.cy) = kUnlimited;
    return size;
}

void CMFCReBar::AlignChildren(DWORD alignment) {
    const int count = static_cast<int>(::SendMessageW(m_hWnd, RB_GETBANDCOUNT, 0, 0));
    for (int i = 0; i < count; ++i) {
        REBARBANDINFOW band{};
        band.cbSize = m_nReBarBandInfoSize;
        band.fMask = RBBIM_CHILD;
        ::SendMessageW(m_hWnd, RB_GETBANDINFOW, i, reinterpret_cast<LPARAM>(&band));
        CWnd* child = static_cast<CWnd*>(CWnd::FromHandlePermanent(band.hwndChild));
        if (child && child->IsKindOf(RUNTIME_CLASS(CBasePane))) static_cast<CBasePane*>(child)->SetPaneAlignment(alignment);
    }
}

void CMFCReBar::PaintFrame() {
    const HDC window = ::GetWindowDC(m_hWnd);
    if (!window) return;
    CRect frame, client;
    ::GetWindowRect(m_hWnd, frame);
    ::GetClientRect(m_hWnd, client);
    ::MapWindowPoints(m_hWnd, nullptr, reinterpret_cast<POINT*>(static_cast<RECT*>(client)), 2);
    client.OffsetRect(-frame.left, -frame.top);
    frame.OffsetRect(-frame.left, -frame.top);
    ::ExcludeClipRect(window, client.left, client.top, client.right, client.bottom);

    CDC dc;
    dc.m_hDC = dc.m_hAttribDC = window;
    auto* manager = CMFCVisualManager::GetInstance();
    CRect border = frame;
    manager->OnDrawPaneBorder(&dc, this, border);
    manager->OnFillBarBackground(&dc, this, frame, CRect(0, 0, 0, 0), TRUE);
    dc.m_hDC = dc.m_hAttribDC = nullptr;
    ::ReleaseDC(m_hWnd, window);
}

INT_PTR CMFCReBar::HitTest(CPoint point, TOOLINFOW* info) const {
    const HWND child = static_cast<HWND>(impl__ChWindowFromPoint__YAPEAUHWND____PEAU1_UtagPOINT___Z(m_hWnd, point));
    // As in Microsoft's library, the child gets the point in coordinates of this bar.
    if (const CWnd* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(child))) return window->OnToolHitTest(point, info);
    return impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(this, point, info);
}

void CMFCReBar::RecalcFrame() {
    if (CFrameWnd* frame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(this)) frame->RecalcLayout(TRUE);
}

// Symbol: ??0CMFCReBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCReBar__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCReBar);
    return new (pThis) CMFCReBar;
}

// Symbol: ?AddBar@CMFCReBar@@QEAAHPEAVCWnd@@KKPEB_WK@Z
extern "C" int MS_ABI impl__AddBar_CMFCReBar__QEAAHPEAVCWnd__KKPEB_WK_Z(
    void* pThis, CWnd* pBar, unsigned long clrFore, unsigned long clrBack, const wchar_t* pszText, unsigned long dwStyle) {
    REBARBANDINFOW band{};
    band.fMask = RBBIM_COLORS;
    band.clrFore = clrFore;
    band.clrBack = clrBack;
    return Bar(pThis).AddBar(pBar, band, pszText, dwStyle);
}

// Symbol: ?AddBar@CMFCReBar@@QEAAHPEAVCWnd@@PEB_WPEAVCBitmap@@K@Z
extern "C" int MS_ABI impl__AddBar_CMFCReBar__QEAAHPEAVCWnd__PEB_WPEAVCBitmap__K_Z(
    void* pThis, CWnd* pBar, const wchar_t* pszText, CBitmap* pbmp, unsigned long dwStyle) {
    REBARBANDINFOW band{};
    if (pbmp) {
        band.fMask = RBBIM_BACKGROUND;
        band.hbmBack = static_cast<HBITMAP>(pbmp->m_hObject);
    }
    return Bar(pThis).AddBar(pBar, band, pszText, dwStyle);
}

// Symbol: ?CalcFixedLayout@CMFCReBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCReBar__UEAA_AVCSize__HH_Z(
    void* pThis, CSize* pRet, int bStretch, int bHorz) {
    return new (pRet) CSize(Bar(pThis).LayoutSize(bHorz));
}

// Symbol: ?Create@CMFCReBar@@QEAAHPEAVCWnd@@KKI@Z
extern "C" int MS_ABI impl__Create_CMFCReBar__QEAAHPEAVCWnd__KKI_Z(
    void* pThis, CWnd* pParentWnd, unsigned long dwCtrlStyle, unsigned long dwStyle, unsigned int nID) {
    return Bar(pThis).Create(pParentWnd, dwCtrlStyle, dwStyle, nID);
}

// Symbol: ?GetReBarCtrl@CMFCReBar@@QEBAAEAVCReBarCtrl@@XZ
extern "C" void* MS_ABI impl__GetReBarCtrl_CMFCReBar__QEBAAEAVCReBarCtrl__XZ(void* pThis) {
    return pThis;   // CReBarCtrl adds nothing to CWnd
}

// Symbol: ?OnEraseBkgnd@CMFCReBar@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCReBar__IEAAHPEAVCDC___Z(void* pThis, CDC* pDC) {
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(&Bar(pThis)));
}

// Symbol: ?OnHeightChange@CMFCReBar@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnHeightChange_CMFCReBar__IEAAXPEAUtagNMHDR__PEA_J_Z(void* pThis, NMHDR* pNMHDR, __int64* pResult) {
    if (pResult) *pResult = 0;
    static_cast<CBasePane&>(Bar(pThis)).AdjustDockingLayout(nullptr);
}

// Symbol: ?OnLButtonDown@CMFCReBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCReBar__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, CPoint point) {
    impl__Default_CWnd__IEAA_JXZ(&Bar(pThis));
}

// Symbol: ?OnLButtonUp@CMFCReBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCReBar__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, CPoint point) {
    impl__Default_CWnd__IEAA_JXZ(&Bar(pThis));
}

// Symbol: ?OnMouseMove@CMFCReBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCReBar__IEAAXIVCPoint___Z(void* pThis, unsigned int nFlags, CPoint point) {
    impl__Default_CWnd__IEAA_JXZ(&Bar(pThis));
}

// Symbol: ?OnNcCalcSize@CMFCReBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCReBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    void* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    const CMFCReBar& bar = Bar(pThis);
    if (lpncsp) impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(&bar, &lpncsp->rgrc[0], bar.m_dwStyle & CBRS_ORIENT_HORZ);
}

// Symbol: ?OnNcCreate@CMFCReBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_CMFCReBar__IEAAHPEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW* lpCreateStruct) {
    CMFCReBar& bar = Bar(pThis);
    if (!impl__Default_CWnd__IEAA_JXZ(&bar)) return FALSE;
    // The owner gets the notifications.
    if (const HWND owner = bar.Owner()) bar.Ask(RB_SETPARENT, reinterpret_cast<WPARAM>(owner));
    return TRUE;
}

// Symbol: ?OnNcPaint@CMFCReBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMFCReBar__IEAAXXZ(void* pThis) { Bar(pThis).PaintFrame(); }

// Symbol: ?OnPaint@CMFCReBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCReBar__IEAAXXZ(void* pThis) { impl__Default_CWnd__IEAA_JXZ(&Bar(pThis)); }

// Symbol: ?OnRecalcParent@CMFCReBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnRecalcParent_CMFCReBar__IEAAXXZ(void* pThis) { Bar(pThis).RecalcFrame(); }

// Symbol: ?OnShowBand@CMFCReBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnShowBand_CMFCReBar__IEAA_J_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam) {
    return impl__Default_CWnd__IEAA_JXZ(&Bar(pThis));
}

// Symbol: ?OnToolHitTest@CMFCReBar@@UEBA_JVCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" __int64 MS_ABI impl__OnToolHitTest_CMFCReBar__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const void* pThis, CPoint point, TOOLINFOW* pTI) { return Bar(pThis).HitTest(point, pTI); }

// Symbol: ?OnUpdateCmdUI@CMFCReBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCReBar__UEAAXPEAVCFrameWnd__H_Z(void* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(&Bar(pThis), pTarget, bDisableIfNoHndler);
}

// Symbol: ?SetPaneAlignment@CMFCReBar@@UEAAXK@Z
extern "C" void MS_ABI impl__SetPaneAlignment_CMFCReBar__UEAAXK_Z(void* pThis, unsigned long dwAlignment) {
    Bar(pThis).AlignChildren(dwAlignment);
}

// Symbol: ?WindowProc@CMFCReBar@@MEAA_JI_K_J@Z
extern "C" __int64 MS_ABI impl__WindowProc_CMFCReBar__MEAA_JI_K_J_Z(void* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam) {
    CMFCReBar& bar = Bar(pThis);
    // The control passes a question for the text of a tooltip on before the bar asks its owner.
    if (message == WM_NOTIFY && lParam) {
        const UINT code = reinterpret_cast<const NMHDR*>(lParam)->code;
        if (code == TTN_NEEDTEXTA || code == TTN_NEEDTEXTW) bar.Ask(message, wParam, lParam);
    }
    return impl__WindowProc_CBasePane__MEAA_JI_K_J_Z(&bar, message, wParam, lParam);
}

// ===========================================================================
// CMenuImages
// ===========================================================================

// The lists are filled when somebody needs them.
// Symbol: ?m_ImagesBlack@CMenuImages@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_ImagesBlack_CMenuImages__1VCMFCToolBarImages__A(TRUE);
// Symbol: ?m_ImagesDkGray@CMenuImages@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_ImagesDkGray_CMenuImages__1VCMFCToolBarImages__A(TRUE);
// Symbol: ?m_ImagesGray@CMenuImages@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_ImagesGray_CMenuImages__1VCMFCToolBarImages__A(TRUE);
// Symbol: ?m_ImagesLtGray@CMenuImages@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_ImagesLtGray_CMenuImages__1VCMFCToolBarImages__A(TRUE);
// Symbol: ?m_ImagesWhite@CMenuImages@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_ImagesWhite_CMenuImages__1VCMFCToolBarImages__A(TRUE);
// Symbol: ?m_ImagesBlack2@CMenuImages@@1VCMFCToolBarImages@@A
extern "C" CMFCToolBarImages impl__m_ImagesBlack2_CMenuImages__1VCMFCToolBarImages__A(TRUE);

namespace {
using openmfc::detail::controls::Display;
using namespace openmfc::detail::menu_images;

constexpr COLORREF kBlack = RGB(0, 0, 0);
constexpr COLORREF kTransparent = RGB(255, 0, 255);

struct ColoredList {
    CMFCToolBarImages& images;
    COLORREF color;
};

// In the order of CMenuImages::IMAGE_STATE.
ColoredList kLists[] = {
    {impl__m_ImagesBlack_CMenuImages__1VCMFCToolBarImages__A, kBlack},
    {impl__m_ImagesGray_CMenuImages__1VCMFCToolBarImages__A, RGB(128, 128, 128)},
    {impl__m_ImagesLtGray_CMenuImages__1VCMFCToolBarImages__A, RGB(192, 192, 192)},
    {impl__m_ImagesWhite_CMenuImages__1VCMFCToolBarImages__A, RGB(255, 255, 255)},
    {impl__m_ImagesDkGray_CMenuImages__1VCMFCToolBarImages__A, RGB(72, 72, 72)},
    {impl__m_ImagesBlack2_CMenuImages__1VCMFCToolBarImages__A, kBlack},
};
CMFCToolBarImages& BlackImages() { return kLists[0].images; }

// Unknown states are black.
CMFCToolBarImages& ImagesFor(int state) {
    return state > 0 && state < static_cast<int>(std::size(kLists)) ? kLists[state].images : BlackImages();
}

struct PictureInfo {
    BITMAPINFOHEADER header;
    RGBQUAD colors[16];
};

RGBQUAD PaletteColor(COLORREF color) { return {GetBValue(color), GetGValue(color), GetRValue(color), 0}; }

// The sixteen colors of the standard palette. Its grays are those of the
// buttons, as in other pictures that are loaded for the current colors.
void SetPalette(PictureInfo& info) {
    constexpr COLORREF colors[16] = {
        RGB(0, 0, 0), RGB(128, 0, 0), RGB(0, 128, 0), RGB(128, 128, 0), RGB(0, 0, 128), RGB(128, 0, 128), RGB(0, 128, 128),
        RGB(192, 192, 192), RGB(128, 128, 128), RGB(255, 0, 0), RGB(0, 255, 0), RGB(255, 255, 0), RGB(0, 0, 255),
        RGB(255, 0, 255), RGB(0, 255, 255), RGB(255, 255, 255)};
    const bool useButtonColors = !Display().blackHighContrast;
    for (int i = 0; i < 16; ++i) {
        COLORREF color = colors[i];
        if (useButtonColors && color == RGB(192, 192, 192)) color = ::GetSysColor(COLOR_3DFACE);
        if (useButtonColors && color == RGB(128, 128, 128)) color = ::GetSysColor(COLOR_3DSHADOW);
        info.colors[i] = PaletteColor(color);
    }
    info.header.biClrUsed = 16;
}

// All signs side by side, black on the transparent color.
HBITMAP DrawSigns(bool trueColor) {
    PictureInfo info{};
    info.header.biSize = sizeof(info.header);
    info.header.biWidth = kPictureSize * kSignCount;
    info.header.biHeight = kPictureSize;
    info.header.biPlanes = 1;
    info.header.biBitCount = trueColor ? 24 : 4;
    if (!trueColor) SetPalette(info);
    void* pixels = nullptr;
    const HBITMAP bitmap = ::CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO*>(&info), DIB_RGB_COLORS, &pixels, nullptr, 0);
    const HDC dc = bitmap ? ::CreateCompatibleDC(nullptr) : nullptr;
    if (!dc) {
        ::DeleteObject(bitmap);
        return nullptr;
    }

    const HGDIOBJ previous = ::SelectObject(dc, bitmap);
    const HBRUSH background = ::CreateSolidBrush(kTransparent);
    const RECT all{0, 0, info.header.biWidth, kPictureSize};
    ::FillRect(dc, &all, background);
    ::DeleteObject(background);
    for (int i = 0; i < kSignCount; ++i) {
        const Sign& sign = kSigns[i];
        for (int y = 0; sign.top + y < kPictureSize && sign.rows[y]; ++y)
            for (int x = 0; sign.rows[y][x]; ++x)
                if (sign.rows[y][x] == '#') ::SetPixelV(dc, i * kPictureSize + sign.left + x, sign.top + y, kBlack);
    }
    ::SelectObject(dc, previous);
    ::DeleteDC(dc);
    ::GdiFlush();
    return bitmap;
}

bool LoadSigns(CMFCToolBarImages& images) {
    images.Clear();
    images.SetImageSize(CSize(kPictureSize, kPictureSize));
    images.SetTransparentColor(kTransparent);
    const HBITMAP signs = DrawSigns(Display().Is32BitIcons());
    if (!signs) return false;
    const bool added = images.AddImage(signs, TRUE) >= 0;
    ::DeleteObject(signs);
    return added;
}

void ReplaceBlack(CMFCToolBarImages& images, COLORREF color) {
    impl__MapTo3dColors_CMFCToolBarImages__QEAAHHKK_Z(&images, FALSE, kBlack, color);
}

// Larger pictures get smooth edges. Lists of few colors stay as they are.
void AdaptToDisplay(CMFCToolBarImages& images) {
    const double scale = Display().RibbonImageScale();
    if (scale != 1.0 && Display().Is32BitIcons()) images.SmoothResize(scale);
    if (impl__m_bIsRTL_CMFCToolBarImages__1HA) images.Mirror();
}

// Half of the free space, in whole pixels, rounded away from zero.
int CenterOffset(int available, int needed) {
    const int free = available - needed;
    return (free + (free > 0) - (free < 0)) / 2;
}
} // namespace

// Symbol: ?CleanUp@CMenuImages@@SAXXZ
extern "C" void MS_ABI impl__CleanUp_CMenuImages__SAXXZ() {
    for (const auto& list : kLists) list.images.Clear();
}

// Symbol: ?CreateCopy@CMenuImages@@KAXAEAVCMFCToolBarImages@@K@Z
extern "C" void MS_ABI impl__CreateCopy_CMenuImages__KAXAEAVCMFCToolBarImages__K_Z(CMFCToolBarImages* pImages, unsigned long clr) {
    BlackImages().CopyTo(*pImages);
    ReplaceBlack(*pImages, clr);
}

// Symbol: ?Draw@CMenuImages@@SAXPEAVCDC@@W4IMAGES_IDS@1@AEBVCPoint@@W4IMAGE_STATE@1@AEBVCSize@@@Z
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCPoint__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC* pDC, int id, const CPoint* ptImage, int state, const CSize* sizeImage) {
    if (!pDC || !impl__Initialize_CMenuImages__KAHXZ()) return;
    CMFCToolBarImages& images = ImagesFor(state);
    tagAFXDrawState drawing{};
    if (!images.PrepareDrawImage(drawing, *sizeImage)) return;
    images.Draw(pDC, ptImage->x, ptImage->y, id);
    images.EndDrawImage(drawing);
}

// Symbol: ?Draw@CMenuImages@@SAXPEAVCDC@@W4IMAGES_IDS@1@AEBVCRect@@W4IMAGE_STATE@1@AEBVCSize@@@Z
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC* pDC, int id, const CRect* rectImage, int state, const CSize* sizeImage) {
    CSize size = *sizeImage;
    if (size.cx == 0 && size.cy == 0) impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    const CPoint origin(rectImage->left + CenterOffset(rectImage->Width(), size.cx),
                        rectImage->top + CenterOffset(rectImage->Height(), size.cy));
    impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCPoint__W4IMAGE_STATE_1_AEBVCSize___Z(pDC, id, &origin, state, &size);
}

// Symbol: ?Initialize@CMenuImages@@KAHXZ
extern "C" int MS_ABI impl__Initialize_CMenuImages__KAHXZ() {
    // Setting up the global data empties the lists.
    Display();
    if (BlackImages().IsValid()) return TRUE;
    for (const auto& list : kLists) list.images.Initialize();
    if (!LoadSigns(BlackImages())) return FALSE;
    for (const auto& list : kLists)
        if (&list.images != &BlackImages())
            impl__CreateCopy_CMenuImages__KAXAEAVCMFCToolBarImages__K_Z(&list.images, list.color);
    for (const auto& list : kLists) AdaptToDisplay(list.images);
    return TRUE;
}

// Symbol: ?SetColor@CMenuImages@@SAXW4IMAGE_STATE@1@K@Z
extern "C" void MS_ABI impl__SetColor_CMenuImages__SAXW4IMAGE_STATE_1_K_Z(int state, unsigned long color) {
    if (!impl__Initialize_CMenuImages__KAHXZ()) return;
    CMFCToolBarImages& images = ImagesFor(state);
    if (!LoadSigns(images)) return;
    // Without a color the signs are black in every list.
    if (color != CLR_INVALID) ReplaceBlack(images, color);
    AdaptToDisplay(images);
}

// Symbol: ?Size@CMenuImages@@SA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize* pRet) {
    impl__Initialize_CMenuImages__KAHXZ();
    return new (pRet) CSize(BlackImages().GetImageSize());
}
