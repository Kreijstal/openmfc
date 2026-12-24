// CMFCStatusBar: a status bar whose panes can have icons, animations, colours and progress bars.

#define OPENMFC_APPCORE_IMPL

#include "detail/CMemDCSupport.h"
#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/VirtualCall.h"
#include "featurepack/toolbar/ToolBarGlobals.h"

#include <algorithm>
#include <commctrl.h>
#include <cstdlib>
#include <cwchar>

class CMFCStatusBarPaneInfo {
public:
    RECT rect{};
    UINT nID = 0;
    UINT nStyle = 0;
    int cxText = 0;
    int cxIcon = 0;
    int cyIcon = 0;
    COLORREF clrText = CLR_INVALID;
    COLORREF clrBackground = CLR_INVALID;
    LPCTSTR lpszText = nullptr;
    LPCTSTR lpszToolTip = nullptr;
    HIMAGELIST hImage = nullptr;
    int nFrameCount = 0;
    int nCurrFrame = 0;
    long nProgressCurr = 0;
    long nProgressTotal = -1;
    BOOL bProgressText = FALSE;
    COLORREF clrProgressBar = CLR_INVALID;
    COLORREF clrProgressBarDest = CLR_INVALID;
    COLORREF clrProgressText = CLR_INVALID;
};

extern "C" {
extern unsigned int impl__AFX_WM_CHANGEVISUALMANAGER__3IA;
void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(unsigned int nID);
int MS_ABI impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(
    CString* pThis, HINSTANCE hInst, UINT nID);
int MS_ABI impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(WNDCLASSW* type);
__int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
int MS_ABI impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(CWnd* pThis, CREATESTRUCTW& cs);
LONGLONG MS_ABI impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(const CWnd* pThis, CPoint point, TOOLINFOW* pTI);
void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane* pThis, UINT nType, int cx, int cy);
void MS_ABI impl__OnDestroy_CPane__IEAAXXZ(CPane* pThis);
int MS_ABI impl__AllocElements_CPane__QEAAHHH_Z(CPane* pThis, int nElements, int cbElement);
void MS_ABI impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(const CPane* pThis, RECT* rect, BOOL bHorz);
BOOL MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(CDockingManager*, CBasePane*, BOOL, BOOL, BOOL);

void MS_ABI impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(CMFCStatusBar* pThis, int nIndex);
unsigned int MS_ABI impl__GetPaneStyle_CMFCStatusBar__QEBAIH_Z(const CMFCStatusBar* pThis, int nIndex);
void MS_ABI impl__SetPaneStyle_CMFCStatusBar__QEAAXHI_Z(CMFCStatusBar* pThis, int nIndex, unsigned int nStyle);
void MS_ABI impl__SetPaneWidth_CMFCStatusBar__QEAAXHH_Z(CMFCStatusBar* pThis, int nIndex, int cx);
int MS_ABI impl__CommandToIndex_CMFCStatusBar__QEBAHI_Z(const CMFCStatusBar* pThis, unsigned int nIDFind);
int MS_ABI impl__GetPaneWidth_CMFCStatusBar__QEBAHH_Z(const CMFCStatusBar* pThis, int nIndex);
void* MS_ABI impl__HitTest_CMFCStatusBar__IEBAPEAVCMFCStatusBarPaneInfo__VCPoint___Z( const CMFCStatusBar* pThis, long long ptPacked);
HFONT MS_ABI impl__GetCurrentFont_CMFCStatusBar__IEBAPEAUHFONT____XZ(const CMFCStatusBar* pThis);
int MS_ABI impl__CreateEx_CMFCStatusBar__QEAAHPEAVCWnd__KKI_Z( CMFCStatusBar* pThis, CWnd* pParentWnd, unsigned long dwCtrlStyle, unsigned long dwStyle, unsigned int nID);
}

