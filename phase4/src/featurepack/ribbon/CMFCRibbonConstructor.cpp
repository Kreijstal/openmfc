// CMFCRibbonConstructor maps between the SDK XML records and live ribbon controls.
#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonSerialization.h"
#include "detail/RibbonBarElements.h"
#include "detail/RibbonMainPanel.h"
#include "detail/RibbonTextControls.h"
#include "detail/RibbonGallery.h"

#include <algorithm>
#include <memory>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

namespace rb = openmfc::ribbon_bar;
namespace rs = openmfc::ribbon_side;
namespace ri = openmfc::ribbon_info;

CMFCRibbonEdit* OpenMfcMakeRibbonEdit(void*, UINT, int, LPCWSTR, int);
extern "C" {
void MS_ABI impl__EnablePrintPreview_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar*, BOOL);
void MS_ABI impl__SetApplicationButton_CMFCRibbonBar__QEAAXPEAVCMFCRibbonApplicationButton__VCSize___Z(
    CMFCRibbonBar*, void*, CSize);
void MS_ABI impl__SetQuickAccessDefaultState_CMFCRibbonBar__QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState___Z(
    CMFCRibbonBar*, const CMFCRibbonQuickAccessToolBarDefaultState&);
CMFCRibbonCategory* MS_ABI impl__AddContextCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_W0IW4AFX_RibbonCategoryColor__IIVCSize__2PEAUCRuntimeClass___Z(
    CMFCRibbonBar*, LPCWSTR, LPCWSTR, UINT, int, UINT, UINT, CSize, CSize, CRuntimeClass*);
void* MS_ABI impl__AddMainCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonMainPanel__PEB_WIIVCSize__1PEAUCRuntimeClass___Z(
    CMFCRibbonBar*, LPCWSTR, UINT, UINT, CSize, CSize, CRuntimeClass*);
void MS_ABI impl__SetKeys_CMFCRibbonCategory__QEAAXPEB_W_Z(CMFCRibbonCategory*, LPCWSTR);
void MS_ABI impl__AddHidden_CMFCRibbonCategory__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonCategory*, CMFCRibbonBaseElement*);
void MS_ABI impl__EnableLaunchButton_CMFCRibbonPanel__QEAAXIHPEB_W_Z(CMFCRibbonPanel*, UINT, int, LPCWSTR);
void MS_ABI impl__SetKeys_CMFCRibbonPanel__QEAAXPEB_W_Z(CMFCRibbonPanel*, LPCWSTR);
void MS_ABI impl__AddToBottom_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonMainPanelButton___Z(
    rb::MainPanel*, CMFCRibbonButton*);
void MS_ABI impl__AddRecentFilesList_CMFCRibbonMainPanel__QEAAXPEB_WH_Z(rb::MainPanel*, LPCWSTR, int);
void MS_ABI impl__Add_CMFCRibbonMainPanel__UEAAXPEAVCMFCRibbonBaseElement___Z(
    rb::MainPanel*, CMFCRibbonBaseElement*);
void MS_ABI impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(CMFCRibbonBaseElement*, LPCWSTR, LPCWSTR);
void MS_ABI impl__SetToolTipText_CMFCRibbonBaseElement__UEAAXPEB_W_Z(CMFCRibbonBaseElement*, LPCWSTR);
void MS_ABI impl__SetDescription_CMFCRibbonBaseElement__UEAAXPEB_W_Z(CMFCRibbonBaseElement*, LPCWSTR);
void MS_ABI impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButtonsGroup*, CMFCRibbonBaseElement*);
void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButton*, CMFCRibbonBaseElement*, int);
}

