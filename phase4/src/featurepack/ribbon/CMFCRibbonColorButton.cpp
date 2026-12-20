// CMFCRibbonColorButton — grouped, document and automatic palette colors.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonGallery.h"
#include <commdlg.h>
#include <oleacc.h>

namespace rs = openmfc::ribbon_side;
using Colors = CList<COLORREF, COLORREF>;
using ColorButton = CMFCRibbonColorButton;

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBar*, UINT, RibbonElementArray&);
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonColorButton__QEAAXPEAVCPalette___Z(ColorButton*, CPalette*);
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(CMFCRibbonGallery*, LPCWSTR, int);
extern "C" void MS_ABI impl__Clear_CMFCRibbonGallery__UEAAXXZ(CMFCRibbonGallery*);
extern "C" void MS_ABI impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(CMFCRibbonButton*);
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonGallery__QEAAXPEAVCMFCRibbonBaseElement__HH_Z(
    CMFCRibbonGallery*, CMFCRibbonBaseElement*, int, int);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonColorMenuButton__SAPEAUCRuntimeClass__XZ();

namespace {
struct ColorMenuButton final : CMFCRibbonButton {
    enum Action { None, Automatic, Other };
    BYTE beforeCheck[0x14c - sizeof(CMFCRibbonButton)]{};
    BOOL checked = FALSE;
    BYTE beforeOwner[0x270 - 0x150]{};
    ColorButton* owner;
    Action action;

    ColorMenuButton(ColorButton* parent = nullptr, Action command = None, LPCWSTR label = nullptr)
        : CMFCRibbonButton(parent ? parent->GetID() : 0, label), owner(parent), action(command) {
        checked = parent && action == Automatic && parent->color == CLR_INVALID;
        rs::State(this).bIsChecked = checked;
    }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonColorMenuButton__SAPEAUCRuntimeClass__XZ();
    }
};
static_assert(offsetof(ColorMenuButton, owner) == 0x270);
static_assert(offsetof(ColorMenuButton, action) == 0x278);
static_assert(sizeof(ColorMenuButton) == 0x280);
} // namespace

// Symbol: ?CreateObject@CMFCRibbonColorMenuButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonColorMenuButton__SAPEAVCObject__XZ() {
    return new (std::nothrow) ColorMenuButton;
}

namespace {
void Fill(HDC dc, RECT bounds, COLORREF color) {
    auto brush = ::CreateSolidBrush(color);
    ::FillRect(dc, &bounds, brush);
    ::DeleteObject(brush);
}

void Init(ColorButton& self) {
    self.automatic = RGB(0, 0, 0);
    self.highlighted = CLR_INVALID;
    self.defaultCommand = self.ownerDraw = self.buttonMode = self.smallIcons = TRUE;
    self.automaticOnTop = TRUE;
    self.automaticBorder = self.hasAutomatic = self.hasOther = self.grouped = self.simple = FALSE;
    self.iconsPerRow = 5;
    self.box = CSize(22, 22);
    impl__SetPalette_CMFCRibbonColorButton__QEAAXPEAVCPalette___Z(&self, nullptr);
}

void ResetGroups(ColorButton& self) {
    self.colors.RemoveAll();
    self.ranges.RemoveAll();
    self.grouped = FALSE;
    impl__Clear_CMFCRibbonGallery__UEAAXXZ(&self);
}
} // namespace

CMFCRibbonColorButton::CMFCRibbonColorButton(UINT id, const wchar_t* text, BOOL simpleLook,
                                             int smallIndex, int largeIndex, COLORREF initial)
    : CMFCRibbonGallery(id, text, smallIndex, largeIndex, 0, 0), color(initial) {
    Init(*this);
    simple = simpleLook;
}

COLORREF CMFCRibbonColorButton::Color(int index) const {
    if (index < 0) return CLR_INVALID;
    if (index < colors.GetCount()) return colors[index];
    const INT_PTR offset = index - colors.GetCount();
    return offset < document.GetCount() ? document[offset] : CLR_INVALID;
}

