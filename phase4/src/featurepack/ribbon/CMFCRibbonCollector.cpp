// CMFCRibbonCollector maps between the SDK XML records and live ribbon controls.
#define OPENMFC_APPCORE_IMPL

#include "detail/GdicoreSupport.h"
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


extern "C" void MS_ABI impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement*, CString*);
extern "C" CString* MS_ABI impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement*, CString*);

namespace {
// The declaration order follows the native x64 vtable, including overloaded
// virtuals. User overrides are reached through the calls between these methods.
struct RibbonCollector {
    ri::RI_CMFCRibbonInfo& info;
    DWORD flags;
    RibbonCollector(ri::RI_CMFCRibbonInfo& model, DWORD options) : info(model), flags(options) {}
    virtual ~RibbonCollector() = default;
    virtual void CollectRibbonBarRecords(const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target);
    virtual void CollectRibbonBar(const CMFCRibbonBar& bar);
    virtual void CollectElementFields(const CMFCRibbonBaseElement& element, ri::RI_XElement& target);
    virtual ri::RI_XElement* CollectElement(const CMFCRibbonBaseElement& element);
    virtual void GetID(const CMFCRibbonBaseElement& element, ri::RI_XID& target);
    virtual void GetRibbonBarImages(const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target);
    virtual void GetCategoryImagePair(const CMFCRibbonCategory& category, ri::RI_XImage& smallImages, ri::RI_XImage& largeImages);
    virtual void GetCategoryImages(const CMFCRibbonCategory& category, ri::RI_XCategory& target);
    virtual void GetElementImages(const CMFCRibbonBaseElement& element, ri::RI_XImage& target);
    virtual void CollectBaseElement(const CMFCRibbonBaseElement& element, ri::RI_XElement& target, BOOL subItems);
    virtual void CollectQATElements(const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target);
    virtual void CollectPanel(const CMFCRibbonPanel& panel, ri::RI_XPanel& target);
    virtual void CollectCategory(const CMFCRibbonCategory& category, ri::RI_XCategory& target);
    virtual void CollectCategoryMain(const CMFCRibbonBar& bar, ri::RI_XCategoryMain& target);
    virtual void CollectImageInfo(CMFCToolBarImages& images, ri::RI_XImage& target, BOOL collectID);
};
static_assert(sizeof(RibbonCollector) == 0x18);

enum CollectionFlags : DWORD {
    UpdateToolInfo = 0x01,
    CollectIcons = 0x02,
    CollectGroups = 0x04,
    CollectHidden = 0x08,
    CollectImageIDs = 0x10,
};

template<class T>
T& NewChild(ri::RI_Array& array, int type) {
    auto* record = static_cast<T*>(ri::NewRecord(type));
    if (!record) throw std::bad_alloc();
    ri::Append(array, record);
    return *record;
}

int ElementType(const CMFCRibbonBaseElement& element) {
    const auto is = [&](const char* name) { return rs::IsKindOf(&element, name); };
    if (is("CMFCRibbonSeparator")) return ri::Separator;
    if (is("CMFCRibbonProgressBar")) return ri::Progress;
    if (is("CMFCRibbonSlider")) return ri::Slider;
    if (is("CMFCRibbonFontComboBox")) return ri::FontCombo;
    if (is("CMFCRibbonComboBox")) return ri::Combo;
    if (is("CMFCRibbonEdit")) return ri::Edit;
    if (is("CMFCRibbonLabel")) return ri::Label;
    if (is("CMFCRibbonCheckBox")) return ri::Check;
    if (is("CMFCRibbonColorButton")) return ri::Color;
    if (is("CMFCRibbonUndoButton")) return ri::Undo;
    if (is("CMFCRibbonGallery")) return ri::Gallery;
    if (is("CMFCRibbonLinkCtrl")) return ri::Link;
    if (is("CMFCRibbonMainPanelButton")) return ri::MainPanelButton;
    if (is("CMFCRibbonApplicationButton")) return ri::Application;
    if (is("CMFCRibbonLaunchButton")) return ri::Launch;
    if (is("CMFCRibbonButtonsGroup")) return ri::Group;
    return is("CMFCRibbonButton") ? ri::Button : -1;
}

void RibbonCollector::GetID(const CMFCRibbonBaseElement& element, ri::RI_XID& target) {
    auto id = element.GetID();
    if ((!id || id == UINT(-1)) && rs::IsKindOf(&element, "CMFCRibbonContextCaption"))
        id = static_cast<const rb::ContextCaption&>(element).id;
    target.m_Value = id == UINT(-1) ? 0 : id;
}

void RibbonCollector::CollectBaseElement(const CMFCRibbonBaseElement& element,
                                         ri::RI_XElement& target, BOOL subItems) {
    GetID(element, target.m_ID);
    target.m_strText = element.GetText();
    if (flags & UpdateToolInfo)
        openmfc::detail::Virtual<109>(impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ)(const_cast<CMFCRibbonBaseElement*>(&element));
    alignas(CString) BYTE buffer[sizeof(CString)];
    auto* tooltip = openmfc::detail::Virtual<50>(impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ)(
        &element, reinterpret_cast<CString*>(buffer));
    target.m_strToolTip = *tooltip;
    tooltip->~CString();
    auto* description = openmfc::detail::Virtual<51>(impl__GetDescription_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ)(
        &element, reinterpret_cast<CString*>(buffer));
    target.m_strDescription = *description;
    description->~CString();
    const auto* state = rs::Find(&element);
    if (!state) return;
    target.m_strKeys = element.m_strKeys;
    target.m_strMenuKeys = element.m_strMenuKeys;
    target.m_bIsAlwaysLarge = state->bIsAlwaysLarge;
    target.m_bIsOnPaletteTop = state->bIsOnPaletteTop;
    if (subItems && target.m_ElementType >= ri::Button && target.m_ElementType <= ri::FontCombo) {
        auto& children = static_cast<ri::RI_XElementButton&>(target).m_arSubItems;
        for (auto* child : rs::Items(&element)) {
            if (child && child != &element) ri::Append(children, CollectElement(*child));
        }
    }
}

void CollectGallery(const CMFCRibbonGallery& gallery, ri::RI_XElementButtonGallery& target) {
    target.m_bIsButtonMode = gallery.buttonMode;
    target.m_bEnableMenuResize = gallery.enableMenuResize;
    target.m_bMenuResizeVertical = gallery.menuResizeVertical;
    target.m_nIconsInRow = gallery.iconsPerRow;
    const auto size = gallery.IconSize();
    target.m_sizeIcon_cx = size.cx;
    target.m_sizeIcon_cy = size.cy;
    const auto count = (std::min)(gallery.groupNames.GetCount(), gallery.groupStarts.GetCount());
    for (INT_PTR i = 0; i < count; ++i) {
        const int end = i + 1 == count ? gallery.icons : gallery.groupStarts[i + 1];
        ri::AddGalleryGroup(target, gallery.groupNames[i], end - gallery.groupStarts[i]);
    }
    if (target.m_ElementType != ri::Color) return;
    auto& out = static_cast<ri::RI_XElementButtonColor&>(target);
    const auto& color = static_cast<const CMFCRibbonColorButton&>(gallery);
    out.m_clrColor = color.color;
    out.m_bSimpleButtonLook = color.simple;
    out.m_clrAutomaticBtnColor = color.automatic;
    out.m_bAutomaticBtnOnTop = color.automaticOnTop;
    out.m_bAutomaticBtnBorder = color.automaticBorder;
    if (color.hasAutomatic) {
        out.m_strAutomaticBtnLabel = color.automaticLabel;
        out.m_strAutomaticBtnToolTip = color.automaticTip;
    }
    if (color.hasOther) {
        out.m_strOtherBtnLabel = color.otherLabel;
        out.m_strOtherBtnToolTip = color.otherTip;
    }
}

void RibbonCollector::CollectElementFields(const CMFCRibbonBaseElement& element, ri::RI_XElement& target) {
    CollectBaseElement(element, target, TRUE);
    if (target.m_ElementType >= ri::Button && target.m_ElementType <= ri::Label) {
        const auto& button = static_cast<const CMFCRibbonButton&>(element);
        auto& model = static_cast<ri::RI_XElementButton&>(target);
        model.m_nSmallImageIndex = button.GetImageIndex(FALSE);
        model.m_nLargeImageIndex = button.GetImageIndex(TRUE);
        ri::GetButtonFlags(button, model);
    }
    switch (target.m_ElementType) {
    case ri::Application:
        GetElementImages(element, static_cast<ri::RI_XElementButtonApplication&>(target).m_Image);
        break;
    case ri::Color:
    case ri::Gallery:
    case ri::Undo: {
        auto& model = static_cast<ri::RI_XElementButtonGallery&>(target);
        CollectGallery(static_cast<const CMFCRibbonGallery&>(element), model);
        GetElementImages(element, model.m_Images);
        break;
    }
    case ri::Link:
        static_cast<ri::RI_XElementButtonLinkCtrl&>(target).m_strLink =
            static_cast<const CMFCRibbonLinkCtrl&>(element).link;
        break;
    case ri::Edit:
        ri::GetEdit(static_cast<const CMFCRibbonEdit&>(element), static_cast<ri::RI_XElementEdit&>(target));
        break;
    case ri::Combo:
    case ri::FontCombo: {
        const auto& source = static_cast<const CMFCRibbonComboBox&>(element);
        auto& model = static_cast<ri::RI_XElementComboBox&>(target);
        model.m_nWidth = source.m_editWidth;
        model.m_bHasEditBox = source.m_hasEditBox;
        model.m_bResizeDropDownList = source.m_resizeDropDownList;
        model.m_strValue = source.m_editText;
        static_cast<ri::RI_XElementEdit&>(model).m_strValue = model.m_strValue;
        if (target.m_ElementType == ri::FontCombo) {
            const auto& font = static_cast<const CMFCRibbonFontComboBox&>(element);
            auto& out = static_cast<ri::RI_XElementFontComboBox&>(target);
            out.m_nFontType = font.m_fontTypes;
            out.m_nCharSet = font.m_charSet;
            out.m_nPitchAndFamily = font.m_pitchAndFamily;
        } else {
            for (int i = 0; i < source.GetCount(); ++i)
                ri::AddString(model.m_arItems, CString(source.GetItem(i)));
        }
        break;
    }
    case ri::Progress: {
        const auto& bar = static_cast<const CMFCRibbonProgressBar&>(element);
        auto& model = static_cast<ri::RI_XElementProgressBar&>(target);
        model.m_nWidth = bar.m_nWidth;
        model.m_nHeight = bar.m_nHeight;
        model.m_nMin = bar.m_nMin;
        model.m_nMax = bar.m_nMax;
        model.m_nPos = bar.m_nPos;
        model.m_bInfinite = bar.m_bInfiniteMode;
        break;
    }
    case ri::Slider: {
        const auto& slider = static_cast<const CMFCRibbonSlider&>(element).slider;
        auto& model = static_cast<ri::RI_XElementSlider&>(target);
        model.m_nWidth = slider.m_nWidth;
        model.m_nMin = slider.m_nMin;
        model.m_nMax = slider.m_nMax;
        model.m_nPos = slider.m_nPos;
        model.m_bZoomButtons = slider.m_bZoomButtons;
        break;
    }
    case ri::Separator:
        static_cast<ri::RI_XElementSeparator&>(target).m_bIsHoriz =
            static_cast<const CMFCRibbonSeparator&>(element).m_bIsHoriz;
        break;
    case ri::Group: {
        auto& group = static_cast<ri::RI_XElementGroup&>(target);
        for (auto* child : rs::Items(&element)) if (child) ri::Append(group.m_arButtons, CollectElement(*child));
        GetElementImages(element, group.m_Images);
        break;
    }
    }
}

ri::RI_XElement* RibbonCollector::CollectElement(const CMFCRibbonBaseElement& element) {
    const int type = ElementType(element);
    if (type < 0) return nullptr;
    std::unique_ptr<ri::RI_XElement, decltype(&ri::DestroyRecord)> record(
        static_cast<ri::RI_XElement*>(ri::NewRecord(type)), &ri::DestroyRecord);
    if (record) CollectElementFields(element, *record);
    return record.release();
}

void RibbonCollector::CollectPanel(const CMFCRibbonPanel& panel, ri::RI_XPanel& target) {
    target.m_strName = panel.GetName();
    ri::GetPanel(panel, target);
    if (auto* launch = OpenMfcPanelLaunchButton(&panel)) CollectElementFields(*launch, target.m_btnLaunch);
    for (int i = 0; i < panel.GetCount(); ++i) {
        auto* item = panel.GetElement(i);
        ri::Append(target.m_arElements, item ? CollectElement(*item) : ri::NewRecord(ri::Separator));
    }
}

void RibbonCollector::CollectCategory(const CMFCRibbonCategory& category, ri::RI_XCategory& target) {
    target.m_strName = category.GetName();
    if (auto* tab = rb::Tab(&category))
        target.m_strKeys = tab->m_strKeys;
    for (int i = 0; i < category.GetPanelCount(); ++i) {
        if (auto* panel = category.GetPanel(i))
            CollectPanel(*panel, NewChild<ri::RI_XPanel>(target.m_arPanels, ri::Panel));
    }
    if (flags & CollectHidden) {
        std::vector<CMFCRibbonBaseElement*> hidden;
        ri::GetHidden(category, hidden);
        for (auto* item : hidden) if (item) ri::Append(target.m_arElements, CollectElement(*item));
    }
    GetCategoryImages(category, target);
}

void RibbonCollector::CollectCategoryMain(const CMFCRibbonBar& bar, ri::RI_XCategoryMain& target) {
    auto* category = bar.m_pMainCategory;
    if (!category) return;
    target.m_strName = category->GetName();
    GetCategoryImagePair(*category, target.m_SmallImages, target.m_LargeImages);
    auto* main = dynamic_cast<rb::MainPanel*>(category->GetPanel(0));
    if (!main) return;
    for (int i = 0; i < main->GetCount(); ++i) {
        auto* item = main->GetElement(i);
        if (item && item != main->right) ri::Append(target.m_arElements, CollectElement(*item));
    }
    if (main->right && rs::IsKindOf(main->right, "CMFCRibbonRecentFilesList")) {
        target.m_bRecentListEnable = TRUE;
        target.m_strRecentListLabel = main->right->GetText();
        target.m_nRecentListWidth = main->rightWidth;
    }
}

void RibbonCollector::CollectQATElements(const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target) {
    const auto& defaults = *reinterpret_cast<const CMFCRibbonQuickAccessToolBarDefaultState*>(bar.m_QAToolbar + 0x670);
    for (INT_PTR i = 0; i < defaults.commands.GetCount(); ++i) {
        if (defaults.commands[i]) ri::AddCommand(target.m_QAT, defaults.commands[i], defaults.visible[i]);
    }
    target.m_QAT.m_bOnTop = bar.m_bQuickAccessToolbarOnTop;
}

void RibbonCollector::CollectRibbonBar(const CMFCRibbonBar& bar) {
    CollectRibbonBarRecords(bar, info.m_RibbonBar);
}

void RibbonCollector::CollectRibbonBarRecords(const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target) {
    target.m_bToolTip = bar.m_bToolTip;
    target.m_bToolTipDescr = bar.m_bToolTipDescr;
    target.m_bKeyTips = bar.m_bKeyTips;
    target.m_bPrintPreview = bar.m_bIsPrintPreview;
    target.m_bDrawUsingFont = CMFCRibbonFontComboBox::m_bDrawUsingFont;
    if (bar.m_pMainButton) target.m_btnMain = CollectElement(*bar.m_pMainButton);
    if (bar.m_pMainCategory) {
        target.m_MainCategory = ri::NewRecord(ri::MainCategory);
        if (target.m_MainCategory)
            CollectCategoryMain(bar, *static_cast<ri::RI_XCategoryMain*>(target.m_MainCategory));
    }
    const auto& state = openmfc::ribbon_state::RibbonBarStates()[&bar];
    for (auto* item : state.tabs) {
        if (item && !rs::IsKindOf(item, "CMFCRibbonCaptionButton"))
            ri::Append(target.m_TabElements.m_arButtons, CollectElement(*item));
    }
    CollectQATElements(bar, target);
    std::unordered_map<UINT, ri::RI_XContext*> contexts;
    for (auto* category : state.categories) {
        if (!category || category == bar.m_pPrintPreviewCategory) continue;
        auto& context = OpenMfcCategoryContext(category);
        ri::RI_Array* destination = &target.m_arCategories;
        if (context.id) {
            auto*& group = contexts[context.id];
            if (!group) {
                group = &NewChild<ri::RI_XContext>(target.m_arContexts, ri::Context);
                group->m_ID.m_Value = context.id;
                group->m_Color = context.color;
                if (auto* caption = rb::Caption(&bar, context.id)) group->m_strText = caption->GetText();
            }
            destination = &group->m_arCategories;
        }
        CollectCategory(*category, NewChild<ri::RI_XCategory>(*destination, ri::Category));
    }
    GetRibbonBarImages(bar, target);
}

void RibbonCollector::CollectImageInfo(CMFCToolBarImages& images, ri::RI_XImage& target, BOOL collectID) {
    if (&images != &ri::Images(target)) images.CopyTo(ri::Images(target));
    if (!collectID) return;
    if (const UINT id = images.SingleResourceID()) target.m_ID.m_Value = id;
}

void RibbonCollector::GetElementImages(const CMFCRibbonBaseElement& element, ri::RI_XImage& target) {
    auto* item = const_cast<CMFCRibbonBaseElement*>(&element);
    if (auto* button = dynamic_cast<rb::ApplicationButton*>(item))
        CollectImageInfo(button->image, target, flags & CollectImageIDs);
    else if (auto* gallery = dynamic_cast<CMFCRibbonGallery*>(item))
        CollectImageInfo(gallery->paletteImages, target, flags & CollectImageIDs);
    else if (auto* group = dynamic_cast<CMFCRibbonButtonsGroup*>(item); group && group->m_Images.GetCount() > 0)
        CollectImageInfo(group->m_Images, target, flags & CollectImageIDs);
}

void RibbonCollector::GetCategoryImagePair(const CMFCRibbonCategory& category,
                                            ri::RI_XImage& smallImages, ri::RI_XImage& largeImages) {
    for (int i = 0; i < 2; ++i) {
        auto& model = i ? largeImages : smallImages;
        const auto size = category.GetImageSize(i);
        auto& images = ri::Images(model);
        images.SetImageSize({size.cx, size.cy}, FALSE);
        if (auto list = ri::ImageList(category, i)) {
            const auto count = ::ImageList_GetImageCount(list);
            for (int index = 0; index < count; ++index) {
                if (auto icon = ::ImageList_GetIcon(list, index, ILD_TRANSPARENT)) {
                    images.AddIcon(icon, TRUE);
                    ::DestroyIcon(icon);
                }
            }
        }
        if (flags & CollectImageIDs) model.m_ID.m_Value = ri::ImageResource(category, i);
    }
}

void RibbonCollector::GetCategoryImages(const CMFCRibbonCategory& category, ri::RI_XCategory& target) {
    GetCategoryImagePair(category, target.m_SmallImages, target.m_LargeImages);
    if (!(flags & CollectGroups)) return;
    auto& images = ri::Images(target.m_SmallImages);
    for (long long i = 0; i < target.m_arPanels.m_nSize; ++i) {
        auto* panel = ri::At<ri::RI_XPanel>(target.m_arPanels, i);
        if (!panel) continue;
        for (long long j = 0; j < panel->m_arElements.m_nSize; ++j) {
            auto* item = ri::At<ri::RI_XElement>(panel->m_arElements, j);
            if (!item || item->m_ElementType != ri::Group) continue;
            auto& group = static_cast<ri::RI_XElementGroup&>(*item);
            const auto& strip = ri::Images(group.m_Images);
            for (long long k = 0; k < group.m_arButtons.m_nSize; ++k) {
                auto* button = ri::At<ri::RI_XElementButton>(group.m_arButtons, k);
                if (!button || button->m_ElementType > ri::FontCombo) continue;
                auto& index = button->m_nSmallImageIndex;
                if (index >= 0 && index < strip.GetCount()) index = images.AddImage(strip, index);
            }
        }
    }
}

void RibbonCollector::GetRibbonBarImages(const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target) {
    if (!(flags & CollectIcons)) return;
    auto& images = ri::Images(target.m_Images);
    images.SetImageSize({info.m_sizeImage[0].cx, info.m_sizeImage[0].cy}, FALSE);
    auto& state = openmfc::ribbon_state::RibbonBarStates()[&bar];
    long long tabIndex = 0;
    for (auto* item : state.tabs) {
        if (!item || rs::IsKindOf(item, "CMFCRibbonCaptionButton") || ElementType(*item) < 0) continue;
        auto* record = ri::At<ri::RI_XElementButton>(target.m_TabElements.m_arButtons, tabIndex++);
        auto* button = dynamic_cast<CMFCRibbonButton*>(item);
        if (button && record && record->m_ElementType <= ri::FontCombo)
            if (auto icon = button->GetIcon(FALSE)) record->m_nSmallImageIndex = images.AddIcon(icon, TRUE);
    }
    std::unordered_map<UINT, long long> positions;
    for (auto* category : state.categories) {
        if (!category || category == bar.m_pPrintPreviewCategory) continue;
        const UINT id = OpenMfcCategoryContext(category).id;
        auto* source = &target.m_arCategories;
        if (id) {
            for (long long i = 0; i < target.m_arContexts.m_nSize; ++i) {
                auto* context = ri::At<ri::RI_XContext>(target.m_arContexts, i);
                if (context && context->m_ID.m_Value == id) source = &context->m_arCategories;
            }
        }
        auto* model = ri::At<ri::RI_XCategory>(*source, positions[id]++);
        if (!model) continue;
        for (int i = 0; i < category->GetPanelCount(); ++i) {
            auto* panel = category->GetPanel(i);
            auto* record = ri::At<ri::RI_XPanel>(model->m_arPanels, i);
            if (panel && record)
                if (auto icon = ri::PanelIcon(*panel)) record->m_nImageIndex = images.AddIcon(icon, TRUE);
        }
    }
}
} // namespace