namespace {

using openmfc::detail::toolbar::Global;

// Pane styles of afxext.h
constexpr UINT SBPS_NOBORDERS = 0x0100;
constexpr UINT SBPS_POPOUT = 0x0200;
constexpr UINT SBPS_DISABLED = 0x04000000;
constexpr UINT SBPS_STRETCH = 0x08000000;

// A pane is this much wider than its content.
constexpr int kPaneMargins = 4;
constexpr int kIconGap = 4;
constexpr int kMaxExtent = 32767;

CMFCStatusBarPaneInfo* PanePtr(const CMFCStatusBar* bar, int index) {
    if (index < 0 || index >= bar->m_nCount) return nullptr;
    return static_cast<CMFCStatusBarPaneInfo*>(bar->m_pData) + index;
}

CPoint UnpackPoint(long long packed) {
    return CPoint(static_cast<int>(packed), static_cast<int>(packed >> 32));
}

LPCWSTR TextOf(LPCWSTR text) { return text ? text : L""; }

// Replaces a string of a pane; an empty one is stored as none.
void ReplaceText(LPCTSTR& stored, LPCWSTR text) {
    LPWSTR copy = nullptr;
    if (text && *text && !(copy = ::_wcsdup(text))) impl__AfxThrowMemoryException__YAXXZ();
    std::free(const_cast<LPWSTR>(stored));
    stored = copy;
}

void ReleaseImage(CMFCStatusBar* bar, CMFCStatusBarPaneInfo& pane) {
    if (pane.nFrameCount > 0 && bar->m_hWnd) ::KillTimer(bar->m_hWnd, pane.nID);
    if (pane.hImage) ::ImageList_Destroy(pane.hImage);
    pane.hImage = nullptr;
    pane.nFrameCount = pane.nCurrFrame = 0;
}

void ReleasePane(CMFCStatusBar* bar, CMFCStatusBarPaneInfo& pane) {
    ReleaseImage(bar, pane);
    ReplaceText(pane.lpszText, nullptr);
    ReplaceText(pane.lpszToolTip, nullptr);
}

// The program sees through SetPaneText how the text of its panes goes away.
void ReleasePanes(CMFCStatusBar* bar) {
    for (int i = 0; i < bar->m_nCount; ++i) {
        bar->SetPaneText(i, nullptr, FALSE);
        if (auto* pane = PanePtr(bar, i)) ReleasePane(bar, *pane);
    }
}

CRect InsideRect(const CMFCStatusBar* bar) {
    CRect rect(0, 0, 0, 0);
    ::GetClientRect(bar->m_hWnd, rect);
    impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(bar, rect, TRUE);
    return rect;
}

// What has to be painted again when the content of a pane changes: not its border, if it has one
CRect ContentRect(const CMFCStatusBarPaneInfo& pane) {
    CRect rect(pane.rect);
    if (pane.nStyle & SBPS_NOBORDERS) --rect.top;
    else rect.DeflateRect(1, 1);
    return rect;
}

void Redraw(CMFCStatusBar* bar, const RECT* rect, BOOL erase) {
    if (!bar->m_hWnd) return;
    ::InvalidateRect(bar->m_hWnd, rect, erase);
    ::UpdateWindow(bar->m_hWnd);
}

void LayoutAgain(CMFCStatusBar* bar) {
    bar->RecalcLayout();
    Redraw(bar, nullptr, TRUE);
}

// What a picture takes of the width of a pane that has text too
int IconRoom(const CMFCStatusBarPaneInfo& pane) { return pane.cxIcon > 0 ? pane.cxIcon + kIconGap : 0; }

int PaneWidth(const CMFCStatusBarPaneInfo& pane) {
    return kPaneMargins + (pane.cxText > 0 ? pane.cxText + IconRoom(pane) : pane.cxText + pane.cxIcon);
}

// Measures and draws with the font of the bar.
class ScreenFont {
public:
    explicit ScreenFont(HFONT font) : dc_(::GetDC(nullptr)), old_(::SelectObject(dc_, font)) {}
    ~ScreenFont() {
        ::SelectObject(dc_, old_);
        ::ReleaseDC(nullptr, dc_);
    }
    ScreenFont(const ScreenFont&) = delete;
    ScreenFont& operator=(const ScreenFont&) = delete;
    int Width(const CString& text) const {
        SIZE size{};
        ::GetTextExtentPoint32W(dc_, text, text.GetLength(), &size);
        return size.cx;
    }
    int Height() const {
        TEXTMETRICW metrics{};
        ::GetTextMetricsW(dc_, &metrics);
        return metrics.tmHeight;
    }

private:
    HDC dc_;
    HGDIOBJ old_;
};

// Draws through a buffer unless the program switched CMemDC off.
class PaintBuffer {
public:
    PaintBuffer(CDC* target, CWnd* window) : target_(target) {
        impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(&buffer_, target, window);
        if (buffer_.m_bMemDC) memory_.Attach(buffer_.m_dcMem.m_hDC);
    }
    ~PaintBuffer() {
        memory_.Detach();
        impl___1CMemDC__UEAA_XZ(&buffer_);
    }
    PaintBuffer(const PaintBuffer&) = delete;
    PaintBuffer& operator=(const PaintBuffer&) = delete;
    CDC* Target() { return buffer_.m_bMemDC ? &memory_ : target_; }

private:
    openmfc::detail::cmemdc::S_Cmemdc buffer_{};
    CDC memory_;
    CDC* target_;
};

// The size of the picture; a monochrome icon has its two masks in one bitmap.
CSize IconSize(HICON icon) {
    CSize size(0, 0);
    ICONINFO info{};
    if (!::GetIconInfo(icon, &info)) return size;
    BITMAP bitmap{};
    if (::GetObjectW(info.hbmColor ? info.hbmColor : info.hbmMask, sizeof bitmap, &bitmap))
        size = CSize(bitmap.bmWidth, info.hbmColor ? bitmap.bmHeight : bitmap.bmHeight / 2);
    if (info.hbmColor) ::DeleteObject(info.hbmColor);
    if (info.hbmMask) ::DeleteObject(info.hbmMask);
    return size;
}

// Pictures are drawn with their mask only, so the list has the format of the screen and no alpha channel.
HIMAGELIST CreateImages(CSize size, int count) {
    if (size.cx <= 0 || size.cy <= 0) return nullptr;
    return ::ImageList_Create(size.cx, size.cy, ILC_COLORDDB | ILC_MASK, count, 0);
}

// A bitmap with a palette would lose its transparent colour in the image list, so the list gets a copy for the screen.
void AddBitmap(HIMAGELIST images, HBITMAP bitmap, CSize size, COLORREF transparent) {
    const HDC screen = ::GetDC(nullptr);
    const HDC from = ::CreateCompatibleDC(screen);
    const HDC to = ::CreateCompatibleDC(screen);
    const HBITMAP copy = ::CreateCompatibleBitmap(screen, size.cx, size.cy);
    const HGDIOBJ oldFrom = ::SelectObject(from, bitmap);
    const HGDIOBJ oldTo = ::SelectObject(to, copy);
    ::BitBlt(to, 0, 0, size.cx, size.cy, from, 0, 0, SRCCOPY);
    ::SelectObject(from, oldFrom);
    ::SelectObject(to, oldTo);
    ::ImageList_AddMasked(images, copy, transparent);
    ::DeleteObject(copy);
    ::DeleteDC(to);
    ::DeleteDC(from);
    ::ReleaseDC(nullptr, screen);
}

// Gives the pane a picture that is not animated. The pane keeps its width when it loses the picture.
template<class AddPicture>
void SetPicture(CMFCStatusBar* bar, int index, bool given, CSize size, BOOL update, AddPicture add) {
    auto* pane = PanePtr(bar, index);
    if (!pane) return;
    ReleaseImage(bar, *pane);
    if (given) {
        pane->cxIcon = size.cx;
        pane->cyIcon = size.cy;
        pane->hImage = CreateImages(size, 1);
        if (pane->hImage) add(pane->hImage);
        bar->RecalcLayout();
    }
    if (update) impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(bar, index);
}

LPCWSTR RegisterStatusBarClass() {
    static WCHAR name[96];
    const HINSTANCE instance = AfxGetInstanceHandle();
    const HCURSOR cursor = ::LoadCursorW(nullptr, IDC_ARROW);
    const HBRUSH background = reinterpret_cast<HBRUSH>(static_cast<INT_PTR>(COLOR_BTNFACE + 1));
    const auto number = [](const void* handle) { return static_cast<UINT>(reinterpret_cast<UINT_PTR>(handle)); };
    std::swprintf(name, std::size(name), L"Afx:StatusBar:%x:%x:%x:%x", number(instance), CS_DBLCLKS, number(cursor), number(background));
    WNDCLASSW description{};
    if (::GetClassInfoW(instance, name, &description)) return name;
    description = {};
    description.style = CS_DBLCLKS;
    description.lpfnWndProc = ::DefWindowProcW;
    description.hInstance = instance;
    description.hCursor = cursor;
    description.hbrBackground = background;
    description.lpszClassName = name;
    if (!impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(&description)) AfxThrowResourceException();
    return name;
}

// State of the command of one pane
class PaneCmdUI final : public CCmdUI {
public:
    void Enable(BOOL enable) override {
        m_bEnableChanged = TRUE;
        Change(SBPS_DISABLED, !enable);
    }
    void SetCheck(int check) override { Change(SBPS_POPOUT, check != 0); }
    void SetRadio(BOOL on) override { SetCheck(on ? 1 : 0); }
    void SetText(const wchar_t* text) override { Bar()->SetPaneText(static_cast<int>(m_nIndex), text, TRUE); }

private:
    CMFCStatusBar* Bar() const { return static_cast<CMFCStatusBar*>(m_pOther); }
    void Change(UINT flag, bool on) {
        const int index = static_cast<int>(m_nIndex);
        const UINT style = impl__GetPaneStyle_CMFCStatusBar__QEBAIH_Z(Bar(), index);
        impl__SetPaneStyle_CMFCStatusBar__QEAAXHI_Z(Bar(), index, on ? style | flag : style & ~flag);
    }
};

}  // namespace

