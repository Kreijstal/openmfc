// CMFCToolBarButton — OpenMFC implementation.
// Sources: cbarcore.cpp, global_cmfctoolbarbutton_msvtbl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CSharedFileSupport.h"
#include "detail/CMFCToolBarButtonSupport.h"
#include "detail/MfccoreSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <iterator>

#include <memory>
#include <string>
#include "detail/VirtualCall.h"
#include "ToolBarGlobals.h"

extern "C" BOOL MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* self);
extern "C" void MS_ABI impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CFrameWnd* pThis, unsigned int nID, CString* rMessage);
extern "C" int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(unsigned int nID, wchar_t* lpszBuf, unsigned int nMaxBuf);
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" void* MS_ABI impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(const void* pThis, UINT uiCmdId);
extern "C" openmfc::detail::ButtonIndexMap impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A;
extern "C" std::int32_t impl__m_bWrapText_CMFCToolBarButton__2HA;
extern "C" std::uint16_t impl__m_cFormat_CMFCToolBarButton__2GA;

using openmfc::detail::toolbar::Global;

namespace {
void* FindUserTool(UINT command) {
    void* const manager = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
    return manager ? impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(manager, command) : nullptr;
}

int DefaultImage(UINT id) {
    return impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Lookup(id);
}

// The tooltip of a command follows the first line of its string resource.
bool TooltipFromResource(UINT id, CString& text) {
    wchar_t buffer[256];
    if (!id || !impl__AfxLoadString__YAHIPEA_WI_Z(id, buffer, static_cast<UINT>(std::size(buffer)))) return false;
    const wchar_t* tip = std::wcschr(buffer, L'\n');
    if (!tip) return false;
    std::wstring label(tip + 1);
    text = label.substr(0, label.find(L'\n')).c_str();
    return true;
}

CMFCToolBar* AsToolBar(CWnd* window) {
    return window && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
        window, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ()) ? static_cast<CMFCToolBar*>(window) : nullptr;
}

constexpr UINT kTbbsSeparator = TBSTYLE_SEP;
constexpr UINT kTbbsChecked = UINT(TBSTATE_CHECKED) << 16;
constexpr UINT kTbbsPressed = UINT(TBSTATE_PRESSED) << 16;
constexpr UINT kTbbsDisabled = UINT(TBSTATE_ENABLED) << 16;   // set for disabled buttons

// The next visible button before (step -1) or after (step 1) a button of its toolbar.
struct ButtonNeighbor {
    bool inToolBar = false;
    const CMFCToolBarButton* button = nullptr;
};
ButtonNeighbor FindNeighbor(const CMFCToolBarButton& button, int step) {
    ButtonNeighbor result;
    const auto* toolbar = AsToolBar(button.m_pWndParent);
    if (!toolbar) return result;
    const int count = toolbar->GetCount();
    for (int i = 0; i < count; ++i) {
        if (toolbar->GetButton(i) != &button) continue;
        result.inToolBar = true;
        for (int other = i + step; other >= 0 && other < count && !result.button; other += step) {
            const auto* candidate = toolbar->GetButton(other);
            if (candidate->IsVisible()) result.button = candidate;
        }
        break;
    }
    return result;
}
} // namespace

// Symbol: ?m_strClipboardFormatName@CMFCToolBarButton@@2V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@A
extern "C" CString MS_ABI impl__m_strClipboardFormatName_CMFCToolBarButton__2V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A = {};

