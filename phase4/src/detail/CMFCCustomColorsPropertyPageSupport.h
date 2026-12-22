#pragma once
#include "detail/CMFCColorPickerCtrlSupport.h"

class CMFCColorDialog;
class CMFCCustomColorsPropertyPage : public CPropertyPage {
public:
    CMFCCustomColorsPropertyPage() : CPropertyPage(0x4243u) {}
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    CRuntimeClass* GetRuntimeClass() const override;
    BOOL OnInitDialog() override;
    void DoDataExchange(CDataExchange* exchange) override;
    void OnDoubleClickedColor();
    void OnColour();
    void OnLuminance();
    void OnRGBChanged();
    void OnHLSChanged();
    void Setup(BYTE r, BYTE g, BYTE b);
    void Change(double hue, double lum, double sat, COLORREF color, BOOL notify);
    CMFCColorDialog* m_pDialog = nullptr;
    CMFCColorPickerCtrl m_luminance;
    CMFCColorPickerCtrl m_colour;
    int m_nR = 0;
    int m_nB = 0;
    int m_nG = 0;
    int m_nL = 0;
    int m_nH = 0;
    int m_nS = 0;
    BOOL m_bInitialized = FALSE;
    BOOL m_bUpdating = FALSE;
};
static_assert(sizeof(CMFCCustomColorsPropertyPage) == 0x430);

namespace openmfc::detail::cmfccustomcolorspropertypage {
int ChannelToInt(double d);
COLORREF HlsToRgb_Cmfccustomcolorspropertypage(double H, double L, double S);
}
