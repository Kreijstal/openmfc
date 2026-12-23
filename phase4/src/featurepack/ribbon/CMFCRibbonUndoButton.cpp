// CMFCRibbonUndoButton — OpenMFC implementation.

#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonSerialization.h"
#include "detail/RibbonElementSideState.h"
#include "detail/ClassTables.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonUndoButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__SelectItem_CMFCRibbonGallery__QEAAXH_Z(CMFCRibbonGallery*, int);

namespace rs = openmfc::ribbon_side;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CRibbonUndoLabel__SAPEAUCRuntimeClass__XZ();

namespace {
// CArray<CString> supplies all five native array words including data and size.
struct UndoButton final : CMFCRibbonGallery {
    int actions = -1;
    CSize maxText{0, 0};
    CString cancel;
    CString undoOne;
    CString undoFormat;
    CArray<CString> labels;

    UndoButton(UINT id = 0, LPCWSTR text = nullptr, int smallIndex = -1, int largeIndex = -1, HICON image = nullptr)
        : CMFCRibbonGallery(id, text, smallIndex, largeIndex, 0, 0) {
        m_hIcon = image;
        Init();
    }

    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonUndoButton__SAPEAUCRuntimeClass__XZ();
    }

    void Init() {
        actions = -1;
        iconsPerRow = 1;
        buttonMode = m_bIsDefaultCommand = ownerDraw = TRUE;
        defaultButtonStyle = FALSE;
        maxText = CSize(0, 0);
        if (!cancel.LoadString(0x42cd)) cancel = L"Cancel";
        if (!undoOne.LoadString(0x42cf)) undoOne = L"Undo 1 action";
        if (!undoFormat.LoadString(0x42ce)) undoFormat = L"Undo %d actions";
    }

    void Select(int index) {
        selected = index >= 0 && index < labels.GetCount() ? index : -1;
        actions = selected + 1;
        impl__SelectItem_CMFCRibbonGallery__QEAAXH_Z(this, selected);
    }

    CString Status() const {
        if (actions <= 0) return cancel;
        if (actions == 1) return undoOne;
        CString text;
        text.Format(undoFormat.GetString(), actions);
        return text;
    }

    void Measure(HWND parent) {
        if (maxText.cx || maxText.cy) return;
        HDC dc = ::GetDC(parent);
        if (!dc) return;
        auto oldFont = ::SelectObject(dc, ::GetStockObject(DEFAULT_GUI_FONT));
        const auto measure = [&](const CString& text) {
            SIZE size{};
            if (::GetTextExtentPoint32W(dc, text.GetString(), text.GetLength(), &size)) {
                maxText.cx = (std::max)(maxText.cx, static_cast<int>(size.cx));
                maxText.cy = (std::max)(maxText.cy, static_cast<int>(size.cy));
            }
        };
        for (INT_PTR i = 0; i < labels.GetCount(); ++i) measure(labels[i]);
        measure(cancel);
        measure(undoOne);
        measure(undoFormat);
        maxText.cx += 10;
        if (oldFont) ::SelectObject(dc, oldFont);
        ::ReleaseDC(parent, dc);
    }

    void Notify() {
        auto* bar = GetTopLevelRibbonBar();
        const HWND parent = bar ? ::GetParent(bar->GetSafeHwnd()) : nullptr;
        if (parent && GetID() && !rs::State(this).bIsDisabled)
            ::SendMessageW(parent, WM_COMMAND, MAKEWPARAM(GetID(), 0), 0);
    }

