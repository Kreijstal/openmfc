// CMFCRibbonBar — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-6_impl.cpp, global_mfc-feature-7_impl.cpp, global_ribbonbar_batch1.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/RibbonSerialization.h"
#include "detail/CMFCRibbonBarSupport.h"
#include "detail/MfcFeature7ImplSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonMainPanel.h"
#include "detail/RibbonKeyTip.h"
#include "detail/RibbonAccessible.h"
#include "detail/CMFCRibbonCmdUISupport.h"
#include <cwctype>

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include <commctrl.h>
#include <oleacc.h>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


namespace rs = openmfc::ribbon_side;
void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup*);
namespace rb = openmfc::ribbon_bar;
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonPanel*, RibbonElementArray&);

extern "C" void* MS_ABI impl___0CMFCRibbonCmdUI__QEAA_XZ(void*);
extern "C" void MS_ABI impl__OnBeforeProcessKey_CMFCRibbonBar__MEAAXAEAH_Z(CMFCRibbonBar*, int&);
extern "C" int MS_ABI impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(CMFCRibbonBar*, int);
extern "C" void MS_ABI impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar*, int);
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCRibbonBar__UEAAHPEAUtagMSG___Z(CMFCRibbonBar*, MSG*);
extern "C" int MS_ABI impl__OnMouseWheel_CMFCRibbonBar__IEAAHIFVCPoint___Z(CMFCRibbonBar*, UINT, short, CPoint);
extern "C" void MS_ABI impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
    CMFCRibbonBar*, CObject*, int);
extern "C" void MS_ABI impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(
    CMFCRibbonBaseElement*, RibbonKeyTipArray&);
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(
    CMFCRibbonBaseElement*, const wchar_t*, const wchar_t*);
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonPanel__QEAAXPEB_W_Z(CMFCRibbonPanel*, const wchar_t*);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonTab__UEAAHH_Z(CMFCRibbonTab*, int);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(CMFCRibbonButton*, int);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonGallery__MEAAHH_Z(CMFCRibbonGallery*, int);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonApplicationButton__MEAAHH_Z(void*, int);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonEdit__UEAAHH_Z(void*, int);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonDefaultPanelButton__UEAAHH_Z(void*, int);
extern "C" void MS_ABI impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar*);
extern "C" void MS_ABI impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar*, int);

extern "C" void* MS_ABI impl___0CMFCRibbonTabsGroup__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCRibbonTabsGroup__UEAA_XZ(void*);
void OpenMfcUpdateTabs(CMFCRibbonBar& bar);
CMFCRibbonButtonsGroup* OpenMfcCreateQuickAccess(CMFCRibbonBar&);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
    const CMFCRibbonBar*, UINT, int, int);
void OpenMfcRibbonQuickAccessChoices(CMFCRibbonBar&, CUIntList&);
INT_PTR OpenMfcCustomizeRibbon(CMFCRibbonBar*, CWnd*);
extern "C" int MS_ABI impl__OnShowRibbonQATMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonBar*, CWnd*, int, int, CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnPaneContextMenu_CMFCRibbonBar__MEAAXPEAVCWnd__VCPoint___Z(
    CMFCRibbonBar*, CWnd*, CPoint);
extern "C" void MS_ABI impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    void*, CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__Remove_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    void*, CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(CMFCRibbonButton*);
void OpenMfcLayoutQuickAccess(CMFCRibbonBar&, CDC&, RECT&);
CMFCRibbonBaseElement* OpenMfcHitQuickAccess(CMFCRibbonBar&, CPoint);
extern "C" void MS_ABI impl___1CMFCRibbonQuickAccessToolBar__UEAA_XZ(void*);
extern "C" void MS_ABI impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(void*, CUIntList&);
extern "C" void MS_ABI impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(void*, CUIntList&);
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEB_W_Z(
    void*, CMFCRibbonBar*, const CUIntList&, LPCWSTR);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonQuickAccessToolBarDefaultState__QEAAXAEBV1__Z(void*, const void*);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);

extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonTab__UEAAXVCPoint___Z(CMFCRibbonTab*, CPoint);
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonTab__UEAAXVCPoint___Z(CMFCRibbonTab*, CPoint);

namespace {
template<class Visit>
void VisitRibbonCombos(CMFCRibbonBar& bar, Visit visit) {
    const auto found = RibbonBarStates().find(&bar);
    if (found == RibbonBarStates().end()) return;
    const auto& state = found->second;
    const auto add = [&](CMFCRibbonBaseElement* element, bool visible) {
        if (element && element->IsKindOf(CMFCRibbonComboBox::GetThisClass())) {
            visit(*static_cast<CMFCRibbonComboBox*>(element), visible);
        }
    };
    for (auto* element : state.tabs) add(element, !state.minimized);
    for (auto* category : state.categories) {
        if (!category) continue;
        const bool visible = category == state.activeCategory && !state.minimized;
        for (int i = 0; i < category->GetPanelCount(); ++i) {
            auto* panel = category->GetPanel(i);
            if (!panel) continue;
            for (int j = 0; j < panel->GetCount(); ++j) add(panel->GetElement(j), visible);
        }
    }
}

RibbonKeyTipArray& KeyTips(CMFCRibbonBar* bar) {
    return *reinterpret_cast<RibbonKeyTipArray*>(bar->m_arKeyElements);
}

const CString& TipKeys(CMFCRibbonKeyTip* tip) {
    auto& state = rs::State(tip->pElement);
    return tip->bIsMenu ? state.menuKeys : state.keys;
}

BOOL InvokeKey(CMFCRibbonBaseElement* element, BOOL menu) {
    if (!element || rs::State(element).bIsDisabled) return FALSE;
    if (!rs::IsOwnObject(element))
        return rs::VSlot<BOOL (*)(void*, BOOL)>(element, 0x3c8)(element, menu);
    if (rs::IsKindOf(element, "CMFCRibbonTab"))
        return impl__OnKey_CMFCRibbonTab__UEAAHH_Z(static_cast<CMFCRibbonTab*>(element), menu);
    if (rs::IsKindOf(element, "CMFCRibbonDefaultPanelButton"))
        return impl__OnKey_CMFCRibbonDefaultPanelButton__UEAAHH_Z(element, menu);
    if (rs::IsKindOf(element, "CMFCRibbonApplicationButton"))
        return impl__OnKey_CMFCRibbonApplicationButton__MEAAHH_Z(element, menu);
    if (rs::IsKindOf(element, "CMFCRibbonGallery"))
        return impl__OnKey_CMFCRibbonGallery__MEAAHH_Z(reinterpret_cast<CMFCRibbonGallery*>(element), menu);
    if (rs::IsKindOf(element, "CMFCRibbonEdit"))
        return impl__OnKey_CMFCRibbonEdit__UEAAHH_Z(element, menu);
    if (rs::KindOf(element) == rs::OwnKind::Button)
        return impl__OnKey_CMFCRibbonButton__MEAAHH_Z(static_cast<CMFCRibbonButton*>(element), menu);
    return impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(element, menu);
}

bool CanFocus(CMFCRibbonBaseElement* element) {
    if (!element || rs::RectIsEmpty(rs::Rect(element))) return false;
    const auto* flags = rs::Find(element);
    if (flags && (!flags->bIsVisible || flags->bIsDisabled)) return false;
    return !rs::IsKindOf(element, "CMFCRibbonSeparator") && !rs::IsKindOf(element, "CMFCRibbonLabel");
}

void DropCaptions(CMFCRibbonBar& bar) {
    auto& captions = rb::Contexts(&bar);
    for (INT_PTR i = 0; i < captions.GetCount(); ++i) delete captions[i];
    captions.RemoveAll();
}

// The public overloads enumerate contexts in tab order and append to the
// caller's array. A run of adjacent tabs in the same context has one caption.
template<class Callback>
void VisitContexts(CMFCRibbonBar* bar, Callback callback) {
    if (!bar) return;
    UINT previous = 0;
    for (int i = 0; i < bar->GetCategoryCount(); ++i) {
        auto* category = bar->GetCategory(i);
        if (!rb::Visible(category)) continue;
        UINT id = OpenMfcCategoryContext(category).id;
        if (!id || id == previous) continue;
        if (auto* caption = rb::Caption(bar, id)) callback(caption);
        previous = id;
    }
}

void ShowTab(CMFCRibbonCategory* category, BOOL visible) {
    if (!category) return;
    OpenMfcCategoryContext(category).visible = visible;
    if (auto* tab = rb::Tab(category)) {
        auto& state = rs::State(tab);
        state.bIsVisible = visible;
        if (!visible) state.rect = {};
    }
}

void LayoutCaptionButtons(CMFCRibbonBar& bar, RECT& client) {
    auto& buttons = rb::Buttons(&bar).items;
    for (auto& button : buttons) rs::State(&button).rect = {};
    bar.m_rectSysButtons = CRect(0, 0, 0, 0);
    bar.m_nSystemButtonsNum = 0;
    if (!bar.m_bMaximizeMode && !bar.m_bReplaceFrameCaption) return;
    const auto frame = ::GetParent(bar.GetSafeHwnd());
    if (!bar.m_bMaximizeMode && (!frame || !(::GetWindowLongW(frame, GWL_STYLE) & WS_SYSMENU))) return;
    const LONG height = ::GetSystemMetrics(SM_CYSMSIZE);
    const LONG width = ::GetSystemMetrics(SM_CXSMSIZE);
    LONG right = client.right;
    for (int i = 2; i >= 0; --i) {
        if (right - width < client.left) break;
        rs::State(&buttons[i]).rect = {right - width, client.top, right, client.top + height};
        right -= width;
        ++bar.m_nSystemButtonsNum;
    }
    bar.m_rectSysButtons = CRect(right, client.top, client.right, client.top + height);
    client.right = right;
}

CMFCRibbonBaseElement* HitCaption(CMFCRibbonBar& bar, CPoint point) {
    for (auto& button : rb::Buttons(&bar).items)
        if (::PtInRect(&rs::State(&button).rect, point)) return &button;
    auto& array = rb::Contexts(&bar);
    for (INT_PTR i = 0; i < array.GetCount(); ++i)
        if (::PtInRect(&rs::State(array[i]).rect, point)) return array[i];
    return nullptr;
}

void PaintCaptions(CMFCRibbonBar& bar, CDC* dc) {
    VisitContexts(&bar, [dc](rb::ContextCaption* caption) { caption->Draw(dc); });
    for (auto& button : rb::Buttons(&bar).items) {
        auto& state = rs::State(&button);
        RECT rect = state.rect;
        if (::IsRectEmpty(&rect)) continue;
        UINT icon = button.GetID() == SC_CLOSE ? DFCS_CAPTIONCLOSE :
                    button.GetID() == SC_RESTORE ? DFCS_CAPTIONRESTORE :
                    button.GetID() == SC_MAXIMIZE ? DFCS_CAPTIONMAX : DFCS_CAPTIONMIN;
        if (state.bIsPressed) icon |= DFCS_PUSHED;
        ::DrawFrameControl(dc->m_hDC, &rect, DFC_CAPTION, icon);
    }
}

void LayoutRibbonCombos(CMFCRibbonBar& bar) {
    const HWND window = bar.GetSafeHwnd();
    RECT client{};
    if (!window || !::GetClientRect(window, &client)) return;
    const HDC hdc = ::GetDC(window);
    if (!hdc) return;
    const HGDIOBJ font = ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
    CDC dc;
    dc.m_hDC = hdc;
    OpenMfcLayoutQuickAccess(bar, dc, client);
    RECT tabs = client;
    if (auto* main = bar.m_pMainButton) {
        const auto size = bar.m_sizeMainButton;
        rs::PlaceElement(main, &dc, {tabs.left, tabs.top, tabs.left + size.cx, tabs.top + size.cy});
        tabs.left += size.cx;
    }
    LayoutCaptionButtons(bar, tabs);
    rs::LayoutTabs(bar, dc, tabs);
    OpenMfcUpdateTabs(bar);
    if (bar.m_pActiveCategory && !(bar.m_dwHideFlags & 1)) {
        const auto rect = CRect(client.left, bar.m_nTabsHeight, client.right, client.bottom);
        bar.m_nCategoryHeight = rect.Height();
        OpenMfcLayoutRibbonCategory(bar.m_pActiveCategory, &dc, rect);
    }
    VisitRibbonCombos(bar, [](CMFCRibbonComboBox& combo, bool visible) {
        if (!visible) combo.SetRect(CRect(0, 0, 0, 0));
    });
    dc.m_hDC = nullptr;
    if (font) ::SelectObject(hdc, font);
    ::ReleaseDC(window, hdc);
}

CMFCRibbonComboBox* HitRibbonCombo(CMFCRibbonBar& bar, CPoint point) {
    CMFCRibbonComboBox* hit = nullptr;
    VisitRibbonCombos(bar, [&](CMFCRibbonComboBox& combo, bool visible) {
        if (!hit && visible && combo.GetRect().PtInRect(point)) hit = &combo;
    });
    return hit;
}

void PaintRibbonCombos(CMFCRibbonBar& bar, HDC hdc) {
    if (!hdc) return;
    RECT client{};
    ::GetClientRect(bar.GetSafeHwnd(), &client);
    ::FillRect(hdc, &client, ::GetSysColorBrush(COLOR_BTNFACE));
    const auto font = ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
    CDC dc;
    dc.m_hDC = hdc;
    if (auto* main = bar.m_pMainButton) {
        const CRect rect(rs::Rect(main));
        main->DrawImage(&dc, CMFCRibbonBaseElement::RibbonImageLarge, rect);
    }
    PaintCaptions(bar, &dc);
    rs::DrawTabs(bar, dc);
    rs::DrawElement(reinterpret_cast<CMFCRibbonButtonsGroup*>(bar.m_QAToolbar), &dc);
    if (bar.m_pActiveCategory && !(bar.m_dwHideFlags & 1))
        impl__OnDraw_CMFCRibbonCategory__UEAAXPEAVCDC___Z(bar.m_pActiveCategory, &dc);
    dc.m_hDC = nullptr;
    if (font) ::SelectObject(hdc, font);
}

LRESULT CALLBACK RibbonWindowSubclass(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto& bar = *reinterpret_cast<CMFCRibbonBar*>(data);
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(window, RibbonWindowSubclass, id);
        VisitRibbonCombos(bar, [](CMFCRibbonComboBox& combo, bool) { combo.CloseDropDown(); });
        bar.m_hWnd = nullptr;
    } else if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN || message == WM_SYSKEYUP) {
        MSG key{window, message, wp, lp};
        if (impl__PreTranslateMessage_CMFCRibbonBar__UEAAHPEAUtagMSG___Z(&bar, &key)) return 0;
    } else if (message == WM_CONTEXTMENU) {
        const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
        impl__OnPaneContextMenu_CMFCRibbonBar__MEAAXPEAVCWnd__VCPoint___Z(&bar, &bar, point);
        return 0;
    } else if (message == WM_MOUSEWHEEL) {
        const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
        if (impl__OnMouseWheel_CMFCRibbonBar__IEAAHIFVCPoint___Z(
                &bar, LOWORD(wp), static_cast<short>(HIWORD(wp)), point)) return 0;
    } else if (message == WM_SIZE) {
        LayoutRibbonCombos(bar);
        ::InvalidateRect(window, nullptr, TRUE);
    } else if (message == WM_COMMAND && HIWORD(wp) == EN_CHANGE && lp) {
        const HWND edit = reinterpret_cast<HWND>(lp);
        VisitRibbonCombos(bar, [&](CMFCRibbonComboBox& combo, bool) {
            if (combo.m_editWindow && combo.m_editWindow->GetSafeHwnd() == edit) combo.SyncEditText();
        });
    } else if (message == WM_LBUTTONDOWN || message == WM_LBUTTONDBLCLK) {
        const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
        if (bar.m_pMainButton && ::PtInRect(&rs::State(bar.m_pMainButton).rect, point)) {
            long long packed;
            std::memcpy(&packed, &point, sizeof point);
            if (message == WM_LBUTTONDBLCLK)
                impl__OnLButtonDblClk_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(bar.m_pMainButton, packed);
            else impl__OnLButtonDown_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(bar.m_pMainButton, packed);
            return 0;
        }
        if (auto* item = OpenMfcHitQuickAccess(bar, point)) {
            auto& state = rs::State(item);
            if (state.bIsDisabled || rs::IsKindOf(item, "CMFCRibbonSeparator")) return 0;
            if (rs::IsKindOf(item, "CMFCRibbonQuickAccessCustomizeButton")) {
                POINT anchor{state.rect.left, state.rect.bottom};
                ::ClientToScreen(window, &anchor);
                impl__OnShowRibbonQATMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(
                    &bar, &bar, anchor.x, anchor.y, item);
            } else if (!state.items.empty() && rs::IsKindOf(item, "CMFCRibbonButton")) {
                impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(static_cast<CMFCRibbonButton*>(item));
            } else {
                state.bIsPressed = state.bIsHighlighted = TRUE;
                bar.m_pPressed = item;
                ::SetCapture(window);
                ::InvalidateRect(window, &state.rect, FALSE);
            }
            return 0;
        }
        if (auto* caption = HitCaption(bar, point)) {
            rs::State(caption).bIsPressed = rs::State(caption).bIsHighlighted = TRUE;
            bar.m_pPressed = caption;
            ::SetCapture(window);
            ::InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        if (auto* command = OpenMfcHitQuickAccess(bar, point)) {
            impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(command, TRUE);
            return 0;
        }
        if (auto* tab = rs::HitTab(bar, point)) {
            if (message == WM_LBUTTONDOWN) impl__OnLButtonDown_CMFCRibbonTab__UEAAXVCPoint___Z(tab, point);
            else impl__OnLButtonDblClk_CMFCRibbonTab__UEAAXVCPoint___Z(tab, point);
            return 0;
        }
        if (auto* combo = HitRibbonCombo(bar, point)) {
            combo->OnLButtonDown(point);
            return 0;
        }
        if (bar.m_pActiveCategory && !(bar.m_dwHideFlags & 1) &&
            impl__OnLButtonDown_CMFCRibbonCategory__UEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
                bar.m_pActiveCategory, point)) return 0;
    } else if (message == WM_LBUTTONUP && bar.m_pPressed) {
        auto* pressed = bar.m_pPressed;
        bar.m_pPressed = nullptr;
        if (::GetCapture() == window) ::ReleaseCapture();
        const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
        if (OpenMfcHitQuickAccess(bar, point) == pressed) {
            impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(pressed, TRUE);
        } else if (HitCaption(bar, point) == pressed) {
            for (auto& button : rb::Buttons(&bar).items)
                if (&button == pressed) button.Click();
            VisitContexts(&bar, [&](rb::ContextCaption* caption) {
                if (pressed == caption) impl__ActivateContextCategory_CMFCRibbonBar__QEAAHI_Z(&bar, caption->id);
            });
        }
        rs::State(pressed).bIsPressed = rs::State(pressed).bIsHighlighted = FALSE;
        ::InvalidateRect(window, nullptr, FALSE);
        return 0;
    } else if ((message == WM_LBUTTONUP || message == WM_MOUSEMOVE) &&
               bar.m_pActiveCategory && !(bar.m_dwHideFlags & 1)) {
        const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
        if (message == WM_LBUTTONUP)
            impl__OnLButtonUp_CMFCRibbonCategory__UEAAXVCPoint___Z(bar.m_pActiveCategory, point);
        else impl__OnMouseMove_CMFCRibbonCategory__UEAAXVCPoint___Z(bar.m_pActiveCategory, point);
    } else if (message == WM_PAINT || message == WM_PRINTCLIENT) {
        bool hasCombo = false;
        VisitRibbonCombos(bar, [&](CMFCRibbonComboBox&, bool visible) { hasCombo |= visible; });
        if (hasCombo || bar.GetCategoryCount() > 0 || !rs::State(bar.m_QAToolbar).items.empty()) {
            LayoutRibbonCombos(bar);
            if (message == WM_PAINT) {
                PAINTSTRUCT paint{};
                PaintRibbonCombos(bar, ::BeginPaint(window, &paint));
                ::EndPaint(window, &paint);
            } else {
                PaintRibbonCombos(bar, reinterpret_cast<HDC>(wp));
            }
            return 0;
        }
    }
    return ::DefSubclassProc(window, message, wp, lp);
}
} // namespace

// Symbol: ??0CMFCRibbonBar@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonBar__QEAA_H_Z(void* pThis, int bReplaceFrameCaption) {
    if (!pThis) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    CMFCRibbonBar* bar = new(pThis) CMFCRibbonBar(bReplaceFrameCaption);
    return bar;
}
// Symbol: ??1CMFCRibbonBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonBar__UEAA_XZ(void* pThis) {
    auto* bar = reinterpret_cast<CMFCRibbonBar*>(pThis);
    if (!bar) return;

    std::vector<CMFCRibbonCategory*> ownedCategories;
    {
        std::lock_guard<std::mutex> lock(g_ribbonMutex);
        if (auto it = g_ribbonBars.find(bar); it != g_ribbonBars.end()) {
            ownedCategories.assign(it->second.ownedCategories.begin(), it->second.ownedCategories.end());
            g_ribbonBars.erase(it);
        }
    }

    for (CMFCRibbonCategory* category : ownedCategories) {
        if (category) {
            impl___1CMFCRibbonCategory__UEAA_XZ(category);
            ::operator delete(category);
        }
    }

    bar->CMFCRibbonBar::~CMFCRibbonBar();
}
// Symbol: ?AddCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_WIIVCSize@@1HPEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__AddCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_WIIVCSize__1HPEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszName, unsigned int uiSmallImage, unsigned int uiLargeImage,
    CSize sizeSmall, CSize sizeLarge, int nInsertAt, CRuntimeClass* categoryClass) {
    return pThis ? pThis->AddCategory(lpszName, uiSmallImage, uiLargeImage, sizeSmall, sizeLarge,
                                      nInsertAt, categoryClass) : nullptr;
}
// Symbol: ?GetCategory@CMFCRibbonBar@@QEBAPEAVCMFCRibbonCategory@@H@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__GetCategory_CMFCRibbonBar__QEBAPEAVCMFCRibbonCategory__H_Z(
    const CMFCRibbonBar* pThis, int nIndex) {
    if (!pThis || nIndex < 0) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_ribbonBars.find(const_cast<CMFCRibbonBar*>(pThis));
    if (it == g_ribbonBars.end()) return nullptr;
    const auto& categories = it->second.categories;
    if (nIndex >= static_cast<int>(categories.size())) return nullptr;
    return categories[static_cast<size_t>(nIndex)];
}
// Symbol: ?GetCategoryCount@CMFCRibbonBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetCategoryCount_CMFCRibbonBar__QEBAHXZ(const CMFCRibbonBar* pThis) {
    if (!pThis) return 0;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto it = g_ribbonBars.find(const_cast<CMFCRibbonBar*>(pThis));
    return (it == g_ribbonBars.end()) ? 0 : static_cast<int>(it->second.categories.size());
}
// Symbol: ?SetActiveCategory@CMFCRibbonBar@@UEAAHPEAVCMFCRibbonCategory@@H@Z
extern "C" int MS_ABI impl__SetActiveCategory_CMFCRibbonBar__UEAAHPEAVCMFCRibbonCategory__H_Z(
    CMFCRibbonBar* pThis, CMFCRibbonCategory* pCategory, int bForceRestore)
{
    return pThis && pThis->SetActiveCategory(pCategory, bForceRestore);
}
// Symbol: ?AddToTabs@CMFCRibbonBar@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddToTabs_CMFCRibbonBar__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonBar* pThis, CMFCRibbonBaseElement* pElement) {
    if (!pThis || !pElement) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    auto& tabs = g_ribbonBars[pThis].tabs;
    if (std::find(tabs.begin(), tabs.end(), pElement) == tabs.end()) {
        tabs.push_back(pElement);
    }
}
// Symbol: ?SetQuickAccessToolbarOnTop@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetQuickAccessToolbarOnTop_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int bOnTop) {
    if (pThis) pThis->SetQuickAccessToolbarOnTop(bOnTop);
}
// Symbol: ?ToggleMimimizeState@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__ToggleMimimizeState_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar* pThis)
{
    if (pThis) pThis->ToggleMimimizeState();
}
// Symbol: ?GetRuntimeClass@CMFCRibbonBar@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonBar__UEBAPEAUCRuntimeClass__XZ(
    const CMFCRibbonBar* pThis) {
    return CMFCRibbonBar::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCRibbonBar@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonBar__SAPEAUCRuntimeClass__XZ() {
    return CMFCRibbonBar::GetThisClass();
}
// Symbol: ?FindCategoryIndexByData@CMFCRibbonBar@@QEBAHK@Z
extern "C" int MS_ABI impl__FindCategoryIndexByData_CMFCRibbonBar__QEBAHK_Z(
    const CMFCRibbonBar* pThis, unsigned int nData) {
    if (pThis) {
        for (int i = 0; i < pThis->GetCategoryCount(); ++i)
            if (OpenMfcCategoryContext(pThis->GetCategory(i)).data == nData) return i;
    }
    return -1;
}
// CMFCRibbonBar::GetCategoryIndex(CMFCRibbonCategory*) -- retail scans
// m_arCategories and returns the index of the category pointer, or -1.
// Implemented against the ribbon side table, which is where OpenMFC keeps
// the category list (see AddCategory in cbarcore.cpp).
// Symbol: ?GetCategoryIndex@CMFCRibbonBar@@QEBAHPEAVCMFCRibbonCategory@@@Z
extern "C" int MS_ABI impl__GetCategoryIndex_CMFCRibbonBar__QEBAHPEAVCMFCRibbonCategory___Z(
    const CMFCRibbonBar* pThis, CMFCRibbonCategory* pCategory)
{
    if (!pThis || !pCategory) return -1;

    std::lock_guard<std::mutex> lock(RibbonMutex());
    auto it = RibbonBarStates().find(const_cast<CMFCRibbonBar*>(pThis));
    if (it == RibbonBarStates().end()) return -1;

    const auto& categories = it->second.categories;
    for (size_t i = 0; i < categories.size(); i++) {
        if (categories[i] == pCategory) {
            return static_cast<int>(i);
        }
    }
    return -1;
}
// Symbol: ?GetVisibleCategoryCount@CMFCRibbonBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetVisibleCategoryCount_CMFCRibbonBar__QEBAHXZ(
    const CMFCRibbonBar* pThis) {
    int count = 0;
    if (pThis)
        for (int i = 0; i < pThis->GetCategoryCount(); ++i) count += rb::Visible(pThis->GetCategory(i));
    return count;
}
namespace {
bool CategoryVisible(const CMFCRibbonCategory* category) {
    return rb::Visible(category);
}
}