CMFCStatusBar::CMFCStatusBar()
    : m_hFont(nullptr), m_cxSizeBox(0), m_rectSizeBox(0, 0, 0, 0),
      m_bPaneDoubleClick(FALSE), m_bDrawExtendedArea(FALSE) {
    m_cxLeftBorder = 4;
    m_cyTopBorder = 2;
    m_cxRightBorder = m_cyBottomBorder = 0;
    m_cxDefaultGap = 2;
}

CMFCStatusBar::~CMFCStatusBar() {
    for (int i = 0; i < m_nCount; ++i) ReleasePane(this, *PanePtr(this, i));
    impl__AllocElements_CPane__QEAAHHH_Z(this, 0, 0);
}

// Symbol: ?SetPaneText@CMFCStatusBar@@UEAAHHPEB_WH@Z
extern "C" int MS_ABI impl__SetPaneText_CMFCStatusBar__UEAAHHPEB_WH_Z(
    CMFCStatusBar* pThis, int nIndex, const wchar_t* lpszNewText, int bUpdate) {
    auto* pane = PanePtr(pThis, nIndex);
    if (!pane) return FALSE;
    if (std::wcscmp(TextOf(pane->lpszText), TextOf(lpszNewText)) == 0) return TRUE;
    ReplaceText(pane->lpszText, lpszNewText);
    if (bUpdate) impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(pThis, nIndex);
    return TRUE;
}
// Symbol: ?GetPaneText@CMFCStatusBar@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" CString* MS_ABI impl__GetPaneText_CMFCStatusBar__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const CMFCStatusBar* pThis, CString* __ret, int nIndex) {
    const auto* pane = PanePtr(pThis, nIndex);
    return new(__ret) CString(pane ? TextOf(pane->lpszText) : L"");
}
// Symbol: ?GetPaneText@CMFCStatusBar@@QEBAXHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetPaneText_CMFCStatusBar__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CMFCStatusBar* pThis, int nIndex, CString* rString) {
    if (const auto* pane = PanePtr(pThis, nIndex)) *rString = TextOf(pane->lpszText);
}
// Symbol: ?EnablePaneProgressBar@CMFCStatusBar@@QEAAXHJHKKK@Z
extern "C" void MS_ABI impl__EnablePaneProgressBar_CMFCStatusBar__QEAAXHJHKKK_Z(
    CMFCStatusBar* pThis, int nIndex, long nTotal, int bDisplayText,
    unsigned long clrBar, unsigned long clrProgressBarDest, unsigned long clrProgressText) {
    auto* pane = PanePtr(pThis, nIndex);
    if (!pane) return;
    pane->nProgressTotal = nTotal;
    pane->nProgressCurr = 0;
    pane->clrProgressBar = clrBar;
    pane->clrProgressBarDest = clrProgressBarDest;
    pane->clrProgressText = clrProgressText;
    // A gradient has no text.
    pane->bProgressText = clrProgressBarDest == CLR_INVALID ? bDisplayText : FALSE;
    impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(pThis, nIndex);
}
// Symbol: ?GetPaneProgress@CMFCStatusBar@@QEBAJH@Z
extern "C" long MS_ABI impl__GetPaneProgress_CMFCStatusBar__QEBAJH_Z(
    const CMFCStatusBar* pThis, int nIndex) {
    const auto* pane = PanePtr(pThis, nIndex);
    return pane ? pane->nProgressCurr : -1;
}
// Symbol: ?SetPaneProgress@CMFCStatusBar@@QEAAXHJH@Z
extern "C" void MS_ABI impl__SetPaneProgress_CMFCStatusBar__QEAAXHJH_Z(
    CMFCStatusBar* pThis, int nIndex, long nCurr, int bUpdate) {
    auto* pane = PanePtr(pThis, nIndex);
    if (!pane) return;
    const long progress = std::min(std::max(nCurr, 0L), pane->nProgressTotal);
    if (pane->nProgressCurr == progress) return;
    pane->nProgressCurr = progress;
    if (bUpdate) impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(pThis, nIndex);
}
// Symbol: ?CalcFixedLayout@CMFCStatusBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCStatusBar__UEAA_AVCSize__HH_Z(
    CMFCStatusBar* pThis, CSize* pRet, int /*bStretch*/, int bHorz) {
    CRect borders(0, 0, 0, 0);
    impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(pThis, borders, bHorz);
    int height = ScreenFont(impl__GetCurrentFont_CMFCStatusBar__IEBAPEAUHFONT____XZ(pThis)).Height();
    for (int i = 0; i < pThis->m_nCount; ++i) height = std::max(height, PanePtr(pThis, i)->cyIcon);
    return new(pRet) CSize(kMaxExtent, height + kPaneMargins - borders.Height());
}

