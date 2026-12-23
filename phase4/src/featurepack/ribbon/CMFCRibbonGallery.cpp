// CMFCRibbonGallery owns the palette images, generated icons and group labels.
// Application-supplied menu entries remain in the inherited button's subitems.
#define OPENMFC_APPCORE_IMPL
#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonGallery.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;

extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton*, CSize*, CDC*);
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton*, CSize*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton*, CDC*);
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButton*, CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton*, const CMFCRibbonBaseElement&);
extern "C" CString* MS_ABI impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement*, CString*);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(CMFCRibbonButton*, int);
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonGallery__QEAAXIH_Z(CMFCRibbonGallery*, UINT, int);
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonGallery__QEAAXAEAVCMFCToolBarImages___Z(
    CMFCRibbonGallery*, CMFCToolBarImages&);

// Symbol: ?m_mapSelectedItems@CMFCRibbonGallery@@1V?$CMap@IIHH@@A
extern "C" openmfc::detail::ButtonIndexMap impl__m_mapSelectedItems_CMFCRibbonGallery__1V__CMap_IIHH__A{};

namespace {
auto& selection = impl__m_mapSelectedItems_CMFCRibbonGallery__1V__CMap_IIHH__A;

bool LoadPalette(CMFCToolBarImages& images, UINT resource, int width) {
    if (!resource || !images.Load(resource)) return false;
    BITMAP bitmap{};
    if (!::GetObjectW(images.GetImageWell(), sizeof bitmap, &bitmap)) return false;
    const auto height = abs(bitmap.bmHeight);
    images.SetImageSize({width > 0 ? width : height, height}, TRUE);
    return images.GetCount() > 0;
}

void Enable(CMFCRibbonGalleryIcon* icon, bool enable) {
    icon->bIsDisabled = rs::State(icon).bIsDisabled = !enable;
}

void Check(CMFCRibbonGalleryIcon* icon, bool checked) {
    icon->bIsChecked = rs::State(icon).bIsChecked = checked;
}

void AddEntry(CMFCRibbonGallery& gallery, std::unique_ptr<CMFCRibbonBaseElement> entry) {
    entry->SetParentCategory(gallery.GetParentCategory());
    entry->SetParentRibbonBar(gallery.GetTopLevelRibbonBar());
    gallery.entries.Add(entry.get());
    entry.release();
}
} // namespace

CMFCRibbonGallery::CMFCRibbonGallery() { m_bIsDefaultCommand = FALSE; }
CMFCRibbonGallery::CMFCRibbonGallery(UINT id, const wchar_t* text, int smallIndex, int largeIndex,
                                   UINT palette, int width)
    : CMFCRibbonButton(id, text, smallIndex, largeIndex) {
    m_bIsDefaultCommand = FALSE;
    if (palette) impl__SetPalette_CMFCRibbonGallery__QEAAXIH_Z(this, palette, width);
}

CMFCRibbonGallery::~CMFCRibbonGallery() { RemoveIcons(); }

void CMFCRibbonGallery::RemoveIcons() {
    for (INT_PTR i = 0; i < entries.GetCount(); ++i) delete entries[i];
    entries.RemoveAll();
}

void CMFCRibbonGallery::BuildIcons() {
    RemoveIcons();
    INT_PTR group = 0;
    for (int i = 0; i < icons; ++i) {
        while (group < groupStarts.GetCount() && groupStarts[group] == i) {
            auto label = std::make_unique<CMFCRibbonLabel>();
            label->SetText(groupNames[group++]);
            AddEntry(*this, std::move(label));
        }
        auto item = std::make_unique<CMFCRibbonGalleryIcon>(this, i);
        Check(item.get(), i == selected);
        AddEntry(*this, std::move(item));
    }
    for (int i = -1; i >= -3; --i) AddEntry(*this, std::make_unique<CMFCRibbonGalleryIcon>(this, i));
}

bool CMFCRibbonGallery::IsButtonLook() const {
    const auto* flags = rs::Find(this);
    return !icons || buttonMode || collapsed ||
        (flags && (flags->bQuickAccessMode || flags->bFloatyMode || flags->pParentGroup));
}

