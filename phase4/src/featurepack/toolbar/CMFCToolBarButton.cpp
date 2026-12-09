// CMFCToolBarButton — OpenMFC implementation.
// Sources: cbarcore.cpp, global_cmfctoolbarbutton_msvtbl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CSharedFileSupport.h"
#include "detail/CMFCToolBarButtonSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/CSharedFileSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <memory>
#include <string>

static_assert(sizeof(CMFCToolBarButton) == 0x88, "retail CMFCToolBarButton size");
static_assert(offsetof(CMFCToolBarButton, m_bUserButton) == 0x08, "m_bUserButton @0x08");
static_assert(offsetof(CMFCToolBarButton, m_bText) == 0x0c, "m_bText @0x0c");
static_assert(offsetof(CMFCToolBarButton, m_bImage) == 0x10, "m_bImage @0x10");
static_assert(offsetof(CMFCToolBarButton, m_bWrap) == 0x14, "m_bWrap @0x14");
static_assert(offsetof(CMFCToolBarButton, m_bWholeText) == 0x18, "m_bWholeText @0x18");
static_assert(offsetof(CMFCToolBarButton, m_bTextBelow) == 0x1c, "m_bTextBelow @0x1c");
static_assert(offsetof(CMFCToolBarButton, m_nID) == 0x24, "m_nID @0x24");
static_assert(offsetof(CMFCToolBarButton, m_nStyle) == 0x28, "m_nStyle @0x28");
static_assert(offsetof(CMFCToolBarButton, m_dwdItemData) == 0x30, "m_dwdItemData @0x30");
static_assert(offsetof(CMFCToolBarButton, m_iImage) == 0x48, "m_iImage @0x48");
static_assert(offsetof(CMFCToolBarButton, m_iUserImage) == 0x4c, "m_iUserImage @0x4c");
static_assert(offsetof(CMFCToolBarButton, m_bLocked) == 0x50, "m_bLocked @0x50");
static_assert(offsetof(CMFCToolBarButton, m_bDisableFill) == 0x58, "m_bDisableFill @0x58");
static_assert(offsetof(CMFCToolBarButton, m_bExtraSize) == 0x5c, "m_bExtraSize @0x5c");
static_assert(offsetof(CMFCToolBarButton, m_bHorz) == 0x60, "m_bHorz @0x60");
static_assert(offsetof(CMFCToolBarButton, m_bVisible) == 0x64, "m_bVisible @0x64");
static_assert(offsetof(CMFCToolBarButton, m_rect) == 0x68, "m_rect @0x68");
static_assert(offsetof(CMFCToolBarButton, m_sizeText) == 0x78, "m_sizeText @0x78");
static_assert(offsetof(CMFCToolBarButton, m_pWndParent) == 0x80, "m_pWndParent @0x80");


// Definitions are in core/runtime/CObjectTypeChecks.cpp and
// featurepack/toolbar/RuntimeClasses.cpp, respectively.
extern "C" BOOL MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();