    // The virtual functions that this class overrides.
    BOOL HasMenu() const override { return TRUE; }
    void CopyFrom(const CMFCRibbonBaseElement& source) override;
    void OnDrawPaletteIcon(CDC* dc, CRect area, int index, CMFCRibbonGalleryIcon* icon, COLORREF textColor) override;
    void OnShowPopupMenu() override;
    void NotifyHighlightListItem(int index) override;
    void OnClick(CPoint point) override;
    CSize GetIconSize() const override;
    BOOL OnClickPaletteSubItem(CMFCRibbonButton* button, CMFCRibbonPanelMenuBar* menu) override;
};
static_assert(offsetof(UndoButton, selected) == 0x4c0);
static_assert(offsetof(UndoButton, icons) == 0x4c8);
static_assert(offsetof(UndoButton, actions) == 0x4f8);
static_assert(offsetof(UndoButton, maxText) == 0x4fc);
static_assert(offsetof(UndoButton, cancel) == 0x508);
static_assert(offsetof(UndoButton, undoOne) == 0x510);
static_assert(offsetof(UndoButton, undoFormat) == 0x518);
static_assert(offsetof(UndoButton, labels) == 0x520);
static_assert(sizeof(UndoButton) == 0x548);

struct UndoLabel final : CMFCRibbonButton {
    UndoLabel() { m_szMargin = CSize(0, 0); }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CRibbonUndoLabel__SAPEAUCRuntimeClass__XZ();
    }
};
static_assert(sizeof(UndoLabel) == 0x270);

// The system popup supplies mouse, keyboard and cancellation handling. Keep
// its final, disabled row in sync with the current range of undo actions.
struct UndoPopup {
    UndoButton* button;
    HMENU menu;
    UndoLabel label;
};

LRESULT CALLBACK TrackUndoHighlight(HWND window, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto& popup = *reinterpret_cast<UndoPopup*>(data);
    if (msg == WM_MENUSELECT && reinterpret_cast<HMENU>(lp) == popup.menu) {
        auto* button = popup.button;
        button->Select(LOWORD(wp) - 1);
        popup.label.SetText(button->Status());
        const auto status = popup.label.GetText();
        ::ModifyMenuW(popup.menu, button->icons, MF_BYPOSITION | MF_STRING | MF_GRAYED, 0, status.GetString());
    } else if (msg == WM_NCDESTROY) {
        ::RemoveWindowSubclass(window, TrackUndoHighlight, id);
    }
    return ::DefSubclassProc(window, msg, wp, lp);
}
} // namespace

// Symbol: ??0CMFCRibbonUndoButton@@QEAA@IPEB_WHH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_IPEB_WHH_Z(
    void* pThis, UINT id, const wchar_t* text, int smallIndex, int largeIndex) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonUndoButton);
    return pThis ? new (pThis) UndoButton(id, text, smallIndex, largeIndex) : nullptr;
}

// Symbol: ??0CMFCRibbonUndoButton@@QEAA@IPEB_WPEAUHICON__@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_IPEB_WPEAUHICON_____Z(
    void* pThis, UINT id, const wchar_t* text, HICON icon) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonUndoButton);
    return pThis ? new (pThis) UndoButton(id, text, -1, -1, icon) : nullptr;
}

// Symbol: ??0CMFCRibbonUndoButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonUndoButton);
    return pThis ? new (pThis) UndoButton() : nullptr;
}

// Symbol: ??1CMFCRibbonUndoButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonUndoButton__UEAA_XZ(UndoButton* pThis) {
    if (pThis) pThis->UndoButton::~UndoButton();
}

// Symbol: ?AddUndoAction@CMFCRibbonUndoButton@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__AddUndoAction_CMFCRibbonUndoButton__QEAAXPEB_W_Z(
    UndoButton* pThis, const wchar_t* label) {
    if (!pThis) return;
    pThis->labels.Add(CString(label ? label : L""));
    pThis->icons = static_cast<int>(pThis->labels.GetCount());
    pThis->maxText = CSize(0, 0);
}

// Symbol: ?CleanUpUndoList@CMFCRibbonUndoButton@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUpUndoList_CMFCRibbonUndoButton__QEAAXXZ(UndoButton* pThis) {
    if (!pThis) return;
    pThis->labels.RemoveAll();
    pThis->icons = 0;
    pThis->selected = pThis->actions = -1;
    pThis->maxText = CSize(0, 0);
}