void ri::Collect(const CMFCRibbonBar& bar, ri::RI_CMFCRibbonInfo& info, DWORD flags) {
    RibbonCollector(info, flags).CollectRibbonBar(bar);
}

// Symbol: ??0CMFCRibbonCollector@@QEAA@AEAVCMFCRibbonInfo@@K@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCollector__QEAA_AEAVCMFCRibbonInfo__K_Z(
    void* storage, ri::RI_CMFCRibbonInfo& info, DWORD flags) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::CMFCRibbonCollector);
    return storage ? new (storage) RibbonCollector(info, flags) : nullptr;
}

// Symbol: ??1CMFCRibbonCollector@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCollector__UEAA_XZ(RibbonCollector* self) {
    if (self) self->RibbonCollector::~RibbonCollector();
}

// Symbol: ?CollectRibbonBar@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBar@@AEAVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectRibbonBar_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target) {
    if (self) self->RibbonCollector::CollectRibbonBarRecords(bar, target);
}

// Symbol: ?CollectRibbonBar@CMFCRibbonCollector@@UEAAXAEBVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__CollectRibbonBar_CMFCRibbonCollector__UEAAXAEBVCMFCRibbonBar___Z(
    RibbonCollector* self, const CMFCRibbonBar& bar) {
    if (self) self->RibbonCollector::CollectRibbonBar(bar);
}