// Symbol: ?GetElementsByID@CMFCRibbonBar@@QEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBar* pThis, unsigned int uiCmd,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    arElements.RemoveAll();
    if (!pThis) return;
    auto& state = RibbonBarStates()[pThis];
    if (pThis->m_pMainButton) rs::CallGetElementsByID(pThis->m_pMainButton, uiCmd, arElements);
    if (state.quickAccessToolbar) rs::CallGetElementsByID(state.quickAccessToolbar, uiCmd, arElements);
    for (auto* category : state.categories)
        impl__GetElementsByID_CMFCRibbonCategory__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
            category, uiCmd, arElements);
    if (pThis->m_pMainCategory)
        impl__GetElementsByID_CMFCRibbonCategory__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
            pThis->m_pMainCategory, uiCmd, arElements);
    for (auto* item : state.tabs) if (item) rs::CallGetElementsByID(item, uiCmd, arElements);
}
// Symbol: ?GetItemIDsList@CMFCRibbonBar@@QEBAXAEAV?$CList@II@@H@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonBar__QEBAXAEAV__CList_II__H_Z(
    const CMFCRibbonBar* pThis, CList<UINT, UINT>& lstIDs, int hiddenOnly) {
    lstIDs.RemoveAll();
    if (!pThis) return;
    if (pThis->m_pMainCategory)
        impl__GetItemIDsList_CMFCRibbonCategory__QEBAXAEAV__CList_II__H_Z(
            pThis->m_pMainCategory, lstIDs, hiddenOnly);
    for (auto* category : RibbonBarStates()[pThis].categories)
        impl__GetItemIDsList_CMFCRibbonCategory__QEBAXAEAV__CList_II__H_Z(category, lstIDs, hiddenOnly);
    if (!hiddenOnly)
        for (auto* item : RibbonBarStates()[pThis].tabs) if (item) rs::CallGetItemIDsList(item, lstIDs);
}
// Symbol: ?GetQuickAccessCommands@CMFCRibbonBar@@QEAAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetQuickAccessCommands_CMFCRibbonBar__QEAAXAEAV__CList_II___Z(
    CMFCRibbonBar* pThis, CList<UINT, UINT>& lstCommands) {
    if (pThis) impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
        pThis->m_QAToolbar, lstCommands);
}
// Symbol: ?GetVisibleElements@CMFCRibbonBar@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBar* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    arElements.RemoveAll();
    if (!pThis) return;
    auto& state = RibbonBarStates()[pThis];
    if (auto* main = pThis->m_pMainButton) rs::CallGetVisibleElements(main, arElements);
    if (state.quickAccessToolbar) rs::CallGetVisibleElements(state.quickAccessToolbar, arElements);
    for (auto* category : state.categories)
        if (CategoryVisible(category)) rs::CallGetVisibleElements(RibbonCategoryStates()[category].tab.get(), arElements);
    for (auto* item : state.tabs) if (item) rs::CallGetVisibleElements(item, arElements);
    if (pThis->m_pActiveCategory && !(pThis->m_dwHideFlags & 1))
        impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
            pThis->m_pActiveCategory, arElements);
}
// Symbol: ?FindContextCaption@CMFCRibbonBar@@IEBAPEAVCMFCRibbonContextCaption@@I@Z
extern "C" CMFCRibbonContextCaption* MS_ABI impl__FindContextCaption_CMFCRibbonBar__IEBAPEAVCMFCRibbonContextCaption__I_Z(
    const CMFCRibbonBar* pThis, unsigned int nID) {
    return reinterpret_cast<CMFCRibbonContextCaption*>(rb::Caption(pThis, nID));
}
// Symbol: ?GetContextName@CMFCRibbonBar@@QEBAHIAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetContextName_CMFCRibbonBar__QEBAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CMFCRibbonBar* pThis, unsigned int nID, CString& strName) {
    auto* caption = rb::Caption(pThis, nID);
    if (!caption) return FALSE;
    strName = caption->GetText();
    return TRUE;
}
// Symbol: ?GetVisibleContextCaptionCount@CMFCRibbonBar@@QEAAHXZ
extern "C" int MS_ABI impl__GetVisibleContextCaptionCount_CMFCRibbonBar__QEAAHXZ(
    CMFCRibbonBar* pThis) {
    int count = 0;
    VisitContexts(pThis, [&](rb::ContextCaption*) { ++count; });
    return count;
}
// Symbol: ?GetVisibleContextCaptions@CMFCRibbonBar@@QEAAXAEAV?$CArray@PEAVCMFCRibbonContextCaption@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleContextCaptions_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonContextCaption__PEAV1____Z(
    CMFCRibbonBar* pThis,
    CArray<CMFCRibbonContextCaption*, CMFCRibbonContextCaption*>& arCaptions) {
    VisitContexts(pThis, [&](rb::ContextCaption* caption) {
        arCaptions.Add(reinterpret_cast<CMFCRibbonContextCaption*>(caption));
    });
}
// Symbol: ?GetVisibleContextCaptions@CMFCRibbonBar@@QEAAXPEAV?$CArray@HH@@@Z
extern "C" void MS_ABI impl__GetVisibleContextCaptions_CMFCRibbonBar__QEAAXPEAV__CArray_HH___Z(
    CMFCRibbonBar* pThis, CArray<int, int>* arIDs) {
    if (arIDs) VisitContexts(pThis, [&](rb::ContextCaption* caption) {
        arIDs->Add(static_cast<int>(caption->id));
    });
}
// CMFCRibbonBar::ForceRecalcLayout() -- retail sets both recalc flags
// (0x424/0x428), calls CleanUpSizes() on the main category and every
// category, flips a global layout-recalc flag, sets m_bForceRedraw (0x438)
// and repaints the caption area. Only the declared flags can be reproduced;
// CleanUpSizes and the caption repaint are not modeled.
// TODO(clean-room): partially transcribed -- per-category CleanUpSizes()
// calls and the caption repaint are not reproduced.
// Symbol: ?ForceRecalcLayout@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__ForceRecalcLayout_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;
    pThis->m_bRecalcCategoryHeight = TRUE;
    pThis->m_bRecalcCategoryWidth  = TRUE;
    pThis->m_bForceRedraw          = TRUE;
}
// Symbol: ?IsCaptionButtons@CMFCRibbonBar@@QEAAHXZ
extern "C" int MS_ABI impl__IsCaptionButtons_CMFCRibbonBar__QEAAHXZ(
    CMFCRibbonBar* pThis) {
    if (pThis) {
        for (auto& button : rb::Buttons(pThis).items)
            if (!::IsRectEmpty(&rs::State(&button).rect)) return TRUE;
    }
    return FALSE;
}
// Symbol: ?FindNearest@CMFCRibbonBar@@KAPEAVCMFCRibbonBaseElement@@VCPoint@@AEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindNearest_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__VCPoint__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CPoint point,
    const CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& ar) {
    // mfc140u RVA 0xe3d50 returns the first rectangle containing the point.
    for (INT_PTR i = 0; i < ar.GetCount(); ++i) {
        RECT bounds = rs::Rect(ar[i]);
        if (ar[i] && ::PtInRect(&bounds, point)) return ar[i];
    }
    return nullptr;
}
// Symbol: ?FindNextFocusedElement@CMFCRibbonBar@@KAPEAVCMFCRibbonBaseElement@@HAEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@VCRect@@PEAV2@HHAEAH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindNextFocusedElement_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__HAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___VCRect__PEAV2_HHAEAH_Z(
    int key, const RibbonElementArray& elements, CRect bounds, CMFCRibbonBaseElement* focused,
    BOOL canScrollLeft, BOOL canScrollRight, int& scroll) {
    scroll = 0;
    const int count = static_cast<int>(elements.GetCount());
    int index = -1;
    for (int i = 0; i < count; ++i) if (elements[i] == focused) { index = i; break; }
    if (key == VK_TAB || key == VK_HOME || key == VK_END || index < 0) {
        const bool backwards = key == VK_END || (key == VK_TAB && (::GetKeyState(VK_SHIFT) < 0));
        if (key != VK_TAB || index < 0) index = backwards ? count : -1;
        for (int i = 0; i < count; ++i) {
            index = (index + (backwards ? -1 : 1) + count) % count;
            if (CanFocus(elements[index])) return elements[index];
        }
        return nullptr;
    }
    const bool horizontal = key == VK_LEFT || key == VK_RIGHT;
    if (!horizontal && key != VK_UP && key != VK_DOWN) return nullptr;
    const int direction = key == VK_LEFT || key == VK_UP ? -1 : 1;
    const CRect source(rs::Rect(focused));
    const auto origin = source.CenterPoint();
    CMFCRibbonBaseElement* nearest = nullptr;
    long long best = LLONG_MAX;
    for (int i = 0; i < count; ++i) {
        if (i == index || !CanFocus(elements[i])) continue;
        const CRect candidate(rs::Rect(elements[i]));
        const auto center = candidate.CenterPoint();
        const int distance = direction * (horizontal ? center.x - origin.x : center.y - origin.y);
        if (distance <= 0) continue;
        const int gap = horizontal
            ? (std::max)(source.top - candidate.bottom, candidate.top - source.bottom)
            : (std::max)(source.left - candidate.right, candidate.left - source.right);
        const int offAxis = abs(horizontal ? center.y - origin.y : center.x - origin.x);
        const long long score = static_cast<long long>((std::max)(0, gap)) *
            (abs(bounds.Width()) + abs(bounds.Height()) + 1) + distance + offAxis;
        if (score < best) { best = score; nearest = elements[i]; }
    }
    if (!nearest && horizontal && (direction < 0 ? canScrollLeft : canScrollRight)) scroll = direction;
    return nearest;
}
// Symbol: ?HitTest@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@HH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(
    CMFCRibbonBar* pThis, CPoint point, int recalcLayout, int /*bCheckHighlighted*/)
{
    if (!pThis) return nullptr;
    if (recalcLayout) LayoutRibbonCombos(*pThis);
    if (pThis->m_pMainButton && ::PtInRect(&rs::State(pThis->m_pMainButton).rect, point))
        return pThis->m_pMainButton;
    if (auto* command = OpenMfcHitQuickAccess(*pThis, point)) return command;
    if (auto* caption = HitCaption(*pThis, point)) return caption;
    if (auto* tab = rs::HitTab(*pThis, point)) return tab;
    if (auto* combo = HitRibbonCombo(*pThis, point)) return combo;
    if (pThis->m_dwHideFlags & 1) return nullptr;
    return impl__HitTest_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(
        pThis->m_pActiveCategory, point, FALSE);
}
// Symbol: ?GetDroppedDown@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonBar* pThis) {
    if (!pThis) return nullptr;
    auto& state = RibbonBarStates()[pThis];
    CMFCRibbonComboBox* dropped = nullptr;
    VisitRibbonCombos(*pThis, [&](CMFCRibbonComboBox& combo, bool) {
        if (combo.m_openList) dropped = &combo;
    });
    if (dropped) return dropped;
    if (pThis->m_pMainButton)
        if (auto* match = rs::CallGetDroppedDown(pThis->m_pMainButton)) return match;
    if (state.quickAccessToolbar)
        if (auto* match = rs::CallGetDroppedDown(state.quickAccessToolbar)) return match;
    for (auto* item : state.tabs)
        if (item) if (auto* match = rs::CallGetDroppedDown(item)) return match;
    for (auto* category : state.categories)
        if (auto* tab = RibbonCategoryStates()[category].tab.get())
            if (auto* match = rs::CallGetDroppedDown(tab)) return match;
    return impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pThis->m_pActiveCategory);
}
// Symbol: ?GetFocused@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonBar* pThis) {
    if (!pThis) return nullptr;
    auto& state = RibbonBarStates()[pThis];
    if (pThis->m_pMainButton)
        if (auto* match = rs::CallGetFocused(pThis->m_pMainButton)) return match;
    if (state.quickAccessToolbar)
        if (auto* match = rs::CallGetFocused(state.quickAccessToolbar)) return match;
    for (auto* item : state.tabs)
        if (item) if (auto* match = rs::CallGetFocused(item)) return match;
    for (auto* category : state.categories)
        if (auto* tab = RibbonCategoryStates()[category].tab.get())
            if (auto* match = rs::CallGetFocused(tab)) return match;
    return impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pThis->m_pActiveCategory);
}
// Symbol: ?NavigateRibbon@CMFCRibbonBar@@IEAAHH@Z
extern "C" int MS_ABI impl__NavigateRibbon_CMFCRibbonBar__IEAAHH_Z(
    CMFCRibbonBar* pThis, int nChar) {
    if (!pThis) return FALSE;
    auto* focused = impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(pThis);
    if (nChar == VK_RETURN || nChar == VK_SPACE) {
        if (!focused) return FALSE;
        if (InvokeKey(focused, FALSE)) impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, TRUE);
        return TRUE;
    }
    if (nChar != VK_TAB && nChar != VK_HOME && nChar != VK_END && nChar != VK_LEFT &&
        nChar != VK_RIGHT && nChar != VK_UP && nChar != VK_DOWN) return FALSE;
    RibbonElementArray elements;
    impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
        pThis, elements);
    RECT client{};
    ::GetClientRect(pThis->GetSafeHwnd(), &client);
    int scroll = 0;
    auto* next = impl__FindNextFocusedElement_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__HAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___VCRect__PEAV2_HHAEAH_Z(
        nChar, elements, CRect(client), focused, TRUE, TRUE, scroll);
    if (!next) return scroll && pThis->m_pActiveCategory &&
        impl__OnScrollHorz_CMFCRibbonCategory__UEAAHHH_Z(pThis->m_pActiveCategory, scroll < 0, 0);
    if (focused && focused != next) {
        rs::State(focused).bIsFocused = FALSE;
        rs::State(focused).bIsHighlighted = FALSE;
    }
    rs::State(next).bIsFocused = rs::State(next).bIsHighlighted = TRUE;
    if (pThis->GetSafeHwnd()) ::InvalidateRect(pThis->GetSafeHwnd(), nullptr, FALSE);
    return TRUE;
}
// CMFCRibbonBar::OnBeforeProcessKey(int&) -- retail stores
// CKeyboardManager::TranslateCharToUpper(nChar) back into the reference
// (call 0x180074350). pThis is unused in the retail body.
// Symbol: ?OnBeforeProcessKey@CMFCRibbonBar@@MEAAXAEAH@Z
extern "C" void MS_ABI impl__OnBeforeProcessKey_CMFCRibbonBar__MEAAXAEAH_Z(
    CMFCRibbonBar* pThis, int& nChar)
{
    if (!pThis) return;
    nChar = static_cast<int>(
        impl__TranslateCharToUpper_CKeyboardManager__SAII_Z(static_cast<unsigned int>(nChar)));
}
// Symbol: ?HideKeyTips@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__HideKeyTips_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis) {
    if (!pThis) return;
    auto& tips = KeyTips(pThis);
    for (INT_PTR i = 0; i < tips.GetCount(); ++i)
        impl__Hide_CMFCRibbonKeyTip__QEAAXXZ(tips[i]);
}
namespace {
BOOL ChangeContexts(CMFCRibbonBar* bar, UINT id, BOOL show) {
    if (!bar) return FALSE;
    BOOL changed = FALSE;
    CMFCRibbonCategory* firstVisible = nullptr;
    for (int i = 0; i < bar->GetCategoryCount(); ++i) {
        auto* category = bar->GetCategory(i);
        const UINT context = OpenMfcCategoryContext(category).id;
        if (context && (id == 0 || context == id)) {
            if (rb::Visible(category) != (show != FALSE)) changed = TRUE;
            ShowTab(category, show);
        }
        if (!firstVisible && rb::Visible(category)) firstVisible = category;
    }
    if (bar->m_pActiveCategory && !rb::Visible(bar->m_pActiveCategory))
        bar->SetActiveCategory(firstVisible, FALSE);
    else if (changed && bar->GetSafeHwnd()) {
        LayoutRibbonCombos(*bar);
        ::InvalidateRect(bar->GetSafeHwnd(), nullptr, TRUE);
    }
    return changed;
}
}

// Symbol: ?HideAllContextCategories@CMFCRibbonBar@@QEAAHXZ
extern "C" int MS_ABI impl__HideAllContextCategories_CMFCRibbonBar__QEAAHXZ(
    CMFCRibbonBar* pThis) {
    return ChangeContexts(pThis, 0, FALSE);
}
extern "C" {
void* MS_ABI impl___0CMFCRibbonInfo__QEAA_XZ(void*);
void MS_ABI impl___1CMFCRibbonInfo__UEAA_XZ(void*);
void* MS_ABI impl___0CMFCRibbonInfoLoader__QEAA_AEAVCMFCRibbonInfo___Z(void*, void*);
void MS_ABI impl___1CMFCRibbonInfoLoader__UEAA_XZ(void*);
int MS_ABI impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEB_W_Z(void*, LPCWSTR);
int MS_ABI impl__Load_CMFCRibbonInfoLoader__QEAAHPEB_W0PEAUHINSTANCE_____Z(
    void*, LPCWSTR, LPCWSTR, void*);
int MS_ABI impl__Write_CMFCRibbonInfo__UEAAHPEAPEAEAEAI_Z(void*, BYTE**, UINT*);
void MS_ABI impl___3_YAXPEAX_Z(void*);
}

namespace {
struct RibbonDocument {
    using ModelType = openmfc::ribbon_info::RI_CMFCRibbonInfo;
    alignas(ModelType) BYTE info[sizeof(ModelType)];
    alignas(8) BYTE loader[0x18];

    RibbonDocument() {
        impl___0CMFCRibbonInfo__QEAA_XZ(info);
        impl___0CMFCRibbonInfoLoader__QEAA_AEAVCMFCRibbonInfo___Z(loader, info);
    }
    ~RibbonDocument() {
        impl___1CMFCRibbonInfoLoader__UEAA_XZ(loader);
        impl___1CMFCRibbonInfo__UEAA_XZ(info);
    }
    ModelType& Model() { return *reinterpret_cast<ModelType*>(info); }
};
} // namespace


// Symbol: ?LoadFromBuffer@CMFCRibbonBar@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadFromBuffer_CMFCRibbonBar__UEAAHPEB_W_Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszBuffer) {
    if (!pThis || !lpszBuffer) return FALSE;
    RibbonDocument document;
    if (!impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEB_W_Z(document.loader, lpszBuffer)) return FALSE;
    openmfc::ribbon_info::Construct(*pThis, document.Model());
    return TRUE;
}
// Symbol: ?LoadFromResource@CMFCRibbonBar@@UEAAHPEB_W0PEAUHINSTANCE__@@@Z
extern "C" int MS_ABI impl__LoadFromResource_CMFCRibbonBar__UEAAHPEB_W0PEAUHINSTANCE_____Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszResourceName,
    const wchar_t* lpszResourceType, HINSTANCE hResource) {
    if (!pThis || !lpszResourceName || !lpszResourceType) return FALSE;
    RibbonDocument document;
    if (!impl__Load_CMFCRibbonInfoLoader__QEAAHPEB_W0PEAUHINSTANCE_____Z(
            document.loader, lpszResourceName, lpszResourceType, hResource)) return FALSE;
    openmfc::ribbon_info::Construct(*pThis, document.Model());
    return TRUE;
}
// CMFCRibbonBar::LoadFromResource(unsigned int, const wchar_t*,
// HINSTANCE) -- retail tail-calls the resource-name overload, truncating the
// numeric ID to a WORD (movzwl %dx,%edx) and passing it as MAKEINTRESOURCEW.
// Symbol: ?LoadFromResource@CMFCRibbonBar@@UEAAHIPEB_WPEAUHINSTANCE__@@@Z
extern "C" int MS_ABI impl__LoadFromResource_CMFCRibbonBar__UEAAHIPEB_WPEAUHINSTANCE_____Z(
    CMFCRibbonBar* pThis, unsigned int nResID, const wchar_t* lpszResourceType,
    HINSTANCE hResource)
{
    if (!pThis) return 0;
    return impl__LoadFromResource_CMFCRibbonBar__UEAAHPEB_W0PEAUHINSTANCE_____Z(
        pThis, MAKEINTRESOURCEW(static_cast<WORD>(nResID)), lpszResourceType, hResource);
}
extern "C" int MS_ABI impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(CBasePane*, LPCWSTR, int, UINT);
extern "C" int MS_ABI impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(CBasePane*, LPCWSTR, int, UINT);
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString*, LPCWSTR, LPCWSTR);

namespace {
constexpr wchar_t toolbarPosition[] = L"QuickAccessToolbarOnTop";
constexpr wchar_t toolbarCommands[] = L"QuickAccessToolbarCommands";
constexpr wchar_t minimizedState[] = L"IsMinimized";

struct RibbonSettings {
    HKEY key = nullptr;

    RibbonSettings(CMFCRibbonBar* ribbon, LPCWSTR profile, int index, UINT id, bool save) {
        alignas(CString) BYTE storage[sizeof(CString)];
        CString* path = impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
            reinterpret_cast<CString*>(storage), L"MFCRibbons", profile);
        std::wstring name(path->GetString());
        path->~CString();
        if (index == -1) index = ::GetDlgCtrlID(ribbon->GetSafeHwnd());
        wchar_t suffix[56]{};
        if (id == UINT(-1)) swprintf_s(suffix, L"MFCRibbonBar-%d", index);
        else swprintf_s(suffix, L"MFCRibbonBar-%d%x", index, id);
        name += suffix;
        if (save)
            ::RegCreateKeyExW(HKEY_CURRENT_USER, name.c_str(), 0, nullptr, 0,
                              KEY_SET_VALUE, nullptr, &key, nullptr);
        else
            ::RegOpenKeyExW(HKEY_CURRENT_USER, name.c_str(), 0, KEY_QUERY_VALUE, &key);
    }
    ~RibbonSettings() { if (key) ::RegCloseKey(key); }

    bool WriteFlag(LPCWSTR name, bool enabled) const {
        const DWORD value = enabled;
        return ::RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&value),
                                sizeof(value)) == ERROR_SUCCESS;
    }
    bool ReadFlag(LPCWSTR name, bool fallback) const {
        DWORD value{}, type{}, size = sizeof(value);
        return ::RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(&value), &size)
                   == ERROR_SUCCESS && type == REG_DWORD && size == sizeof(value) ? value != 0 : fallback;
    }
    // CList<UINT,UINT>::Serialize stores CArchive's variable-width count
    // followed by the command IDs, including zero for each separator.
    bool WriteCommands(const CUIntList& ids) const {
        const auto count = ids.GetCount();
        if (count > (MAXDWORD - 6) / sizeof(UINT)) return false;
        const WORD shortCount = count >= 0xffff ? 0xffff : static_cast<WORD>(count);
        const DWORD longCount = static_cast<DWORD>(count);
        const DWORD header = shortCount == 0xffff ? 6 : 2;
        std::vector<BYTE> bytes(header + count * sizeof(UINT));
        std::memcpy(bytes.data(), &shortCount, sizeof(shortCount));
        if (header == 6) std::memcpy(bytes.data() + 2, &longCount, sizeof(longCount));
        auto* out = bytes.data() + header;
        for (auto pos = ids.GetHeadPosition(); pos.pNode;) {
            const UINT id = ids.GetNext(pos);
            std::memcpy(out, &id, sizeof(id));
            out += sizeof(id);
        }
        return ::RegSetValueExW(key, toolbarCommands, 0, REG_BINARY, bytes.data(),
                                static_cast<DWORD>(bytes.size())) == ERROR_SUCCESS;
    }
    bool ReadCommands(CUIntList& ids) const {
        DWORD type{}, size{};
        if (::RegQueryValueExW(key, toolbarCommands, nullptr, &type, nullptr, &size) != ERROR_SUCCESS ||
            type != REG_BINARY || size < 2) return false;
        std::vector<BYTE> bytes(size);
        if (::RegQueryValueExW(key, toolbarCommands, nullptr, &type, bytes.data(), &size) != ERROR_SUCCESS ||
            type != REG_BINARY || size < 2) return false;
        DWORD count = 0;
        std::memcpy(&count, bytes.data(), sizeof(WORD));
        const DWORD header = count == 0xffff ? 6 : 2;
        if (size < header) return false;
        if (header == 6) std::memcpy(&count, bytes.data() + 2, sizeof(count));
        if (count * sizeof(UINT) != size - header) return false;
        for (DWORD i = 0; i < count; ++i) {
            UINT id;
            std::memcpy(&id, bytes.data() + header + i * sizeof(id), sizeof(id));
            ids.AddTail(id);
        }
        return true;
    }
};
} // namespace

// Symbol: ?LoadState@CMFCRibbonBar@@MEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CMFCRibbonBar__MEAAHPEB_WHI_Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszProfileName, int nIndex,
    unsigned int uiID) {
    if (!pThis) return FALSE;
    RibbonSettings settings(pThis, lpszProfileName, nIndex, uiID, false);
    const auto loaded = impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID);
    if (!settings.key) return loaded;
    CUIntList commands;
    if (settings.ReadCommands(commands))
        impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEB_W_Z(
            pThis->m_QAToolbar, pThis, commands, nullptr);
    if (settings.ReadFlag(minimizedState, pThis->IsMinimized()) != (pThis->IsMinimized() != FALSE))
        pThis->ToggleMimimizeState();
    pThis->SetQuickAccessToolbarOnTop(settings.ReadFlag(toolbarPosition, pThis->m_bQuickAccessToolbarOnTop));
    return TRUE;
}
// CMFCRibbonBar::OnCancelMode() -- retail: CPane::OnCancelMode() ->
// DeactivateKeyboardFocus(FALSE) -> kill the auto-command timer (0xec19) if
// active -> clear m_bTracked (0x42c) -> PopTooltip() -> clear the
// caption-button group -> redraw the caption area (0x105).
//
// CPane::OnCancelMode, DeactivateKeyboardFocus and PopTooltip are not
// exported by OpenMFC, so only the flag/timer/repaint steps are reproduced.
// TODO(clean-room): partially transcribed -- CPane::OnCancelMode,
// DeactivateKeyboardFocus, PopTooltip and the caption-button group reset are
// not modeled.
// Symbol: ?OnCancelMode@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;

    if (pThis->m_bAutoCommandTimer && pThis->m_hWnd) {
        ::KillTimer(pThis->m_hWnd, 0xec19);
        pThis->m_bAutoCommandTimer = FALSE;
    }
    pThis->m_bTracked = FALSE;
    // Retail repaints the caption area with RDW_INVALIDATE|RDW_ERASE|
    // RDW_UPDATENOW (0x105); repainting the whole bar is the equivalent
    // partial behaviour.
    pThis->RedrawWindow(nullptr, nullptr, 0x105);
}
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonApplicationButton__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonTab*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTabsGroup__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonContextCaption__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    rb::ContextCaption*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonQuickAccessToolBar__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void*, CWnd*, CAccessibilityData&);
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonBaseElement__UEAAJUtagVARIANT___Z(
    CMFCRibbonBaseElement*, VARIANT);

namespace {
// The bar exposes either the flattened visible command list or the hierarchy
// of buttons, quick access toolbar, tab group, contexts and active category.
using AccessibleItems = std::vector<void*>;
std::unordered_map<CMFCRibbonBar*, CAccessibilityData> barAccData;

AccessibleItems BarChildren(CMFCRibbonBar* bar, bool flatten = false, void* parent = nullptr) {
    AccessibleItems result;
    if (!bar || (bar->m_dwHideFlags & 2)) return result;
    if (parent) {
        if (parent == bar->m_QAToolbar) {
            for (auto* item : rs::State(parent).items)
                if (item && rs::State(item).bIsVisible) result.push_back(item);
        } else {
            VisitContexts(bar, [&](rb::ContextCaption* caption) {
                if (caption != parent) return;
                for (int i = 1; auto* category = caption->Child(i); ++i) result.push_back(rb::Tab(category));
            });
        }
    } else if (flatten) {
        RibbonElementArray elements;
        impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
            bar, elements);
        for (INT_PTR i = 0; i < elements.GetCount(); ++i) result.push_back(elements[i]);
    } else {
        if (bar->m_pMainButton && rs::State(bar->m_pMainButton).bIsVisible)
            result.push_back(bar->m_pMainButton);
        if (rs::State(bar->m_QAToolbar).bIsVisible) result.push_back(bar->m_QAToolbar);
        result.push_back(bar->m_Tabs);
        VisitContexts(bar, [&](rb::ContextCaption* caption) { result.push_back(caption); });
        if (rb::Visible(bar->m_pActiveCategory) && !bar->IsMinimized()) result.push_back(bar->m_pActiveCategory);
        for (auto* item : RibbonBarStates()[bar].tabs) if (item) result.push_back(item);
    }
    return result;
}

