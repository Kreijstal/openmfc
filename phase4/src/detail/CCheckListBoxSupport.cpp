#include "CCheckListBoxSupport.h"

#include <memory>
#include <unordered_map>

namespace openmfc::detail::checklist {
namespace {
// Controls can be subclassed after an application has set item data. Track
// ownership so arbitrary user values are never mistaken for our pointers.
using Records = std::unordered_map<DWORD_PTR, std::unique_ptr<Item>>;
thread_local std::unordered_map<CCheckListBox*, Records> records;

Item* Allocate(CCheckListBox& box, DWORD_PTR previous) {
    auto item = std::make_unique<Item>();
    auto* out = item.get();
    out->userData = previous;
    records[&box].emplace(reinterpret_cast<DWORD_PTR>(out), std::move(item));
    return out;
}
}

void Clear(CCheckListBox& box) {
    records.erase(&box);
}

void Forget(CCheckListBox& box, DWORD_PTR data) {
    auto it = records.find(&box);
    if (it != records.end()) it->second.erase(data);
}

Item* Lookup(CCheckListBox& box, DWORD_PTR data) {
    auto it = records.find(&box);
    if (it == records.end()) return nullptr;
    auto item = it->second.find(data);
    return item != it->second.end() ? item->second.get() : nullptr;
}

Item* At(CCheckListBox& box, int index, bool create) {
    if (!box.m_hWnd || index < 0) return nullptr;
    auto data = box.DefWindowProcW(LB_GETITEMDATA, index, 0);
    if (auto* item = Lookup(box, data)) return item;
    if (!create || (data == LB_ERR && index >= box.GetCount())) return nullptr;
    auto* item = Allocate(box, data);
    auto value = reinterpret_cast<LPARAM>(item);
    if (box.DefWindowProcW(LB_SETITEMDATA, index, value) != LB_ERR) return item;
    Forget(box, value);
    return nullptr;
}

DWORD_PTR UserData(CCheckListBox& box, DWORD_PTR data) {
    auto* item = Lookup(box, data);
    return item ? item->userData : data;
}

bool HasStrings(CCheckListBox& box) {
    const auto style = box.GetStyle();
    return (style & LBS_HASSTRINGS) || !(style & (LBS_OWNERDRAWFIXED | LBS_OWNERDRAWVARIABLE));
}

LRESULT Add(CCheckListBox& box, UINT message, WPARAM wp, LPARAM lp) {
    if (HasStrings(box)) return box.DefWindowProcW(message, wp, lp);
    auto value = reinterpret_cast<LPARAM>(Allocate(box, lp));
    auto index = box.DefWindowProcW(message, wp, value);
    if (index < 0) Forget(box, value);
    return index;
}

LRESULT Find(CCheckListBox& box, UINT message, WPARAM wp, LPARAM lp) {
    if (HasStrings(box)) return box.DefWindowProcW(message, wp, lp);
    int count = box.GetCount();
    int index = static_cast<int>(wp);
    if (index < -1 || index >= count) return LB_ERR;
    while (count-- > 0) {
        if (++index >= box.GetCount()) index = 0;
        if (box.OnLBGetItemData(index, 0) != lp) continue;
        if (message == LB_SELECTSTRING) box.SetCurSel(index);
        return index;
    }
    return LB_ERR;
}

void Toggle(CCheckListBox& box, int index) {
    if (index < 0 || !box.IsEnabled(index)) return;
    auto style = box.GetCheckStyle();
    if (style == BS_CHECKBOX || style == BS_3STATE) return;
    const int states = style == BS_AUTO3STATE ? 3 : 2;
    const int next = (box.GetCheck(index) + 1) % states;
    box.SetCheck(index, next);
    if ((box.GetStyle() & (LBS_EXTENDEDSEL | LBS_MULTIPLESEL)) &&
        box.DefWindowProcW(LB_GETSEL, index, 0) > 0)
        box.SetSelectionCheck(next);
    ::SendMessageW(::GetParent(box.m_hWnd), WM_COMMAND, MAKEWPARAM(::GetDlgCtrlID(box.m_hWnd), 40),
                   reinterpret_cast<LPARAM>(box.m_hWnd)); // CLBN_CHKCHANGE
}
}