// Symbol: ?CollectElement@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBaseElement@@AEAVXElement@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectElement_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXElement_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonBaseElement& element, ri::RI_XElement& target) {
    if (self) self->RibbonCollector::CollectElementFields(element, target);
}

// Symbol: ?CollectElement@CMFCRibbonCollector@@MEAAPEAVXElement@CMFCRibbonInfo@@AEBVCMFCRibbonBaseElement@@@Z
extern "C" ri::RI_XElement* MS_ABI impl__CollectElement_CMFCRibbonCollector__MEAAPEAVXElement_CMFCRibbonInfo__AEBVCMFCRibbonBaseElement___Z(
    RibbonCollector* self, const CMFCRibbonBaseElement& element) {
    return self ? self->RibbonCollector::CollectElement(element) : nullptr;
}

// Symbol: ?GetID@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBaseElement@@AEAVXID@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__GetID_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXID_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonBaseElement& element, ri::RI_XID& target) {
    if (self) self->RibbonCollector::GetID(element, target);
}

// Symbol: ?GetRibbonBarImages@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBar@@AEAVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__GetRibbonBarImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target) {
    if (self) self->RibbonCollector::GetRibbonBarImages(bar, target);
}

// Symbol: ?GetCategoryImages@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonCategory@@AEAVXImage@CMFCRibbonInfo@@1@Z
extern "C" void MS_ABI impl__GetCategoryImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXImage_CMFCRibbonInfo__1_Z(
    RibbonCollector* self, const CMFCRibbonCategory& category, ri::RI_XImage& smallImages, ri::RI_XImage& largeImages) {
    if (self) self->RibbonCollector::GetCategoryImagePair(category, smallImages, largeImages);
}