CSize CMFCRibbonGallery::IconSize() const {
    if (rs::IsKindOf(this, "CMFCRibbonColorButton")) return static_cast<const CMFCRibbonColorButton*>(this)->box;
    return paletteImages.GetImageSize();
}

CSize CMFCRibbonGallery::Measure(CDC* dc, bool compact) const {
    CSize size{};
    if (compact || IsButtonLook()) {
        if (compact) impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(this, &size, dc);
        else impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(this, &size, dc);
        return size;
    }
    size = IconSize();
    const int columns = (std::max)(1, panelColumns);
    const int rows = (std::min)(smallIcons ? 3 : 1, (icons + columns - 1) / columns);
    return CSize(columns * (size.cx + (smallIcons ? 0 : 8)) + ::GetSystemMetrics(SM_CXVSCROLL) + 4,
                 rows * (size.cy + (smallIcons ? 0 : 8)) + 4);
}

void CMFCRibbonGallery::PositionIcons(CDC* dc) {
    if (entries.IsEmpty()) BuildIcons();
    const auto bounds = rs::Rect(this);
    const auto size = IconSize();
    const int cellWidth = (std::max)(1, static_cast<int>(size.cx) + (smallIcons ? 0 : 8));
    const int cellHeight = (std::max)(1, static_cast<int>(size.cy) + (smallIcons ? 0 : 8));
    const int strip = ::GetSystemMetrics(SM_CXVSCROLL);
    const bool button = IsButtonLook() || ::IsRectEmpty(&bounds);
    imagesInRow = (std::max)(1, static_cast<int>((bounds.right - bounds.left - strip - 4) / cellWidth));
    imagesInColumn = (std::max)(1, static_cast<int>((bounds.bottom - bounds.top - 4) / cellHeight));
    scrollTotal = (std::max)(0, (icons + imagesInRow - 1) / imagesInRow - imagesInColumn);
    scrollOffset = (std::max)(0, (std::min)(scrollOffset, scrollTotal));
    for (INT_PTR i = 0; i < entries.GetCount(); ++i) {
        auto* entry = entries[i];
        if (!rs::IsKindOf(entry, "CMFCRibbonGalleryIcon")) { rs::State(entry).rect = {}; continue; }
        auto* cell = static_cast<CMFCRibbonGalleryIcon*>(entry);
        RECT rect{};
        const int index = cell->index;
        bool enabled = !rs::State(this).bIsDisabled;
        if (!button && index >= 0) {
            const int col = index % imagesInRow;
            const int row = index / imagesInRow - scrollOffset;
            if (row >= 0 && row < imagesInColumn) {
                const LONG x = bounds.left + 2 + col * cellWidth;
                const LONG y = bounds.top + 2 + row * cellHeight;
                rect = {x, y, (std::min)(bounds.right - strip, x + cellWidth),
                        (std::min)(bounds.bottom, y + cellHeight)};
            }
            cell->firstRow = col == 0;
            cell->lastRow = col == imagesInRow - 1 || index == icons - 1;
            cell->firstColumn = row == 0;
            cell->lastColumn = row == imagesInColumn - 1 || index + imagesInRow >= icons;
            Check(cell, index == selected);
        } else if (!button) {
            const int part = -index - 1;
            const auto height = bounds.bottom - bounds.top;
            rect = {bounds.right - strip, bounds.top + height * part / 3,
                    bounds.right, bounds.top + height * (part + 1) / 3};
            if (index == -1) enabled &= scrollOffset > 0;
            if (index == -2) enabled &= scrollOffset < scrollTotal;
        }
        Enable(cell, enabled);
        cell->rect = rect;
        rs::State(cell).rect = rect;
    }
}

void CMFCRibbonGallery::Select(int index) {
    selected = index;
    for (INT_PTR i = 0; i < entries.GetCount(); ++i) {
        if (!rs::IsKindOf(entries[i], "CMFCRibbonGalleryIcon")) continue;
        auto* cell = static_cast<CMFCRibbonGalleryIcon*>(entries[i]);
        Check(cell, cell->index >= 0 && cell->index == index);
    }
    const auto id = paletteID ? paletteID : GetID();
    {
        std::lock_guard<std::mutex> lock(g_ribbonMutex);
        selection.Add(static_cast<int>(id), selected);
    }
    rs::CallRedraw(this);
}

