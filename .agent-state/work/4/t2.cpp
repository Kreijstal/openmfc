#include "pp.h"
struct Q:COlePropertyPage{ Q():COlePropertyPage(200,300){} };
int main(){ Init(); AfxSetResourceHandle(ResModule()); HWND parent=CreateWindowExW(WS_EX_CONTROLPARENT,L"#32770",L"Frame",WS_OVERLAPPEDWINDOW|WS_VISIBLE,0,0,500,400,0,0,0,0); Q p; CRect r(10,20,210,170); p.m_xPropertyPage.PropertyPage::~IPropertyPage2; END; }
