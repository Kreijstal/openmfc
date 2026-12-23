// CMFCRibbonMainPanel — the command column, right pane and bottom buttons
// share the owning panel's element array, in that order.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonMainPanel.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;
using openmfc::ribbon_bar::MainPanel;

extern "C" int MS_ABI impl__Insert_CMFCRibbonPanel__UEAAHPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonPanel*, CMFCRibbonBaseElement*, int);
extern "C" int MS_ABI impl__Remove_CMFCRibbonPanel__QEAAHHH_Z(CMFCRibbonPanel*, int, int);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(CMFCRibbonPanel*, CMFCRibbonPanel&);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonPanel*, long long);
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonRecentFilesList__SAPEAVCObject__XZ();
extern "C" void MS_ABI impl__FillList_CMFCRibbonRecentFilesList__QEAAXXZ(CMFCRibbonButtonsGroup*);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(
    CMFCRibbonButtonsGroup*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z(CMFCRibbonButtonsGroup*, CDC*);

void MainPanel::AddRight(CMFCRibbonBaseElement* element, int width) {
    if (!element || element == right) return;
    const int position = MenuCount();
    if (right) impl__Remove_CMFCRibbonPanel__QEAAHHH_Z(this, position, TRUE);
    right = element;
    rightWidth = width;
    openmfc::detail::Virtual<55>(impl__Insert_CMFCRibbonPanel__UEAAHPEAVCMFCRibbonBaseElement__H_Z)(this, element, position);
}

void MainPanel::Layout(CDC* dc, CRect bounds) {
    const int count = MenuCount();
    const int side = right ? (std::max)(0, rightWidth) : 0;
    const bool recent = right && rs::IsKindOf(right, "CMFCRibbonRecentFilesList");
    if (recent) impl__FillList_CMFCRibbonRecentFilesList__QEAAXXZ(static_cast<CMFCRibbonButtonsGroup*>(right));
    int menuWidth = 0, menuHeight = 0, bottomHeight = 0, bottomWidth = 0;
    std::vector<CSize> sizes;
    for (int i = 0; i < GetCount(); ++i) {
        auto* item = GetElement(i);
        auto size = item ? rs::MeasureElement(item, dc) : CSize(0, 6);
        if (i < count) {
            size.cx += 24;
            if (item) size.cy = (std::max)(22, size.cy + 4);
            menuHeight += size.cy;
            menuWidth = (std::max)(menuWidth, static_cast<int>(size.cx));
        } else if (item && item != right) {
            size.cx += 12;
            size.cy += 6;
            bottomHeight = (std::max)(bottomHeight, static_cast<int>(size.cy));
            bottomWidth += size.cx + 4;
        }
        sizes.push_back(size);
    }
    const int preferred = (std::max)(menuWidth + side, bottomWidth) + 8;
    if (bounds.Width() <= 0) bounds.right = bounds.left + preferred;
    if (bounds.Height() <= 0) bounds.bottom = bounds.top + topMargin + menuHeight + bottomHeight + 12;
    OpenMfcSetPanelLayout(this, bounds, preferred);
    int left = bounds.left + 4, top = bounds.top + topMargin + 4;
    int x = bounds.right - 4, bottom = bounds.bottom - bottomHeight - 8;
    const int split = (std::max)(left, x - side);
    commands = CRect(left, top, split, bottom);
    for (int i = 0; i < count; ++i) {
        const int next = (std::min)(bottom, top + static_cast<int>(sizes[i].cy));
        if (auto* item = GetElement(i)) rs::PlaceElement(item, dc, {left, top, split, next});
        top = next;
    }
    if (right) {
        rs::PlaceElement(right, dc, {split, commands.top, x, bottom});
        if (recent) openmfc::detail::Virtual<75>(impl__OnAfterChangeRect_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z)(
            static_cast<CMFCRibbonButtonsGroup*>(right), dc);
    }
    for (int i = GetCount() - 1; i >= GetCount() - bottomCount; --i) {
        if (auto* item = GetElement(i))
            rs::PlaceElement(item, dc, {x - sizes[i].cx, bottom + 4, x, bounds.bottom - 4});
        x -= sizes[i].cx + 4;
    }
}

CMFCRibbonMainPanel::CMFCRibbonMainPanel() {  }
CMFCRibbonMainPanel::~CMFCRibbonMainPanel() {}

// Symbol: ?Add@CMFCRibbonMainPanel@@UEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Add_CMFCRibbonMainPanel__UEAAXPEAVCMFCRibbonBaseElement___Z(
    MainPanel* self, CMFCRibbonBaseElement* element) {
    if (!self || !element) return;
    openmfc::detail::Virtual<55>(impl__Insert_CMFCRibbonPanel__UEAAHPEAVCMFCRibbonBaseElement__H_Z)(self, element, self->MenuCount());
}