namespace {
// The declaration order follows the native x64 vtable, including overloaded
// virtuals. User overrides are reached through the calls between these methods.
struct RibbonConstructor {
    const ri::RI_CMFCRibbonInfo& info;
    explicit RibbonConstructor(const ri::RI_CMFCRibbonInfo& model) : info(model) {}
    CSize Size(int i) const { return CSize(info.m_sizeImage[i].cx, info.m_sizeImage[i].cy); }
    virtual ~RibbonConstructor() = default;
    virtual void ConstructRibbonBar(CMFCRibbonBar& bar) const;
    virtual CMFCRibbonBaseElement* CreateElement(const ri::RI_XElement& source) const;
    virtual CMFCRibbonPanel* CreatePanel(CMFCRibbonCategory& category, const ri::RI_XPanel& source) const;
    virtual CMFCRibbonCategory* CreateCategory(CMFCRibbonBar& bar, const ri::RI_XCategory& source) const;
    virtual CMFCRibbonCategory* CreateCategoryContext(CMFCRibbonBar& bar, const ri::RI_XContext& context, const ri::RI_XCategory& source) const;
    virtual rb::MainPanel* CreateCategoryMain(CMFCRibbonBar& bar, const ri::RI_XCategoryMain& source) const;
    virtual rb::ApplicationButton* CreateApplicationButton(CMFCRibbonBar& bar) const;
    virtual void SetID(CMFCRibbonBaseElement& element, const ri::RI_XID& source) const;
    virtual void SetIcon(CMFCRibbonButton& button, int type, const CMFCToolBarImages& images, int index) const;
    virtual void ConstructBaseElement(CMFCRibbonBaseElement& element, const ri::RI_XElement& source) const;
    virtual void ConstructElement(CMFCRibbonBaseElement& element, const ri::RI_XElement& source) const;
    virtual void ConstructQATElements(CMFCRibbonBar& bar, const ri::RI_XRibbonBar& source) const;
    virtual void ConstructTabElements(CMFCRibbonBar& bar, const ri::RI_XRibbonBar& source) const;
    virtual void ConstructPanel(CMFCRibbonPanel& panel, const ri::RI_XPanel& source) const;
    virtual void ConstructCategory(CMFCRibbonCategory& category, const ri::RI_XCategory& source) const;
    virtual void ConstructCategoryMain(CMFCRibbonBar& bar, const ri::RI_XCategoryMain& source) const;
};
static_assert(sizeof(RibbonConstructor) == 0x10);

struct ButtonImages : CMFCRibbonButton {
    static void Adopt(CMFCRibbonButton& button, bool large, HICON icon) {
        auto& current = button.*(large ? &ButtonImages::m_hIcon : &ButtonImages::m_hIconSmall);
        auto& other = button.*(large ? &ButtonImages::m_hIconSmall : &ButtonImages::m_hIcon);
        auto& owned = button.*&ButtonImages::m_bAutoDestroyIcon;
        if (!owned && other) other = ::CopyIcon(other);
        if (owned && current && current != other) ::DestroyIcon(current);
        current = icon;
        owned = TRUE;
    }
};

void RibbonConstructor::SetIcon(CMFCRibbonButton& button, int type,
                                const CMFCToolBarImages& images, int index) const {
    if (index >= 0 && index < images.GetCount())
        if (HICON icon = images.ExtractIcon(index))
            ButtonImages::Adopt(button, type == CMFCRibbonBaseElement::RibbonImageLarge, icon);
}

void RibbonConstructor::SetID(CMFCRibbonBaseElement& element, const ri::RI_XID& source) const {
    element.SetID(source.m_Value);
}

void RibbonConstructor::ConstructBaseElement(CMFCRibbonBaseElement& element,
                                              const ri::RI_XElement& source) const {
    SetID(element, source.m_ID);
    element.SetText(source.m_strText);
    openmfc::detail::Virtual<48>(impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z)(&element, source.m_strKeys, source.m_strMenuKeys);
    openmfc::detail::Virtual<52>(impl__SetToolTipText_CMFCRibbonBaseElement__UEAAXPEB_W_Z)(&element, source.m_strToolTip);
    openmfc::detail::Virtual<53>(impl__SetDescription_CMFCRibbonBaseElement__UEAAXPEB_W_Z)(&element, source.m_strDescription);
    auto& state = rs::State(&element);
    state.bIsOnPaletteTop = source.m_bIsOnPaletteTop;
    state.bIsAlwaysLarge = source.m_bIsAlwaysLarge;
}

void ApplyGallery(CMFCRibbonGallery& gallery, const ri::RI_XElementButtonGallery& source) {
    gallery.m_nSmallImageIndex = source.m_nSmallImageIndex;
    gallery.m_nLargeImageIndex = source.m_nLargeImageIndex;
    gallery.m_bIsDefaultCommand = source.m_bIsDefaultCommand;
    gallery.buttonMode = source.m_bIsButtonMode;
    gallery.enableMenuResize = source.m_bEnableMenuResize;
    gallery.menuResizeVertical = source.m_bMenuResizeVertical;
    gallery.iconsPerRow = source.m_nIconsInRow;
    const auto& images = ri::Images(source.m_Images);
    if (images.GetCount()) images.CopyTo(gallery.paletteImages);
    if (source.m_sizeIcon_cx > 0 && source.m_sizeIcon_cy > 0)
        gallery.paletteImages.SetImageSize({source.m_sizeIcon_cx, source.m_sizeIcon_cy}, TRUE);
    if (source.m_ElementType == ri::Color) {
        auto& color = static_cast<CMFCRibbonColorButton&>(gallery);
        const auto& model = static_cast<const ri::RI_XElementButtonColor&>(source);
        color.simple = model.m_bSimpleButtonLook;
        color.color = model.m_clrColor;
        color.automatic = model.m_clrAutomaticBtnColor;
        color.automaticOnTop = model.m_bAutomaticBtnOnTop;
        color.automaticBorder = model.m_bAutomaticBtnBorder;
        color.automaticLabel = model.m_strAutomaticBtnLabel;
        color.automaticTip = model.m_strAutomaticBtnToolTip;
        color.hasAutomatic = !color.automaticLabel.IsEmpty();
        color.otherLabel = model.m_strOtherBtnLabel;
        color.otherTip = model.m_strOtherBtnToolTip;
        color.hasOther = !color.otherLabel.IsEmpty();
        color.box = CSize(source.m_sizeIcon_cx, source.m_sizeIcon_cy);
        return;
    }
    int start = 0;
    for (long long i = 0; i < source.m_arGroups.m_nSize; ++i) {
        const auto* group = ri::At<ri::RI_XGalleryGroup>(source.m_arGroups, i);
        if (!group || group->m_nItems < 0 || group->m_nItems > INT_MAX - start) continue;
        gallery.groupStarts.Add(start);
        gallery.groupNames.Add(group->m_strName);
        start += group->m_nItems;
    }
    gallery.icons = gallery.paletteImages.GetCount();
    if (!gallery.icons && start) {
        gallery.icons = start;
        gallery.ownerDraw = TRUE;
    }
}

void RibbonConstructor::ConstructElement(CMFCRibbonBaseElement& element, const ri::RI_XElement& source) const {
    ConstructBaseElement(element, source);
    if (source.m_ElementType == ri::Group) {
        auto& group = static_cast<CMFCRibbonButtonsGroup&>(element);
        const auto& model = static_cast<const ri::RI_XElementGroup&>(source);
        if (ri::Images(model.m_Images).GetCount()) ri::Images(model.m_Images).CopyTo(group.m_Images);
        for (long long i = 0; i < model.m_arButtons.m_nSize; ++i) {
            const auto* child = ri::At<ri::RI_XElement>(model.m_arButtons, i);
            if (child) if (auto* item = CreateElement(*child))
                impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(&group, item);
        }
        return;
    }
    if (source.m_ElementType == ri::Edit) {
        ri::SetEdit(static_cast<CMFCRibbonEdit&>(element), static_cast<const ri::RI_XElementEdit&>(source));
        return;
    }
    if (source.m_ElementType == ri::Combo || source.m_ElementType == ri::FontCombo) {
        auto& combo = static_cast<CMFCRibbonComboBox&>(element);
        const auto& model = static_cast<const ri::RI_XElementComboBox&>(source);
        combo.m_hasEditBox = model.m_bHasEditBox;
        combo.m_resizeDropDownList = model.m_bResizeDropDownList;
        if (source.m_ElementType == ri::Combo) {
            auto* values = static_cast<const CString*>(model.m_arItems.m_pData);
            for (long long i = 0; i < model.m_arItems.m_nSize; ++i) combo.AddItem(values[i]);
        }
        if (!model.m_strValue.IsEmpty() && !combo.SelectItem(static_cast<LPCWSTR>(model.m_strValue)))
            combo.m_editText = model.m_strValue;
        return;
    }
    if (source.m_ElementType < ri::Button || source.m_ElementType > ri::Label) return;
    auto& button = static_cast<CMFCRibbonButton&>(element);
    const auto& model = static_cast<const ri::RI_XElementButton&>(source);
    ri::SetButtonFlags(button, model);
    button.SetImageIndex(model.m_nSmallImageIndex, FALSE);
    button.SetImageIndex(model.m_nLargeImageIndex, TRUE);
    button.SetAlwaysLargeImage(model.m_bIsAlwaysLarge);
    if (source.m_ElementType == ri::Application) {
        const auto& app = static_cast<const ri::RI_XElementButtonApplication&>(source);
        if (auto* main = dynamic_cast<rb::ApplicationButton*>(&button))
            ri::Images(app.m_Image).CopyTo(main->image);
    } else if (source.m_ElementType == ri::Gallery || source.m_ElementType == ri::Color) {
        ApplyGallery(static_cast<CMFCRibbonGallery&>(button),
                     static_cast<const ri::RI_XElementButtonGallery&>(source));
    }
    for (long long i = 0; i < model.m_arSubItems.m_nSize; ++i) {
        const auto* item = ri::At<ri::RI_XElement>(model.m_arSubItems, i);
        if (item) if (auto* child = CreateElement(*item))
            impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(&button, child, -1);
    }
}

CMFCRibbonBaseElement* RibbonConstructor::CreateElement(const ri::RI_XElement& source) const {
    const UINT id = source.m_ID.m_Value;
    std::unique_ptr<CMFCRibbonBaseElement> element;
    switch (source.m_ElementType) {
    case ri::Button: element = std::make_unique<CMFCRibbonButton>(); break;
    case ri::Check: element = std::make_unique<CMFCRibbonCheckBox>(); break;
    case ri::Color: element = std::make_unique<CMFCRibbonColorButton>(); break;
    case ri::Undo: element.reset(ri::CreateUndo(static_cast<const ri::RI_XElementButton&>(source))); break;
    case ri::Gallery: element = std::make_unique<CMFCRibbonGallery>(); break;
    case ri::Link: {
        const auto& link = static_cast<const ri::RI_XElementButtonLinkCtrl&>(source);
        element = std::make_unique<CMFCRibbonLinkCtrl>(id, source.m_strText, link.m_strLink);
        break;
    }
    case ri::Application: element = std::make_unique<rb::ApplicationButton>(); break;
    case ri::MainPanelButton: element = std::make_unique<rb::MainPanelButton>(); break;
    case ri::Launch: element.reset(OpenMfcNewLaunchButton(nullptr)); break;
    case ri::Label: element = std::make_unique<CMFCRibbonLabel>(); break;
    case ri::Edit: {
        const auto& edit = static_cast<const ri::RI_XElementEdit&>(source);
        element.reset(OpenMfcMakeRibbonEdit(nullptr, id, edit.m_nWidth, edit.m_strText, edit.m_nSmallImageIndex));
        break;
    }
    case ri::Combo: {
        const auto& combo = static_cast<const ri::RI_XElementComboBox&>(source);
        element = std::make_unique<CMFCRibbonComboBox>(id, combo.m_bHasEditBox, combo.m_nWidth,
                                                       source.m_strText, combo.m_nSmallImageIndex);
        break;
    }
    case ri::FontCombo: {
        const auto& font = static_cast<const ri::RI_XElementFontComboBox&>(source);
        element = std::make_unique<CMFCRibbonFontComboBox>(id, font.m_nFontType, font.m_nCharSet,
                                                           font.m_nPitchAndFamily, font.m_nWidth);
        break;
    }
    case ri::Slider: {
        const auto& range = static_cast<const ri::RI_XElementSlider&>(source);
        auto slider = std::make_unique<CMFCRibbonSlider>(id, range.m_nWidth);
        slider->slider.m_nMin = range.m_nMin;
        slider->slider.m_nMax = range.m_nMax;
        slider->slider.m_nPos = range.m_nPos;
        slider->slider.m_bZoomButtons = range.m_bZoomButtons;
        element = std::move(slider);
        break;
    }
    case ri::Progress: {
        const auto& progress = static_cast<const ri::RI_XElementProgressBar&>(source);
        auto bar = std::make_unique<CMFCRibbonProgressBar>(id, progress.m_nWidth, progress.m_nHeight);
        bar->SetRange(progress.m_nMin, progress.m_nMax);
        bar->SetPos(progress.m_nPos, FALSE);
        bar->SetInfiniteMode(progress.m_bInfinite);
        element = std::move(bar);
        break;
    }
    case ri::Separator:
        element = std::make_unique<CMFCRibbonSeparator>(static_cast<const ri::RI_XElementSeparator&>(source).m_bIsHoriz);
        break;
    case ri::Group: element = std::make_unique<CMFCRibbonButtonsGroup>(); break;
    default: return nullptr;
    }
    if (element) ConstructElement(*element, source);
    return element.release();
}

CMFCRibbonPanel* RibbonConstructor::CreatePanel(CMFCRibbonCategory& category, const ri::RI_XPanel& source) const {
    const auto& images = ri::Images(info.m_RibbonBar.m_Images);
    auto icon = source.m_nImageIndex >= 0 ? images.ExtractIcon(source.m_nImageIndex) : nullptr;
    auto* panel = category.AddPanel(source.m_strName, icon);
    if (icon) {
        if (panel) ri::OwnPanelIcon(*panel, icon);
        else ::DestroyIcon(icon);
    }
    return panel;
}

CMFCRibbonCategory* RibbonConstructor::CreateCategory(CMFCRibbonBar& bar, const ri::RI_XCategory& source) const {
    return bar.AddCategory(source.m_strName, source.m_SmallImages.m_ID.m_Value,
                           source.m_LargeImages.m_ID.m_Value, Size(0), Size(1));
}

CMFCRibbonCategory* RibbonConstructor::CreateCategoryContext(CMFCRibbonBar& bar,
        const ri::RI_XContext& context, const ri::RI_XCategory& source) const {
    return impl__AddContextCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_W0IW4AFX_RibbonCategoryColor__IIVCSize__2PEAUCRuntimeClass___Z(
        &bar, source.m_strName, context.m_strText, context.m_ID.m_Value, context.m_Color,
        source.m_SmallImages.m_ID.m_Value, source.m_LargeImages.m_ID.m_Value, Size(0), Size(1), nullptr);
}

rb::MainPanel* RibbonConstructor::CreateCategoryMain(CMFCRibbonBar& bar,
                                                      const ri::RI_XCategoryMain& source) const {
    return static_cast<rb::MainPanel*>(
        impl__AddMainCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonMainPanel__PEB_WIIVCSize__1PEAUCRuntimeClass___Z(
            &bar, source.m_strName, source.m_SmallImages.m_ID.m_Value,
            source.m_LargeImages.m_ID.m_Value, Size(0), Size(1), nullptr));
}

rb::ApplicationButton* RibbonConstructor::CreateApplicationButton(CMFCRibbonBar& bar) const {
    auto* button = new rb::ApplicationButton;
    impl__SetApplicationButton_CMFCRibbonBar__QEAAXPEAVCMFCRibbonApplicationButton__VCSize___Z(
        &bar, button, CSize(45, 45));
    bar.m_bAutoDestroyMainButton = TRUE;
    return button;
}

void RibbonConstructor::ConstructPanel(CMFCRibbonPanel& panel, const ri::RI_XPanel& source) const {
    ri::SetPanel(panel, source);
    impl__SetKeys_CMFCRibbonPanel__QEAAXPEB_W_Z(&panel, source.m_strKeys);
    const auto& launch = source.m_btnLaunch;
    if (launch.m_ID.m_Value) {
        impl__EnableLaunchButton_CMFCRibbonPanel__QEAAXIHPEB_W_Z(
            &panel, launch.m_ID.m_Value, launch.m_nSmallImageIndex, launch.m_strKeys);
        if (auto* button = OpenMfcPanelLaunchButton(&panel)) ConstructElement(*button, launch);
    }
    for (long long i = 0; i < source.m_arElements.m_nSize; ++i) {
        const auto* record = ri::At<ri::RI_XElement>(source.m_arElements, i);
        if (record) panel.Add(CreateElement(*record));
    }
}

void RibbonConstructor::ConstructCategoryMain(CMFCRibbonBar& bar, const ri::RI_XCategoryMain& source) const {
    auto* panel = CreateCategoryMain(bar, source);
    if (!panel) return;
    if (bar.m_pMainCategory)
        ri::SetCategoryImages(*bar.m_pMainCategory, source.m_SmallImages, source.m_LargeImages);
    for (long long i = 0; i < source.m_arElements.m_nSize; ++i) {
        const auto* record = ri::At<ri::RI_XElement>(source.m_arElements, i);
        if (!record) continue;
        auto* item = CreateElement(*record);
        if (!item) continue;
        if (record->m_ElementType == ri::MainPanelButton)
            impl__AddToBottom_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonMainPanelButton___Z(
                panel, static_cast<CMFCRibbonButton*>(item));
        else openmfc::detail::Virtual<53>(impl__Add_CMFCRibbonMainPanel__UEAAXPEAVCMFCRibbonBaseElement___Z)(panel, item);
    }
    if (source.m_bRecentListEnable)
        impl__AddRecentFilesList_CMFCRibbonMainPanel__QEAAXPEB_WH_Z(
            panel, source.m_strRecentListLabel, source.m_nRecentListWidth);
}

void RibbonConstructor::ConstructCategory(CMFCRibbonCategory& category, const ri::RI_XCategory& source) const {
    ri::SetCategoryImages(category, source.m_SmallImages, source.m_LargeImages);
    if (!source.m_strKeys.IsEmpty())
        impl__SetKeys_CMFCRibbonCategory__QEAAXPEB_W_Z(&category, source.m_strKeys);
    for (long long i = 0; i < source.m_arPanels.m_nSize; ++i) {
        const auto* record = ri::At<ri::RI_XPanel>(source.m_arPanels, i);
        if (!record || record->m_ElementType != ri::Panel) continue;
        if (auto* panel = CreatePanel(category, *record)) ConstructPanel(*panel, *record);
    }
    for (long long i = 0; i < source.m_arElements.m_nSize; ++i) {
        const auto* record = ri::At<ri::RI_XElement>(source.m_arElements, i);
        if (record) if (auto* item = CreateElement(*record))
            impl__AddHidden_CMFCRibbonCategory__QEAAXPEAVCMFCRibbonBaseElement___Z(&category, item);
    }
}

void RibbonConstructor::ConstructQATElements(CMFCRibbonBar& bar, const ri::RI_XRibbonBar& source) const {
    CMFCRibbonQuickAccessToolBarDefaultState defaults;
    const auto& items = source.m_QAT.m_arItems;
    auto* rows = static_cast<const ri::RI_XQATItem*>(items.m_pData);
    for (long long i = 0; i < items.m_nSize; ++i) {
        defaults.commands.Add(rows[i].m_ID.m_Value);
        defaults.visible.Add(rows[i].m_bVisible);
    }
    impl__SetQuickAccessDefaultState_CMFCRibbonBar__QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState___Z(
        &bar, defaults);
    bar.SetQuickAccessToolbarOnTop(source.m_QAT.m_bOnTop);
}

void RibbonConstructor::ConstructTabElements(CMFCRibbonBar& bar, const ri::RI_XRibbonBar& source) const {
    auto* group = reinterpret_cast<CMFCRibbonButtonsGroup*>(bar.m_TabElements);
    const auto& items = source.m_TabElements.m_arButtons;
    for (long long i = 0; i < items.m_nSize; ++i) {
        const auto* record = ri::At<ri::RI_XElement>(items, i);
        if (!record) continue;
        auto* element = CreateElement(*record);
        if (!element) continue;
        if (auto* button = dynamic_cast<CMFCRibbonButton*>(element))
            SetIcon(*button, CMFCRibbonBaseElement::RibbonImageSmall, ri::Images(source.m_Images),
                    button->GetImageIndex(FALSE));
        element->SetParentRibbonBar(&bar);
        rs::State(element).bIsTabElement = TRUE;
        impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(group, element);
        bar.AddToTabs(element);
    }
}

void RibbonConstructor::ConstructRibbonBar(CMFCRibbonBar& bar) const {
    const auto& source = info.m_RibbonBar;
    bar.m_bToolTip = source.m_bToolTip;
    bar.m_bToolTipDescr = source.m_bToolTipDescr;
    bar.m_bKeyTips = source.m_bKeyTips;
    impl__EnablePrintPreview_CMFCRibbonBar__QEAAXH_Z(&bar, source.m_bPrintPreview);
    CMFCRibbonFontComboBox::m_bDrawUsingFont = source.m_bDrawUsingFont;
    if (source.m_btnMain) {
        auto* main = bar.m_pMainButton ? bar.m_pMainButton : CreateApplicationButton(bar);
        if (main) ConstructElement(*main, *static_cast<const ri::RI_XElement*>(source.m_btnMain));
    }
    if (source.m_MainCategory)
        ConstructCategoryMain(bar, *static_cast<const ri::RI_XCategoryMain*>(source.m_MainCategory));
    ConstructTabElements(bar, source);
    auto create = [&](const ri::RI_Array& categories, const ri::RI_XContext* context) {
        for (long long i = 0; i < categories.m_nSize; ++i) {
            const auto* record = ri::At<ri::RI_XCategory>(categories, i);
            if (!record || record->m_ElementType != ri::Category) continue;
            auto* category = context ? CreateCategoryContext(bar, *context, *record) : CreateCategory(bar, *record);
            if (category) ConstructCategory(*category, *record);
        }
    };
    create(source.m_arCategories, nullptr);
    for (long long i = 0; i < source.m_arContexts.m_nSize; ++i) {
        const auto* context = ri::At<ri::RI_XContext>(source.m_arContexts, i);
        if (context && context->m_ElementType == ri::Context) create(context->m_arCategories, context);
    }
    ConstructQATElements(bar, source);
}
} // namespace