// Symbol: ?SetClipboardFormatName@CMFCToolBarButton@@SAXPEB_W@Z
void CMFCToolBarButton::SetClipboardFormatName(const wchar_t* lpszName) {
    if (!lpszName || impl__m_cFormat_CMFCToolBarButton__2GA) AfxThrowInvalidArgException();
    m_strClipboardFormatName = lpszName;
    impl__m_strClipboardFormatName_CMFCToolBarButton__2V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A = lpszName;
}
CString CMFCToolBarButton::m_strClipboardFormatName;
BOOL CMFCToolBarButton::m_bWrapText = TRUE;
BOOL CMFCToolBarButton::m_bUpdateImages = TRUE;
// ---- named exports: real bodies (flip the weak null stubs to real behavior) ----
void CMFCToolBarButton::Serialize(CArchive& archive) {
    openmfc::detail::cmfctoolbarbutton::tbb_Serialize(this, &archive);
}
// Symbol: ?Serialize@CMFCToolBarButton@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarButton__UEAAXAEAVCArchive___Z(void* pThis, CArchive* ar) {
    if (pThis && ar) static_cast<CMFCToolBarButton*>(pThis)->CMFCToolBarButton::Serialize(*ar);
}
// The place and the state on the toolbar are not part of a copy.
void CMFCToolBarButton::CopyFrom(const CMFCToolBarButton& source) {
    m_nID = source.m_nID;
    m_nStyle = source.m_nStyle;
    m_dwdItemData = source.m_dwdItemData;
    m_strText = source.m_strText;
    m_strTextCustom = source.m_strTextCustom;
    m_bUserButton = source.m_bUserButton;
    (m_bUserButton ? m_iUserImage : m_iImage) = source.GetImage();
    m_bText = source.m_bText;
    m_bImage = source.m_bImage;
    m_bWrap = source.m_bWrap;
    m_bLocked = source.m_bLocked;
    m_bVisible = source.m_bVisible;
}

// Symbol: ?CopyFrom@CMFCToolBarButton@@UEAAXAEBV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(void* pThis, const CMFCToolBarButton* src) {
    if (pThis && src) static_cast<CMFCToolBarButton*>(pThis)->CMFCToolBarButton::CopyFrom(*src);
}
// Symbol: ?CompareWith@CMFCToolBarButton@@UEBAHAEBV1@@Z
extern "C" int MS_ABI impl__CompareWith_CMFCToolBarButton__UEBAHAEBV1__Z(
    const CMFCToolBarButton* button, const CMFCToolBarButton* other) {
    return button && other && button->CMFCToolBarButton::CompareWith(*other);
}

extern "C" void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
extern "C" int MS_ABI impl__GetCmdImage_CCommandManager__QEBAHIH_Z(const void*, UINT, BOOL);
extern "C" void MS_ABI impl__SetCmdImage_CCommandManager__QEAAXIHH_Z(void*, UINT, int, BOOL);
extern "C" BOOL impl__m_bUpdateImages_CMFCToolBarButton__2HA;

void CMFCToolBarButton::SetImage(int image) {
    if (m_nStyle & kTbbsSeparator) {
        m_iImage = image; // A separator stores its width here.
        return;
    }
    if (m_bUserButton) m_iUserImage = image;
    else m_iImage = image;
    if (!m_bLocked && m_nID) {
        auto* commands = impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
        if (image == -1) {
            m_iImage = impl__GetCmdImage_CCommandManager__QEBAHIH_Z(commands, m_nID, FALSE);
            m_iUserImage = impl__GetCmdImage_CCommandManager__QEBAHIH_Z(commands, m_nID, TRUE);
            if (m_iImage == -1) m_bUserButton = !m_bUserButton;
        } else if (impl__m_bUpdateImages_CMFCToolBarButton__2HA || m_bUserButton) {
            impl__SetCmdImage_CCommandManager__QEAAXIHH_Z(commands, m_nID, image, m_bUserButton);
        }
    }
    if (GetImage() < 0) {
        m_bText = TRUE;
        m_bImage = FALSE;
    }
}
// Symbol: ?SetImage@CMFCToolBarButton@@UEAAXH@Z
extern "C" void MS_ABI impl__SetImage_CMFCToolBarButton__UEAAXH_Z(void* pThis, int iImage) {
    static_cast<CMFCToolBarButton*>(pThis)->CMFCToolBarButton::SetImage(iImage);
}

// Symbol: ?ResetImageToDefault@CMFCToolBarButton@@UEAAXXZ
extern "C" void MS_ABI impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ(void* pThis) {
    auto* p = static_cast<CMFCToolBarButton*>(pThis);
    if (p->m_bUserButton || static_cast<int>(p->m_nID) <= 0) return;
    if (FindUserTool(p->m_nID) != nullptr) return;
    const BOOL bWasImage = p->m_bImage;
    const int iImage = DefaultImage(p->m_nID);
    if (iImage >= 0) {
        p->SetImage(iImage);
        return;
    }
    if (!bWasImage) return;
    p->m_bText = TRUE;
    p->m_bImage = FALSE;
    if (p->m_strText.IsEmpty()) {
        CString strText;
        if (TooltipFromResource(p->m_nID, strText)) p->m_strText = strText;
    }
}

