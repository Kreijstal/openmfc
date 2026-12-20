// CMFCRibbonCommandsListBox — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonDrawSupport.h"
#include "detail/RibbonCategoryLayout.h"
#include "detail/CbarcoreSupport.h"

namespace rs = openmfc::ribbon_side;
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
    const CMFCRibbonBar*, UINT, int, int);
extern "C" void MS_ABI impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" int MS_ABI impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(void*, UINT);

extern "C" void* MS_ABI impl___0CWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CListBox__UEAA_XZ(CListBox* pThis);

// CMFCRibbonCommandsListBox is not declared in include/openmfc, so keep only
// the retail fields this file has verified. The constructor at RVA 0xf7650
// (mfc140u) initializes the fields from +0xe8 onward; list operations read
// m_hWnd at +0x40. These are partial offset views, not complete class definitions.
struct CMFCRibbonCommandsListBoxRetailPrefix {
    unsigned char _baseToHwnd[0x40];
    HWND m_hWnd;
    unsigned char _baseToTextOffset[0xe8 - 0x48];
    int m_nTextOffset;
    int m_bDrawDefaultIcon;
    int m_bCommandsOnly;
    unsigned char _paddingF4[0xf8 - 0xf4];
    void* m_pRibbonBar;
    void* m_pSeparator;
};
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_hWnd) == 0x40,
              "CMFCRibbonCommandsListBox::m_hWnd @ +0x40");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_nTextOffset) == 0xe8,
              "CMFCRibbonCommandsListBox::m_nTextOffset @ +0xe8");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_bDrawDefaultIcon) == 0xec,
              "CMFCRibbonCommandsListBox::m_bDrawDefaultIcon @ +0xec");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_bCommandsOnly) == 0xf0,
              "CMFCRibbonCommandsListBox::m_bCommandsOnly @ +0xf0");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_pRibbonBar) == 0xf8,
              "CMFCRibbonCommandsListBox::m_pRibbonBar @ +0xf8");
static_assert(offsetof(CMFCRibbonCommandsListBoxRetailPrefix, m_pSeparator) == 0x100,
              "CMFCRibbonCommandsListBox::m_pSeparator @ +0x100");

namespace {
using Commands = CMFCRibbonCommandsListBoxRetailPrefix;

HWND RibbonCommandsListBoxHwnd(void* list) {
    return list ? static_cast<Commands*>(list)->m_hWnd : nullptr;
}

CMFCRibbonBaseElement* RibbonCommandsListBoxItemData(void* list, int index) {
    if (!list || index < 0) return nullptr;
    auto item = ::SendMessageW(RibbonCommandsListBoxHwnd(list), LB_GETITEMDATA, index, 0);
    return item != LB_ERR ? reinterpret_cast<CMFCRibbonBaseElement*>(item) : nullptr;
}

CString ItemLabel(CMFCRibbonBaseElement* item) {
    if (rs::IsKindOf(item, "CMFCRibbonSeparator")) return CString(L"<Separator>");
    impl__UpdateTooltipInfo_CMFCRibbonBaseElement__UEAAXXZ(item);
    const auto found = g_ribbonToolTips.find(RibbonElementID(item));
    const auto text = found == g_ribbonToolTips.end() || found->second.empty()
        ? item->GetText() : CString(found->second.c_str());
    CString label;
    for (int i = 0; i < text.GetLength(); ++i) {
        wchar_t ch = text.GetAt(i);
        if (ch == L'&') {
            if (i + 1 == text.GetLength() || text.GetAt(i + 1) != ch) continue;
            ++i;
        }
        const wchar_t value[] = {ch, 0};
        label += value;
    }
    return label;
}
}