void ri::Construct(CMFCRibbonBar& bar, const ri::RI_CMFCRibbonInfo& info) {
    RibbonConstructor(info).ConstructRibbonBar(bar);
}

// Symbol: ??0CMFCRibbonConstructor@@QEAA@AEBVCMFCRibbonInfo@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonConstructor__QEAA_AEBVCMFCRibbonInfo___Z(
    void* storage, const ri::RI_CMFCRibbonInfo& info) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::CMFCRibbonConstructor);
    return storage ? new (storage) RibbonConstructor(info) : nullptr;
}

// Symbol: ??1CMFCRibbonConstructor@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonConstructor__UEAA_XZ(RibbonConstructor* self) {
    if (self) self->RibbonConstructor::~RibbonConstructor();
}

// Symbol: ?ConstructRibbonBar@CMFCRibbonConstructor@@UEBAXAEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__ConstructRibbonBar_CMFCRibbonConstructor__UEBAXAEAVCMFCRibbonBar___Z(
    RibbonConstructor const* self, CMFCRibbonBar& bar) {
    if (self) self->RibbonConstructor::ConstructRibbonBar(bar);
}

// Symbol: ?CreateElement@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonBaseElement@@AEBVXElement@CMFCRibbonInfo@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__CreateElement_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, const ri::RI_XElement& source) {
    return self ? self->RibbonConstructor::CreateElement(source) : nullptr;
}