// Symbol: ?AddRecentFilesList@CMFCRibbonMainPanel@@QEAAXPEB_WH@Z
extern "C" void MS_ABI impl__AddRecentFilesList_CMFCRibbonMainPanel__QEAAXPEB_WH_Z(
    MainPanel* self, const wchar_t* title, int width) {
    if (!self || !title) return;
    auto* list = static_cast<CMFCRibbonButtonsGroup*>(impl__CreateObject_CMFCRibbonRecentFilesList__SAPEAVCObject__XZ());
    if (!list) return;
    list->SetText(title);
    self->AddRight(list, width);
}

// Symbol: ?AddToBottom@CMFCRibbonMainPanel@@QEAAXPEAVCMFCRibbonMainPanelButton@@@Z
extern "C" void MS_ABI impl__AddToBottom_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonMainPanelButton___Z(
    MainPanel* self, CMFCRibbonButton* button) {
    if (!self || !button) return;
    self->Add(button);
    ++self->bottomCount;
}

// Symbol: ?AddToRight@CMFCRibbonMainPanel@@QEAAXPEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__AddToRight_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    MainPanel* self, CMFCRibbonBaseElement* element, int width) {
    if (self) self->AddRight(element, width);
}

// Symbol: ?CopyFrom@CMFCRibbonMainPanel@@MEAAXAEAVCMFCRibbonPanel@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonMainPanel__MEAAXAEAVCMFCRibbonPanel___Z(
    MainPanel* self, CMFCRibbonPanel& panel) {
    if (!self || self == &panel) return;
    impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(self, panel);
    self->bottomCount = self->rightWidth = self->topMargin = 0;
    self->right = self->application = nullptr;
    if (panel.IsKindOf(impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ())) {
        auto& source = static_cast<MainPanel&>(panel);
        self->topMargin = source.topMargin;
        self->bottomCount = source.bottomCount;
        self->rightWidth = source.rightWidth;
        self->right = source.right ? self->GetElement(source.MenuCount()) : nullptr;
        self->application = source.application;
    }
}

// Symbol: ?DoPaint@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCRibbonMainPanel__MEAAXPEAVCDC___Z(
    MainPanel* self, CDC* dc) {
    if (!self || !dc || !dc->GetSafeHdc()) return;
    RECT rect = OpenMfcPanelRect(self);
    ::FillRect(dc->GetSafeHdc(), &rect, ::GetSysColorBrush(COLOR_MENU));
    for (int i = 0; i < self->GetCount(); ++i) {
        auto* item = self->GetElement(i);
        if (!item) continue;
        if (rs::IsKindOf(item, "CMFCRibbonRecentFilesList"))
            openmfc::detail::Virtual<97>(impl__OnDraw_CMFCRibbonRecentFilesList__MEAAXPEAVCDC___Z)(static_cast<CMFCRibbonButtonsGroup*>(item), dc);
        else rs::DrawElement(item, dc);
    }
}