// ---- exported thunks the bodies below call (definitions cited per line) ----
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();                       // core/app/CurrentApplication.cpp
extern "C" CWnd* MS_ABI impl__GetMainWnd_CWinThread__UEAAPEAVCWnd__XZ(CWinThread* pThis);      // core/app/CWinThreadVirtualDispatch.cpp
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();                              // detail/MfcExceptionsSupport.cpp
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(unsigned int nID);   // featurepack/CMFC_misc_stubs.cpp
extern "C" int  MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(unsigned int nID, wchar_t* lpszBuf, unsigned int nMaxBuf);
extern "C" int  MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
    CString* pString, const wchar_t* lpszFullString, int iSubString, wchar_t chSep);
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;                         // featurepack/CMFC_misc_stubs.cpp
extern "C" void* MS_ABI impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(const void* pThis, UINT uiCmdId);   // customize/CUserToolsManager.cpp
extern "C" unsigned char impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A[56];             // toolbar/CMFCToolBar.cpp
extern "C" std::uint16_t impl__m_cFormat_CMFCToolBarButton__2GA;                                // toolbar/StaticData.cpp (0x3be1d4)
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;                                // toolbar/StaticData.cpp (0x3be35c)
extern "C" std::int32_t impl__m_bAltCustomizeMode_CMFCToolBar__1HA;                             // toolbar/StaticData.cpp (0x3be36c)
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;                              // core/runtime/StaticData.cpp (0x3be3c0)
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager* pThis, CDC* pDC, CMFCToolBarButton* pButton, CRect rect, int nState);   // visualmanager/CMFCVisualManager.cpp
extern "C" CMFCToolBarButton* MS_ABI impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(const CMFCToolBar* pThis, int iIndex);   // toolbar/Thunks.cpp
extern "C" int MS_ABI impl__GetCount_CMFCToolBar__QEBAHXZ(const CMFCToolBar* pThis);           // toolbar/Thunks.cpp
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;                                    // featurepack/CMFC_misc_stubs.cpp (0x3be1b8)
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();     // core/frame/CFrameWndEx.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();  // core/frame/CMDIFrameWndEx.cpp
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* self);
extern "C" void MS_ABI impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CFrameWnd* pThis, unsigned int nID, CString* rMessage);                              // core/frame/CFrameWnd.cpp
extern "C" CFrameWnd* MS_ABI impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ(CFrameWnd* self);
extern "C" int MS_ABI impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(
    unsigned int uiCmd, CString* str, CFrameWnd* pWndFrame, int bIsDefaultFrame);              // customize/CKeyboardManager.cpp
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* self, RECT* rectangle);
extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace {

// --- virtual dispatch ------------------------------------------------------
// The calls below use retail slots on external objects. Some later virtuals
// still require explicit dispatch to a base implementation on OpenMFC objects.
bool IsOwnObject(const void* pObject) {
    const void* vptr = *reinterpret_cast<const void* const*>(pObject);
    const unsigned char* base = reinterpret_cast<const unsigned char*>(&__ImageBase);
    const IMAGE_NT_HEADERS* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
        base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const unsigned char* p = static_cast<const unsigned char*>(vptr);
    return p >= base && p < base + nt->OptionalHeader.SizeOfImage;
}
template <typename Fn>
Fn VSlot(const void* pObject, int nSlot) {
    void* const* vtbl = *reinterpret_cast<void* const* const*>(pObject);
    return reinterpret_cast<Fn>(vtbl[nSlot]);
}

// CMFCToolBarButton::GetHwnd() -- vslot 16 (+0x80); inline base: return NULL.
HWND VGetHwnd(const CMFCToolBarButton* p) {
    if (IsOwnObject(p)) return nullptr;
    typedef HWND (MS_ABI* Fn)(const CMFCToolBarButton*);
    return VSlot<Fn>(p, 16)(p);
}
// CMFCToolBarButton::SetImage(int) -- vslot 50 (+0x190).
void VSetImage(CMFCToolBarButton* p, int iImage);   // defined after the exported body
// CFrameWnd::GetMessageString -- vslot 95 (+0x2f8); CFrameWnd::GetActiveFrame -- vslot 94 (+0x2f0).
void VGetMessageString(const CFrameWnd* p, UINT nID, CString& str) {
    if (IsOwnObject(p)) {
        impl__GetMessageString_CFrameWnd__UEBAXIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(p, nID, &str);
        return;
    }
    typedef void (MS_ABI* Fn)(const CFrameWnd*, UINT, CString*);
    VSlot<Fn>(p, 0x2f8 / 8)(p, nID, &str);
}
CFrameWnd* VGetActiveFrame(CFrameWnd* p) {
    if (IsOwnObject(p)) return impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ(p);
    typedef CFrameWnd* (MS_ABI* Fn)(CFrameWnd*);
    return VSlot<Fn>(p, 0x2f0 / 8)(p);
}

// AfxGetMainWnd(), inlined by retail as AfxGetModuleThreadState() (0x133a20)
// ->m_pCurrentWinThread (+0x8) and its GetMainWnd() (vslot 31, +0xf8); here
// through the AfxGetThread / GetMainWnd thunks (customize/CMFCWindowsManagerDialog.cpp).
CWnd* MainWnd() {
    CWinThread* pThread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    return pThread != nullptr ? impl__GetMainWnd_CWinThread__UEAAPEAVCWnd__XZ(pThread) : nullptr;
}

// CMFCVisualManager::GetInstance() (inline, outlined at 0x9774): the exported
// ?m_pVisManager@ static.  DEVIATION (as toolbar/CMFCToolBar.cpp's
// DrawSeparator): the lazy creation of the default manager is not reproduced.
CMFCVisualManager* VisualManager() {
    return static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
}

// afxUserToolsManager->FindTool(uiCmd) (the inline range test + list walk
// at 0x15e3d7 / 0x15c986 is what the exported FindTool body does).
void* FindUserTool(UINT uiCmd) {
    void* pMgr = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
    return pMgr != nullptr ? impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(pMgr, uiCmd) : nullptr;
}

template <typename T> T ReadAt(const void* p, std::size_t off) {
    T v; std::memcpy(&v, static_cast<const unsigned char*>(p) + off, sizeof v); return v;
}

// CMFCToolBar::GetDefaultImage(uiID) (inline): m_DefaultImages.Lookup()
// (0x2f610) whose GetAssocAt (0x236e0) is:
//     nHashValue = HashKey(key): ldiv((long)key, 127773);
//                  r = 16807 * rem - 2836 * quot; if (r < 0) r += 0x7fffffff;
//     bucket = nHashValue % m_nHashTableSize (+0x10); table at +0x08;
//     walk pAssoc->pNext (+0x08) for nHashValue (+0x10) == and key (+0x00) ==;
// value at +0x04.  Same transcription as toolbar/CMFCToolBarButtonCustomizeDialog.cpp
// (a zero table size is "not found" instead of retail's division fault).
int DefaultImage(UINT uiID) {
    const unsigned char* pMap = impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A;
    const unsigned char* const* pHashTable = ReadAt<const unsigned char* const*>(pMap, 0x08);
    const UINT nHashTableSize = ReadAt<UINT>(pMap, 0x10);
    const ldiv_t hv = std::ldiv(static_cast<long>(static_cast<int>(uiID)), 127773L);
    std::uint32_t r = static_cast<std::uint32_t>(16807u * static_cast<std::uint32_t>(hv.rem)) -
                      static_cast<std::uint32_t>(2836u * static_cast<std::uint32_t>(hv.quot));
    if (static_cast<std::int32_t>(r) < 0) r += 0x7fffffffu;
    const UINT nHashValue = r;
    if (nHashTableSize == 0 || pHashTable == nullptr) return -1;
    for (const unsigned char* pAssoc = pHashTable[nHashValue % nHashTableSize]; pAssoc != nullptr;
         pAssoc = ReadAt<const unsigned char*>(pAssoc, 0x08)) {
        if (ReadAt<UINT>(pAssoc, 0x10) == nHashValue && ReadAt<UINT>(pAssoc, 0x00) == uiID) {
            return ReadAt<int>(pAssoc, 0x04);
        }
    }
    return -1;
}

// The "prompt\ntooltip" string resource lookup retail inlines in
// ResetImageToDefault / ExportToMenuButton:
//     HINSTANCE h = AfxFindStringResourceHandle(nID);      // 0x2aee00
//     if (h && strMessage.LoadString(h, nID)               // 0x0db70
//         && strMessage.GetLength() > 0
//         && (iOffset = strMessage.Find(L'\n')) != -1)     // wcschr
//         strResult = strMessage.Mid(iOffset + 1);         // 0x12a80
bool TooltipFromResource(UINT nID, CString& strResult) {
    HINSTANCE hInst = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(nID));
    if (hInst == nullptr) return false;
    CString strMessage;
    if (!strMessage.LoadString(hInst, nID) || strMessage.GetLength() <= 0) return false;
    const int iOffset = strMessage.Find(L'\n');
    if (iOffset == -1) return false;
    strResult = strMessage.Mid(iOffset + 1, strMessage.GetLength() - (iOffset + 1));
    return true;
}

constexpr UINT kTbbsSeparator = 0x00000001u;   // TBBS_SEPARATOR
constexpr UINT kTbbsChecked   = 0x00010000u;   // TBBS_CHECKED
constexpr UINT kTbbsPressed   = 0x00020000u;   // TBBS_PRESSED
constexpr UINT kTbbsDisabled  = 0x00040000u;   // TBBS_DISABLED

} // namespace

// Retail exports a CString object at mfc140u data RVA 0x3c32a0; afxstr.h models
// CString with its ABI-compatible single data pointer.
static_assert(sizeof(CString) == sizeof(void*), "CString export object is one pointer");
// Symbol: ?m_strClipboardFormatName@CMFCToolBarButton@@2V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@A
extern "C" CString MS_ABI impl__m_strClipboardFormatName_CMFCToolBarButton__2V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A = {};

// Symbol: ?SetClipboardFormatName@CMFCToolBarButton@@SAXPEB_W@Z
void CMFCToolBarButton::SetClipboardFormatName(const wchar_t* lpszName) {
    if (!lpszName || impl__m_cFormat_CMFCToolBarButton__2GA) AfxThrowInvalidArgException();
    m_strClipboardFormatName = lpszName;
    impl__m_strClipboardFormatName_CMFCToolBarButton__2V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A = lpszName;
}
CString CMFCToolBarButton::m_strClipboardFormatName;
BOOL CMFCToolBarButton::m_bWrapText = TRUE;
BOOL CMFCToolBarButton::m_bUpdateImages = FALSE;
// ---- named exports: real bodies (flip the weak null stubs to real behavior) ----
void CMFCToolBarButton::Serialize(CArchive& archive) {
    tbb_Serialize(this, &archive);
}
// Symbol: ?Serialize@CMFCToolBarButton@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarButton__UEAAXAEAVCArchive___Z(void* pThis, CArchive* ar) {
    if (pThis && ar) static_cast<CMFCToolBarButton*>(pThis)->CMFCToolBarButton::Serialize(*ar);
}
void CMFCToolBarButton::CopyFrom(const CMFCToolBarButton& source) {
    tbb_CopyFrom(this, &source);
}