// Symbol: ?m_lstProtectedCommands@CMFCToolBarButton@@1V?$CList@II@@A
extern "C" CList<UINT, UINT> impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A;
CList<UINT, UINT> impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A(10);
static_assert(sizeof(CList<UINT, UINT>) == 0x38, "retail CList<UINT,UINT> is 56 bytes");

// The OLE archive stores a runtime class followed by the button's Serialize data.
CMFCToolBarButton* CMFCToolBarButton::CreateFromOleData(COleDataObject* pDataObject) {
    if (!pDataObject) AfxThrowInvalidArgException();
    const CLIPFORMAT format = GetClipboardFormat();
    if (!pDataObject->IsDataAvailable(format)) AfxThrowInvalidArgException();

    try {
        std::unique_ptr<CFile> file(pDataObject->GetFileData(format));
        if (!file) return nullptr;

        CArchive archive(file.get(), CArchive::load | CArchive::bNoFlushOnDelete);
        CRuntimeClass* type = archive.ReadClass(RUNTIME_CLASS(CMFCToolBarButton));
        std::unique_ptr<CMFCToolBarButton> button(static_cast<CMFCToolBarButton*>(type->CreateObject()));
        if (!button) return nullptr;

        button->Serialize(archive);
        archive.Close();
        return button.release();
    } catch (CException* error) {
        error->Delete();
        return nullptr;
    } catch (const std::bad_alloc&) {
        return nullptr;
    }
}

// Symbol: ?CreateFromOleData@CMFCToolBarButton@@SAPEAV1@PEAVCOleDataObject@@@Z
extern "C" CMFCToolBarButton* MS_ABI impl__CreateFromOleData_CMFCToolBarButton__SAPEAV1_PEAVCOleDataObject___Z(
    COleDataObject* dataObject) {
    return CMFCToolBarButton::CreateFromOleData(dataObject);
}

// Symbol: ?ExportToMenuButton@CMFCToolBarButton@@UEBAHAEAVCMFCToolBarMenuButton@@@Z
extern "C" BOOL MS_ABI impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z(
    const void* pThis, CMFCToolBarMenuButton* pMenuButton) {
    if (!pMenuButton) return FALSE;
    if (pMenuButton->m_strText.IsEmpty()) {
        const auto* button = static_cast<const CMFCToolBarButton*>(pThis);
        TooltipFromResource(button->m_nID, pMenuButton->m_strText);
    }
    return TRUE;
}

extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" std::int32_t impl__m_bAltCustomizeMode_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__DrawToolIcon_CUserTool__QEAAXPEAVCDC__AEBVCRect___Z(void*, CDC*, const CRect*);