void CMFCRibbonGallery::CopyGallery(const CMFCRibbonGallery& from) {
    if (&from == this) return;
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(this, from);
    RemoveIcons();
    m_nSmallImageIndex = from.m_nSmallImageIndex;
    m_nLargeImageIndex = from.m_nLargeImageIndex;
    m_hIcon = from.m_hIcon;
    m_bIsDefaultCommand = from.m_bIsDefaultCommand;
    groupNames.Copy(from.groupNames);
    groupStarts.Copy(from.groupStarts);
    tooltips.Copy(from.tooltips);
    from.paletteImages.CopyTo(paletteImages);
    paletteImages.SetImageSize(from.IconSize(), FALSE);
    paletteID = from.paletteID;
    panelColumns = from.panelColumns;
    selected = from.selected;
    iconsPerRow = from.iconsPerRow;
    icons = from.icons;
    buttonMode = from.buttonMode;
    notifyPaletteID = from.notifyPaletteID;
    smallIcons = from.smallIcons;
    enableMenuResize = from.enableMenuResize;
    menuResizeVertical = from.menuResizeVertical;
    ownerDraw = from.ownerDraw;
    defaultButtonStyle = from.defaultButtonStyle;
    menuSideBar = from.menuSideBar;
    collapsed = from.collapsed;
    resetColumns = from.resetColumns;
    scrollOffset = from.scrollOffset;
    BuildIcons();
    PositionIcons(nullptr);
}

void CMFCRibbonGallery::DrawPalette(CDC* dc) {
    if (!dc || !dc->GetSafeHdc()) return;
    if (IsButtonLook()) {
        impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(this, dc);
        return;
    }
    PositionIcons(dc);
    RECT bounds = rs::Rect(this);
    ::FillRect(dc->GetSafeHdc(), &bounds, ::GetSysColorBrush(COLOR_WINDOW));
    ::FrameRect(dc->GetSafeHdc(), &bounds, ::GetSysColorBrush(COLOR_3DSHADOW));
    for (INT_PTR i = 0; i < entries.GetCount(); ++i)
        if (rs::IsKindOf(entries[i], "CMFCRibbonGalleryIcon"))
            static_cast<CMFCRibbonGalleryIcon*>(entries[i])->Draw(dc);
}

void CMFCRibbonGallery::ShowPalette() {
    if (rs::State(this).bIsDisabled) return;
    if (entries.IsEmpty()) BuildIcons();
    RibbonElementArray items;
    impl__GetMenuItems_CMFCRibbonGallery__IEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(this, items);
    OpenMfcTrackButtonPopup(this, OpenMfcShowRibbonButtonPopup(this, items, false));
}