// Symbol: ?CopyFrom@CMFCToolBarButton@@UEAAXAEBV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarButton__UEAAXAEBV1__Z(void* pThis, const CMFCToolBarButton* src) {
    tbb_CopyFrom((CMFCToolBarButton*)pThis, src);
}
// Symbol: ?CompareWith@CMFCToolBarButton@@UEBAHAEBV1@@Z
extern "C" int MS_ABI impl__CompareWith_CMFCToolBarButton__UEBAHAEBV1__Z(const void* pThis, const CMFCToolBarButton* other) {
    return tbb_CompareWith((const CMFCToolBarButton*)pThis, other);
}
// Symbol: ?SetImage@CMFCToolBarButton@@UEAAXH@Z
extern "C" void MS_ABI impl__SetImage_CMFCToolBarButton__UEAAXH_Z(void* pThis, int iImage) {
    tbb_SetImage((CMFCToolBarButton*)pThis, iImage);
}
namespace {
void VSetImage(CMFCToolBarButton* p, int iImage) {
    if (IsOwnObject(p)) { impl__SetImage_CMFCToolBarButton__UEAAXH_Z(p, iImage); return; }
    typedef void (MS_ABI* Fn)(CMFCToolBarButton*, int);
    VSlot<Fn>(p, 50)(p, iImage);
}
} // namespace

// Retail mfc140u RVA 0x15e3b0, transcribed:
//     if (m_bUserButton || (int)m_nID <= 0) return;
//     if (afxUserToolsManager != NULL && afxUserToolsManager->FindTool(m_nID) != NULL)
//         return;                                         // a user tool keeps its own image
//     BOOL bWasImage = m_bImage;
//     int iImage;
//     if (CMFCToolBar::m_DefaultImages.Lookup(m_nID, iImage) && iImage >= 0) {   // 0x3b1f90, 0x2f610
//         SetImage(iImage);                               // vslot 50 (+0x190)
//     } else if (bWasImage) {
//         m_bText = TRUE; m_bImage = FALSE;               // one QWORD store of 1 at +0x0c
//         if (m_strText.IsEmpty())
//             <m_strText = tooltip part of string resource m_nID>   // see TooltipFromResource
//     }
// (The earlier "base class: no-op" note came from a wine probe of a button
// whose command had no default image and no prior image; the retail body is
// the one above.)
// Symbol: ?ResetImageToDefault@CMFCToolBarButton@@UEAAXXZ
extern "C" void MS_ABI impl__ResetImageToDefault_CMFCToolBarButton__UEAAXXZ(void* pThis) {
    auto* p = static_cast<CMFCToolBarButton*>(pThis);
    if (p->m_bUserButton || static_cast<int>(p->m_nID) <= 0) return;
    if (FindUserTool(p->m_nID) != nullptr) return;
    const BOOL bWasImage = p->m_bImage;
    const int iImage = DefaultImage(p->m_nID);
    if (iImage >= 0) {
        VSetImage(p, iImage);
        return;
    }
    if (!bWasImage) return;
    p->m_bText = TRUE;
    p->m_bImage = FALSE;
    if (p->m_strText.IsEmpty()) {
        CString strText;
        if (TooltipFromResource(p->m_nID, strText)) p->m_strText = strText;
    }
}

// Retail mfc140u .data RVA 0x3b20c8: a live 56-byte CList<UINT, UINT>
// (vfptr, m_pNodeHead +0x08, m_pNodeTail +0x10, m_nCount +0x18, m_pNodeFree,
// m_pBlocks, m_nBlockSize = 10; node = {pNext +0x00, pPrev +0x08, data +0x10}).
// OpenMFC's CList<UINT, UINT> template (include/openmfc/afx.h) is that native
// representation (its static_assert pins sizeof 0x38 and the node order), so
// the export is the real object, constructed by the C++ dynamic initialiser
// with the default block size 10 as retail's constant initialiser is.
// Symbol: ?m_lstProtectedCommands@CMFCToolBarButton@@1V?$CList@II@@A
extern "C" CList<UINT, UINT> impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A;
CList<UINT, UINT> impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A(10);
static_assert(sizeof(CList<UINT, UINT>) == 0x38, "retail CList<UINT,UINT> is 56 bytes");

// The OLE archive stores a runtime class followed by the button's Serialize data.
CMFCToolBarButton* CMFCToolBarButton::CreateFromOleData(COleDataObject* pDataObject) {
    if (!pDataObject) AfxThrowInvalidArgException();
    const CLIPFORMAT format = GetClipboardFormat();
    if (!pDataObject->IsDataAvailable(format)) AfxThrowInvalidArgException();

    try {
        std::unique_ptr<CFile> file(pDataObject->GetFileData(format));
        if (!file) return nullptr;

        CArchive archive(file.get(), CArchive::load | CArchive::bNoFlushOnDelete);
        CRuntimeClass* type = archive.ReadClass(RUNTIME_CLASS(CMFCToolBarButton));
        std::unique_ptr<CMFCToolBarButton> button(static_cast<CMFCToolBarButton*>(type->CreateObject()));
        if (!button) return nullptr;

        button->Serialize(archive);
        archive.Close();
        return button.release();
    } catch (CException* error) {
        error->Delete();
        return nullptr;
    } catch (const std::bad_alloc&) {
        return nullptr;
    }
}

// Symbol: ?CreateFromOleData@CMFCToolBarButton@@SAPEAV1@PEAVCOleDataObject@@@Z
extern "C" CMFCToolBarButton* MS_ABI impl__CreateFromOleData_CMFCToolBarButton__SAPEAV1_PEAVCOleDataObject___Z(
    COleDataObject* dataObject) {
    return CMFCToolBarButton::CreateFromOleData(dataObject);
}

// Retail mfc140u RVA 0x15e140, transcribed:
//     if (m_strText.IsEmpty() && m_nID != 0)
//         <menuButton.m_strText (+0x38) = tooltip part of string resource m_nID>
//     return TRUE;
// Symbol: ?ExportToMenuButton@CMFCToolBarButton@@UEBAHAEAVCMFCToolBarMenuButton@@@Z
extern "C" BOOL MS_ABI impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z(
    const void* pThis, CMFCToolBarMenuButton* pMenuButton) {
    const auto* p = static_cast<const CMFCToolBarButton*>(pThis);
    if (p->m_strText.IsEmpty() && p->m_nID != 0) {
        CString strText;
        if (TooltipFromResource(p->m_nID, strText)) {
            reinterpret_cast<CMFCToolBarButton*>(pMenuButton)->m_strText = strText;
        }
    }
    return TRUE;
}

extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;
extern "C" int impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" int impl__m_bAltCustomizeMode_CMFCToolBar__1HA;
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" void* MS_ABI impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(const void*, UINT);
extern "C" void MS_ABI impl__DrawToolIcon_CUserTool__QEAAXPEAVCDC__AEBVCRect___Z(void*, CDC*, const CRect*);
extern "C" void MS_ABI impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z(
    CMFCVisualManager*, CDC*, CMFCToolBarButton*, CRect, int);

namespace {
constexpr UINT kPaintChecked = UINT(TBSTATE_CHECKED) << 16;
constexpr UINT kPaintPressed = UINT(TBSTATE_PRESSED) << 16;
constexpr UINT kPaintDisabled = UINT(TBSTATE_ENABLED) << 16;
constexpr UINT kPaintIndeterminate = UINT(TBSTATE_INDETERMINATE) << 16;

CMFCVisualManager* ToolbarPaintManager() {
    return static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
}

CMFCVisualManager::AFX_BUTTON_STATE ToolbarPaintState(const CMFCToolBarButton& button, BOOL hot, BOOL customize) {
    if (!customize) {
        if (hot) return CMFCVisualManager::ButtonsIsHighlighted;
        if (button.m_nStyle & (kPaintChecked | kPaintPressed)) return CMFCVisualManager::ButtonsIsPressed;
    }
    return CMFCVisualManager::ButtonsIsRegular;
}

struct ToolbarLabel {
    std::wstring text;
    size_t mnemonic = std::wstring::npos;
};

ToolbarLabel ParseToolbarLabel(const CMFCToolBarButton& button) {
    ToolbarLabel label;
    const auto* text = static_cast<const wchar_t*>(button.m_strText);
    for (size_t i = 0; text && text[i]; ++i) {
        if (text[i] == L'&' && !(button.m_nStyle & TBSTYLE_NOPREFIX)) {
            if (!text[i + 1]) break;
            if (text[i + 1] != L'&' && label.mnemonic == std::wstring::npos)
                label.mnemonic = label.text.size();
            ++i;
        }
        label.text.push_back(text[i]);
    }
    return label;
}

SIZE ToolbarTextExtent(HDC dc, const std::wstring& label) {
    SIZE size{};
    if (dc && !label.empty())
        ::GetTextExtentPoint32W(dc, label.data(), static_cast<int>(label.size()), &size);
    return size;
}

void PaintVerticalToolbarText(HDC dc, const CRect& bounds, const CMFCToolBarButton& button, BOOL noCues) {
    const auto label = ParseToolbarLabel(button);
    if (label.text.empty()) return;
    LOGFONTW logFont{};
    if (!::GetObjectW(::GetCurrentObject(dc, OBJ_FONT), sizeof(logFont), &logFont)) return;
    const SIZE textSize = ToolbarTextExtent(dc, label.text);
    const int x = bounds.left + (bounds.Width() - textSize.cy) / 2;
    const int y = bounds.bottom - (std::max)(0, (bounds.Height() - static_cast<int>(textSize.cx)) / 2);
    SIZE prefix{}, mnemonic{};
    const bool underline = !noCues && label.mnemonic < label.text.size();
    if (underline) {
        ::GetTextExtentPoint32W(dc, label.text.data(), static_cast<int>(label.mnemonic), &prefix);
        ::GetTextExtentPoint32W(dc, label.text.data() + label.mnemonic, 1, &mnemonic);
    }
    logFont.lfEscapement = logFont.lfOrientation = 900;
    const HFONT font = ::CreateFontIndirectW(&logFont);
    if (!font) return;
    const auto old = ::SelectObject(dc, font);
    if (old) {
        ::SetTextAlign(dc, TA_LEFT | TA_TOP | TA_NOUPDATECP);
        ::TextOutW(dc, x, y, label.text.data(), static_cast<int>(label.text.size()));
        if (underline) {
            const int lineX = x + textSize.cy - 1;
            const int lineY = y - prefix.cx;
            const HPEN pen = ::CreatePen(PS_SOLID, 1, ::GetTextColor(dc));
            if (pen) {
                const auto oldPen = ::SelectObject(dc, pen);
                if (oldPen) {
                    ::MoveToEx(dc, lineX, lineY, nullptr);
                    ::LineTo(dc, lineX, lineY - mnemonic.cx);
                    ::SelectObject(dc, oldPen);
                }
                ::DeleteObject(pen);
            }
        }
        ::SelectObject(dc, old);
    }
    ::DeleteObject(font);
}
} // namespace

// Symbol: ?FillInterior@CMFCToolBarButton@@IEAAXPEAVCDC@@AEBVCRect@@HH@Z
extern "C" void MS_ABI impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(
    void* self, CDC* dc, const CRect* bounds, BOOL hot, BOOL)
{
    auto* button = static_cast<CMFCToolBarButton*>(self);
    if (!button || !dc || !dc->GetSafeHdc() || !bounds || bounds->IsRectEmpty() || button->m_bDisableFill)
        return;
    const bool customize = impl__m_bCustomizeMode_CMFCToolBar__1HA &&
        !impl__m_bAltCustomizeMode_CMFCToolBar__1HA && !button->m_bLocked;
    const auto state = ToolbarPaintState(*button, hot, customize);
    if (auto* visual = ToolbarPaintManager()) {
        impl__OnFillButtonInterior_CMFCVisualManager__UEAAXPEAVCDC__PEAVCMFCToolBarButton__VCRect__W4AFX_BUTTON_STATE_1__Z(
            visual, dc, button, *bounds, state);
    } else if (!customize && (button->m_nStyle & (kPaintChecked | kPaintIndeterminate))) {
        ::FillRect(dc->GetSafeHdc(), *bounds, ::GetSysColorBrush(COLOR_BTNFACE));
    }
}

BOOL CMFCToolBarButton::ExportToMenuButton(CMFCToolBarMenuButton& button) const {
    return impl__ExportToMenuButton_CMFCToolBarButton__UEBAHAEAVCMFCToolBarMenuButton___Z(this, &button);
}

// Retail mfc140u RVA 0x15eab0 returns zero unless the button is visible and
// has a nonempty rect, then returns the inverse of style bit 0.
// Symbol: ?GetAccCount@CMFCToolBarButton@@UEAAHXZ
extern "C" int MS_ABI impl__GetAccCount_CMFCToolBarButton__UEAAHXZ(void* pThis) {
    const auto* pButton = static_cast<const CMFCToolBarButton*>(pThis);
    if (!pButton->m_bVisible || ::IsRectEmpty(static_cast<const RECT*>(pButton->m_rect))) return 0;
    return (pButton->m_nStyle & 1u) == 0 ? 1 : 0;
}

