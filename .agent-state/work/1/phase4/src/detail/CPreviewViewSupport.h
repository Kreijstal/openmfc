#pragma once
// Native CPreviewView and CPreviewDC declarations. The SDK keeps both classes
// in afxpriv.h; member order and virtual order follow that header.
namespace openmfc { namespace detail { namespace cpreviewview {} } }
using namespace openmfc::detail::cpreviewview;

#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include <oleauto.h>

#include <cstddef>
#include <new>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Draws printer pages on the screen. The attribute DC is the printer, so an
// application's mapping mode, fonts and text extents behave as they do when
// printing. The output DC gets the same logical coordinates scaled to the
// page's rectangle in the preview window.
class CPreviewDC : public CDC {
public:
    CPreviewDC() = default;
    ~CPreviewDC() override;
    CRuntimeClass* GetRuntimeClass() const override;
    void SetAttribDC(HDC dc) override;
    void SetOutputDC(HDC dc) override;
    void ReleaseOutputDC() override;
    int SaveDC() override;
    BOOL RestoreDC(int saved) override;
    CGdiObject* SelectStockObject(int index) override;
    CFont* SelectObject(CFont* font) override;
    COLORREF SetBkColor(COLORREF color) override;
    COLORREF SetTextColor(COLORREF color) override;
    int SetMapMode(int mode) override;
    CPoint SetViewportOrg(int x, int y) override;
    CPoint OffsetViewportOrg(int x, int y) override;
    CSize SetViewportExt(int x, int y) override;
    CSize ScaleViewportExt(int xNum, int xDenom, int yNum, int yDenom) override;
    CSize SetWindowExt(int x, int y) override;
    CSize ScaleWindowExt(int xNum, int xDenom, int yNum, int yDenom) override;
    BOOL TextOut(int x, int y, const wchar_t* text, int count) override;
    BOOL ExtTextOut(int x, int y, UINT options, LPCRECT rect, const wchar_t* text, UINT count, const int* widths) override;
    CSize TabbedTextOut(int x, int y, const wchar_t* text, int count, int tabs, int* stops, int origin) override;
    int DrawText(const wchar_t* text, int count, LPRECT rect, UINT format) override;
    int DrawTextEx(wchar_t* text, int count, LPRECT rect, UINT format, LPDRAWTEXTPARAMS params) override;
    BOOL GrayString(CBrush* brush, GRAYSTRINGPROC proc, LPARAM data, int count, int x, int y, int width, int height) override;
    int Escape(int escape, int count, const char* input, void* output) override;

    void SetScaleRatio(int numerator, int denominator);
    void SetTopLeftOffset(CSize offset);
    void ClipToPage();
    void PrinterDPtoScreenDP(POINT* point) const;
    void MirrorMappingMode();
    void MirrorFont();
    void MirrorAttributes();

private:
    template<class Function> void ScreenScale(Function use) const;

public:
    int m_nScaleNum = 1;
    int m_nScaleDen = 1;
    int m_nSaveDCIndex = 0;
    int m_nSaveDCDelta = 0;
    CSize m_sizeTopLeft{8, 8};
    HFONT m_hFont = nullptr;
    HFONT m_hPrinterFont = nullptr;
    CSize m_sizeWinExt{0, 0};
    CSize m_sizeVpExt{0, 0};
};
static_assert(sizeof(CPreviewDC) == 88);

class CPreviewView : public CScrollView {
public:
    CPreviewView();
    ~CPreviewView() override;
    CRuntimeClass* GetRuntimeClass() const override;
    const AFX_MSGMAP* GetMessageMap() const override;
    BOOL SetPrintView(CView* view);
    void OnPrepareDC(CDC* dc, void* info = nullptr) override;
    void OnActivateView(BOOL activate, CView* activated, CView* deactivated) override;
    void OnDraw(void* dc) override;
    virtual CSize CalcScaleRatio(CSize windowSize, CSize actualSize);
    virtual void PositionPage(UINT page);
    virtual void OnDisplayPageNumber(UINT page, UINT displayed);

    void SetZoomState(UINT state, UINT page, CPoint point);
    void SetCurrentPage(UINT page, BOOL clearRatios);
    BOOL FindPageRect(CPoint& point, UINT& page);
    void DoZoom(UINT page, CPoint point);
    void SetScaledSize(UINT page);
    CSize CalcPageDisplaySize();
    void ShowPageScrollBar();
    CString PageNumberText(UINT page, UINT displayed) const;
    UINT MinPage() const;
    UINT MaxPage() const;

    void OnPreviewClose();
    int OnCreate(CREATESTRUCTW* create);
    void OnSize(UINT type, int cx, int cy);
    void OnHScroll(UINT code, UINT pos, CScrollBar* bar);
    void OnVScroll(UINT code, UINT pos, CScrollBar* bar);
    void OnLButtonDown(UINT flags, CPoint point);
    BOOL OnEraseBkgnd(CDC* dc);
    void OnNumPageChange();
    void OnNextPage();
    void OnPrevPage();
    void OnPreviewPrint();
    void OnZoomIn();
    void OnZoomOut();
    void OnUpdateNumPageChange(CCmdUI* ui);
    void OnUpdateNextPage(CCmdUI* ui);
    void OnUpdatePrevPage(CCmdUI* ui);
    void OnUpdateZoomIn(CCmdUI* ui);
    void OnUpdateZoomOut(CCmdUI* ui);
    BOOL OnSetCursor(CWnd* window, UINT hit, UINT message);

    struct PAGE_INFO {
        CRect rectScreen{0, 0, 0, 0};
        CSize sizeUnscaled{0, 0};
        CSize sizeScaleRatio{0, 0};
        CSize sizeZoomOutRatio{0, 0};
    };
    static_assert(sizeof(PAGE_INFO) == 40);

    CView* m_pOrigView = nullptr;
    CView* m_pPrintView = nullptr;
    CPreviewDC* m_pPreviewDC = nullptr;
    CDC m_dcPrint;
    void* m_pIPUIWindow = nullptr;
    CPrintPreviewState* m_pPreviewState = nullptr;
    CDialogBar* m_pToolBar = nullptr;
    PAGE_INFO* m_pPageInfo = m_pageInfoArray;
    PAGE_INFO m_pageInfoArray[2];
    BOOL m_bPageNumDisplayed = FALSE;
    UINT m_nZoomOutPages = 0;
    UINT m_nZoomState = 0;     // 0: whole pages, 1: enlarged, 2: largest
    UINT m_nMaxPages = 2;
    UINT m_nCurrentPage = 0;
    UINT m_nPages = 0;
    int m_nSecondPageOffset = 0;
    HCURSOR m_hMagnifyCursor = nullptr;
    CSize m_sizePrinterPPI{0, 0};
    CPoint m_ptCenterPoint{0, 0};
    CPrintInfo* m_pPreviewInfo = nullptr;
};
static_assert(sizeof(CPreviewView) == 0x218 && offsetof(CPreviewView, m_pOrigView) == 0x130 &&
              offsetof(CPreviewView, m_pPageInfo) == 0x180 && offsetof(CPreviewView, m_nZoomOutPages) == 0x1dc &&
              offsetof(CPreviewView, m_pPreviewInfo) == 0x210);