// Symbol: ??0CMFCRibbonGallery@@QEAA@IPEB_WHHAEAVCMFCToolBarImages@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGallery__QEAA_IPEB_WHHAEAVCMFCToolBarImages___Z(
    void* pThis, UINT nID, const wchar_t* lpszText, int nSmallImageIndex, int nLargeImageIndex, CMFCToolBarImages* pImages) {
    if (!pThis) return nullptr;
    auto* gallery = new (pThis) CMFCRibbonGallery(nID, lpszText, nSmallImageIndex, nLargeImageIndex, 0, 0);
    if (pImages) impl__SetPalette_CMFCRibbonGallery__QEAAXAEAVCMFCToolBarImages___Z(gallery, *pImages);
    return gallery;
}
// Symbol: ??0CMFCRibbonGallery@@QEAA@IPEB_WHHVCSize@@HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGallery__QEAA_IPEB_WHHVCSize__HH_Z(
    void* pThis, UINT id, const wchar_t* text, int smallIndex, int largeIndex,
    CSize size, int count, BOOL defaultStyle) {
    if (!pThis) return nullptr;
    auto* gallery = new (pThis) CMFCRibbonGallery(id, text, smallIndex, largeIndex, 0, 0);
    gallery->paletteImages.SetImageSize(size, FALSE);
    gallery->ownerDraw = TRUE;
    gallery->icons = (std::max)(0, count);
    gallery->defaultButtonStyle = defaultStyle;
    return gallery;
}
// Symbol: ?GetRegularSize@CMFCRibbonGallery@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonGallery__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonGallery* gallery, CSize* result, CDC* dc) {
    if (result) *result = gallery ? gallery->Measure(dc, false) : CSize(0, 0);
    return result;
}
// Symbol: ?GetCompactSize@CMFCRibbonGallery@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonGallery__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonGallery* gallery, CSize* result, CDC* dc) {
    if (result) *result = gallery ? gallery->Measure(dc, true) : CSize(0, 0);
    return result;
}
// Symbol: ?OnDraw@CMFCRibbonGallery@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonGallery__UEAAXPEAVCDC___Z(CMFCRibbonGallery* pThis, CDC* pDC) {
    if (pThis) pThis->DrawPalette(pDC);
}
// Symbol: ?OnEnable@CMFCRibbonGallery@@UEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CMFCRibbonGallery__UEAAXH_Z(CMFCRibbonGallery* pThis, int bEnable) {
    if (!pThis) return;
    rs::State(pThis).bIsDisabled = !bEnable;
    if (pThis->entries.GetCount()) pThis->PositionIcons(nullptr);
    rs::CallRedraw(pThis);
}
// Symbol: ?SelectItem@CMFCRibbonGallery@@QEAAXH@Z
extern "C" void MS_ABI impl__SelectItem_CMFCRibbonGallery__QEAAXH_Z(CMFCRibbonGallery* pThis, int nItem) {
    if (pThis) pThis->Select(nItem);
}
// Symbol: ?GetLastSelectedItem@CMFCRibbonGallery@@SAHI@Z
extern "C" int MS_ABI impl__GetLastSelectedItem_CMFCRibbonGallery__SAHI_Z(UINT nGalleryID) {
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    return selection.Lookup(static_cast<int>(nGalleryID));
}
// Symbol: ?RemoveItemToolTips@CMFCRibbonGallery@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveItemToolTips_CMFCRibbonGallery__QEAAXXZ(
    CMFCRibbonGallery* pThis) {
    if (pThis) pThis->tooltips.RemoveAll();
}
// Symbol: ?SetGroupName@CMFCRibbonGallery@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetGroupName_CMFCRibbonGallery__QEAAXHPEB_W_Z(
    CMFCRibbonGallery* pThis, int nIndex, const wchar_t* lpszName) {
    if (!pThis || nIndex < 0 || nIndex >= pThis->groupNames.GetCount()) return;
    pThis->groupNames[nIndex] = lpszName ? lpszName : L"";
    const auto position = pThis->groupStarts[nIndex] + nIndex;
    if (position < pThis->entries.GetCount()) pThis->entries[position]->SetText(pThis->groupNames[nIndex]);
}
// Symbol: ?SetItemToolTip@CMFCRibbonGallery@@QEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetItemToolTip_CMFCRibbonGallery__QEAAXHPEB_W_Z(
    CMFCRibbonGallery* pThis, int nIndex, const wchar_t* lpszToolTip) {
    if (!pThis || nIndex < 0) return;
    pThis->tooltips.SetAtGrow(nIndex, CString(lpszToolTip ? lpszToolTip : L""));
}
// Symbol: ?SetNotifyParentID@CMFCRibbonGallery@@IEAAXH@Z
extern "C" void MS_ABI impl__SetNotifyParentID_CMFCRibbonGallery__IEAAXH_Z(
    CMFCRibbonGallery* pThis, int nID) {
    if (!pThis) return;
    pThis->notifyPaletteID = nID;
    auto* source = pThis->GetOriginal();
    if (rs::IsKindOf(source, "CMFCRibbonGallery"))
        static_cast<CMFCRibbonGallery*>(source)->notifyPaletteID = nID;
}
// Symbol: ?SetPalette@CMFCRibbonGallery@@QEAAXAEAVCMFCToolBarImages@@@Z
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonGallery__QEAAXAEAVCMFCToolBarImages___Z(
    CMFCRibbonGallery* pThis, CMFCToolBarImages& images) {
    if (!pThis || pThis->ownerDraw || &images == &pThis->paletteImages) return;
    if (!images.CopyTo(pThis->paletteImages)) return;
    pThis->icons = pThis->paletteImages.GetCount();
    pThis->groupNames.RemoveAll();
    pThis->groupStarts.RemoveAll();
    pThis->RemoveIcons();
}
// Symbol: ?SetPalette@CMFCRibbonGallery@@QEAAXIH@Z
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonGallery__QEAAXIH_Z(
    CMFCRibbonGallery* pThis, unsigned int uiImageResID, int cxPaletteImage) {
    if (!pThis || pThis->ownerDraw) return;
    CMFCToolBarImages images;
    if (LoadPalette(images, uiImageResID, cxPaletteImage))
        impl__SetPalette_CMFCRibbonGallery__QEAAXAEAVCMFCToolBarImages___Z(pThis, images);
}
// Symbol: ?SetParentCategory@CMFCRibbonGallery@@MEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonGallery* pThis, CMFCRibbonCategory* pCategory) {
    if (!pThis) return;
    pThis->CMFCRibbonButton::SetParentCategory(pCategory);
    for (INT_PTR i = 0; i < pThis->entries.GetCount(); ++i)
        rs::CallSetParentCategory(pThis->entries[i], pCategory);
    for (auto* item : rs::Items(pThis)) rs::CallSetParentCategory(item, pCategory);
}