namespace {
constexpr UINT kPaintChecked = UINT(TBSTATE_CHECKED) << 16;
constexpr UINT kPaintPressed = UINT(TBSTATE_PRESSED) << 16;
constexpr UINT kPaintDisabled = UINT(TBSTATE_ENABLED) << 16;
constexpr UINT kPaintIndeterminate = UINT(TBSTATE_INDETERMINATE) << 16;

CMFCVisualManager::AFX_BUTTON_STATE ToolbarPaintState(const CMFCToolBarButton& button, BOOL hot, BOOL customize) {
    if (!customize) {
        if (hot) return CMFCVisualManager::ButtonsIsHighlighted;
        if (button.m_nStyle & (kPaintChecked | kPaintPressed)) return CMFCVisualManager::ButtonsIsPressed;
    }
    return CMFCVisualManager::ButtonsIsRegular;
}

struct ToolbarLabel {
    std::wstring text;
    size_t mnemonic = std::wstring::npos;
};

// The text without the marks of mnemonics.
ToolbarLabel ParseToolbarLabel(const CMFCToolBarButton& button) {
    ToolbarLabel label;
    const auto* text = static_cast<const wchar_t*>(button.m_strText);
    for (size_t i = 0; text && text[i]; ++i) {
        if (text[i] == L'&') {
            if (!text[++i]) break;
            if (text[i] != L'&' && label.mnemonic == std::wstring::npos) label.mnemonic = label.text.size();
        }
        label.text.push_back(text[i]);
    }
    return label;
}

SIZE ToolbarTextExtent(HDC dc, const std::wstring& label) {
    SIZE size{};
    if (dc && !label.empty())
        ::GetTextExtentPoint32W(dc, label.data(), static_cast<int>(label.size()), &size);
    return size;
}

// The font of vertical toolbars runs from top to bottom. The label is centered below the image.
void PaintVerticalLabel(HDC dc, const CRect& bounds, const CMFCToolBarButton& button) {
    // The toolbar of this library leaves its horizontal font selected.
    LOGFONTW font{};
    ::GetObjectW(::GetCurrentObject(dc, OBJ_FONT), sizeof(font), &font);
    const HGDIOBJ oldFont = font.lfEscapement ? nullptr : ::SelectObject(dc, Global().fontVert.m_hObject);
    const auto label = ParseToolbarLabel(button);
    const SIZE size = ToolbarTextExtent(dc, label.text);
    const int left = bounds.CenterPoint().x - size.cy / 2;
    const int top = bounds.top + std::max(0, (bounds.Height() - static_cast<int>(size.cx)) / 2);
    ::ExtTextOutW(dc, left + size.cy, top, 0, bounds, label.text.data(), static_cast<UINT>(label.text.size()), nullptr);
    if (label.mnemonic < label.text.size()) {
        const int start = top + ToolbarTextExtent(dc, label.text.substr(0, label.mnemonic)).cx;
        const int end = start + ToolbarTextExtent(dc, label.text.substr(label.mnemonic, 1)).cx;
        const HPEN pen = ::CreatePen(PS_SOLID, 1, ::GetTextColor(dc));
        const auto oldPen = ::SelectObject(dc, pen);
        ::MoveToEx(dc, left, end, nullptr);
        ::LineTo(dc, left, start);
        ::SelectObject(dc, oldPen);
        ::DeleteObject(pen);
    }
    if (oldFont) ::SelectObject(dc, oldFont);
}
} // namespace

// Symbol: ?FillInterior@CMFCToolBarButton@@IEAAXPEAVCDC@@AEBVCRect@@HH@Z
extern "C" void MS_ABI impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(
    void* self, CDC* dc, const CRect* bounds, BOOL hot, BOOL)
{
    auto* button = static_cast<CMFCToolBarButton*>(self);
    if (!button || !dc || !dc->GetSafeHdc() || !bounds || bounds->IsRectEmpty() || button->m_bDisableFill)
        return;
    const bool customize = impl__m_bCustomizeMode_CMFCToolBar__1HA &&
        !impl__m_bAltCustomizeMode_CMFCToolBar__1HA && !button->m_bLocked;
    const auto state = ToolbarPaintState(*button, hot, customize);
    CMFCVisualManager::GetInstance()->OnFillButtonInterior(dc, button, *bounds, state);
}

BOOL CMFCToolBarButton::ExportToMenuButton(CMFCToolBarMenuButton& button) const {
    return impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z(this, &button);
}

// Symbol: ?GetAccCount@CMFCToolBarButton@@UEAAHXZ
extern "C" int MS_ABI impl__GetAccCount_CMFCToolBarButton__UEAAHXZ(void* pThis) {
    const auto* button = static_cast<const CMFCToolBarButton*>(pThis);
    return button && !(button->m_nStyle & kTbbsSeparator) ? 1 : 0;
}

CLIPFORMAT CMFCToolBarButton::GetClipboardFormat() {
    auto& format = impl__m_cFormat_CMFCToolBarButton__2GA;
    if (format == 0) {
        CString name = impl__m_strClipboardFormatName_CMFCToolBarButton__2V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A;
        if (name.IsEmpty()) {
            name.Format(L"ToolbarButton%p", static_cast<void*>(AfxGetMainWnd()));
        }
        format = static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(name));
        if (format == 0) AfxThrowInvalidArgException();
    }
    return format;
}

// Symbol: ?GetClipboardFormat@CMFCToolBarButton@@SAGXZ
extern "C" CLIPFORMAT MS_ABI impl__GetClipboardFormat_CMFCToolBarButton__SAGXZ() {
    return CMFCToolBarButton::GetClipboardFormat();
}