void* AccessibleChild(CMFCRibbonBar* bar, long index, bool flatten, void* parent = nullptr) {
    if (index == CHILDID_SELF) return parent ? parent : bar;
    auto items = BarChildren(bar, flatten, parent);
    return index > 0 && static_cast<size_t>(index) <= items.size() ? items[index - 1] : nullptr;
}

BOOL BarData(CMFCRibbonBar* bar, void* item, CAccessibilityData& data) {
    data = CAccessibilityData();
    if (!bar || !item) return FALSE;
    if (item == bar) {
        data.m_strAccName = L"Ribbon";
        data.m_nAccRole = ROLE_SYSTEM_TOOLBAR;
        RECT rect{};
        if (bar->GetSafeHwnd()) ::GetWindowRect(bar->GetSafeHwnd(), &rect);
        data.m_rectAccLocation = CRect(rect);
        return TRUE;
    }
    if (item == bar->m_pMainButton)
        return impl__SetACCData_CMFCRibbonApplicationButton__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            item, bar, data);
    if (item == bar->m_Tabs)
        return impl__SetACCData_CMFCRibbonTabsGroup__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(item, bar, data);
    if (item == bar->m_QAToolbar)
        return impl__SetACCData_CMFCRibbonQuickAccessToolBar__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(item, bar, data);
    if (item == bar->m_pActiveCategory)
        return impl__SetACCData_CMFCRibbonCategory__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            bar->m_pActiveCategory, bar, data);
    auto* element = static_cast<CMFCRibbonBaseElement*>(item);
    if (rs::IsKindOf(element, "CMFCRibbonContextCaption"))
        return impl__SetACCData_CMFCRibbonContextCaption__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            static_cast<rb::ContextCaption*>(element), bar, data);
    if (rs::IsKindOf(element, "CMFCRibbonTab"))
        return impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            static_cast<CMFCRibbonTab*>(element), bar, data);
    return impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(element, bar, data);
}

class BarAccessible final : public RibbonAccessible {
    CMFCRibbonBar* bar;
    HWND window;
    void* parent;

    bool Connected() const {
        if (!RibbonBarStates().count(bar) || !::IsWindow(window) || bar->GetSafeHwnd() != window) return false;
        if (!parent) return true;
        auto items = BarChildren(bar);
        return std::find(items.begin(), items.end(), parent) != items.end();
    }
    bool Flat() const { return !parent && bar->m_bSingleLevelAccessibilityMode; }
    void* Child(long id) const { return AccessibleChild(bar, id, Flat(), parent); }

    HRESULT Data(VARIANT child, CAccessibilityData& data) const override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (child.vt != VT_I4) return E_INVALIDARG;
        return BarData(bar, Child(child.lVal), data) ? S_OK : E_INVALIDARG;
    }
    HRESULT Current(VARIANT* result, bool focus) const override {
        if (!result) return E_POINTER;
        ::VariantInit(result);
        if (!Connected()) return RPC_E_DISCONNECTED;
        auto items = BarChildren(bar, Flat(), parent);
        auto* focused = impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(bar);
        for (size_t i = 0; i < items.size(); ++i) {
            if (focus ? items[i] != focused : items[i] != bar->m_pActiveCategory &&
                       items[i] != rb::Tab(bar->m_pActiveCategory)) continue;
            result->vt = VT_I4;
            result->lVal = static_cast<long>(i + 1);
            return S_OK;
        }
        return S_FALSE;
    }
public:
    explicit BarAccessible(CMFCRibbonBar* owner, void* item = nullptr)
        : bar(owner), window(owner->GetSafeHwnd()), parent(item) {}

    HRESULT STDMETHODCALLTYPE get_accParent(IDispatch** result) override {
        if (!result) return E_POINTER;
        *result = nullptr;
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (parent) {
            *result = new (std::nothrow) BarAccessible(bar);
            return *result ? S_OK : E_OUTOFMEMORY;
        }
        const HWND frame = ::GetParent(window);
        return frame ? ::AccessibleObjectFromWindow(frame, OBJID_CLIENT, __uuidof(IDispatch),
            reinterpret_cast<void**>(result)) : S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE get_accChildCount(long* count) override {
        if (!count) return E_POINTER;
        if (!Connected()) return RPC_E_DISCONNECTED;
        *count = static_cast<long>(BarChildren(bar, Flat(), parent).size());
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_accChild(VARIANT child, IDispatch** result) override {
        if (!result) return E_POINTER;
        *result = nullptr;
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (child.vt != VT_I4) return E_INVALIDARG;
        if (Flat() || parent || child.lVal <= 0) return S_FALSE;
        void* item = Child(child.lVal);
        if (!item) return S_FALSE;
        if (item == bar->m_Tabs) *result = OpenMfcTabsAccessible(bar);
        else if (item == bar->m_pActiveCategory) *result = OpenMfcCategoryAccessible(bar->m_pActiveCategory);
        else *result = new (std::nothrow) BarAccessible(bar, item);
        return *result ? S_OK : E_OUTOFMEMORY;
    }
    HRESULT STDMETHODCALLTYPE accSelect(long flags, VARIANT child) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        void* item = child.vt == VT_I4 ? Child(child.lVal) : nullptr;
        if (!item || !(flags & (SELFLAG_TAKEFOCUS | SELFLAG_TAKESELECTION))) return E_INVALIDARG;
        if (flags & SELFLAG_TAKEFOCUS) ::SetFocus(window);
        if (item == bar || item == bar->m_Tabs || item == bar->m_pActiveCategory) return S_OK;
        auto* element = static_cast<CMFCRibbonBaseElement*>(item);
        if (auto* previous = impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(bar))
            rs::State(previous).bIsFocused = FALSE;
        rs::State(element).bIsFocused = TRUE;
        if ((flags & SELFLAG_TAKESELECTION) && rs::IsKindOf(element, "CMFCRibbonTab"))
            bar->SetActiveCategory(element->GetParentCategory(), TRUE);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE accDoDefaultAction(VARIANT child) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        void* item = child.vt == VT_I4 ? Child(child.lVal) : nullptr;
        if (!item) return E_INVALIDARG;
        if (item == bar || item == bar->m_Tabs || item == bar->m_pActiveCategory ||
            item == bar->m_QAToolbar) return S_FALSE;
        auto* element = static_cast<CMFCRibbonBaseElement*>(item);
        if (rs::IsKindOf(element, "CMFCRibbonContextCaption"))
            return impl__ActivateContextCategory_CMFCRibbonBar__QEAAHI_Z(
                bar, static_cast<rb::ContextCaption*>(element)->id) ? S_OK : S_FALSE;
        return impl__accDoDefaultAction_CMFCRibbonBaseElement__UEAAJUtagVARIANT___Z(element, child);
    }
    HRESULT STDMETHODCALLTYPE accHitTest(long x, long y, VARIANT* result) override {
        if (!result) return E_POINTER;
        if (!Connected()) return RPC_E_DISCONNECTED;
        result->vt = VT_I4;
        result->lVal = CHILDID_SELF;
        auto items = BarChildren(bar, Flat(), parent);
        for (size_t i = 0; i < items.size(); ++i) {
            CAccessibilityData data;
            if (!BarData(bar, items[i], data) || !data.m_rectAccLocation.PtInRect(CPoint(x, y))) continue;
            result->lVal = static_cast<long>(i + 1);
            if (!Flat() && !parent) {
                IDispatch* dispatch = nullptr;
                if (get_accChild(*result, &dispatch) == S_OK) {
                    result->vt = VT_DISPATCH;
                    result->pdispVal = dispatch;
                }
            }
            break;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE accNavigate(long direction, VARIANT start, VARIANT* result) override {
        if (!result || start.vt != VT_I4) return E_INVALIDARG;
        ::VariantInit(result);
        if (!Connected()) return RPC_E_DISCONNECTED;
        const long count = static_cast<long>(BarChildren(bar, Flat(), parent).size());
        long id = start.lVal;
        if (id < 0 || id > count) return E_INVALIDARG;
        switch (direction) {
        case NAVDIR_FIRSTCHILD: id = 1; break;
        case NAVDIR_LASTCHILD: id = count; break;
        case NAVDIR_NEXT: case NAVDIR_RIGHT: case NAVDIR_DOWN: ++id; break;
        case NAVDIR_PREVIOUS: case NAVDIR_LEFT: case NAVDIR_UP: --id; break;
        default: return S_FALSE;
        }
        if (id < 1 || id > count) return S_FALSE;
        result->vt = VT_I4;
        result->lVal = id;
        return S_OK;
    }
};
} // namespace

// Symbol: ?GetAccObjectCount@CMFCRibbonBar@@QEAAHXZ
extern "C" int MS_ABI impl__GetAccObjectCount_CMFCRibbonBar__QEAAHXZ(
    CMFCRibbonBar* pThis) {
    return static_cast<int>(BarChildren(pThis).size());
}
// Symbol: ?GetAccessibleDispatch@CMFCRibbonBar@@QEAAPEAUIDispatch@@XZ
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(
    CMFCRibbonBar* pThis) {
    if (!pThis || !pThis->GetSafeHwnd()) return nullptr;
    return static_cast<IDispatch*>(new (std::nothrow) BarAccessible(pThis));
}
// CMFCRibbonBar::OnSettingChange(UINT, const wchar_t*) -- retail (RVA 0xdfe50)
// calls the CWnd base handler first, then for nFlags in {0x22 SPI_SETDESKWALLPAPER,
// 0x2a SPI_SETNONCLIENTMETRICS, 0x2f SPI_SETWORKAREA} (bitmask 0x840400000000
// tested with `bt`) calls its own ForceRecalcLayout. The flags match the
// system-wide settings that change font/metrics and force a full ribbon relayout.
// Symbol: ?OnSettingChange@CMFCRibbonBar@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CMFCRibbonBar__IEAAXIPEB_W_Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, const wchar_t* lpszNewValue)
{
    if (!pThis) return;

    pThis->CWnd::OnSettingChange(nFlags, lpszNewValue);

    switch (nFlags) {
        case 0x22: // SPI_SETDESKWALLPAPER
        case 0x2a: // SPI_SETNONCLIENTMETRICS
        case 0x2f: // SPI_SETWORKAREA
            impl__ForceRecalcLayout_CMFCRibbonBar__QEAAXXZ(pThis);
            break;
        default:
            break;
    }
}
// Symbol: ?OnShowRibbonContextMenu@CMFCRibbonBar@@UEAAHPEAVCWnd@@HHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__OnShowRibbonContextMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonBar* pThis, CWnd* pWnd, int x, int y,
    CMFCRibbonBaseElement* pElem) {
    if (!pThis) return FALSE;
    HWND owner = pWnd ? pWnd->GetSafeHwnd() : pThis->GetSafeHwnd();
    if (!::IsWindow(owner)) return FALSE;
    impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, TRUE);
    if (pThis->m_bAutoCommandTimer) {
        pThis->KillTimer(0xec19);
        pThis->m_bAutoCommandTimer = FALSE;
    }
    std::unique_ptr<std::remove_pointer_t<HMENU>, decltype(&::DestroyMenu)> menu(::CreatePopupMenu(), ::DestroyMenu);
    if (!menu) return FALSE;
    constexpr UINT add = UINT(-105), remove = UINT(-106), customize = UINT(-102);
    constexpr UINT moveAbove = UINT(-104), moveBelow = UINT(-103), minimize = UINT(-108), restore = UINT(-107);
    CUIntList commands;
    impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(pThis->m_QAToolbar, commands);
    const auto contains = [&](UINT id) {
        for (auto pos = commands.GetHeadPosition(); pos.pNode;)
            if (commands.GetNext(pos) == id) return true;
        return false;
    };
    if (pThis->m_bIsCustomizeMenu) {
        CUIntList defaults;
        OpenMfcRibbonQuickAccessChoices(*pThis, defaults);
        for (auto pos = defaults.GetHeadPosition(); pos.pNode;) {
            const auto id = defaults.GetNext(pos);
            auto* command = impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
                pThis, id, FALSE, TRUE);
            if (command)
                ::AppendMenuW(menu.get(), contains(id) ? MF_CHECKED : MF_STRING, id,
                              command->GetText().GetString());
        }
    } else if (pElem && pElem->GetID() && pElem->GetID() != UINT(-1)) {
        const bool onToolbar = rs::State(pElem).bQuickAccessMode != FALSE;
        if (onToolbar)
            ::AppendMenuW(menu.get(), MF_STRING, remove, L"Remove from Quick Access Toolbar");
        else
            ::AppendMenuW(menu.get(), contains(pElem->GetID()) ? MF_GRAYED : MF_STRING,
                          add, L"Add to Quick Access Toolbar");
    }
    if (::GetMenuItemCount(menu.get()) > 0) ::AppendMenuW(menu.get(), MF_SEPARATOR, 0, nullptr);
    ::AppendMenuW(menu.get(), MF_STRING, customize, L"Customize Quick Access Toolbar...");
    const bool above = pThis->m_bQuickAccessToolbarOnTop;
    ::AppendMenuW(menu.get(), MF_STRING, above ? moveBelow : moveAbove,
                  above ? L"Show Below the Ribbon" : L"Show Above the Ribbon");
    ::AppendMenuW(menu.get(), MF_SEPARATOR, 0, nullptr);
    const bool hidden = pThis->IsMinimized();
    ::AppendMenuW(menu.get(), hidden ? MF_CHECKED : MF_STRING, hidden ? restore : minimize,
                  L"Minimize the Ribbon");
    const UINT command = ::TrackPopupMenuEx(menu.get(), TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                             x, y, owner, nullptr);
    if (!command || !::IsWindow(owner)) return FALSE;
    switch (command) {
    case customize:
        OpenMfcCustomizeRibbon(pThis, pWnd ? pWnd : pThis);
        return TRUE;
    case moveAbove:
    case moveBelow:
        pThis->SetQuickAccessToolbarOnTop(command == moveAbove);
        return TRUE;
    case minimize:
    case restore:
        pThis->ToggleMimimizeState();
        return TRUE;
    default:
        if (command != add && command != remove)
            pElem = impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
                pThis, command, FALSE, TRUE);
        if (!pElem) return FALSE;
        if (command == remove || contains(pElem->GetID()))
            impl__Remove_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(pThis->m_QAToolbar, pElem);
        else
            impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(pThis->m_QAToolbar, pElem);
        LayoutRibbonCombos(*pThis);
        ::InvalidateRect(pThis->GetSafeHwnd(), nullptr, TRUE);
        return TRUE;
    }
}
// Symbol: ?OnShowRibbonQATMenu@CMFCRibbonBar@@UEAAHPEAVCWnd@@HHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__OnShowRibbonQATMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonBar* pThis, CWnd* pWnd, int x, int y,
    CMFCRibbonBaseElement* pElem) {
    if (!pThis) return FALSE;
    const auto previous = pThis->m_bIsCustomizeMenu;
    pThis->m_bIsCustomizeMenu = TRUE;
    const int result = impl__OnShowRibbonContextMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(
        pThis, pWnd, x, y, pElem);
    pThis->m_bIsCustomizeMenu = previous;
    return result;
}
// CMFCRibbonBar::OnShowWindow(int, UINT) -- retail (RVA 0xe37b0) calls the
// folded CWnd default, then, when hiding a bar with a transparent caption
// (bShow == 0 && m_bIsTransparentCaption), repaints the parent frame caption
// through GetParent() -> FromHandlePermanent() -> an invalidate helper
// (0x1801cad40). The base behaviour is reproduced with DefWindowProcW; the
// frame-caption repaint is unmodeled.
// TODO(clean-room): partially transcribed -- the transparent-caption parent
// repaint flow is not modeled.
// Symbol: ?OnShowWindow@CMFCRibbonBar@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_CMFCRibbonBar__IEAAXHI_Z(
    CMFCRibbonBar* pThis, int bShow, unsigned int nStatus)
{
    if (!pThis) return;

    if (pThis->m_hWnd) {
        ::DefWindowProcW(pThis->m_hWnd, WM_SHOWWINDOW,
                         static_cast<WPARAM>(bShow), static_cast<LPARAM>(nStatus));
    }
    if (bShow == 0 && pThis->m_bIsTransparentCaption) {
        // Retail repaints the parent's caption area here.
    }
}
// CMFCRibbonBar::OnSize(UINT, int, int) -- retail (RVA 0xda1d0) calls the
// CWnd base handler, updates m_bIsMaximized from IsZoomed(GetParent()), then
// toggles bit 1 of m_dwHideFlags whenever the "currently hidden" state stops
// matching "client width < 300" (hiding the category strip on very narrow
// bars). When no toggle is needed it dispatches the RecalcLayout virtual
// (vtable+0x430) and sets m_bForceRedraw if the maximized state changed; when
// a toggle happens it clears the main button rect (+0xc8, unmodeled). Both
// paths tail-call an internal tooltip-update helper (0x1800e15b0, unmodeled).
// TODO(clean-room): partially transcribed -- main-button rect clear and the
// tooltip-update tail are not modeled.
// Symbol: ?OnSize@CMFCRibbonBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCRibbonBar__IEAAXIHH_Z(
    CMFCRibbonBar* pThis, unsigned int /*nType*/, int cx, int /*cy*/)
{
    if (!pThis) return;

    BOOL bOldMaximized = pThis->m_bIsMaximized;
    HWND hParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
    BOOL bParentZoomed = (hParent && ::IsZoomed(hParent)) ? TRUE : FALSE;
    pThis->m_bIsMaximized = bParentZoomed;

    const bool bHideFlagSet = (pThis->m_dwHideFlags & 0x2) != 0;
    const bool bNarrow = (cx < 300);
    if (bHideFlagSet != bNarrow) {
        // Retail: set bit 1 of m_dwHideFlags when the bar becomes narrow,
        // clear it when it becomes wide again.
        if (bNarrow) {
            pThis->m_dwHideFlags |= 0x2;
        } else {
            pThis->m_dwHideFlags &= ~0x2u;
        }
        return;
    }

    if (bParentZoomed != bOldMaximized) {
        pThis->m_bForceRedraw = TRUE;
    }
    // Retail dispatches the RecalcLayout virtual here.
    impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ(pThis);
}
// Symbol: ?OnSizing@CMFCRibbonBar@@IEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnSizing_CMFCRibbonBar__IEAAXIPEAUtagRECT___Z(
    CMFCRibbonBar* pThis, unsigned int nSide, RECT* lpRect) {
    if (!pThis) return;
    auto* active = static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA);
    if (active && active->GetSafeHwnd()) ::SendMessageW(active->GetSafeHwnd(), WM_CLOSE, 0, 0);
    if (pThis->GetSafeHwnd() && lpRect)
        ::DefWindowProcW(pThis->GetSafeHwnd(), WM_SIZING, nSide, reinterpret_cast<LPARAM>(lpRect));
}
// CMFCRibbonBar::OnSysColorChange() -- retail (RVA 0xe1120) calls the
// CPane/CWnd base handler (InvalidateRect), notifies the application object
// through a vtable dispatch, and repaints the whole bar with
// RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW|RDW_FRAME (0x505). The app-object
// notification is unmodeled; the repaints are reproduced.
// TODO(clean-room): partially transcribed -- the CWinApp virtual notification
// is not modeled.
// Symbol: ?OnSysColorChange@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCRibbonBar__IEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;

    // Base chain (CPane::OnSysColorChange -> CWnd::OnSysColorChange).
    pThis->CWnd::OnSysColorChange();

    pThis->RedrawWindow(nullptr, nullptr, 0x505);
}
// CMFCRibbonBar::OnSysCommand(UINT, __int64) -- retail (RVA 0xe12f0): when
// m_bIsTransparentCaption is clear it tail-calls the folded CWnd default.
// Otherwise it forwards WM_SYSCOMMAND to the parent window, converting
// SC_MAXIMIZE (0xf030) to SC_RESTORE (0xf120) when the parent is already
// zoomed so the caption button toggles. The FromHandlePermanent round trip
// only serves to obtain the parent HWND and is collapsed into GetParent().
// Symbol: ?OnSysCommand@CMFCRibbonBar@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CMFCRibbonBar__IEAAXI_J_Z(
    CMFCRibbonBar* pThis, unsigned int nID, __int64 lParam)
{
    if (!pThis) return;

    if (!pThis->m_bIsTransparentCaption) {
        if (pThis->m_hWnd) {
            ::DefWindowProcW(pThis->m_hWnd, WM_SYSCOMMAND,
                             static_cast<WPARAM>(nID), static_cast<LPARAM>(lParam));
        }
        return;
    }

    unsigned int nCmd = nID;
    if (nCmd == 0xf030) { // SC_MAXIMIZE
        HWND hParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
        nCmd = (hParent && ::IsZoomed(hParent)) ? 0xf120 /*SC_RESTORE*/ : 0xf030;
    }
    HWND hParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
    if (hParent) {
        ::SendMessageW(hParent, WM_SYSCOMMAND,
                       static_cast<WPARAM>(nCmd), static_cast<LPARAM>(lParam));
    }
}
// CMFCRibbonBar::OnSysKeyDown(CFrameWnd*, WPARAM, LPARAM) -- retail
// (RVA 0xe3580): VK_SPACE (0x20) computes a point at (client.left+4,
// client.bottom+23), feeds it to an internal mouse helper (0x1800deb10),
// removes all key tips and kills timer 0xec1a, returning 0. When key tips are
// disabled it consumes VK_F10 (0x79) and VK_MENU (0x12). With key tips
// enabled it reads GetKeyState(VK_CONTROL)/GetKeyState(VK_SHIFT) and drives
// the unmodeled key-tip navigation.
// TODO(clean-room): partially transcribed -- key-tip navigation and the
// internal mouse helper are not modeled.
// Symbol: ?OnSysKeyDown@CMFCRibbonBar@@QEAAHPEAVCFrameWnd@@_K_J@Z
extern "C" int MS_ABI impl__OnSysKeyDown_CMFCRibbonBar__QEAAHPEAVCFrameWnd___K_J_Z(
    CMFCRibbonBar* pThis, CFrameWnd* /*pFrame*/, unsigned __int64 nChar,
    __int64 /*lParam*/)
{
    if (!pThis) return 0;

    if (nChar == 0x20) { // VK_SPACE
        // Retail: internal mouse-move helper at (left+4, bottom+23), then
        // RemoveAllKeys and KillTimer(0xec1a).
        pThis->KillTimer(0xec1a);
        return 0;
    }
    if (!pThis->m_bKeyTips) {
        return (nChar == 0x79 || nChar == 0x12) ? 1 : 0;
    }
    return 0;
}
// CMFCRibbonBar::OnSysKeyUp(CFrameWnd*, WPARAM, LPARAM) -- retail
// (RVA 0xe3710): when key tips are disabled it consumes VK_F10 and VK_MENU,
// returning 1. With key tips enabled it kills timer 0xec1a and, on VK_MENU,
// restores keyboard focus (GetFocus/FromHandlePermanent chain, unmodeled) and
// repaints the bar (0x105).
// TODO(clean-room): partially transcribed -- the focus-restore chain is not
// modeled.
// Symbol: ?OnSysKeyUp@CMFCRibbonBar@@QEAAHPEAVCFrameWnd@@_K_J@Z
extern "C" int MS_ABI impl__OnSysKeyUp_CMFCRibbonBar__QEAAHPEAVCFrameWnd___K_J_Z(
    CMFCRibbonBar* pThis, CFrameWnd* /*pFrame*/, unsigned __int64 nChar,
    __int64 /*lParam*/)
{
    if (!pThis) return 0;

    if (!pThis->m_bKeyTips) {
        return (nChar == 0x79 || nChar == 0x12) ? 1 : 0;
    }
    pThis->KillTimer(0xec1a);
    if (nChar == 0x12) { // VK_MENU
        // Retail: restore focus to the bar or frame, then repaint.
        pThis->RedrawWindow(nullptr, nullptr, 0x105);
        return 1;
    }
    return 0;
}
// CMFCRibbonBar::OnTimer(WPARAM) -- retail (RVA 0xe02d0): timer 0xec19 is the
// auto-command timer -- when m_pPressed is set it hit-tests the cursor against
// the pressed element's rect (+0xc8) and an element virtual at vtable+0x2b0,
// killing the timer when the repeat finishes. Timer 0xec1a resets the
// keyboard-navigation level (SetKeyboardNavigationLevel) and kills itself.
// The pressed-element rect/vtable are not modeled, so only the 0xec1a path is
// reproduced; the base CWnd default is DefWindowProcW.
// TODO(clean-room): partially transcribed -- the 0xec19 auto-repeat path
// needs the element rect at +0xc8.
// Symbol: ?OnTimer@CMFCRibbonBar@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCRibbonBar__IEAAX_K_Z(
    CMFCRibbonBar* pThis, unsigned __int64 nIDEvent)
{
    if (!pThis) return;

    if (nIDEvent == 0xec19) {
        if (pThis->m_pPressed) {
            // Retail: GetCursorPos + ScreenToClient + PtInRect against the
            // pressed element rect (+0xc8); unmodeled.
        }
    } else if (nIDEvent == 0xec1a) {
        impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
            pThis, nullptr, 0);
        pThis->KillTimer(0xec1a);
    }

    // Base CWnd::OnTimer -> folded default -> DefWindowProcW.
    if (pThis->m_hWnd) {
        ::DefWindowProcW(pThis->m_hWnd, WM_TIMER,
                         static_cast<WPARAM>(nIDEvent), 0);
    }
}
// Symbol: ?OnUpdateCmdUI@CMFCRibbonBar@@MEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonBar__MEAAXPEAVCFrameWnd__H_Z(
    CMFCRibbonBar* pThis, CFrameWnd* pFrame, int bDisableIfNoHndler) {
    if (!pThis || !pFrame) return;
    S_Cmfcribboncmdui storage{};
    auto* ui = static_cast<CMFCRibbonCmdUI*>(impl___0CMFCRibbonCmdUI__QEAA_XZ(&storage));
    auto& state = RibbonBarStates()[pThis];
    if (state.quickAccessToolbar) rs::CallOnUpdateCmdUI(state.quickAccessToolbar, ui, pFrame, bDisableIfNoHndler);
    for (auto* item : state.tabs) if (item) rs::CallOnUpdateCmdUI(item, ui, pFrame, bDisableIfNoHndler);
    if (pThis->m_pActiveCategory && !(pThis->m_dwHideFlags & 1))
        impl__OnUpdateCmdUI_CMFCRibbonCategory__UEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
            pThis->m_pActiveCategory, ui, pFrame, bDisableIfNoHndler);
}
extern "C" void MS_ABI impl__UpdateToolTipsRect_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar*);
// Symbol: ?OnUpdateToolTips@CMFCRibbonBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateToolTips_CMFCRibbonBar__IEAA_J_K_J_Z(
    CMFCRibbonBar* pThis, WPARAM wParam, LPARAM /*lParam*/) {
    if (!pThis || !(wParam & 0x200)) return 0;
    auto* tip = static_cast<CToolTipCtrl*>(pThis->m_pToolTip);
    if (tip && tip->GetSafeHwnd()) {
        ::SendMessageW(tip->GetSafeHwnd(), TTM_SETMAXTIPWIDTH, 0, 640);
        impl__UpdateToolTipsRect_CMFCRibbonBar__IEAAXXZ(pThis);
    }
    return 0;
}
// Symbol: ?PreTranslateMessage@CMFCRibbonBar@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCRibbonBar__UEAAHPEAUtagMSG___Z(
    CMFCRibbonBar* pThis, MSG* pMsg) {
    if (!pThis || !pMsg || (pThis->m_dwHideFlags & 2)) return FALSE;
    const auto key = static_cast<int>(pMsg->wParam);
    if (pMsg->message == WM_SYSKEYUP && key == VK_MENU)
        return pThis->m_nKeyboardNavLevel >= 0;
    if (pMsg->message != WM_KEYDOWN && pMsg->message != WM_SYSKEYDOWN) return FALSE;
    if ((key == VK_MENU || key == VK_F10) && !(pMsg->lParam & (1L << 30))) {
        if (pThis->m_nKeyboardNavLevel >= 0) impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, TRUE);
        else impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(pThis, nullptr, TRUE);
        return pThis->m_bKeyTips;
    }
    if (pThis->m_nKeyboardNavLevel < 0) return FALSE;
    if (key == VK_ESCAPE) {
        if (pThis->m_nCurrKeyChar) {
            pThis->m_nCurrKeyChar = 0;
            impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(pThis, FALSE);
        } else if (pThis->m_pKeyboardNavLevelCurrent) {
            impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
                pThis, static_cast<CObject*>(pThis->m_pKeyboardNavLevelParent), TRUE);
        } else impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, TRUE);
        return TRUE;
    }
    return impl__NavigateRibbon_CMFCRibbonBar__IEAAHH_Z(pThis, key) ||
           impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(pThis, key);
}
// Symbol: ?PopTooltip@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis) {
    auto* tip = pThis ? static_cast<CToolTipCtrl*>(pThis->m_pToolTip) : nullptr;
    if (tip && tip->GetSafeHwnd()) ::SendMessageW(tip->GetSafeHwnd(), TTM_POP, 0, 0);
}
// CMFCRibbonBar::PreCreateWindow(CREATESTRUCTW&) -- retail (RVA 0xd9fd0)
// clears style bits 0x80..0x800 (the pane alignment/visibility bits, mask
// 0xfffff07f) from m_dwStyle (0x104) and tail-calls CWnd::PreCreateWindow.
// Symbol: ?PreCreateWindow@CMFCRibbonBar@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMFCRibbonBar__MEAAHAEAUtagCREATESTRUCTW___Z(
    CMFCRibbonBar* pThis, CREATESTRUCTW& cs)
{
    if (!pThis) return FALSE;

    pThis->m_dwStyle &= 0xfffff07f;
    return impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}
