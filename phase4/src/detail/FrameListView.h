#pragma once
#include "openmfc/afxmfc.h"
#include <vector>
#include <iterator>
#include <type_traits>

namespace openmfc::detail {
// An STL view of a native list. The persistent data is the retail member;
// copies take a snapshot so callbacks may safely mutate the original list.
template<class T, class List = CObList> class FrameListView {
    List* list_ = nullptr;
    std::vector<T> snapshot_;
    using Element = std::remove_reference_t<decltype(std::declval<List&>().GetHead())>;
public:
    FrameListView() = default;
    explicit FrameListView(List& list) : list_(&list) {}
    FrameListView(const FrameListView& other) : snapshot_(other.begin(), other.end()) {}
    FrameListView(FrameListView&& other) : FrameListView(other) {}
    FrameListView& operator=(const FrameListView& other) {
        std::vector<T> copy(other.begin(), other.end()); clear();
        for (auto value : copy) push_back(value);
        return *this;
    }
    class iterator {
        const FrameListView* view_ = nullptr;
        std::ptrdiff_t index_ = 0;
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        iterator() = default;
        iterator(const FrameListView* view, difference_type index) : view_(view), index_(index) {}
        T& operator*() const { return const_cast<FrameListView*>(view_)->at(index_); }
        T* operator->() const { return &**this; }
        T& operator[](difference_type n) const { return *(*this+n); }
        iterator& operator++() { ++index_; return *this; }
        iterator operator++(int) { auto old=*this; ++*this; return old; }
        iterator& operator--() { --index_; return *this; }
        iterator operator--(int) { auto old=*this; --*this; return old; }
        iterator& operator+=(difference_type n) { index_+=n; return *this; }
        iterator& operator-=(difference_type n) { index_-=n; return *this; }
        iterator operator+(difference_type n) const { auto result=*this; return result+=n; }
        iterator operator-(difference_type n) const { auto result=*this; return result-=n; }
        friend iterator operator+(difference_type n, iterator it) { return it+n; }
        difference_type operator-(iterator other) const { return index_-other.index_; }
        bool operator==(iterator other) const { return view_==other.view_ && index_==other.index_; }
        bool operator!=(iterator other) const { return !(*this==other); }
        bool operator<(iterator other) const { return index_<other.index_; }
        bool operator>(iterator other) const { return other<*this; }
        bool operator<=(iterator other) const { return !(other<*this); }
        bool operator>=(iterator other) const { return !(*this<other); }
    };
    iterator begin() const { return iterator(this, 0); }
    iterator end() const { return iterator(this, size()); }
    auto rbegin() const { return std::reverse_iterator<iterator>(end()); }
    auto rend() const { return std::reverse_iterator<iterator>(begin()); }
    std::size_t size() const { return list_ ? static_cast<std::size_t>(list_->GetCount()) : snapshot_.size(); }
    bool empty() const { return size()==0; }
    void reserve(std::size_t) {}
    T& at(std::size_t index) {
        if (!list_) return snapshot_.at(index);
        auto position=list_->FindIndex(static_cast<INT_PTR>(index));
        return reinterpret_cast<T&>(list_->GetNext(position));
    }
    T& operator[](std::size_t index) { return at(index); }
    const T& operator[](std::size_t index) const { return const_cast<FrameListView*>(this)->at(index); }
    T& front() { return at(0); }
    T& back() { return at(size()-1); }
    void push_back(T value) {
        if (list_) { auto entry=reinterpret_cast<Element>(value); list_->AddTail(entry); }
        else snapshot_.push_back(value);
    }
    void pop_back() { if (list_) list_->RemoveTail(); else snapshot_.pop_back(); }
    void clear() { if (list_) list_->RemoveAll(); else snapshot_.clear(); }
    iterator insert(iterator position, T value) {
        auto index=position-begin();
        if (list_) { auto entry=reinterpret_cast<Element>(value); if (std::size_t(index)==size()) list_->AddTail(entry); else list_->InsertBefore(list_->FindIndex(index), entry); }
        else snapshot_.insert(snapshot_.begin()+index,value);
        return begin()+index;
    }
    iterator erase(iterator first, iterator last) {
        auto index=first-begin(), count=last-first;
        if (list_) for (std::ptrdiff_t i=0;i<count;++i) list_->RemoveAt(list_->FindIndex(index));
        else snapshot_.erase(snapshot_.begin()+index,snapshot_.begin()+index+count);
        return begin()+index;
    }
    iterator erase(iterator position) { return erase(position,position+1); }
    template<class Iterator> void assign(Iterator first, Iterator last) {
        std::vector<T> copy(first,last); clear(); for (auto value : copy) push_back(value);
    }
    void resize(std::size_t count, T value = T{}) {
        while (size()>count) pop_back();
        while (size()<count) push_back(value);
    }
    void swap(std::vector<T>& other) {
        std::vector<T> previous(begin(),end()); assign(other.begin(),other.end()); other.swap(previous);
    }
    void swap(FrameListView& other) {
        std::vector<T> previous(begin(),end()); assign(other.begin(),other.end()); other.assign(previous.begin(),previous.end());
    }
    operator std::vector<T>() const { return std::vector<T>(begin(),end()); }
};
}