// Symbol: ?Initialize@CMFCToolBarButton@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCToolBarButton__IEAAXXZ(void* pThis) {
    auto& button = *static_cast<CMFCToolBarButton*>(pThis);
    button.m_nID = button.m_nStyle = 0;
    button.m_iImage = button.m_iUserImage = -1;
    button.m_bUserButton = button.m_bText = FALSE;
    button.m_bImage = button.m_bWholeText = TRUE;
    button.m_bWrap = button.m_bTextBelow = button.m_bDragFromCollection = FALSE;
    button.m_dwdItemData = 0;
    button.m_bLocked = button.m_bIsHidden = button.m_bDisableFill = button.m_bExtraSize = FALSE;
    button.m_bHorz = button.m_bVisible = TRUE;
    button.m_rect.SetRectEmpty();
    button.m_sizeText = CSize(0, 0);
    button.m_pWndParent = nullptr;
}

// Symbol: ?IsFirstInGroup@CMFCToolBarButton@@UEBAHXZ
extern "C" BOOL MS_ABI impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ(const void* pThis) {
    const auto previous = FindNeighbor(*static_cast<const CMFCToolBarButton*>(pThis), -1);
    return previous.inToolBar &&
        (!previous.button || previous.button->m_bWrap || (previous.button->m_nStyle & kTbbsSeparator));
}

// Symbol: ?IsLastInGroup@CMFCToolBarButton@@UEBAHXZ
extern "C" BOOL MS_ABI impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ(const void* pThis) {
    const auto& button = *static_cast<const CMFCToolBarButton*>(pThis);
    const auto next = FindNeighbor(button, 1);
    return next.inToolBar && (!next.button || button.m_bWrap || (next.button->m_nStyle & kTbbsSeparator));
}

SIZE CMFCToolBarButton::OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) {
    if (!m_bVisible) return {};
    m_sizeText = CSize(0, 0);
    SIZE size{defaultSize.cx, defaultSize.cy};
    if (m_nStyle & TBSTYLE_SEP) {
        if (horizontal) size.cx = m_iImage > 0 ? m_iImage : 8;
        else size.cy = 8;
        return size;
    }
    const bool hasImage = m_bImage && GetImage() >= 0;
    if (!hasImage) {
        // The size of an image already has the border of the visual manager.
        const CSize border = m_bExtraSize ? CMFCVisualManager::GetInstance()->GetButtonExtraBorder() : CSize(0, 0);
        if (horizontal) size.cx = border.cx;
        else size.cy = border.cy;
    }
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || m_strText.IsEmpty()) return size;
    if (m_bTextBelow && horizontal) {
        CRect bounds(0, 0, (std::max)(0, defaultSize.cx) * 3, defaultSize.cy);
        ::DrawTextW(hdc, m_strText, m_strText.GetLength(), bounds,
                    DT_CALCRECT | DT_CENTER | (impl__m_bWrapText_CMFCToolBarButton__2HA ? DT_WORDBREAK : DT_SINGLELINE));
        m_sizeText = CSize(bounds.Width() + 6, bounds.Height());
        size.cx = (std::max)(size.cx, static_cast<LONG>(m_sizeText.cx)) + 12;
        size.cy += m_sizeText.cy + 1;
    } else if (m_bText) {
        const SIZE extent = ToolbarTextExtent(hdc, ParseToolbarLabel(*this).text);
        const LONG span = extent.cx + (hasImage ? 6 : 9);
        if (horizontal) size.cx += span;
        else size.cy += span;
    }
    return size;
}

// Symbol: ?OnCalculateSize@CMFCToolBarButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    void* self, SIZE* result, CDC* dc, const SIZE* defaultSize, BOOL horizontal)
{
    if (result) {
        *result = self && defaultSize ? static_cast<CMFCToolBarButton*>(self)->CMFCToolBarButton::OnCalculateSize(
            dc, CSize(defaultSize->cx, defaultSize->cy), horizontal) : SIZE{};
    }
    return result;
}

// Symbol: ?OnChangeParentWnd@CMFCToolBarButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(
    void* pThis, CWnd* pWndParent) {
    auto& button = *static_cast<CMFCToolBarButton*>(pThis);
    button.m_pWndParent = pWndParent;
    const auto* toolbar = AsToolBar(pWndParent);
    button.m_bExtraSize = toolbar && toolbar->IsButtonExtraSizeAvailable();
}

void CMFCToolBarButton::OnChangeParentWnd(CWnd* parent) {
    impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(this, parent);
}