// Symbol: ?CommonInit@CMFCRibbonUndoButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonUndoButton__IEAAXXZ(UndoButton* pThis) {
    if (pThis) pThis->Init();
}

// Symbol: ?CopyFrom@CMFCRibbonUndoButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonUndoButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    UndoButton* pThis, const UndoButton* source) {
    if (!pThis || pThis == source || !rs::IsKindOf(source, "CMFCRibbonUndoButton")) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, *source);
    pThis->labels.Copy(source->labels);
    pThis->m_nSmallImageIndex = source->m_nSmallImageIndex;
    pThis->m_nLargeImageIndex = source->m_nLargeImageIndex;
    pThis->m_hIcon = source->m_hIcon;
    pThis->icons = source->icons;
    pThis->actions = source->actions;
    pThis->selected = source->selected;
    pThis->maxText = source->maxText;
}

// Symbol: ?CreateObject@CRibbonUndoLabel@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CRibbonUndoLabel__SAPEAVCObject__XZ() {
    return new (std::nothrow) UndoLabel;
}

// Symbol: ?CreateObject@CMFCRibbonUndoButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonUndoButton__SAPEAVCObject__XZ() {
    return new UndoButton;
}

// Symbol: ?GetIconSize@CMFCRibbonUndoButton@@MEBA?AVCSize@@XZ
extern "C" CSize* MS_ABI impl__GetIconSize_CMFCRibbonUndoButton__MEBA_AVCSize__XZ(
    const UndoButton* pThis, CSize* result) {
    return result ? new (result) CSize(pThis ? pThis->maxText : CSize(0, 0)) : nullptr;
}

// Symbol: ?NotifyHighlightListItem@CMFCRibbonUndoButton@@MEAAXH@Z
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonUndoButton__MEAAXH_Z(
    UndoButton* pThis, int index) {
    if (pThis && rs::State(pThis).bIsDroppedDown) pThis->Select(index);
}

// Symbol: ?OnClick@CMFCRibbonUndoButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonUndoButton__MEAAXVCPoint___Z(
    UndoButton* pThis, CPoint /*point*/) {
    if (!pThis) return;
    pThis->actions = -1;
    pThis->Notify();
}

// Symbol: ?OnClickPaletteSubItem@CMFCRibbonUndoButton@@MEAAHPEAVCMFCRibbonButton@@PEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" int MS_ABI impl__OnClickPaletteSubItem_CMFCRibbonUndoButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(
    UndoButton* pThis, CMFCRibbonButton* button, CMFCRibbonPanelMenuBar* /*menuBar*/) {
    if (!pThis || !rs::IsKindOf(button, "CMFCRibbonButton")) return FALSE;
    rs::CallClosePopupMenu(pThis);
    return TRUE;
}

// Symbol: ?OnDrawPaletteIcon@CMFCRibbonUndoButton@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonUndoButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    UndoButton* pThis, CDC* dc, RECT rect, int index, void* /*icon*/, COLORREF textColor) {
    if (!pThis || !dc || !dc->GetSafeHdc() || index < 0 || index >= pThis->labels.GetCount()) return;
    const bool highlight = index < pThis->actions;
    auto hdc = dc->GetSafeHdc();
    const auto& text = pThis->labels[index];
    ::FillRect(hdc, &rect, ::GetSysColorBrush(highlight ? COLOR_HIGHLIGHT : COLOR_MENU));
    const auto oldMode = ::SetBkMode(hdc, TRANSPARENT);
    if (highlight || textColor == CLR_DEFAULT || textColor == CLR_NONE)
        textColor = ::GetSysColor(highlight ? COLOR_HIGHLIGHTTEXT : COLOR_MENUTEXT);
    const auto oldColor = ::SetTextColor(hdc, textColor);
    ::InflateRect(&rect, -5, 0);
    ::DrawTextW(hdc, text.GetString(), text.GetLength(), &rect,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    ::SetTextColor(hdc, oldColor);
    ::SetBkMode(hdc, oldMode);
}

