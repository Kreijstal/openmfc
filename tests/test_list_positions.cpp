// Exercise the imported mutations together with the SDK's inline head, tail,
// count and node accessors. POSITION is the node itself, passed in one register.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcoll.h>

#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
template<class List, class Value>
void checkList(Value a, Value b, Value c) {
    List list(4);
    CHECK(list.IsEmpty() && !list.GetHeadPosition() && !list.GetTailPosition());
    POSITION first = list.AddHead(a);
    CHECK(first && list.GetCount() == 1 && list.GetHeadPosition() == first);
    POSITION last = list.AddTail(a);
    CHECK(last && list.GetTailPosition() == last && list.GetCount() == 2);
    POSITION middle = list.InsertBefore(last, b);
    POSITION next = list.InsertAfter(middle, c);
    CHECK(middle && next && list.GetCount() == 4);
    CHECK(list.FindIndex(0) == first && list.FindIndex(1) == middle);
    CHECK(list.FindIndex(2) == next && list.FindIndex(3) == last);
    CHECK(list.FindIndex(4) == nullptr);
    CHECK(list.Find(a) == first && list.Find(a, first) == last && !list.Find(a, last));
    CHECK(list.GetAt(middle) == b && list.GetAt(next) == c);
    POSITION cursor = first;
    CHECK(list.GetNext(cursor) == a && cursor == middle);
    CHECK(list.GetNext(cursor) == b && cursor == next);
    CHECK(list.GetPrev(cursor) == c && cursor == middle);
    list.RemoveAt(middle);
    CHECK(list.GetCount() == 3 && list.FindIndex(1) == next);
    CHECK(!list.Find(b));
    auto head = list.InsertBefore(nullptr, b);
    auto tail = list.InsertAfter(nullptr, c);
    CHECK(head == list.GetHeadPosition() && tail == list.GetTailPosition());
    CHECK(list.RemoveHead() == b && list.GetHeadPosition() == first);
    CHECK(list.RemoveTail() == c && list.GetTailPosition() == last);
    List copy;
    copy.AddTail(&list);
    copy.AddHead(&list);
    CHECK(copy.GetCount() == 6 && copy.GetHead() == a && copy.GetTail() == a);
    CHECK(copy.GetAt(copy.FindIndex(1)) == c && copy.GetAt(copy.FindIndex(4)) == c);
    list.RemoveAll();
    CHECK(list.IsEmpty() && !list.GetHeadPosition() && !list.GetTailPosition());
    CHECK(copy.GetCount() == 6);
}

struct Item : CObject {};
}

int main() {
    CHECK(AfxWinInit(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_SHOW));
    Item a, b, c;
    checkList<CObList, CObject*>(&a, &b, &c);
    checkList<CPtrList, void*>(&a, &b, &c);
    checkList<CStringList, LPCWSTR>(L"first", L"second", L"third");
    checkList<CStringList, CString>(CString(L"one"), CString(L"two"), CString(L"three"));
    std::puts("List position tests passed");
}