void CMFCToolBarButton::OnDraw(CDC* dc, const CRect& rect, CMFCToolBarImages* images,
                              BOOL horizontal, BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc) return;
    auto* visual = CMFCVisualManager::GetInstance();
    impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(this, dc, &rect, hot, FALSE);

    const bool pressed = !customize && (m_nStyle & (kPaintPressed | kPaintChecked));
    const bool disabled = m_nStyle & kPaintDisabled;
    const bool below = horizontal && m_bTextBelow;
    const bool label = !m_strText.IsEmpty() && (m_bText || below);
    const int shift = pressed ? 1 : 0;
    constexpr int margin = 3;

    void* const userTool = m_bImage ? FindUserTool(m_nID) : nullptr;
    const bool hasImage = userTool || (m_bImage && GetImage() >= 0);
    CSize image(0, 0);
    if (images) image = images->GetImageSize(TRUE);
    if (images && image.cx <= 0) image = images->GetImageSize();
    if (userTool && image.cx <= 0) image = CSize(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));

    if (hasImage) {
        // A label beside the image takes its space with the margins from the button.
        const int space = label && !below ? ToolbarTextExtent(hdc, ParseToolbarLabel(*this).text).cx + 2 * margin : 0;
        CPoint place(rect.left + (rect.Width() - image.cx) / 2, rect.top + (rect.Height() - image.cy) / 2);
        if (below) place.y = rect.top + margin;
        else if (horizontal) place.x = rect.left + (rect.Width() - space - image.cx) / 2;
        else place.y = rect.top + (rect.Height() - space - image.cy) / 2;
        place.x += shift;
        place.y += shift;
        if (userTool) {
            const CRect icon(place, image);
            impl__DrawToolIcon_CUserTool__QEAAXPEAVCDC__AEBVCRect___Z(userTool, dc, &icon);
        } else if (images) {
            images->Draw(dc, place.x, place.y, GetImage(), FALSE, disabled && grayDisabled && !customize, FALSE, FALSE, !hot);
        }
    }

    if (label) {
        ::SetTextColor(hdc, visual->GetToolbarButtonTextColor(this, ToolbarPaintState(*this, hot, FALSE)));
        CRect text = rect;
        if (below) {
            text.left = rect.left + (rect.Width() - m_sizeText.cx) / 2;
            text.right = text.left + m_sizeText.cx;
            text.left += margin + shift;
            text.top += image.cy + 2 * margin + shift;
            ::DrawTextW(hdc, m_strText, m_strText.GetLength(), text,
                        DT_CENTER | (impl__m_bWrapText_CMFCToolBarButton__2HA ? DT_WORDBREAK : DT_SINGLELINE));
        } else if (horizontal) {
            text.left += hasImage ? image.cx + 2 * margin + shift : margin + 1;
            TEXTMETRICW metrics{};
            ::GetTextMetricsW(hdc, &metrics);
            text.top = rect.CenterPoint().y + shift - (metrics.tmHeight + 1) / 2;
            ::DrawTextW(hdc, m_strText, m_strText.GetLength(), text, DT_SINGLELINE);
        } else {
            text.top += margin + shift + (hasImage ? image.cy : 0);
            PaintVerticalLabel(hdc, text, *this);
        }
    }

    if (!customize && HaveHotBorder() && drawBorder) {
        const bool idle = m_nStyle & (kPaintDisabled | kPaintIndeterminate);
        if (pressed) visual->OnDrawButtonBorder(dc, this, rect, CMFCVisualManager::ButtonsIsPressed);
        else if (hot && !idle) visual->OnDrawButtonBorder(dc, this, rect, CMFCVisualManager::ButtonsIsHighlighted);
    }
}

// Symbol: ?OnDraw@CMFCToolBarButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* self, CDC* dc, const CRect* bounds, CMFCToolBarImages* images,
    BOOL horizontal, BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled)
{
    if (self && bounds)
        static_cast<CMFCToolBarButton*>(self)->CMFCToolBarButton::OnDraw(dc, *bounds, images, horizontal, customize, hot,
                                                     drawBorder, grayDisabled);
}

struct tagAFXDrawState {
    HBITMAP hbmMono;
    HGDIOBJ hbmMonoOld;
    HGDIOBJ hbmOldGlyphs;
};

extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize*);
extern "C" void* impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA;
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;