// Symbol: ?CommandToIndex@CMFCStatusBar@@QEBAHI@Z
extern "C" int MS_ABI impl__CommandToIndex_CMFCStatusBar__QEBAHI_Z(const CMFCStatusBar* pThis, unsigned int nIDFind) {
    for (int i = 0; i < pThis->m_nCount; ++i)
        if (PanePtr(pThis, i)->nID == nIDFind) return i;
    return -1;
}

// Symbol: ?Create@CMFCStatusBar@@QEAAHPEAVCWnd@@KI@Z
extern "C" int MS_ABI impl__Create_CMFCStatusBar__QEAAHPEAVCWnd__KI_Z(
    CMFCStatusBar* pThis, CWnd* pParentWnd, unsigned long dwStyle, unsigned int nID) {
    return impl__CreateEx_CMFCStatusBar__QEAAHPEAVCWnd__KKI_Z(pThis, pParentWnd, 0, dwStyle, nID);
}

// Symbol: ?CreateEx@CMFCStatusBar@@QEAAHPEAVCWnd@@KKI@Z
extern "C" int MS_ABI impl__CreateEx_CMFCStatusBar__QEAAHPEAVCWnd__KKI_Z(
    CMFCStatusBar* pThis, CWnd* pParentWnd, unsigned long dwCtrlStyle, unsigned long dwStyle, unsigned int nID) {
    // Only the frames of the feature pack have a place for the bar.
    auto* manager = openmfc::detail::mfccore::DockingManagerForFrame(pParentWnd);
    if (!pParentWnd || !manager) AfxThrowInvalidArgException();
    pThis->m_dwStyle = dwStyle & CBRS_ALL;
    dwStyle |= WS_CHILD | WS_CLIPSIBLINGS;
    if (pParentWnd->m_hWnd && (::GetWindowLongW(pParentWnd->m_hWnd, GWL_STYLE) & WS_THICKFRAME)) dwStyle |= SBARS_SIZEGRIP;
    const RECT rect{};
    if (!pThis->CWnd::Create(RegisterStatusBarClass(), nullptr, dwStyle, rect, pParentWnd, nID, nullptr)) return FALSE;
    impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(manager, pThis, TRUE, FALSE, FALSE);
    return TRUE;
}

// Symbol: ?DoPaint@CMFCStatusBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCStatusBar__MEAAXPEAVCDC___Z(CMFCStatusBar* pThis, CDC* pDC) {
    if (!pDC) AfxThrowInvalidArgException();
    PaintBuffer buffer(pDC, pThis);
    CDC* target = buffer.Target();
    CRect clip(0, 0, 0, 0), client(0, 0, 0, 0);
    target->GetClipBox(clip);
    ::GetClientRect(pThis->m_hWnd, client);
    auto* manager = CMFCVisualManager::GetInstance();
    manager->OnFillBarBackground(target, pThis, client, clip, FALSE);

    const HDC dc = target->GetSafeHdc();
    const HGDIOBJ oldFont = ::SelectObject(dc, impl__GetCurrentFont_CMFCStatusBar__IEBAPEAUHFONT____XZ(pThis));
    ::SetBkMode(dc, TRANSPARENT);
    for (int i = 0; i < pThis->m_nCount; ++i) pThis->OnDrawPane(target, PanePtr(pThis, i));
    ::SelectObject(dc, oldFont);
    if (!pThis->m_rectSizeBox.IsRectEmpty()) manager->OnDrawStatusBarSizeBox(target, pThis, pThis->m_rectSizeBox);
}

// Symbol: ?EnablePaneDoubleClick@CMFCStatusBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnablePaneDoubleClick_CMFCStatusBar__QEAAXH_Z(CMFCStatusBar* pThis, int bEnable) {
    pThis->m_bPaneDoubleClick = bEnable;
}

// Symbol: ?GetCurrentFont@CMFCStatusBar@@IEBAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__GetCurrentFont_CMFCStatusBar__IEBAPEAUHFONT____XZ(const CMFCStatusBar* pThis) {
    return pThis->m_hFont ? pThis->m_hFont : static_cast<HFONT>(Global().fontRegular.m_hObject);
}

// Symbol: ?GetExtendedArea@CMFCStatusBar@@UEBAHAEAVCRect@@@Z
extern "C" int MS_ABI impl__GetExtendedArea_CMFCStatusBar__UEBAHAEAVCRect___Z(const CMFCStatusBar* pThis, CRect* rect) {
    if (!pThis->m_bDrawExtendedArea) return FALSE;
    for (int i = pThis->m_nCount - 1; i >= 0; --i) {
        const auto& pane = *PanePtr(pThis, i);
        if (!(pane.nStyle & SBPS_STRETCH)) continue;
        // The area starts behind the last pane that stretches.
        rect->SetRectEmpty();
        ::GetClientRect(pThis->m_hWnd, *rect);
        rect->left = pane.rect.right;
        return TRUE;
    }
    return FALSE;
}

// Symbol: ?GetItemID@CMFCStatusBar@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetItemID_CMFCStatusBar__QEBAIH_Z(const CMFCStatusBar* pThis, int nIndex) {
    const auto* pane = PanePtr(pThis, nIndex);
    return pane ? pane->nID : 0;
}

// Symbol: ?GetItemRect@CMFCStatusBar@@QEBAXHPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetItemRect_CMFCStatusBar__QEBAXHPEAUtagRECT___Z(const CMFCStatusBar* pThis, int nIndex, RECT* lpRect) {
    if (!lpRect) AfxThrowInvalidArgException();
    if (const auto* pane = PanePtr(pThis, nIndex)) *lpRect = pane->rect;
}