// Symbol: ?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WAEAVCMFCToolBarImages@@@Z
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WAEAVCMFCToolBarImages___Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, CMFCToolBarImages* pImages) {
    if (!pThis || pThis->ownerDraw || !pImages || pImages == &pThis->paletteImages) return;
    const int start = pThis->paletteImages.GetCount();
    if (!start) {
        if (!pImages->CopyTo(pThis->paletteImages)) return;
    } else {
        for (int i = 0; i < pImages->GetCount(); ++i) pThis->paletteImages.AddImage(*pImages, i);
    }
    pThis->groupNames.Add(CString(lpszGroupName ? lpszGroupName : L""));
    pThis->groupStarts.Add(start);
    pThis->icons = pThis->paletteImages.GetCount();
    pThis->RemoveIcons();
}

// Symbol: ?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WH@Z
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WH_Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, int nIconsNum) {
    if (!pThis || !pThis->ownerDraw || nIconsNum < 0 || nIconsNum > INT_MAX - pThis->icons) return;
    pThis->groupNames.Add(CString(lpszGroupName ? lpszGroupName : L""));
    pThis->groupStarts.Add(pThis->icons);
    pThis->icons += nIconsNum;
    pThis->RemoveIcons();
}

// Symbol: ?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WIH@Z
extern "C" void MS_ABI impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WIH_Z(
    CMFCRibbonGallery* pThis, const wchar_t* lpszGroupName, unsigned int uiImagesPaletteResID,
    int cxPaletteImage) {
    if (!pThis || pThis->ownerDraw || !lpszGroupName) return;
    CMFCToolBarImages images;
    if (LoadPalette(images, uiImagesPaletteResID, cxPaletteImage))
        impl__AddGroup_CMFCRibbonGallery__QEAAXPEB_WAEAVCMFCToolBarImages___Z(pThis, lpszGroupName, &images);
}

// Symbol: ?AddSubItem@CMFCRibbonGallery@@QEAAXPEAVCMFCRibbonBaseElement@@HH@Z
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonGallery__QEAAXPEAVCMFCRibbonBaseElement__HH_Z(
    CMFCRibbonGallery* pThis, CMFCRibbonBaseElement* pSubItem, int nIndex, int bOnTop) {
    if (!pThis || !pSubItem) return;
    rs::State(pSubItem).bIsOnPaletteTop = bOnTop;
    impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis, pSubItem, nIndex);
}