namespace {
void InvertFrame(HDC dc, const CRect& rect) {
    const auto old = ::SelectObject(dc, ::GetStockObject(WHITE_BRUSH));
    ::PatBlt(dc, rect.left, rect.top + 1, 1, rect.Height() - 1, PATINVERT);
    ::PatBlt(dc, rect.left, rect.top, rect.Width() - 1, 1, PATINVERT);
    ::PatBlt(dc, rect.right - 1, rect.top, 1, rect.Height() - 1, PATINVERT);
    ::PatBlt(dc, rect.left + 1, rect.bottom - 1, rect.Width() - 1, 1, PATINVERT);
    ::SelectObject(dc, old);
}
}

int CMFCToolBarButton::OnDrawOnCustomizeList(CDC* dc, const CRect& rect, BOOL selected) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc) return 0;
    auto& global = Global();
    CSize menuImage;
    impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&menuImage);
    constexpr int margin = 3;
    const int index = GetImage();
    const int imageWidth = menuImage.cx + 2 * margin;

    if (selected) {
        // The highlight leaves a frame around the image.
        CRect highlight = rect;
        if (index >= 0) {
            highlight.left += imageWidth;
            const CRect frame(rect.left, rect.top, highlight.left, rect.bottom);
            const auto edge = [&](int left, int top, int right, int bottom, COLORREF color) {
                const CRect line(left, top, right, bottom);
                ::SetBkColor(hdc, color);
                ::ExtTextOutW(hdc, 0, 0, ETO_OPAQUE, line, nullptr, 0, nullptr);
            };
            edge(frame.left, frame.top, frame.right - 1, frame.top + 1, global.clrBtnHilite);
            edge(frame.left, frame.top, frame.left + 1, frame.bottom - 1, global.clrBtnHilite);
            edge(frame.right - 1, frame.top, frame.right, frame.bottom, global.clrBtnShadow);
            edge(frame.left, frame.bottom - 1, frame.right, frame.bottom, global.clrBtnShadow);
        }
        ::FillRect(hdc, highlight, static_cast<HBRUSH>(global.brHilite.m_hObject));
        highlight.DeflateRect(1, 1);
        InvertFrame(hdc, highlight);
    } else {
        ::FillRect(hdc, rect, static_cast<HBRUSH>(global.brBtnFace.m_hObject));
    }

    const CPoint place(rect.left + margin, rect.top + margin);
    if (void* const tool = m_bUserButton ? nullptr : FindUserTool(m_nID)) {
        const CRect icon(place, menuImage);
        impl__DrawToolIcon_CUserTool__QEAAXPEAVCDC__AEBVCRect___Z(tool, dc, &icon);
    } else if (index >= 0) {
        auto* images = m_bUserButton ?
            static_cast<CMFCToolBarImages*>(impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA) :
            &impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
        tagAFXDrawState state{};
        if (images && images->PrepareDrawImage(state, m_bUserButton ? menuImage : CSize(0, 0))) {
            images->Draw(dc, place.x, place.y, index);
            images->EndDrawImage(state);
        }
    }

    if (m_strText.IsEmpty()) return imageWidth;
    CRect label = rect;
    label.left += imageWidth + 4;
    const COLORREF oldColor = ::SetTextColor(hdc, selected ? global.clrTextHilite : global.clrBtnText);
    ::SetBkMode(hdc, TRANSPARENT);
    ::DrawTextW(hdc, m_strText, m_strText.GetLength(), label, DT_SINGLELINE | DT_VCENTER);
    ::SetTextColor(hdc, oldColor);
    return imageWidth + std::min<int>(label.Width(), ToolbarTextExtent(hdc, static_cast<const wchar_t*>(m_strText)).cx);
}

// Symbol: ?OnDrawOnCustomizeList@CMFCToolBarButton@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    void* self, CDC* dc, const CRect* bounds, BOOL selected)
{
    return self && bounds ?
        static_cast<CMFCToolBarButton*>(self)->CMFCToolBarButton::OnDrawOnCustomizeList(dc, *bounds, selected) : 0;
}

// Symbol: ?OnToolHitTest@CMFCToolBarButton@@UEAAHPEBVCWnd@@PEAUtagTOOLINFOW@@@Z
extern "C" int MS_ABI impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z(
    void* pThis, const CWnd* pWnd, TOOLINFOW* pToolInfo) {
    return FALSE;   // the toolbar makes the tooltip
}