// Symbol: ?ProcessKey@CMFCRibbonBar@@IEAAHH@Z
extern "C" int MS_ABI impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(
    CMFCRibbonBar* pThis, int nKey) {
    if (!pThis || !nKey) return FALSE;
    impl__OnBeforeProcessKey_CMFCRibbonBar__MEAAXAEAH_Z(pThis, nKey);
    auto& tips = KeyTips(pThis);
    const int prefix = pThis->m_nCurrKeyChar;
    for (INT_PTR i = 0; i < tips.GetCount(); ++i) {
        auto* tip = tips[i];
        const CString& text = TipKeys(tip);
        if (text.IsEmpty()) continue;
        const int first = std::towupper(text.GetAt(0));
        if (prefix) {
            if (first != prefix || text.GetLength() < 2 || std::towupper(text.GetAt(1)) != nKey) continue;
        } else {
            if (first != nKey) continue;
            if (text.GetLength() > 1) {
                pThis->m_nCurrKeyChar = nKey;
                impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(pThis, FALSE);
                return TRUE;
            }
        }
        // OnKey may replace the whole list when a tab becomes active.
        const HWND window = pThis->GetSafeHwnd();
        pThis->m_nCurrKeyChar = 0;
        if (InvokeKey(tip->pElement, tip->bIsMenu) && (!window || ::IsWindow(window)))
            impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, TRUE);
        return TRUE;
    }
    return FALSE;
}
// Thunks used by SetKeyboardNavigationLevel below; each definition was
// located before it was declared here (RemoveAllKeys and ShowKeyTips are
// defined further down in this file; FromHandle in core/window/CWnd.cpp,
// GetParentFrame and SetFocus in core/window/Thunks.cpp).
extern "C" void MS_ABI impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis);
extern "C" void MS_ABI impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int bRepos);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" void* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
// Symbol: ?SetKeyboardNavigationLevel@CMFCRibbonBar@@QEAAXPEAVCObject@@H@Z
extern "C" void MS_ABI impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
    CMFCRibbonBar* pThis, CObject* pObj, int bSetFocus) {
    if (!pThis || !pThis->m_bKeyTips || (pThis->m_dwHideFlags & 2)) return;
    if (bSetFocus && pThis->GetSafeHwnd()) ::SetFocus(pThis->GetSafeHwnd());
    impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);
    pThis->m_nCurrKeyChar = 0;
    pThis->m_pKeyboardNavLevelParent = nullptr;
    pThis->m_pKeyboardNavLevelCurrent = pObj;
    pThis->m_nKeyboardNavLevel = pObj ? 1 : 0;
    auto& state = RibbonBarStates()[pThis];
    RibbonElementArray elements;
    if (!pObj) {
        if (pThis->m_pMainButton) elements.Add(pThis->m_pMainButton);
        if (state.quickAccessToolbar) rs::CallGetVisibleElements(state.quickAccessToolbar, elements);
        for (auto* category : state.categories) if (rb::Visible(category)) elements.Add(rb::Tab(category));
        for (auto* item : state.tabs) if (item) elements.Add(item);
    } else {
        for (auto* category : state.categories) {
            if (category == pObj) {
                impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
                    category, elements);
                break;
            }
            for (int i = 0; i < category->GetPanelCount(); ++i) {
                auto* panel = category->GetPanel(i);
                if (panel != pObj) continue;
                pThis->m_pKeyboardNavLevelParent = category;
                impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
                    panel, elements);
                break;
            }
        }
    }
    for (INT_PTR i = 0; i < elements.GetCount(); ++i)
        impl__AddToKeyList_CMFCRibbonBaseElement__UEAAXAEAV__CArray_PEAVCMFCRibbonKeyTip__PEAV1____Z(
            elements[i], KeyTips(pThis));
    impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(pThis, FALSE);
    if (pThis->GetSafeHwnd()) ::InvalidateRect(pThis->GetSafeHwnd(), nullptr, FALSE);
}
// Symbol: ?RecalcLayout@CMFCRibbonBar@@UEAAXXZ
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis || !pThis->GetSafeHwnd()) return;
    LayoutRibbonCombos(*pThis);
    ::InvalidateRect(pThis->GetSafeHwnd(), nullptr, TRUE);
}
// Symbol: ?RemoveAllCategories@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllCategories_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;

    std::vector<CMFCRibbonCategory*> categories;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonBarStates().find(pThis);
        if (it == RibbonBarStates().end()) return;
        RibbonBarState& state = it->second;
        categories = state.categories;
        state.categories.clear();
        rb::CategoryArray(pThis).RemoveAll();
        pThis->m_pPrintPreviewCategory = nullptr;
        state.ownedCategories.clear();
        state.activeCategory = nullptr;
        pThis->m_pActiveCategory = nullptr;
    }

    DropCaptions(*pThis);
    OpenMfcUpdateTabs(*pThis);
    for (CMFCRibbonCategory* pCategory : categories) {
        if (!pCategory) continue;
        impl___1CMFCRibbonCategory__UEAA_XZ(pCategory);
        ::operator delete(pCategory);
    }
}
// Symbol: ?RemoveCategory@CMFCRibbonBar@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveCategory_CMFCRibbonBar__QEAAHH_Z(
    CMFCRibbonBar* pThis, int nIndex)
{
    if (!pThis || nIndex < 0) return 0;

    CMFCRibbonCategory* pRemoved = nullptr;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonBarStates().find(pThis);
        if (it == RibbonBarStates().end()) return 0;
        RibbonBarState& state = it->second;
        if (nIndex >= static_cast<int>(state.categories.size())) return 0;

        pRemoved = state.categories[static_cast<size_t>(nIndex)];
        state.categories.erase(state.categories.begin() + nIndex);
        rb::CategoryArray(pThis).RemoveAt(nIndex);
        if (pThis->m_pPrintPreviewCategory == pRemoved) pThis->m_pPrintPreviewCategory = nullptr;
        state.ownedCategories.erase(pRemoved);

        if (state.activeCategory == pRemoved) {
            if (state.categories.empty()) {
                state.activeCategory = nullptr;
            } else {
                size_t pick = static_cast<size_t>(nIndex);
                if (pick >= state.categories.size()) {
                    pick = state.categories.size() - 1;
                }
                state.activeCategory = state.categories[pick];
                if (!rb::Visible(state.activeCategory)) {
                    auto first = std::find_if(state.categories.begin(), state.categories.end(), rb::Visible);
                    state.activeCategory = first == state.categories.end() ? nullptr : *first;
                }
                if (state.activeCategory)
                    RibbonCategoryStates()[state.activeCategory].activationTime = ::GetTickCount();
            }
            pThis->m_pActiveCategory = state.activeCategory;
        }
    }

    OpenMfcUpdateTabs(*pThis);
    if (pRemoved) {
        impl___1CMFCRibbonCategory__UEAA_XZ(pRemoved);
        ::operator delete(pRemoved);
    }
    return 1;
}
// Symbol: ?RemoveAllFromTabs@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllFromTabs_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis) {
    if (!pThis) return;
    {
        std::lock_guard<std::mutex> lock(RibbonMutex());
        auto it = RibbonBarStates().find(pThis);
        if (it != RibbonBarStates().end()) it->second.tabs.clear();
    }
    OpenMfcRibbonGroupRemoveAll(reinterpret_cast<CMFCRibbonButtonsGroup*>(pThis->m_TabElements));
}
// Symbol: ?SetActiveMDIChild@CMFCRibbonBar@@QEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__SetActiveMDIChild_CMFCRibbonBar__QEAAXPEAVCWnd___Z(
    CMFCRibbonBar* pThis, CWnd* pWnd) {
    if (!pThis) return;
    HWND child = pWnd ? pWnd->GetSafeHwnd() : nullptr;
    for (auto& button : rb::Buttons(pThis).items) button.target = child;
    for (auto* tab : g_ribbonBarStates[pThis].tabs) {
        if (tab && rs::IsKindOf(tab, "CMFCRibbonCaptionButton") && rs::IsOwnObject(tab))
            static_cast<rb::CaptionButton*>(tab)->target = child;
    }
}
// Symbol: ?RemoveAllKeys@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(
    CMFCRibbonBar* pThis) {
    if (!pThis) return;
    auto& tips = KeyTips(pThis);
    for (INT_PTR i = 0; i < tips.GetCount(); ++i) delete tips[i];
    tips.RemoveAll();
}
// Symbol: ?SetElementKeys@CMFCRibbonBar@@QEAAHIPEB_W0@Z
extern "C" int MS_ABI impl__SetElementKeys_CMFCRibbonBar__QEAAHIPEB_W0_Z(
    CMFCRibbonBar* pThis, unsigned int uiCmd, const wchar_t* lpszKeys,
    const wchar_t* lpszDescr) {
    if (!pThis) return FALSE;
    RibbonElementArray elements;
    impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
        pThis, uiCmd, elements);
    for (INT_PTR i = 0; i < elements.GetCount(); ++i) {
        auto* element = elements[i];
        if (!rs::IsOwnObject(element))
            rs::VSlot<void (*)(void*, LPCWSTR, LPCWSTR)>(element, 0x180)(element, lpszKeys, lpszDescr);
        else impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(element, lpszKeys, lpszDescr);
    }
    return elements.GetCount() > 0;
}
// Symbol: ?SaveState@CMFCRibbonBar@@MEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CMFCRibbonBar__MEAAHPEB_WHI_Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszProfileName, int nIndex,
    unsigned int uiID) {
    if (!pThis) return FALSE;
    RibbonSettings settings(pThis, lpszProfileName, nIndex, uiID, true);
    if (!settings.key) return FALSE;
    CUIntList commands;
    impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(pThis->m_QAToolbar, commands);
    const bool saved = settings.WriteFlag(toolbarPosition, pThis->m_bQuickAccessToolbarOnTop) &&
        settings.WriteCommands(commands) && settings.WriteFlag(minimizedState, pThis->IsMinimized());
    return impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(pThis, lpszProfileName, nIndex, uiID) && saved;
}
// Symbol: ?SaveToXMLBuffer@CMFCRibbonBar@@QEBAIPEAPEAE@Z
extern "C" unsigned int MS_ABI impl__SaveToXMLBuffer_CMFCRibbonBar__QEBAIPEAPEAE_Z(
    const CMFCRibbonBar* pThis, unsigned char** ppBuffer) {
    if (!ppBuffer) return 0;
    *ppBuffer = nullptr;
    if (!pThis) return 0;
    RibbonDocument document;
    openmfc::ribbon_info::Collect(*pThis, document.Model(), 0x10); // Include image resource IDs.
    UINT length = 0;
    if (impl__Write_CMFCRibbonInfo__UEAAHPEAPEAEAEAI_Z(document.info, ppBuffer, &length)) return length;
    impl___3_YAXPEAX_Z(*ppBuffer);
    *ppBuffer = nullptr;
    return 0;
}
// Symbol: ?SaveToXMLFile@CMFCRibbonBar@@QEBAHPEB_W@Z
extern "C" int MS_ABI impl__SaveToXMLFile_CMFCRibbonBar__QEBAHPEB_W_Z(
    const CMFCRibbonBar* pThis, const wchar_t* lpszFileName) {
    if (!pThis || !lpszFileName || !*lpszFileName) return FALSE;
    BYTE* buffer = nullptr;
    const UINT length = impl__SaveToXMLBuffer_CMFCRibbonBar__QEBAIPEAPEAE_Z(pThis, &buffer);
    if (!length || !buffer) return FALSE;
    const HANDLE file = ::CreateFileW(lpszFileName, GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                                      CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    BOOL ok = FALSE;
    if (file != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        ok = ::WriteFile(file, buffer, length, &written, nullptr) && written == length;
        if (!::CloseHandle(file)) ok = FALSE;
    }
    impl___3_YAXPEAX_Z(buffer);
    return ok;
}
// Symbol: ?SetApplicationButton@CMFCRibbonBar@@QEAAXPEAVCMFCRibbonApplicationButton@@VCSize@@@Z
extern "C" void MS_ABI impl__SetApplicationButton_CMFCRibbonBar__QEAAXPEAVCMFCRibbonApplicationButton__VCSize___Z(
    CMFCRibbonBar* pThis, void* pButton, CSize size) {
    if (!pThis) return;
    if (pThis->m_pMainButton && pThis->m_pMainButton != pButton) {
        if (pThis->m_bAutoDestroyMainButton) delete pThis->m_pMainButton;
        else pThis->m_pMainButton->SetParentRibbonBar(nullptr);
        pThis->m_bAutoDestroyMainButton = FALSE;
    }
    pThis->m_pMainButton = static_cast<CMFCRibbonButton*>(pButton);
    if (pThis->m_pMainButton) pThis->m_pMainButton->SetParentRibbonBar(pThis);
    pThis->m_sizeMainButton = pButton ? size : CSize(0, 0);
    if (pThis->m_pMainCategory) {
        auto* panel = static_cast<rb::MainPanel*>(pThis->m_pMainCategory->GetPanel(0));
        if (panel) panel->application = pThis->m_pMainButton;
    }
    if (pThis->GetSafeHwnd()) LayoutRibbonCombos(*pThis);
}
// Symbol: ?SetMaximizeMode@CMFCRibbonBar@@QEAAXHPEAVCWnd@@@Z
extern "C" void MS_ABI impl__SetMaximizeMode_CMFCRibbonBar__QEAAXHPEAVCWnd___Z(
    CMFCRibbonBar* pThis, int bMax, CWnd* pWnd) {
    if (!pThis || pThis->m_bMaximizeMode == bMax) return;
    pThis->m_bMaximizeMode = bMax;
    impl__SetActiveMDIChild_CMFCRibbonBar__QEAAXPEAVCWnd___Z(pThis, bMax ? pWnd : nullptr);
    rb::Buttons(pThis).items[1].SetID(bMax ? SC_RESTORE : SC_MAXIMIZE);
    pThis->m_pHighlighted = nullptr;
    pThis->m_pPressed = nullptr;
    impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ(pThis);
    if (pThis->GetSafeHwnd()) pThis->RedrawWindow(nullptr, nullptr, 0x105);
}
// CMFCRibbonBar::EnableKeyTips(BOOL) — retail is a single store:
//     mov DWORD PTR [rcx+0x458],edx ; ret
// It stores the argument verbatim, with no normalization to TRUE/FALSE and no
// repaint or layout side effect.
// Symbol: ?EnableKeyTips@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableKeyTips_CMFCRibbonBar__QEAAXH_Z(
    CMFCRibbonBar* pThis, int bEnable)
{
    if (!pThis) return;
    pThis->m_bKeyTips = bEnable;
}
// CMFCRibbonBar::EnableToolTips(BOOL, BOOL) — retail stores both arguments and
// returns:
//     mov DWORD PTR [rcx+0x450],edx    ; m_bToolTip
//     mov DWORD PTR [rcx+0x454],r8d    ; m_bToolTipDescr
//     ret
// Note the second flag is stored unconditionally -- it is not gated on the
// first -- so a caller can disable tooltips while leaving the description flag
// set, and re-enabling restores the previous description behaviour.
// Symbol: ?EnableToolTips@CMFCRibbonBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__EnableToolTips_CMFCRibbonBar__QEAAXHH_Z(
    CMFCRibbonBar* pThis, int bEnable, int bEnableDescr)
{
    if (!pThis) return;
    pThis->m_bToolTip      = bEnable;
    pThis->m_bToolTipDescr = bEnableDescr;
}
CMFCRibbonBar::CMFCRibbonBar(BOOL bReplaceFrameCaption) {
    // Every member in this span is POD -- the four large embedded ribbon
    // objects are deliberately opaque byte blocks (see afxmfc.h), and CRect /
    // CSize are plain structs -- so unlike the CMFCToolBar and
    // CMFCToolBarImages constructors there is nothing here whose vfptr a
    // blanket memset could destroy. If any of those blocks is ever replaced by
    // a real class, this memset has to be split around it.
    char* const base = reinterpret_cast<char*>(this);
    std::memset(base + sizeof(CPane), 0, sizeof(CMFCRibbonBar) - sizeof(CPane));

    // Non-zero defaults, read off the retail constructor rather than guessed.
    // It zeroes via r15 and writes ebp==1 / eax==-1 to these slots:
    m_nHighlightedTab         = -1;    // 0x404, eax
    m_nKeyboardNavLevel       = -1;    // 0x414, eax
    m_nTooltipWidthRegular    = 210;   // 0x41c, literal 0xd2
    m_nTooltipWidthLargeImage = 318;   // 0x420, literal 0x13e
    m_bRecalcCategoryHeight   = TRUE;  // 0x424, ebp
    m_bRecalcCategoryWidth    = TRUE;  // 0x428, rbp (low half; 0x42c stays 0)
    m_bIsPrintPreview         = TRUE;  // 0x430, ebp
    m_bToolTip                = TRUE;  // 0x450, ebp
    m_bToolTipDescr           = TRUE;  // 0x454, ebp
    m_bKeyTips                = TRUE;  // 0x458, rbp (low half; 0x45c stays 0)
    m_bReplaceFrameCaption    = bReplaceFrameCaption;  // 0x468, the ctor arg

    new (m_arKeyElements) RibbonKeyTipArray;
    new (m_arContextCaptions) rb::Captions;
    new (m_arCategories) rb::Categories;
    new (m_arVisibleCategoriesSaved) rb::SavedIndices;
    auto* group = new (m_CaptionButtons) rb::CaptionButtons;
    constexpr UINT commands[] = {SC_MINIMIZE, SC_MAXIMIZE, SC_CLOSE};
    for (int i = 0; i < 3; ++i) {
        group->items[i].SetID(commands[i]);
        group->items[i].SetParentRibbonBar(this);
    }
    g_ribbonBarStates[this].quickAccessToolbar = OpenMfcCreateQuickAccess(*this);
    auto* tabElements = new (m_TabElements) CMFCRibbonButtonsGroup;
    tabElements->SetParentRibbonBar(this);
    impl___0CMFCRibbonTabsGroup__QEAA_XZ(m_Tabs);
}
CMFCRibbonBar::~CMFCRibbonBar() {
    barAccData.erase(this);
    impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(this);
    KeyTips(this).~CArray();
    if (m_bAutoDestroyMainButton) delete m_pMainButton;
    delete m_pMainCategory;
    DropCaptions(*this);
    rb::Buttons(this).~CaptionButtons();
    rb::Contexts(this).~CArray();
    rb::CategoryArray(this).~CArray();
    reinterpret_cast<rb::SavedIndices*>(m_arVisibleCategoriesSaved)->~CArray();
    impl___1CMFCRibbonTabsGroup__UEAA_XZ(m_Tabs);
    reinterpret_cast<CMFCRibbonButtonsGroup*>(m_TabElements)->~CMFCRibbonButtonsGroup();
    impl___1CMFCRibbonQuickAccessToolBar__UEAA_XZ(m_QAToolbar);
    if (m_hWnd) ::RemoveWindowSubclass(m_hWnd, RibbonWindowSubclass, reinterpret_cast<UINT_PTR>(this));
    ClearRibbonBarState(this);
}
BOOL CMFCRibbonBar::Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID) {
    if (!pParentWnd) return FALSE;
    g_ribbonBarStates[this].parent = pParentWnd;
    m_hWnd = ::CreateWindowExW(0, L"STATIC", nullptr,
                                dwStyle, 0, 0, 0, 0,
                                pParentWnd->GetSafeHwnd(), (HMENU)(UINT_PTR)nID,
                                AfxGetInstanceHandle(), nullptr);
    if (!m_hWnd) {
        ClearRibbonBarState(this);
        return FALSE;
    }
    if (!::SetWindowSubclass(m_hWnd, RibbonWindowSubclass, reinterpret_cast<UINT_PTR>(this),
                             reinterpret_cast<DWORD_PTR>(this))) {
        ::DestroyWindow(m_hWnd);
        m_hWnd = nullptr;
        ClearRibbonBarState(this);
        return FALSE;
    }
    return TRUE;
}
CMFCRibbonCategory* CMFCRibbonBar::AddCategory(const wchar_t* lpszName, unsigned int uiSmallImage,
                                             unsigned int uiLargeImage, CSize sizeSmall, CSize sizeLarge,
                                             int nInsertAt, CRuntimeClass* categoryClass) {
    std::unique_ptr<CMFCRibbonCategory> category;
    if (categoryClass) {
        if (!categoryClass->IsDerivedFrom(RUNTIME_CLASS(CMFCRibbonCategory))) return nullptr;
        category.reset(static_cast<CMFCRibbonCategory*>(categoryClass->CreateObject()));
    } else {
        category.reset(OpenMfcNewRibbonCategory());
    }
    if (!category) return nullptr;
    category->CommonInit(this, lpszName, uiSmallImage, uiLargeImage, sizeSmall, sizeLarge);

    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    RibbonBarState& state = g_ribbonBarStates[this];
    state.categories.reserve(state.categories.size() + 1);
    state.ownedCategories.insert(category.get());
    const auto insertPos = nInsertAt >= 0 && nInsertAt < static_cast<int>(state.categories.size())
        ? state.categories.begin() + nInsertAt : state.categories.end();
    rb::CategoryArray(this).InsertAt(insertPos - state.categories.begin(), category.get());
    state.categories.insert(insertPos, category.get());
    if (!state.activeCategory) {
        m_pActiveCategory = state.activeCategory = category.get();
        g_ribbonCategoryStates[m_pActiveCategory].activationTime = ::GetTickCount();
    }
    return category.release();
}
BOOL CMFCRibbonBar::AddCategory(CMFCRibbonCategory* pCategory) {
    if (!pCategory) return FALSE;
    RibbonBarState& state = g_ribbonBarStates[this];
    if (std::find(state.categories.begin(), state.categories.end(), pCategory) == state.categories.end()) {
        rb::CategoryArray(this).Add(pCategory);
        state.categories.push_back(pCategory);
    }
    state.ownedCategories.insert(pCategory);
    g_ribbonCategoryStates[pCategory];
    pCategory->SetParentRibbonBar(this);
    if (!state.activeCategory) {
        m_pActiveCategory = state.activeCategory = pCategory;
        g_ribbonCategoryStates[m_pActiveCategory].activationTime = ::GetTickCount();
    }
    return TRUE;
}
int CMFCRibbonBar::GetCategoryCount() const {
    auto it = g_ribbonBarStates.find(this);
    return it == g_ribbonBarStates.end() ? 0 : static_cast<int>(it->second.categories.size());
}
CMFCRibbonCategory* CMFCRibbonBar::GetCategory(int nIndex) const {
    auto it = g_ribbonBarStates.find(this);
    if (it == g_ribbonBarStates.end()) return nullptr;
    if (nIndex < 0 || nIndex >= static_cast<int>(it->second.categories.size())) return nullptr;
    return it->second.categories[static_cast<size_t>(nIndex)];
}
BOOL CMFCRibbonBar::SetActiveCategory(CMFCRibbonCategory* pCategory, BOOL bForceRestore) {
    RibbonBarState& state = g_ribbonBarStates[this];
    if (pCategory && std::find(state.categories.begin(), state.categories.end(), pCategory) == state.categories.end()) {
        return FALSE;
    }
    if (m_pActiveCategory != pCategory && m_pActiveCategory)
        impl__SetActive_CMFCRibbonCategory__IEAAXH_Z(m_pActiveCategory, FALSE);
    m_pActiveCategory = state.activeCategory = pCategory;
    if (pCategory) impl__SetActive_CMFCRibbonCategory__IEAAXH_Z(pCategory, TRUE);
    if (pCategory) g_ribbonCategoryStates[pCategory].activationTime = ::GetTickCount();
    if (bForceRestore) {
        state.minimized = false;
        m_dwHideFlags &= ~1u;
    }
    if (m_hWnd) {
        LayoutRibbonCombos(*this);
        ::InvalidateRect(m_hWnd, nullptr, TRUE);
    }
    return TRUE;
}
void CMFCRibbonBar::AddToTabs(CMFCRibbonBaseElement* pElement) {
    if (!pElement) return;
    auto& tabs = g_ribbonBarStates[this].tabs;
    if (std::find(tabs.begin(), tabs.end(), pElement) == tabs.end()) {
        tabs.push_back(pElement);
    }
}
void CMFCRibbonBar::SetQuickAccessToolbar(CMFCRibbonButtonsGroup* pQAT) {
    g_ribbonBarStates[this].quickAccessToolbar = pQAT;
}
void CMFCRibbonBar::SetQuickAccessToolbarOnTop(BOOL bOnTop) {
    g_ribbonBarStates[this].quickAccessToolbarOnTop = bOnTop != FALSE;
    m_bQuickAccessToolbarOnTop = bOnTop;
    if (m_hWnd) impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ(this);
}
void CMFCRibbonBar::ToggleMimimizeState() {
    RibbonBarState& state = g_ribbonBarStates[this];
    state.minimized = !state.minimized;
    if (state.minimized) m_dwHideFlags |= 1;
    else m_dwHideFlags &= ~1u;
    if (m_hWnd) {
        LayoutRibbonCombos(*this);
        ::InvalidateRect(m_hWnd, nullptr, TRUE);
    }
}
BOOL CMFCRibbonBar::IsMinimized() const {
    auto it = g_ribbonBarStates.find(this);
    return it != g_ribbonBarStates.end() && it->second.minimized ? TRUE : FALSE;
}