// Symbol: ?GetPaneInfo@CMFCStatusBar@@QEBAXHAEAI0AEAH@Z
extern "C" void MS_ABI impl__GetPaneInfo_CMFCStatusBar__QEBAXHAEAI0AEAH_Z(
    const CMFCStatusBar* pThis, int nIndex, unsigned int* pnID, unsigned int* pnStyle, int* pcxWidth) {
    const auto* pane = PanePtr(pThis, nIndex);
    if (!pane) return;
    *pnID = pane->nID;
    *pnStyle = pane->nStyle;
    *pcxWidth = pane->rect.right - pane->rect.left;
}

// Symbol: ?GetPaneStyle@CMFCStatusBar@@QEBAIH@Z
extern "C" unsigned int MS_ABI impl__GetPaneStyle_CMFCStatusBar__QEBAIH_Z(const CMFCStatusBar* pThis, int nIndex) {
    const auto* pane = PanePtr(pThis, nIndex);
    return pane ? pane->nStyle : 0;
}

// Symbol: ?GetPaneWidth@CMFCStatusBar@@QEBAHH@Z
extern "C" int MS_ABI impl__GetPaneWidth_CMFCStatusBar__QEBAHH_Z(const CMFCStatusBar* pThis, int nIndex) {
    const auto* pane = PanePtr(pThis, nIndex);
    return pane ? pane->rect.right - pane->rect.left : 0;
}

// Symbol: ?GetTipText@CMFCStatusBar@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" CString* MS_ABI impl__GetTipText_CMFCStatusBar__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const CMFCStatusBar* pThis, CString* __ret, int nIndex) {
    const auto* pane = PanePtr(pThis, nIndex);
    return new(__ret) CString(pane ? TextOf(pane->lpszToolTip) : L"");
}

// Symbol: ?HitTest@CMFCStatusBar@@IEBAPEAVCMFCStatusBarPaneInfo@@VCPoint@@@Z
extern "C" void* MS_ABI impl__HitTest_CMFCStatusBar__IEBAPEAVCMFCStatusBarPaneInfo__VCPoint___Z(
    const CMFCStatusBar* pThis, long long ptPacked) {
    const CPoint point = UnpackPoint(ptPacked);
    for (int i = 0; i < pThis->m_nCount; ++i)
        if (auto* pane = PanePtr(pThis, i); ::PtInRect(&pane->rect, point)) return pane;
    return nullptr;
}

// Symbol: ?InvalidatePaneContent@CMFCStatusBar@@QEAAXH@Z
extern "C" void MS_ABI impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(CMFCStatusBar* pThis, int nIndex) {
    if (const auto* pane = PanePtr(pThis, nIndex)) Redraw(pThis, ContentRect(*pane), FALSE);
}

// Symbol: ?OnCreate@CMFCStatusBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCStatusBar__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCStatusBar* pThis, CREATESTRUCTW* /*lpCreateStruct*/) {
    if (impl__Default_CWnd__IEAA_JXZ(pThis) == -1) return -1;
    pThis->EnableToolTips(TRUE);
    return 0;
}

// Symbol: ?OnDestroy@CMFCStatusBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCStatusBar__IEAAXXZ(CMFCStatusBar* pThis) {
    ReleasePanes(pThis);
    impl__OnDestroy_CPane__IEAAXXZ(pThis);
}

// Symbol: ?OnDrawPane@CMFCStatusBar@@MEAAXPEAVCDC@@PEAVCMFCStatusBarPaneInfo@@@Z
extern "C" void MS_ABI impl__OnDrawPane_CMFCStatusBar__MEAAXPEAVCDC__PEAVCMFCStatusBarPaneInfo___Z(
    CMFCStatusBar* pThis, CDC* pDC, void* pPaneRaw) {
    const auto* pane = static_cast<const CMFCStatusBarPaneInfo*>(pPaneRaw);
    if (!pane) AfxThrowInvalidArgException();
    CRect rect(pane->rect);
    if (rect.IsRectEmpty()) return;
    if (!pDC) AfxThrowInvalidArgException();
    if (!pDC->RectVisible(rect)) return;

    const HDC dc = pDC->GetSafeHdc();
    if (pane->clrBackground != CLR_INVALID) {
        const HBRUSH brush = ::CreateSolidBrush(pane->clrBackground);
        ::FillRect(dc, rect, brush);
        ::DeleteObject(brush);
    }
    auto* manager = CMFCVisualManager::GetInstance();
    manager->OnDrawStatusBarPaneBorder(pDC, pThis, rect, pane->nID, pane->nStyle);
    if (!(pane->nStyle & SBPS_NOBORDERS)) rect.DeflateRect(2, 1);

    if (pane->hImage) {
        const int top = rect.top + std::max(0, (rect.Height() - pane->cyIcon) / 2);
        ::ImageList_Draw(pane->hImage, pane->nCurrFrame, dc, rect.left, top, ILD_NORMAL);
    }
    rect.left += IconRoom(*pane);

    if (pane->nProgressTotal > 0) {
        rect.DeflateRect(1, 1);
        const COLORREF bar = pane->clrProgressBar == CLR_INVALID ? Global().clrHilite : pane->clrProgressBar;
        manager->OnDrawStatusBarProgress(pDC, pThis, rect, pane->nProgressTotal, pane->nProgressCurr, bar,
                                         pane->clrProgressBarDest, pane->clrProgressText, pane->bProgressText);
        return;
    }
    if (!pane->lpszText || pane->cxText <= 0) return;
    const COLORREF color = manager->GetStatusBarPaneTextColor(pThis, static_cast<CMFCStatusBarPaneInfo*>(pPaneRaw));
    const COLORREF old = pDC->SetTextColor(color);
    pDC->DrawText(pane->lpszText, static_cast<int>(std::wcslen(pane->lpszText)), rect, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    pDC->SetTextColor(old);
}

// Symbol: ?OnGetFont@CMFCStatusBar@@IEAAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__OnGetFont_CMFCStatusBar__IEAAPEAUHFONT____XZ(CMFCStatusBar* pThis) {
    return impl__GetCurrentFont_CMFCStatusBar__IEBAPEAUHFONT____XZ(pThis);
}

