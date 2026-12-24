#pragma once
#include "openmfc/afxmfc.h"

namespace openmfc::detail::visual {
enum class TabStyle { Classic, OfficeXP, VS2005, VS2008 };

void DrawTab(TabStyle style, CDC* dc, CRect bounds, int index, BOOL active,
             const CMFCBaseTabCtrl* tabs);
void DrawTabContent(CDC* dc, CRect bounds, int index, BOOL active,
                    const CMFCBaseTabCtrl* tabs, COLORREF text);
void EraseTabs(TabStyle style, CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs,
               CMFCButton* button = nullptr);
bool OnDialog(const CMFCBaseTabCtrl* tabs);
BOOL EraseTabFrame(CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs);
void DrawTabButton(CDC* dc, CRect bounds, CMFCButton* button, UINT state);
void DrawResizeBar(CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs, BOOL vertical, CBrush* brush, CPen* pen);
void DrawCaptionButton(CDC* dc, CMFCCaptionButton* button, BOOL active, BOOL horizontal,
                       BOOL maximized, BOOL disabled, int image);
void ExtendMenuButton(CMFCToolBarMenuButton* button, CRect* rect);
void FillTab(CDC* dc, CRect bounds, CBrush* brush, int index, BOOL active, const CMFCBaseTabCtrl* tabs);

enum class RibbonPart { Fill, Border, Scroll, Pane, Group, Caption };
COLORREF DrawRibbon(CDC* dc, const void* element, RibbonPart part, const CRect* bounds = nullptr);
CMFCRibbonBar* RibbonBar(CWnd* window);
BOOL HasRibbon(CWnd* window);
BOOL SetWindowRegion(CWnd* window, CSize size);
}

namespace openmfc::detail::visual {
BOOL IsActive(const CMapPtrToPtr& active, CWnd* window);
BOOL Activate(CMapPtrToPtr& active, CWnd* window, BOOL state);
BOOL PaintFrame(CWnd* window, const CObList* buttons, CRect redraw, BOOL active);
void DrawNcButton(CDC* dc, CRect rect, UINT command, int state, BOOL active, HANDLE theme = nullptr);
void DrawNcCaption(CDC* dc, CRect bounds, DWORD style, DWORD extended, const CString* title,
                   const CString* document, HICON icon, BOOL prefix, BOOL active, BOOL center,
                   const CObList* buttons);
void DrawNcText(CDC* dc, CRect bounds, const CString* title, const CString* document, BOOL prefix,
                BOOL active, BOOL rtl, BOOL center, COLORREF glassText);
}