CString CMFCRibbonColorButton::ColorText(int index) const {
    const auto value = Color(index);
    if (value == CLR_INVALID) return CString();
    CString text;
    text.Format(L"RGB(%d, %d, %d)", GetRValue(value), GetGValue(value), GetBValue(value));
    return text;
}

void CMFCRibbonColorButton::Choose(COLORREF value) {
    if (color == value) return;
    auto apply = [value](ColorButton* button) {
        button->color = value;
        rs::CallRedraw(button);
    };
    apply(this);
    if (auto* bar = GetTopLevelRibbonBar()) {
        RibbonElementArray matching;
        impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
            bar, GetID(), matching);
        for (INT_PTR i = 0; i < matching.GetCount(); ++i)
            if (matching[i] != this && rs::IsKindOf(matching[i], "CMFCRibbonColorButton"))
                apply(static_cast<ColorButton*>(matching[i]));
    }
    if (auto* original = GetOriginal(); rs::IsKindOf(original, "CMFCRibbonColorButton"))
        apply(static_cast<ColorButton*>(original));
}

void CMFCRibbonColorButton::DrawImage(CDC* dc, RibbonImageType type, CRect rect) {
    if (!dc || !dc->GetSafeHdc()) return;
    if (simple) {
        CMFCRibbonButton::DrawImage(dc, type, rect);
        return;
    }
    const auto height = (std::max)(3, rect.Height() / 4);
    CRect glyph = rect;
    glyph.bottom -= height;
    CMFCRibbonButton::DrawImage(dc, type, glyph);
    const auto value = color == CLR_INVALID ? automatic : color;
    RECT swatch{rect.left, glyph.bottom, rect.right, rect.bottom};
    Fill(dc->GetSafeHdc(), swatch, rs::State(this).bIsDisabled ? ::GetSysColor(COLOR_GRAYTEXT) : value);
}

void CMFCRibbonColorButton::DrawCell(CDC* dc, CRect rect, int index, CMFCRibbonGalleryIcon* entry) {
    if (!dc || !dc->GetSafeHdc()) return;
    auto value = Color(index);
    if (value == CLR_INVALID) return;
    bool contiguous = false;
    for (INT_PTR i = 0; i < ranges.GetCount(); ++i)
        if (index >= LOWORD(ranges[i]) && index < HIWORD(ranges[i])) contiguous = true;
    const int vertical = contiguous ? 0 : 2;
    RECT bounds{rect.left + 2, rect.top + vertical, rect.right - 2, rect.bottom - vertical};
    Fill(dc->GetSafeHdc(), bounds, value);
    const bool hot = entry && (entry->highlighted || rs::State(entry).bIsHighlighted);
    const int frame = value == color || hot ? COLOR_HIGHLIGHT : COLOR_3DSHADOW;
    ::FrameRect(dc->GetSafeHdc(), &bounds, ::GetSysColorBrush(frame));
    if (value == color) {
        ::InflateRect(&bounds, 1, 1);
        ::FrameRect(dc->GetSafeHdc(), &bounds, ::GetSysColorBrush(COLOR_HIGHLIGHT));
    }
}

// Symbol: ??0CMFCRibbonColorButton@@QEAA@IPEB_WHHHK@Z
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_IPEB_WHHHK_Z(
    void* storage, UINT id, LPCWSTR text, BOOL simple, int smallIndex, int largeIndex, COLORREF color) {
    return storage ? new (storage) ColorButton(id, text, simple, smallIndex, largeIndex, color) : nullptr;
}
// Symbol: ??0CMFCRibbonColorButton@@QEAA@IPEB_WHK@Z
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_IPEB_WHK_Z(
    void* storage, UINT id, LPCWSTR text, int smallIndex, COLORREF color) {
    return storage ? new (storage) ColorButton(id, text, FALSE, smallIndex, -1, color) : nullptr;
}
// Symbol: ??0CMFCRibbonColorButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_XZ(void* pThis) {
    return pThis ? new (pThis) ColorButton : nullptr;
}
// Symbol: ??1CMFCRibbonColorButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonColorButton__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<ColorButton*>(pThis)->~ColorButton();
}