// Symbol: ?CreatePanel@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonPanel@@AEAVCMFCRibbonCategory@@AEBVXPanel@CMFCRibbonInfo@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__CreatePanel_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonPanel__AEAVCMFCRibbonCategory__AEBVXPanel_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonCategory& category, const ri::RI_XPanel& source) {
    return self ? self->RibbonConstructor::CreatePanel(category, source) : nullptr;
}

// Symbol: ?CreateCategory@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonCategory@@AEAVCMFCRibbonBar@@AEBVXCategory@CMFCRibbonInfo@@@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__CreateCategory_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonCategory__AEAVCMFCRibbonBar__AEBVXCategory_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonBar& bar, const ri::RI_XCategory& source) {
    return self ? self->RibbonConstructor::CreateCategory(bar, source) : nullptr;
}

// Symbol: ?CreateCategoryContext@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonCategory@@AEAVCMFCRibbonBar@@AEBVXContext@CMFCRibbonInfo@@AEBVXCategory@5@@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__CreateCategoryContext_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonCategory__AEAVCMFCRibbonBar__AEBVXContext_CMFCRibbonInfo__AEBVXCategory_5__Z(
    RibbonConstructor const* self, CMFCRibbonBar& bar, const ri::RI_XContext& context, const ri::RI_XCategory& source) {
    return self ? self->RibbonConstructor::CreateCategoryContext(bar, context, source) : nullptr;
}

