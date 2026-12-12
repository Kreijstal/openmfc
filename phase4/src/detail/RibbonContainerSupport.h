#pragma once
#include "openmfc/afxmfc.h"
#include <algorithm>
#include <vector>

namespace openmfc::ribbon {
// An algorithm view of the actual CArray member. No object state is kept here.
template<class T, class A> class ArrayView {
    CArray<T,A>* array;
public:
    explicit ArrayView(CArray<T,A>& value) : array(&value) {}
    T* begin() const { return array->GetData(); }
    T* end() const { return size() ? begin()+size() : begin(); }
    auto rbegin() const { return std::reverse_iterator<T*>(end()); }
    auto rend() const { return std::reverse_iterator<T*>(begin()); }
    size_t size() const { return size_t(array->GetSize()); }
    bool empty() const { return array->IsEmpty(); }
    T& operator[](size_t i) const { return (*array)[INT_PTR(i)]; }
    T& back() const { return (*array)[array->GetUpperBound()]; }
    void push_back(T value) { array->Add(value); }
    void clear() { array->RemoveAll(); }
    void reserve(size_t) {} // CArray grows when the element is inserted.
    T* insert(T* at,T value) { auto i=at ? at-begin() : 0; array->InsertAt(i,value); return begin()+i; }
    T* erase(T* at) { auto i=at-begin(); array->RemoveAt(i); return size() ? begin()+i : begin(); }
    T* erase(T* first,T* last) { auto i=first ? first-begin() : 0; auto n=first ? last-first : 0; if(n) array->RemoveAt(i,n); return size() ? begin()+i : begin(); }
    void swap(std::vector<T>& value) { std::vector<T> old; if(size()) old.assign(begin(),end()); array->RemoveAll(); for(auto v:value) array->Add(v); value.swap(old); }
    operator std::vector<T>() const { return size() ? std::vector<T>(begin(),end()) : std::vector<T>(); }
};
template<class T,class A> ArrayView<T,A> Array(CArray<T,A>& value) { return ArrayView<T,A>(value); }
template<class T,class A> ArrayView<T,A> Array(const CArray<T,A>& value) { return ArrayView<T,A>(const_cast<CArray<T,A>&>(value)); }
template<class T> T& Field(void* value,size_t offset) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(value)+offset); }
template<class T> const T& Field(const void* value,size_t offset) { return *reinterpret_cast<const T*>(static_cast<const unsigned char*>(value)+offset); }
template<class Fn> Fn Slot(const void* value,size_t offset) { return reinterpret_cast<Fn>((*static_cast<void* const* const*>(value))[offset/8]); }
template<class R,class... Args> R Call(void* value,size_t byteOffset,Args... args) {
    auto table=*static_cast<void***>(value);
    using Fn=R (*)(void*,Args...);
    return reinterpret_cast<Fn>(table[byteOffset/8])(value,args...);
}
using ElementArray=CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>;
inline auto GroupItems(void* group) { return Array(Field<ElementArray>(group,0x180)); }
void ConstructPopupMembers(void*);
void DestroyPopupMembers(void*);
void ConstructScalarMap(void*);
bool ScalarMapLookup(const void*,int,int&);
void ScalarMapSet(void*,int,int);
bool IsCompactElement(const void*);
RECT& ElementBounds(void*);
BOOL& ElementBool(void*,size_t);
int& ElementRow(void*);
BOOL ElementTest(void*,size_t);
CSize ElementSize(void*,CDC*,size_t=0x1f8);
void ElementCalcText(void*,CDC*);
void ElementMode(void*,BOOL);
void DestroyScalarMap(void*);
void ConstructPopupMenuBarTail(void*);
void DestroyPopupMenuBarTail(void*);
void ConstructGroup(void*,void* const*);
void DestroyGroup(void*);
void ConstructEmbeddedElement(void*,void* const*,size_t,bool);
void DestroyEmbeddedElement(void*,bool);
}
extern void* const g_retailVft_CMFCRibbonPanel[];
extern void* const g_retailVft_CMFCRibbonCategory[];
extern void* const g_retailVft_CMFCRibbonMainPanel[];
extern void* const g_retailVft_CMFCRibbonBar[];
extern void* const g_retailVft_CMFCRibbonStatusBar[];
extern void* const g_retailVft_CMFCRibbonPanelMenuBar[];
extern void* const g_retailVft_CMFCRibbonPanelMenu[];
extern void* const g_retailVft_CMFCRibbonMiniToolBar[];
extern void* const g_retailVft_CMFCRibbonKeyTip[];
extern void* const g_retailVft_CMFCRibbonRichEditCtrl[];
extern void* const g_retailVft_CRibbonCategoryScroll[];
extern void* const g_retailVft_CMFCRibbonTab[];
extern void* const g_retailVft_CMFCRibbonLaunchButton[];
extern void* const g_retailVft_CMFCRibbonDefaultPanelButton[];

extern void* const g_retailVft_CMFCRibbonButtonsGroup[];
extern void* const g_retailVft_CMFCRibbonQuickAccessToolBar[];
extern void* const g_retailVft_CMFCRibbonTabsGroup[];
extern void* const g_retailVft_CMFCRibbonCaptionButton[];

extern void* const g_retailVft_CMFCRibbonInfo[];

extern void* const g_retailVft_CScrollBar[];

extern void* const g_retailVft_CMFCRibbonSeparator[];