// Symbol: ?AddColorsGroup@CMFCRibbonColorButton@@QEAAXPEB_WAEBV?$CList@KK@@H@Z
extern "C" void MS_ABI impl__AddColorsGroup_CMFCRibbonColorButton__QEAAXPEB_WAEBV__CList_KK__H_Z(
    ColorButton* self, LPCWSTR name, const Colors* colors, BOOL contiguous) {
    if (!self || !colors || colors->IsEmpty()) return;
    if (!self->grouped) ResetGroups(*self);
    self->grouped = TRUE;
    const auto start = self->colors.GetCount();
    auto position = colors->GetHeadPosition();
    while (position.pNode) self->colors.Add(colors->GetNext(position));
    impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(self, name, static_cast<int>(colors->GetCount()));
    if (contiguous) self->ranges.Add(MAKELPARAM(start, self->colors.GetCount()));
}

// Symbol: ?CommonInit@CMFCRibbonColorButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonColorButton__IEAAXXZ(void* pThis) {
    if (pThis) Init(*static_cast<ColorButton*>(pThis));
}

// Symbol: ?CopyFrom@CMFCRibbonColorButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonColorButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    ColorButton* self, const ColorButton* source) {
    if (!self || self == source || !rs::IsKindOf(source, "CMFCRibbonColorButton")) return;
    self->color = source->color;
    self->automatic = source->automatic;
    self->highlighted = CLR_INVALID;
    self->colors.Copy(source->colors);
    self->document.Copy(source->document);
    self->ranges.Copy(source->ranges);
    self->hasAutomatic = source->hasAutomatic;
    self->automaticOnTop = source->automaticOnTop;
    self->automaticBorder = source->automaticBorder;
    self->hasOther = source->hasOther;
    self->grouped = source->grouped;
    self->simple = source->simple;
    self->automaticLabel = source->automaticLabel;
    self->automaticTip = source->automaticTip;
    self->otherLabel = source->otherLabel;
    self->otherTip = source->otherTip;
    self->documentLabel = source->documentLabel;
    self->box = source->box;
    self->otherButton = self->autoButton = nullptr;
    self->CopyGallery(*source);
}

// Symbol: ?CreateObject@CMFCRibbonColorButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonColorButton__SAPEAVCObject__XZ() {
    return new ColorButton;
}

// Symbol: ?DrawImage@CMFCRibbonColorButton@@MEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonColorButton__MEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    ColorButton* self, CDC* dc, CMFCRibbonBaseElement::RibbonImageType type, CRect rect) {
    if (self) self->DrawImage(dc, type, rect);
}

// Symbol: ?EnableAutomaticButton@CMFCRibbonColorButton@@QEAAXPEB_WKH0HH@Z
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCRibbonColorButton__QEAAXPEB_WKH0HH_Z(
    ColorButton* self, LPCWSTR label, COLORREF color, BOOL enable, LPCWSTR tooltip, BOOL onTop, BOOL drawBorder) {
    if (!self) return;
    self->hasAutomatic = label != nullptr && enable;
    self->automatic = color;
    self->automaticLabel = label ? label : L"";
    self->automaticTip = tooltip ? tooltip : self->automaticLabel.GetString();
    self->automaticTip.Remove(L'&');
    self->automaticOnTop = onTop;
    self->automaticBorder = drawBorder;
}

// Symbol: ?EnableOtherButton@CMFCRibbonColorButton@@QEAAXPEB_W0@Z
extern "C" void MS_ABI impl__EnableOtherButton_CMFCRibbonColorButton__QEAAXPEB_W0_Z(
    ColorButton* self, LPCWSTR label, LPCWSTR tooltip) {
    if (!self) return;
    self->hasOther = label != nullptr;
    self->otherLabel = label ? label : L"";
    self->otherTip = tooltip ? tooltip : self->otherLabel.GetString();
    self->otherTip.Remove(L'&');
}