// Symbol: ?OnShowPopupMenu@CMFCRibbonUndoButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonUndoButton__MEAAXXZ(UndoButton* pThis) {
    if (!pThis) return;
    auto* bar = pThis->GetTopLevelRibbonBar();
    const HWND owner = bar ? bar->GetSafeHwnd() : nullptr;
    pThis->smallIcons = FALSE;
    pThis->actions = -1;
    pThis->Measure(owner);
    if (!owner || pThis->labels.IsEmpty() || rs::State(pThis).bIsDisabled) return;
    const RECT bounds = rs::Rect(pThis);
    POINT origin{bounds.left, bounds.bottom};
    if (!::ClientToScreen(owner, &origin)) return;
    UndoPopup popup{pThis, ::CreatePopupMenu()};
    if (!popup.menu) return;
    for (int i = 0; i < pThis->icons; ++i) {
        ::AppendMenuW(popup.menu, MF_STRING, i + 1, pThis->labels[i].GetString());
    }
    popup.label.SetText(pThis->cancel);
    ::AppendMenuW(popup.menu, MF_STRING | MF_GRAYED, 0, popup.label.GetText());
    const auto id = reinterpret_cast<UINT_PTR>(&popup);
    ::SetWindowSubclass(owner, TrackUndoHighlight, id, reinterpret_cast<DWORD_PTR>(&popup));
    rs::State(pThis).bIsDroppedDown = TRUE;
    const int choice = ::TrackPopupMenuEx(popup.menu, TPM_RETURNCMD | TPM_LEFTALIGN,
                                          origin.x, origin.y, owner, nullptr);
    ::RemoveWindowSubclass(owner, TrackUndoHighlight, id);
    ::DestroyMenu(popup.menu);
    rs::State(pThis).bIsDroppedDown = FALSE;
    pThis->Select(choice - 1);
    if (choice > 0) pThis->Notify();
}

namespace openmfc::ribbon_info {
CMFCRibbonGallery* CreateUndo(const RI_XElementButton& info) {
    return new UndoButton(info.m_ID.m_Value, info.m_strText, info.m_nSmallImageIndex, info.m_nLargeImageIndex);
}
} // namespace openmfc::ribbon_info

namespace {
void UndoButton::OnShowPopupMenu() {
    impl__OnShowPopupMenu_CMFCRibbonUndoButton__MEAAXXZ(this);
}

void UndoButton::NotifyHighlightListItem(int index) {
    impl__NotifyHighlightListItem_CMFCRibbonUndoButton__MEAAXH_Z(this, index);
}

void UndoButton::OnClick(CPoint point) {
    impl__OnClick_CMFCRibbonUndoButton__MEAAXVCPoint___Z(this, point);
}

CSize UndoButton::GetIconSize() const {
    CSize result;
    impl__GetIconSize_CMFCRibbonUndoButton__MEBA_AVCSize__XZ(this, &result);
    return result;
}

BOOL UndoButton::OnClickPaletteSubItem(CMFCRibbonButton* button, CMFCRibbonPanelMenuBar* menu) {
    return impl__OnClickPaletteSubItem_CMFCRibbonUndoButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(this, button, menu);
}

void UndoButton::CopyFrom(const CMFCRibbonBaseElement& source) {
    impl__CopyFrom_CMFCRibbonUndoButton__MEAAXAEBVCMFCRibbonBaseElement___Z(this, static_cast<const UndoButton*>(&source));
}

void UndoButton::OnDrawPaletteIcon(CDC* dc, CRect area, int index, CMFCRibbonGalleryIcon* icon, COLORREF textColor) {
    impl__OnDrawPaletteIcon_CMFCRibbonUndoButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
        this, dc, RECT{area.left, area.top, area.right, area.bottom}, index, icon, textColor);
}
}