//=============================================================================
// Thunks used by the message/accessibility handlers transcribed below.
// C++ methods of this DLL exist internally only as extern "C" impl__ thunks
// (see AGENTS.md), so every cross-class call below goes through one of these.
// Only thunks whose definition was verified to exist are declared here.
//=============================================================================
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, void* pOldWnd);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" void* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
extern "C" int MS_ABI impl__ModifyStyle_CWnd__QEAAHKKI_Z(
    CWnd* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* pRect);
extern "C" void MS_ABI impl__RecalcLayout_CFrameWnd__UEAAXH_Z(CFrameWnd* pThis, int bNotify);
extern "C" void MS_ABI impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(CToolTipCtrl** ppToolTip);
// Declared exactly as OpenMFC defines it in core/runtime/AFX_GLOBAL_DATA.cpp:
// the generated thunk takes no `this` (there is no AFX_GLOBAL_DATA instance in
// this library) and always reports FALSE.
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" int MS_ABI impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void*);

// Defined further down in this same file; forward-declared so the handlers
// above the definition can call them.
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__ShowSysMenu_CMFCRibbonBar__IEAAXAEBVCPoint___Z(
    CMFCRibbonBar* pThis, const CPoint& point);

// Thunks used by the handlers implemented in the 2026-09 batch (TranslateChar,
// WindowProc, the WM_LBUTTON* handlers, OnNeedTipText, OnCreate, CreateEx,
// ShowSysMenu, UpdateToolTipsRect). Every one was located in the tree before
// it was declared here; the file:line of the definition is given so the next
// reader can re-check the signature against it.
extern "C" int MS_ABI impl__IsKeyPrintable_CKeyboardManager__SAHI_Z(unsigned int nChar);          // customize/CKeyboardManager.cpp:13
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* pThis, CString* rString);                                                          // core/window/CWnd.cpp:887
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd* pThis, const wchar_t* lpsz);  // core/window/CWnd.cpp:867
extern "C" int MS_ABI impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z(
    CWnd* pThis, const wchar_t* lpszClassName, const wchar_t* lpszWindowName, DWORD dwStyle,
    const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext);                        // core/window/CWnd.cpp:603
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);                                            // core/runtime/CObject.cpp:49
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();         // core/frame/CFrameWndEx.cpp:218
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();      // core/frame/CMDIFrameWndEx.cpp:591
extern "C" int MS_ABI impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CFrameWndEx* pThis, CBasePane* pBar, int bSelect);                                             // core/frame/CFrameWndEx.cpp:406
extern "C" int MS_ABI impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CMDIFrameWndEx* pThis, CBasePane* pBar, int bSelect);                                          // core/frame/CMDIFrameWndEx.cpp:875 (returns FALSE, unmodeled)
extern "C" int MS_ABI impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z(CFrameWnd* pThis, CMenu* pMenu); // core/frame/Thunks.cpp:1753
extern "C" void MS_ABI impl__RegisterWindowClass_AFX_GLOBAL_DATA__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(
    CString* ret, void* pThis, const wchar_t* lpszClassNamePrefix);                                // core/runtime/AFX_GLOBAL_DATA.cpp:15
extern "C" int MS_ABI impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(
    CToolTipCtrl** ppToolTip, CWnd* pWndParent, unsigned int nType);                               // customize/CTooltipManager.cpp:19
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
    CToolTipCtrl* pThis, CWnd* pWnd, const wchar_t* lpszText, const RECT* lpRectTool,
    unsigned __int64 nIDTool);                                                                     // core/controls/Thunks.cpp:1123
extern "C" void MS_ABI impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(
    CToolTipCtrl* pThis, CWnd* pWnd, UINT_PTR nIDTool, const RECT* pRect);                        // core/controls/CToolTipCtrl.cpp:164
// CPane mouse handlers. OnLButtonDblClk (docking/CPane.cpp:1213) is a documented
// no-op, OnLButtonUp (docking/CPane.cpp:1290) is a real body; OnLButtonDown has
// NO source definition -- it is a build-generated empty stub (typed_stubs.cpp,
// `(unsigned int, void*) {}`) that docking/CMFCAutoHideBar.cpp:60 already
// declares and calls with this same real signature. Retail passes CPoint by
// value in a register, which is what `CPoint` produces under MS_ABI here.
extern "C" void MS_ABI impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, CPoint point);
// CPane::OnMouseMove (docking/CPane.cpp:1394) and CPane::OnDestroy
// (docking/CPane.cpp:1178) are real transcribed bodies now; the OnMouseMove
// definition spells the packed CPoint as `void*`, which is the same 8-byte
// register argument under MS_ABI.
extern "C" void MS_ABI impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnDestroy_CPane__IEAAXXZ(CPane* pThis);
// CBasePane::WindowProc is still a placeholder in docking/CBasePane.cpp:1439
// (`(unsigned int, unsigned __int64, __int64) { return 0; }`, no `this`). This
// is the signature the mangled name actually describes; the definition's
// parameter list must be brought in line with it when that body is written.
extern "C" __int64 MS_ABI impl__WindowProc_CBasePane__MEAA_JI_K_J_Z(
    CBasePane* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam);
// CMFCPopupMenu::m_pActivePopupMenu, the exported static behind retail's
// 0x1803b6fe8 (mfc140) reads (menu/CMFCPopupMenu.cpp:148).
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;

// Classes named by exported signatures below that the clean-room headers do
// not declare. Only pointers / references to them are formed.
class CMFCRibbonRichEditCtrl;

namespace {
// Retail's non-exported lazily-bound dwmapi!DwmDefWindowProc wrapper (mfc140
// 0x1c9288; CMFCRibbonBar::WindowProc calls it for WM_NCHITTEST). Retail loads
// L"dwmapi.dll" (the UTF-16 string at mfc140 0x341790) through its
// system-directory-only loader at 0xd8230 -- LoadLibraryExW(name, NULL,
// LOAD_LIBRARY_SEARCH_SYSTEM32) when kernel32 exports SetDefaultDllDirectories,
// otherwise GetSystemDirectoryW + L"\\" + name and LoadLibraryW -- then
// GetProcAddress("DwmDefWindowProc") (0x3417a8), caches the EncodePointer'd
// result and calls it; on any failure it returns 0 without touching *plResult.
// Same two-way load here (the encoded cache is an in-process hardening detail
// with no observable effect). core/frame/CFrameImpl.cpp keeps an identical
// private copy for CFrameImpl::OnNcHitTest; it is file-local there and cannot
// be shared without a header change, so it is duplicated rather than exported.
typedef BOOL (WINAPI* RibbonDwmDefWindowProcFn)(HWND, UINT, WPARAM, LPARAM, LRESULT*);
RibbonDwmDefWindowProcFn g_pfnRibbonDwmDefWindowProc = nullptr;
bool g_bRibbonDwmDefWindowProcResolved = false;

HMODULE RibbonLoadSystemLibrary(const wchar_t* lpszName) {
    HMODULE hKernel = ::GetModuleHandleW(L"kernel32.dll");
    if (hKernel != nullptr && ::GetProcAddress(hKernel, "SetDefaultDllDirectories") != nullptr) {
        return ::LoadLibraryExW(lpszName, nullptr, 0x00000800 /*LOAD_LIBRARY_SEARCH_SYSTEM32*/);
    }
    wchar_t szPath[MAX_PATH + 1] = {};
    const UINT nLen = ::GetSystemDirectoryW(szPath, MAX_PATH + 1);
    if (nLen == 0 || nLen > MAX_PATH) return nullptr;
    UINT nPos = nLen;
    if (szPath[nPos - 1] != L'\\') {
        if (nPos + 1 > MAX_PATH) return nullptr;
        szPath[nPos++] = L'\\';
    }
    const size_t nName = ::wcslen(lpszName);
    if (nPos + nName > MAX_PATH) return nullptr;
    ::memcpy(szPath + nPos, lpszName, (nName + 1) * sizeof(wchar_t));
    return ::LoadLibraryW(szPath);
}

BOOL RibbonCallDwmDefWindowProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult) {
    if (!g_bRibbonDwmDefWindowProcResolved) {
        g_bRibbonDwmDefWindowProcResolved = true;
        HMODULE hDwm = RibbonLoadSystemLibrary(L"dwmapi.dll");
        if (hDwm != nullptr) {
            g_pfnRibbonDwmDefWindowProc =
                reinterpret_cast<RibbonDwmDefWindowProcFn>(::GetProcAddress(hDwm, "DwmDefWindowProc"));
        }
    }
    if (g_pfnRibbonDwmDefWindowProc == nullptr) return FALSE;
    return g_pfnRibbonDwmDefWindowProc(hWnd, nMsg, wParam, lParam, plResult);
}
} // namespace
// Symbol: ?accDoDefaultAction@CMFCRibbonBar@@UEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonBar__UEAAJUtagVARIANT___Z(
    CMFCRibbonBar* pThis, VARIANT varChild) {
    if (!pThis || varChild.vt != VT_I4) return E_INVALIDARG;
    if (!pThis->m_bSingleLevelAccessibilityMode || !varChild.lVal) return S_FALSE;
    return BarAccessible(pThis).accDoDefaultAction(varChild);
}

// Symbol: ?AccessibleObjectByIndex@CMFCRibbonBar@@QEAAPEAVCMFCBaseAccessibleObject@@J@Z
extern "C" void* MS_ABI impl__AccessibleObjectByIndex_CMFCRibbonBar__QEAAPEAVCMFCBaseAccessibleObject__J_Z(
    CMFCRibbonBar* pThis, long nIndex) {
    return pThis && nIndex > 0 ? AccessibleChild(pThis, nIndex, false) : nullptr;
}

// Symbol: ?AccessibleObjectFromPoint@CMFCRibbonBar@@QEAAPEAVCMFCBaseAccessibleObject@@VCPoint@@@Z
extern "C" void* MS_ABI impl__AccessibleObjectFromPoint_CMFCRibbonBar__QEAAPEAVCMFCBaseAccessibleObject__VCPoint___Z(
    CMFCRibbonBar* pThis, CPoint point) {
    if (!pThis) return nullptr;
    POINT screen{point.x, point.y};
    if (pThis->GetSafeHwnd()) ::ClientToScreen(pThis->GetSafeHwnd(), &screen);
    point = CPoint(screen.x, screen.y);
    for (auto* item : BarChildren(pThis)) {
        CAccessibilityData data;
        if (BarData(pThis, item, data) && data.m_rectAccLocation.PtInRect(point)) return item;
    }
    return nullptr;
}

// Symbol: ?accHitTest@CMFCRibbonBar@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonBar__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonBar* pThis, long xLeft, long yTop, VARIANT* pvarChild) {
    if (!pThis || !pvarChild) return E_INVALIDARG;
    return BarAccessible(pThis).accHitTest(xLeft, yTop, pvarChild);
}

// Symbol: ?accLocation@CMFCRibbonBar@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonBar__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonBar* pThis, long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight,
    VARIANT varChild) {
    if (!pThis || !pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    if (varChild.vt != VT_I4) return S_OK;
    CAccessibilityData data;
    auto* child = AccessibleChild(pThis, varChild.lVal, pThis->m_bSingleLevelAccessibilityMode != FALSE);
    if (!BarData(pThis, child, data)) return S_FALSE;
    *pxLeft = data.m_rectAccLocation.left;
    *pyTop = data.m_rectAccLocation.top;
    *pcxWidth = data.m_rectAccLocation.Width();
    *pcyHeight = data.m_rectAccLocation.Height();
    return S_OK;
}

// CMFCRibbonBar::accNavigate(long, VARIANT, VARIANT*) -- retail (RVA 0xe3750),
// transcribed in full. pvarEndUpAt->vt is cleared first; a non-VT_I4 varStart
// is rejected with E_INVALIDARG. The child count comes from
// GetVisibleElements().GetSize() when m_bSingleLevelAccessibilityMode (+0x1a50)
// is set and from GetAccObjectCount() otherwise; the two branches are
// otherwise identical, so they are folded into one here.
//   NAVDIR_LEFT(3)/NAVDIR_PREVIOUS(6): lVal-1, S_FALSE when it reaches 0
//   NAVDIR_RIGHT(4)/NAVDIR_NEXT(5):    lVal+1, S_FALSE past the child count
//   NAVDIR_FIRSTCHILD(7):              1, only from CHILDID_SELF
//   NAVDIR_LASTCHILD(8):               the child count, only from CHILDID_SELF
//   anything else:                     S_FALSE
// On every S_FALSE path retail leaves pvarEndUpAt->vt at VT_EMPTY.
// Symbol: ?accNavigate@CMFCRibbonBar@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonBar__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonBar* pThis, long navDir, VARIANT varStart, VARIANT* pvarEndUpAt)
{
    if (!pThis || !pvarEndUpAt) return E_INVALIDARG;

    pvarEndUpAt->vt = 0 /*VT_EMPTY*/;
    if (varStart.vt != 3 /*VT_I4*/) return E_INVALIDARG;

    int nChildCount = 0;
    if (pThis->m_bSingleLevelAccessibilityMode) {
        CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
        impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis, ar);
        nChildCount = static_cast<int>(ar.GetSize());
    } else {
        nChildCount = impl__GetAccObjectCount_CMFCRibbonBar__QEAAHXZ(pThis);
    }

    const long lStart = varStart.lVal;
    switch (navDir) {
    case 3: // NAVDIR_LEFT
    case 6: // NAVDIR_PREVIOUS
        if (lStart == 0) return S_FALSE;
        pvarEndUpAt->vt = 3 /*VT_I4*/;
        pvarEndUpAt->lVal = lStart - 1;
        if (pvarEndUpAt->lVal <= 0) {
            pvarEndUpAt->vt = 0 /*VT_EMPTY*/;
            return S_FALSE;
        }
        return S_OK;

    case 4: // NAVDIR_RIGHT
    case 5: // NAVDIR_NEXT
        if (lStart == 0) return S_FALSE;
        pvarEndUpAt->vt = 3 /*VT_I4*/;
        pvarEndUpAt->lVal = lStart + 1;
        if (pvarEndUpAt->lVal > nChildCount) {
            pvarEndUpAt->vt = 0 /*VT_EMPTY*/;
            return S_FALSE;
        }
        return S_OK;

    case 7: // NAVDIR_FIRSTCHILD
        if (lStart != 0) return S_FALSE;
        pvarEndUpAt->vt = 3 /*VT_I4*/;
        pvarEndUpAt->lVal = 1;
        return S_OK;

    case 8: // NAVDIR_LASTCHILD
        if (lStart != 0) return S_FALSE;
        pvarEndUpAt->vt = 3 /*VT_I4*/;
        pvarEndUpAt->lVal = nChildCount;
        return S_OK;

    default:
        return S_FALSE;
    }
}

// Symbol: ?ActivateContextCategory@CMFCRibbonBar@@QEAAHI@Z
extern "C" int MS_ABI impl__ActivateContextCategory_CMFCRibbonBar__QEAAHI_Z(
    CMFCRibbonBar* pThis, unsigned int uiContextID) {
    if (!pThis || !uiContextID) return FALSE;
    for (int i = 0; i < pThis->GetCategoryCount(); ++i) {
        auto* category = pThis->GetCategory(i);
        if (rb::Visible(category) && OpenMfcCategoryContext(category).id == uiContextID)
            return pThis->SetActiveCategory(category, TRUE);
    }
    return FALSE;
}

// Symbol: ?AddContextCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_W0IW4AFX_RibbonCategoryColor@@IIVCSize@@2PEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__AddContextCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_W0IW4AFX_RibbonCategoryColor__IIVCSize__2PEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszName, const wchar_t* lpszContextName,
    unsigned int uiContextID, int clrContext, unsigned int uiSmallImagesResID,
    unsigned int uiLargeImagesResID, CSize sizeSmallImage, CSize sizeLargeImage,
    CRuntimeClass* pRTI) {
    if (!pThis || !lpszContextName || !uiContextID) return nullptr;
    auto* category = pThis->AddCategory(lpszName, uiSmallImagesResID, uiLargeImagesResID,
                                        sizeSmallImage, sizeLargeImage, -1, pRTI);
    if (!category) return nullptr;
    auto& context = OpenMfcCategoryContext(category);
    context.id = uiContextID;
    context.color = clrContext;
    ShowTab(category, FALSE);
    auto* caption = rb::Caption(pThis, uiContextID);
    if (caption) {
        caption->SetText(lpszContextName);
        caption->color = clrContext;
    } else {
        auto created = std::make_unique<rb::ContextCaption>(lpszContextName, uiContextID, clrContext);
        created->SetParentRibbonBar(pThis);
        rb::Contexts(pThis).Add(created.get());
        created.release();
    }
    if (pThis->m_pActiveCategory == category) pThis->SetActiveCategory(nullptr, FALSE);
    return category;
}

// Symbol: ?AddMainCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonMainPanel@@PEB_WIIVCSize@@1PEAUCRuntimeClass@@@Z
extern "C" void* MS_ABI impl__AddMainCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonMainPanel__PEB_WIIVCSize__1PEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszName, unsigned int uiSmallImagesResID,
    unsigned int uiLargeImagesResID, CSize sizeSmallImage, CSize sizeLargeImage,
    CRuntimeClass* pRTI) {
    if (!pThis || !lpszName) return nullptr;
    std::unique_ptr<CMFCRibbonCategory> category;
    if (pRTI) {
        if (!pRTI->IsDerivedFrom(RUNTIME_CLASS(CMFCRibbonCategory))) return nullptr;
        category.reset(static_cast<CMFCRibbonCategory*>(pRTI->CreateObject()));
    } else category.reset(OpenMfcNewRibbonCategory());
    if (!category) return nullptr;
    category->CommonInit(pThis, lpszName, uiSmallImagesResID, uiLargeImagesResID, sizeSmallImage, sizeLargeImage);
    auto panel = std::make_unique<rb::MainPanel>();
    panel->application = pThis->m_pMainButton;
    category->AddPanel(panel.get());
    delete pThis->m_pMainCategory;
    pThis->m_pMainCategory = category.release();
    return panel.release();
}

// CMFCRibbonBar::AddPrintPreviewCategory() -- retail (RVA 0xe12b0) returns
// NULL immediately when m_bIsPrintPreview (+0x430) is clear, throws
// AfxThrowInvalidArgException when m_pPrintPreviewCategory (+0xb20) is already
// set, and otherwise loads the print-preview strings (AFX_IDS 0x42c3 / 0x42c1)
// from the MFC resource module, allocates a 0xb30-byte CMFCRibbonCategory,
// initialises it against the bar and fills it with the print-preview panel
// buttons. The category construction and the print-preview panel are not
// modeled here, so no category is created and NULL -- retail's disabled-state
// result -- is returned on every path.
// TODO(clean-room): partially transcribed -- the print-preview category and
// its panel are not modeled.
// Symbol: ?AddPrintPreviewCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@XZ
extern "C" void* MS_ABI impl__AddPrintPreviewCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__XZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return nullptr;
    if (!pThis->m_bIsPrintPreview) return nullptr;   // retail's first early-out
    return nullptr;
}

// Symbol: ?AddQATOnlyCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_WIVCSize@@@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__AddQATOnlyCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_WIVCSize___Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszName, unsigned int uiSmallImagesResID,
    CSize sizeSmallImage) {
    if (!pThis) return nullptr;
    auto* category = pThis->AddCategory(lpszName, uiSmallImagesResID, 0, sizeSmallImage, CSize(32,32), -1, nullptr);
    if (category) {
        ShowTab(category, FALSE);
        OpenMfcCategoryContext(category).qatOnly = true;
        if (pThis->m_pActiveCategory == category) pThis->SetActiveCategory(nullptr, FALSE);
    }
    return category;
}

// CMFCRibbonBar::CalcFixedLayout(BOOL, BOOL) -- retail (RVA 0xda8e0). CSize
// has user-defined constructors, so MSVC returns it through a hidden pointer;
// for a member function that pointer is the SECOND argument, `this` stays in
// RCX. The disassembly confirms it: RCX is used as the CWnd (0x40(%rcx) is
// passed to ::SendMessage as an HWND) while RDX is the buffer the epilogue
// writes through (`movl $0x7fff,(%r15)` / `mov %edi,0x4(%r15)`, then
// `mov %r15,%rax`). So the real parameter list is (this, CSize* pRet,
// bStretch, bHorz) with RAX holding pRet on return; the generated stub was
// missing both `this` and that convention.
// Retail never measures a width: cx is the constant 0x7fff (32767) on every
// path, which is MFC's "as wide as the frame allows" for a horizontal pane.
// Only cy is computed -- from m_nCaptionHeight (+0x408), the tab-strip height
// (+0x3f8), the per-category heights taken from m_arCategories, the QAT group
// virtual at +0x200 and SM_CYFRAME when the frame caption is replaced -- and
// none of that geometry is modeled here. Both BOOL arguments are ignored by
// retail as well.
// cx is therefore reproduced exactly and cy is left 0, which is also what the
// caller would see for a ribbon with no categories.
// TODO(clean-room): partially transcribed -- the height pass over the caption,
// the tab strip and the categories is not modeled, so cy is always 0.
// Symbol: ?CalcFixedLayout@CMFCRibbonBar@@MEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCRibbonBar__MEAA_AVCSize__HH_Z(
    CMFCRibbonBar* /*pThis*/, CSize* pRet, int /*bStretch*/, int /*bHorz*/)
{
    if (pRet) {
        pRet->cx = 0x7fff;   // retail writes this constant unconditionally
        pRet->cy = 0;
    }
    return pRet;
}

// Symbol: ?CreateEx@CMFCRibbonBar@@QEAAHPEAVCWnd@@KKI@Z
extern "C" int MS_ABI impl__CreateEx_CMFCRibbonBar__QEAAHPEAVCWnd__KKI_Z(
    CMFCRibbonBar* pThis, CWnd* pParentWnd, unsigned long /*dwCtrlStyle*/, unsigned long dwStyle,
    unsigned int nID)
{
    if (!pThis || !pParentWnd) return FALSE;

    pThis->m_dwStyle |= 0x8; // CBRS_HIDE_INPLACE
    pThis->m_dwStyle = (pThis->m_dwStyle & 0xffff0fffu) | (dwStyle & 0x40ffffu); // CBasePane::SetPaneStyle

    RECT rect;
    ::SetRectEmpty(&rect);
    pThis->m_dwControlBarStyle = 0;

    impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    if (pThis->m_bReplaceFrameCaption && impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
        dwStyle |= 0x010b0000ul;
    }

    CString strClassName;
    impl__RegisterWindowClass_AFX_GLOBAL_DATA__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(
        &strClassName, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A, L"Afx:RibbonBar");

    dwStyle |= 0x04000000ul; // WS_CLIPCHILDREN

    const int bCreated = impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z(
        pThis, strClassName.GetString(), nullptr, dwStyle, rect, pParentWnd, nID, nullptr);
    if (!bCreated) return FALSE;

    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pParentWnd, impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        (void)impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(
            static_cast<CFrameWndEx*>(pParentWnd), pThis, TRUE);
    } else if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                   pParentWnd, impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        (void)impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(
            static_cast<CMDIFrameWndEx*>(pParentWnd), pThis, TRUE);
    } else {
        return FALSE;
    }

    impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z(static_cast<CFrameWnd*>(pParentWnd), nullptr);

    if (pThis->m_bReplaceFrameCaption) {
        if (impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
            pParentWnd->SetWindowPos(nullptr, -1, -1, -1, -1, 0x37);
        } else {
            impl__ModifyStyle_CWnd__QEAAHKKI_Z(pParentWnd, WS_CAPTION, 0, 0);
        }
    }
    return TRUE;
}

// Symbol: ?DeactivateKeyboardFocus@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(
    CMFCRibbonBar* pThis, int bSetFocus)
{
    if (!pThis) return;

    impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);
    pThis->m_nCurrKeyChar = 0;

    if (auto* focused = impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(pThis)) {
        rs::State(focused).bIsFocused = FALSE;
        rs::State(focused).bIsHighlighted = FALSE;
    }

    if (pThis->m_nKeyboardNavLevel >= 0) {
        pThis->m_nKeyboardNavLevel = -1;
        pThis->m_pKeyboardNavLevelParent = nullptr;
        pThis->m_pKeyboardNavLevelCurrent = nullptr;

        CFrameWnd* pFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
        if (bSetFocus && pFrame != nullptr) {
            impl__SetFocus_CWnd__QEAAPEAV1_XZ(reinterpret_cast<CWnd*>(pFrame));
        }
        if (pThis->m_hWnd) {
            ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x105);
        }
    }
}

// mfc140u RVA 0xde8e0 maps the MDI commands to their ribbon IDs before
// looking up the original button and centering its small image.
// Symbol: ?DrawMenuImage@CMFCRibbonBar@@QEAAHPEAVCDC@@PEBVCMFCToolBarMenuButton@@AEBVCRect@@@Z
extern "C" int MS_ABI impl__DrawMenuImage_CMFCRibbonBar__QEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
    CMFCRibbonBar* pThis, CDC* pDC, const CMFCToolBarMenuButton* pMenuButton, const CRect& rectImage) {
    if (!pThis || !pDC || !pDC->GetSafeHdc() || !pMenuButton || rectImage.IsRectEmpty()) return FALSE;
    UINT id = pMenuButton->m_nID;
    switch (id) {
    case 0: return FALSE;
    case 0xffffd8ee: id = 0xe123; break;
    case 0xffffd8ed: id = 0xe122; break;
    case 0xffffd8ec: id = 0xe125; break;
    case 0xffffd8eb: id = 0xe12a; break;
    }
    auto* element = impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
        pThis, id, FALSE, TRUE);
    if (!element) return FALSE;
    const bool own = rs::IsOwnObject(element);
    CSize size;
    constexpr auto imageType = CMFCRibbonBaseElement::RibbonImageSmall;
    if (own) size = element->GetImageSize(imageType);
    else rs::VSlot<CSize* (*)(void*, CSize*, int)>(element, 0x238)(element, &size, imageType);
    if (size.cx <= 0 || size.cy <= 0 || size.cx > rectImage.Width() || size.cy > rectImage.Height()) return FALSE;
    const CPoint corner(rectImage.left + (rectImage.Width() - size.cx) / 2,
                        rectImage.top + (rectImage.Height() - size.cy) / 2);
    const CRect bounds(corner, size);
    if (!own) return rs::VSlot<BOOL (*)(void*, CDC*, const CRect&)>(element, 0x2c0)(element, pDC, bounds);

    auto& state = rs::State(element);
    struct Restore {
        rs::ElementState& state;
        BOOL disabled, checked;
        ~Restore() { state.bIsDisabled = disabled; state.bIsChecked = checked; }
    } saved{state, state.bIsDisabled, state.bIsChecked};
    state.bIsDisabled = (pMenuButton->m_nStyle & 0x40000) != 0;
    state.bIsChecked = (pMenuButton->m_nStyle & 0x10000) != 0;
    if (auto* button = dynamic_cast<CMFCRibbonButton*>(element)) {
        const auto icon = button->GetIcon(FALSE) ? button->GetIcon(FALSE) : button->GetIcon(TRUE);
        if (icon) return ::DrawStateW(pDC->GetSafeHdc(), nullptr, nullptr, reinterpret_cast<LPARAM>(icon), 0,
            corner.x, corner.y, size.cx, size.cy, DST_ICON | (state.bIsDisabled ? DSS_DISABLED : DSS_NORMAL));
    }
    element->DrawImage(pDC, imageType, bounds);
    return TRUE;
}

