#pragma once
#define OPENMFC_APPCORE_IMPL
// SDK-compatible color picker used by the color dialog and its property pages.
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

//---------------------------------------------------------------------------
// Cross-file impl helpers, plus forward declarations of exports defined
// further down in this file.
//---------------------------------------------------------------------------
extern "C" void MS_ABI impl__SetColor_CMFCColorPickerCtrl__QEAAXK_Z(
    void* pThis, COLORREF clr);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, void* pOldWnd);
extern "C" int MS_ABI impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(
    CWnd* pThis, CREATESTRUCTW& cs);
extern "C" int MS_ABI impl__ModifyStyle_CWnd__QEAAHKKI_Z(
    CWnd* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags);
extern "C" void MS_ABI impl__RGBtoHSL_CDrawingManager__SAXKPEAN00_Z(
    COLORREF rgb, double* pH, double* pS, double* pL);
extern "C" double MS_ABI impl__HuetoRGB_CDrawingManager__SANNNN_Z(
    double m1, double m2, double h);
// Exports defined later in this file (cross-referenced by the message
// handlers below).
extern "C" int MS_ABI impl__PointFromLum_CMFCColorPickerCtrl__IEAAHN_Z(
    void* pThis, double dLum);
extern "C" void MS_ABI impl__OnMouseMove_CMFCColorPickerCtrl__IEAAXIVCPoint___Z(
    void* pThis, unsigned int nFlags, POINT point);


class CMFCColorPickerCtrl : public CButton {
public:
    enum ColorType { CURRENT, LUMINANCE, PICKER, HEX, HEX_GREYSCALE };
    CMFCColorPickerCtrl() = default;
    ~CMFCColorPickerCtrl() override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    BOOL PreCreateWindow(CREATESTRUCTW& create) override;
    void PreSubclassWindow() override;
    BOOL OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) override;
    virtual BOOL Create(const wchar_t* text, DWORD style, const RECT& rect, CWnd* parent, UINT id);
    virtual void DrawItem(DRAWITEMSTRUCT* item);
    virtual void DrawCursor(CDC* dc, const CRect& rect);
    void DrawLuminanceBar(CDC* dc);
    void DrawPicker(CDC* dc);
    void DrawHex(CDC* dc);
    void ClearCells();
    void ClearBitmap();
    void CreateHexagon();
    void CreateHexGreyScaleBar();
    void AddCell(CPoint center, int width, COLORREF color);
    void OnMouseMove(UINT flags, CPoint point);
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    void OnLButtonDblClk(UINT flags, CPoint point);
    void OnKeyDown(UINT key, UINT count, UINT flags);
    void OnSetFocus(CWnd* old);
    void OnKillFocus(CWnd* next);
    void OnSize(UINT type, int cx, int cy);
    void OnCancelMode();
    UINT OnGetDlgCode() { return DLGC_WANTARROWS; }
    BOOL OnEraseBkgnd(CDC*) { return TRUE; }
    int m_nType = PICKER;
    double m_dL = 0.5;
    double m_dS = 0;
    double m_dH = 0;
    COLORREF m_nColor = 0;
    COLORREF m_nOriginalColor = 0;
    int m_nLumBarWidth = 20;
    CPalette* m_pPalette = nullptr;
    CBitmap m_bitmap;
    CObArray m_arCells;
};
static_assert(sizeof(CMFCColorPickerCtrl) == 0x158);

namespace openmfc::detail::cmfccolorpickerctrl {
using CColorPicker = CMFCColorPickerCtrl;

struct ColorCell : CObject {
    POINT pts[6]{};
    COLORREF color = 0;
    DWORD reserved = 0;
    int cx = 0;
    int cy = 0;
    int size = 0;
};
COLORREF HlsToRgb_Cmfccolorpickerctrl(double H, double L, double S);
POINT GetColorDotPoint(CColorPicker* picker);
RECT GetLumBarRect(CColorPicker* picker);
int SelectCellHexagonImpl(CColorPicker* picker, int x, int y);
} // namespace openmfc::detail::cmfccolorpickerctrl