// Symbol: ?DrawApplicationButton@CMFCRibbonMainPanel@@IEAAXPEAVCDC@@PEAVCWnd@@@Z
extern "C" void MS_ABI impl__DrawApplicationButton_CMFCRibbonMainPanel__IEAAXPEAVCDC__PEAVCWnd___Z(
    MainPanel* self, CDC* dc, CWnd* window) {
    if (!self || !self->application || !dc) return;
    auto* button = self->application;
    auto* bar = button->GetTopLevelRibbonBar();
    auto& state = rs::State(button);
    const auto saved = state.rect;
    if (window && bar) ::MapWindowPoints(bar->GetSafeHwnd(), window->GetSafeHwnd(),
                                         reinterpret_cast<POINT*>(&state.rect), 2);
    button->DrawImage(dc, CMFCRibbonBaseElement::RibbonImageLarge, CRect(state.rect));
    state.rect = saved;
}

// Symbol: ?GetCommandsFrame@CMFCRibbonMainPanel@@QEBA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetCommandsFrame_CMFCRibbonMainPanel__QEBA_AVCRect__XZ(
    const MainPanel* self, CRect* result) {
    if (!result) return nullptr;
    *result = self ? self->commands : CRect(0, 0, 0, 0);
    if (self && self->right) {
        const RECT bounds = rs::Rect(self->right);
        if (!::IsRectEmpty(&bounds)) result->right = bounds.right;
    }
    return result;
}

// Symbol: ?GetMenuElements@CMFCRibbonMainPanel@@IEBAHXZ
extern "C" int MS_ABI impl__GetMenuElements_CMFCRibbonMainPanel__IEBAHXZ(
    const MainPanel* self) {
    return self ? self->MenuCount() : 0;
}

// Symbol: ?GetPreferedMenuLocation@CMFCRibbonMainPanel@@MEAAHAEAVCRect@@@Z
extern "C" int MS_ABI impl__GetPreferedMenuLocation_CMFCRibbonMainPanel__MEAAHAEAVCRect___Z(
    MainPanel* self, CRect& rect) {
    if (!self || !self->right) return FALSE;
    rect = CRect(rs::Rect(self->right));
    rect.InflateRect(-1, -1);
    rect.right -= 3;
    rect.bottom -= 3;
    return TRUE;
}

// Symbol: ?MouseButtonDown@CMFCRibbonMainPanel@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" void* MS_ABI impl__MouseButtonDown_CMFCRibbonMainPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    MainPanel* self, long long point) {
    return self ? impl__MouseButtonDown_CMFCRibbonPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(self, point)
                : nullptr;
}

// Symbol: ?OnDrawMenuBorder@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@PEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" void MS_ABI impl__OnDrawMenuBorder_CMFCRibbonMainPanel__MEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar___Z(
    MainPanel* self, CDC* dc, CMFCRibbonPanelMenuBar* bar) {
    if (!self || !dc || !dc->GetSafeHdc()) return;
    RECT bounds = OpenMfcPanelRect(self);
    ::FrameRect(dc->GetSafeHdc(), &bounds, ::GetSysColorBrush(COLOR_3DSHADOW));
    impl__DrawApplicationButton_CMFCRibbonMainPanel__IEAAXPEAVCDC__PEAVCWnd___Z(
        self, dc, reinterpret_cast<CWnd*>(bar));
}

// Symbol: ?RecalcWidths@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@H@Z
extern "C" void MS_ABI impl__RecalcWidths_CMFCRibbonMainPanel__MEAAXPEAVCDC__H_Z(
    MainPanel* self, CDC* dc, int height) {
    if (self) self->Layout(dc, CRect(0, 0, 0, height));
}

// Symbol: ?Reposition@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__Reposition_CMFCRibbonMainPanel__MEAAXPEAVCDC__AEBVCRect___Z(
    MainPanel* self, CDC* dc, const CRect& rect) {
    if (self) self->Layout(dc, rect);
}
