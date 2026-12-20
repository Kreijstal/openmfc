#pragma once
// CMFCRibbonStatusBarPane's own retail members, kept in a this-keyed side table.
//
// Included only by featurepack/ribbon/CMFCRibbonStatusBarPane.cpp and
// featurepack/ribbon/CMFCRibbonStatusBar.cpp.  The clean-room
// CMFCRibbonStatusBarPane (include/openmfc/afxmfc.h) is a 32-byte-padded
// CMFCRibbonBaseElement, so the retail member block (afxribbonstatusbarpane.h,
// MSVC 14.51) cannot be addressed through the object itself:
//
//   +0x270 m_bIsStatic            +0x280 m_nAnimationIndex
//   +0x274 m_bIsExtended          +0x284 m_nAnimTimerID
//   +0x278 m_bIsTextTruncated     +0x288 m_nAnimationDuration
//   +0x27c m_nTextAlign           +0x28c m_dwAnimationStartTime
//   +0x290 m_strAlmostLargeText   +0x298 m_AnimImages (CMFCToolBarImages)
//
// plus the inherited CMFCRibbonButton::m_szMargin.cx (+0x190) that CommonInit,
// SetMargin and DrawRibbonText use.  The default values are the ones
// ?CommonInit@CMFCRibbonStatusBarPane@@IEAAXXZ (RVA 0x127ab0, mfc140u) stores,
// which every retail constructor runs.  The inline function-local statics give
// one table per process even though two translation units include this header.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <memory>
#include <mutex>
#include <unordered_map>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" void* MS_ABI impl___0CMFCToolBarImages__QEAA_XZ(void* pThis);   // featurepack/toolbar/CMFCToolBarImages.cpp
extern "C" void  MS_ABI impl___1CMFCToolBarImages__UEAA_XZ(void* pThis);   // featurepack/toolbar/CMFCToolBarImages.cpp

namespace openmfc { namespace ribbon_status_pane {

// The embedded m_AnimImages object, constructed / destroyed through the
// exported CMFCToolBarImages ctor/dtor thunks (the C++ members are not
// linkable from inside the DLL).
struct AnimImagesStorage {
    alignas(16) unsigned char bytes[sizeof(CMFCToolBarImages)];
    AnimImagesStorage() { impl___0CMFCToolBarImages__QEAA_XZ(bytes); }
    ~AnimImagesStorage() { impl___1CMFCToolBarImages__UEAA_XZ(bytes); }
    AnimImagesStorage(const AnimImagesStorage&) = delete;
    AnimImagesStorage& operator=(const AnimImagesStorage&) = delete;
    CMFCToolBarImages* Get() { return reinterpret_cast<CMFCToolBarImages*>(bytes); }
};

struct PaneFields {
    BOOL    bIsStatic = TRUE;             // CommonInit: movq $1,0x270 (also clears +0x274)
    BOOL    bIsExtended = FALSE;
    BOOL    bIsTextTruncated = FALSE;     // CommonInit: mov %rdx,0x278 (with +0x27c)
    int     nTextAlign = 0;               // TA_LEFT
    int     nAnimationIndex = -1;         // CommonInit: movl $-1,0x280
    UINT_PTR nAnimTimerID = 0;             // CommonInit: mov %edx,0x284
    UINT    nAnimationDuration = 0;       // CommonInit: mov %rdx,0x288 (with +0x28c)
    DWORD   dwAnimationStartTime = 0;
    CString strAlmostLargeText;
    HICON icon = nullptr;
    BOOL alphaBlend = FALSE;
    HWND parent = nullptr;
    int     cxMargin = 9;                 // CommonInit: movq $9,0x190 (m_szMargin = CSize(9,0))
    std::unique_ptr<AnimImagesStorage> animImages = std::make_unique<AnimImagesStorage>();
};

inline std::mutex& PaneFieldsMutex() {
    static std::mutex m;
    return m;
}

inline std::unordered_map<const void*, std::unique_ptr<PaneFields>>& PaneFieldsTable() {
    static std::unordered_map<const void*, std::unique_ptr<PaneFields>> t;
    return t;
}

// Returns the pane's fields, creating them with the CommonInit values on first
// use.  Entries are node-stable (unique_ptr), so the reference stays valid until
// ErasePaneFields runs from the pane's destructor.
inline PaneFields& FieldsOf(const void* pPane) {
    std::lock_guard<std::mutex> lock(PaneFieldsMutex());
    auto& slot = PaneFieldsTable()[pPane];
    if (!slot) slot = std::make_unique<PaneFields>();
    return *slot;
}

inline void ErasePaneFields(const void* pPane) {
    std::unique_ptr<PaneFields> doomed;
    {
        std::lock_guard<std::mutex> lock(PaneFieldsMutex());
        auto it = PaneFieldsTable().find(pPane);
        if (it == PaneFieldsTable().end()) return;
        doomed = std::move(it->second);
        PaneFieldsTable().erase(it);
    }
}

} } // namespace openmfc::ribbon_status_pane