// Symbol: ?Clear@CMFCRibbonGallery@@UEAAXXZ
extern "C" void MS_ABI impl__Clear_CMFCRibbonGallery__UEAAXXZ(CMFCRibbonGallery* pThis) {
    if (!pThis) return;
    const auto id = pThis->paletteID ? pThis->paletteID : pThis->GetID();
    {
        std::lock_guard<std::mutex> lock(g_ribbonMutex);
        selection.Remove(static_cast<int>(id));
    }
    pThis->RemoveIcons();
    pThis->groupNames.RemoveAll();
    pThis->groupStarts.RemoveAll();
    pThis->tooltips.RemoveAll();
    pThis->paletteImages.Clear();
    pThis->icons = pThis->scrollOffset = pThis->scrollTotal = 0;
}

// Symbol: ?CommonInit@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonGallery__IEAAXXZ(CMFCRibbonGallery* pThis) {
    if (!pThis) return;
    pThis->m_bIsDefaultCommand = pThis->buttonMode = pThis->notifyPaletteID = pThis->smallIcons = FALSE;
    pThis->paletteID = pThis->imagesInRow = pThis->imagesInColumn = pThis->icons = 0;
    pThis->panelColumns = 6;
    pThis->iconsPerRow = -1;
    pThis->scrollTotal = pThis->scrollOffset = pThis->selected = 0;
    pThis->enableMenuResize = pThis->menuResizeVertical = pThis->ownerDraw = FALSE;
    pThis->defaultButtonStyle = TRUE;
    pThis->collapsed = pThis->resetColumns = FALSE;
}

// Symbol: ?CopyFrom@CMFCRibbonGallery@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGallery__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonGallery* pThis, const CMFCRibbonBaseElement* pSource) {
    if (!pThis || !pSource || pThis == pSource) return;
    if (rs::IsKindOf(pSource, "CMFCRibbonGallery"))
        pThis->CopyGallery(*static_cast<const CMFCRibbonGallery*>(pSource));
    else impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(pThis, *pSource);
}

// Symbol: ?CreateIcons@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__CreateIcons_CMFCRibbonGallery__IEAAXXZ(CMFCRibbonGallery* pThis) {
    if (pThis) pThis->BuildIcons();
}

// Symbol: ?GetDroppedDown@CMFCRibbonGallery@@UEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonGallery__UEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    if (!pThis) return nullptr;
    for (INT_PTR i = 0; i < pThis->entries.GetCount(); ++i)
        if (rs::State(pThis->entries[i]).bIsDroppedDown) return pThis->entries[i];
    return rs::State(pThis).bIsDroppedDown ? pThis : nullptr;
}

// Symbol: ?GetGroupName@CMFCRibbonGallery@@QEBAPEB_WH@Z
extern "C" const wchar_t* MS_ABI impl__GetGroupName_CMFCRibbonGallery__QEBAPEB_WH_Z(
    const CMFCRibbonGallery* pThis, int nGroupIndex) {
    if (!pThis || nGroupIndex < 0 || nGroupIndex >= pThis->groupNames.GetCount()) return nullptr;
    return pThis->groupNames[nGroupIndex].GetString();
}

// Symbol: ?GetHighlighted@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    if (!pThis) return nullptr;
    for (INT_PTR i = 0; i < pThis->entries.GetCount(); ++i)
        if (rs::State(pThis->entries[i]).bIsHighlighted) return pThis->entries[i];
    return rs::State(pThis).bIsHighlighted ? pThis : nullptr;
}

// Symbol: ?GetIconDescription@CMFCRibbonGallery@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" CString* MS_ABI impl__GetIconDescription_CMFCRibbonGallery__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    const CMFCRibbonGallery* pThis, CString* pResult, const CMFCRibbonGalleryIcon* pIcon) {
    if (!pResult) return nullptr;
    if (pThis && pIcon && pIcon->index >= -3 && pIcon->index < 0)
        return openmfc::detail::Virtual<51>(impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ)(
            pThis, pResult);
    return new (pResult) CString();
}

// Symbol: ?GetIconSize@CMFCRibbonGallery@@MEBA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetIconSize_CMFCRibbonGallery__MEBA_AVCSize__XZ(
    const CMFCRibbonGallery* pThis, CSize* pResult) {
    if (pResult) *pResult = pThis ? pThis->IconSize() : CSize(0, 0);
    return pResult;
}