// Symbol: ?GetCategoryImages@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonCategory@@AEAVXCategory@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__GetCategoryImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXCategory_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonCategory& category, ri::RI_XCategory& target) {
    if (self) self->RibbonCollector::GetCategoryImages(category, target);
}

// Symbol: ?GetElementImages@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBaseElement@@AEAVXImage@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__GetElementImages_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXImage_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonBaseElement& element, ri::RI_XImage& target) {
    if (self) self->RibbonCollector::GetElementImages(element, target);
}

// Symbol: ?CollectBaseElement@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBaseElement@@AEAVXElement@CMFCRibbonInfo@@H@Z
extern "C" void MS_ABI impl__CollectBaseElement_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBaseElement__AEAVXElement_CMFCRibbonInfo__H_Z(
    RibbonCollector* self, const CMFCRibbonBaseElement& element, ri::RI_XElement& target, BOOL subItems) {
    if (self) self->RibbonCollector::CollectBaseElement(element, target, subItems);
}

// Symbol: ?CollectQATElements@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBar@@AEAVXRibbonBar@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectQATElements_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXRibbonBar_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonBar& bar, ri::RI_XRibbonBar& target) {
    if (self) self->RibbonCollector::CollectQATElements(bar, target);
}

// Symbol: ?CollectPanel@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonPanel@@AEAVXPanel@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectPanel_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonPanel__AEAVXPanel_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonPanel& panel, ri::RI_XPanel& target) {
    if (self) self->RibbonCollector::CollectPanel(panel, target);
}