// Symbol: ?GetColorByIndex@CMFCRibbonColorButton@@IEBAKH@Z
extern "C" unsigned long MS_ABI impl__GetColorByIndex_CMFCRibbonColorButton__IEBAKH_Z(
    const ColorButton* self, int index) {
    return self ? self->Color(index) : CLR_INVALID;
}

// Symbol: ?GetHighlightedColor@CMFCRibbonColorButton@@QEBAKXZ
extern "C" unsigned long MS_ABI impl__GetHighlightedColor_CMFCRibbonColorButton__QEBAKXZ(
    const ColorButton* self) {
    return self ? self->highlighted : CLR_INVALID;
}

// Symbol: ?GetIconToolTip@CMFCRibbonColorButton@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" CString* MS_ABI impl__GetIconToolTip_CMFCRibbonColorButton__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    const ColorButton* self, CString* result, const CMFCRibbonGalleryIcon* icon) {
    if (!result) return nullptr;
    if (!self || !icon) return new (result) CString();
    return new (result) CString(icon->index < 0 ? icon->Tooltip() : self->ColorText(icon->index));
}

// Symbol: ?NotifyHighlightListItem@CMFCRibbonColorButton@@MEAAXH@Z
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonColorButton__MEAAXH_Z(
    void* pThis, int index) {
    auto* self = static_cast<ColorButton*>(pThis);
    if (!self) return;
    self->highlighted = self->Color(index);
    impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(self, index);
}

// Symbol: ?OnClickPaletteIcon@CMFCRibbonColorButton@@MEAAXPEAVCMFCRibbonGalleryIcon@@@Z
extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonColorButton__MEAAXPEAVCMFCRibbonGalleryIcon___Z(
    ColorButton* self, CMFCRibbonGalleryIcon* icon) {
    if (!self || !icon) return;
    if (icon->index >= 0) self->Choose(self->Color(icon->index));
    impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z(self, icon);
}

// Symbol: ?OnClickPaletteSubItem@CMFCRibbonColorButton@@MEAAHPEAVCMFCRibbonButton@@PEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" int MS_ABI impl__OnClickPaletteSubItem_CMFCRibbonColorButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(
    ColorButton* self, CMFCRibbonButton* button, CMFCRibbonPanelMenuBar* /*menu*/) {
    if (!self || !button) return FALSE;
    auto* item = button->GetOriginal() ? button->GetOriginal() : button;
    if (item == self->autoButton) self->Choose(CLR_INVALID);
    else if (item == self->otherButton) {
        static COLORREF custom[16]{};
        CHOOSECOLORW choice{sizeof choice};
        auto* bar = self->GetTopLevelRibbonBar();
        choice.hwndOwner = bar ? bar->GetSafeHwnd() : nullptr;
        choice.rgbResult = self->color == CLR_INVALID ? self->automatic : self->color;
        choice.lpCustColors = custom;
        choice.Flags = CC_FULLOPEN | CC_RGBINIT;
        if (!::ChooseColorW(&choice)) return TRUE;
        self->Choose(choice.rgbResult);
    } else return FALSE;
    impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(self, FALSE);
    return TRUE;
}

// Symbol: ?OnDrawPaletteIcon@CMFCRibbonColorButton@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonColorButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    ColorButton* self, CDC* dc, CRect rect, int index, CMFCRibbonGalleryIcon* icon, COLORREF /*text*/) {
    if (self) self->DrawCell(dc, rect, index, icon);
}