// Symbol: ?GetIconToolTip@CMFCRibbonGallery@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" CString* MS_ABI impl__GetIconToolTip_CMFCRibbonGallery__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    const CMFCRibbonGallery* pThis, CString* pResult, const CMFCRibbonGalleryIcon* pIcon) {
    return pResult ? new (pResult) CString(pIcon ? pIcon->Tooltip() : CString()) : nullptr;
}

// Symbol: ?GetItemToolTip@CMFCRibbonGallery@@QEBAPEB_WH@Z
extern "C" const wchar_t* MS_ABI impl__GetItemToolTip_CMFCRibbonGallery__QEBAPEB_WH_Z(
    const CMFCRibbonGallery* pThis, int nItemIndex) {
    if (!pThis || nItemIndex < 0 || nItemIndex >= pThis->tooltips.GetCount()) return nullptr;
    return pThis->tooltips[nItemIndex].GetString();
}

// Symbol: ?GetKeyTipRect@CMFCRibbonGallery@@MEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonGallery__MEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonGallery* pThis, CRect* pResult, CDC* pDC, int bIsMenu) {
    if (pResult) *pResult = rs::KeyTipRect(pThis, pDC, bIsMenu);
    return pResult;
}

// Symbol: ?GetMenuItems@CMFCRibbonGallery@@IEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetMenuItems_CMFCRibbonGallery__IEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonGallery* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arButtons) {
    if (!pThis) return;
    if (pThis->entries.IsEmpty()) pThis->BuildIcons();
    for (auto* item : rs::Items(pThis)) arButtons.Add(item);
    for (INT_PTR i = 0; i + 3 < pThis->entries.GetCount(); ++i) arButtons.Add(pThis->entries[i]);
}

// Symbol: ?GetMenuRowHeight@CMFCRibbonGallery@@IEBAHXZ
extern "C" int MS_ABI impl__GetMenuRowHeight_CMFCRibbonGallery__IEBAHXZ(
    const CMFCRibbonGallery* pThis) {
    return pThis ? pThis->IconSize().cy + (pThis->smallIcons ? 0 : 8) : 0;
}

// Symbol: ?GetPressed@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetPressed_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonGallery* pThis) {
    if (!pThis) return nullptr;
    for (INT_PTR i = 0; i < pThis->entries.GetCount(); ++i)
        if (rs::State(pThis->entries[i]).bIsPressed) return pThis->entries[i];
    return rs::State(pThis).bIsPressed ? pThis : nullptr;
}

// Symbol: ?HitTest@CMFCRibbonGallery@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonGallery__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonGallery* pThis, CPoint point) {
    if (!pThis) return nullptr;
    for (INT_PTR i = 0; i < pThis->entries.GetCount(); ++i)
        if (::PtInRect(&rs::State(pThis->entries[i]).rect, point)) return pThis->entries[i];
    return pThis;
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonGallery@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonGallery__UEAAXPEAVCDC___Z(
    CMFCRibbonGallery* pThis, CDC* pDC) {
    if (pThis) pThis->PositionIcons(pDC);
}

// Symbol: ?OnClickPaletteIcon@CMFCRibbonGallery@@MEAAXPEAVCMFCRibbonGalleryIcon@@@Z
extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z(
    CMFCRibbonGallery* pThis, CMFCRibbonGalleryIcon* pIcon) {
    if (!pThis || !pIcon || pIcon->bIsDisabled) return;
    switch (pIcon->index) {
    case -1: if (pThis->scrollOffset > 0) --pThis->scrollOffset; break;
    case -2: if (pThis->scrollOffset < pThis->scrollTotal) ++pThis->scrollOffset; break;
    case -3: pThis->ShowPalette(); return;
    default:
        pThis->Select(pIcon->index);
        if (auto* source = pThis->GetOriginal(); rs::IsKindOf(source, "CMFCRibbonGallery"))
            static_cast<CMFCRibbonGallery*>(source)->Select(pIcon->index);
        break;
    }
    pThis->PositionIcons(nullptr);
    rs::CallRedraw(pThis);
}

