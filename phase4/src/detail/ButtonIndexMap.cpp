#include "openmfc/afxmfc.h"
#include "detail/CPlexSupport.h"

namespace openmfc::detail {
extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex**, size_t, size_t);
extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex*);
// mfc140u 0x236e0 uses the standard MFC hash of the button index.
UINT MapIndexHash(int index) {
    const auto value = 16807LL * (index % 127773) - 2836LL * (index / 127773);
    return static_cast<UINT>(value < 0 ? value + 0x7fffffff : value);
}

ButtonIndexMap::~ButtonIndexMap() { Clear(); }

// CMap<int,int,int,int> and its UINT variants archive a count followed
// by pairs of 32-bit values in hash-table traversal order.
void ButtonIndexMap::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        ar.WriteCount(count);
        ForEach([&](int button, int value) { ar << button << value; });
    } else {
        const auto entries = ar.ReadCount();
        for (ULONGLONG i = 0; i != entries; ++i) {
            int button, value;
            ar >> button >> value;
            Add(button, value);
        }
    }
}

void ButtonIndexMap::Clear() {
    delete[] buckets;
    if (blocks) impl__FreeDataChain_CPlex__QEAAXXZ(blocks);
    buckets = nullptr;
    count = 0;
    blocks = nullptr;
    freeList = nullptr;
}

void ButtonIndexMap::Add(int button, int value) {
    if (!buckets) buckets = new Entry*[capacity]{};
    const UINT hash = MapIndexHash(button);
    auto& head = buckets[hash % capacity];
    for (auto* p = head; p; p = p->next) {
        if (p->button == button) {
            p->value = value;
            return;
        }
    }
    if (!freeList) {
        auto* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&blocks, blockSize, sizeof(Entry));
        auto* entries = static_cast<Entry*>(block->data());
        for (INT_PTR i = blockSize; i > 0; --i) {
            entries[i - 1].next = freeList;
            freeList = &entries[i - 1];
        }
    }
    auto* entry = freeList;
    freeList = entry->next;
    *entry = {button, value, head, hash};
    head = entry;
    ++count;
}

void ButtonIndexMap::Remove(int button) {
    if (!buckets) return;
    auto** link = &buckets[MapIndexHash(button) % capacity];
    while (*link && (*link)->button != button) link = &(*link)->next;
    if (!*link) return;
    auto* entry = *link;
    *link = entry->next;
    entry->next = freeList;
    freeList = entry;
    if (!--count) Clear();
}

int ButtonIndexMap::Lookup(int button, int missing) const {
    if (!buckets) return missing;
    for (auto* p = buckets[MapIndexHash(button) % capacity]; p; p = p->next)
        if (p->button == button) return p->value;
    return missing;
}

} // namespace openmfc::detail