// Symbol: ?OnShowPopupMenu@CMFCRibbonColorButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonColorButton__MEAAXXZ(void* pThis) {
    auto* self = static_cast<ColorButton*>(pThis);
    if (!self) return;
    self->RemoveIcons();
    impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(self);
    self->autoButton = self->otherButton = nullptr;
    if (self->hasAutomatic) {
        self->autoButton = new ColorMenuButton(self, ColorMenuButton::Automatic, self->automaticLabel);
        impl__AddSubItem_CMFCRibbonGallery__QEAAXPEAVCMFCRibbonBaseElement__HH_Z(
            self, self->autoButton, -1, self->automaticOnTop);
    }
    if (self->hasOther) {
        self->otherButton = new ColorMenuButton(self, ColorMenuButton::Other, self->otherLabel);
        impl__AddSubItem_CMFCRibbonGallery__QEAAXPEAVCMFCRibbonBaseElement__HH_Z(
            self, self->otherButton, -1, FALSE);
    }
    self->icons = static_cast<int>(self->colors.GetCount());
    const auto groups = self->groupNames.GetCount();
    if (self->document.GetCount())
        impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(self, self->documentLabel,
            static_cast<int>(self->document.GetCount()));
    self->ShowPalette();
    self->groupNames.SetSize(groups);
    self->groupStarts.SetSize(groups);
}

// Symbol: ?RemoveAllColorGroups@CMFCRibbonColorButton@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllColorGroups_CMFCRibbonColorButton__QEAAXXZ(
    void* pThis) {
    if (pThis) ResetGroups(*static_cast<ColorButton*>(pThis));
}

// Symbol: ?SetACCData@CMFCRibbonColorButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonColorButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    ColorButton* self, CWnd* parent, CAccessibilityData* data) {
    if (!self || !data || !impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        self, parent, *data)) return FALSE;
    data->m_nAccRole = ROLE_SYSTEM_BUTTONDROPDOWNGRID;
    if (self->color == CLR_INVALID) data->m_strAccValue = self->automaticLabel;
    else data->m_strAccValue.Format(L"RGB(%d, %d, %d)", GetRValue(self->color),
                                    GetGValue(self->color), GetBValue(self->color));
    return TRUE;
}

// Symbol: ?SetColorBoxSize@CMFCRibbonColorButton@@QEAAXVCSize@@@Z
extern "C" void MS_ABI impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(
    ColorButton* self, CSize size) {
    if (!self) return;
    self->box = size;
    self->paletteImages.SetImageSize(size, FALSE);
    self->PositionIcons(nullptr);
}

// Symbol: ?SetDocumentColors@CMFCRibbonColorButton@@QEAAXPEB_WAEAV?$CList@KK@@@Z
extern "C" void MS_ABI impl__SetDocumentColors_CMFCRibbonColorButton__QEAAXPEB_WAEAV__CList_KK___Z(
    ColorButton* self, LPCWSTR label, Colors& colors) {
    if (!self) return;
    self->documentLabel = label ? label : L"";
    self->document.RemoveAll();
    auto position = colors.GetHeadPosition();
    while (position.pNode) self->document.Add(colors.GetNext(position));
}

// Symbol: ?SetPalette@CMFCRibbonColorButton@@QEAAXPEAVCPalette@@@Z
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonColorButton__QEAAXPEAVCPalette___Z(
    ColorButton* self, CPalette* palette) {
    if (!self || self->grouped) return;
    const auto handle = static_cast<HPALETTE>(palette ? palette->GetSafeHandle() : ::GetStockObject(DEFAULT_PALETTE));
    WORD count = 0;
    if (!handle || !::GetObjectW(handle, sizeof count, &count)) return;
    std::vector<PALETTEENTRY> entries(count);
    UINT loaded = ::GetPaletteEntries(handle, 0, count, entries.data());
    self->colors.RemoveAll();
    for (UINT i = 0; i < loaded; ++i) {
        const auto& entry = entries[i];
        self->colors.Add(RGB(entry.peRed, entry.peGreen, entry.peBlue));
    }
    if (palette) self->box = CSize(16, 16);
    self->icons = static_cast<int>(loaded);
    self->RemoveIcons();
}

// Symbol: ?UpdateColor@CMFCRibbonColorButton@@QEAAXK@Z
extern "C" void MS_ABI impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(
    ColorButton* self, COLORREF color) {
    if (self) self->Choose(color);
}