// Symbol: ?OnGetText@CMFCStatusBar@@IEAAHHPEA_W@Z
extern "C" int MS_ABI impl__OnGetText_CMFCStatusBar__IEAAHHPEA_W_Z(CMFCStatusBar* pThis, int nMaxChars, wchar_t* lpszDest) {
    if (nMaxChars <= 0 || !lpszDest) return 0;
    const auto* pane = PanePtr(pThis, impl__CommandToIndex_CMFCStatusBar__QEBAHI_Z(pThis, 0));
    const LPCWSTR text = pane ? TextOf(pane->lpszText) : L"";
    const int length = std::min(static_cast<int>(std::wcslen(text)), nMaxChars - 1);
    std::wmemcpy(lpszDest, text, length);
    lpszDest[length] = L'\0';
    // The result counts the end of the string.
    return length + 1;
}

// Symbol: ?OnGetTextLength@CMFCStatusBar@@IEAAIXZ
extern "C" unsigned int MS_ABI impl__OnGetTextLength_CMFCStatusBar__IEAAIXZ(CMFCStatusBar* pThis) {
    const auto* pane = PanePtr(pThis, impl__CommandToIndex_CMFCStatusBar__QEBAHI_Z(pThis, 0));
    return pane ? static_cast<unsigned int>(std::wcslen(TextOf(pane->lpszText))) : 0;
}

// Symbol: ?OnLButtonDblClk@CMFCStatusBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCStatusBar__IEAAXIVCPoint___Z(CMFCStatusBar* pThis, unsigned int /*nFlags*/, long long ptPacked) {
    if (!pThis->m_bPaneDoubleClick) return;
    const auto* pane = static_cast<const CMFCStatusBarPaneInfo*>(impl__HitTest_CMFCStatusBar__IEBAPEAVCMFCStatusBarPaneInfo__VCPoint___Z(pThis, ptPacked));
    if (!pane) return;
    const HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd);
    ::PostMessageW(owner, WM_COMMAND, pane->nID, 0);
}

// Symbol: ?OnNcHitTest@CMFCStatusBar@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMFCStatusBar__IEAA_JVCPoint___Z(CMFCStatusBar* pThis, long long ptPacked) {
    // The frame can be sized at the end of the bar, wherever the size box is drawn.
    CRect rect = InsideRect(pThis);
    rect.left = std::max(rect.right - rect.Height(), rect.right - pThis->m_cxSizeBox + 1);
    ::MapWindowPoints(pThis->m_hWnd, nullptr, reinterpret_cast<POINT*>(static_cast<RECT*>(rect)), 2);
    if (rect.PtInRect(UnpackPoint(ptPacked)))
        return ::GetWindowLongW(pThis->m_hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL ? HTBOTTOMLEFT : HTBOTTOMRIGHT;
    return impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnSetFont@CMFCStatusBar@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCStatusBar__IEAAXPEAVCFont__H_Z(CMFCStatusBar* pThis, CFont* pFont, int bRedraw) {
    pThis->m_hFont = pFont ? static_cast<HFONT>(pFont->m_hObject) : nullptr;
    pThis->RecalcLayout();
    if (bRedraw) Redraw(pThis, nullptr, TRUE);
}

// Symbol: ?OnSetText@CMFCStatusBar@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CMFCStatusBar__IEAAHPEB_W_Z(CMFCStatusBar* pThis, const wchar_t* lpszText) {
    const int index = impl__CommandToIndex_CMFCStatusBar__QEBAHI_Z(pThis, 0);
    return index >= 0 && pThis->SetPaneText(index, lpszText, TRUE) ? 0 : -1;
}

// Symbol: ?OnSettingChange@CMFCStatusBar@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CMFCStatusBar__IEAAXIPEB_W_Z(CMFCStatusBar* pThis, unsigned int /*uFlags*/, const wchar_t* /*lpszSection*/) {
    pThis->RecalcLayout();
}

// Symbol: ?OnShowWindow@CMFCStatusBar@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_CMFCStatusBar__IEAAXHI_Z(CMFCStatusBar* pThis, int /*bShow*/, unsigned int /*nStatus*/) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (CFrameWnd* frame = pThis->GetParentFrame()) ::PostMessageW(frame->m_hWnd, impl__AFX_WM_CHANGEVISUALMANAGER__3IA, 0, 0);
}

// Symbol: ?OnSize@CMFCStatusBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCStatusBar__IEAAXIHH_Z(CMFCStatusBar* pThis, unsigned int nType, int cx, int cy) {
    impl__OnSize_CBasePane__IEAAXIHH_Z(pThis, nType, cx, cy);
    LayoutAgain(pThis);
}

// Symbol: ?OnStyleChanged@CMFCStatusBar@@IEAAXHPEAUtagSTYLESTRUCT@@@Z
extern "C" void MS_ABI impl__OnStyleChanged_CMFCStatusBar__IEAAXHPEAUtagSTYLESTRUCT___Z(CMFCStatusBar* pThis, int /*nStyleType*/, STYLESTRUCT* lpStyleStruct) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (lpStyleStruct->styleNew & ~lpStyleStruct->styleOld & SBARS_SIZEGRIP) pThis->RecalcLayout();
}

// Symbol: ?OnSysCommand@CMFCStatusBar@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CMFCStatusBar__IEAAXI_J_Z(CMFCStatusBar* pThis, unsigned int nID, __int64 lParam) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnTimer@CMFCStatusBar@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCStatusBar__IEAAX_K_Z(CMFCStatusBar* pThis, unsigned __int64 nIDEvent) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
    auto* pane = PanePtr(pThis, impl__CommandToIndex_CMFCStatusBar__QEBAHI_Z(pThis, static_cast<UINT>(nIDEvent)));
    if (!pane) return;
    if (++pane->nCurrFrame >= pane->nFrameCount) pane->nCurrFrame = 0;
    CRect rect = ContentRect(*pane);
    rect.right = rect.left + pane->cxIcon;
    Redraw(pThis, rect, FALSE);
}