BOOL CMFCToolBarButton::PrepareDrag(COleDataSource& source) {
    if (!CanBeStored()) return TRUE;

    try {
        CSharedFile file(GMEM_MOVEABLE | GMEM_ZEROINIT);
        CArchive archive(&file, CArchive::store | CArchive::bNoFlushOnDelete);
        archive.WriteClass(GetRuntimeClass());
        Serialize(archive);
        archive.Close();

        const CLIPFORMAT format = GetClipboardFormat();
        std::unique_ptr<void, decltype(&::GlobalFree)> data(file.Detach(), ::GlobalFree);
        if (!data) return FALSE;
        source.CacheGlobalData(format, data.get());
        data.release();
        return TRUE;
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    } catch (const std::bad_alloc&) {
        return FALSE;
    }
}

BOOL CMFCToolBarButton::IsEditable() const {
    const UINT id = m_nID;
    return id - 0xe110 > 0xf && id - 0xf000 > 0x1ef &&
           static_cast<int>(id) < 0xff00 && id - 0xe210 > 0xf &&
           impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A.Find(id) == nullptr;
}

// Symbol: ?PrepareDrag@CMFCToolBarButton@@UEAAHAEAVCOleDataSource@@@Z
extern "C" BOOL MS_ABI impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z(
    CMFCToolBarButton* button, COleDataSource* source) {
    return button && source && button->CMFCToolBarButton::PrepareDrag(*source);
}

// Symbol: ?SetACCData@CMFCToolBarButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParent, CAccessibilityData* pData) {
    if (!pThis || !pParent || !pData) return FALSE;
    const auto& button = *static_cast<const CMFCToolBarButton*>(pThis);
    CAccessibilityData data;
    data.m_strAccName = button.m_strText;
    data.m_strAccName.Remove(L'&');
    if (data.m_strAccName.IsEmpty()) TooltipFromResource(button.m_nID, data.m_strAccName);
    if (const auto* frame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pParent)) {
        openmfc::detail::Virtual<95>(
            impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z)(
            frame, button.m_nID, &data.m_strDescription);
    }
    data.m_strAccDefAction = L"Press";
    data.m_nAccRole = ROLE_SYSTEM_PUSHBUTTON;
    data.m_nAccHit = 1;
    data.m_bAccState = STATE_SYSTEM_FOCUSABLE |
        (button.m_nStyle & kTbbsPressed ? STATE_SYSTEM_FOCUSED : STATE_SYSTEM_HOTTRACKED);
    if (button.m_nStyle & kTbbsChecked) data.m_bAccState |= STATE_SYSTEM_CHECKED;
    if (button.m_nStyle & kTbbsDisabled) data.m_bAccState |= STATE_SYSTEM_UNAVAILABLE;
    data.m_rectAccLocation = button.m_rect;
    ::MapWindowPoints(pParent->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&data.m_rectAccLocation), 2);
    *pData = data;
    return TRUE;
}

// Symbol: ?SetProtectedCommands@CMFCToolBarButton@@SAXAEBV?$CList@II@@@Z
extern "C" void MS_ABI impl__SetProtectedCommands_CMFCToolBarButton__SAXAEBV__CList_II___Z(
    const CList<UINT, UINT>* commands) {
    if (!commands) AfxThrowInvalidArgException();
    auto& protectedCommands = impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A;
    if (commands == &protectedCommands) return;
    protectedCommands.RemoveAll();
    for (auto position = commands->GetHeadPosition(); position != nullptr;)
        protectedCommands.AddTail(commands->GetNext(position));
}


BOOL CMFCToolBarButton::OnToolHitTest(const CWnd* window, TOOLINFOW* info) {
    return impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z(this, window, info);
}
void CMFCToolBarButton::ResetImageToDefault() {
    impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ(this);
}
BOOL CMFCToolBarButton::IsFirstInGroup() const {
    return impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ(this);
}
BOOL CMFCToolBarButton::IsLastInGroup() const {
    return impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ(this);
}
BOOL CMFCToolBarButton::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, &data);
}
int CMFCToolBarButton::GetAccCount() {
    return impl__GetAccCount_CMFCToolBarButton__UEAAHXZ(this);
}