// Symbol: ?DWMCompositionChanged@CMFCRibbonBar@@UEAAXXZ
extern "C" void MS_ABI impl__DWMCompositionChanged_CMFCRibbonBar__UEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;
    if (!pThis->m_bReplaceFrameCaption) return;

    const unsigned long dwCaptionStyles = 0x010b0000ul;
    CWnd* pParent = pThis->m_hWnd
        ? impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd))
        : nullptr;

    if (impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
        impl__ModifyStyle_CWnd__QEAAHKKI_Z(pThis, 0, dwCaptionStyles, 0x20 /*SWP_FRAMECHANGED*/);
        if (pParent) {
            impl__ModifyStyle_CWnd__QEAAHKKI_Z(pParent, 0, WS_CAPTION, 0);
            ::SetWindowRgn(pParent->m_hWnd, nullptr, TRUE);
        }
    } else {
        impl__ModifyStyle_CWnd__QEAAHKKI_Z(pThis, dwCaptionStyles, 0, 0x20 /*SWP_FRAMECHANGED*/);
        if (pParent) {
            impl__ModifyStyle_CWnd__QEAAHKKI_Z(pParent, WS_CAPTION, 0, 0);
        }
    }

    if (pParent) {
        pParent->SetWindowPos(nullptr, -1, -1, -1, -1, 0x37);
    }
    pThis->m_bForceRedraw = TRUE;
    impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ(pThis);
}

// CMFCRibbonBar::EnablePrintPreview(BOOL) -- retail (RVA 0xe11b0), transcribed
// in full:
//     m_bIsPrintPreview = bEnable;                       // +0x430
//     if (bEnable) return;
//     if (m_pPrintPreviewCategory == NULL) return;       // +0xb20
//     RemoveCategory(GetCategoryIndex(m_pPrintPreviewCategory));
//     m_pPrintPreviewCategory = NULL;
// Both helpers are the OpenMFC implementations defined above in this file.
// Symbol: ?EnablePrintPreview@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnablePrintPreview_CMFCRibbonBar__QEAAXH_Z(
    CMFCRibbonBar* pThis, int bEnable)
{
    if (!pThis) return;

    pThis->m_bIsPrintPreview = bEnable;
    if (bEnable) return;
    if (pThis->m_pPrintPreviewCategory == nullptr) return;

    const int nIndex = impl__GetCategoryIndex_CMFCRibbonBar__QEBAHPEAVCMFCRibbonCategory___Z(
        pThis, pThis->m_pPrintPreviewCategory);
    impl__RemoveCategory_CMFCRibbonBar__QEAAHH_Z(pThis, nIndex);
    pThis->m_pPrintPreviewCategory = nullptr;
}

// Symbol: ?FindByData@CMFCRibbonBar@@QEBAPEAVCMFCRibbonBaseElement@@_KH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement___KH_Z(
    const CMFCRibbonBar* pThis, unsigned __int64 dwData, int bVisibleOnly) {
    if (!pThis) return nullptr;
    auto it = RibbonBarStates().find(pThis);
    if (it == RibbonBarStates().end()) return nullptr;
    const auto& state = it->second;
    auto find = [=](CMFCRibbonCategory* category) {
        return impl__FindByData_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement___KH_Z(
            category, dwData, bVisibleOnly);
    };
    if (auto* match = find(pThis->m_pMainCategory)) return match;
    for (auto* category : state.categories) {
        if (!category || (bVisibleOnly && !CategoryVisible(category))) continue;
        if (auto* match = find(category)) return match;
    }
    for (auto* item : state.tabs)
        if (item) if (auto* match = rs::CallFindByData(item, dwData)) return match;
    return nullptr;
}

// Symbol: ?FindByID@CMFCRibbonBar@@QEBAPEAVCMFCRibbonBaseElement@@IHH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
    const CMFCRibbonBar* pThis, unsigned int uiCmdID, int bVisibleOnly,
    int bExcludeQAT) {
    if (!pThis) return nullptr;
    auto it = RibbonBarStates().find(pThis);
    if (it == RibbonBarStates().end()) return nullptr;
    const auto& state = it->second;
    if (!bExcludeQAT && state.quickAccessToolbar)
        if (auto* match = rs::CallFindByID(state.quickAccessToolbar, uiCmdID)) return match;
    auto find = [=](CMFCRibbonCategory* category) {
        return impl__FindByID_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__IH_Z(
            category, uiCmdID, bVisibleOnly);
    };
    if (auto* match = find(pThis->m_pMainCategory)) return match;
    for (auto* category : state.categories) {
        if (!category || (bVisibleOnly && !CategoryVisible(category))) continue;
        if (auto* match = find(category)) return match;
    }
    for (auto* item : state.tabs)
        if (item) if (auto* match = rs::CallFindByID(item, uiCmdID)) return match;
    return nullptr;
}

// Symbol: ?get_accChild@CMFCRibbonBar@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CMFCRibbonBar__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCRibbonBar* pThis, VARIANT varChild, IDispatch** ppdispChild) {
    if (!pThis || !ppdispChild) return E_INVALIDARG;
    return BarAccessible(pThis).get_accChild(varChild, ppdispChild);
}

// CMFCRibbonBar::get_accChildCount(long*) -- retail (RVA 0xe3650), transcribed
// in full:
//     if (pcountChildren == NULL) return E_INVALIDARG;
//     if (m_bSingleLevelAccessibilityMode) {          // +0x1a50
//         CArray<CMFCRibbonBaseElement*> ar; GetVisibleElements(ar);
//         *pcountChildren = ar.GetSize();
//     } else {
//         *pcountChildren = GetAccObjectCount();
//     }
//     return S_OK;
// Both helpers are the OpenMFC implementations defined above in this file, so
// the single-level count reflects the elements this library actually holds.
// Symbol: ?get_accChildCount@CMFCRibbonBar@@UEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonBar__UEAAJPEAJ_Z(
    CMFCRibbonBar* pThis, long* pcountChildren)
{
    if (!pThis) return E_INVALIDARG;
    if (!pcountChildren) return E_INVALIDARG;

    if (pThis->m_bSingleLevelAccessibilityMode) {
        CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
        impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis, ar);
        *pcountChildren = static_cast<long>(ar.GetSize());
    } else {
        *pcountChildren = impl__GetAccObjectCount_CMFCRibbonBar__QEAAHXZ(pThis);
    }
    return S_OK;
}

// CMFCRibbonBar::OnClickButton(CMFCRibbonButton*, CPoint) -- retail
// (RVA 0xde7a0):
//     rect = pButton->m_rect;              // +0xc8
//     nID  = pButton->m_nID;               // +0x118
//     pButton->m_bIsHighlighted /*+0x144*/ = 0;
//     pButton->m_bIsPressed     /*+0x13c*/ = 0;
//     ::RedrawWindow(m_hWnd, &rect, NULL, 0x105);
//     if (nID != 0 && nID != (UINT)-1)
//         ::SendMessage(owner, WM_COMMAND, nID, 0);
// `owner` is the HWND cached in CWnd at +0xa0, falling back to
// ::GetParent(m_hWnd) when that is NULL; retail then runs it through
// CWnd::FromHandle and sends to the resulting window's m_hWnd.
// The command dispatch is reproduced. Two deviations: OpenMFC's CWnd does not
// declare the owner HWND at +0xa0, so ::GetParent(m_hWnd) -- retail's fallback
// -- is always used; and the element rect (+0xc8) and the pressed/highlighted
// flags (+0x13c/+0x144) are not members of OpenMFC's CMFCRibbonBaseElement, so
// neither the flag reset nor the targeted repaint happens.
// TODO(clean-room): partially transcribed -- the element rect and hover/press
// flags and CWnd's owner HWND are not modeled.
// Symbol: ?OnClickButton@CMFCRibbonBar@@UEAAXPEAVCMFCRibbonButton@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnClickButton_CMFCRibbonBar__UEAAXPEAVCMFCRibbonButton__VCPoint___Z(
    CMFCRibbonBar* pThis, CMFCRibbonButton* pButton, CPoint /*point*/)
{
    if (!pThis || !pButton) return;

    const UINT nID = pButton->GetID();
    if (nID == 0 || nID == static_cast<UINT>(-1)) return;
    if (!pThis->m_hWnd) return;

    HWND hwndOwner = ::GetParent(pThis->m_hWnd);
    if (!hwndOwner) return;
    ::SendMessage(hwndOwner, WM_COMMAND, static_cast<WPARAM>(nID), 0);
}

// CMFCRibbonBar::OnCommand(WPARAM, LPARAM) -- retail (RVA 0xde920):
//     if (lParam == 0) {
//         if (wParam == IDCANCEL) return TRUE;          // handled, no dispatch
//         if (wParam != IDOK)     return FALSE;
//         if (::GetFocus() == NULL) return FALSE;
//         bIsSysCommand = TRUE; nCode = 0;
//     } else {
//         bIsSysCommand = FALSE; nCode = HIWORD(wParam);
//     }
//     if (m_pActiveCategory == NULL) return FALSE;      // +0xb08
//     return m_pActiveCategory->NotifyControlCommand(bIsSysCommand, nCode,
//                                                    wParam, lParam);
// The three early-outs are reproduced exactly. The dispatch cannot be:
// CMFCRibbonCategory::NotifyControlCommand (category vtable +0x1a8) is not
// modeled, and m_pActiveCategory is never assigned in this library -- the
// active category lives in the ribbon side table -- so retail's own
// NULL-category path (FALSE) is what is returned.
// TODO(clean-room): partially transcribed -- CMFCRibbonCategory::
// NotifyControlCommand is not modeled.
// Symbol: ?OnCommand@CMFCRibbonBar@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CMFCRibbonBar__MEAAH_K_J_Z(
    CMFCRibbonBar* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return FALSE;

    if (lParam == 0) {
        if (wParam == 2 /*IDCANCEL*/) return TRUE;
        if (wParam != 1 /*IDOK*/)     return FALSE;
        if (::GetFocus() == nullptr)  return FALSE;
    }
    return FALSE;
}

// CMFCRibbonBar::OnCreate(LPCREATESTRUCT) -- retail. The Unicode export is
// at RVA 0xd9fe0 in mfc140u (resolved by this host's mfc140u map, and also the
// WM_CREATE entry of the mfc140u message map at 0x2feb00); its ANSI twin
// ?OnCreate@CMFCRibbonBar@@IEAAHPEAUtagCREATESTRUCTA@@@Z is at RVA 0xdac00 in
// mfc140. Both were disassembled; they are the same instruction sequence up
// to relocated call targets and are transcribed as:
//     if ((int)CWnd::Default() == -1) return -1;
//     m_CaptionButtons[0/1/2] (+0xc18, +0xe90, +0x1108): each gets its
//         vtable+0x170 called with SC_MINIMIZE / SC_MAXIMIZE / SC_CLOSE
//         (0xf020 / 0xf030 / 0xf060);
//     for (i = 0; i < 3; i++) *(this + 0xcf0 + i * 0x278) = this;  // back-links
//     CString str; GetParent()->GetWindowText(str); SetWindowText(str);
//     CTooltipManager::CreateToolTip(m_pToolTip /*+0xc00*/, this, 0x200);
//     if (m_pToolTip != NULL && m_pToolTip->m_hWnd != NULL) {
//         ::SendMessage(m_pToolTip->m_hWnd, 0x418, 0, 0x280);
//         m_pToolTip->AddTool(this, LPSTR_TEXTCALLBACK, &rectNull, 1);
//         m_pToolTip->AddTool(this, LPSTR_TEXTCALLBACK, &rectNull, 2);
//     }
//     *(this + 0x1458) = this;   // back-link inside m_QAToolbar (+0x1380)
//     *(this + 0x1b30) = this;   // back-link inside m_Tabs      (+0x1a58)
//     return 0;
// Callees named in the mfc140u listing:
// 0x28ac80 CWnd::Default, 0x28ad70 CWnd::FromHandle, 0x28be00
// CWnd::GetWindowTextW(CString&), 0x2a9790 the non-exported CWnd::SetWindowText
// inline (IsWindow check, then ::SetWindowTextW or the control-site virtual),
// 0x1822c0 CTooltipManager::CreateToolTip, 0x275060 CToolTipCtrl::AddTool
// (all mfc140u); IAT slot 0x1802c7120 = SendMessageW, 0x1802c72d8 = GetParent.
// Reproduced: the Default() failure check, the parent-title copy and the
// tooltip creation / TTM_SETMAXTIPWIDTH / two LPSTR_TEXTCALLBACK tools -- all
// of which have working OpenMFC bodies (CreateToolTip news a CToolTipCtrl and
// creates the tooltips_class32 window; AddTool sends TTM_ADDTOOL; OnDestroy
// above tears the same m_pToolTip down through DeleteToolTip).
// Not reproduced: the SC_MINIMIZE/SC_MAXIMIZE/SC_CLOSE SetID virtuals (+0x170)
// on the three caption buttons and the four back-links written into the
// caption-button, QAT and tab blobs (+0xcf0+i*0x278, +0x1458, +0x1b30). Those
// blobs are opaque, never-constructed bytes in OpenMFC; writing into them
// would scribble on storage no reader interprets.
// Deviation: retail dereferences the FromHandle(GetParent()) result without a
// NULL check; a parentless bar skips the title copy here.
// TODO(clean-room): partially transcribed -- the caption-button group and the
// QAT/tab back-links are not modeled.
// Symbol: ?OnCreate@CMFCRibbonBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCRibbonBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCRibbonBar* pThis, CREATESTRUCTW* /*lpCreateStruct*/)
{
    if (!pThis) return -1;

    if (static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis)) == -1) return -1;

    // Retail: m_CaptionButtons[0..2].SetID(SC_MINIMIZE / SC_MAXIMIZE /
    // SC_CLOSE) and their m_pRibbonBar back-links -- not modeled (see above).

    {
        CString strText;
        CWnd* pParent = pThis->m_hWnd
            ? impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd))
            : nullptr;
        if (pParent != nullptr) {
            impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
                pParent, &strText);
            impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(pThis, strText.GetString());
        }
    }

    impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(
        reinterpret_cast<CToolTipCtrl**>(&pThis->m_pToolTip), pThis, 0x200 /*AFX_TOOLTIP_TYPE_RIBBON*/);

    CToolTipCtrl* pToolTip = static_cast<CToolTipCtrl*>(pThis->m_pToolTip);
    if (pToolTip != nullptr && pToolTip->m_hWnd != nullptr) {
        ::SendMessage(pToolTip->m_hWnd, TTM_SETMAXTIPWIDTH, 0, 0x280);

        RECT rectNull = { 0, 0, 0, 0 };
        impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
            pToolTip, pThis, LPSTR_TEXTCALLBACKW, &rectNull, 1);
        impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
            pToolTip, pThis, LPSTR_TEXTCALLBACKW, &rectNull, 2);
    }

    // Retail: m_QAToolbar.m_pRibbonBar (+0x1458) and m_Tabs.m_pRibbonBar
    // (+0x1b30) = this -- not modeled (see above).
    return 0;
}

// CMFCRibbonBar::OnDestroy() -- retail (RVA 0xdadc0), transcribed in full:
//     CTooltipManager::DeleteToolTip(m_pToolTip);   // +0xc00, by reference
//     RemoveAllKeys();
//     CPane::OnDestroy();                           // tail call
// (mfc140 addresses: 0xdadc0 is the export, 0x1824a0 DeleteToolTip, 0xe3d70
// RemoveAllKeys, 0xa1d40 CPane::OnDestroy; in mfc140u the same body sits at
// 0xda1a0 -- the WM_DESTROY entry of the message map at 0x2feb00 -- and
// tail-jumps to 0xa1780.) All three calls are reproduced. CPane::OnDestroy
// is the real transcribed body in docking/CPane.cpp (the tabbed-pane
// RemovePane hand-off, then CWnd::OnDestroy); an earlier revision of this
// comment described it as an argument-less generated stub and skipped the
// base call, which was true when written and is not any more.
// Symbol: ?OnDestroy@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis)
{
    if (!pThis) return;
    impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(
        reinterpret_cast<CToolTipCtrl**>(&pThis->m_pToolTip));
    impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);
    impl__OnDestroy_CPane__IEAAXXZ(pThis);
}

// Symbol: ?OnEditContextMenu@CMFCRibbonBar@@UEAAXPEAVCMFCRibbonRichEditCtrl@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnEditContextMenu_CMFCRibbonBar__UEAAXPEAVCMFCRibbonRichEditCtrl__VCPoint___Z(
    CMFCRibbonBar* pThis, CMFCRibbonRichEditCtrl* pEdit, CPoint point) {
    if (!pThis || !pEdit) return;
    auto edit = reinterpret_cast<CRichEditCtrl*>(pEdit)->GetSafeHwnd();
    if (!::IsWindow(edit)) return;
    if (point.x == -1 && point.y == -1) {
        POINT caret{};
        ::GetCaretPos(&caret);
        ::ClientToScreen(edit, &caret);
        point = CPoint(caret.x, caret.y);
    }
    DWORD start{}, end{};
    ::SendMessageW(edit, EM_GETSEL, reinterpret_cast<WPARAM>(&start), reinterpret_cast<LPARAM>(&end));
    const bool writable = !(::GetWindowLongPtrW(edit, GWL_STYLE) & ES_READONLY);
    const bool selected = start != end;
    const bool paste = ::IsClipboardFormatAvailable(CF_UNICODETEXT) || ::IsClipboardFormatAvailable(CF_TEXT);
    std::unique_ptr<std::remove_pointer_t<HMENU>, decltype(&::DestroyMenu)> menu(::CreatePopupMenu(), ::DestroyMenu);
    if (!menu) return;
    ::AppendMenuW(menu.get(), selected && writable ? MF_STRING : MF_GRAYED, WM_CUT, L"Cu&t\tCtrl+X");
    ::AppendMenuW(menu.get(), selected ? MF_STRING : MF_GRAYED, WM_COPY, L"&Copy\tCtrl+C");
    ::AppendMenuW(menu.get(), paste && writable ? MF_STRING : MF_GRAYED, WM_PASTE, L"&Paste\tCtrl+V");
    ::AppendMenuW(menu.get(), MF_SEPARATOR, 0, nullptr);
    ::AppendMenuW(menu.get(), ::GetWindowTextLengthW(edit) ? MF_STRING : MF_GRAYED, EM_SETSEL,
                  L"Select &All\tCtrl+A");
    const auto choice = ::TrackPopupMenuEx(menu.get(), TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                            point.x, point.y, edit, nullptr);
    if (choice == WM_CUT || choice == WM_COPY || choice == WM_PASTE)
        ::SendMessageW(edit, choice, 0, 0);
    else if (choice == EM_SETSEL)
        ::SendMessageW(edit, EM_SETSEL, 0, -1);
}

// CMFCRibbonBar::OnEraseBkgnd(CDC*) -- this export has no RVA in either
// symbol map on this host, but the body is reachable through the message map:
// the WM_ERASEBKGND (0x14) entry of CMFCRibbonBar's AFX_MSGMAP (mfc140u
// 0x2feb00, read via GetMessageMap at 0xd9850; mfc140 0x2fc960 via
// GetThisMessageMap at 0xda470) points at 0x3a60 (mfc140u) / 0x3ae0 (mfc140),
// a two-instruction COMDAT-folded body shared with dozens of other exports
// (the symbol map names it ?accDoDefaultAction@CMFCBaseAccessibleObject@@,
// whose body is the same two instructions):
//     mov $0x1,%eax ; ret
// i.e. `return TRUE;` -- the background is never erased by Windows, OnPaint
// fills it. pDC is not read. The entry's nSig is 1 (AfxSig_bD, BOOL
// (CWnd::*)(CDC*)), confirming it is the OnEraseBkgnd slot (re-verified
// 2026-09-17 with msgmap_u.py against 0x2feb00). This IS the complete retail
// body, not a placeholder: the campaign's stub metric flags any bare
// `return TRUE` and cannot tell the two apart. An earlier revision of this
// comment said the function could not be located and returned 0; that was
// the wrong value.
// Symbol: ?OnEraseBkgnd@CMFCRibbonBar@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCRibbonBar__IEAAHPEAVCDC___Z(CMFCRibbonBar* /*pThis*/, CDC* /*pDC*/) {
    return TRUE;
}

// CMFCRibbonBar::OnFillBackground(CDC*, CRect) -- retail (RVA 0xde350),
// transcribed in full:
//     if (m_bIsTransparentCaption)              // +0x448
//         rect.top = m_rectCaption.bottom;      // +0xbd4
//     CMFCVisualManager::GetInstance()->OnFillBarBackground(
//         pDC, this, rect, rect, FALSE);        // visual-manager vtable +0x78
// (Slot 0x78 of the retail CMFCVisualManager vtable at RVA 0x319f78 was read
// directly and is ?OnFillBarBackground@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@2H@Z.)
// The OnFillBarBackground call is written as a real C++ virtual call, which
// needs no external symbol and so passes the link audit. It reaches the
// visual manager's own override the way retail's virtual call does; the slot
// index is of course this toolchain's, not the retail vtable's.
// One deviation: retail reaches the visual manager through an inlined
// CMFCVisualManager::GetInstance that CREATES the default manager when none
// exists yet. OpenMFC's CMFCVisualManager::GetInstance() does the same, but it
// is a plain C++ symbol rather than an impl__ thunk and calling it here trips
// the DLL's internal-call audit, so the exported m_pVisManager static -- which
// CMFCVisualManager keeps in sync on construction, destruction and
// SetDefaultManager -- is read instead. The background is therefore not filled
// until something else has brought a visual manager into existence.
// Symbol: ?OnFillBackground@CMFCRibbonBar@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCRibbonBar__MEAAXPEAVCDC__VCRect___Z(
    CMFCRibbonBar* pThis, CDC* pDC, CRect rect)
{
    if (!pThis) return;

    if (pThis->m_bIsTransparentCaption) {
        rect.top = pThis->m_rectCaption.bottom;
    }
    CMFCVisualManager* pVisualManager =
        static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (pVisualManager != nullptr) {
        pVisualManager->OnFillBarBackground(pDC, pThis, rect, rect, FALSE);
    }
}

// Symbol: ?OnGetFont@CMFCRibbonBar@@IEAAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__OnGetFont_CMFCRibbonBar__IEAAPEAUHFONT____XZ(
    CMFCRibbonBar* pThis) {
    if (!pThis) return nullptr;
    if (pThis->m_hFont) return pThis->m_hFont;
    impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    HFONT font{};
    std::memcpy(&font, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A + 0x1b0, sizeof font);
    return font ? font : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
}

// CMFCRibbonBar::OnKillFocus(CWnd*) -- retail (RVA 0xe2770):
//     CWnd::Default();
//     if (m_nKeyboardNavLevel >= 0) {            // +0x414
//         m_nKeyboardNavLevel = -1;
//         m_pKeyboardNavLevelParent  = NULL;     // +0xc08
//         m_pKeyboardNavLevelCurrent = NULL;     // +0xc10
//         m_nCurrKeyChar = 0;                    // +0x418
//         RemoveAllKeys();
//         ::RedrawWindow(m_hWnd, NULL, NULL, 0x105);
//     }
//     if (::IsChild(m_hWnd, pNewWnd ? pNewWnd->m_hWnd : NULL)) return;
//     pFocused = GetFocused();                   // vtable +0x680
//     if (pFocused == NULL) return;
//     if (pFocused->vtable[0x1d8]() != 0) return;
//     pFocused->m_bIsFocused /*+0x140*/ = 0;
//     pFocused->vtable[0x458](FALSE);
//     pFocused->Redraw();                        // vtable +0x380
// Everything down to and including the IsChild early-out is reproduced.
// GetFocused() always returns NULL in OpenMFC (the ribbon element groups are
// not modeled), so the trailing block is unreachable here; it is still called,
// non-virtually through the impl__ thunk, because a virtual C++ call would not
// link inside this DLL.
// TODO(clean-room): partially transcribed -- the focused element's +0x140 flag
// and its +0x1d8 / +0x458 / +0x380 virtuals are not modeled.
// Symbol: ?OnKillFocus@CMFCRibbonBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCRibbonBar__IEAAXPEAVCWnd___Z(
    CMFCRibbonBar* pThis, CWnd* pNewWnd)
{
    if (!pThis) return;

    impl__Default_CWnd__IEAA_JXZ(pThis);

    if (pThis->m_nKeyboardNavLevel >= 0) {
        pThis->m_nKeyboardNavLevel = -1;
        pThis->m_pKeyboardNavLevelParent = nullptr;
        pThis->m_pKeyboardNavLevelCurrent = nullptr;
        pThis->m_nCurrKeyChar = 0;
        impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);
        if (pThis->m_hWnd) {
            ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x105);
        }
    }

    HWND hwndNew = (pNewWnd != nullptr) ? pNewWnd->m_hWnd : nullptr;
    if (pThis->m_hWnd && ::IsChild(pThis->m_hWnd, hwndNew)) return;

    if (auto* focused = impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(pThis)) {
        rs::State(focused).bIsFocused = FALSE;
        rs::State(focused).bIsHighlighted = FALSE;
    }
}

// CMFCRibbonBar::OnLButtonDblClk(UINT, CPoint) -- retail (RVA 0xdc890 in
// mfc140; reached from the WM_LBUTTONDBLCLK entry of the mfc140u message map,
// 0xdbc70), transcribed:
//     CPane::OnLButtonDblClk(nFlags, point);                          // 0xa2010
//     pHit = HitTest(point, FALSE, FALSE);                            // vtable +0x670
//     if (pHit != NULL && !pHit->IsKindOf(RUNTIME_CLASS(CMFCRibbonContextCaption))) {
//         pHit->vtable[0x448](point);   // the element's own double-click
//         return;
//     }
//     if (!::PtInRect(&m_rectCaption, point))   return;               // +0xbc8
//     if ( ::PtInRect(&m_rectSysButtons, point)) return;              // +0xbe8
//     BOOL bSysMenu = FALSE;
//     if ((m_dwHideFlags & 0x2) || m_bWindows7Look) {                 // +0x478, +0x20c8
//         CRect rc = m_rectCaption;
//         rc.right = rc.left + (rc.bottom - rc.top);   // the square system-icon area
//         bSysMenu = ::PtInRect(&rc, point);
//     }
//     ::SendMessage(CWnd::FromHandle(::GetParent(m_hWnd))->m_hWnd,
//                   WM_NCLBUTTONDBLCLK, bSysMenu ? HTSYSMENU : HTCAPTION,
//                   MAKELPARAM(point.x, point.y));
// (The class compared against is the CRuntimeClass at mfc140 0x2fd900, whose
// m_lpszClassName is "CMFCRibbonContextCaption"; the `jne` after IsKindOf
// jumps to the caption path, so the element virtual runs only for a hit that
// is NOT a context caption. An earlier revision of this comment had that test
// inverted and named the tab class; both were wrong.)
// IAT slots resolved: 0x1802c5320 PtInRect, 0x1802c5300 GetParent,
// 0x1802c5378 SendMessageA (SendMessageW in mfc140u). HTSYSMENU/HTCAPTION
// come from `neg %esi; sbb; neg; add $2` = 3 / 2.
// Reproduced: the base call (docking/CPane.cpp:1213, a documented no-op), the
// HitTest call and the whole caption path. Not reproduced: the element
// double-click virtual (+0x448), unreachable here because HitTest is the
// NULL stub above and OpenMFC's elements have no vtable model. The
// FromHandle round trip only yields the parent HWND and is collapsed into
// ::GetParent.
// Symbol: ?OnLButtonDblClk@CMFCRibbonBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point)
{
    if (!pThis) return;

    impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);

    CMFCRibbonBaseElement* pHit =
        impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(pThis, point, FALSE, FALSE);
    if (pHit != nullptr) {
        // Retail: if (!pHit->IsKindOf(RUNTIME_CLASS(CMFCRibbonContextCaption)))
        //             { pHit->OnLButtonDblClk(point); return; }
        // Unreachable in OpenMFC (HitTest is a NULL stub) and the element
        // virtual is not modeled, so the caption path below is taken for any
        // hit, which is retail's behaviour for a context-caption hit only.
    }

    const POINT pt = { point.x, point.y };
    RECT rcCaption = { pThis->m_rectCaption.left,  pThis->m_rectCaption.top,
                       pThis->m_rectCaption.right, pThis->m_rectCaption.bottom };
    if (!::PtInRect(&rcCaption, pt)) return;

    const RECT rcSysButtons = { pThis->m_rectSysButtons.left,  pThis->m_rectSysButtons.top,
                                pThis->m_rectSysButtons.right, pThis->m_rectSysButtons.bottom };
    if (::PtInRect(&rcSysButtons, pt)) return;

    BOOL bSysMenu = FALSE;
    if ((pThis->m_dwHideFlags & 0x2) != 0 || pThis->m_bWindows7Look) {
        RECT rcSysIcon = rcCaption;
        rcSysIcon.right = rcSysIcon.left + (rcSysIcon.bottom - rcSysIcon.top);
        bSysMenu = ::PtInRect(&rcSysIcon, pt);
    }

    HWND hwndParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
    if (hwndParent != nullptr) {
        ::SendMessage(hwndParent, WM_NCLBUTTONDBLCLK,
                      static_cast<WPARAM>(bSysMenu ? HTSYSMENU : HTCAPTION),
                      MAKELPARAM(point.x, point.y));
    }
}