CLIPFORMAT CMFCToolBarButton::GetClipboardFormat() {
    auto& format = impl__m_cFormat_CMFCToolBarButton__2GA;
    if (format == 0) {
        CString name = impl__m_strClipboardFormatName_CMFCToolBarButton__2V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__A;
        if (name.IsEmpty()) {
            name.Format(L"ToolbarButton%p", static_cast<void*>(AfxGetMainWnd()));
        }
        format = static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(name));
        if (format == 0) AfxThrowInvalidArgException();
    }
    return format;
}

// Symbol: ?GetClipboardFormat@CMFCToolBarButton@@SAGXZ
extern "C" CLIPFORMAT MS_ABI impl__GetClipboardFormat_CMFCToolBarButton__SAGXZ() {
    return CMFCToolBarButton::GetClipboardFormat();
}

// Retail mfc140u RVA 0x15c0c0 clears m_bUserButton/m_bText at +0x08, stores
// m_bImage=TRUE and m_bWrap=FALSE together at +0x10, and leaves m_bIsHidden untouched.
// Symbol: ?Initialize@CMFCToolBarButton@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCToolBarButton__IEAAXXZ(void* pThis) {
    auto* pButton = static_cast<CMFCToolBarButton*>(pThis);
    pButton->m_bImage = TRUE;
    pButton->m_bWrap = FALSE;
    pButton->m_nID = 0;
    pButton->m_iImage = -1;
    pButton->m_iUserImage = -1;
    pButton->m_bUserButton = FALSE;
    pButton->m_bText = FALSE;
    pButton->m_bTextBelow = FALSE;
    pButton->m_bLocked = FALSE;
    pButton->m_dwdItemData = 0;
    pButton->m_bWholeText = TRUE;
    ::SetRectEmpty(static_cast<RECT*>(pButton->m_rect));
    pButton->m_sizeText.cx = 0;
    pButton->m_sizeText.cy = 0;
    pButton->m_bDisableFill = FALSE;
    pButton->m_bHorz = TRUE;
    pButton->m_bVisible = TRUE;
    pButton->m_pWndParent = nullptr;
}

// Retail mfc140u RVA 0x15e5d0, transcribed:
//     CMFCToolBar* pToolBar = DYNAMIC_DOWNCAST(CMFCToolBar, m_pWndParent);   // 0x3b15f8
//     if (pToolBar == NULL || pToolBar->m_pCustomizeBtn == this) return FALSE;   // +0x1300
//     BOOL bIsFirst = TRUE;
//     for (int i = 0; i < pToolBar->m_Buttons.GetCount(); i++) {             // +0x11a0
//         CMFCToolBarButton* pButton = pToolBar->GetButton(i);               // 0x14fe00
//         if (pButton == this) return bIsFirst;
//         if (pButton->IsVisible())                                         // +0x64
//             bIsFirst = pButton->m_bWrap || (pButton->m_nStyle & TBBS_SEPARATOR)
//                        || pButton->GetHwnd() != NULL;                     // vslot 16 (+0x80)
//     }
//     return FALSE;
// Symbol: ?IsFirstInGroup@CMFCToolBarButton@@UEBAHXZ
extern "C" BOOL MS_ABI impl__IsFirstInGroup_CMFCToolBarButton__UEBAHXZ(const void* pThis) {
    const auto* p = static_cast<const CMFCToolBarButton*>(pThis);
    CWnd* pParent = p->m_pWndParent;
    if (pParent == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pParent, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ()))
        return FALSE;
    const CMFCToolBar* pToolBar = reinterpret_cast<const CMFCToolBar*>(pParent);
    if (pToolBar->m_pCustomizeBtn == p) return FALSE;
    BOOL bIsFirst = TRUE;
    for (int i = 0; i < impl__GetCount_CMFCToolBar__QEBAHXZ(pToolBar); i++) {
        const CMFCToolBarButton* pButton = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pToolBar, i);
        if (pButton == p) return bIsFirst;
        if (pButton->m_bVisible) {
            bIsFirst = (pButton->m_bWrap || (pButton->m_nStyle & kTbbsSeparator) != 0 || VGetHwnd(pButton) != nullptr) ? TRUE : FALSE;
        }
    }
    return FALSE;
}

// Retail mfc140u RVA 0x15e680, transcribed:
//     CMFCToolBar* pToolBar = DYNAMIC_DOWNCAST(CMFCToolBar, m_pWndParent);
//     if (pToolBar == NULL || pToolBar->m_pCustomizeBtn == this) return FALSE;
//     int nCount = pToolBar->m_Buttons.GetCount();
//     if (pToolBar->m_pCustomizeBtn != NULL) nCount--;
//     BOOL bIsLast = TRUE;
//     for (int i = nCount - 1; i >= 0; i--) {
//         CMFCToolBarButton* pButton = pToolBar->GetButton(i);
//         if (pButton == this) return bIsLast || m_bWrap;          // pButton->m_bWrap (+0x14)
//         if (pButton->IsVisible())
//             bIsLast = (pButton->m_nStyle & TBBS_SEPARATOR) || pButton->GetHwnd() != NULL;
//     }
//     return FALSE;
// Symbol: ?IsLastInGroup@CMFCToolBarButton@@UEBAHXZ
extern "C" BOOL MS_ABI impl__IsLastInGroup_CMFCToolBarButton__UEBAHXZ(const void* pThis) {
    const auto* p = static_cast<const CMFCToolBarButton*>(pThis);
    CWnd* pParent = p->m_pWndParent;
    if (pParent == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pParent, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ()))
        return FALSE;
    const CMFCToolBar* pToolBar = reinterpret_cast<const CMFCToolBar*>(pParent);
    if (pToolBar->m_pCustomizeBtn == p) return FALSE;
    int nCount = impl__GetCount_CMFCToolBar__QEBAHXZ(pToolBar);
    if (pToolBar->m_pCustomizeBtn != nullptr) nCount--;
    BOOL bIsLast = TRUE;
    for (int i = nCount - 1; i >= 0; i--) {
        const CMFCToolBarButton* pButton = impl__GetButton_CMFCToolBar__QEBAPEAVCMFCToolBarButton__H_Z(pToolBar, i);
        if (pButton == p) return (bIsLast || pButton->m_bWrap) ? TRUE : FALSE;
        if (pButton->m_bVisible) {
            bIsLast = ((pButton->m_nStyle & kTbbsSeparator) != 0 || VGetHwnd(pButton) != nullptr) ? TRUE : FALSE;
        }
    }
    return FALSE;
}

