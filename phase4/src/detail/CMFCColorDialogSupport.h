#pragma once
#include "detail/CMFCColorPickerCtrlSupport.h"
#include "detail/CMFCColorPropertySheetSupport.h"
#include "detail/CMFCCustomColorsPropertyPageSupport.h"

class CMFCColorDialog;
class CMFCStandardColorsPropertyPage : public CPropertyPage {
public:
    CMFCStandardColorsPropertyPage() : CPropertyPage(0x4242u) {}
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    CRuntimeClass* GetRuntimeClass() const override;
    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnInitDialog() override;
    void AdjustControlWidth(CMFCColorPickerCtrl* control, int width);
    void OnSize(UINT type, int width, int height);
    void OnDoubleClickedColor();
    void OnGreyscale();
    void OnHexColor();
    void Select(COLORREF color, CMFCColorPickerCtrl& other);
    CMFCColorDialog* m_pDialog = nullptr;
    CMFCColorPickerCtrl m_hexpicker;
    CMFCColorPickerCtrl m_hexpicker_greyscale;
    int m_nColorPickerOffset = 4;
};
static_assert(sizeof(CMFCStandardColorsPropertyPage) == 0x418);

class CMFCColorDialog : public CDialogEx {
public:
    CMFCColorDialog(COLORREF initial, DWORD flags, CWnd* parent, HPALETTE palette);
    ~CMFCColorDialog() override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    BOOL PreTranslateMessage(MSG* message) override;
    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnInitDialog() override;
    void SetCurrentColor(COLORREF color);
    void SetNewColor(COLORREF color);
    void SetPageOne(BYTE r, BYTE g, BYTE b);
    void SetPageTwo(BYTE r, BYTE g, BYTE b);
    void OnColorSelect();
    void OnMouseMove(UINT flags, CPoint point);
    void OnLButtonDown(UINT flags, CPoint point);
    BOOL OnSetCursor(CWnd* wnd, UINT hit, UINT message);
    void OnDestroy();
    void OnSysColorChange();
    void RebuildPalette();
    void ClearPages();
    void StopPicker(BOOL accept);

    CMFCColorPropertySheet* m_pPropSheet = nullptr;
    CMFCStandardColorsPropertyPage* m_pColourSheetOne = nullptr;
    CMFCCustomColorsPropertyPage* m_pColourSheetTwo = nullptr;
    CPalette* m_pPalette = nullptr;
    COLORREF m_CurrentColor;
    COLORREF m_NewColor;
    HCURSOR m_hcurPicker = nullptr;
    BOOL m_bIsMyPalette = FALSE;
    BOOL m_bPickerMode = FALSE;
    CMFCButton m_btnColorSelect;
    CStatic m_wndStaticPlaceHolder;
    CMFCColorPickerCtrl m_wndColors;
};
static_assert(sizeof(CMFCColorDialog) == 0xf08);
static_assert(offsetof(CMFCColorDialog, m_wndColors) == 0xdb0);

extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void*, int, void*);
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAH_Z(void*, int, int*);
extern "C" void MS_ABI impl__SetHLS_CMFCColorPickerCtrl__QEAAXNNNH_Z(void*, double, double, double, int);
extern "C" COLORREF MS_ABI impl__HLStoRGB_TWO_CDrawingManager__SAKNNN_Z(double, double, double);
