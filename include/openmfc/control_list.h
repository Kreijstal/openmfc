#pragma once
#include <iterator>
#include <vector>
// Native MFC list storage with STL traversal used by the control implementations.
// This adapter adds no data: retail clients see CList's head, tail, count and blocks.
template<class T> class OpenMFCControlList : public CList<T, const T&> {
    using Base = CList<T, const T&>;
public:
    template<bool Const> class Iterator {
        using List = typename std::conditional<Const, const OpenMFCControlList, OpenMFCControlList>::type;
        List* list;
        INT_PTR index;
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = INT_PTR;
        using reference = typename std::conditional<Const, const T&, T&>::type;
        using pointer = typename std::conditional<Const, const T*, T*>::type;
        Iterator(List* l = nullptr, INT_PTR i = 0) : list(l), index(i) {}
        reference operator*() const { return list->at(index); }
        pointer operator->() const { return &list->at(index); }
        Iterator& operator++() { ++index; return *this; }
        Iterator operator++(int) { auto old = *this; ++*this; return old; }
        Iterator& operator--() { --index; return *this; }
        Iterator operator--(int) { auto old = *this; --*this; return old; }
        Iterator& operator+=(difference_type n) { index += n; return *this; }
        Iterator& operator-=(difference_type n) { index -= n; return *this; }
        Iterator operator+(difference_type n) const { return Iterator(list, index + n); }
        Iterator operator-(difference_type n) const { return Iterator(list, index - n); }
        difference_type operator-(const Iterator& b) const { return index - b.index; }
        reference operator[](difference_type n) const { return list->at(index + n); }
        bool operator==(const Iterator& b) const { return list == b.list && index == b.index; }
        bool operator!=(const Iterator& b) const { return !(*this == b); }
        bool operator<(const Iterator& b) const { return index < b.index; }
        bool operator>(const Iterator& b) const { return b < *this; }
        bool operator<=(const Iterator& b) const { return !(b < *this); }
        bool operator>=(const Iterator& b) const { return !(*this < b); }
    };
    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;
    T& at(INT_PTR index) { return Base::FindIndex(index).pNode->data; }
    const T& at(INT_PTR index) const { return Base::FindIndex(index).pNode->data; }
    T& operator[](size_t i) { return at(i); }
    const T& operator[](size_t i) const { return at(i); }
    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, Base::GetCount()); }
    const_iterator begin() const { return const_iterator(this, 0); }
    const_iterator end() const { return const_iterator(this, Base::GetCount()); }
    size_t size() const { return static_cast<size_t>(Base::GetCount()); }
    bool empty() const { return Base::IsEmpty(); }
    void clear() { Base::RemoveAll(); }
    void push_back(const T& value) { Base::AddTail(value); }
    T& front() { return Base::GetHead(); }
    const T& front() const { return Base::GetHead(); }
    T& back() { return Base::GetTail(); }
    const T& back() const { return Base::GetTail(); }
    void erase(iterator first, iterator last) {
        INT_PTR i = first - begin(), n = last - first;
        while (n-- > 0) Base::RemoveAt(Base::FindIndex(i));
    }
    void erase(iterator pos) { erase(pos, pos + 1); }
    void insert(iterator pos, const T& value) {
        if (pos == end()) push_back(value);
        else Base::InsertBefore(Base::FindIndex(pos - begin()), value);
    }
    operator std::vector<T>() const { return std::vector<T>(begin(), end()); }
};
static_assert(sizeof(OpenMFCControlList<void*>) == 0x38);