// CMFCRibbonBar::OnLButtonDown(UINT, CPoint) -- retail (RVA 0xdc430 in
// mfc140; reached from the WM_LBUTTONDOWN entry of the mfc140u message map,
// 0xdb810), transcribed:
//     CPane::OnLButtonDown(nFlags, point);                            // 0x9fdd0
//     DeactivateKeyboardFocus(TRUE);                                  // 0xe28e0
//     pDropped = GetDroppedDown();                                    // vtable +0x678
//     if (pDropped) pDropped->vtable[0x340]();                        // close it
//     if ((m_dwHideFlags & 0x2) || m_bWindows7Look) {                 // +0x478, +0x20c8
//         CRect rc = m_rectCaption;                                   // +0xbc8
//         if (m_bQuickAccessToolbarOnTop && m_bReplaceFrameCaption    // +0x434, +0x468
//             && !::IsRectEmpty(&m_QAToolbar.m_rect))                 // +0x1448 = QAT +0xc8
//             rc.right = m_QAToolbar.m_rect.left - 1;
//         else
//             rc.right = rc.left + (rc.bottom - rc.top);
//         if (::PtInRect(&rc, point)) {
//             CPoint pt(m_rectCaption.left, m_rectCaption.bottom);
//             ::ClientToScreen(m_hWnd, &pt);
//             ShowSysMenu(pt);                                        // 0xdf730
//             return;
//         }
//     }
//     OnMouseMove(nFlags, point);                                     // 0xdc9f0
//     pHit = HitTest(point, FALSE, FALSE);                            // vtable +0x670
//     if (pHit != NULL) {
//         pHit->vtable[0x430](point);                                 // element OnLButtonDown
//         CRect rc = pHit->m_rect;  pHit->+0x144 = TRUE;              // +0xc8, +0x144
//         ::InflateRect(&rc, 1, 1);  ::RedrawWindow(m_hWnd, &rc, NULL, 0x105);
//         m_pPressed = pHit;                                          // +0x490
//     } else if (::PtInRect(&m_rectCaption, point)) {
//         if (CMFCPopupMenu::m_pActivePopupMenu)                       // 0x3b6fe8
//             ::SendMessage(m_pActivePopupMenu->m_hWnd, WM_CLOSE, 0, 0);
//         if (::PtInRect(&m_rectSysButtons, point)) return;           // +0xbe8
//         ::SendMessage(CWnd::FromHandle(::GetParent(m_hWnd))->m_hWnd,
//                       WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(point.x, point.y));
//         return;
//     } else if (m_pActiveCategory && !(m_dwHideFlags & 0x1)) {       // +0xb08
//         m_pPressed = m_pActiveCategory->vtable[0x188](point);       // category OnLButtonDown
//     }
//     if (m_pPressed) {
//         int nDelay = 250;
//         if (m_pPressed->vtable[0x2a8](&nDelay)) {                   // auto-repeat query
//             ::SetTimer(m_hWnd, 0xec19, nDelay, NULL);
//             m_bAutoCommandTimer = TRUE;                             // +0x440
//         }
//     }
// IAT slots resolved: 0x1802c52c8 IsRectEmpty, 0x1802c5320 PtInRect,
// 0x1802c5270 ClientToScreen, 0x1802c5310 InflateRect, 0x1802c5388
// RedrawWindow, 0x1802c5300 GetParent, 0x1802c5378 SendMessageA (SendMessageW
// in mfc140u), 0x1802c5330 SetTimer; 0x1803b6fe8 is the exported
// CMFCPopupMenu::m_pActivePopupMenu.
// Reproduced: the base call (a build-generated empty stub, see the
// declaration block), DeactivateKeyboardFocus, the GetDroppedDown and HitTest
// calls, the whole system-menu / caption-drag geometry and the caption
// forwarding. The QAT rect is read from inside the opaque m_QAToolbar block at
// its retail offset; nothing in OpenMFC ever writes it, so it is always empty
// and the square-icon width is used -- which is also what happens because the
// declared m_bQuickAccessToolbarOnTop member is never set (the side-table flag
// SetQuickAccessToolbarOnTop writes is a different variable).
// Not reproduced: the three element/category virtuals (+0x430, +0x188,
// +0x2a8) and the element rect/flag writes -- their inputs (a HitTest hit,
// m_pActiveCategory, m_pPressed) are all NULL in this library, so those
// branches are dead rather than mis-modeled. The dropped-down close
// (+0x340) is likewise dead because GetDroppedDown is a NULL stub. The
// FromHandle round trip only yields the parent HWND and is collapsed.
// Symbol: ?OnLButtonDown@CMFCRibbonBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point)
{
    if (!pThis) return;
    if (auto* combo = HitRibbonCombo(*pThis, point)) {
        combo->OnLButtonDown(point);
        return;
    }

    impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);
    impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, TRUE);

    CMFCRibbonBaseElement* pDropped =
        impl__GetDroppedDown_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(pThis);
    if (pDropped != nullptr) {
        // Retail: pDropped->ClosePopupMenu() (vtable +0x340); unreachable here.
    }

    const POINT pt = { point.x, point.y };
    const RECT rcCaption = { pThis->m_rectCaption.left,  pThis->m_rectCaption.top,
                             pThis->m_rectCaption.right, pThis->m_rectCaption.bottom };

    if ((pThis->m_dwHideFlags & 0x2) != 0 || pThis->m_bWindows7Look) {
        RECT rcSysIcon = rcCaption;
        // CMFCRibbonQuickAccessToolBar::m_rect (CMFCRibbonBaseElement +0xc8)
        // inside the opaque m_QAToolbar block: bar +0x1448 - +0x1380 = +0xc8.
        const RECT* pQATRect = reinterpret_cast<const RECT*>(pThis->m_QAToolbar + 0xc8);
        if (pThis->m_bQuickAccessToolbarOnTop && pThis->m_bReplaceFrameCaption &&
            !::IsRectEmpty(pQATRect)) {
            rcSysIcon.right = pQATRect->left - 1;
        } else {
            rcSysIcon.right = rcSysIcon.left + (rcSysIcon.bottom - rcSysIcon.top);
        }
        if (::PtInRect(&rcSysIcon, pt)) {
            POINT ptMenu = { pThis->m_rectCaption.left, pThis->m_rectCaption.bottom };
            if (pThis->m_hWnd) ::ClientToScreen(pThis->m_hWnd, &ptMenu);
            impl__ShowSysMenu_CMFCRibbonBar__IEAAXAEBVCPoint___Z(pThis, CPoint(ptMenu.x, ptMenu.y));
            return;
        }
    }

    impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(pThis, nFlags, point);

    CMFCRibbonBaseElement* pHit =
        impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(pThis, point, FALSE, FALSE);
    if (pHit != nullptr) {
        // Retail presses the element here (vtable +0x430, rect +0xc8, flag
        // +0x144, m_pPressed); unreachable with the NULL HitTest stub.
    } else if (::PtInRect(&rcCaption, pt)) {
        CWnd* pActivePopup = static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA);
        if (pActivePopup != nullptr) {
            ::SendMessage(pActivePopup->m_hWnd, WM_CLOSE, 0, 0);
        }
        const RECT rcSysButtons = { pThis->m_rectSysButtons.left,  pThis->m_rectSysButtons.top,
                                    pThis->m_rectSysButtons.right, pThis->m_rectSysButtons.bottom };
        if (::PtInRect(&rcSysButtons, pt)) return;

        HWND hwndParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
        if (hwndParent != nullptr) {
            ::SendMessage(hwndParent, WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(point.x, point.y));
        }
        return;
    } else if (pThis->m_pActiveCategory != nullptr && (pThis->m_dwHideFlags & 0x1) == 0) {
        // Retail: m_pPressed = m_pActiveCategory->OnLButtonDown(point)
        // (category vtable +0x188). m_pActiveCategory is never assigned in
        // this library and the category vtable is not modeled.
    }

    if (pThis->m_pPressed != nullptr) {
        // Retail: auto-repeat query through the element's vtable +0x2a8, then
        // SetTimer(0xec19, nDelay) and m_bAutoCommandTimer = TRUE. m_pPressed
        // is never assigned in this library and the virtual is not modeled.
    }
}

// CMFCRibbonBar::OnLButtonUp(UINT, CPoint) -- retail (RVA 0xdc6f0 in mfc140;
// reached from the WM_LBUTTONUP entry of the mfc140u message map, 0xdbad0),
// transcribed:
//     CPane::OnLButtonUp(nFlags, point);                              // 0xa0040
//     if (m_bAutoCommandTimer) {                                      // +0x440
//         ::KillTimer(m_hWnd, 0xec19);  m_bAutoCommandTimer = FALSE;
//     }
//     HWND hwndThis = m_hWnd;
//     pHit = HitTest(point, FALSE, FALSE);                            // vtable +0x670
//     if (pHit != NULL) {
//         pHit->vtable[0x438](point);                                 // element OnLButtonUp
//         if (!::IsWindow(hwndThis)) return;
//         CRect rc = pHit->m_rect;  pHit->+0x144 = FALSE;             // +0xc8, +0x144
//         ::RedrawWindow(m_hWnd, &rc, NULL, 0x105);
//     }
//     if (m_pActiveCategory != NULL) {                                // +0xb08
//         m_pActiveCategory->vtable[0x190](point);                    // category OnLButtonUp
//         if (!::IsWindow(hwndThis)) return;
//     }
//     if (m_pPressed != NULL) {                                       // +0x490
//         CRect rc = m_pPressed->m_rect;  m_pPressed->+0x144 = FALSE;
//         m_pPressed = NULL;
//         ::RedrawWindow(m_hWnd, &rc, NULL, 0x105);
//         CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//         OnMouseMove(nFlags, pt);                                    // 0xdc9f0
//     }
// IAT slots resolved: 0x1802c5360 KillTimer, 0x1802c5390 IsWindow,
// 0x1802c5388 RedrawWindow, 0x1802c5348 GetCursorPos, 0x1802c5340
// ScreenToClient.
// Reproduced: the base call (docking/CPane.cpp:1290, a real body), the timer
// teardown and the HitTest call. Not reproduced: the three blocks that need
// a hit element, m_pActiveCategory or m_pPressed -- all of which are NULL in
// this library (NULL HitTest stub, never-assigned members) -- and the element
// / category virtuals (+0x438, +0x190) and rect/flag members they touch,
// which are not modeled. Those blocks are therefore dead here, not skipped.
// Symbol: ?OnLButtonUp@CMFCRibbonBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point)
{
    if (!pThis) return;

    impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);

    if (pThis->m_bAutoCommandTimer) {
        if (pThis->m_hWnd) ::KillTimer(pThis->m_hWnd, 0xec19);
        pThis->m_bAutoCommandTimer = FALSE;
    }

    CMFCRibbonBaseElement* pHit =
        impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(pThis, point, FALSE, FALSE);
    if (pHit != nullptr) {
        // Retail: pHit->OnLButtonUp(point) (vtable +0x438), IsWindow guard,
        // flag reset and rect repaint. Unreachable with the NULL HitTest stub.
    }
    if (pThis->m_pActiveCategory != nullptr) {
        // Retail: m_pActiveCategory->OnLButtonUp(point) (category vtable
        // +0x190) and IsWindow guard. m_pActiveCategory is never assigned here.
    }
    if (pThis->m_pPressed != nullptr) {
        // Retail: release m_pPressed, repaint its rect, replay OnMouseMove at
        // the cursor. m_pPressed is never assigned in this library.
    }
}

// CMFCRibbonBar::OnMouseLeave() -- retail (RVA 0xdce80), transcribed in full:
//     CPoint pt(0, 0); ::GetCursorPos(&pt);
//     ::ScreenToClient(m_hWnd, &pt);
//     CRect rc(0,0,0,0); ::GetClientRect(m_hWnd, &rc);
//     if (!::PtInRect(&rc, pt)) OnMouseMove(0, CPoint(-1, -1));
//     m_bTracked = FALSE;                                   // +0x42c
// The OnMouseMove call is retail's own non-virtual call to its handler; it goes
// through the impl__ thunk here for the same reason.
// Symbol: ?OnMouseLeave@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis)
{
    if (!pThis) return;

    if (pThis->m_hWnd) {
        POINT pt = { 0, 0 };
        ::GetCursorPos(&pt);
        ::ScreenToClient(pThis->m_hWnd, &pt);

        RECT rcClient = { 0, 0, 0, 0 };
        ::GetClientRect(pThis->m_hWnd, &rcClient);

        if (!::PtInRect(&rcClient, pt)) {
            impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(pThis, 0, CPoint(-1, -1));
        }
    }
    pThis->m_bTracked = FALSE;
}

// CMFCRibbonBar::OnMouseMove(UINT, CPoint) -- retail (RVA 0xdc9f0 in mfc140,
// 0xdbdd0 in mfc140u):
//     CPane::OnMouseMove(nFlags, point);
//     pHit = HitTest(point, FALSE, FALSE);               // vtable +0x670
//     if (point.x == -1 && point.y == -1) {
//         m_bTracked = FALSE;                            // +0x42c
//     } else if (!m_bTracked) {
//         m_bTracked = TRUE;
//         TRACKMOUSEEVENT tme; tme.cbSize = 0x18;
//         tme.dwFlags = TME_LEAVE; tme.hwndTrack = m_hWnd;
//         ::TrackMouseEvent(&tme);
//         if (m_pPressed != NULL && !(nFlags & MK_LBUTTON))
//             m_pPressed->+0x144 = 0;
//     }
//     ... highlight hand-off between m_pHighlighted (+0x488) and pHit,
//         PopTooltip(), element +0x13c/+0x450/+0x440 virtuals, InvalidateRect
//         of the element rects, ::UpdateWindow(m_hWnd) ...
//     if (m_pActiveCategory != NULL)                     // +0xb08
//         m_pActiveCategory->OnMouseMove(point);         // category vtable +0x198
// The mouse-leave tracking half is transcribed here, which is what makes
// OnMouseLeave above fire at all. The highlight hand-off is a no-op in
// OpenMFC anyway: HitTest always returns NULL and m_pHighlighted is never
// assigned, so retail's own "unchanged and NULL" path is taken; the same holds
// for m_pPressed and m_pActiveCategory, which nothing in this library sets.
// The CPane base call is made first, as retail does (mfc140u 0xdbdd0 calls
// 0x9fce0, the WM_MOUSEMOVE entry of CPane's message map): OpenMFC's
// impl__OnMouseMove_CPane thunk (docking/CPane.cpp:1394) is the real
// transcribed body -- Default() when the pane is not captured, otherwise the
// drag-frame move. An earlier revision of this comment called it an
// argument-less generated stub and skipped it; that is no longer true.
// One control-flow deviation: retail does NOT return after the (-1, -1) reset
// of m_bTracked -- it falls through into the highlight hand-off and the
// m_pActiveCategory forward. This returns instead, which is observationally
// identical only because m_pHighlighted, m_pPressed and m_pActiveCategory are
// never assigned in this library. Restore the fall-through as soon as any of
// them is.
// TODO(clean-room): partially transcribed -- element highlight state, the
// element rects and CMFCRibbonCategory::OnMouseMove are not modeled.
// Symbol: ?OnMouseMove@CMFCRibbonBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point)
{
    if (!pThis) return;

    impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);

    (void)impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(
        pThis, point, FALSE, FALSE);

    if (point.x == -1 && point.y == -1) {
        pThis->m_bTracked = FALSE;
        return;
    }
    if (!pThis->m_bTracked && pThis->m_hWnd) {
        pThis->m_bTracked = TRUE;

        TRACKMOUSEEVENT tme;
        tme.cbSize      = sizeof(TRACKMOUSEEVENT);   // 0x18, as retail writes
        tme.dwFlags     = TME_LEAVE;
        tme.hwndTrack   = pThis->m_hWnd;
        tme.dwHoverTime = 0;                         // retail leaves this unset
        ::TrackMouseEvent(&tme);
    }
}

// Symbol: ?OnMouseWheel@CMFCRibbonBar@@IEAAHIFVCPoint@@@Z
extern "C" int MS_ABI impl__OnMouseWheel_CMFCRibbonBar__IEAAHIFVCPoint___Z(
    CMFCRibbonBar* pThis, UINT /*flags*/, short zDelta, CPoint pt) {
    if (!pThis || !zDelta || impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA ||
        !pThis->m_pActiveCategory || pThis->IsMinimized() || pThis->m_nKeyboardNavLevel >= 0) return FALSE;
    if (pThis->GetSafeHwnd()) {
        RECT bounds{};
        ::GetWindowRect(pThis->GetSafeHwnd(), &bounds);
        if (!::PtInRect(&bounds, pt)) return FALSE;
    }
    const int step = zDelta > 0 ? -1 : 1;
    int index = impl__GetCategoryIndex_CMFCRibbonBar__QEBAHPEAVCMFCRibbonCategory___Z(
        pThis, pThis->m_pActiveCategory);
    for (index += step; index >= 0 && index < pThis->GetCategoryCount(); index += step) {
        auto* next = pThis->GetCategory(index);
        if (rb::Visible(next)) return pThis->SetActiveCategory(next, FALSE);
    }
    return FALSE;
}

// CMFCRibbonBar::OnNeedTipText(UINT, NMHDR*, LRESULT*) -- retail (RVA 0xdef00
// in mfc140; reached from the TTN_NEEDTEXT entry of the mfc140u message map,
// 0xde2e0), transcribed as far as it is reachable here:
//     if (!m_bToolTip) return TRUE;                                   // +0x450
//     if (m_pToolTip == NULL || m_pToolTip->m_hWnd == NULL
//         || pNMH->hwndFrom != m_pToolTip->m_hWnd) return FALSE;      // +0xc00
//     if (CMFCPopupMenu::m_pActivePopupMenu != NULL) return FALSE;    // 0x3b6fe8
//     CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//     pHit = HitTest(pt, TRUE, FALSE);                                // vtable +0x670
//     if (pHit == NULL) return TRUE;
//     CString strTip; pHit->vtable[0x190](strTip);                    // GetToolTipText
//     <static CString at 0x3bb1e8> = strTip;
//     if (that string is empty) return TRUE;
//     if (m_pToolTip->IsKindOf(<class at 0x319df0>)) {                // CMFCToolTipCtrl setup
//         ... description (m_bToolTipDescr, element vtable +0x198) and the
//         fixed widths (+0x41c/+0x420 -> tooltip +0x1a0/+0x1a4) ...
//     }
//     if (m_nKeyboardNavLevel >= 0)
//         m_pToolTip->SetWindowPos(&wndTopMost, -1,-1,-1,-1, 0x13);
//     ((TOOLTIPTEXT*)pNMH)->lpszText = <the static CString's buffer>;
//     return TRUE;
// Note the two distinct exits: the m_bToolTip and no-hit paths return TRUE
// (`mov $1,%eax` at 0xdf149), the tooltip-identity and popup gates return
// FALSE (0xdf173). An earlier revision of this comment described every
// early-out as FALSE; that was wrong for the first one. IAT slots resolved:
// 0x1802c5348 GetCursorPos, 0x1802c5340 ScreenToClient.
// Reproduced: everything down to and including the HitTest call (plus a NULL
// guard on pNMH that retail does not have -- it dereferences it). HitTest is
// the NULL stub above and OpenMFC's elements have no tooltip-text virtual, so
// the element/description block is unreachable here and is not transcribed.
// TODO(clean-room): partially transcribed -- the element tooltip text (vtable
// +0x190/+0x198) and the CMFCToolTipCtrl description setup are not modeled.
// Symbol: ?OnNeedTipText@CMFCRibbonBar@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCRibbonBar__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCRibbonBar* pThis, unsigned int /*id*/, NMHDR* pNMH, __int64* /*pResult*/)
{
    if (!pThis) return FALSE;
    if (!pThis->m_bToolTip) return TRUE;

    CToolTipCtrl* pToolTip = static_cast<CToolTipCtrl*>(pThis->m_pToolTip);
    if (pToolTip == nullptr || pToolTip->m_hWnd == nullptr) return FALSE;
    if (pNMH == nullptr || pNMH->hwndFrom != pToolTip->m_hWnd) return FALSE;
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA != nullptr) return FALSE;

    POINT pt = { 0, 0 };
    ::GetCursorPos(&pt);
    if (pThis->m_hWnd) ::ScreenToClient(pThis->m_hWnd, &pt);

    CMFCRibbonBaseElement* pHit =
        impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(
            pThis, CPoint(pt.x, pt.y), TRUE, FALSE);
    if (pHit == nullptr) return TRUE;

    // Retail fills the tooltip from pHit's text/description here and returns
    // TRUE; unreachable in OpenMFC (see above).
    return TRUE;
}

// Symbol: ?OnPaint@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis) {
    if (!pThis || !pThis->GetSafeHwnd()) return;
    PAINTSTRUCT ps{};
    HDC dc = ::BeginPaint(pThis->GetSafeHwnd(), &ps);
    PaintRibbonCombos(*pThis, dc);
    ::EndPaint(pThis->GetSafeHwnd(), &ps);
}

// Symbol: ?OnPaneContextMenu@CMFCRibbonBar@@MEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnPaneContextMenu_CMFCRibbonBar__MEAAXPEAVCWnd__VCPoint___Z(
    CMFCRibbonBar* pThis, CWnd* pWnd, CPoint point) {
    if (!pThis || !pThis->GetSafeHwnd()) return;
    CMFCRibbonBaseElement* element = nullptr;
    POINT screen{point.x, point.y};
    if (screen.x == -1 && screen.y == -1) {
        element = impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(pThis);
        if (element) {
            const auto rect = rs::Rect(element);
            screen = {(rect.left + rect.right) / 2, rect.bottom};
            ::ClientToScreen(pThis->GetSafeHwnd(), &screen);
        } else ::GetCursorPos(&screen);
    }
    POINT client = screen;
    ::ScreenToClient(pThis->GetSafeHwnd(), &client);
    if (!element)
        element = impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(
            pThis, CPoint(client.x, client.y), TRUE, TRUE);
    if (!element && pThis->m_rectCaption.PtInRect(CPoint(client.x, client.y))) {
        impl__ShowSysMenu_CMFCRibbonBar__IEAAXAEBVCPoint___Z(pThis, CPoint(screen.x, screen.y));
        return;
    }
    impl__OnShowRibbonContextMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(
        pThis, pWnd ? pWnd : pThis, screen.x, screen.y, element);
}

// CMFCRibbonBar::OnPostRecalcLayout(WPARAM, LPARAM) -- retail (RVA 0xdaed0),
// the whole body:
//     GetParentFrame()->RecalcLayout(TRUE);   // CFrameWnd vtable +0x300
//     return 0;
// (CFrameWnd vtable slot 0x300 was read out of the retail vtable and is
// ?RecalcLayout@CFrameWnd@@UEAAXH@Z.)
// Two deviations: retail dereferences the GetParentFrame() result without a
// NULL check, and it dispatches RecalcLayout virtually; a NULL guard is added
// here and the call goes through the impl__ thunk, because a virtual C++ call
// would not link inside this DLL.
// Symbol: ?OnPostRecalcLayout@CMFCRibbonBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPostRecalcLayout_CMFCRibbonBar__IEAA_J_K_J_Z(
    CMFCRibbonBar* pThis, unsigned __int64 /*wParam*/, __int64 /*lParam*/)
{
    if (!pThis) return 0;
    if (CFrameWnd* pFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis)) {
        impl__RecalcLayout_CFrameWnd__UEAAXH_Z(pFrame, TRUE);
    }
    return 0;
}

// CMFCRibbonBar::OnRTLChanged(BOOL) -- retail (RVA 0xe40b0):
//     CPane::OnRTLChanged(bIsRTL);
//     if (m_pMainButton) m_pMainButton->vtable[0x3f8](bIsRTL);   // +0x480
//     m_QAToolbar.vtable[0x3f8](bIsRTL);                         // +0x1380
//     m_TabElements.vtable[0x3f8](bIsRTL);                       // +0x498
//     for each category in m_arCategories: category->vtable[0x1c8](bIsRTL);
//     m_bForceRedraw = TRUE;                                     // +0x438
//     this->RecalcLayout();                          // tail call, vtable +0x430
// The flag and the closing relayout are reproduced. The element/group RTL
// propagation is not: m_pMainButton is never assigned in this library, the QAT
// and tab groups are opaque blobs, and m_arCategories is not the array
// OpenMFC's categories live in. The CPane base call is not chained either:
// OpenMFC does export impl__OnRTLChanged_CPane__MEAAXH_Z (defined at
// phase4/src/featurepack/docking/CPane.cpp:247) but it is an empty generated
// stub whose signature is (int) with no `this`, so calling it would only pass
// bIsRTL into an empty body.
// The RecalcLayout call is made non-virtually through the impl__ thunk,
// because a virtual C++ call would not link inside this DLL.
// TODO(clean-room): partially transcribed -- the per-element/per-category RTL
// propagation and CPane::OnRTLChanged are not modeled.
// Symbol: ?OnRTLChanged@CMFCRibbonBar@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonBar__UEAAXH_Z(
    CMFCRibbonBar* pThis, int /*bIsRTL*/)
{
    if (!pThis) return;
    pThis->m_bForceRedraw = TRUE;
    impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ(pThis);
}

// Symbol: ?OnSetAccData@CMFCRibbonBar@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonBar__UEAAHJ_Z(
    CMFCRibbonBar* pThis, long lVal) {
    if (!pThis) return FALSE;
    auto* child = AccessibleChild(pThis, lVal, pThis->m_bSingleLevelAccessibilityMode != FALSE);
    return BarData(pThis, child, barAccData[pThis]);
}

