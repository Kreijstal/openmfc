#include "detail/RetailVisualVtables.h"
#include <new>
#include <cstdlib>
#include <cstring>
#include <cstdint>

extern "C" void* impl___0CMFCVisualManagerBitmapCache__QEAA_XZ(void*);
extern "C" void impl___1CMFCVisualManagerBitmapCache__UEAA_XZ(void*);

// Retail cache exports already construct the two embedded array specializations
// with their complete tables. Native members share that lifecycle.
CMFCVisualManagerBitmapCache::CMFCVisualManagerBitmapCache() {
    impl___0CMFCVisualManagerBitmapCache__QEAA_XZ(this);
}
CMFCVisualManagerBitmapCache::~CMFCVisualManagerBitmapCache() {
    impl___1CMFCVisualManagerBitmapCache__UEAA_XZ(this);
}
// Retail map construction is inlined in both visual-manager constructors.
CMFCVisualActivationMap::CMFCVisualActivationMap() : m_pHashTable(nullptr),m_nHashTableSize(17),m_nCount(0),m_pFreeList(nullptr),m_pBlocks(nullptr),m_nBlockSize(10) {}
CMFCVisualActivationMap::~CMFCVisualActivationMap() {
    RemoveAll();
}
void CMFCVisualActivationMap::RemoveAll() {
    std::free(m_pHashTable); m_pHashTable=nullptr;
    m_nCount=0; m_pFreeList=nullptr;
    while (m_pBlocks) { void* next=*static_cast<void**>(m_pBlocks); std::free(m_pBlocks); m_pBlocks=next; }
}

namespace {
// afxtempl.h CMap::CAssoc extends CPair. The lookup at retail 0x1bfec
// compares hash +0x18 and key +0, then follows next +0x10.
struct ActivationAssoc { HWND key; BOOL value; ActivationAssoc* next; UINT hash; };
static_assert(sizeof(ActivationAssoc)==0x20,"retail activation association");
static_assert(offsetof(ActivationAssoc,next)==0x10,"retail association chain");
static_assert(offsetof(ActivationAssoc,hash)==0x18,"retail association hash");
UINT ActivationHash(HWND window) {
    const auto key=static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(window));
    UINT hash=static_cast<UINT>(key%127773)*16807u-static_cast<UINT>(key/127773)*2836u;
    if (hash&0x80000000u) hash+=0x7fffffffu;
    return hash;
}
}
BOOL VisualActivationFlag(const CMFCVisualActivationMap& map,HWND window) {
    const UINT hash=ActivationHash(window);
    if (map.m_pHashTable) {
        auto* assoc=static_cast<ActivationAssoc*>(map.m_pHashTable[hash%map.m_nHashTableSize]);
        for (;assoc;assoc=assoc->next) if (assoc->hash==hash && assoc->key==window) return assoc->value;
    }
    return TRUE;
}
extern "C" void impl__AfxThrowMemoryException__YAXXZ();
static void SetVisualActivationFlag(CMFCVisualActivationMap& map,HWND window,BOOL value) {
    const UINT hash=ActivationHash(window),bucket=hash%map.m_nHashTableSize;
    if (!map.m_pHashTable) {
        map.m_pHashTable=static_cast<void**>(std::calloc(map.m_nHashTableSize,sizeof(void*)));
        if (!map.m_pHashTable) { impl__AfxThrowMemoryException__YAXXZ(); return; }
    }
    for (auto* p=static_cast<ActivationAssoc*>(map.m_pHashTable[bucket]);p;p=p->next) {
        if (p->hash==hash && p->key==window) { p->value=value; return; }
    }
    if (!map.m_pFreeList) {
        void* block=std::malloc(sizeof(void*)+map.m_nBlockSize*sizeof(ActivationAssoc));
        if (!block) { impl__AfxThrowMemoryException__YAXXZ(); return; }
        *static_cast<void**>(block)=map.m_pBlocks; map.m_pBlocks=block;
        auto* nodes=reinterpret_cast<ActivationAssoc*>(static_cast<char*>(block)+sizeof(void*));
        for (INT_PTR i=map.m_nBlockSize;i>0;--i) {
            nodes[i-1].next=static_cast<ActivationAssoc*>(map.m_pFreeList); map.m_pFreeList=&nodes[i-1];
        }
    }
    auto* node=static_cast<ActivationAssoc*>(map.m_pFreeList);
    map.m_pFreeList=node->next; ++map.m_nCount;
    node->key=window; node->value=value; node->hash=hash;
    node->next=static_cast<ActivationAssoc*>(map.m_pHashTable[bucket]); map.m_pHashTable[bucket]=node;
}
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" int impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void*);
extern "C" int impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*,const CRuntimeClass*);
BOOL VisualDwmCompositionEnabled() {
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if (!*reinterpret_cast<BOOL*>(data)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data); *reinterpret_cast<BOOL*>(data)=TRUE; }
    return impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(data);
}
// Shared activation tail: Office2007 0x1a236b..0x1a2423; Windows7 0x1c468a.
BOOL ActivateVisualFrame(CMFCVisualManager* manager,CMFCVisualActivationMap& map,CWnd* window,BOOL active) {
    if (window->m_nFlags&0x20) active=TRUE;
    if (!::IsWindowEnabled(window->m_hWnd)) active=FALSE;
    auto ownerDraw=[&] { return reinterpret_cast<BOOL (*)(void*)>((*reinterpret_cast<void***>(manager))[127])(manager); };
    BOOL wasActive=FALSE,mdi=FALSE;
    if (ownerDraw()) {
        mdi=impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(window,CMDIFrameWnd::GetThisClass());
        wasActive=VisualActivationFlag(map,window->m_hWnd);
    }
    SetVisualActivationFlag(map,window->m_hWnd,active);
    ::SendMessageW(window->m_hWnd,WM_NCPAINT,0,0);
    if (ownerDraw() && mdi && wasActive!=active) {
        HWND mdiClient=*reinterpret_cast<HWND*>(reinterpret_cast<char*>(window)+0x1d8);
        ::RedrawWindow(mdiClient,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN);
    }
    return TRUE;
}

// CFont's default constructor is inline in retail. Office2007 (0x199c0e)
// and Windows7 (0x1bc2dc) install its table and clear m_hObject.
CFont::CFont() = default;
