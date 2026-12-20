#define OPENMFC_APPCORE_IMPL
#include "CMFCColorBarSupport.h"
#include "CMFCColorDialogSupport.h"
#include "CPlexSupport.h"
#include <algorithm>
#include <commdlg.h>

extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, size_t, size_t);
extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);

namespace openmfc::detail::colors {
// The SDK's inline CMFCColorBar::SetColorName writes this map directly.
// Both native and OpenMFC callers must share its CPlex free list.
class ColorNames final : public CObject {
    struct Entry {
        COLORREF key;
        CString name;
        Entry* next;
        UINT hash;
    };
    static_assert(sizeof(Entry) == 32);
    Entry** buckets = nullptr;
    UINT capacity = 17;
    INT_PTR count = 0;
    Entry* freeList = nullptr;
    CPlex* blocks = nullptr;
    INT_PTR blockSize = 10;

    static UINT Hash(int value) {
        const auto key = 16807LL * (value % 127773) - 2836LL * (value / 127773);
        return static_cast<UINT>(key < 0 ? key + 0x7fffffff : key);
    }

public:
    ~ColorNames() override {
        if (buckets) {
            for (UINT i = 0; i < capacity; ++i)
                for (auto* entry = buckets[i]; entry; entry = entry->next) entry->name.~CString();
            delete[] buckets;
        }
        if (blocks) impl__FreeDataChain_CPlex__QEAAXXZ(blocks);
    }

    Entry* Find(COLORREF color) const {
        if (buckets)
            for (auto* item = buckets[Hash(color) % capacity]; item; item = item->next)
                if (item->key == color) return item;
        return nullptr;
    }

    void Set(COLORREF color, const CString& name) {
        if (auto* old = Find(color)) {
            old->name = name;
            return;
        }
        if (!buckets) buckets = new Entry*[capacity]{};
        if (!freeList) {
            CPlex* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&blocks, blockSize, sizeof(Entry));
            auto* entries = static_cast<Entry*>(block->data());
            for (INT_PTR i = blockSize; i > 0; --i) {
                entries[i - 1].next = freeList;
                freeList = &entries[i - 1];
            }
        }
        const UINT hash = Hash(color);
        auto& head = buckets[hash % capacity];
        Entry* entry = freeList;
        freeList = entry->next;
        head = new (entry) Entry{color, name, head, hash};
        ++count;
    }
};
static_assert(sizeof(ColorNames) == 0x38);

// Symbol: ?m_ColorNames@CMFCColorBar@@1V?$CMap@KKV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W@@A
extern "C" ColorNames impl__m_ColorNames_CMFCColorBar__1V__CMap_KKV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W__A{};
// Symbol: ?m_ColorsByID@CMFCColorMenuButton@@1V?$CMap@IIKK@@A
extern "C" ButtonIndexMap impl__m_ColorsByID_CMFCColorMenuButton__1V__CMap_IIKK__A{};

void Name(COLORREF color, const CString& name) {
    impl__m_ColorNames_CMFCColorBar__1V__CMap_KKV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W__A.Set(color, name);
}

const wchar_t* NameOf(COLORREF color) {
    auto entry = impl__m_ColorNames_CMFCColorBar__1V__CMap_KKV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W__A.Find(color);
    return entry ? entry->name.GetString() : nullptr;
}

void SetCommandColor(UINT id, COLORREF color) { impl__m_ColorsByID_CMFCColorMenuButton__1V__CMap_IIKK__A.Add(id, color); }
COLORREF CommandColor(UINT id) { return impl__m_ColorsByID_CMFCColorMenuButton__1V__CMap_IIKK__A.Lookup(id); }

int LoadColors(CPalette* palette, Array& target) {
    auto handle = static_cast<HPALETTE>(palette ? palette->GetSafeHandle() : ::GetStockObject(DEFAULT_PALETTE));
    WORD count = 0;
    if (handle) ::GetObjectW(handle, sizeof(count), &count);
    target.SetSize(count);
    for (WORD i = 0; i < count; ++i) {
        PALETTEENTRY entry{};
        ::GetPaletteEntries(handle, i, 1, &entry);
        target[i] = RGB(entry.peRed, entry.peGreen, entry.peBlue);
    }
    return count;
}

BOOL CreatePalette(const Array& colors, CPalette& palette) {
    if (auto handle = palette.Detach()) ::DeleteObject(handle);
    if (colors.IsEmpty()) return FALSE;
    HDC screen = ::GetDC(nullptr);
    if (!screen) return FALSE;
    const int bits = ::GetDeviceCaps(screen, BITSPIXEL) * ::GetDeviceCaps(screen, PLANES);
    ::ReleaseDC(nullptr, screen);
    if (bits != 8) return FALSE;

    struct {
        WORD version = 0x300;
        WORD count;
        PALETTEENTRY entries[100]{};
    } data;
    data.count = static_cast<WORD>((std::min<INT_PTR>)(colors.GetSize(), 100));
    for (int i = 0; i < data.count; ++i) {
        const auto color = colors[i];
        data.entries[i] = {GetRValue(color), GetGValue(color), GetBValue(color), 0};
    }
    return palette.Attach(::CreatePalette(reinterpret_cast<LOGPALETTE*>(&data)));
}

void CopyList(const List& from, List& to) {
    if (&from == &to) return;
    to.RemoveAll();
    auto pos = from.GetHeadPosition();
    while (pos.pNode) to.AddTail(from.GetNext(pos));
}

void Invalidate(CWnd* wnd) {
    if (wnd && wnd->GetSafeHwnd()) ::InvalidateRect(wnd->GetSafeHwnd(), nullptr, FALSE);
}

void DrawSwatch(HDC dc, CRect rect, COLORREF color) {
    if (!dc || rect.IsRectEmpty()) return;
    auto old = ::SetDCBrushColor(dc, color == CLR_INVALID ? ::GetSysColor(COLOR_BTNFACE) : color);
    ::FillRect(dc, rect, static_cast<HBRUSH>(::GetStockObject(DC_BRUSH)));
    ::SetDCBrushColor(dc, old);
    ::FrameRect(dc, rect, ::GetSysColorBrush(COLOR_BTNSHADOW));
}

BOOL Choose(HWND owner, COLORREF initial, COLORREF& result, BOOL standard) {
    if (!standard) {
        CMFCColorDialog dialog(initial == CLR_INVALID ? 0 : initial, 0,
                               owner ? CWnd::FromHandle(owner) : nullptr, nullptr);
        if (dialog.DoModal() != IDOK) return FALSE;
        result = dialog.m_NewColor;
        return TRUE;
    }
    CHOOSECOLORW dialog{sizeof(dialog)};
    dialog.hwndOwner = owner;
    dialog.rgbResult = initial == CLR_INVALID ? 0 : initial;
    dialog.lpCustColors = CColorDialog::GetSavedCustomColors();
    dialog.Flags = CC_RGBINIT;
    if (!::ChooseColorW(&dialog)) return FALSE;
    result = dialog.rgbResult;
    return TRUE;
}

} // namespace openmfc::detail::colors