// Symbol: ?CollectCategory@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonCategory@@AEAVXCategory@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectCategory_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonCategory__AEAVXCategory_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonCategory& category, ri::RI_XCategory& target) {
    if (self) self->RibbonCollector::CollectCategory(category, target);
}

// Symbol: ?CollectCategoryMain@CMFCRibbonCollector@@MEAAXAEBVCMFCRibbonBar@@AEAVXCategoryMain@CMFCRibbonInfo@@@Z
extern "C" void MS_ABI impl__CollectCategoryMain_CMFCRibbonCollector__MEAAXAEBVCMFCRibbonBar__AEAVXCategoryMain_CMFCRibbonInfo___Z(
    RibbonCollector* self, const CMFCRibbonBar& bar, ri::RI_XCategoryMain& target) {
    if (self) self->RibbonCollector::CollectCategoryMain(bar, target);
}

// Symbol: ?CollectImageInfo@CMFCRibbonCollector@@MEAAXAEAVCMFCToolBarImages@@AEAVXImage@CMFCRibbonInfo@@H@Z
extern "C" void MS_ABI impl__CollectImageInfo_CMFCRibbonCollector__MEAAXAEAVCMFCToolBarImages__AEAVXImage_CMFCRibbonInfo__H_Z(
    RibbonCollector* self, CMFCToolBarImages& images, ri::RI_XImage& target, BOOL collectID) {
    if (self) self->RibbonCollector::CollectImageInfo(images, target, collectID);
}