// Symbol: ?CreateCategoryMain@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonMainPanel@@AEAVCMFCRibbonBar@@AEBVXCategoryMain@CMFCRibbonInfo@@@Z
extern "C" rb::MainPanel* MS_ABI impl__CreateCategoryMain_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonMainPanel__AEAVCMFCRibbonBar__AEBVXCategoryMain_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonBar& bar, const ri::RI_XCategoryMain& source) {
    return self ? self->RibbonConstructor::CreateCategoryMain(bar, source) : nullptr;
}

// Symbol: ?CreateApplicationButton@CMFCRibbonConstructor@@MEBAPEAVCMFCRibbonApplicationButton@@AEAVCMFCRibbonBar@@@Z
extern "C" rb::ApplicationButton* MS_ABI impl__CreateApplicationButton_CMFCRibbonConstructor__MEBAPEAVCMFCRibbonApplicationButton__AEAVCMFCRibbonBar___Z(
    RibbonConstructor const* self, CMFCRibbonBar& bar) {
    return self ? self->RibbonConstructor::CreateApplicationButton(bar) : nullptr;
}

// Symbol: ?SetID@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBaseElement@@AEBVXID@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__SetID_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXID_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonBaseElement& element, const ri::RI_XID& source) {
    if (self) self->RibbonConstructor::SetID(element, source);
}