SIZE CMFCToolBarButton::OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) {
    m_sizeText = CSize(0, 0);
    if (!m_bVisible || m_bIsHidden) return {};
    SIZE size{defaultSize.cx, defaultSize.cy};
    if (m_nStyle & TBSTYLE_SEP) {
        if (horizontal) size.cx = m_iImage > 0 ? m_iImage : 8;
        else size.cy = 8;
        return size;
    }
    const bool hasImage = m_bImage && GetImage() >= 0;
    if (!hasImage) {
        if (horizontal) size.cx = 0;
        else size.cy = 0;
    }
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || m_strText.IsEmpty()) return size;
    if (m_bTextBelow && horizontal) {
        CRect bounds(0, 0, (std::max)(0, defaultSize.cx) * 3, defaultSize.cy);
        const UINT prefix = m_nStyle & TBSTYLE_NOPREFIX ? DT_NOPREFIX : 0;
        ::DrawTextW(hdc, m_strText, m_strText.GetLength(), bounds,
                    DT_CALCRECT | DT_CENTER | DT_WORDBREAK | prefix);
        m_sizeText = CSize(bounds.Width() + 6, bounds.Height());
        size.cx = (std::max)(size.cx, static_cast<LONG>(m_sizeText.cx)) + 12;
        size.cy += m_sizeText.cy + 1;
    } else if (m_bText) {
        const SIZE extent = ToolbarTextExtent(hdc, ParseToolbarLabel(*this).text);
        const LONG span = extent.cx + (hasImage ? 6 : 9);
        if (horizontal) size.cx += span;
        else size.cy += span;
    }
    return size;
}

// Symbol: ?OnCalculateSize@CMFCToolBarButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    void* self, SIZE* result, CDC* dc, const SIZE* defaultSize, BOOL horizontal)
{
    if (result) {
        *result = self && defaultSize ? static_cast<CMFCToolBarButton*>(self)->CMFCToolBarButton::OnCalculateSize(
            dc, CSize(defaultSize->cx, defaultSize->cy), horizontal) : SIZE{};
    }
    return result;
}

// Retail mfc140u RVA 0x15e570 stores the parent and clears m_bExtraSize, then tests
// CMFCToolBar RTTI and calls virtual slot +0x6c8. No MSVC-layout CMFCToolBar
// vtable is defined in this tree, so this uses afxtoolbar.h:174's base TRUE result
// and deliberately does not dispatch derived overrides.
// Symbol: ?OnChangeParentWnd@CMFCToolBarButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(
    void* pThis, CWnd* pWndParent) {
    auto* pButton = static_cast<CMFCToolBarButton*>(pThis);
    pButton->m_bExtraSize = FALSE;
    pButton->m_pWndParent = pWndParent;
    if (pWndParent != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pWndParent, impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ())) {
        pButton->m_bExtraSize = TRUE;
    }
}

void CMFCToolBarButton::OnChangeParentWnd(CWnd* parent) {
    impl__OnChangeParentWnd_CMFCToolBarButton__UEAAXPEAVCWnd___Z(this, parent);
}

void CMFCToolBarButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
                              BOOL horizontal, BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || !m_bVisible || m_bIsHidden || (m_nStyle & TBSTYLE_SEP) || bounds.IsRectEmpty()) return;
    const int saved = ::SaveDC(hdc);
    if (!saved) return;
    ::IntersectClipRect(hdc, bounds.left, bounds.top, bounds.right, bounds.bottom);

    const bool disabled = !customize && (m_nStyle & kPaintDisabled) != 0;
    const bool pressed = !customize && (m_nStyle & (kPaintPressed | kPaintChecked)) != 0;
    const bool below = horizontal && m_bTextBelow && !m_strText.IsEmpty();
    const bool label = !m_strText.IsEmpty() && (m_bText || below);
    const auto state = ToolbarPaintState(*this, hot, customize);
    impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(this, dc, &bounds, hot, FALSE);

    void* userTool = nullptr;
    if (m_bImage && impl__afxUserToolsManager__3PEAVCUserToolsManager__EA)
        userTool = impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(
            impl__afxUserToolsManager__3PEAVCUserToolsManager__EA, m_nID);
    const int index = GetImage();
    const bool indexed = images && m_bImage && index >= 0 && index < images->GetCount();
    CSize image = indexed ? images->GetImageSize(TRUE) : CSize(0, 0);
    if (indexed && (image.cx <= 0 || image.cy <= 0)) image = images->GetImageSize();
    if (userTool && (image.cx <= 0 || image.cy <= 0))
        image = CSize(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));

    const UINT prefix = m_nStyle & TBSTYLE_NOPREFIX ? DT_NOPREFIX : 0;
    const BOOL hideCues = m_pWndParent && m_pWndParent->GetSafeHwnd() &&
        (::SendMessageW(m_pWndParent->GetSafeHwnd(), WM_QUERYUISTATE, 0, 0) & UISF_HIDEACCEL);
    const UINT cues = hideCues ? DT_HIDEPREFIX : 0;
    CRect text = bounds;
    text.DeflateRect(3, 2);
    if (below) {
        CRect measured(0, 0, text.Width(), 0);
        ::DrawTextW(hdc, m_strText, m_strText.GetLength(), measured,
                    DT_CALCRECT | DT_WORDBREAK | DT_CENTER | prefix);
        text.top = (std::max)(text.top, text.bottom - measured.Height());
    }

    if (userTool || indexed) {
        int x = bounds.left + (bounds.Width() - image.cx) / 2;
        int y = bounds.top + (bounds.Height() - image.cy) / 2;
        if (below) y = bounds.top + (std::max)(0, (text.top - bounds.top - image.cy) / 2);
        else if (label && horizontal) {
            x = text.left;
            text.left = x + image.cx + 3;
        } else if (label) {
            y = text.top;
            text.top = y + image.cy + 3;
        }
        if (pressed) { ++x; ++y; }
        if (userTool) {
            const CRect icon(x, y, x + image.cx, y + image.cy);
            impl__DrawToolIcon_CUserTool__QEAAXPEAVCDC__AEBVCRect___Z(userTool, dc, &icon);
        } else {
            images->Draw(dc, x, y, index, FALSE, disabled && grayDisabled,
                         !customize && (m_nStyle & kPaintIndeterminate), FALSE, !hot);
        }
    }

    if (label && !text.IsRectEmpty()) {
        if (pressed) text.OffsetRect(1, 1);
        ::SetBkMode(hdc, TRANSPARENT);
        ::SetTextColor(hdc, ::GetSysColor(disabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT));
        if (horizontal) {
            const UINT layout = below ? DT_CENTER | DT_WORDBREAK : DT_SINGLELINE | DT_VCENTER |
                (indexed || userTool ? DT_LEFT : DT_CENTER);
            ::DrawTextW(hdc, m_strText, m_strText.GetLength(), text, layout | prefix | cues | DT_END_ELLIPSIS);
        } else {
            PaintVerticalToolbarText(hdc, text, *this, hideCues);
        }
    }
    if (drawBorder && !disabled && state != CMFCVisualManager::ButtonsIsRegular) {
        if (auto* visual = ToolbarPaintManager()) {
            visual->CMFCVisualManager::OnDrawButtonBorder(dc, this, bounds, state);
        } else {
            RECT border{bounds.left, bounds.top, bounds.right, bounds.bottom};
            ::DrawEdge(hdc, &border, pressed ? BDR_SUNKENOUTER : BDR_RAISEDINNER, BF_RECT);
        }
    }
    ::RestoreDC(hdc, saved);
}