int OpenMfcAddRibbonCommand(void* list, CMFCRibbonBaseElement* item) {
    auto* box = static_cast<Commands*>(list);
    if (!box || !box->m_hWnd || !item) return LB_ERR;
    const auto id = item->GetID();
    const bool separator = rs::IsKindOf(item, "CMFCRibbonSeparator");
    if (!separator && (!id || id == UINT(-1) || id - 0xe110 <= 15)) return LB_ERR;
    if (id) {
        const int index = impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(list, id);
        auto* existing = RibbonCommandsListBoxItemData(list, index);
        if (existing && (box->m_bCommandsOnly || rs::State(existing).items.empty())) return LB_ERR;
    }
    const auto label = ItemLabel(item);
    const int index = static_cast<int>(::SendMessageW(box->m_hWnd, LB_ADDSTRING, 0,
        reinterpret_cast<LPARAM>(label.GetString())));
    if (index >= 0)
        ::SendMessageW(box->m_hWnd, LB_SETITEMDATA, index, reinterpret_cast<LPARAM>(item));
    return index;
}

// Symbol: ??0CMFCRibbonCommandsListBox@@QEAA@PEAVCMFCRibbonBar@@HHH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCommandsListBox__QEAA_PEAVCMFCRibbonBar__HHH_Z(
    void* pThis, void* pRibbonBar, int bCreateSeparator, int bDrawDefaultIcon, int bCommandsOnly) {
    if (!pThis) return nullptr;
    new (pThis) CListBox();
    auto* box = static_cast<Commands*>(pThis);
    box->m_nTextOffset = 0;
    box->m_bDrawDefaultIcon = bDrawDefaultIcon;
    box->m_bCommandsOnly = bCommandsOnly;
    box->m_pRibbonBar = pRibbonBar;
    box->m_pSeparator = bCreateSeparator ? new CMFCRibbonSeparator() : nullptr;
    return pThis;
}

// Symbol: ??1CMFCRibbonCommandsListBox@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCommandsListBox__UEAA_XZ(void* pThis) {
    if (!pThis) return;
    auto* box = static_cast<Commands*>(pThis);
    delete static_cast<CMFCRibbonSeparator*>(box->m_pSeparator);
    box->m_pSeparator = nullptr;
    impl___1CListBox__UEAA_XZ(static_cast<CListBox*>(pThis));
}

// Symbol: ?AddCommand@CMFCRibbonCommandsListBox@@QEAAHPEAVCMFCRibbonBaseElement@@HH@Z
extern "C" int MS_ABI impl__AddCommand_CMFCRibbonCommandsListBox__QEAAHPEAVCMFCRibbonBaseElement__HH_Z(
    void* pThis, void* pCommand, int bSelect, int bDeep) {
    auto* box = static_cast<Commands*>(pThis);
    auto* item = static_cast<CMFCRibbonBaseElement*>(pCommand);
    if (!box || !box->m_hWnd || !item) return FALSE;
    if (item->GetID() && impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(box, item->GetID()) >= 0)
        return FALSE;
    const auto icon = item->GetImageSize(CMFCRibbonBaseElement::RibbonImageSmall);
    box->m_nTextOffset = std::max(box->m_nTextOffset, icon.cx + 2);
    const int index = rs::CallAddToListBox(item, static_cast<CMFCRibbonCommandsListBox*>(pThis), bDeep);
    if (index < 0) return FALSE;
    if (bSelect) ::SendMessageW(box->m_hWnd, LB_SETCURSEL, index, 0);
    return TRUE;
}

// Symbol: ?DrawItem@CMFCRibbonCommandsListBox@@MEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CMFCRibbonCommandsListBox__MEAAXPEAUtagDRAWITEMSTRUCT___Z(
    void* pThis, void* pDrawItemStruct) {
    auto* box = static_cast<Commands*>(pThis);
    auto* draw = static_cast<const DRAWITEMSTRUCT*>(pDrawItemStruct);
    if (!box || !draw || !draw->hDC || draw->itemID == UINT(-1)) return;
    auto* item = reinterpret_cast<CMFCRibbonBaseElement*>(draw->itemData);
    if (!item) item = RibbonCommandsListBoxItemData(box, draw->itemID);
    if (!item) return;
    const auto label = ItemLabel(item);
    const auto selected = (draw->itemState & ODS_SELECTED) != 0;
    const auto focused = (draw->itemState & ODS_FOCUS) != 0;
    CRect rect(draw->rcItem);
    CDC dc;
    dc.m_hDC = draw->hDC;
    auto& flags = rs::State(item);
    const auto old = flags.bDrawDefaultIcon;
    flags.bDrawDefaultIcon = box->m_bDrawDefaultIcon;
    rs::DrawListItem(item, &dc, &label, box->m_nTextOffset, &rect, selected, focused);
    flags.bDrawDefaultIcon = old;
    if (focused) ::DrawFocusRect(draw->hDC, &draw->rcItem);
    dc.m_hDC = nullptr;
}