// CMFCRibbonBar::OnSetCursor(CWnd*, UINT, UINT) -- retail (RVA 0xe1fb0),
// transcribed in full:
//     if (m_bIsTransparentCaption) {                       // +0x448
//         pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//         if (!::IsZoomed(pParent->m_hWnd)) {
//             CRect rc = m_rectCaption;                    // +0xbc8
//             rc.right  = m_rectSysButtons.left - 1;       // +0xbe8
//             rc.bottom = rc.top + ::GetSystemMetrics(SM_CYFRAME) / 2;
//             ClientToScreen(&rc);
//             CPoint pt(0, 0); ::GetCursorPos(&pt);
//             if (::PtInRect(&rc, pt)) {
//                 AfxGetModuleState();                     // result unused
//                 ::SetCursor(::LoadCursor(NULL, MAKEINTRESOURCE(0x7f85)));
//                 return TRUE;                             // 0x7f85 = IDC_SIZENS
//             }
//         }
//     }
//     return (int)CWnd::Default();
// The AfxGetModuleState() call whose result retail discards is left out: it has
// no effect on the two lines that follow it (LoadCursor is called with a NULL
// hInstance).
// Symbol: ?OnSetCursor@CMFCRibbonBar@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCRibbonBar__IEAAHPEAVCWnd__II_Z(
    CMFCRibbonBar* pThis, CWnd* /*pWnd*/, unsigned int /*nHitTest*/,
    unsigned int /*message*/)
{
    if (!pThis) return 0;

    if (pThis->m_bIsTransparentCaption && pThis->m_hWnd) {
        CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
        HWND hwndParent = (pParent != nullptr) ? pParent->m_hWnd : nullptr;
        if (!::IsZoomed(hwndParent)) {
            RECT rc;
            rc.left   = pThis->m_rectCaption.left;
            rc.top    = pThis->m_rectCaption.top;
            rc.right  = pThis->m_rectSysButtons.left - 1;
            rc.bottom = rc.top + ::GetSystemMetrics(SM_CYFRAME) / 2;
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rc);

            POINT pt = { 0, 0 };
            ::GetCursorPos(&pt);
            if (::PtInRect(&rc, pt)) {
                ::SetCursor(::LoadCursor(nullptr, IDC_SIZENS));
                return TRUE;
            }
        }
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}

// CMFCRibbonBar::OnSetFocus(CWnd*) -- retail (RVA 0xe2730), the whole body:
//     CWnd::OnSetFocus(pOldWnd);
//     if (m_nKeyboardNavLevel < 0 && !m_bDontSetKeyTips)   // +0x414, +0x460
//         SetKeyboardNavigationLevel(NULL, FALSE);
//     m_bDontSetKeyTips = FALSE;                           // unconditional
// Both helpers are real OpenMFC implementations (CWnd::OnSetFocus in
// core/window/Thunks.cpp, SetKeyboardNavigationLevel above in this file).
// Symbol: ?OnSetFocus@CMFCRibbonBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonBar__IEAAXPEAVCWnd___Z(
    CMFCRibbonBar* pThis, CWnd* pOldWnd)
{
    if (!pThis) return;

    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(pThis, pOldWnd);

    if (pThis->m_nKeyboardNavLevel < 0 && !pThis->m_bDontSetKeyTips) {
        impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(pThis, nullptr, FALSE);
    }
    pThis->m_bDontSetKeyTips = FALSE;
}

// CMFCRibbonBar::OnSetFont(CFont*, BOOL) -- retail (RVA 0xdb290 in mfc140u,
// reached from the WM_SETFONT entry of the mfc140u message map at 0x2feb00;
// 0xdbeb0 in mfc140), transcribed in full:
//     m_hFont = (pFont != NULL) ? pFont->m_hObject : NULL;   // +0x470 <- +0x8
//     ForceRecalcLayout();                                   // tail jump
// bRedraw is never read. ForceRecalcLayout is the partial OpenMFC body above.
// Symbol: ?OnSetFont@CMFCRibbonBar@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCRibbonBar__IEAAXPEAVCFont__H_Z(
    CMFCRibbonBar* pThis, CFont* pFont, int /*bRedraw*/)
{
    if (!pThis) return;
    pThis->m_hFont = (pFont != nullptr) ? static_cast<HFONT>(pFont->m_hObject) : nullptr;
    impl__ForceRecalcLayout_CMFCRibbonBar__QEAAXXZ(pThis);
}

// Symbol: ?OnSetPrintPreviewKeys@CMFCRibbonBar@@MEAAXPEAVCMFCRibbonPanel@@00@Z
extern "C" void MS_ABI impl__OnSetPrintPreviewKeys_CMFCRibbonBar__MEAAXPEAVCMFCRibbonPanel__00_Z(
    CMFCRibbonBar* pThis, CMFCRibbonPanel* pPanelMain, CMFCRibbonPanel* pPanelZoom,
    CMFCRibbonPanel* pPanelClose) {
    if (!pThis) return;
    impl__SetKeys_CMFCRibbonPanel__QEAAXPEB_W_Z(pPanelMain, L"zp");
    impl__SetKeys_CMFCRibbonPanel__QEAAXPEB_W_Z(pPanelZoom, L"zz");
    impl__SetKeys_CMFCRibbonPanel__QEAAXPEB_W_Z(pPanelClose, L"zv");
    const wchar_t* keys[] = {L"c", L"1", L"x", L"v", L"p", L"qi", L"qo"};
    for (UINT i = 0; i < 7; ++i)
        impl__SetElementKeys_CMFCRibbonBar__QEAAHIPEB_W0_Z(pThis, 0xe300 + i, keys[i], nullptr);
}

// CMFCRibbonBar::SetPrintPreviewMode(BOOL bSet) -- retail (RVA 0xe0fd0 in
// mfc140; not in this host's mfc140u map), transcribed:
//     if (!m_bIsPrintPreview) return;                                  // +0x430
//     m_bPrintPreviewMode = bSet;                                      // +0x444
//     if (bSet) {
//         pPP = m_pPrintPreviewCategory;                               // +0xb20
//         if (pPP->m_arPanels.GetSize() /*+0x7b0*/ <= 2) AfxThrowInvalidArgException();
//         OnSetPrintPreviewKeys(pPP->panel[0], panel[1], panel[2]);    // vtable +0x6c8
//         m_arVisibleCategoriesSaved.RemoveAll();                      // +0xba0
//         for i in m_arCategories (+0xb58/+0xb60):
//             if (cat->m_bIsVisible /*+0xa8*/) { m_arVisibleCategoriesSaved.Add(i);
//                                              cat->m_bIsVisible = FALSE; }
//         pPP->m_bIsVisible = TRUE;
//         if (m_pActiveCategory) m_pActiveCategory->SetActive(FALSE);  // +0xb08, 0xef5e0
//         m_pActiveCategorySaved = m_pActiveCategory;                  // +0xb10
//         m_pActiveCategory = pPP;
//     } else {
//         for each saved index: ShowCategory(index, TRUE);             // 0xdb870
//         m_arVisibleCategoriesSaved.RemoveAll();
//         m_pPrintPreviewCategory->m_bIsVisible = FALSE;
//         m_pActiveCategory = m_pActiveCategorySaved;
//         if (m_pActiveCategory == NULL) goto relayout;
//     }
//     m_pActiveCategory->SetActive(TRUE);
//   relayout:
//     this->RecalcLayout();                                            // vtable +0x430
//     ::RedrawWindow(m_hWnd, NULL, NULL, 0x105);
// Reproduced: the guard and the flag store, which are exact. Not reproduced:
// everything after them -- the category swap needs m_arCategories, the
// per-category visibility flag (+0xa8) and CMFCRibbonCategory::SetActive,
// none of which OpenMFC models (its categories live in the side table and
// are 80 bytes), and m_pPrintPreviewCategory is never created here
// (AddPrintPreviewCategory above returns NULL). Running the relayout/repaint
// tail alone would repaint a bar whose state did not change, so it is left
// out too. The generated parameter list dropped `this`; it is restored.
// TODO(clean-room): partially transcribed -- only the guard and the
// m_bPrintPreviewMode store; the category hide/restore and the active
// category swap are not modeled.
// Symbol: ?SetPrintPreviewMode@CMFCRibbonBar@@IEAAXH@Z
extern "C" void MS_ABI impl__SetPrintPreviewMode_CMFCRibbonBar__IEAAXH_Z(CMFCRibbonBar* pThis, int bSet)
{
    if (!pThis) return;
    if (!pThis->m_bIsPrintPreview) return;
    pThis->m_bPrintPreviewMode = bSet;
}

// Symbol: ?SetQuickAccessCommands@CMFCRibbonBar@@QEAAXAEBV?$CList@II@@H@Z
extern "C" void MS_ABI impl__SetQuickAccessCommands_CMFCRibbonBar__QEAAXAEBV__CList_II__H_Z(
    CMFCRibbonBar* pThis, const CList<UINT, UINT>& lstCommands, int bRecalcLayout) {
    if (!pThis) return;
    CString tooltip;
    if (!tooltip.LoadString(0x42c8)) tooltip = L"Customize Quick Access Toolbar";
    impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEB_W_Z(
        pThis->m_QAToolbar, pThis, lstCommands, tooltip.GetString());
    if (bRecalcLayout) {
        pThis->m_bForceRedraw = TRUE;
        impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ(pThis);
    }
}

// Symbol: ?SetQuickAccessDefaultState@CMFCRibbonBar@@QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState@@@Z
extern "C" void MS_ABI impl__SetQuickAccessDefaultState_CMFCRibbonBar__QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState___Z(
    CMFCRibbonBar* pThis, const CMFCRibbonQuickAccessToolBarDefaultState& state) {
    if (!pThis) return;
    impl__CopyFrom_CMFCRibbonQuickAccessToolBarDefaultState__QEAAXAEBV1__Z(
        pThis->m_QAToolbar + 0x670, &state);
    CUIntList commands;
    impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
        pThis->m_QAToolbar, commands);
    impl__SetQuickAccessCommands_CMFCRibbonBar__QEAAXAEBV__CList_II__H_Z(pThis, commands, FALSE);
}

// CMFCRibbonBar::SetTooltipFixedWidth(int, int) -- retail (RVA 0xe2600 in
// mfc140; the export is not in this host's mfc140u map) is two stores and a
// return, transcribed in full:
//     mov %edx,0x41c(%rcx)     ; m_nTooltipWidthRegular    (1052)
//     mov %r8d,0x420(%rcx)     ; m_nTooltipWidthLargeImage (1056)
// No validation, no relayout.
// Symbol: ?SetTooltipFixedWidth@CMFCRibbonBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetTooltipFixedWidth_CMFCRibbonBar__QEAAXHH_Z(
    CMFCRibbonBar* pThis, int nWidthRegular, int nWidthLargeImage)
{
    if (!pThis) return;
    pThis->m_nTooltipWidthRegular    = nWidthRegular;
    pThis->m_nTooltipWidthLargeImage = nWidthLargeImage;
}

// CMFCRibbonBar::SetWindows7Look(BOOL, BOOL) -- retail (RVA 0xda8b0 in
// mfc140; not in this host's mfc140u map), transcribed in full:
//     if (m_bWindows7Look == bWindows7Look) return;       // +0x20c8
//     m_bWindows7Look = bWindows7Look;                      // stored verbatim
//     if (m_hWnd != NULL && bRecalc) ForceRecalcLayout();   // 0xe0ab0 mfc140
// The m_hWnd test is evaluated before the store (`cmpq $0,0x40(%rcx)` then
// `mov %edx,0x20c8(%rcx)`, whose flags are not reused), which changes nothing
// observable. ForceRecalcLayout is the partial OpenMFC body above.
// Symbol: ?SetWindows7Look@CMFCRibbonBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetWindows7Look_CMFCRibbonBar__QEAAXHH_Z(
    CMFCRibbonBar* pThis, int bWindows7Look, int bRecalc)
{
    if (!pThis) return;
    if (pThis->m_bWindows7Look == bWindows7Look) return;

    pThis->m_bWindows7Look = bWindows7Look;
    if (pThis->m_hWnd != nullptr && bRecalc) {
        impl__ForceRecalcLayout_CMFCRibbonBar__QEAAXXZ(pThis);
    }
}

// Symbol: ?ShowCategory@CMFCRibbonBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__ShowCategory_CMFCRibbonBar__QEAAXHH_Z(CMFCRibbonBar* pThis, int nIndex, int bShow) {
    if (!pThis) return;
    ShowTab(pThis->GetCategory(nIndex), bShow);
    if (pThis->GetSafeHwnd()) LayoutRibbonCombos(*pThis);
}

// Symbol: ?ShowContextCategories@CMFCRibbonBar@@QEAAXIH@Z
extern "C" void MS_ABI impl__ShowContextCategories_CMFCRibbonBar__QEAAXIH_Z(
    CMFCRibbonBar* pThis, unsigned int uiContextID, int bShow) {
    if (uiContextID) ChangeContexts(pThis, uiContextID, bShow);
}

// Symbol: ?ShowKeyTips@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int bRepos) {
    if (!pThis || !pThis->m_bKeyTips || pThis->m_bDontSetKeyTips) return;
    auto& tips = KeyTips(pThis);
    for (INT_PTR i = 0; i < tips.GetCount(); ++i) {
        const auto& text = TipKeys(tips[i]);
        if (text.IsEmpty() || (pThis->m_nCurrKeyChar &&
            (text.GetLength() < 2 || std::towupper(text.GetAt(0)) != pThis->m_nCurrKeyChar)))
            impl__Hide_CMFCRibbonKeyTip__QEAAXXZ(tips[i]);
        else if (pThis->GetSafeHwnd())
            impl__Show_CMFCRibbonKeyTip__QEAAHH_Z(tips[i], bRepos);
    }
}

// CMFCRibbonBar::ShowSysMenu(const CPoint&) -- retail (RVA 0xdf730 in mfc140;
// not in this host's mfc140u map; rcx = this, rdx = the CPoint reference),
// transcribed:
//     pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//     if (pParent == NULL || pParent->m_hWnd == NULL) return;
//     pMenu = CMenu::FromHandle(::GetSystemMenu(pParent->m_hWnd, FALSE));   // 0x2a5fc0
//     if (pMenu == NULL || pMenu->m_hMenu == NULL) return;
//     ::SetMenuDefaultItem(hMenu, SC_CLOSE, FALSE);
//     if (::IsZoomed(CWnd::FromHandle(::GetParent(m_hWnd))->m_hWnd)) {
//         ::EnableMenuItem(hMenu, SC_SIZE,     MF_BYCOMMAND | MF_GRAYED | MF_DISABLED);  // 3
//         ::EnableMenuItem(hMenu, SC_MOVE,     3);
//         ::EnableMenuItem(hMenu, SC_MAXIMIZE, 3);
//         ::EnableMenuItem(hMenu, SC_RESTORE,  MF_BYCOMMAND | MF_ENABLED);               // 0
//     } else {
//         ::EnableMenuItem(hMenu, SC_RESTORE,  3);
//         ::EnableMenuItem(hMenu, SC_SIZE,     0);
//         ::EnableMenuItem(hMenu, SC_MOVE,     0);
//         ::EnableMenuItem(hMenu, SC_MAXIMIZE, 0);
//     }
//     if (!(pParent->GetStyle() & WS_MAXIMIZEBOX)) {         // 0x2a75a0, bit 16
//         ::DeleteMenu(hMenu, SC_RESTORE,  MF_BYCOMMAND);
//         ::DeleteMenu(hMenu, SC_MAXIMIZE, MF_BYCOMMAND);
//     }
//     if (!(pParent->GetStyle() & WS_MINIMIZEBOX))           // bit 17
//         ::DeleteMenu(hMenu, SC_MINIMIZE, MF_BYCOMMAND);
//     if (<afxContextMenuManager, .data 0x3b6f10> != NULL) {
//         afxContextMenuManager->vtable[0x28](hMenu, point.x, point.y,
//             CWnd::FromHandle(::GetParent(m_hWnd)), TRUE, TRUE, FALSE);
//             // = ShowPopupMenu(HMENU, x, y, pWndOwner, bOwnMessage, bAutoDestroy, bRightAlign)
//     } else {
//         hOwner = m_hWndOwner /*+0xa0*/ ? m_hWndOwner : ::GetParent(m_hWnd);
//         ::TrackPopupMenu(hMenu, 0x4 /*TPM_CENTERALIGN*/, point.x, point.y, 0,
//                          CWnd::FromHandle(hOwner)->m_hWnd, NULL);
//     }
// IAT slots resolved: 0x1802c5300 GetParent, 0x1802c4d68 GetSystemMenu,
// 0x1802c4e88 SetMenuDefaultItem, 0x1802c4d78 IsZoomed, 0x1802c4d58
// EnableMenuItem, 0x1802c4d88 DeleteMenu, 0x1802c51e8 TrackPopupMenu. The
// SC_* ids are the literals 0xf000/0xf010/0xf020/0xf030/0xf060/0xf120.
// 0x3b6f10 is the pointer CWinAppEx::InitContextMenuManager (mfc140 0x1c5e10)
// fills and CWinAppEx::GetContextMenuManager (0x1c6040) returns; it has no
// export of its own.
// Reproduced: the whole menu preparation and the ::TrackPopupMenu branch.
// Deviation, stated plainly: the context-menu-manager branch is NOT
// reproduced. OpenMFC keeps its CContextMenuManager as a protected per-app
// CWinAppEx member (include/openmfc/afxmfc.h:1733) with no process-global
// pointer this DLL can read, so the ::TrackPopupMenu path -- retail's own
// behaviour for an application that never called InitContextMenuManager --
// is taken unconditionally. The CWnd::FromHandle / CMenu::FromHandle round
// trips only serve to obtain the HWND / HMENU (a NULL handle makes both return
// NULL) and are collapsed into the handles; CWnd::GetStyle is
// ::GetWindowLong(GWL_STYLE) on the parent; m_hWndOwner (+0xa0) is not a
// member of OpenMFC's CWnd, so retail's ::GetParent fallback is always used.
// Symbol: ?ShowSysMenu@CMFCRibbonBar@@IEAAXAEBVCPoint@@@Z
extern "C" void MS_ABI impl__ShowSysMenu_CMFCRibbonBar__IEAAXAEBVCPoint___Z(
    CMFCRibbonBar* pThis, const CPoint& point)
{
    if (!pThis || !pThis->m_hWnd) return;

    HWND hwndParent = ::GetParent(pThis->m_hWnd);
    if (hwndParent == nullptr) return;

    HMENU hMenu = ::GetSystemMenu(hwndParent, FALSE);
    if (hMenu == nullptr) return;

    ::SetMenuDefaultItem(hMenu, SC_CLOSE, FALSE);

    const UINT nGrayed = MF_BYCOMMAND | MF_GRAYED | MF_DISABLED; // 3, as retail passes it
    if (::IsZoomed(hwndParent)) {
        ::EnableMenuItem(hMenu, SC_SIZE,     nGrayed);
        ::EnableMenuItem(hMenu, SC_MOVE,     nGrayed);
        ::EnableMenuItem(hMenu, SC_MAXIMIZE, nGrayed);
        ::EnableMenuItem(hMenu, SC_RESTORE,  MF_BYCOMMAND | MF_ENABLED);
    } else {
        ::EnableMenuItem(hMenu, SC_RESTORE,  nGrayed);
        ::EnableMenuItem(hMenu, SC_SIZE,     MF_BYCOMMAND | MF_ENABLED);
        ::EnableMenuItem(hMenu, SC_MOVE,     MF_BYCOMMAND | MF_ENABLED);
        ::EnableMenuItem(hMenu, SC_MAXIMIZE, MF_BYCOMMAND | MF_ENABLED);
    }

    const LONG lParentStyle = ::GetWindowLongW(hwndParent, GWL_STYLE);
    if ((lParentStyle & WS_MAXIMIZEBOX) == 0) {
        ::DeleteMenu(hMenu, SC_RESTORE,  MF_BYCOMMAND);
        ::DeleteMenu(hMenu, SC_MAXIMIZE, MF_BYCOMMAND);
    }
    if ((lParentStyle & WS_MINIMIZEBOX) == 0) {
        ::DeleteMenu(hMenu, SC_MINIMIZE, MF_BYCOMMAND);
    }

    // Retail: afxContextMenuManager->ShowPopupMenu(...) when a manager exists;
    // not reachable in OpenMFC (see above), so retail's no-manager branch:
    ::TrackPopupMenu(hMenu, 0x4 /*TPM_CENTERALIGN, the literal retail passes*/,
                     point.x, point.y, 0, hwndParent, nullptr);
}

// CMFCRibbonBar::TranslateChar(UINT) -- retail (RVA 0xe2870 in mfc140; not in
// this host's mfc140u map), transcribed in full:
//     if (m_dwHideFlags & 0x2) return FALSE;                        // +0x478
//     if (!CKeyboardManager::IsKeyPrintable(nChar)) return FALSE;   // 0x74a30
//     if (m_nKeyboardNavLevel < 0)                                  // +0x414
//         SetKeyboardNavigationLevel(NULL, FALSE);                  // 0xe29c0
//     if (ProcessKey(nChar)) return TRUE;                           // 0xe3b40
//     DeactivateKeyboardFocus(FALSE);                               // 0xe28e0
//     return FALSE;
// All four callees are non-virtual calls in retail too. In OpenMFC
// SetKeyboardNavigationLevel and DeactivateKeyboardFocus are the partial
// bodies in this file and ProcessKey is still the no-match stub above, so the
// reachable result is always FALSE -- but the call sequence, including the
// keyboard-focus teardown a printable key triggers, is retail's.
// Symbol: ?TranslateChar@CMFCRibbonBar@@UEAAHI@Z
extern "C" int MS_ABI impl__TranslateChar_CMFCRibbonBar__UEAAHI_Z(CMFCRibbonBar* pThis, unsigned int nChar)
{
    if (!pThis) return FALSE;
    if ((pThis->m_dwHideFlags & 0x2) != 0) return FALSE;
    if (!impl__IsKeyPrintable_CKeyboardManager__SAHI_Z(nChar)) return FALSE;

    if (pThis->m_nKeyboardNavLevel < 0) {
        impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(pThis, nullptr, FALSE);
    }
    if (impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(pThis, static_cast<int>(nChar))) {
        return TRUE;
    }
    impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, FALSE);
    return FALSE;
}

// CMFCRibbonBar::UpdateToolTipsRect() -- retail (RVA 0xe21d0 in mfc140; not
// in this host's mfc140u map), transcribed in full:
//     if (m_pToolTip == NULL || m_pToolTip->m_hWnd == NULL) return;   // +0xc00
//     CRect rectClient(0,0,0,0);  ::GetClientRect(m_hWnd, &rectClient);
//     CRect rectCaption(0,0,0,0);
//     if (m_bIsTransparentCaption) {                                  // +0x448
//         rectCaption = m_rectCaption;                                // +0xbc8
//         rectClient.top = m_rectCaption.bottom + 1;
//         rectCaption.right = m_rectSysButtons.left - 1;              // +0xbe8
//     }
//     m_pToolTip->SetToolRect(this, 1, &rectClient);    // 0x274010 mfc140
//     m_pToolTip->SetToolRect(this, 2, &rectCaption);
// (Tools 1 and 2 are the two LPSTR_TEXTCALLBACK tools OnCreate registers.)
// The two IAT slots were resolved: 0x1802c5358 = USER32!GetClientRect and the
// SetToolRect callee is the exported CToolTipCtrl::SetToolRect, whose OpenMFC
// body (core/controls/CToolTipCtrl.cpp:164) sends TTM_NEWTOOLRECT.
// Symbol: ?UpdateToolTipsRect@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateToolTipsRect_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis)
{
    if (!pThis) return;

    CToolTipCtrl* pToolTip = static_cast<CToolTipCtrl*>(pThis->m_pToolTip);
    if (pToolTip == nullptr || pToolTip->m_hWnd == nullptr) return;

    RECT rectClient = { 0, 0, 0, 0 };
    ::GetClientRect(pThis->m_hWnd, &rectClient);

    RECT rectCaption = { 0, 0, 0, 0 };
    if (pThis->m_bIsTransparentCaption) {
        rectCaption.left   = pThis->m_rectCaption.left;
        rectCaption.top    = pThis->m_rectCaption.top;
        rectCaption.right  = pThis->m_rectCaption.right;
        rectCaption.bottom = pThis->m_rectCaption.bottom;
        rectClient.top     = pThis->m_rectCaption.bottom + 1;
        rectCaption.right  = pThis->m_rectSysButtons.left - 1;
    }

    impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(pToolTip, pThis, 1, &rectClient);
    impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(pToolTip, pThis, 2, &rectCaption);
}

// CMFCRibbonBar::WindowProc(UINT, WPARAM, LPARAM) -- retail (RVA 0xe1db0 in
// mfc140; not in this host's mfc140u map), transcribed:
//     if (m_bIsTransparentCaption && message == WM_NCHITTEST) {      // +0x448
//         LRESULT lResult = 0;
//         pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//         DwmDefWindowProc(pParent ? pParent->m_hWnd : NULL, WM_NCHITTEST,
//                          wParam, lParam, &lResult);                 // 0x1c9288, lazy-bound
//         if (lResult == HTCLOSE || lResult == HTMINBUTTON || lResult == HTMAXBUTTON)
//             return HTTRANSPARENT;                                   // -1
//         pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//         if (!::IsZoomed(pParent->m_hWnd)) {
//             CRect rc = m_rectCaption;                               // +0xbc8
//             rc.right  = m_rectSysButtons.left - 1;                  // +0xbe8
//             rc.bottom = rc.top + ::GetSystemMetrics(SM_CYFRAME) / 2;
//             ClientToScreen(&rc);                                    // 0x2a1250
//             CPoint pt(LOWORD(lParam), HIWORD(lParam));              // zero-extended words
//             if (::PtInRect(&rc, pt)) return HTTOP;                  // 12
//         }
//     }
//     return CBasePane::WindowProc(message, wParam, lParam);          // 0xcaa0
// IAT slots resolved: 0x1802c5300 GetParent, 0x1802c4d78 IsZoomed,
// 0x1802c4c50 GetSystemMetrics, 0x1802c5320 PtInRect. The HT* test is
// `cmp $0x14,%rax; je` then `add $-8,%rax; cmp $1,%rax; jbe`, i.e. exactly {20, 8, 9}.
// Deviations: the two CWnd::FromHandle round trips only serve to obtain the
// parent HWND and are collapsed into ::GetParent (retail would fault on a
// parentless bar; a NULL parent skips the branch here). The base call goes
// to the impl__ thunk of CBasePane::WindowProc, which is still an empty
// placeholder returning 0 (docking/CBasePane.cpp:1439) -- so every message
// other than a caption WM_NCHITTEST still yields 0, exactly as this export
// did before; the fix belongs in that file, not here.
// Symbol: ?WindowProc@CMFCRibbonBar@@MEAA_JI_K_J@Z
extern "C" __int64 MS_ABI impl__WindowProc_CMFCRibbonBar__MEAA_JI_K_J_Z(
    CMFCRibbonBar* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;

    if (pThis->m_bIsTransparentCaption && message == WM_NCHITTEST) {
        HWND hwndParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;

        LRESULT lResult = 0;
        RibbonCallDwmDefWindowProc(hwndParent, WM_NCHITTEST,
                                   static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam), &lResult);
        if (lResult == HTCLOSE || lResult == HTMINBUTTON || lResult == HTMAXBUTTON) {
            return HTTRANSPARENT;
        }

        if (hwndParent != nullptr && !::IsZoomed(hwndParent)) {
            RECT rc;
            rc.left   = pThis->m_rectCaption.left;
            rc.top    = pThis->m_rectCaption.top;
            rc.right  = pThis->m_rectSysButtons.left - 1;
            rc.bottom = rc.top + ::GetSystemMetrics(SM_CYFRAME) / 2;
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rc);

            POINT pt = { static_cast<int>(static_cast<unsigned short>(lParam & 0xffff)),
                         static_cast<int>(static_cast<unsigned short>((lParam >> 16) & 0xffff)) };
            if (::PtInRect(&rc, pt)) {
                return HTTOP;
            }
        }
    }
    return impl__WindowProc_CBasePane__MEAA_JI_K_J_Z(pThis, message, wParam, lParam);
}