// Symbol: ?OnDrawPaletteIcon@CMFCRibbonGallery@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    CMFCRibbonGallery* pThis, CDC* pDC, CRect rect, int nIconIndex,
    CMFCRibbonGalleryIcon* pIcon, unsigned long clrText) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    if (rs::IsKindOf(pThis, "CMFCRibbonColorButton")) {
        static_cast<CMFCRibbonColorButton*>(pThis)->DrawCell(pDC, rect, nIconIndex, pIcon);
    } else if (rs::IsKindOf(pThis, "CMFCRibbonUndoButton")) {
        RECT bounds{rect.left, rect.top, rect.right, rect.bottom};
        impl__OnDrawPaletteIcon_CMFCRibbonUndoButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
            pThis, pDC, bounds, nIconIndex, pIcon, clrText);
    } else if (!pThis->ownerDraw)
        pThis->paletteImages.DrawEx(pDC, rect, nIconIndex, 1, 1);
}

// Symbol: ?OnKey@CMFCRibbonGallery@@MEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonGallery__MEAAHH_Z(
    CMFCRibbonGallery* pThis, int bIsMenuKey) {
    if (!pThis || rs::State(pThis).bIsDisabled) return FALSE;
    if (pThis->m_bIsDefaultCommand && !bIsMenuKey) return impl__OnKey_CMFCRibbonButton__MEAAHH_Z(pThis, FALSE);
    if (rs::IsKindOf(pThis, "CMFCRibbonColorButton")) openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonColorButton__MEAAXXZ)(pThis);
    else if (rs::IsKindOf(pThis, "CMFCRibbonUndoButton")) openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonUndoButton__MEAAXXZ)(pThis);
    else pThis->ShowPalette();
    return FALSE;
}

// Symbol: ?OnRTLChanged@CMFCRibbonGallery@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonGallery__UEAAXH_Z(
    CMFCRibbonGallery* pThis, int bIsRTL) {
    if (!pThis) return;
    if (pThis->paletteImages.IsValid()) pThis->paletteImages.Mirror();
    for (auto* item : rs::Items(pThis)) rs::CallOnRTLChanged(item, bIsRTL);
}

// Symbol: ?OnSetFocus@CMFCRibbonGallery@@UEAAXH@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonGallery__UEAAXH_Z(
    CMFCRibbonGallery* pThis, int bSet) {
    if (!pThis) return;
    rs::State(pThis).bIsFocused = bSet;
    for (INT_PTR i = 0; i < pThis->entries.GetCount(); ++i) {
        if (!rs::IsKindOf(pThis->entries[i], "CMFCRibbonGalleryIcon")) continue;
        auto* icon = static_cast<CMFCRibbonGalleryIcon*>(pThis->entries[i]);
        icon->bIsFocused = rs::State(icon).bIsFocused = bSet && icon->index == pThis->selected;
    }
    rs::CallRedraw(pThis);
}

// Symbol: ?OnShowPopupMenu@CMFCRibbonGallery@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonGallery__MEAAXXZ(
    CMFCRibbonGallery* pThis) {
    if (pThis) pThis->ShowPalette();
}

// Symbol: ?RebuildIconLocations@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildIconLocations_CMFCRibbonGallery__IEAAXXZ(
    CMFCRibbonGallery* pThis) {
    if (pThis) pThis->PositionIcons(nullptr);
}

// Symbol: ?RedrawIcons@CMFCRibbonGallery@@QEAAXXZ
extern "C" void MS_ABI impl__RedrawIcons_CMFCRibbonGallery__QEAAXXZ(
    CMFCRibbonGallery* pThis) {
    if (!pThis) return;
    for (INT_PTR i = 0; i < pThis->entries.GetCount(); ++i) rs::CallRedraw(pThis->entries[i]);
}

// Symbol: ?RemoveAll@CMFCRibbonGallery@@IEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonGallery__IEAAXXZ(
    CMFCRibbonGallery* pThis) {
    if (pThis) pThis->RemoveIcons();
}