// Symbol: ?FillFromArray@CMFCRibbonCommandsListBox@@QEAAXAEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@HH@Z
extern "C" void MS_ABI impl__FillFromArray_CMFCRibbonCommandsListBox__QEAAXAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___HH_Z(
    void* pThis, const void* pArray, int bDeep, int bIgnoreSeparators) {
    auto* box = static_cast<Commands*>(pThis);
    if (!box || !box->m_hWnd || !pArray) return;
    ::SendMessageW(box->m_hWnd, LB_RESETCONTENT, 0, 0);
    box->m_nTextOffset = 0;
    const auto& items = *static_cast<const RibbonElementArray*>(pArray);
    for (INT_PTR i = 0; i < items.GetSize(); ++i) {
        auto* item = items[i];
        if (!item || (bIgnoreSeparators && rs::IsKindOf(item, "CMFCRibbonSeparator"))) continue;
        impl__AddCommand_CMFCRibbonCommandsListBox__QEAAHPEAVCMFCRibbonBaseElement__HH_Z(box, item, FALSE, bDeep);
    }
    if (::SendMessageW(box->m_hWnd, LB_GETCOUNT, 0, 0) > 0) ::SendMessageW(box->m_hWnd, LB_SETCURSEL, 0, 0);
}

// Symbol: ?FillFromCategory@CMFCRibbonCommandsListBox@@QEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__FillFromCategory_CMFCRibbonCommandsListBox__QEAAXPEAVCMFCRibbonCategory___Z(
    void* pThis, void* pCategory) {
    auto* box = static_cast<Commands*>(pThis);
    if (!box) return;
    RibbonElementArray items;
    if (pCategory)
        impl__GetElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
            static_cast<CMFCRibbonCategory*>(pCategory), items);
    if (box->m_pSeparator) items.InsertAt(0, static_cast<CMFCRibbonBaseElement*>(box->m_pSeparator));
    impl__FillFromArray_CMFCRibbonCommandsListBox__QEAAXAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___HH_Z(
        box, &items, TRUE, FALSE);
}

// Symbol: ?FillFromIDs@CMFCRibbonCommandsListBox@@QEAAXAEBV?$CList@II@@H@Z
extern "C" void MS_ABI impl__FillFromIDs_CMFCRibbonCommandsListBox__QEAAXAEBV__CList_II__H_Z(
    void* pThis, const void* pCommands, int bDeep) {
    auto* box = static_cast<Commands*>(pThis);
    if (!box || !pCommands) return;
    RibbonElementArray items;
    const auto& ids = *static_cast<const CList<UINT, UINT>*>(pCommands);
    for (auto pos = ids.GetHeadPosition(); pos.pNode;) {
        const UINT id = ids.GetNext(pos);
        auto* item = id ? impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
            static_cast<CMFCRibbonBar*>(box->m_pRibbonBar), id, FALSE, TRUE)
            : static_cast<CMFCRibbonBaseElement*>(box->m_pSeparator);
        if (item) items.Add(item);
    }
    impl__FillFromArray_CMFCRibbonCommandsListBox__QEAAXAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___HH_Z(
        box, &items, bDeep, FALSE);
}