// Symbol: ?SetIcon@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonButton@@W4RibbonImageType@CMFCRibbonBaseElement@@AEBVCMFCToolBarImages@@H@Z
extern "C" void MS_ABI impl__SetIcon_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonButton__W4RibbonImageType_CMFCRibbonBaseElement__AEBVCMFCToolBarImages__H_Z(
    RibbonConstructor const* self, CMFCRibbonButton& button, int type, const CMFCToolBarImages& images, int index) {
    if (self) self->RibbonConstructor::SetIcon(button, type, images, index);
}

// Symbol: ?ConstructBaseElement@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBaseElement@@AEBVXElement@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructBaseElement_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonBaseElement& element, const ri::RI_XElement& source) {
    if (self) self->RibbonConstructor::ConstructBaseElement(element, source);
}

// Symbol: ?ConstructElement@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBaseElement@@AEBVXElement@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructElement_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBaseElement__AEBVXElement_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonBaseElement& element, const ri::RI_XElement& source) {
    if (self) self->RibbonConstructor::ConstructElement(element, source);
}

// Symbol: ?ConstructQATElements@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBar@@AEBVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructQATElements_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXRibbonBar_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonBar& bar, const ri::RI_XRibbonBar& source) {
    if (self) self->RibbonConstructor::ConstructQATElements(bar, source);
}