// Symbol: ?OnToolHitTest@CMFCStatusBar@@MEBA_JVCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" __int64 MS_ABI impl__OnToolHitTest_CMFCStatusBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const CMFCStatusBar* pThis, long long ptPacked, TOOLINFOW* pTI) {
    const LONGLONG child = impl__OnToolHitTest_CWnd__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(pThis, UnpackPoint(ptPacked), pTI);
    if (child != -1) return child;
    const auto* pane = static_cast<const CMFCStatusBarPaneInfo*>(impl__HitTest_CMFCStatusBar__IEBAPEAVCMFCStatusBarPaneInfo__VCPoint___Z(pThis, ptPacked));
    if (!pane || !pane->lpszToolTip) return -1;
    if (pTI) {
        pTI->uId = 0;
        pTI->hwnd = pThis->m_hWnd;
        pTI->rect = pane->rect;
        pTI->lpszText = ::_wcsdup(pane->lpszToolTip);
        if (!pTI->lpszText) impl__AfxThrowMemoryException__YAXXZ();
    }
    return pane->nID;
}

// Symbol: ?OnUpdateCmdUI@CMFCStatusBar@@MEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCStatusBar__MEAAXPEAVCFrameWnd__H_Z(CMFCStatusBar* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    PaneCmdUI state;
    state.m_pOther = pThis;
    state.m_nIndexMax = pThis->m_nCount;
    for (state.m_nIndex = 0; state.m_nIndex < state.m_nIndexMax; ++state.m_nIndex) {
        const auto* pane = PanePtr(pThis, static_cast<int>(state.m_nIndex));
        if (!pane) break;
        state.m_nID = pane->nID;
        state.DoUpdate(pTarget, bDisableIfNoHndler);
    }
    pThis->UpdateDialogControls(pTarget, bDisableIfNoHndler);
}

// Symbol: ?PreCreateWindow@CMFCStatusBar@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMFCStatusBar__UEAAHAEAUtagCREATESTRUCTW___Z(CMFCStatusBar* pThis, CREATESTRUCTW* cs) {
    if (!impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(pThis, *cs)) return FALSE;
    // The usual bar at the bottom needs no border of its own.
    if ((pThis->m_dwStyle & (CBRS_ALIGN_ANY | CBRS_BORDER_ANY)) == CBRS_BOTTOM) pThis->m_dwStyle &= ~(CBRS_BORDER_ANY | CBRS_BORDER_3D);
    return TRUE;
}

// Symbol: ?RecalcLayout@CMFCStatusBar@@MEAAXXZ
extern "C" void MS_ABI impl__RecalcLayout_CMFCStatusBar__MEAAXXZ(CMFCStatusBar* pThis) {
    if (!pThis->m_hWnd) AfxThrowInvalidArgException();
    const CRect inside = InsideRect(pThis);
    CRect& box = pThis->m_rectSizeBox;
    box.SetRectEmpty();
    pThis->m_cxSizeBox = 0;
    const CFrameWnd* frame = pThis->GetParentFrame();
    const bool zoomed = frame && ::IsZoomed(frame->m_hWnd);
    if (!zoomed && (::GetWindowLongW(pThis->m_hWnd, GWL_STYLE) & SBARS_SIZEGRIP)) {
        pThis->m_cxSizeBox = std::min(inside.Height(), ::GetSystemMetrics(SM_CXVSCROLL) + 1);
        if (pThis->m_cxSizeBox) box.SetRect(inside.right - pThis->m_cxSizeBox, inside.top, inside.right, inside.bottom);
    }

    // The first pane with the style takes the free room.
    int room = inside.Width() - pThis->m_cxSizeBox;
    int stretched = -1;
    for (int i = 0; i < pThis->m_nCount; ++i) {
        const auto& pane = *PanePtr(pThis, i);
        room -= PaneWidth(pane) + (i ? pThis->m_cxDefaultGap : 0);
        if (stretched < 0 && (pane.nStyle & SBPS_STRETCH)) stretched = i;
    }

    // Panes behind the end are not shown, and the size box follows the last one.
    const int limit = pThis->m_cxSizeBox ? box.left : inside.right + pThis->m_cxRightBorder + 1;
    const CMFCStatusBarPaneInfo* last = nullptr;
    int left = inside.left;
    for (int i = 0; i < pThis->m_nCount; ++i) {
        auto& pane = *PanePtr(pThis, i);
        const int right = left + PaneWidth(pane) + (i == stretched ? std::max(room, 0) : 0);
        ::SetRectEmpty(&pane.rect);
        if (left < limit) {
            ::SetRect(&pane.rect, left, inside.top, std::min(right, limit), inside.bottom);
            last = &pane;
        }
        left = right + pThis->m_cxDefaultGap;
    }
    if (pThis->m_cxSizeBox && last) box.OffsetRect(last->rect.right - box.left, 0);
}

// Symbol: ?SetIndicators@CMFCStatusBar@@QEAAHPEBIH@Z
extern "C" int MS_ABI impl__SetIndicators_CMFCStatusBar__QEAAHPEBIH_Z(CMFCStatusBar* pThis, const unsigned int* lpIDArray, int nIDCount) {
    ReleasePanes(pThis);
    if (!impl__AllocElements_CPane__QEAAHHH_Z(pThis, nIDCount, sizeof(CMFCStatusBarPaneInfo))) return FALSE;
    BOOL result = TRUE;
    if (lpIDArray) {
        const ScreenFont font(impl__GetCurrentFont_CMFCStatusBar__IEBAPEAUHFONT____XZ(pThis));
        for (int i = 0; result && i < pThis->m_nCount; ++i) {
            auto& pane = *new(PanePtr(pThis, i)) CMFCStatusBarPaneInfo;
            pane.nID = lpIDArray[i];
            if (!pane.nID) {
                pane.cxText = ::GetSystemMetrics(SM_CXSCREEN) / 4;
                if (i == 0) pane.nStyle = SBPS_STRETCH | SBPS_NOBORDERS;
                continue;
            }
            CString text;
            const auto module = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(pane.nID));
            result = module && impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(&text, module, pane.nID);
            if (!result) break;
            pane.cxText = font.Width(text);
            result = pThis->SetPaneText(i, text, FALSE);
        }
    }
    pThis->RecalcLayout();
    return result;
}