// Symbol: ?OnDraw@CMFCToolBarButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* self, CDC* dc, const CRect* bounds, CMFCToolBarImages* images,
    BOOL horizontal, BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled)
{
    if (self && bounds)
        static_cast<CMFCToolBarButton*>(self)->CMFCToolBarButton::OnDraw(dc, *bounds, images, horizontal, customize, hot,
                                                     drawBorder, grayDisabled);
}

extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize*);
extern "C" void* impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA;
extern "C" CMFCToolBarImages impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
extern "C" CMFCToolBarImages impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;

int CMFCToolBarButton::OnDrawOnCustomizeList(CDC* dc, const CRect& bounds, BOOL selected) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return 0;
    const int saved = ::SaveDC(hdc);
    if (!saved) return 0;
    ::IntersectClipRect(hdc, bounds.left, bounds.top, bounds.right, bounds.bottom);
    ::FillRect(hdc, bounds, ::GetSysColorBrush(selected ? COLOR_HIGHLIGHT : COLOR_WINDOW));

    const int index = GetImage();
    auto* images = m_bUserButton ?
        static_cast<CMFCToolBarImages*>(impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA) :
        &impl__m_MenuImages_CMFCToolBar__1VCMFCToolBarImages__A;
    if (!m_bUserButton && (index < 0 || index >= images->GetCount()))
        images = &impl__m_Images_CMFCToolBar__1VCMFCToolBarImages__A;
    CSize cell;
    impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&cell);
    const int width = cell.cx > 0 ? cell.cx : 16;
    const int height = cell.cy > 0 ? cell.cy : 15;
    const int imageSpace = width + 6;
    const int y = bounds.top + (std::max)(0, (bounds.Height() - height) / 2);
    const CRect glyph(bounds.left + 3, y, bounds.left + 3 + width, y + height);
    void* tool = nullptr;
    if (!m_bUserButton && impl__afxUserToolsManager__3PEAVCUserToolsManager__EA)
        tool = impl__FindTool_CUserToolsManager__QEBAPEAVCUserTool__I_Z(
            impl__afxUserToolsManager__3PEAVCUserToolsManager__EA, m_nID);
    if (tool) impl__DrawToolIcon_CUserTool__QEAAXPEAVCDC__AEBVCRect___Z(tool, dc, &glyph);
    else if (images && index >= 0 && index < images->GetCount())
        images->DrawEx(dc, glyph, index, 3, 3);

    CRect label = bounds;
    label.left += imageSpace;
    int used = imageSpace;
    if (!m_strText.IsEmpty() && !label.IsRectEmpty()) {
        ::SetBkMode(hdc, TRANSPARENT);
        ::SetTextColor(hdc, ::GetSysColor(selected ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
        const UINT prefix = m_nStyle & TBSTYLE_NOPREFIX ? DT_NOPREFIX : 0;
        ::DrawTextW(hdc, m_strText, m_strText.GetLength(), label, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | prefix);
        used += (std::min)(label.Width(), static_cast<int>(ToolbarTextExtent(hdc, ParseToolbarLabel(*this).text).cx));
    }
    ::RestoreDC(hdc, saved);
    return used;
}

// Symbol: ?OnDrawOnCustomizeList@CMFCToolBarButton@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    void* self, CDC* dc, const CRect* bounds, BOOL selected)
{
    return self && bounds ?
        static_cast<CMFCToolBarButton*>(self)->OnDrawOnCustomizeList(dc, *bounds, selected) : 0;
}

// Retail mfc140u RVA 0x15e070, transcribed:
//     CFrameWnd* pTopFrame = (pWnd == NULL) ? (CFrameWnd*)AfxGetMainWnd()
//                          : (g_pTopLevelFrame != NULL ? g_pTopLevelFrame : pWnd->GetTopLevelFrame());   // 0x3be1b8, 0x28e490
//     if (pTopFrame == NULL) return FALSE;
//     if (pTopFrame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))                // 0x2ee478
//         return pTopFrame->OnMenuButtonToolHitTest(this, pTI);             // vslot 127 (+0x3f8)
//     if (pTopFrame->IsKindOf(RUNTIME_CLASS(CFrameWndEx)))                   // 0x2e9210
//         return pTopFrame->OnMenuButtonToolHitTest(this, pTI);             // vslot 122 (+0x3d0)
//     (a third IsKindOf against the same CFrameWndEx descriptor follows; it can
//      never succeed after the second one failed)
//     return FALSE;
// OnMenuButtonToolHitTest is inline in afxframewndex.h:190 / afxmdiframewndex.h:263
// (`return FALSE;`) and has no export, so an OpenMFC frame answers FALSE and a
// client frame is dispatched through its retail slot.
// Symbol: ?OnToolHitTest@CMFCToolBarButton@@UEAAHPEBVCWnd@@PEAUtagTOOLINFOW@@@Z
extern "C" int MS_ABI impl__OnToolHitTest_CMFCToolBarButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z(
    void* pThis, const CWnd* pWnd, TOOLINFOW* pToolInfo) {
    CWnd* pTopFrame;
    if (pWnd == nullptr) {
        pTopFrame = MainWnd();
    } else {
        pTopFrame = static_cast<CWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
        if (pTopFrame == nullptr) pTopFrame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pWnd);
    }
    if (pTopFrame == nullptr) return FALSE;
    int nSlot = -1;
    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pTopFrame, impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ()))
        nSlot = 0x3f8 / 8;
    else if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pTopFrame, impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ()))
        nSlot = 0x3d0 / 8;
    if (nSlot < 0 || IsOwnObject(pTopFrame)) return FALSE;
    typedef BOOL (MS_ABI* Fn)(CWnd*, void*, TOOLINFOW*);
    return VSlot<Fn>(pTopFrame, nSlot)(pTopFrame, pThis, pToolInfo);
}

BOOL CMFCToolBarButton::PrepareDrag(COleDataSource& source) {
    if (!CanBeStored()) return TRUE;

    try {
        CSharedFile file(GMEM_MOVEABLE | GMEM_ZEROINIT);
        CArchive archive(&file, CArchive::store | CArchive::bNoFlushOnDelete);
        archive.WriteClass(GetRuntimeClass());
        Serialize(archive);
        archive.Close();

        const CLIPFORMAT format = GetClipboardFormat();
        std::unique_ptr<void, decltype(&::GlobalFree)> data(file.Detach(), ::GlobalFree);
        if (!data) return FALSE;
        source.CacheGlobalData(format, data.get());
        data.release();
        return TRUE;
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    } catch (const std::bad_alloc&) {
        return FALSE;
    }
}