// Symbol: ?ConstructTabElements@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBar@@AEBVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructTabElements_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXRibbonBar_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonBar& bar, const ri::RI_XRibbonBar& source) {
    if (self) self->RibbonConstructor::ConstructTabElements(bar, source);
}

// Symbol: ?ConstructPanel@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonPanel@@AEBVXPanel@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructPanel_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonPanel__AEBVXPanel_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonPanel& panel, const ri::RI_XPanel& source) {
    if (self) self->RibbonConstructor::ConstructPanel(panel, source);
}

// Symbol: ?ConstructCategory@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonCategory@@AEBVXCategory@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructCategory_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonCategory__AEBVXCategory_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonCategory& category, const ri::RI_XCategory& source) {
    if (self) self->RibbonConstructor::ConstructCategory(category, source);
}

// Symbol: ?ConstructCategoryMain@CMFCRibbonConstructor@@MEBAXAEAVCMFCRibbonBar@@AEBVXCategoryMain@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__ConstructCategoryMain_CMFCRibbonConstructor__MEBAXAEAVCMFCRibbonBar__AEBVXCategoryMain_CMFCRibbonInfo___Z(
    RibbonConstructor const* self, CMFCRibbonBar& bar, const ri::RI_XCategoryMain& source) {
    if (self) self->RibbonConstructor::ConstructCategoryMain(bar, source);
}