// Symbol: ?SetPaneAnimation@CMFCStatusBar@@QEAAXHPEAU_IMAGELIST@@IH@Z
extern "C" void MS_ABI impl__SetPaneAnimation_CMFCStatusBar__QEAAXHPEAU_IMAGELIST__IH_Z(
    CMFCStatusBar* pThis, int nIndex, HIMAGELIST hImageList, unsigned int nFrameRate, int bUpdate) {
    auto* pane = PanePtr(pThis, nIndex);
    if (!pane) return;
    ReleaseImage(pThis, *pane);
    int cx = 0, cy = 0;
    const int frames = hImageList && ::ImageList_GetIconSize(hImageList, &cx, &cy) ? ::ImageList_GetImageCount(hImageList) : 0;
    if (frames > 0) {
        pane->hImage = CreateImages(CSize(cx, cy), frames);
        for (int i = 0; pane->hImage && i < frames; ++i) {
            if (const HICON icon = ::ImageList_GetIcon(hImageList, i, ILD_NORMAL)) {
                ::ImageList_AddIcon(pane->hImage, icon);
                ::DestroyIcon(icon);
            }
        }
        pane->nFrameCount = frames;
        pane->cxIcon = cx;
        pane->cyIcon = cy;
        if (pThis->m_hWnd) ::SetTimer(pThis->m_hWnd, pane->nID, nFrameRate, nullptr);
        pThis->RecalcLayout();
    }
    if (bUpdate) impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(pThis, nIndex);
}

// Symbol: ?SetPaneBackgroundColor@CMFCStatusBar@@QEAAXHKH@Z
extern "C" void MS_ABI impl__SetPaneBackgroundColor_CMFCStatusBar__QEAAXHKH_Z(CMFCStatusBar* pThis, int nIndex, unsigned long clrBackground, int bUpdate) {
    auto* pane = PanePtr(pThis, nIndex);
    if (!pane || pane->clrBackground == clrBackground) return;
    pane->clrBackground = clrBackground;
    if (bUpdate) impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(pThis, nIndex);
}

// Symbol: ?SetPaneIcon@CMFCStatusBar@@QEAAXHPEAUHBITMAP__@@KH@Z
extern "C" void MS_ABI impl__SetPaneIcon_CMFCStatusBar__QEAAXHPEAUHBITMAP____KH_Z(
    CMFCStatusBar* pThis, int nIndex, HBITMAP hBmp, unsigned long clrTransparent, int bUpdate) {
    BITMAP bitmap{};
    if (hBmp) ::GetObjectW(hBmp, sizeof bitmap, &bitmap);
    const CSize size(bitmap.bmWidth, bitmap.bmHeight);
    SetPicture(pThis, nIndex, hBmp != nullptr, size, bUpdate,
               [=](HIMAGELIST images) { AddBitmap(images, hBmp, size, clrTransparent); });
}

// Symbol: ?SetPaneIcon@CMFCStatusBar@@QEAAXHPEAUHICON__@@H@Z
extern "C" void MS_ABI impl__SetPaneIcon_CMFCStatusBar__QEAAXHPEAUHICON____H_Z(
    CMFCStatusBar* pThis, int nIndex, HICON hIcon, int bUpdate) {
    SetPicture(pThis, nIndex, hIcon != nullptr, hIcon ? IconSize(hIcon) : CSize(0, 0), bUpdate,
               [=](HIMAGELIST images) { ::ImageList_AddIcon(images, hIcon); });
}

// Symbol: ?SetPaneInfo@CMFCStatusBar@@QEAAXHIIH@Z
extern "C" void MS_ABI impl__SetPaneInfo_CMFCStatusBar__QEAAXHIIH_Z(CMFCStatusBar* pThis, int nIndex, unsigned int nID, unsigned int nStyle, int cxWidth) {
    auto* pane = PanePtr(pThis, nIndex);
    if (!pane) return;
    pane->nID = nID;
    impl__SetPaneStyle_CMFCStatusBar__QEAAXHI_Z(pThis, nIndex, nStyle);
    // The width on the screen decides: a stretched or clipped pane is measured again.
    if (impl__GetPaneWidth_CMFCStatusBar__QEBAHH_Z(pThis, nIndex) == cxWidth + kPaneMargins) return;
    // Painting may have changed the panes.
    if (!(pane = PanePtr(pThis, nIndex))) return;
    pane->cxText = std::max(cxWidth - IconRoom(*pane), 0);
    LayoutAgain(pThis);
}

// Symbol: ?SetPaneStyle@CMFCStatusBar@@QEAAXHI@Z
extern "C" void MS_ABI impl__SetPaneStyle_CMFCStatusBar__QEAAXHI_Z(CMFCStatusBar* pThis, int nIndex, unsigned int nStyle) {
    auto* pane = PanePtr(pThis, nIndex);
    if (!pane || pane->nStyle == nStyle) return;
    pane->nStyle = nStyle;
    Redraw(pThis, &pane->rect, FALSE);
}

// Symbol: ?SetPaneTextColor@CMFCStatusBar@@QEAAXHKH@Z
extern "C" void MS_ABI impl__SetPaneTextColor_CMFCStatusBar__QEAAXHKH_Z(CMFCStatusBar* pThis, int nIndex, unsigned long clrText, int bUpdate) {
    auto* pane = PanePtr(pThis, nIndex);
    if (!pane || pane->clrText == clrText) return;
    pane->clrText = clrText;
    if (bUpdate) impl__InvalidatePaneContent_CMFCStatusBar__QEAAXH_Z(pThis, nIndex);
}

// Symbol: ?SetPaneWidth@CMFCStatusBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetPaneWidth_CMFCStatusBar__QEAAXHH_Z(CMFCStatusBar* pThis, int nIndex, int cx) {
    if (const auto* pane = PanePtr(pThis, nIndex))
        impl__SetPaneInfo_CMFCStatusBar__QEAAXHIIH_Z(pThis, nIndex, pane->nID, pane->nStyle, cx);
}

// Symbol: ?SetTipText@CMFCStatusBar@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetTipText_CMFCStatusBar__QEAAXHPEB_W_Z(CMFCStatusBar* pThis, int nIndex, const wchar_t* pszTipText) {
    if (auto* pane = PanePtr(pThis, nIndex)) ReplaceText(pane->lpszToolTip, pszTipText);
}