// Retail mfc140u RVA 0xf7ee0 tail-jumps to LB_GETITEMDATA on m_hWnd (+0x40).
// The corresponding mfc140.dll IAT slot 0x1802c5378 resolves to SendMessageA;
// the Unicode twin uses SendMessageW, selected by ::SendMessage here.
// Symbol: ?GetCommand@CMFCRibbonCommandsListBox@@QEBAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" void* MS_ABI impl__GetCommand_CMFCRibbonCommandsListBox__QEBAPEAVCMFCRibbonBaseElement__H_Z(
    void* pThis, int nIndex) {
    return RibbonCommandsListBoxItemData(pThis, nIndex);
}

// Retail mfc140u RVA 0xf7f00 scans LB_GETCOUNT/LB_GETITEMDATA and compares
// each element's retail m_nID at +0x118, re-querying the count after each
// nonmatching item. This reads the field at OpenMFC's declared member offset
// rather than the retail offset, which is not valid for abbreviated objects.
// The corresponding mfc140.dll IAT slot 0x1802c5378 resolves to SendMessageA;
// ::SendMessage selects SendMessageW for this build.
// Symbol: ?GetCommandIndex@CMFCRibbonCommandsListBox@@QEBAHI@Z
extern "C" int MS_ABI impl__GetCommandIndex_CMFCRibbonCommandsListBox__QEBAHI_Z(
    void* pThis, unsigned int commandId) {
    int count = static_cast<int>(::SendMessage(
        RibbonCommandsListBoxHwnd(pThis), LB_GETCOUNT, 0, 0));
    for (int index = 0; index < count;) {
        auto* item = RibbonCommandsListBoxItemData(pThis, index);
        if (item && item->GetID() == commandId) {
            return index;
        }
        ++index;
        count = static_cast<int>(::SendMessage(
            RibbonCommandsListBoxHwnd(pThis), LB_GETCOUNT, 0, 0));
    }
    return -1;
}

// Retail mfc140u RVA 0xf7e90 returns null when LB_GETCURSEL is negative and
// otherwise returns LB_GETITEMDATA for that index.
// Symbol: ?GetSelected@CMFCRibbonCommandsListBox@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" void* MS_ABI impl__GetSelected_CMFCRibbonCommandsListBox__QEBAPEAVCMFCRibbonBaseElement__XZ(
    void* pThis) {
    const int index = static_cast<int>(::SendMessage(
        RibbonCommandsListBoxHwnd(pThis), LB_GETCURSEL, 0, 0));
    return index < 0 ? nullptr : RibbonCommandsListBoxItemData(pThis, index);
}

// Retail mfc140u RVA 0xf7aa0 creates a client DC, selects DEFAULT_GUI_FONT
// (stock-object index 17), calls GetTextMetricsW, and stores tmHeight + 6.
// Use the equivalent GDI sequence directly rather than relying on unmodeled
// CDC/CFont handle-map wrappers. On a GDI failure, leave itemHeight untouched.
// Symbol: ?MeasureItem@CMFCRibbonCommandsListBox@@MEAAXPEAUtagMEASUREITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__MeasureItem_CMFCRibbonCommandsListBox__MEAAXPEAUtagMEASUREITEMSTRUCT___Z(
    void* pThis, void* pMeasureItemStruct) {
    if (pThis == nullptr || pMeasureItemStruct == nullptr) {
        return;
    }

    const HWND hwnd = RibbonCommandsListBoxHwnd(pThis);
    HDC hdc = ::GetDC(hwnd);
    if (hdc == nullptr) {
        return;
    }

    HGDIOBJ oldFont = ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
    TEXTMETRICW metrics{};
    if (oldFont != nullptr && oldFont != HGDI_ERROR && ::GetTextMetricsW(hdc, &metrics)) {
        static_cast<MEASUREITEMSTRUCT*>(pMeasureItemStruct)->itemHeight = metrics.tmHeight + 6;
    }

    if (oldFont != nullptr && oldFont != HGDI_ERROR) {
        ::SelectObject(hdc, oldFont);
    }
    ::ReleaseDC(hwnd, hdc);
}