BOOL CMFCToolBarButton::IsEditable() const {
    const UINT id = m_nID;
    return id - 0xe110 > 0xf && id - 0xf000 > 0x1ef &&
           static_cast<int>(id) < 0xff00 && id - 0xe210 > 0xf &&
           impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A.Find(id) == nullptr;
}

// Symbol: ?PrepareDrag@CMFCToolBarButton@@UEAAHAEAVCOleDataSource@@@Z
extern "C" BOOL MS_ABI impl__PrepareDrag_CMFCToolBarButton__UEAAHAEAVCOleDataSource___Z(
    CMFCToolBarButton* button, COleDataSource* source) {
    return button && source && button->CMFCToolBarButton::PrepareDrag(*source);
}

// Retail mfc140u RVA 0x15e730, transcribed:
//     data.Clear();                                         // afxaccessibility.h inline
//     CString strText = m_strText;
//     if (strText.IsEmpty() && m_nID != 0 && m_nID != (UINT)-1) {
//         CString strMessage;  TCHAR szFullText[256];
//         if (AfxLoadString(m_nID, szFullText, 256)          // 0x2af0b0
//             && AfxExtractSubString(strMessage, szFullText, 1, L'\n'))   // 0x2ae130
//             strText = strMessage;
//     }
//     data.m_strAccName = strText;  data.m_strAccName.Remove(L'&');     // 0x12370
//     data.m_strAccDefAction = L"Press";                    // 0x33d4e8
//     CFrameWnd* pParentFrame = pParent->GetParentFrame();   // 0x28e200
//     if (pParentFrame != NULL && pParentFrame->GetSafeHwnd() != NULL) {
//         CString strDescr;  pParentFrame->GetMessageString(m_nID, strDescr);   // vslot 95 (+0x2f8)
//         data.m_strDescription = strDescr;
//     }
//     CFrameWnd* pWndFrame = m_pWndParent->GetParentFrame();
//     CString strKeys;
//     if (pWndFrame != NULL &&
//         (CKeyboardManager::FindDefaultAccelerator(m_nID, strKeys, pWndFrame, TRUE) ||   // 0x74020
//          CKeyboardManager::FindDefaultAccelerator(m_nID, strKeys, pWndFrame->GetActiveFrame(), FALSE)))   // vslot 94 (+0x2f0)
//         data.m_strAccKeys = strKeys;
//     data.m_nAccHit = 1;
//     data.m_nAccRole = ROLE_SYSTEM_PUSHBUTTON;             // 0x2b
//     data.m_bAccState = STATE_SYSTEM_FOCUSABLE;            // 0x100000
//     if (m_nStyle & TBBS_CHECKED)  data.m_bAccState |= STATE_SYSTEM_CHECKED;       // 0x10
//     if (m_nStyle & TBBS_DISABLED) data.m_bAccState |= STATE_SYSTEM_UNAVAILABLE;   // 0x1
//     data.m_bAccState |= (m_nStyle & TBBS_PRESSED) ? STATE_SYSTEM_FOCUSED : STATE_SYSTEM_HOTTRACKED;   // 0x4 : 0x80
//     data.m_rectAccLocation = m_rect;
//     pParent->ClientToScreen(&data.m_rectAccLocation);    // 0x2a3310
//     return TRUE;
// Symbol: ?SetACCData@CMFCToolBarButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParent, CAccessibilityData* pData) {
    auto* p = static_cast<CMFCToolBarButton*>(pThis);
    CAccessibilityData& data = *pData;
    data.m_nAccRole = 0; data.m_bAccState = 0; data.m_nAccHit = 0;
    data.m_rectAccLocation.SetRect(0, 0, 0, 0);
    data.m_ptAccHit.x = 0; data.m_ptAccHit.y = 0;
    data.m_strAccName.Empty(); data.m_strAccValue.Empty(); data.m_strDescription.Empty();
    data.m_strAccKeys.Empty(); data.m_strAccHelp.Empty(); data.m_strAccDefAction.Empty();

    CString strText = p->m_strText;
    if (strText.IsEmpty() && p->m_nID != 0 && p->m_nID != static_cast<UINT>(-1)) {
        CString strMessage;
        wchar_t szFullText[256];
        if (impl__AfxLoadString__YAHIPEA_WI_Z(p->m_nID, szFullText, 256) &&
            impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
                &strMessage, szFullText, 1, L'\n')) {
            strText = strMessage;
        }
    }
    data.m_strAccName = strText;
    data.m_strAccName.Remove(L'&');
    data.m_strAccDefAction = L"Press";

    CFrameWnd* pParentFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pParent);
    if (pParentFrame != nullptr && pParentFrame->m_hWnd != nullptr) {
        CString strDescr;
        VGetMessageString(pParentFrame, p->m_nID, strDescr);
        data.m_strDescription = strDescr;
    }
    CFrameWnd* pWndFrame = p->m_pWndParent != nullptr
        ? impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(p->m_pWndParent) : nullptr;
    CString strKeys;
    if (pWndFrame != nullptr) {
        if (impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(
                p->m_nID, &strKeys, pWndFrame, TRUE) ||
            impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(
                p->m_nID, &strKeys, VGetActiveFrame(pWndFrame), FALSE)) {
            data.m_strAccKeys = strKeys;
        }
    }
    data.m_nAccHit = 1;
    data.m_nAccRole = 0x2b;           // ROLE_SYSTEM_PUSHBUTTON
    long state = 0x100000;            // STATE_SYSTEM_FOCUSABLE
    if (p->m_nStyle & kTbbsChecked) state |= 0x10;     // STATE_SYSTEM_CHECKED
    if (p->m_nStyle & kTbbsDisabled) state |= 0x1;     // STATE_SYSTEM_UNAVAILABLE
    state |= (p->m_nStyle & kTbbsPressed) ? 0x4 : 0x80;   // STATE_SYSTEM_FOCUSED : STATE_SYSTEM_HOTTRACKED
    data.m_bAccState = state;
    data.m_rectAccLocation = p->m_rect;
    impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pParent, static_cast<RECT*>(data.m_rectAccLocation));
    return TRUE;
}

// Symbol: ?SetProtectedCommands@CMFCToolBarButton@@SAXAEBV?$CList@II@@@Z
extern "C" void MS_ABI impl__SetProtectedCommands_CMFCToolBarButton__SAXAEBV__CList_II___Z(
    const CList<UINT, UINT>* commands) {
    if (!commands) AfxThrowInvalidArgException();
    auto& protectedCommands = impl__m_lstProtectedCommands_CMFCToolBarButton__1V__CList_II__A;
    if (commands == &protectedCommands) return;
    protectedCommands.RemoveAll();
    for (auto position = commands->GetHeadPosition(); position != nullptr;)
        protectedCommands.AddTail(commands->GetNext(position));
}
