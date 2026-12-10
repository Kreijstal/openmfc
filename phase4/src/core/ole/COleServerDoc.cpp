#include "detail/OleDialogAbi.h"
// COleServerDoc — OpenMFC implementation.
// Sources: global_ole-2_impl.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "openmfc/afxdocob.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/COleCntrFrameWndSupport.h"
#include "detail/OleFeaturePackSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/ControlBarLayoutSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/WindowCreationSupport.h"
#include "detail/WincoreSupport.h"
#include <memory>
#include <utility>

// COleClientItem / COleServerDoc methods, wave 2 (ole-2). Every function here
// was decoded from the retail mfc140u export (ordinal -> RVA -> objdump, see
// /tmp/openmfc_remaining/disasm.py) rather than inferred, and the members
// touched are exactly the ones declared in include/openmfc/afxole.h.
//
// COleClientItem layout (per afxole.h, member names only):
//   m_pDocument@0x40 (CDocItem) m_pContainerDoc@0x48 m_lpObject@0x50
//   m_lpLink@0x58 m_lpInPlaceObject@0x60 m_nStatus@0x68 m_nDrawAspect@0x6C
//   m_pControlSite@0x70 m_lpFrame@0x78 m_lpDocFrame@0x80 m_bInPlaceActive@0x88
// COleServerDoc stores its client site in the tail because OpenMFC uses
// retail offset +0x230 for m_bEmbedded. Frame and DocObject pointers have
// their own slots in that tail.
//
// CORRECTION (wave-4 review, evidenced below): the labels originally written
// here had +0x230 and +0x250 the wrong way round.  +0x230 is the
// IOleClientSite* and +0x250 is the COleIPFrameWnd*.  Proof, all from the
// retail disassembly:
//   * OnDeactivate (mfc140.dll 0x266b30) passes *(this+0x250) as the argument
//     to DestroyInPlaceFrame (vtable byte offset 0x320, whose retail body is
//     ?DestroyInPlaceFrame@COleServerDoc@@MEAAXPEAVCOleIPFrameWnd@@@Z), and
//     passes *(this+0x230) to the QI helper 0x26ba50 with IID 0x2d7b68, then
//     calls slot 11 (IOleInPlaceSite::OnInPlaceDeactivate) on the result.
//   * XOleObject::GetClientSite (0x267420) returns *(subobject-0x48) with the
//     XOleObject sub-object at doc+0x278 (its prologue is
//     `lea -0x278(%rcx),%rbx`, see Close@XOleObject 0x267550), i.e. doc+0x230.
//   * GetMoniker (0x2650e0) calls slot 4 (IOleClientSite::GetMoniker) on
//     *(this+0x230).
// Every mislabelled per-function comment below has been corrected in place.
//
// RVA NAMESPACE WARNING.  The comments in this first block cite RVAs in
// **mfc140u.dll** (the Unicode retail DLL).  The wave-3 block further down
// cites RVAs in **mfc140.dll** (the MBCS retail DLL) -- that is the image the
// campaign's disas.py actually opens.  The two numbering spaces collide: e.g.
// 0x265ad0 is ActivateDocObject in mfc140u.dll but OnSaveEmbedding in
// mfc140.dll, and 0x266da0 is ActivateInPlace in mfc140u.dll but OnSetItemRects
// in mfc140.dll.  Always check which image a cited RVA belongs to.  The
// mfc140.dll RVAs for the functions commented in this first block are:
//   ActivateDocObject 0x264880   ActivateInPlace   0x265b50
//   CanCloseFrame     0x264e50   ConnectView       0x2664b0
//   CreateInPlaceFrame 0x266270  DeactivateAndUndo 0x266e90
//   DeleteContents    0x264710   DestroyInPlaceFrame 0x266360
//   DiscardUndoState  0x266ef0   GetDefaultAccelerator 0x2651c0
//   GetDefaultMenu    0x265190   GetFileTypeString 0x264e90
//   GetInterfaceHook  0x264830   GetItemClipRect   0x264bd0
//   GetItemPosition   0x264bb0   GetMoniker        0x2650e0
//   GetZoomFactor     0x264a80   NotifyAllItems    0x264950
//   OnSetHostNames    0x264ed0
//
// Kept in a global_*.cpp file so the build's AUTO_EXCLUDES pass drops the
// generated stubs for these symbols.

#include "openmfc/afxwin.h"
#include "openmfc/afxole.h"
#include "openmfc/afxstr.h"
#include "detail/CCmdTargetVirtualsSupport.h"

#include <ole2.h>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---- sibling impl_ exports (defined in other phase4/src/*.cpp) ----
extern "C" int MS_ABI impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z(
    CDocument* pThis, CFrameWnd* pFrameWnd);
// AfxMessageBox(UINT,UINT,UINT) — impl defined in strcore.cpp
// (mangled: ?AfxMessageBox@@YAHIII@Z)
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT nIDPrompt, UINT nType,
                                                    UINT nIDHelp);

// ---- forward declarations for impl_ functions defined later in this file ----
extern "C" void MS_ABI impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar);
extern "C" void MS_ABI impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar);

// ---- sibling thunks used by OnCloseDocument and the interface-part bodies
// ---- (each definition was read before being declared here) ----
extern "C" int MS_ABI impl__IsSearchAndOrganizeHandler_CDocument__QEBAHXZ(
    const CDocument* pThis);                                 // core/doc/CDocument.cpp
extern "C" void* MS_ABI impl__GetFirstViewPosition_CDocument__UEBAPEAU__POSITION__XZ(
    const CDocument* pThis);                                 // core/doc/Thunks.cpp
extern "C" void MS_ABI impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(
    COleLinkingDoc* pThis, int bVisible, int bRemoveRefs);   // core/ole/COleLinkingDoc.cpp
extern "C" void MS_ABI impl__OnCloseDocument_COleLinkingDoc__UEAAXXZ(
    COleLinkingDoc* pThis);                                  // core/ole/COleLinkingDoc.cpp
extern "C" long MS_ABI impl__IsDirty_XPersistFile_COleLinkingDoc__UEAAJXZ(
    void* pThisItf);                                         // core/ole/COleLinkingDoc.cpp
extern "C" IUnknown* MS_ABI impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(
    CCmdTarget* pThis, const void* iid);                     // core/runtime/CCmdTarget.cpp
extern "C" unsigned long MS_ABI impl__InternalRelease_CCmdTarget__QEAAKXZ(
    CCmdTarget* pThis);                                      // core/runtime/CCmdTarget.cpp
extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException*);
extern "C" int MS_ABI impl__OnQueryUpdateItems_COleServerItem__UEAAHXZ(
    COleServerItem* pThis);                                  // core/ole/COleServerItem.cpp
extern "C" void MS_ABI impl__OnUpdateItems_COleServerItem__UEAAXXZ(
    COleServerItem* pThis);                                  // core/ole/COleServerItem.cpp

namespace openmfc::detail::olecore {
struct ReleaseInterface {
    void operator()(IUnknown* value) const { value->Release(); }
};
template<class Interface>
using SiteRef = std::unique_ptr<Interface, ReleaseInterface>;

struct ServerInPlaceState {
    struct ControlBarFrame {
        std::unique_ptr<COleCntrFrameWnd> wrapper;
        bool resizing = false;
        bool reserved = false;
    };

    struct ReparentedView {
        HWND window = nullptr;
        RECT bounds{};
        LONG_PTR id = 0;
        bool wasActive = false;
    };

    SiteRef<IOleInPlaceSite> site;
    SiteRef<IOleInPlaceFrame> frame;
    SiteRef<IOleInPlaceUIWindow> document;
    ControlBarFrame mainBars;
    ControlBarFrame documentBars;
    BOOL uiActive = FALSE;
    BOOL activeObjectSet = FALSE;
    bool windowActive = false;
    ReparentedView reusedView;
};

struct ServerDocAccess {
    static COleIPFrameWnd* CreateFrame(COleServerDoc* doc, CWnd* parent) {
        return doc->COleServerDoc::CreateInPlaceFrame(parent);
    }
    static void DestroyFrame(COleServerDoc* doc, COleIPFrameWnd* frame) {
        doc->COleServerDoc::DestroyInPlaceFrame(frame);
    }
    static void SetItemRects(COleServerDoc* doc, LPCRECT position, LPCRECT clip) {
        doc->COleServerDoc::OnSetItemRects(position, clip);
    }
    static void OnDocWindowActivate(COleServerDoc* doc, BOOL active) {
        doc->COleServerDoc::OnDocWindowActivate(active);
    }
    static void NotifyDocWindowActivate(COleServerDoc* doc, BOOL active) {
        openmfc::ole_dialog_abi::Call<94,void>(doc,active);
    }
    static void ResizeBorder(COleServerDoc* doc, LPCRECT border, IOleInPlaceUIWindow* window, BOOL main) {
        doc->COleServerDoc::OnResizeBorder(border, window, main);
    }
    static void NotifyResizeBorder(COleServerDoc* doc, LPCRECT border, IOleInPlaceUIWindow* window, BOOL main) {
        openmfc::ole_dialog_abi::Call<101,void>(doc,border,window,main);
    }
    static void ShowControlBars(COleServerDoc* doc, CFrameWnd* frame, BOOL show) {
        doc->COleServerDoc::OnShowControlBars(frame, show);
    }
};
}

extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__SendInitialUpdate_CDocument__QEAAXXZ(CDocument*);
extern "C" void MS_ABI impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(COleDocument*,int,IStorage*);

extern void* const g_retailVft_CServerDoc_XPersistStorage[];
extern void* const g_retailVft_CServerDoc_XDataObject[];
namespace {
using openmfc::detail::olecore::ServerDocAccess;
using openmfc::detail::olecore::ServerInPlaceState;
using openmfc::detail::olecore::SiteRef;
// Retail COleServerDoc offsets used by the bodies that recover the document
// from `this` or read its in-place frame.  Each is read out of the mfc140u
// disassembly cited at its use; the part offsets are also the nOffset fields
// of COleServerDoc's retail interface map (mfc140u .rdata 0x330b18, entries at
// 0x34ea20: IPersistStorage +0x270, IOleObject +0x278, IOleWindow and
// IOleInPlaceObject +0x288) and of COleLinkingDoc's (0x3304a8, entries at
// 0x34e640: IPersist and IPersistFile +0x220).
constexpr size_t kOff_CCmdTarget_m_dwRef  = 0x08;   // `lock incl 0x8(%rbx)`; also pinned by
                                                    // static_assert in core/runtime/CCmdTarget.cpp
constexpr size_t kOff_m_pInPlaceFrame     = 0x250;  // COleIPFrameWnd*
constexpr size_t kOff_m_xPersistFile      = 0x220;  // COleLinkingDoc's XPersistFile part
constexpr size_t kOff_m_xPersistStorage   = 0x270;
constexpr size_t kOff_m_xOleObject        = 0x278;
constexpr size_t kOff_m_xDataObject      = 0x280;  // XDataObject prologue `lea -0x280(%rcx)` (GetData 0x269220)
constexpr size_t kOff_m_xOleInPlaceObject = 0x288;
constexpr size_t kOff_m_xOleInPlaceActiveObject = 0x290;
static_assert(sizeof(COleServerDoc) == 0x298, "OpenMFC COleServerDoc must be retail-sized (0x298)");
static_assert(offsetof(COleServerDoc, m_retailTail) +
                  offsetof(COleServerDoc::RetailTailStorage, m_xDataObjectVftable) == kOff_m_xDataObject);
static_assert(offsetof(COleServerDoc, m_retailTail) +
                  offsetof(COleServerDoc::RetailTailStorage, m_pInPlaceFrame) == kOff_m_pInPlaceFrame);

// {00000000-0000-0000-C000-000000000046}, read at mfc140u .rdata 0x2d9a58 (the
// operand OnCloseDocument passes to GetInterface), and
// {0000010B-0000-0000-C000-000000000046}, read at 0x2d9b38 (the operand
// XPersistStorage::IsDirty passes).  Spelled out so this unit needs no uuid lib.
const GUID kIID_IUnknown     = { 0x00000000, 0x0000, 0x0000, { 0xC0,0,0,0,0,0,0,0x46 } };
const GUID kIID_IPersistFile = { 0x0000010B, 0x0000, 0x0000, { 0xC0,0,0,0,0,0,0,0x46 } };

inline COleServerDoc* DocFromPart(void* pThisItf, size_t off) {
    return reinterpret_cast<COleServerDoc*>(static_cast<char*>(pThisItf) - off);
}
inline LONG volatile* RefWord(COleServerDoc* pDoc) {
    return reinterpret_cast<LONG volatile*>(reinterpret_cast<char*>(pDoc) + kOff_CCmdTarget_m_dwRef);
}
class InPlaceTransition {
public:
    explicit InPlaceTransition(BOOL& active) : active_(active), previous_(std::exchange(active, TRUE)) {}
    ~InPlaceTransition() { active_ = previous_; }
private:
    BOOL& active_;
    BOOL previous_;
};

SiteRef<IOleInPlaceSite> QueryInPlaceSite(IOleClientSite* client) {
    IOleInPlaceSite* site = nullptr;
    if (client) client->QueryInterface(IID_IOleInPlaceSite, reinterpret_cast<void**>(&site));
    return SiteRef<IOleInPlaceSite>(site);
}

std::unique_ptr<COleCntrFrameWnd> CreateContainerBarFrame(COleIPFrameWnd* frame, IOleWindow* window,
                                                         bool featurePack) {
    HWND handle = nullptr;
    if (!window || window->GetWindow(&handle) != S_OK || !::IsWindow(handle)) return {};
    std::unique_ptr<COleCntrFrameWnd> wrapper;
    if (featurePack) wrapper = std::make_unique<COleCntrFrameWndEx>(frame);
    else wrapper = std::make_unique<COleCntrFrameWnd>(frame);
    wrapper->m_hWnd = handle;
    return wrapper;
}

CDockingManager* InPlaceDockManager(CFrameWnd* frame) {
    return frame && frame->IsKindOf(COleCntrFrameWndEx::GetThisClass())
        ? &static_cast<COleCntrFrameWndEx*>(frame)->m_dockManager : nullptr;
}

bool HasInPlaceBars(COleCntrFrameWnd* frame) {
    if (!openmfc::detail::frame::ControlBars(frame).IsEmpty()) return true;
    auto* manager = InPlaceDockManager(frame);
    const auto* state = manager ? openmfc::detail::mfccore::FindDockingState(manager) : nullptr;
    return state && !state->panes.empty();
}

void LayoutInPlaceBars(COleCntrFrameWnd* frame, RECT* remaining, const RECT* available) {
    using namespace openmfc::detail::dock;
    const UINT mode = remaining ? CWnd::reposQuery : CWnd::reposDefault;
    RepositionControlBars(frame, 0, 0xffff, 0, mode, remaining, available, TRUE, frame);
    if (auto* manager = InPlaceDockManager(frame)) {
        RECT bounds{};
        if (!remaining) {
            RepositionControlBars(frame, 0, 0xffff, 0, CWnd::reposQuery, &bounds, available, TRUE, frame);
        } else {
            bounds = *remaining;
        }
        const RECT paneBounds = openmfc::detail::mfccore::LayoutInPlacePanes(manager, bounds, !remaining);
        if (remaining) *remaining = paneBounds;
    }
}

HRESULT InPlaceResult(HRESULT status) {
    return status == S_OK || FAILED(status) ? status : E_FAIL;
}

HRESULT GetInPlaceWindowContext(IOleInPlaceSite& site, ServerInPlaceState& state,
                                RECT& position, RECT& clip, OLEINPLACEFRAMEINFO& info) {
    IOleInPlaceFrame* frame = nullptr;
    IOleInPlaceUIWindow* document = nullptr;
    const HRESULT status = site.GetWindowContext(&frame, &document, &position, &clip, &info);
    state.frame.reset(frame);
    state.document.reset(document);
    if (status != S_OK) return InPlaceResult(status);
    return frame ? S_OK : E_FAIL;
}

bool ContainerVisible(const COleServerDoc* doc) { return doc->m_retailTail.m_bCntrVisible!=FALSE; }
void SetContainerVisible(const COleServerDoc* doc,BOOL visible) {
    const_cast<COleServerDoc*>(doc)->m_retailTail.m_bCntrVisible=visible;
}

void ReleaseClientSite(COleServerDoc* document) {
    auto*& current = document->m_retailTail.m_clientSite;
    auto* site = current;
    current = nullptr;
    if (site) site->Release();
}
} // namespace

//=============================================================================
// COleClientItem
//=============================================================================












//=============================================================================
// COleServerDoc
//=============================================================================
//
// The retail COleServerDoc carries its in-place frame, doc-frame, item rects,
// and doc-object server inside the region that OpenMFC leaves as padding (only
// m_bEmbedded is declared). Functions below that depend on that region return
// safe defaults and are marked TODO(clean-room).




















// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl__Enable_CCmdUI__UEAAXH_Z(CCmdUI* pThis, int enable);

// COleServerDoc::ActivateDocObject() — retail (0x265ad0):
//     if (m_pDocObjectServer@0x268) m_pDocObjectServer->ActivateDocObject();
// Symbol: ?ActivateDocObject@COleServerDoc@@QEAAXXZ
extern "C" void MS_ABI impl__ActivateDocObject_COleServerDoc__QEAAXXZ(
    COleServerDoc* pThis)
{
    if (pThis && pThis->m_retailTail.m_pDocObjectServer)
        pThis->m_retailTail.m_pDocObjectServer->ActivateDocObject();
}
// Symbol: ?ActivateInPlace@COleServerDoc@@QEAAHXZ
extern "C" int MS_ABI impl__ActivateInPlace_COleServerDoc__QEAAHXZ(COleServerDoc* document) {
    return document && document->ActivateInPlace();
}

BOOL COleServerDoc::ActivateInPlace() {
    auto& tail = m_retailTail;
    auto* client = tail.m_clientSite;
    if (!client) return FALSE;
    client->AddRef();
    SiteRef<IOleClientSite> clientRef(client);
    if (!tail.m_inPlaceState() || !tail.m_inPlaceState()->uiActive ||
        !tail.m_pInPlaceFrame || !::IsWindow(tail.m_pInPlaceFrame->m_hWnd)) {
        if (auto* server = tail.m_pDocObjectServer; server && server->m_pViewSite) {
            if (ActivateInPlace(server->m_pViewSite, true) != S_OK) return FALSE;
        } else {
            auto site = QueryInPlaceSite(client);
            if (ActivateInPlace(site.get(), false) != S_OK) return FALSE;
        }
    }
    client->ShowObject();
    return TRUE;
}

HRESULT COleServerDoc::ActivateInPlace(IOleInPlaceSite* site, bool docObject) {
    if (!site) return E_FAIL;
    auto& tail = m_retailTail;
    if (tail.m_inPlaceTransition()) return E_UNEXPECTED;
    site->AddRef();
    SiteRef<IOleInPlaceSite> siteRef(site);
    if (tail.m_inPlaceState() && (tail.m_inPlaceState()->site.get() != site ||
        (tail.m_pInPlaceFrame && !::IsWindow(tail.m_pInPlaceFrame->m_hWnd)))) openmfc::ole_dialog_abi::Call<92,void>(this);
    InPlaceTransition transition(tail.m_inPlaceTransition());

    const bool creating = tail.m_pInPlaceFrame == nullptr;
    auto activate = [&]() -> HRESULT {
        RECT position{}, clip{};
        OLEINPLACEFRAMEINFO info{};
        info.cb = sizeof(info);
        if (creating) {
            auto state = std::make_unique<ServerInPlaceState>();
            state->site = std::move(siteRef);
            if (!docObject) {
                const HRESULT allowed = site->CanInPlaceActivate();
                if (allowed != S_OK) return InPlaceResult(allowed);
            }
            const HRESULT activated = site->OnInPlaceActivate();
            if (activated != S_OK) return InPlaceResult(activated);
            tail.m_inPlaceState() = state.release();

            HWND parent=nullptr;
            const HRESULT gotWindow = site->GetWindow(&parent);
            if (FAILED(gotWindow)) return gotWindow;
            if (!::IsWindow(parent)) return E_FAIL;
            tail.m_pInPlaceFrame = openmfc::ole_dialog_abi::Call<99,COleIPFrameWnd*>(this,CWnd::FromHandle(parent));
            if (!tail.m_pInPlaceFrame) return E_FAIL;
        }

        auto& state = *tail.m_inPlaceState();
        if (state.uiActive) return S_OK;
        auto* frame = tail.m_pInPlaceFrame;
        if (creating && docObject) {
            const HRESULT status = GetInPlaceWindowContext(*site, state, position, clip, info);
            if (status != S_OK) return status;
        }

        const HRESULT ui = site->OnUIActivate();
        if (ui != S_OK) return InPlaceResult(ui);
        state.uiActive = TRUE;
        if (creating && !docObject) {
            const HRESULT status = GetInPlaceWindowContext(*site, state, position, clip, info);
            if (status != S_OK) return status;
        }

        if (creating) {
            if (!frame->OnCreateAggregates()) return E_FAIL;
            using namespace openmfc::detail::olecore;
            const bool featurePack = frame->IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
                frame->IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ());
            state.mainBars.wrapper = CreateContainerBarFrame(frame, state.frame.get(), featurePack);
            state.documentBars.wrapper = CreateContainerBarFrame(frame, state.document.get(), false);
            auto* mainBars = state.mainBars.wrapper.get();
            auto* documentBars = state.documentBars.wrapper.get();
            if (mainBars && documentBars && mainBars->m_hWnd == documentBars->m_hWnd) {
                state.documentBars.wrapper.reset();
                documentBars = mainBars;
            }
            frame->SetInPlaceControlBarFrames(mainBars, documentBars, state.document.get(), info);
            {
                openmfc::detail::colecntrframewnd::InPlaceBarCreation creatingBars(mainBars, documentBars);
                if (!frame->OnCreateControlBars(mainBars, documentBars)) return E_FAIL;
            }
            openmfc::ole_dialog_abi::Call<96,void>(this,&position, &clip);
        }
        if (!::IsWindow(frame->m_hWnd)) return E_FAIL;
        state.activeObjectSet = TRUE;
        auto* active = &tail.m_xOleInPlaceActiveObject;
        state.frame->SetActiveObject(active, GetTitle());
        if (state.document) state.document->SetActiveObject(active, GetTitle());
        const HRESULT menu = frame->InstallSharedMenu(state.frame.get(), docObject);
        if (menu != S_OK) return menu;
        state.windowActive = true;
        if (state.mainBars.wrapper) RecalcContainerControlBars(state.mainBars.wrapper.get());
        if (state.documentBars.wrapper) RecalcContainerControlBars(state.documentBars.wrapper.get());
        ::ShowWindow(frame->m_hWnd, SW_SHOWNA);
        if (auto* view = frame->GetActiveView()) ::SetFocus(view->m_hWnd);
        return S_OK;
    };

    HRESULT status = E_UNEXPECTED;
    try {
        status = activate();
    } catch (CException* error) {
        if (error) {
            status = impl__Process_COleException__SAJPEBVCException___Z(error);
            error->Delete();
        }
    } catch (const std::bad_alloc&) {
        status = E_OUTOFMEMORY;
    } catch (...) {
    }
    if (status != S_OK) {
        if (creating) DeactivateInPlace();
        else DeactivateInPlaceUI(FALSE);
    }
    return status;
}

// COleServerDoc::CanCloseFrame(CFrameWnd*) — retail (0x2660a0):
//     m_bInPlaceCloseDeactivate@0x244 = 1;
//     if (CDocument::CanCloseFrame(pFrameWnd)) return TRUE;
//     m_bInPlaceCloseDeactivate@0x244 = 0;
//     return FALSE;
// The 0x244 flag is not modeled; the base result is forwarded unchanged.
// Symbol: ?CanCloseFrame@COleServerDoc@@UEAAHPEAVCFrameWnd@@@Z
extern "C" int MS_ABI impl__CanCloseFrame_COleServerDoc__UEAAHPEAVCFrameWnd___Z(
    COleServerDoc* pThis, CFrameWnd* pFrameWnd)
{
    if (!pThis) return TRUE;
    // TODO(clean-room): retail also tracks the result in the unmodeled
    // m_bInPlaceCloseDeactivate flag (offset 0x244).
    return impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z(pThis, pFrameWnd);
}
// COleServerDoc::ConnectView(CWnd*, CView*) — retail (0x2676f0) connects the
// view's HWND into the frame/view machinery (SetWindowLong of the view
// association, then virtual OnActivateView on the frame and the view
// redirection helpers 0x28e200/0x29ed20). The frame/view machinery is not
// modeled; a no-op is the safe, type-correct body.
// Symbol: ?ConnectView@COleServerDoc@@IEAAXPEAVCWnd@@PEAVCView@@@Z
extern "C" void MS_ABI impl__ConnectView_COleServerDoc__IEAAXPEAVCWnd__PEAVCView___Z(
    COleServerDoc* pThis, CWnd* /*pWnd*/, CView* /*pView*/)
{
    if (!pThis) return;
    // TODO(clean-room): transcribed partially. Retail links the view to the
    // frame window and notifies the frame (virtual OnActivateView, vtable slot
    // 0x2B0); the frame/view association is not modeled.
}
// Symbol: ?CreateInPlaceFrame@COleServerDoc@@MEAAPEAVCOleIPFrameWnd@@PEAVCWnd@@@Z
extern "C" COleIPFrameWnd* MS_ABI
impl__CreateInPlaceFrame_COleServerDoc__MEAAPEAVCOleIPFrameWnd__PEAVCWnd___Z(
    COleServerDoc* document, CWnd* parent) {
    return document ? ServerDocAccess::CreateFrame(document, parent) : nullptr;
}

COleIPFrameWnd* COleServerDoc::CreateInPlaceFrame(CWnd* parent) {
    auto* documentTemplate = GetDocTemplate();
    if (!documentTemplate || !parent || !::IsWindow(parent->m_hWnd)) return nullptr;

    auto position = GetFirstViewPosition();
    auto* view = position ? GetNextView(position) : nullptr;
    const bool reuse = view && ::IsWindow(view->m_hWnd);
    auto* created = documentTemplate->CreateOleFrame(parent, this, !reuse);
    if (!created) return nullptr;
    openmfc::detail::WindowCreationOwner owner(created);
    if (!created->IsKindOf(RUNTIME_CLASS(COleIPFrameWnd))) return nullptr;
    auto* frame = static_cast<COleIPFrameWnd*>(created);
    if (!reuse) {
        auto* child = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetDlgItem(frame->m_hWnd, AFX_IDW_PANE_FIRST)));
        if (child && child->IsKindOf(RUNTIME_CLASS(CView))) {
            frame->SetActiveView(static_cast<CView*>(child), FALSE);
            static_cast<CView*>(child)->OnInitialUpdate();
        }
        return static_cast<COleIPFrameWnd*>(owner.Release());
    }

    ServerInPlaceState::ReparentedView saved;
    const HWND window = saved.window = view->m_hWnd;
    m_retailTail.m_pOrigParent=CWnd::FromHandle(::GetParent(window));
    m_retailTail.m_dwOrigStyle=static_cast<DWORD>(::GetWindowLongPtrW(window,GWL_STYLE));
    m_retailTail.m_dwOrigStyleEx=static_cast<DWORD>(::GetWindowLongPtrW(window,GWL_EXSTYLE));
    saved.id = ::GetWindowLongPtrW(window, GWLP_ID);
    ::GetWindowRect(window, &saved.bounds);
    ::MapWindowPoints(nullptr, (m_retailTail.m_pOrigParent?m_retailTail.m_pOrigParent->m_hWnd:nullptr), reinterpret_cast<POINT*>(&saved.bounds), 2);
    auto* previous = view->GetParentFrame();
    saved.wasActive = previous && previous->GetActiveView() == view;

    auto& tail = m_retailTail;
    if (!tail.m_inPlaceState()) tail.m_inPlaceState() = new ServerInPlaceState;
    ::SetLastError(0);
    if (!::SetParent(window, frame->m_hWnd) && ::GetLastError()) return nullptr;
    tail.m_inPlaceState()->reusedView = saved;
    if (saved.wasActive) previous->SetActivePreviewView(nullptr);
    ::SetWindowLongPtrW(window, GWL_STYLE, (m_retailTail.m_dwOrigStyle & ~(WS_POPUP | WS_BORDER)) | WS_CHILD);
    ::SetWindowLongPtrW(window, GWL_EXSTYLE, m_retailTail.m_dwOrigStyleEx & ~WS_EX_CLIENTEDGE);
    ::SetWindowLongPtrW(window, GWLP_ID, AFX_IDW_PANE_FIRST);
    frame->SetActiveView(view, FALSE);
    return static_cast<COleIPFrameWnd*>(owner.Release());
}
// COleServerDoc::DeactivateAndUndo() — retail (0x2680d0):
//     pSite = QueryInterface(m_lpClientSite@0x230, IID_IOleInPlaceSite);
//     if (pSite) { hr = pSite->DeactivateAndUndo(); pSite->Release();
//                  return SUCCEEDED(hr); }
//     return FALSE;
// Verified against mfc140.dll 0x266e90: `mov 0x230(%rcx),%rcx` feeds the QI
// helper 0x26ba50 with the IID at 0x2d7b68, then vtable slot 13 (0x68) is
// called and the result Release'd (slot 2).  m_lpClientSite is not modeled.
// Symbol: ?DeactivateAndUndo@COleServerDoc@@QEAAHXZ
extern "C" int MS_ABI impl__DeactivateAndUndo_COleServerDoc__QEAAHXZ(
    COleServerDoc* pThis)
{
    if (!pThis) return FALSE;
    // TODO(clean-room): transcribed partially. Retail asks the client site
    // (m_lpClientSite@0x230, queried for IID_IOleInPlaceSite) to
    // DeactivateAndUndo; the client-site member is not modeled.
    return FALSE;
}
// COleServerDoc::DeleteContents() — retail (0x265960) calls the base
// COleDocument::DeleteContents and then iterates the document's client items,
// deleting each. The base override and the item-list iteration are not modeled
// in OpenMFC (COleDocument does not declare DeleteContents); the closest base
// (CDocument::DeleteContents) is forwarded to.
// Symbol: ?DeleteContents@COleServerDoc@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_COleServerDoc__UEAAXXZ(
    COleServerDoc* pThis)
{
    if (!pThis) return;
    pThis->CDocument::DeleteContents();
    // TODO(clean-room): transcribed partially. Retail additionally iterates the
    // document's COleClientItem list and calls Delete(TRUE) on each; the item
    // list iteration is not modeled in OpenMFC.
}
// Symbol: ?DestroyInPlaceFrame@COleServerDoc@@MEAAXPEAVCOleIPFrameWnd@@@Z
extern "C" void MS_ABI impl__DestroyInPlaceFrame_COleServerDoc__MEAAXPEAVCOleIPFrameWnd___Z(
    COleServerDoc* document, COleIPFrameWnd* frame) {
    if (document) ServerDocAccess::DestroyFrame(document, frame);
}

void COleServerDoc::DestroyInPlaceFrame(COleIPFrameWnd* frame) {
    if (!frame) return;
    openmfc::detail::WindowCreationOwner owner(frame);
    if (auto* state = m_retailTail.m_inPlaceState()) {
        const auto saved = std::exchange(state->reusedView, {});
        const HWND view = saved.window;
        if (::IsWindow(view) && ::GetParent(view) == frame->m_hWnd && ::IsWindow((m_retailTail.m_pOrigParent?m_retailTail.m_pOrigParent->m_hWnd:nullptr))) {
            ::SetParent(view, (m_retailTail.m_pOrigParent?m_retailTail.m_pOrigParent->m_hWnd:nullptr));
            ::SetWindowLongPtrW(view, GWL_STYLE, m_retailTail.m_dwOrigStyle);
            ::SetWindowLongPtrW(view, GWL_EXSTYLE, m_retailTail.m_dwOrigStyleEx);
            ::SetWindowLongPtrW(view, GWLP_ID, saved.id);
            const auto& bounds = saved.bounds;
            ::SetWindowPos(view, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                           bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            ::ShowWindow(view, m_retailTail.m_dwOrigStyle & WS_VISIBLE ? SW_SHOWNA : SW_HIDE);
            if (saved.wasActive) {
                auto* wrapper = static_cast<CWnd*>(CWnd::FromHandlePermanent(view));
                if (wrapper && wrapper->IsKindOf(RUNTIME_CLASS(CView))) {
                    auto* originalView = static_cast<CView*>(wrapper);
                    if (auto* originalFrame = originalView->GetParentFrame())
                        originalFrame->SetActivePreviewView(originalView);
                }
            }
        }
    }
    frame->SetActivePreviewView(nullptr);
    if (::IsWindow(frame->m_hWnd)) frame->DestroyWindow();
}
// COleServerDoc::DiscardUndoState() — retail (mfc140u 0x268130 = mfc140
// 0x266ef0): mirror image of DeactivateAndUndo using
// IOleInPlaceSite::DiscardUndoState (vtable byte offset 0x60, slot 12) on
// m_lpClientSite@0x230.  m_lpClientSite is not modeled.
// Symbol: ?DiscardUndoState@COleServerDoc@@QEAAHXZ
extern "C" int MS_ABI impl__DiscardUndoState_COleServerDoc__QEAAHXZ(
    COleServerDoc* pThis)
{
    if (!pThis) return FALSE;
    // TODO(clean-room): transcribed partially. Retail asks the client site's
    // IOleInPlaceSite to DiscardUndoState; m_lpClientSite is not modeled.
    return FALSE;
}
// COleServerDoc::GetDefaultAccelerator() — retail (mfc140u 0x266410 = mfc140
// 0x2651c0):
//     void* pState = *(this+0x50);          // server-state object
//     if (pState == NULL) return NULL;
//     if (m_pInPlaceFrame@0x250 != NULL) return *(pState+0x90);
//     if (m_lpClientSite@0x230 != NULL) return *(pState+0x80);
//     return NULL;
// None of the three members is modeled; NULL is the safe default.
// Symbol: ?GetDefaultAccelerator@COleServerDoc@@MEAAPEAUHACCEL__@@XZ
extern "C" HACCEL MS_ABI impl__GetDefaultAccelerator_COleServerDoc__MEAAPEAUHACCEL____XZ(
    COleServerDoc* pThis)
{
    if (!pThis) return nullptr;
    // TODO(clean-room): transcribed partially. Retail picks the accelerator
    // out of the server-state object at retail offset 0x50, selecting on
    // m_pInPlaceFrame@0x250 / m_lpClientSite@0x230; not modeled.
    return nullptr;
}
// COleServerDoc::GetDefaultMenu() — retail (mfc140u 0x2663e0 = mfc140
// 0x265190): same shape as GetDefaultAccelerator but returns the menu handle
// (*(pState+0x88) when m_pInPlaceFrame@0x250 is set, *(pState+0x78) when only
// m_lpClientSite@0x230 is).  Not modeled; NULL is the safe default.
// Symbol: ?GetDefaultMenu@COleServerDoc@@MEAAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__GetDefaultMenu_COleServerDoc__MEAAPEAUHMENU____XZ(
    COleServerDoc* pThis)
{
    if (!pThis) return nullptr;
    // TODO(clean-room): transcribed partially. Retail picks the menu out of
    // the server-state object at retail offset 0x50, selecting on
    // m_pInPlaceFrame@0x250 / m_lpClientSite@0x230; not modeled.
    return nullptr;
}
// The base class leaves DocObject creation to derived server documents.
// Symbol: ?GetDocObjectServer@COleServerDoc@@MEAAPEAVCDocObjectServer@@PEAUIOleDocumentSite@@@Z
extern "C" CDocObjectServer* MS_ABI impl__GetDocObjectServer_COleServerDoc__MEAAPEAVCDocObjectServer__PEAUIOleDocumentSite___Z(
    COleServerDoc*, IOleDocumentSite*) {
    return nullptr;
}
CDocObjectServer* COleServerDoc::GetDocObjectServer(IOleDocumentSite* site) {
    return impl__GetDocObjectServer_COleServerDoc__MEAAPEAVCDocObjectServer__PEAUIOleDocumentSite___Z(this, site);
}
// COleServerDoc::GetFileTypeString(CString&) — retail (0x2660e0) fills the
// string from the server-state object at 0x50 (a virtual GetFileTypeString on
// it) and returns TRUE when the string is non-empty. The server-state object is
// not modeled, so FALSE (no string) is returned and the string left untouched.
// Symbol: ?GetFileTypeString@COleServerDoc@@MEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI
impl__GetFileTypeString_COleServerDoc__MEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COleServerDoc* pThis, CString& /*rString*/)
{
    if (!pThis) return 0;
    // TODO(clean-room): transcribed partially. Retail asks the server-state
    // object (retail offset 0x50) for the file type string; not modeled.
    return 0;
}
// An attached DocObject supplies interfaces while the owning document keeps
// its own IUnknown and controls the lifetime of the returned parts.
// Symbol: ?GetInterfaceHook@COleServerDoc@@MEAAPEAUIUnknown@@PEBX@Z
extern "C" IUnknown* MS_ABI impl__GetInterfaceHook_COleServerDoc__MEAAPEAUIUnknown__PEBX_Z(
    COleServerDoc* document, const void* iid)
{
    if (!document || !iid || *static_cast<const IID*>(iid) == IID_IUnknown) return nullptr;
    auto* server = document->m_retailTail.m_pDocObjectServer;
    return server ? server->GetInterface(iid) : nullptr;
}
IUnknown* COleServerDoc::GetInterfaceHook(const void* iid) {
    return impl__GetInterfaceHook_COleServerDoc__MEAAPEAUIUnknown__PEBX_Z(this, iid);
}
// Symbol: ?GetItemClipRect@COleServerDoc@@QEBAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetItemClipRect_COleServerDoc__QEBAXPEAUtagRECT___Z(
    const COleServerDoc* document, RECT* clip) {
    if (!clip) return;
    auto* frame = document ? document->m_retailTail.m_pInPlaceFrame : nullptr;
    *clip = frame ? frame->GetInPlaceClipRect() : RECT{};
}

// Symbol: ?GetItemPosition@COleServerDoc@@QEBAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetItemPosition_COleServerDoc__QEBAXPEAUtagRECT___Z(
    const COleServerDoc* document, RECT* position) {
    if (!position) return;
    auto* frame = document ? document->m_retailTail.m_pInPlaceFrame : nullptr;
    *position = frame ? frame->GetInPlacePosition() : RECT{};
}
// COleServerDoc::GetMoniker(OLEGETMONIKER) — retail (mfc140u 0x266330 = mfc140
// 0x2650e0):
//     LPOLECLIENTSITE pSite = m_lpClientSite@0x230;
//     if (pSite != NULL) {
//         LPMONIKER pmk = NULL;
//         pSite->GetMoniker(nAssign, OLEWHICHMK_OBJFULL /*3*/, &pmk);  // slot 4
//         return pmk;
//     }
//     return COleLinkingDoc::GetMoniker(nAssign);   // tail jmp 0x25cd80
// m_lpClientSite is not modeled, so the base (document-file moniker) path
// always applies — which is the retail fallback.
// Symbol: ?GetMoniker@COleServerDoc@@UEAAPEAUIMoniker@@W4tagOLEGETMONIKER@@@Z
extern "C" LPMONIKER MS_ABI impl__GetMoniker_COleServerDoc__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z(
    COleServerDoc* pThis, int nAssign)
{
    if (!pThis) return nullptr;
    // TODO(clean-room): transcribed partially. Retail, when it has a client
    // site, asks IOleClientSite::GetMoniker; without m_lpClientSite the base
    // COleLinkingDoc::GetMoniker result is returned.
    return pThis->COleLinkingDoc::GetMoniker(static_cast<OLEGETMONIKER>(nAssign));
}
// COleServerDoc::GetZoomFactor(SIZE*, SIZE*, const RECT*) const — retail
// (mfc140u 0x265cd0 = mfc140 0x264a80): with no in-place frame, both factors
// are set to 1 and FALSE is returned; with a frame, the factors are computed
// from the frame's rects (m_pInPlaceFrame@0x250). Only the no-frame branch is
// reproducible in OpenMFC.
// Symbol: ?GetZoomFactor@COleServerDoc@@QEBAHPEAUtagSIZE@@0PEBUtagRECT@@@Z
extern "C" int MS_ABI impl__GetZoomFactor_COleServerDoc__QEBAHPEAUtagSIZE__0PEBUtagRECT___Z(
    const COleServerDoc* pThis, tagSIZE* lpSizeNum, tagSIZE* lpSizeDen,
    const RECT* /*lpRect*/)
{
    if (!pThis) return FALSE;
    // m_pInPlaceFrame (retail offset 0x250) is not modeled, so the
    // "no frame" branch always applies.
    if (lpSizeNum) {
        lpSizeNum->cx = 1;
        lpSizeNum->cy = 1;
        if (lpSizeDen) {
            lpSizeDen->cx = 1;
            lpSizeDen->cy = 1;
        }
    }
    // TODO(clean-room): transcribed partially. Retail computes the zoom from
    // the in-place doc frame's item/clip rects when the frame exists.
    return FALSE;
}
// COleServerDoc::NotifyAllItems(OLE_NOTIFICATION, unsigned __int64) — retail
// (0x265ba0) iterates the document's COleServerItem list and calls each item's
// Notify(nCode, dwParam). The server-item list iteration is not modeled in
// OpenMFC, so a no-op is emitted.
// Symbol: ?NotifyAllItems@COleServerDoc@@IEAAXW4OLE_NOTIFICATION@@_K@Z
extern "C" void MS_ABI impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(
    COleServerDoc* pThis, int /*nCode*/, unsigned long long /*dwParam*/)
{
    if (!pThis) return;
    // TODO(clean-room): transcribed partially. Retail forwards to each
    // COleServerItem::Notify in the document's item list; the list is not
    // modeled in OpenMFC.
}
// Symbol: ?OnUpdateFileExit@COleServerDoc@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateFileExit_COleServerDoc__IEAAXPEAVCCmdUI___Z(COleServerDoc*, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
}
// Symbol: ?OnUpdateFileUpdate@COleServerDoc@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateFileUpdate_COleServerDoc__IEAAXPEAVCCmdUI___Z(COleServerDoc*, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
}
// Symbol: ?UpdateUsingHostObj@COleServerDoc@@IEAAXIPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__UpdateUsingHostObj_COleServerDoc__IEAAXIPEAVCCmdUI___Z(COleServerDoc*, unsigned int nID, CCmdUI* ui) {
    if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, TRUE);
    (void)nID;
}
BOOL& COleServerDoc::RetailTailStorage::m_inPlaceTransition() {
    auto* owner=reinterpret_cast<COleServerDoc*>(reinterpret_cast<BYTE*>(this)-0x230);
    return GetServerDocState(owner,true)->transition;
}
CDocObjectServer*& COleServerDoc::RetailTailStorage::m_ownedDocObjectServer() {
    auto* owner=reinterpret_cast<COleServerDoc*>(reinterpret_cast<BYTE*>(this)-0x230);
    return GetServerDocState(owner,true)->ownedServer;
}
ServerInPlaceState*& COleServerDoc::RetailTailStorage::m_inPlaceState() {
    auto* owner=reinterpret_cast<COleServerDoc*>(reinterpret_cast<BYTE*>(this)-0x230);
    return GetServerDocState(owner,true)->inPlaceState;
}
COleServerDoc::COleServerDoc()
    : COleLinkingDoc() {
    GetServerDocState(this, true);
    m_retailTail.m_xPersistStorageVftable=const_cast<void**>(g_retailVft_CServerDoc_XPersistStorage);
    m_retailTail.m_xDataObjectVftable=const_cast<void**>(g_retailVft_CServerDoc_XDataObject);
}
COleServerDoc::~COleServerDoc() {
    openmfc::ole_dialog_abi::RestoreDestructorVptr(this);
    COleServerDoc::OnDeactivate();
    if(auto* item=std::exchange(m_retailTail.m_pEmbeddedItem,nullptr))
        impl__ExternalRelease_CCmdTarget__QEAAKXZ(item);
    auto* active=m_retailTail.m_pDocObjectServer;
    if(active && active!=m_retailTail.m_ownedDocObjectServer())delete active;
    m_retailTail.m_pDocObjectServer = nullptr;
    delete std::exchange(m_retailTail.m_ownedDocObjectServer(), nullptr);
    ReleaseClientSite(this);
    ServerDocState* state = GetServerDocState(this, false);
    if (state) {
        for (COleServerItem* item : state->items()) {
            if (item && item->m_pServerDoc == this) item->m_pServerDoc = nullptr;
            if (item && item->m_pDocument == this) {
                auto pos=m_docItemList.Find(item);
                if(pos!=nullptr)m_docItemList.RemoveAt(pos);
                item->m_pDocument=nullptr;
            }
        }
    }
    RemoveServerDocState(this);
    SetContainerVisible(this, FALSE);
}
void COleServerDoc::NotifyChanged() {
    openmfc::ole_dialog_abi::Call<27,void>(this,TRUE);
    CDocument::UpdateAllViews(nullptr, 0, nullptr);
}
void COleServerDoc::NotifyClosed() {
    if (m_dwRegister || m_lpMoniker) Revoke();
}
void COleServerDoc::NotifyRename(const wchar_t* lpszNewName) {
    const wchar_t* newName = lpszNewName ? lpszNewName : L"";
    openmfc::ole_dialog_abi::Call<23,void>(this,newName);
    if (*newName) {
        openmfc::ole_dialog_abi::Call<24,void>(this,newName, FALSE);
        openmfc::ole_dialog_abi::Call<84,BOOL>(this,newName, FALSE);
    }
}
void COleServerDoc::NotifySaved() {
    openmfc::ole_dialog_abi::Call<27,void>(this,FALSE);
}
void COleServerDoc::SaveEmbedding() {
    const wchar_t* path = CDocument::GetPathName();
    if (path && *path) {
        openmfc::ole_dialog_abi::Call<34,BOOL>(this,path);
    } else {
        openmfc::ole_dialog_abi::Call<27,void>(this,FALSE);
    }
}
COleServerItem* COleServerDoc::GetEmbeddedItem() {
    // Retail RVA 0x265a40: lazy virtual creation, cached with an external ref.
    if(!m_retailTail.m_pEmbeddedItem) {
        auto* item=openmfc::ole_dialog_abi::Call<86,COleServerItem*>(this);
        m_retailTail.m_pEmbeddedItem=item;
        if(item)impl__ExternalAddRef_CCmdTarget__QEAAKXZ(item);
    }
    return m_retailTail.m_pEmbeddedItem;
}
COleServerItem* COleServerDoc::GetEmbeddedServerItem() { return COleServerDoc::GetEmbeddedItem(); }
COleServerItem* COleServerDoc::GetLinkedServerItem(const wchar_t* lpszItemName) {
    ServerDocState* state = GetServerDocState(this, false);
    if (!state || state->items().empty()) return nullptr;
    if (!lpszItemName || !*lpszItemName) return state->items().front();
    size_t index = ParseLinkedItemIndex(lpszItemName);
    if (index != 0 && index <= state->items().size()) return state->items()[index - 1];
    for (COleServerItem* item : state->items()) {
        if (!item) continue;
        COleServerDoc* itemDoc = item->GetDocument();
        const wchar_t* title = itemDoc ? itemDoc->GetTitle() : nullptr;
        if (title && wcscmp(title, lpszItemName) == 0) return item;
    }
    return state->items().size() == 1 ? state->items().front() : nullptr;
}
BOOL COleServerDoc::OnSetHostNames(const wchar_t* lpszHost, const wchar_t* lpszHostObj) {
    ServerDocState* state = GetServerDocState(this, true);
    if (state) {
        state->hostName = lpszHost ? lpszHost : L"";
        state->hostObjectName() = lpszHostObj ? lpszHostObj : L"";
    }
    return TRUE;
}
//=============================================================================
// COleServerDoc — wave 3
//
// Every symbol below was decoded from the retail export (mangled name -> RVA
// -> objdump), not inferred.  The image disassembled is the retail mfc140.dll
// shipped with VC 14.51; it is the MBCS build, so a few RVAs are cited from the
// `PEBD` (char) spelling of a method whose Unicode `PEB_W` spelling this file
// exports.  Only the string character type differs.
//
// METHOD NOTE (wave-4).  This block originally reported three symbols —
// OnExecOleCmd, OnReactivateAndUndo and XDataObject::GetCanonicalFormatEtc — as
// having "no RVA" and therefore undecodable, and left generated return values
// standing for all three.  That conclusion came from searching only
// mfc140_rva_symbols.json, which is built from the MBCS mfc140.dll.  All three
// resolve in the **Unicode** image: the campaign scratchpad also carries
// sym2rva_mfc140u.dll.json (14,103 symbols), and mfc140u.dll sits beside
// mfc140.dll in the redist directory, so it can be disassembled with plain
// objdump at base 0x180000000.  Two of the three turned out to return
// something other than the generated value, and both are corrected below.
// BEFORE DECLARING A SYMBOL UNDECODABLE, CHECK THE UNICODE MAP TOO.
//
// Retail member offsets established for this wave, from the disassembly:
//   +0x230  m_lpClientSite (IOleClientSite*).  Proved by
//           COleServerDoc::XOleObject::GetClientSite (0x267420): the
//           XOleObject sub-object sits at +0x278 (its METHOD_PROLOGUE does
//           `lea -0x278(%rcx)`), and GetClientSite hands out *(this-0x48)
//           = doc+0x230 after AddRef'ing it through vtable slot 1.
//   +0x250  m_pInPlaceFrame (COleIPFrameWnd*).  Proved by
//           COleServerDoc::OnDeactivate (0x266b30), which passes it as the
//           argument to DestroyInPlaceFrame (vtable slot 100 = 0x320).
//   COleDocument: +0x1c8 holds an IStorage* that OnNewEmbedding (0x265950)
//           AddRefs and swaps in and OnSaveEmbedding (0x265ad0) swaps in and
//           out — i.e. m_lpRootStg; +0x1d0 gates that swap (m_bCompoundFile)
//           and +0x1d4 is the BOOL OnSaveDocument (0x265390) reads as
//           bRemember and OnFileSaveCopyAs (0x265240) clears and re-sets
//           around DoSave — i.e. m_bRemember.  Those three names are read off
//           their use plus COleDocument's declaration order; there is no
//           symbol in the image that confirms them.
// The file header at the top of this .cpp used to label 0x230/0x250 the other
// way round; the wave-4 review confirmed the reading above and corrected the
// header and every per-function comment that repeated the old labels.  Either
// way OpenMFC models none of them: COleServerDoc declares only m_bEmbedded plus
// 96 bytes of padding, and nothing in the port ever stores a client site or an
// in-place frame.
//
// Vtable slot numbers used below were read out of the retail vtable in .rdata.
// CORRECTION (wave-4): that vtable BEGINS at RVA 0x2efe28, not at 0x2eff40 as
// this block originally said — 0x2eff40 is merely the slot inside it that holds
// OnCloseDocument (base + 0x118).  The slot numbers themselves, listed below,
// were and are correct: each is the byte offset divided by 8 measured from
// 0x2efe28.  Note also that the image contains exactly one vtable in this
// family (its slot 0 is ?GetThisClass@COleServerDocEx@@SAPEAUCRuntimeClass@@XZ,
// so it is COleServerDocEx's); the COleServerDoc portion of the layout is
// shared, and every slot cited here resolves to the COleServerDoc/COleDocument/
// CDocument body named:
//   26 (0xd0) CDocument::IsModified        27 (0xd8)  SetModifiedFlag
//        (slots 26/27 hold unexported one-instruction bodies at 0x96d40 /
//         0x96d30 — `mov 0x90(%rcx),%eax` / `mov %edx,0x90(%rcx)` — i.e. the
//         getter and setter for CDocument::m_bModified at retail offset 0x90)
//   35 (0x118) OnCloseDocument             56 (0x1c0) SaveModified
//   58 (0x1d0) COleDocument::DoSave        71 (0x238) GetStartPosition
//   75 (0x258) COleDocument::UpdateModifiedFlag
//   85 (0x2a8) COleServerDoc::OnUpdateDocument
//   92 (0x2e0) OnDeactivate               100 (0x320) DestroyInPlaceFrame
//=============================================================================

// ---- sibling impl_ exports called by the bodies below (defined elsewhere in
// ---- phase4/src; see §1 of the campaign briefing -- the C++ methods of these
// ---- classes exist only as impl__ thunks).
extern "C" int MS_ABI impl__OnSaveDocument_CDocument__UEAAHPEB_W_Z(
    CDocument* pThis, const wchar_t* lpszPathName);          // core/doc/CDocument.cpp
extern "C" int MS_ABI impl__SaveModified_CDocument__UEAAHXZ(
    CDocument* pThis);                                       // core/doc/CDocument.cpp
// NOTE: the generated definitions of the next two in core/ole/COleDocument.cpp
// (lines 325 and 241) are still parameterless -- `impl__..._UEAAXXZ() {}` -- so
// today the `this` argument declared here is placed in RCX and ignored by the
// callee.  That is harmless under the MS x64 convention (caller-cleaned,
// register-passed) and it is the shape the real exports have, so these calls
// start working unchanged the moment those two stubs grow a body.  Do not
// "fix" this by dropping the parameter.
extern "C" void MS_ABI impl__UpdateModifiedFlag_COleDocument__UEAAXXZ(
    COleDocument* pThis);                                    // core/ole/COleDocument.cpp
extern "C" void* MS_ABI impl__GetFirstFrame_COleDocument__QEAAPEAVCFrameWnd__XZ(
    COleDocument* pThis);                                    // core/ole/COleDocument.cpp
extern "C" int MS_ABI impl__AfxComparePath__YAHPEB_W0_Z(
    const wchar_t* pszPath1, const wchar_t* pszPath2);       // core/collections/Globals.cpp
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(long sc); // detail/MfcExceptionsSupport.cpp

// ---- forward declarations for impl_ functions defined later in this file ----
extern "C" int MS_ABI impl__SaveModifiedPrompt_COleServerDoc__IEAAHXZ(COleServerDoc* pThis);
extern "C" int MS_ABI impl__SaveModified_COleServerDoc__MEAAHXZ(COleServerDoc* pThis);
extern "C" int MS_ABI impl__OnUpdateDocument_COleServerDoc__UEAAHXZ(COleServerDoc* pThis);

// COleServerDoc::OnClose(OLECLOSE) — retail 0x264c60:
//     if (flag@0x244 != 0) return;   // the same flag CanCloseFrame above sets
//     CFrameWnd* pFrame = GetFirstFrame();                       // 0x253a50
//     if (pFrame != NULL && ::IsWindowVisible(pFrame->m_hWnd@0x40))
//         dwCloseOption = 0;                                     // OLECLOSE_SAVEIFDIRTY
//     if (IsModified()) {                                        // slot 26
//         if (dwCloseOption == OLECLOSE_SAVEIFDIRTY)
//             SaveEmbedding();                                   // 0x265050
//         else if (dwCloseOption == OLECLOSE_PROMPTSAVE &&
//                  !SaveModifiedPrompt())                        // 0x264d40
//             AfxThrowOleException(OLE_E_PROMPTSAVECANCELLED);   // 0x25e200, 0x8004000c
//     }
//     if (m_pInPlaceFrame@0x250 != NULL) openmfc::ole_dialog_abi::Call<92,void>(this);         // slot 92
//     BOOL bAutoDelete = m_bAutoDelete@0x120; m_bAutoDelete = FALSE;
//     OnCloseDocument();                                         // slot 35
//     m_bAutoDelete = bAutoDelete;
// The 0x120 = m_bAutoDelete identification is not a guess: COleServerDoc::
// OnCloseDocument (0x265420) reads that same slot at 0x2654d5 and uses it to
// decide whether to invoke the scalar-deleting destructor (vtable slot 1) on
// the document at 0x265517.  The save/clear/restore around OnCloseDocument is
// therefore load-bearing here too -- OpenMFC's CDocument::OnCloseDocument
// (core/doc/CDocument.cpp:83) also ends in `if (m_bAutoDelete) delete pThis;`,
// so removing the guard would free the document under the caller.
// Transcribed except for the m_bInPlaceCloseDeactivate guard and the in-place
// deactivation, neither of which OpenMFC models (see the offsets note above).
// The GetFirstFrame/IsWindowVisible override is kept as written; the
// COleDocument::GetFirstFrame thunk it goes through currently returns NULL,
// so the override does not fire yet and will start working on its own once
// that thunk is implemented.
// Symbol: ?OnClose@COleServerDoc@@MEAAXW4tagOLECLOSE@@@Z
extern "C" void MS_ABI impl__OnClose_COleServerDoc__MEAAXW4tagOLECLOSE___Z(
    COleServerDoc* document, unsigned long closeOption)
{
    if (!document) return;
    // TODO(clean-room): retail returns early here when the unmodeled flag at
    // retail offset 0x244 is set (the one CanCloseFrame above sets/clears).
    CWnd* pFrame = reinterpret_cast<CWnd*>(
        impl__GetFirstFrame_COleDocument__QEAAPEAVCFrameWnd__XZ(document));
    if (pFrame != nullptr && ::IsWindowVisible(pFrame->m_hWnd))
        closeOption = OLECLOSE_SAVEIFDIRTY;

    if (document->IsModified()) {
        if (closeOption == OLECLOSE_SAVEIFDIRTY) {
            document->SaveEmbedding();
        } else if (closeOption == OLECLOSE_PROMPTSAVE) {
            if (!impl__SaveModifiedPrompt_COleServerDoc__IEAAHXZ(document))
                impl__AfxThrowOleException__YAXJ_Z(OLE_E_PROMPTSAVECANCELLED);
        }
    }
    if (document->m_retailTail.m_pInPlaceFrame) openmfc::ole_dialog_abi::Call<92,void>(document);
    const BOOL autoDelete = std::exchange(document->m_bAutoDelete, FALSE);
    try {
        document->OnCloseDocument();
    } catch (...) {
        document->m_bAutoDelete = autoDelete;
        throw;
    }
    document->m_bAutoDelete = autoDelete;
}

void COleServerDoc::OnClose(OLECLOSE closeOption) {
    impl__OnClose_COleServerDoc__MEAAXW4tagOLECLOSE___Z(this, closeOption);
}

// COleServerDoc::OnCloseDocument() — retail RVA 0x266670 (mfc140u; the same
// body is at 0x265420 in mfc140), transcribed from the mfc140u disassembly:
//     if ((m_bPreviewHandlerMode@0x12c || m_bSearchMode@0x130 ||
//          m_bGetThumbnailMode@0x128) && !m_bFinalRelease@0x94)
//         return;                        // the three-flag test is exactly
//                                        // IsSearchAndOrganizeHandler (0x21cdf0)
//     if (m_pInPlaceFrame@0x250 != NULL) {
//         if (GetFirstViewPosition() != NULL)   // vtable byte 0xe0 (slot 28),
//             return;                           // ?GetFirstViewPosition@CDocument@@
//         m_pInPlaceFrame = NULL;               // stores the NULL it just got back
//     }
//     InternalAddRef();                         // `lock incl 0x8(%rdi)`
//     UpdateVisibleLock(FALSE, FALSE);          // call 0x25e3a0 (COleLinkingDoc)
//     if (m_lpClientSite@0x230 != NULL && m_bCntrVisible@0x240) {
//         m_lpClientSite->OnShowWindow(FALSE);  // IOleClientSite byte 0x38
//         m_bCntrVisible = FALSE;
//     }
//     NotifyAllItems(OLE_CLOSED /*2*/, 0);      // call 0x265ba0
//     BOOL bAutoDelete = m_bAutoDelete@0x120; m_bAutoDelete = FALSE;
//     COleLinkingDoc::OnCloseDocument();        // call 0x25e2e0
//     RELEASE(m_lpClientSite);                  // call 0x26ccc4: Release + NULL
//     ::CoDisconnectObject(GetInterface(&IID_IUnknown), 0);
//                                  // GetInterface = call 0x26ce40; the import is
//                                  // slot 0x1802c7880 (mfc140u) = ole32!CoDisconnectObject
//     InterlockedDecrement(&m_dwRef);           // `lock decl 0x8(%rdi)`, NOT
//                                               // InternalRelease: no final-release
//     if (bAutoDelete) delete this;             // vtable byte 0x08, arg 1
// Slot 28 was named from the vftable at mfc140u .rdata 0x2f1ed8 (+0xe0 ->
// 0x21c730).  That table is COleServerDocEx's (its slot 0 is
// ?GetRuntimeClass@COleServerDocEx@@); COleServerDoc has no vftable of its
// own in the image (see the "Vtable slots, recovered ..." note in the
// wave-3 block header further down), and
// slot 28 is not overridden there, so the name holds for COleServerDoc too.
// Deviations, each forced by what OpenMFC models:
//   * the early-out is the IsSearchAndOrganizeHandler thunk alone, as in
//     COleLinkingDoc/COleDocument::OnCloseDocument.  m_bFinalRelease does
//     exist in OpenMFC -- core/doc/CDocument.cpp lays it over the padding at
//     retail +0x94 -- but it is only ever initialised to FALSE there, so the
//     `&& !m_bFinalRelease` term is always true and is not re-read here: a
//     handler-mode document is never closed here.  (OpenMFC's thunk tests its
//     own side-table flag, not the +0x128/+0x12c/+0x130 words.)
//   * OpenMFC clears the client site through XOleObject::SetClientSite, which
//     also detaches the DocObject server. Container window notification is
//     still pending because OpenMFC does not track m_bCntrVisible here.
//   * GetFirstViewPosition and the final delete are not dispatched through
//     retail's vtable slots: the thunk is called directly and `delete` goes
//     through OpenMFC's own virtual destructor, as COleLinkingDoc's body does.
//     The +0x250 frame word is zero-filled padding that nothing in OpenMFC
//     writes, so that branch does not run today.
//   * a NULL pThis returns; retail would fault.
// Symbol: ?OnCloseDocument@COleServerDoc@@UEAAXXZ
extern "C" void MS_ABI impl__OnCloseDocument_COleServerDoc__UEAAXXZ(COleServerDoc* pThis) {
    if (!pThis) return;
    if (impl__IsSearchAndOrganizeHandler_CDocument__QEBAHXZ(pThis)) return;

    if (pThis->m_retailTail.m_inPlaceTransition()) return;
    ::InterlockedIncrement(RefWord(pThis));
    if (pThis->m_retailTail.m_inPlaceState() || pThis->m_retailTail.m_pInPlaceFrame)
        openmfc::ole_dialog_abi::Call<92,void>(pThis);

    impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(pThis, FALSE, FALSE);
    impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(pThis, 2 /*OLE_CLOSED*/, 0);

    const int bAutoDelete = pThis->m_bAutoDelete;
    pThis->m_bAutoDelete = FALSE;
    impl__OnCloseDocument_COleLinkingDoc__UEAAXXZ(pThis);
    pThis->m_retailTail.m_xOleObject.SetClientSite(nullptr);

    IUnknown* pUnk = impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &kIID_IUnknown);
    if (pUnk != nullptr) ::CoDisconnectObject(pUnk, 0);

    ::InterlockedDecrement(RefWord(pThis));
    if (bAutoDelete) delete pThis;
}

void COleServerDoc::OnCloseDocument() {
    impl__OnCloseDocument_COleServerDoc__UEAAXXZ(this);
}

// Symbol: ?OnDeactivate@COleServerDoc@@UEAAXXZ
extern "C" void MS_ABI impl__OnDeactivate_COleServerDoc__UEAAXXZ(COleServerDoc* document) {
    if (document) document->COleServerDoc::OnDeactivate();
}

void COleServerDoc::OnDeactivate() {
    auto& tail = m_retailTail;
    if (tail.m_inPlaceTransition() || (!tail.m_pInPlaceFrame && !tail.m_inPlaceState())) return;
    InPlaceTransition transition(tail.m_inPlaceTransition());
    if (tail.m_inPlaceState() && tail.m_inPlaceState()->uiActive) openmfc::ole_dialog_abi::Call<93,void>(this,FALSE);
    DeactivateInPlace();
}

void COleServerDoc::DeactivateInPlace() {
    auto& tail = m_retailTail;
    DeactivateInPlaceUI(FALSE);
    if (auto* state = tail.m_inPlaceState()) {
        if (auto* frame = tail.m_pInPlaceFrame)
            frame->SetInPlaceControlBarFrames(nullptr, nullptr, nullptr, {});
        state->mainBars.wrapper.reset();
        state->documentBars.wrapper.reset();
    }
    if (auto* frame = std::exchange(tail.m_pInPlaceFrame, nullptr)) openmfc::ole_dialog_abi::Call<100,void>(this,frame);
    std::unique_ptr<ServerInPlaceState> state(std::exchange(tail.m_inPlaceState(), nullptr));
    if (state && state->site) state->site->OnInPlaceDeactivate();
}

// Symbol: ?OnDeactivateUI@COleServerDoc@@UEAAXH@Z
extern "C" void MS_ABI impl__OnDeactivateUI_COleServerDoc__UEAAXH_Z(
    COleServerDoc* document, BOOL undoable) {
    if (document) document->COleServerDoc::OnDeactivateUI(undoable);
}

void COleServerDoc::OnDeactivateUI(BOOL undoable) {
    auto& tail = m_retailTail;
    if (tail.m_inPlaceTransition()) return;
    InPlaceTransition transition(tail.m_inPlaceTransition());
    DeactivateInPlaceUI(undoable);
}

void COleServerDoc::DeactivateInPlaceUI(BOOL undoable) {
    auto* state = m_retailTail.m_inPlaceState();
    if (!state || !std::exchange(state->uiActive, FALSE)) return;
    state->windowActive = false;
    ReleaseInPlaceBorders();
    if (auto* frame = m_retailTail.m_pInPlaceFrame) frame->DestroySharedMenu();
    if (std::exchange(state->activeObjectSet, FALSE)) {
        if (state->document) state->document->SetActiveObject(nullptr, nullptr);
        if (state->frame) state->frame->SetActiveObject(nullptr, nullptr);
    }
    state->site->OnUIDeactivate(undoable);
}

// Symbol: ?OnDocWindowActivate@COleServerDoc@@UEAAXH@Z
extern "C" void MS_ABI impl__OnDocWindowActivate_COleServerDoc__UEAAXH_Z(
    COleServerDoc* document, int active) {
    if (document) ServerDocAccess::OnDocWindowActivate(document, active);
}

void COleServerDoc::OnDocWindowActivate(BOOL active) {
    auto& tail = m_retailTail;
    auto* state = tail.m_inPlaceState();
    auto* frame = tail.m_pInPlaceFrame;
    if (!state || !state->uiActive || !frame || !::IsWindow(frame->m_hWnd) ||
        state->windowActive == (active != FALSE) || tail.m_inPlaceTransition()) return;
    InPlaceTransition transition(tail.m_inPlaceTransition());

    const HRESULT menu = frame->SetSharedMenuActive(active);
    if (active && menu != S_OK) {
        frame->SetSharedMenuActive(FALSE);
        return;
    }
    state->windowActive = active != FALSE;
    if (active) {
        if (state->mainBars.wrapper) RecalcContainerControlBars(state->mainBars.wrapper.get());
        if (state->documentBars.wrapper) RecalcContainerControlBars(state->documentBars.wrapper.get());
    } else {
        ReleaseInPlaceBorders();
        if (auto* view = frame->GetActiveView()) view->OnActivateView(FALSE, view, view);
    }
    ::SendMessageW(frame->m_hWnd, WM_ACTIVATE, active ? WA_ACTIVE : WA_INACTIVE, 0);
}

void COleServerDoc::RecalcContainerControlBars(CFrameWnd* frame) {
    auto* state = m_retailTail.m_inPlaceState();
    if (!state || !frame) return;
    if (frame == state->mainBars.wrapper.get())
        openmfc::ole_dialog_abi::Call<101,void>(this,nullptr, state->frame.get(), TRUE);
    else if (frame == state->documentBars.wrapper.get())
        openmfc::ole_dialog_abi::Call<101,void>(this,nullptr, state->document.get(), FALSE);
}

void COleServerDoc::ReleaseInPlaceBorders() {
    auto* state = m_retailTail.m_inPlaceState();
    if (!state) return;
    auto hide = [this](ServerInPlaceState::ControlBarFrame& bars, IOleInPlaceUIWindow* window) {
        auto* wrapper = bars.wrapper.get();
        if (!wrapper) return;
        if (HasInPlaceBars(wrapper)) {
            openmfc::ole_dialog_abi::Call<95,void>(this,wrapper, FALSE);
            LayoutInPlaceBars(wrapper, nullptr, nullptr);
        }
        if (bars.reserved && window && window->SetBorderSpace(nullptr) == S_OK) bars.reserved = false;
    };
    hide(state->mainBars, state->frame.get());
    hide(state->documentBars, state->document.get());
}

// COleServerDoc::OnExecOleCmd(const GUID*, DWORD, DWORD, VARIANTARG*,
// VARIANTARG*) — DECODED (wave-4 review).  The previous note here said this
// export "has no entry in the RVA map ... no evidence for what it returns" and
// left the generated `return 0` (S_OK) standing.  That was wrong on both
// counts: the symbol is absent only from mfc140_rva_symbols.json, which is
// built from the MBCS mfc140.dll; it resolves in the Unicode image at
// mfc140u.dll RVA 0xf4d0, whose entire body is
//     mov  $0x80004001,%eax
//     ret
// i.e. `return E_NOTIMPL;`.  Returning S_OK claimed every OLE command had been
// executed successfully, which is the silent-misbehaviour case the campaign
// brief warns about, so it is corrected here.
// Symbol: ?OnExecOleCmd@COleServerDoc@@MEAAJPEBU_GUID@@KKPEAUtagVARIANT@@1@Z
extern "C" long MS_ABI impl__OnExecOleCmd_COleServerDoc__MEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(
    COleServerDoc* pThis, const GUID* pguidCmdGroup, unsigned long nCmdID,
    unsigned long nCmdExecOpt, void* pvarargIn, void* pvarargOut)
{
    (void)pThis; (void)pguidCmdGroup; (void)nCmdID; (void)nCmdExecOpt;
    (void)pvarargIn; (void)pvarargOut;
    return (long)0x80004001L;   // E_NOTIMPL — transcribed from mfc140u 0xf4d0
}

// COleServerDoc::OnFileSaveCopyAs() — retail 0x265240:
//     LPSTORAGE lpSave = m_lpRootStg@0x1c8;   m_lpRootStg = NULL;
//     m_bRemember@0x1d4 = FALSE;
//     TRY { DoSave(NULL, FALSE); }            // vtable slot 58
//     __finally { m_lpRootStg = lpSave; m_bRemember = TRUE; }
// m_lpRootStg is a COleDocument member OpenMFC does not model, so the
// save/restore of it is dropped; m_bRemember *is* modeled, and DoSave is a
// CDocument virtual, so the rest is transcribed as written.
// Symbol: ?OnFileSaveCopyAs@COleServerDoc@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileSaveCopyAs_COleServerDoc__IEAAXXZ(COleServerDoc* pThis) {
    auto* storage=pThis->m_lpRootStg;pThis->m_lpRootStg=nullptr;pThis->m_bRemember=FALSE;
    try { openmfc::ole_dialog_abi::Call<58,BOOL>(pThis,static_cast<LPCWSTR>(nullptr),FALSE); }
    catch(...) { pThis->m_lpRootStg=storage;pThis->m_bRemember=TRUE;throw; }
    pThis->m_lpRootStg=storage;pThis->m_bRemember=TRUE;
}

// COleServerDoc::OnFileUpdate() — retail 0x265200 is exactly two virtual
// calls on this:
//     UpdateModifiedFlag();   // vtable slot 75 -> COleDocument::UpdateModifiedFlag
//     OnUpdateDocument();     // vtable slot 85 -> COleServerDoc::OnUpdateDocument
// COleServerDoc does not declare either method in OpenMFC's headers, so both
// go through their impl__ thunks.  COleDocument::UpdateModifiedFlag is still
// an empty stub in core/ole/COleDocument.cpp; calling it keeps the call shape
// right and makes this function correct as soon as that stub is filled in.
// Symbol: ?OnFileUpdate@COleServerDoc@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileUpdate_COleServerDoc__IEAAXXZ(COleServerDoc* pThis) {
    if (!pThis) return;
    impl__UpdateModifiedFlag_COleDocument__UEAAXXZ(pThis);
    impl__OnUpdateDocument_COleServerDoc__UEAAHXZ(pThis);
}

// ---- sibling thunks used by the bodies below (each definition was read) ----
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();   // core/app/CurrentApplication.cpp
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* self); // core/window/CWndParents.cpp
extern "C" CWnd* MS_ABI impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(const CWnd* self);            // core/window/CWndParents.cpp
extern "C" BOOL MS_ABI impl__IsWindowEnabled_CWnd__QEBAHXZ(const CWnd* self);     // core/window/CWndCoordinates.cpp
extern "C" int MS_ABI impl__EnableWindow_CWnd__QEAAHH_Z(CWnd* pThis, int bEnable); // core/window/CWnd.cpp
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);  // core/window/CWnd.cpp
extern "C" int MS_ABI impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(CFrameWnd* pThis); // core/frame/Thunks.cpp
extern "C" void MS_ABI impl__PreCloseFrame_CDocument__UEAAXPEAVCFrameWnd___Z(CDocument* pThis, CFrameWnd* pFrame); // core/doc/CDocument.cpp
extern "C" void MS_ABI impl__HideApplication_CWinApp__QEAAXXZ(CWinApp* pThis);   // core/app/CWinApp.cpp
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();               // detail/MfcExceptionsSupport.cpp
extern "C" void MS_ABI impl__AfxOleSetUserCtrl__YAXH_Z(int bUserCtrl);           // featurepack/CMFC_misc_stubs.cpp
extern "C" int MS_ABI impl__AfxOleGetUserCtrl__YAHXZ();                          // featurepack/CMFC_misc_stubs.cpp
extern "C" long MS_ABI impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(COleLinkingDoc* pThis, long sc); // core/ole/COleLinkingDoc.cpp
extern "C" long MS_ABI impl__GetClassID_XPersistFile_COleLinkingDoc__UEAAJPEAU_GUID___Z(
    void* pThisItf, GUID* lpClassID);                                            // core/ole/COleLinkingDoc.cpp
extern "C" void* MS_ABI impl__GetDataObject_COleServerItem__QEAAPEAUIDataObject__XZ(COleServerItem* pThis); // core/ole/COleServerItem.cpp
extern "C" void* MS_ABI impl__GetOleObject_COleServerItem__QEAAPEAUIOleObject__XZ(COleServerItem* pThis);   // core/ole/COleServerItem.cpp
extern "C" int MS_ABI impl__OnInitFromData_COleServerItem__UEAAHPEAVCOleDataObject__H_Z(
    COleServerItem* pThis, COleDataObject* pDataObject, int bCreation);         // core/ole/COleServerItem.cpp
extern "C" void MS_ABI impl__OnUpdate_COleServerItem__UEAAXPEAV1__JPEAVCObject__W4tagDVASPECT___Z(
    COleServerItem* pThis, COleServerItem* pSender, LONG_PTR lHint,
    CObject* pHint, int nDrawAspect);                                           // core/ole/COleServerItem.cpp
// Forward declarations of this file's own thunks used before their definitions.
extern "C" void MS_ABI impl__OnFrameWindowActivate_COleServerDoc__MEAAXH_Z(COleServerDoc* pThis, int bActivate);
extern "C" void MS_ABI impl__OnNewEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(COleServerDoc* pThis, IStorage* lpStorage);
extern "C" void MS_ABI impl__OnOpenEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(COleServerDoc* pThis, IStorage* lpStorage);

namespace {
// {00000117-0000-0000-C000-000000000046}, the IID XOleInPlaceObject::
// ContextSensitiveHelp passes to GetInterface (mfc140u .rdata 0x2d9be8).
const GUID kIID_IOleInPlaceActiveObject = { 0x00000117, 0x0000, 0x0000, { 0xC0,0,0,0,0,0,0,0x46 } };

// Retail defer-error depth at +0x1f0 (Load 0x268280, EndDeferErrors 0x25e650).
int& DeferErrorDepth(COleServerDoc* doc) { return doc->m_bDeferErrors; }

// The shared shape of the XDataObject / XOleObject forwarders (retail RVAs at
// each use): AFX_MANAGE_STATE(m_pModuleState); TRY { pItem =
// GetEmbeddedItem(); } CATCH_ALL -> return E_OUTOFMEMORY (the 0x8007000e
// preloaded into the frame's result slot); then
// pItem->GetInterface(&IID_x)->Method(...).  For IID_IDataObject {0000010e}
// (.rdata 0x2d9ab8) and IID_IOleObject (0x2d9b98) that GetInterface call is
// exactly COleServerItem::GetDataObject (0x26a1d0) / GetOleObject (0x26a1e0),
// whose whole retail bodies are `lea iid; jmp GetInterface`, so the item is
// asked through those thunks.
// Deviations: the item comes from GetEmbeddedServerItem() (see
// XOleObject::IsUpToDate below for why); retail dereferences a NULL item or
// interface, this returns E_FAIL instead.
template <class Interface, class Getter, class Call>
HRESULT ForwardToEmbeddedItem(void* part, size_t partOffset, Getter getter, Call call) {
    COleServerDoc* doc = DocFromPart(part, partOffset);
    openmfc::detail::CmdTargetModuleScope state(doc->m_pModuleState);
    COleServerItem* item = nullptr;
    try {
        item = doc->GetEmbeddedServerItem();
    } catch (CException* error) {
        if (error) error->Delete();
        return E_OUTOFMEMORY;
    } catch (...) {
        return E_OUTOFMEMORY;
    }
    auto* itf = item ? static_cast<Interface*>(getter(item)) : nullptr;
    return itf ? call(itf) : E_FAIL;
}
inline IDataObject* ItemDataObject(COleServerItem* item) {
    return static_cast<IDataObject*>(impl__GetDataObject_COleServerItem__QEAAPEAUIDataObject__XZ(item));
}
inline IOleObject* ItemOleObject(COleServerItem* item) {
    return static_cast<IOleObject*>(impl__GetOleObject_COleServerItem__QEAAPEAUIOleObject__XZ(item));
}
HRESULT ProcessAndDelete(CException* error) {
    if (!error) return E_UNEXPECTED;
    const HRESULT result = impl__Process_COleException__SAJPEBVCException___Z(error);
    error->Delete();
    return result;
}
} // namespace

// COleServerDoc::OnFrameWindowActivate(BOOL) — retail RVA 0x267780 (mfc140u),
// transcribed:
//     COleIPFrameWnd* pFrame = m_pInPlaceFrame@0x250;
//     CWinThread* pThread = AfxGetModuleThreadState()->m_pCurrentWinThread@0x8;
//     if (bActivate) {
//         pThread->m_pActiveWnd@0x48 = pFrame;
//         ::SendMessageW(pFrame->m_hWnd, WM_ACTIVATEAPP /*0x1c*/, TRUE, 0);
//         ::SendMessageW(pFrame->m_hWnd, WM_ACTIVATE /*6*/, WA_ACTIVE, 0);
//     } else if (pFrame == pThread->m_pActiveWnd) {
//         ::SendMessageW(pFrame->m_hWnd, WM_ACTIVATEAPP, FALSE, 0);
//         ::SendMessageW(pFrame->m_hWnd, WM_ACTIVATE, WA_INACTIVE, 0);
//         CView* pView = pFrame->m_pViewActive@0x170;
//         if (pView) pView->OnActivateView(FALSE, pView, pView); // vtable 0x330
//         pThread->m_pActiveWnd = NULL;
//     }
// (IAT 0x2c7120 = SendMessageW.)  The thread comes from AfxGetThread, which is
// OpenMFC's reading of the same module-thread-state slot.  Deviation: retail
// does not test pFrame/pThread for NULL; this returns instead.
// Symbol: ?OnFrameWindowActivate@COleServerDoc@@MEAAXH@Z
extern "C" void MS_ABI impl__OnFrameWindowActivate_COleServerDoc__MEAAXH_Z(
    COleServerDoc* pThis, int bActivate) {
    if (!pThis) return;
    COleIPFrameWnd* pFrame = pThis->m_retailTail.m_pInPlaceFrame;
    CWinThread* pThread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    if (!pFrame || !pThread) return;
    if (bActivate) {
        pThread->m_pActiveWnd = pFrame;
        ::SendMessageW(pFrame->m_hWnd, WM_ACTIVATEAPP, TRUE, 0);
        ::SendMessageW(pFrame->m_hWnd, WM_ACTIVATE, WA_ACTIVE, 0);
    } else if (pThread->m_pActiveWnd == pFrame) {
        ::SendMessageW(pFrame->m_hWnd, WM_ACTIVATEAPP, FALSE, 0);
        ::SendMessageW(pFrame->m_hWnd, WM_ACTIVATE, WA_INACTIVE, 0);
        if (auto* pView = static_cast<CView*>(pFrame->m_pViewActive))
            pView->OnActivateView(FALSE, pView, pView);
        pThread->m_pActiveWnd = nullptr;
    }
}

// COleServerDoc::OnGetLinkedItem(LPCTSTR) — retail 0x264bf0:
//     POSITION pos = GetStartPosition();                        // vtable slot 71
//     while ((pItem = GetNextItemOfKind(pos,
//                        RUNTIME_CLASS(COleServerItem))) != NULL)   // 0x2531e0
//         if (::lstrcmp(pItem->m_strItemName@0x58, lpszItemName) == 0)
//             return pItem;
//     return NULL;
// OpenMFC's COleServerItem declares no item-name member (see
// include/openmfc/afxole.h: m_pServerDoc, m_bAutoDelete and 136 bytes of
// padding, nothing else) and OpenMFC keeps the document's server items in the
// side table ServerDocState::items (phase4/src/detail/OlecoreSupport.h:953)
// rather than in COleDocument's item list, so the retail name comparison
// cannot be reproduced literally.  This forwards to GetLinkedServerItem, the
// lookup this port already uses for the same job (defined earlier in this
// file); that is an approximation of the retail match, not a transcription.
// READ THIS BEFORE RELYING ON IT: the two do not agree at the edges.  Retail
// returns NULL for a name that matches no item; GetLinkedServerItem falls back
// to the first item when the name is empty, and to the single item when the
// document holds exactly one, so it can hand back an item whose name was never
// asked for.  It also matches against the item's *document title*, not an item
// name.  Once COleServerItem grows a real name member this should become a
// literal transcription of 0x264bf0 and the fallbacks should go.
// Symbol: ?OnGetLinkedItem@COleServerDoc@@UEAAPEAVCOleServerItem@@PEB_W@Z
extern "C" COleServerItem* MS_ABI impl__OnGetLinkedItem_COleServerDoc__UEAAPEAVCOleServerItem__PEB_W_Z(
    COleServerDoc* pThis, const wchar_t* lpszItemName)
{
    if (!pThis) return nullptr;
    return pThis->GetLinkedServerItem(lpszItemName);
}

// COleServerDoc::OnNewEmbedding(LPSTORAGE) — retail RVA 0x266ba0 (mfc140u):
//     BOOL bUserCtrl = AfxGetModuleState()->m_bUserCtrl@0x64;   // AfxOleGetUserCtrl
//     DeleteContents();                       // vtable 0xf8 (slot 31)
//     lpStorage->AddRef();
//     RELEASE(m_lpRootStg@0x1c8); m_lpRootStg = lpStorage;   // helper 0x26ccc4
//     m_strPathName@0x48.Empty();             // CSimpleStringT<wchar_t>::Empty
//     m_bEmbedded@0x124 = TRUE;
//     if (!OnNewDocument())                   // vtable 0x100 (slot 32)
//         AfxThrowMemoryException();          // 0x2276c0
//     AfxGetModuleState()->m_bUserCtrl = bUserCtrl;
//     openmfc::ole_dialog_abi::Call<27,void>(this,TRUE);                  // vtable 0xd8 (slot 27)
//     SendInitialUpdate();                    // tail jmp 0x21c7e0
// Symbol: ?OnNewEmbedding@COleServerDoc@@MEAAXPEAUIStorage@@@Z
extern "C" void MS_ABI impl__OnNewEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(
    COleServerDoc* pThis, IStorage* lpStorage) {
    using openmfc::ole_dialog_abi::Call;
    const BOOL user=impl__AfxOleGetUserCtrl__YAHXZ();
    Call<31,void>(pThis);
    lpStorage->AddRef();
    if(pThis->m_lpRootStg)pThis->m_lpRootStg->Release();
    pThis->m_lpRootStg=lpStorage;
    pThis->m_strPathName.Empty();pThis->m_bEmbedded=TRUE;
    if(!Call<32,BOOL>(pThis))impl__AfxThrowMemoryException__YAXXZ();
    impl__AfxOleSetUserCtrl__YAXH_Z(user);
    Call<27,void>(pThis,TRUE);
    impl__SendInitialUpdate_CDocument__QEAAXXZ(pThis);
}

// COleServerDoc::OnOpenEmbedding(LPSTORAGE) — retail RVA 0x266c60 (mfc140u):
//     BOOL bUserCtrl = AfxGetModuleState()->m_bUserCtrl@0x64;
//     DeleteContents();                       // vtable 0xf8 (slot 31)
//     lpStorage->AddRef();
//     RELEASE(m_lpRootStg@0x1c8); m_lpRootStg = lpStorage;
//     if (!OnOpenDocument(NULL))              // vtable 0x108 (slot 33)
//         AfxThrowMemoryException();
//     m_strPathName@0x48.Empty();  m_bEmbedded@0x124 = TRUE;
//     AfxGetModuleState()->m_bUserCtrl = bUserCtrl;
//     openmfc::ole_dialog_abi::Call<27,void>(this,FALSE);                 // vtable 0xd8
//     SendInitialUpdate();                    // tail jmp 0x21c7e0
// Symbol: ?OnOpenEmbedding@COleServerDoc@@MEAAXPEAUIStorage@@@Z
extern "C" void MS_ABI impl__OnOpenEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(
    COleServerDoc* pThis, IStorage* lpStorage) {
    using openmfc::ole_dialog_abi::Call;
    const BOOL user=impl__AfxOleGetUserCtrl__YAHXZ();
    Call<31,void>(pThis);
    lpStorage->AddRef();
    if(pThis->m_lpRootStg)pThis->m_lpRootStg->Release();
    pThis->m_lpRootStg=lpStorage;
    if(!Call<33,BOOL>(pThis,static_cast<LPCWSTR>(nullptr)))impl__AfxThrowMemoryException__YAXXZ();
    pThis->m_strPathName.Empty();pThis->m_bEmbedded=TRUE;
    impl__AfxOleSetUserCtrl__YAXH_Z(user);
    Call<27,void>(pThis,FALSE);
    impl__SendInitialUpdate_CDocument__QEAAXXZ(pThis);
}

// COleServerDoc::OnReactivateAndUndo() — DECODED (wave-4 review).  The
// previous note here said "no entry in the RVA map ... documentation-derived,
// not disassembled".  It is missing from both name->RVA maps only because
// they keep one name per RVA and its body is folded; the mfc140u export table
// resolves it (ordinal 10882) to RVA 0x71e0 (mfc140u), whose whole body is
//     xor  %eax,%eax
//     ret
// so `return FALSE;` is a literal transcription, not an inference.  (0x71e0 is
// a folded one-liner shared with other constant-FALSE bodies in the image --
// GetDocObjectServer, ordinal 5262, is one of them; the export table
// nonetheless points this symbol at it, so this is exactly what a caller of
// the retail export observes.)
// Symbol: ?OnReactivateAndUndo@COleServerDoc@@MEAAHXZ
extern "C" int MS_ABI impl__OnReactivateAndUndo_COleServerDoc__MEAAHXZ(COleServerDoc* pThis) {
    (void)pThis;
    return FALSE;
}

// Symbol: ?OnResizeBorder@COleServerDoc@@UEAAXPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" void MS_ABI impl__OnResizeBorder_COleServerDoc__UEAAXPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    COleServerDoc* document, LPCRECT border, IOleInPlaceUIWindow* window, BOOL main) {
    if (document) ServerDocAccess::ResizeBorder(document, border, window, main);
}

void COleServerDoc::OnResizeBorder(LPCRECT border, IOleInPlaceUIWindow* window, BOOL main) {
    auto& tail = m_retailTail;
    auto* state = tail.m_inPlaceState();
    if (!state || !state->uiActive || !state->windowActive || !window) return;
    auto& bars = main ? state->mainBars : state->documentBars;
    auto* wrapper = bars.wrapper.get();
    if (!wrapper || !::IsWindow(wrapper->m_hWnd) || bars.resizing) return;
    if (!HasInPlaceBars(wrapper) && !bars.reserved) return;

    InPlaceTransition transition(tail.m_inPlaceTransition());
    bars.resizing = true;
    struct ResetResize {
        bool& flag;
        ~ResetResize() { flag = false; }
    } reset{bars.resizing};

    RECT available{};
    if (border) available = *border;
    const auto hide = [&] {
        openmfc::ole_dialog_abi::Call<95,void>(this,wrapper, FALSE);
        LayoutInPlaceBars(wrapper, nullptr, nullptr);
        if (window->SetBorderSpace(nullptr) == S_OK) bars.reserved = false;
    };
    if ((!border && window->GetBorder(&available) != S_OK) || ::IsRectEmpty(&available) ||
        static_cast<long long>(available.right) - available.left > LONG_MAX ||
        static_cast<long long>(available.bottom) - available.top > LONG_MAX) {
        hide();
        return;
    }

    openmfc::ole_dialog_abi::Call<95,void>(this,wrapper, TRUE);
    RECT remaining{};
    LayoutInPlaceBars(wrapper, &remaining, &available);
    const RECT widths{remaining.left - available.left, remaining.top - available.top,
                      available.right - remaining.right, available.bottom - remaining.bottom};
    const bool nonempty = widths.left || widths.top || widths.right || widths.bottom;
    // Retail Ex offers a nonempty border directly to SetBorderSpace.
    const bool request = !InPlaceDockManager(wrapper) || !nonempty;
    if ((request && window->RequestBorderSpace(&widths) != S_OK) || window->SetBorderSpace(&widths) != S_OK) {
        hide();
        return;
    }
    bars.reserved = nonempty;
    LayoutInPlaceBars(wrapper, nullptr, &available);
}

// COleServerDoc::OnSaveDocument(LPCTSTR) — retail 0x265390:
//     BOOL bModified = IsModified();          // vtable slot 26
//     BOOL bRemember = m_bRemember@0x1d4;
//     if (!COleLinkingDoc::OnSaveDocument(lpszPathName))   // 0x25d160
//         return FALSE;
//     if (!bRemember)
//         SetModifiedFlag(bModified);         // vtable slot 27
//     if (lpszPathName != NULL && bRemember &&
//         AfxComparePath(m_strPathName@0x48, lpszPathName))   // 0x2271a0
//         NotifyAllItems(OLE_SAVED /*1*/, 0);                 // 0x264950
//     return TRUE;
// Transcribed, with one substitution: OpenMFC's
// COleLinkingDoc::OnSaveDocument is still an empty stub that returns FALSE
// (core/ole/COleLinkingDoc.cpp:77), which would make this function
// unconditionally fail, so the base call goes to CDocument::OnSaveDocument —
// the nearest base that is actually implemented here.  This mirrors what
// DeleteContents above already does.
// Argument order checked against the disassembly (wave-4): bModified is read
// from IsModified() and bRemember from +0x1d4 *before* the base call, and the
// AfxComparePath test uses m_strPathName@0x48 (OpenMFC: GetPathName()) as its
// first argument, so the sequence below is the retail one, not a plausible
// re-ordering of it.
// Symbol: ?OnSaveDocument@COleServerDoc@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSaveDocument_COleServerDoc__UEAAHPEB_W_Z(
    COleServerDoc* pThis, const wchar_t* lpszPathName)
{
    if (!pThis) return FALSE;
    int bModified = openmfc::ole_dialog_abi::Call<26,BOOL>(pThis);
    int bRemember = pThis->m_bRemember;
    if (!impl__OnSaveDocument_CDocument__UEAAHPEB_W_Z(pThis, lpszPathName))
        return FALSE;
    if (!bRemember)
        openmfc::ole_dialog_abi::Call<27,void>(pThis,bModified);
    if (lpszPathName != nullptr && bRemember &&
        impl__AfxComparePath__YAHPEB_W0_Z(pThis->CDocument::GetPathName(), lpszPathName)) {
        // OLE_SAVED == 1 in the OLE_NOTIFICATION enum; NotifyAllItems is
        // defined earlier in this file (still a no-op: the per-item notify
        // path is not modeled).
        impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(pThis, 1, 0);
    }
    return TRUE;
}

// COleServerDoc::OnSaveEmbedding(LPSTORAGE) — retail RVA 0x266d20 (mfc140u):
//     BOOL bUserCtrl = AfxGetModuleState()->m_bUserCtrl@0x64;
//     LPSTORAGE lpOrigStg = m_lpRootStg@0x1c8;
//     if (!m_bSameAsLoad@0x1d0) m_lpRootStg = lpStorage;
//     TRY { if (!OnSaveDocument(NULL))       // vtable 0x110 (slot 34)
//               AfxThrowMemoryException(); }
//     CATCH_ALL { restore bUserCtrl and m_lpRootStg; THROW_LAST(); }
//     AfxGetModuleState()->m_bUserCtrl = bUserCtrl;
//     m_lpRootStg = lpOrigStg;
// (The 0x1d0 word is COleDocument::m_bSameAsLoad per the retail afxole.h
// member order, not m_bCompoundFile as older notes in this file said.)
// Symbol: ?OnSaveEmbedding@COleServerDoc@@MEAAXPEAUIStorage@@@Z
extern "C" void MS_ABI impl__OnSaveEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(
    COleServerDoc* pThis, IStorage* lpStorage) {
    const BOOL user=impl__AfxOleGetUserCtrl__YAHXZ();
    auto* original=pThis->m_lpRootStg;
    if(!pThis->m_bSameAsLoad)pThis->m_lpRootStg=lpStorage;
    try {
        if(!openmfc::ole_dialog_abi::Call<34,BOOL>(pThis,static_cast<LPCWSTR>(nullptr)))
            impl__AfxThrowMemoryException__YAXXZ();
    } catch(...) {
        pThis->m_lpRootStg=original;impl__AfxOleSetUserCtrl__YAXH_Z(user);throw;
    }
    impl__AfxOleSetUserCtrl__YAXH_Z(user);pThis->m_lpRootStg=original;
}

// Symbol: ?OnSetItemRects@COleServerDoc@@MEAAXPEBUtagRECT@@0@Z
extern "C" void MS_ABI impl__OnSetItemRects_COleServerDoc__MEAAXPEBUtagRECT__0_Z(
    COleServerDoc* document, LPCRECT position, LPCRECT clip) {
    if (document) ServerDocAccess::SetItemRects(document, position, clip);
}

void COleServerDoc::OnSetItemRects(LPCRECT position, LPCRECT clip) {
    auto* frame = m_retailTail.m_pInPlaceFrame;
    if (frame && position && clip) frame->RepositionFrame(position, clip);
}

// Symbol: ?OnShowControlBars@COleServerDoc@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnShowControlBars_COleServerDoc__UEAAXPEAVCFrameWnd__H_Z(
    COleServerDoc* document, CFrameWnd* frame, BOOL show) {
    if (document) ServerDocAccess::ShowControlBars(document, frame, show);
}

void COleServerDoc::OnShowControlBars(CFrameWnd* frame, BOOL show) {
    if (!frame) return;
    constexpr int hiddenForInPlace = 0x04;
    auto* node = openmfc::detail::frame::ControlBars(frame).m_pNodeHead;
    while (node) {
        auto* bar = static_cast<CControlBar*>(node->data);
        node = node->pNext;
        if (!bar || bar->m_pDockSite != frame) continue;
        if (show) {
            if (!(bar->m_nStateFlags & hiddenForInPlace)) continue;
            bar->m_nStateFlags &= ~hiddenForInPlace;
        } else {
            if (!bar->IsVisible() || (bar->GetBarStyle() & CBRS_FLOATING)) continue;
            bar->m_nStateFlags |= hiddenForInPlace;
        }
        frame->ShowControlBar(bar, show, TRUE);
    }
    if (auto* manager = InPlaceDockManager(frame))
        openmfc::detail::olecore::impl__ShowPanes_CDockingManager__UEAAHH_Z(manager, show);
}

// COleServerDoc::OnShowDocument(BOOL) — retail RVA 0x266790 (mfc140u),
// transcribed (pApp = AfxGetModuleState()->m_pCurrentWinApp):
//   bShow:
//     if (m_pInPlaceFrame@0x250) openmfc::ole_dialog_abi::Call<92,void>(this);             // vtable 0x2e0
//     if ((pFrame = GetFirstFrame()) != NULL) {               // 0x254980
//         if (!::IsWindowVisible(pFrame->m_hWnd) && m_lpClientSite@0x230)
//             m_lpClientSite->ShowObject();                  // slot 6 (0x30)
//         pFrame->ActivateFrame(-1);                          // vtable 0x308
//         if ((pApp = pFrame->GetParentFrame()) != NULL)      // 0x28e200
//             { pFrame = pApp; pFrame->ActivateFrame(-1); }
//         ::SetForegroundWindow(FromHandle(::GetLastActivePopup(
//                                   pFrame->m_hWnd))->m_hWnd);
//         pFrame->OnUpdateFrameMenu(NULL);                    // vtable 0x360
//         pFrame->OnUpdateFrameTitle(TRUE);                   // vtable 0x358
//     } else if (pApp->m_pMainWnd@0x40 != NULL) {
//         CWnd* pWnd = AfxGetThread() ? AfxGetThread()->GetMainWnd() : NULL;
//         if (!::IsWindowVisible(pWnd->m_hWnd) && m_lpClientSite)
//             m_lpClientSite->ShowObject();
//         pWnd->ShowWindow(SW_SHOW);                          // 0x2a9ad0
//         ::SetForegroundWindow(FromHandle(::SetActiveWindow(pWnd->m_hWnd))->m_hWnd);
//     }
//     if (!m_bEmbedded@0x124) AfxGetModuleState()->m_bUserCtrl@0x64 = TRUE;
//   !bShow:
//     if (m_pInPlaceFrame) {
//         if (m_pInPlaceFrame->m_bUIActive@0x1d8) openmfc::ole_dialog_abi::Call<93,void>(this,FALSE);  // 0x2e8
//         if (m_pInPlaceFrame) m_pInPlaceFrame->ActivateFrame(SW_HIDE);
//         return;
//     }
//     if ((pos = GetFirstViewPosition()) != NULL) {          // vtable 0xe0
//         pMainFrame = GetFirstFrame(); pView = GetNextView(pos);   // 0xe8
//         pActive = NULL;
//         do {
//             pFrame = pView->GetParentFrame();
//             if (!pFrame) AfxThrowInvalidArgException();    // 0x227720
//             do pView = GetNextView(pos);                    // skip this frame's views
//             while (pView && pView->GetParentFrame() == pFrame);
//             pParent = pFrame->GetParentFrame();
//             if (pParent && pParent->GetActiveFrame() == pFrame)   // vtable 0x2f0
//                 pActive = pFrame;                           // closed last
//             else { PreCloseFrame(pFrame);                   // doc vtable 0x1c8
//                    pFrame == pMainFrame ? pFrame->ActivateFrame(SW_HIDE)
//                                         : pFrame->DestroyWindow(); }  // 0xd0
//         } while (pView);
//         if (pActive) { same PreCloseFrame + hide/destroy on pActive }
//     }
//     pMainWnd = pApp->m_pMainWnd;
//     if (!m_bUserCtrl && pMainWnd && pMainWnd->IsWindowEnabled() &&
//         pMainWnd->IsFrameWnd() /*0x2b0*/ && pMainWnd->GetActiveFrame() == pMainWnd)
//         pApp->HideApplication();                            // 0x1ce6d0
//   both (the in-place hide path above returns before this):
//     if (m_lpClientSite && (bShow || m_bCntrVisible@0x240 != bShow)) {
//         m_lpClientSite->OnShowWindow(bShow);               // slot 7 (0x38)
//         m_bCntrVisible = bShow;
//     }
//     if (bShow) UpdateVisibleLock(TRUE, FALSE);              // 0x25e3a0
// OpenMFC homes: m_lpClientSite = m_retailTail.m_clientSite; m_bCntrVisible =
// the file-local side table above; m_bUserCtrl = AfxOle{Get,Set}UserCtrl;
// m_bEmbedded = COleServerDoc::m_bEmbedded (what IsEmbedded() reads); the
// frame's UI-active flag = m_inPlaceState->uiActive (OpenMFC's COleIPFrameWnd
// holds m_pResizeBar at +0x1d8, see UIDeactivate below).
// Deviations: PreCloseFrame goes through the CDocument thunk (OpenMFC does not
// declare it virtual); the FromHandle round trips are done on the raw HWNDs;
// a NULL main window is skipped where retail would fault.
// Symbol: ?OnShowDocument@COleServerDoc@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShowDocument_COleServerDoc__MEAAXH_Z(
    COleServerDoc* pThis, int bShow) {
    if (!pThis) return;
    auto& tail = pThis->m_retailTail;
    CWinApp* pApp = AfxGetApp();
    if (bShow) {
        if (tail.m_pInPlaceFrame) openmfc::ole_dialog_abi::Call<92,void>(pThis);
        auto* pFrame = static_cast<CFrameWnd*>(impl__GetFirstFrame_COleDocument__QEAAPEAVCFrameWnd__XZ(pThis));
        if (pFrame) {
            if (!::IsWindowVisible(pFrame->m_hWnd) && tail.m_clientSite)
                tail.m_clientSite->ShowObject();
            pFrame->ActivateFrame(-1);
            if (CFrameWnd* pAppFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pFrame)) {
                pFrame = pAppFrame;
                pFrame->ActivateFrame(-1);
            }
            ::SetForegroundWindow(::GetLastActivePopup(pFrame->m_hWnd));
            pFrame->OnUpdateFrameMenu(nullptr);
            pFrame->OnUpdateFrameTitle(TRUE);
        } else if (pApp && pApp->m_pMainWnd) {
            if (CWnd* pWnd = AfxGetMainWnd()) {
                if (!::IsWindowVisible(pWnd->m_hWnd) && tail.m_clientSite)
                    tail.m_clientSite->ShowObject();
                impl__ShowWindow_CWnd__QEAAHH_Z(pWnd, SW_SHOW);
                if (HWND previous = ::SetActiveWindow(pWnd->m_hWnd))
                    ::SetForegroundWindow(previous);
            }
        }
        if (!pThis->IsEmbedded()) impl__AfxOleSetUserCtrl__YAXH_Z(TRUE);
    } else {
        if (tail.m_pInPlaceFrame) {
            if (tail.m_inPlaceState() && tail.m_inPlaceState()->uiActive) openmfc::ole_dialog_abi::Call<93,void>(pThis,FALSE);
            if (auto* frame = tail.m_pInPlaceFrame) frame->ActivateFrame(SW_HIDE);
            return;
        }
        void* pos = openmfc::ole_dialog_abi::Call<28,void*>(pThis);
        if (pos) {
            auto* pMainFrame = static_cast<CFrameWnd*>(impl__GetFirstFrame_COleDocument__QEAAPEAVCFrameWnd__XZ(pThis));
            CView* pView = openmfc::ole_dialog_abi::Call<29,CView*>(pThis,&pos);
            CFrameWnd* pActive = nullptr;
            const auto close = [&](CFrameWnd* frame) {
                impl__PreCloseFrame_CDocument__UEAAXPEAVCFrameWnd___Z(pThis, frame);
                if (frame == pMainFrame) frame->ActivateFrame(SW_HIDE);
                else frame->DestroyWindow();
            };
            do {
                CFrameWnd* pFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pView);
                if (!pFrame) impl__AfxThrowInvalidArgException__YAXXZ();
                do {
                    pView = openmfc::ole_dialog_abi::Call<29,CView*>(pThis,&pos);
                } while (pView && impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pView) == pFrame);
                CFrameWnd* pParent = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pFrame);
                if (pParent && pParent->GetActiveFrame() == pFrame) pActive = pFrame;
                else close(pFrame);
            } while (pView);
            if (pActive) close(pActive);
        }
        CWnd* pMainWnd = pApp ? pApp->m_pMainWnd : nullptr;
        if (!impl__AfxOleGetUserCtrl__YAHXZ() && pMainWnd && impl__IsWindowEnabled_CWnd__QEBAHXZ(pMainWnd) &&
            pMainWnd->IsFrameWnd() && static_cast<CFrameWnd*>(pMainWnd)->GetActiveFrame() == pMainWnd)
            impl__HideApplication_CWinApp__QEAAXXZ(pApp);
    }
    if (auto* site = tail.m_clientSite) {
        if (bShow || ContainerVisible(pThis)) {
            site->OnShowWindow(bShow);
            SetContainerVisible(pThis, bShow);
        }
    }
    if (bShow) impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(pThis, TRUE, FALSE);
}

// COleServerDoc::OnUpdateDocument() — retail 0x2650a0, transcribed in full:
//     if (IsModified())        // vtable slot 26
//         SaveEmbedding();     // 0x265050
//     return TRUE;             // both paths return 1
// Symbol: ?OnUpdateDocument@COleServerDoc@@UEAAHXZ
extern "C" int MS_ABI impl__OnUpdateDocument_COleServerDoc__UEAAHXZ(COleServerDoc* pThis) {
    if (!pThis) return TRUE;
    if (openmfc::ole_dialog_abi::Call<26,BOOL>(pThis))
        pThis->SaveEmbedding();
    return TRUE;
}

// COleServerDoc::RequestPositionChange(LPCRECT) — retail RVA 0x268010 (mfc140u):
//     LPOLEINPLACESITE pSite = QI(m_lpClientSite@0x230, IID_IOleInPlaceSite);
//                              // helper 0x26cc90; IID {00000119} at .rdata 0x2d9c18
//     if (pSite != NULL) {
//         pSite->OnPosRectChange(lpPosRect);   // IOleInPlaceSite slot 14 (0x70)
//         pSite->Release();
//     }
// m_lpClientSite is m_retailTail.m_clientSite; QueryInPlaceSite (top of this
// file) is the same QI-or-NULL helper and releases on scope exit.  Retail's
// helper does not test the site for NULL; this does.
// Symbol: ?RequestPositionChange@COleServerDoc@@QEAAXPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__RequestPositionChange_COleServerDoc__QEAAXPEBUtagRECT___Z(
    COleServerDoc* pThis, const RECT* lpPosRect) {
    if (!pThis) return;
    if (auto site = QueryInPlaceSite(pThis->m_retailTail.m_clientSite))
        site->OnPosRectChange(lpPosRect);
}

// COleServerDoc::SaveModified() — retail 0x265130:
//     if (m_lpClientSite@0x230 == NULL)
//         return COleDocument::SaveModified();          // tail jump to 0x2537d0
//     if (m_pInPlaceFrame@0x250 == NULL) {
//         UpdateModifiedFlag();                         // vtable slot 75
//         OnUpdateDocument();                           // vtable slot 85
//     }
//     return TRUE;
// OpenMFC never stores a client site, so the first branch is the one that
// always applies.  COleDocument::SaveModified is still an empty stub that
// returns FALSE (core/ole/COleDocument.cpp:311 — and FALSE here would mean
// "cancel the close"), so the call is routed to CDocument::SaveModified, the
// nearest base that is implemented — same substitution as in OnSaveDocument
// above.  Checked (wave-4) that this loses little: retail
// COleDocument::SaveModified (0x2537d0) is
//     for each COleClientItem in the doc: if in-place active, deactivate it;
//     UpdateModifiedFlag();                      // vtable slot 75
//     return CDocument::SaveModified();          // 0x219aa0
// and both of the parts skipped — the client-item walk and
// COleDocument::UpdateModifiedFlag — are themselves unmodeled or empty stubs
// in this port, so the substitution drops nothing that currently does work.
// Symbol: ?SaveModified@COleServerDoc@@MEAAHXZ
extern "C" int MS_ABI impl__SaveModified_COleServerDoc__MEAAHXZ(COleServerDoc* pThis) {
    if (!pThis) return TRUE;
    return impl__SaveModified_CDocument__UEAAHXZ(pThis);
}

// COleServerDoc::SaveModifiedPrompt() — retail 0x264d40:
//     if (m_lpClientSite@0x230 == NULL)
//         return SaveModified();                        // vtable slot 56
//     UpdateModifiedFlag();                             // vtable slot 75
//     if (!IsModified()) return TRUE;                   // vtable slot 26
//     CString prompt;
//     AfxFormatString1(prompt, 0xF187, m_strTitle@0x40);  // AfxFormatStrings 0x1cbc00
//     switch (AfxMessageBox(prompt, MB_YESNOCANCEL /*3*/, 0xF187)) { // 0x1ccb40
//     case IDCANCEL /*2*/: return FALSE;
//     case IDYES    /*6*/: OnUpdateDocument(); break;    // vtable slot 85
//     }
//     return TRUE;
// OpenMFC never stores a client site, so the first branch always applies and
// this reduces to the virtual SaveModified.  CORRECTION (wave-4): this used to
// call impl__SaveModified_COleServerDoc directly, which de-virtualises the
// retail slot-56 dispatch and would ignore an application subclass's
// SaveModified override.  It now goes through the C++ virtual, which is what
// retail does.  For a plain COleServerDoc that lands on CDocument::SaveModified
// either way, because OpenMFC's COleServerDoc does not override SaveModified in
// include/openmfc/afxole.h.  The prompt path is not reached and is not
// reproduced here.
// Symbol: ?SaveModifiedPrompt@COleServerDoc@@IEAAHXZ
extern "C" int MS_ABI impl__SaveModifiedPrompt_COleServerDoc__IEAAHXZ(COleServerDoc* pThis) {
    if (!pThis) return TRUE;
    return openmfc::ole_dialog_abi::Call<56,BOOL>(pThis);
}

// COleServerDoc::ScrollContainerBy(CSize) — retail RVA 0x268070 (mfc140u):
//     LPOLEINPLACESITE pSite = QI(m_lpClientSite@0x230, IID_IOleInPlaceSite);
//     if (pSite == NULL) return FALSE;
//     BOOL b = pSite->Scroll(sizeScroll) == S_OK;   // slot 9 (0x48); `sete`
//     pSite->Release();
//     return b;
// CSize is an 8-byte aggregate passed whole in RDX, which retail forwards
// unchanged as IOleInPlaceSite::Scroll's by-value SIZE; SIZE has the same
// layout and register class.
// Symbol: ?ScrollContainerBy@COleServerDoc@@QEAAHVCSize@@@Z
extern "C" int MS_ABI impl__ScrollContainerBy_COleServerDoc__QEAAHVCSize___Z(
    COleServerDoc* pThis, SIZE sizeScroll) {
    if (!pThis) return FALSE;
    auto site = QueryInPlaceSite(pThis->m_retailTail.m_clientSite);
    if (!site) return FALSE;
    return site->Scroll(sizeScroll) == S_OK;
}

// COleServerDoc::UpdateAllItems(COleServerItem*, LPARAM, CObject*, DVASPECT) —
// retail RVA 0x265c10 (mfc140u):
//     POSITION pos = GetStartPosition();                       // vtable 0x238
//     while ((pItem = GetNextItemOfKind(pos,                   // 0x254120
//                        RUNTIME_CLASS(COleServerItem))) != NULL)  // .rdata 0x32e7b8
//         if (pItem != pSender)
//             pItem->OnUpdate(pSender, lHint, pHint, nDrawAspect);  // item vtable 0xc0
// OpenMFC keeps a server document's COleServerItems in the ServerDocState side
// table (detail/OlecoreSupport.h; filled by the COleServerItem constructor)
// rather than in COleDocument's item list, so that list is walked in its
// registration order.  OnUpdate goes through its thunk: OpenMFC's
// COleServerItem declares no OnUpdate virtual, so a derived override is not
// picked up.
// Symbol: ?UpdateAllItems@COleServerDoc@@QEAAXPEAVCOleServerItem@@_JPEAVCObject@@W4tagDVASPECT@@@Z
extern "C" void MS_ABI impl__UpdateAllItems_COleServerDoc__QEAAXPEAVCOleServerItem___JPEAVCObject__W4tagDVASPECT___Z(
    COleServerDoc* pThis, COleServerItem* pSender, __int64 lHint, CObject* pHint,
    int nDrawAspect)
{
    if (!pThis) return;
    ServerDocState* state = GetServerDocState(pThis, false);
    if (!state) return;
    const std::vector<COleServerItem*> items = state->items();   // OnUpdate may add/remove items
    for (COleServerItem* item : items) {
        if (item && item != pSender)
            impl__OnUpdate_COleServerItem__UEAAXPEAV1__JPEAVCObject__W4tagDVASPECT___Z(
                item, pSender, static_cast<LONG_PTR>(lHint), pHint, nDrawAspect);
    }
}

//=============================================================================
// COleServerDoc nested COM interface implementations (XOleObject,
// XOleInPlaceObject, XOleInPlaceActiveObject, XDataObject, XPersistStorage)
//
// All of these except GetCanonicalFormatEtc were disassembled.  Every one of
// them begins with the MSVC METHOD_PROLOGUE, which recovers the COleServerDoc
// from the address of a nested interface sub-object embedded inside it: the
// sub-object offsets read out of the prologues are +0x278 for XOleObject
// (`lea -0x278(%rcx),%rbx`, 0x267550) and +0x288 for XOleInPlaceObject
// (`add $-0x288,%rcx`, 0x268610).  XOleInPlaceActiveObject's methods index off
// their own pointer instead of materialising `this` (0x268890 reads
// -0x258(%rcx) for the module state at doc+0x38 and -0x40(%rcx) for
// m_pInPlaceFrame at doc+0x250, which places that sub-object at +0x290).
// Having recovered the document they reach their real work through
// CCmdTarget::GetInterface(&IID_...) (retail 0x26bc00), usually delegating to
// the embedded COleServerItem returned by GetEmbeddedItem (retail 0x2647f0).
// Two fully-decoded examples, so the shape is on record:
//   EnumVerbs   (0x267940): pThis->GetInterface(&IID_IOleObject)
//                           ->GetUserClassID(&clsid)      // IOleObject slot 15
//                           then ::OleRegEnumVerbs(clsid, ppenumOleVerb).
//   GetMiscStatus (0x267ed0): same GetUserClassID, then
//                           ::OleRegGetMiscStatus(clsid, dwAspect, pdwStatus).
//   GetClientSite (0x267420): *ppClientSite = m_lpClientSite@0x230; returns
//                           E_POINTER (0x80004003) for a NULL out pointer --
//                           re-checked instruction by instruction in the
//                           wave-6 review; an earlier note here said
//                           E_INVALIDARG, which the body does not contain --
//                           and E_FAIL when there is no client site.
//
// OpenMFC models none of the machinery these depend on: COleServerDoc has no
// nested interface sub-objects (so no caller can ever legally reach these
// entry points, and the -0x278 style `this` adjustment would point at
// unrelated memory), there is no interface map, and
// CCmdTarget::GetInterface, though now really implemented
// (phase4/src/core/runtime/CCmdTarget.cpp:899), returns NULL for every IID on
// this class: it walks CCmdTarget's own map rather than the derived class's
// (a deviation documented at that call site), and every g_imap_* in
// detail/InterfaceMapsSupport.cpp -- g_imap_COleServerDoc at line 49 included
// -- holds nothing but the g_ifaceEnd terminator.  Implementing any of them
// would mean inventing a layout OpenMFC does not have, so they are left as
// generated.  The `this` parameter is spelled out below only to document the
// real calling convention; the bodies do not dereference it.
//=============================================================================

// Symbol: ?Advise@XOleObject@COleServerDoc@@UEAAJPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__Advise_XOleObject_COleServerDoc__UEAAJPEAUIAdviseSink__PEAK_Z(void* pThisItf, void* pAdvSink, unsigned long* pdwConnection) {
    if (!pdwConnection) return E_POINTER;
    *pdwConnection = 0;
    return OLE_E_ADVISENOTSUPPORTED;
}

// Symbol: ?Close@XOleObject@COleServerDoc@@UEAAJK@Z
extern "C" long MS_ABI impl__Close_XOleObject_COleServerDoc__UEAAJK_Z(void* pThisItf, unsigned long dwSaveOption) {
    return static_cast<COleServerDoc::XOleObject*>(pThisItf)->COleServerDoc::XOleObject::Close(dwSaveOption);
}

// COleServerDoc::XOleInPlaceActiveObject::ContextSensitiveHelp(BOOL) -- retail
// RVA 0x269ad0 (mfc140u), transcribed:
//     AFX_MANAGE_STATE(pThis->m_pModuleState);       // part-0x258 == doc+0x38
//     COleIPFrameWnd* pFrame = pThis->m_pInPlaceFrame;  // part-0x40 == doc+0x250
//     if (fEnterMode) {
//         if (!pFrame->m_bHelpMode@0x104) {
//             if (!pFrame->CanEnterHelpMode()) return E_UNEXPECTED;   // 0x2a1c70
//             if (!::PostMessageW(pFrame->m_hWnd, WM_COMMAND,
//                                 ID_CONTEXT_HELP /*0xe145*/, 0))
//                 return E_UNEXPECTED;
//         }
//     } else
//         pFrame->ExitHelpMode();                        // vtable 0x378
//     return S_OK;
// (no TRY in this body; IAT 0x2c72b0 = PostMessageW.)  Deviation: retail does
// not test m_pInPlaceFrame for NULL; this returns E_UNEXPECTED.
// Symbol: ?ContextSensitiveHelp@XOleInPlaceActiveObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(void* pThisItf, int fEnterMode) {
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleInPlaceActiveObject);
    openmfc::detail::CmdTargetModuleScope state(pThis->m_pModuleState);
    COleIPFrameWnd* pFrame = pThis->m_retailTail.m_pInPlaceFrame;
    if (!pFrame) return E_UNEXPECTED;
    if (fEnterMode) {
        if (!pFrame->m_retailMiddle.m_bHelpMode) {
            if (!impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(pFrame)) return E_UNEXPECTED;
            if (!::PostMessageW(pFrame->m_hWnd, WM_COMMAND, 0xE145 /*ID_CONTEXT_HELP*/, 0)) return E_UNEXPECTED;
        }
    } else {
        pFrame->ExitHelpMode();
    }
    return S_OK;
}

// COleServerDoc::XOleInPlaceObject::ContextSensitiveHelp(BOOL) -- retail RVA
// 0x269850 (mfc140u), the whole body (a tail jump, no module state):
//     COleServerDoc* pThis = this - 0x288;       // `add $-0x288,%rcx`
//     return ((LPOLEINPLACEACTIVEOBJECT)pThis->GetInterface(
//                &IID_IOleInPlaceActiveObject))   // .rdata 0x2d9be8, {00000117}
//                ->ContextSensitiveHelp(fEnterMode);   // slot 4 (0x20)
// COleServerDoc's interface map (detail/InterfaceMapsSupport.cpp) maps that IID
// to m_xOleInPlaceActiveObject at +0x290; that part is used directly should
// the lookup come back empty (retail would fault).
// Symbol: ?ContextSensitiveHelp@XOleInPlaceObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceObject_COleServerDoc__UEAAJH_Z(void* pThisItf, int fEnterMode) {
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleInPlaceObject);
    auto* active = reinterpret_cast<IOleInPlaceActiveObject*>(
        impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &kIID_IOleInPlaceActiveObject));
    if (!active) active = &pThis->m_retailTail.m_xOleInPlaceActiveObject;
    return active->ContextSensitiveHelp(fEnterMode);
}

// COleServerDoc::XDataObject::DAdvise -- retail RVA 0x2695c0 (mfc140u):
// ForwardToEmbeddedItem shape (see its note) to the item's IDataObject,
// slot 9 (0x48) DAdvise(pFormatetc, advf, pAdvSink, pdwConnection).
// Symbol: ?DAdvise@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@KPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__DAdvise_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z(void* pThisItf, void* pFormatetc, unsigned long advf, void* pAdvSink, unsigned long* pdwConnection) {
    return ForwardToEmbeddedItem<IDataObject>(pThisItf, kOff_m_xDataObject, ItemDataObject, [&](IDataObject* data) {
        return data->DAdvise(static_cast<FORMATETC*>(pFormatetc), advf, static_cast<IAdviseSink*>(pAdvSink), pdwConnection);
    });
}

// COleServerDoc::XDataObject::DUnadvise -- retail RVA 0x2696b0 (mfc140u):
// ForwardToEmbeddedItem shape to the item's IDataObject, slot 10 (0x50).
// Symbol: ?DUnadvise@XDataObject@COleServerDoc@@UEAAJK@Z
extern "C" long MS_ABI impl__DUnadvise_XDataObject_COleServerDoc__UEAAJK_Z(void* pThisItf, unsigned long dwConnection) {
    return ForwardToEmbeddedItem<IDataObject>(pThisItf, kOff_m_xDataObject, ItemDataObject, [&](IDataObject* data) {
        return data->DUnadvise(dwConnection);
    });
}

// Symbol: ?DoVerb@XOleObject@COleServerDoc@@UEAAJJPEAUtagMSG@@PEAUIOleClientSite@@JPEAUHWND__@@PEBUtagRECT@@@Z
extern "C" long MS_ABI impl__DoVerb_XOleObject_COleServerDoc__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(
    void* part, LONG verb, MSG*, IOleClientSite* site, LONG, HWND, LPCRECT) {
    if (!part) return E_UNEXPECTED;
    auto* document = DocFromPart(part, kOff_m_xOleObject);
    if (site && site != document->m_retailTail.m_clientSite) {
        const HRESULT attached = document->m_retailTail.m_xOleObject.SetClientSite(site);
        if (FAILED(attached)) return attached;
    }
    if (verb == OLEIVERB_HIDE) {
        openmfc::ole_dialog_abi::Call<92,void>(document);
        return S_OK;
    }
    if (verb == OLEIVERB_PRIMARY || verb == OLEIVERB_SHOW ||
        verb == OLEIVERB_INPLACEACTIVATE || verb == OLEIVERB_UIACTIVATE) {
        if (auto* server = document->m_retailTail.m_pDocObjectServer)
            return server->RequestActivation();
        if (document->ActivateInPlace()) return S_OK;
    }
    return OLEOBJ_E_INVALIDVERB;
}

// COleServerDoc::XOleInPlaceActiveObject::EnableModeless(BOOL) -- retail RVA
// 0x269db0 (mfc140u), transcribed:
//     AFX_MANAGE_STATE(pThis->m_pModuleState);
//     SCODE sc = E_UNEXPECTED;
//     TRY {
//         COleIPFrameWnd* pFrame = pThis->m_pInPlaceFrame;     // part-0x40
//         if (!fEnable) {
//             if (!pFrame->InModalState()) {                    // m_cModalStack@0x180
//                 CWnd* pTop = pFrame->GetTopLevelParent();     // 0x28e2e0
//                 if (!pTop) AfxThrowInvalidArgException();     // 0x227720
//                 BOOL bEnabled = pTop->IsWindowEnabled();      // 0x2a9b00
//                 pFrame->BeginModalState();                    // vtable 0x218
//                 pTop->EnableWindow(bEnabled);                 // 0x2a9b30
//             }
//         } else if (pFrame->InModalState())
//             pFrame->EndModalState();                          // vtable 0x220
//         sc = S_OK;
//     } END_TRY
//     return sc;
// OpenMFC's CFrameWnd keeps the modal depth retail holds in m_cModalStack in
// its runtime state (CFrameWndRuntimeState::modalDepth, which its
// Begin/EndModalState maintain), so InModalState is read there.  Deviation: a
// NULL m_pInPlaceFrame returns E_UNEXPECTED where retail would fault.
// Symbol: ?EnableModeless@XOleInPlaceActiveObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__EnableModeless_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(void* pThisItf, int fEnable) {
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleInPlaceActiveObject);
    openmfc::detail::CmdTargetModuleScope state(pThis->m_pModuleState);
    try {
        COleIPFrameWnd* pFrame = pThis->m_retailTail.m_pInPlaceFrame;
        if (!pFrame) return E_UNEXPECTED;
        const bool modal = openmfc::detail::wincore::GetFrameRuntimeState(pFrame).modalDepth != 0;
        if (!fEnable) {
            if (!modal) {
                CWnd* pTop = impl__GetTopLevelParent_CWnd__QEBAPEAV1_XZ(pFrame);
                if (!pTop) impl__AfxThrowInvalidArgException__YAXXZ();
                const BOOL enabled = impl__IsWindowEnabled_CWnd__QEBAHXZ(pTop);
                pFrame->BeginModalState();
                impl__EnableWindow_CWnd__QEAAHH_Z(pTop, enabled);
            }
        } else if (modal) {
            pFrame->EndModalState();
        }
        return S_OK;
    } catch (CException* error) {
        if (error) error->Delete();
        return E_UNEXPECTED;
    } catch (...) {
        return E_UNEXPECTED;
    }
}

// Symbol: ?EnumAdvise@XOleObject@COleServerDoc@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumAdvise_XOleObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z(void* pThisItf, void** ppenumAdvise) {
    if (!ppenumAdvise) return E_POINTER;
    *ppenumAdvise = nullptr;
    return OLE_E_ADVISENOTSUPPORTED;
}

// COleServerDoc::XDataObject::EnumDAdvise -- retail RVA 0x269760 (mfc140u):
// ForwardToEmbeddedItem shape to the item's IDataObject, slot 11 (0x58).
// Symbol: ?EnumDAdvise@XDataObject@COleServerDoc@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumDAdvise_XDataObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z(void* pThisItf, void** ppenumAdvise) {
    return ForwardToEmbeddedItem<IDataObject>(pThisItf, kOff_m_xDataObject, ItemDataObject, [&](IDataObject* data) {
        return data->EnumDAdvise(reinterpret_cast<IEnumSTATDATA**>(ppenumAdvise));
    });
}

// COleServerDoc::XDataObject::EnumFormatEtc -- retail RVA 0x269510 (mfc140u):
// ForwardToEmbeddedItem shape to the item's IDataObject, slot 8 (0x40).
// Symbol: ?EnumFormatEtc@XDataObject@COleServerDoc@@UEAAJKPEAPEAUIEnumFORMATETC@@@Z
extern "C" long MS_ABI impl__EnumFormatEtc_XDataObject_COleServerDoc__UEAAJKPEAPEAUIEnumFORMATETC___Z(void* pThisItf, unsigned long dwDirection, void** ppenumFormatEtc) {
    return ForwardToEmbeddedItem<IDataObject>(pThisItf, kOff_m_xDataObject, ItemDataObject, [&](IDataObject* data) {
        return data->EnumFormatEtc(dwDirection, reinterpret_cast<IEnumFORMATETC**>(ppenumFormatEtc));
    });
}

// Symbol: ?EnumVerbs@XOleObject@COleServerDoc@@UEAAJPEAPEAUIEnumOLEVERB@@@Z
extern "C" long MS_ABI impl__EnumVerbs_XOleObject_COleServerDoc__UEAAJPEAPEAUIEnumOLEVERB___Z(void* pThisItf, void** ppenumOleVerb) {
    if (!ppenumOleVerb) return E_POINTER;
    *ppenumOleVerb = nullptr;
    return OLEOBJ_E_NOVERBS;
}

// COleServerDoc::XDataObject::GetCanonicalFormatEtc — DECODED (wave-4 review).
// The previous note said it "has no entry in the RVA map ... was not
// disassembled at all"; again that is only true of the MBCS map.  In
// mfc140u.dll it is at RVA 0x253c70 and the whole body is
//     mov  $0x40130,%eax
//     ret
// i.e. `return DATA_S_SAMEFORMATETC;`, with pformatetcOut left untouched.
// Alone among the nested-interface methods in this block it never dereferences
// its interface pointer, so it needs neither the +0x278-style sub-object
// layout nor CCmdTarget::GetInterface and can be transcribed exactly.  The
// generated `return 0` (S_OK) was wrong: S_OK means "pformatetcOut has been
// filled with a *different*, canonical FORMATETC", which this body never does.
// Symbol: ?GetCanonicalFormatEtc@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@0@Z
extern "C" long MS_ABI impl__GetCanonicalFormatEtc_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__0_Z(void* pThisItf, void* pformatectIn, void* pformatetcOut) {
    (void)pThisItf; (void)pformatectIn; (void)pformatetcOut;
    return (long)0x00040130L;   // DATA_S_SAMEFORMATETC — mfc140u 0x253c70
}

// COleServerDoc::XPersistStorage::GetClassID(CLSID*) -- retail RVA 0x2681a0
// (mfc140u), the whole body (a tail jump, no module state):
//     COleServerDoc* pThis = this - 0x270;          // `add $-0x270,%rcx`
//     return ((IPersistFile*)pThis->GetInterface(&IID_IPersistFile))
//                ->GetClassID(pClassID);            // .rdata 0x2d9b38; slot 3
// Same lookup as XPersistStorage::IsDirty below, with the same fallback to
// COleLinkingDoc's XPersistFile part (doc+0x220) when GetInterface is empty.
// Symbol: ?GetClassID@XPersistStorage@COleServerDoc@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistStorage_COleServerDoc__UEAAJPEAU_GUID___Z(void* pThisItf, GUID* pClassID) {
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xPersistStorage);
    auto* persist = reinterpret_cast<IPersistFile*>(
        impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &kIID_IPersistFile));
    if (persist) return persist->GetClassID(pClassID);
    return impl__GetClassID_XPersistFile_COleLinkingDoc__UEAAJPEAU_GUID___Z(
        reinterpret_cast<char*>(pThis) + kOff_m_xPersistFile, pClassID);
}

// Symbol: ?GetClientSite@XOleObject@COleServerDoc@@UEAAJPEAPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__GetClientSite_XOleObject_COleServerDoc__UEAAJPEAPEAUIOleClientSite___Z(
    void* part, IOleClientSite** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    if (!part) return E_UNEXPECTED;
    auto* site = DocFromPart(part, kOff_m_xOleObject)->m_retailTail.m_clientSite;
    if (site) site->AddRef();
    *result = site;
    return S_OK;
}

// Symbol: ?GetClipboardData@XOleObject@COleServerDoc@@UEAAJKPEAPEAUIDataObject@@@Z
extern "C" long MS_ABI impl__GetClipboardData_XOleObject_COleServerDoc__UEAAJKPEAPEAUIDataObject___Z(void* pThisItf, unsigned long dwReserved, void** ppDataObject) {
    if (!ppDataObject) return E_POINTER;
    *ppDataObject = nullptr;
    return E_NOTIMPL;
}

// COleServerDoc::XDataObject::GetData -- retail RVA 0x269220 (mfc140u):
// ForwardToEmbeddedItem shape to the item's IDataObject, slot 3 (0x18).
// Symbol: ?GetData@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void* pThisItf, void* pformatetcIn, void* pmedium) {
    return ForwardToEmbeddedItem<IDataObject>(pThisItf, kOff_m_xDataObject, ItemDataObject, [&](IDataObject* data) {
        return data->GetData(static_cast<FORMATETC*>(pformatetcIn), static_cast<STGMEDIUM*>(pmedium));
    });
}

// COleServerDoc::XDataObject::GetDataHere -- retail RVA 0x2692d0 (mfc140u):
// ForwardToEmbeddedItem shape to the item's IDataObject, slot 4 (0x20).
// Symbol: ?GetDataHere@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetDataHere_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(void* pThisItf, void* pformatetc, void* pmedium) {
    return ForwardToEmbeddedItem<IDataObject>(pThisItf, kOff_m_xDataObject, ItemDataObject, [&](IDataObject* data) {
        return data->GetDataHere(static_cast<FORMATETC*>(pformatetc), static_cast<STGMEDIUM*>(pmedium));
    });
}

// Symbol: ?GetExtent@XOleObject@COleServerDoc@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetExtent_XOleObject_COleServerDoc__UEAAJKPEAUtagSIZE___Z(void* pThisItf, unsigned long dwDrawAspect, SIZE* psizel) {
    if (!psizel) return E_POINTER;
    *psizel = {};
    return E_NOTIMPL;
}

// Symbol: ?GetMiscStatus@XOleObject@COleServerDoc@@UEAAJKPEAK@Z
extern "C" long MS_ABI impl__GetMiscStatus_XOleObject_COleServerDoc__UEAAJKPEAK_Z(void* pThisItf, unsigned long dwAspect, unsigned long* pdwStatus) {
    if (!pdwStatus) return E_POINTER;
    *pdwStatus = 0;
    return S_OK;
}

//-----------------------------------------------------------------------------
// Wave-5 pass over the remaining COleServerDoc nested-interface entry points.
// Every one below was disassembled in retail mfc140.dll (the image disas.py
// opens; unless a comment says otherwise, the RVAs cited in THIS block are
// mfc140.dll RVAs) and the comment on each is a transcription of that body, not
// an inference.
//
// WAVE-6 REVIEW: all thirty were re-resolved and re-disassembled in mfc140u.dll
// -- the image OpenMFC actually reimplements -- via disu.py /
// sym2rva_mfc140u.dll.json, and the bodies agree with the mfc140.dll ones
// instruction for instruction.  Four claims did not survive and are corrected
// in place, each marked CORRECTION: TranslateAcceleratorW is NOT missing from
// the RVA map (mfc140u 0x269b70); +0x48 is a CStringW in mfc140u, not a
// CStringA; SetClientSite's transcription had dropped a ReleaseDocSite call;
// and the vftable named below is COleServerDocEx's, not COleServerDoc's.
// SetMoniker, previously stubbed, is now implemented.  The IIDs, the vtable
// slots, the CRuntimeClass descriptors (COleClientItem, 240 bytes;
// COleServerItem, 224) and every helper RVA were re-checked in both images and
// all held.
//
// Sub-object offsets, read straight out of each METHOD_PROLOGUE (`lea -N(%rcx)`
// / `add $-N,%rcx`), all relative to the COleServerDoc:
//     XPersistStorage         doc+0x270
//     XOleObject              doc+0x278
//     XDataObject             doc+0x280
//     XOleInPlaceObject       doc+0x288
//     XOleInPlaceActiveObject doc+0x290
//
// COleServerDoc members these bodies touch (retail layout, NOT OpenMFC's):
//     +0x08 m_dwRef        +0x38 m_pModuleState
//     +0x48 a CString (path name; SaveCompleted calls Empty() on it -- see the
//           note there for why it is CStringW, not CStringA, in mfc140u)
//     +0x124 int (m_bEmbedded)
//     +0x1c8 IStorage* (root storage)             +0x1d0/+0x1d4 save flags
//     +0x1f0 defer-errors depth                   +0x230 m_lpClientSite
//     +0x250 m_pInPlaceFrame (COleIPFrameWnd*)    +0x268 m_pDocObjectServer
// (+0x90 m_bModified is reached only indirectly: no body in this block reads it,
// but Save's two virtual calls do.  Slot 26 at 0x96d40 is literally
// `mov 0x90(%rcx),%eax ; ret` and slot 27 at 0x96d30 is `mov %edx,0x90(%rcx) ;
// ret`, which is both where +0x90 comes from and why those two slots are named
// IsModified / SetModifiedFlag below -- neither has an exported name.)
//
// Vtable slots, recovered by locating in .rdata the one table in the image
// whose slot 0x270 holds ?GetMoniker@COleServerDoc@@ (0x2efe28 in mfc140.dll,
// 0x2f1ed8 in mfc140u.dll) and naming each entry through the RVA maps.  That
// table's slot 0 is ?GetThisClass@COleServerDocEx@@, i.e. it is
// COleServerDocEx's vftable: COleServerDoc itself has no vftable in the image,
// so this is the only place its slot assignment can be read.  Slots 94 and 101
// below therefore hold COleServerDocEx's overrides of those two virtuals; the
// slot indices, which is all these bodies depend on, are the same either way:
//     0x0d0 (26) IsModified      0x0d8 (27) SetModifiedFlag  (both unexported;
//                                named from their bodies, see above)
//     0x238 (71) GetStartPosition                0x270 (78) GetMoniker
//     0x2c0 (88) OnSetHostNames  0x2d0 (90) GetDocObjectServer-style factory
//     0x2e0 (92) OnDeactivate    0x2e8 (93) OnDeactivateUI
//     0x2f0 (94) OnDocWindowActivate             0x300 (96) OnSetItemRects
//     0x308 (97) OnReactivateAndUndo             0x310 (98) OnFrameWindowActivate
//     0x328 (101) OnResizeBorder 0x338 (103) OnNewEmbedding
//     0x340 (104) OnOpenEmbedding                0x348 (105) OnSaveEmbedding
// Slots 90 and 97 both hold 0x7260 == `xor %eax,%eax ; ret`, i.e. the base
// class returns NULL / FALSE from both.
//
// COleServerItem vtable slots reached through GetEmbeddedItem (retail 0x2647f0),
// vftable base 0x32cf68:
//     0x0d0 (26) OnSetExtent     0x0e8 (29) OnSetColorScheme (== 0x7260, FALSE)
//     0x0f8 (31) OnQueryUpdateItems              0x100 (32) OnUpdateItems
//     0x120 (36) OnInitFromData
//
// IIDs referenced (dumped from .rdata and checked against objidl/oleidl):
//     0x2d79d8 IID_IPersistStorage {0000010a}    0x2d7a08 IID_IDataObject {0000010e}
//     0x2d7a88 IID_IPersistFile   {0000010b}    0x2d7ae8 IID_IOleObject  {00000112}
//     0x2d7b38 IID_IOleInPlaceActiveObject {00000117}
// Helpers: 0x26ba50 = "QI or NULL" inline; 0x26ba84 = "Release member and NULL
// it"; 0x26bb70 = CCmdTarget::InternalRelease; 0x133df0 = AFX_MAINTAIN_STATE2
// ctor (the AFX_MANAGE_STATE prologue every one of these carries).
//
// SUPERSEDED (2026-11): COleServerDoc now carries its retail interface parts
// in m_retailTail (+0x270..+0x290, asserted above), so the bodies below recover
// the document with DocFromPart; the paragraph that follows is historical.
// Only the root-storage bodies (HandsOffStorage, Save, SaveCompleted) remain
// stubbed, each with a STUB note.
// WHY MOST OF THESE STAY STUBS.  Recovering `this` is the first thing every one
// of these bodies does, and OpenMFC's COleServerDoc embeds no nested interface
// sub-objects at all (afxole.h declares only m_bEmbedded plus 96 bytes of
// padding, and detail/InterfaceMapsSupport.cpp gives it the empty interface map
// g_imap_COleServerDoc = { base, g_ifaceEnd }).  So no caller can ever hold a
// pointer for which `p - 0x278` is a document, CCmdTarget::GetInterface returns
// NULL for every IID on this class, and none of the retail members above exist.
// Doing the subtraction anyway would read and write unrelated memory.  Each
// stub below therefore keeps `return 0` unless the retail body has a path that
// depends only on its arguments, or unless OpenMFC's own state makes the retail
// result determinate; those cases are implemented and each deviation is called
// out where it happens.
//
// The `this` parameter is now spelled out in every signature below.  MSVC
// mangles these methods without a leading `this`, so in an ms_abi function the
// FIRST declared parameter lands in RCX and receives the sub-object pointer --
// a body that dereferences its first named argument without a `void* pThisItf`
// in front of it would write through the interface pointer.
//-----------------------------------------------------------------------------

// COleServerDoc::XOleObject::GetMoniker(DWORD, DWORD, IMoniker**) -- retail
// 0x2676c0, transcribed in full:
//     if (ppmk == NULL)                       // %r9, the 4th argument
//         return E_POINTER;                   // 0x80004003
//     COleServerDoc* pThis = this - 0x278;
//     LPMONIKER pmk = openmfc::ole_dialog_abi::Call<78,IMoniker*>(pThis,dwAssign);   // vtable slot 78 (0x270),
//                                                    // retail 0x2650e0
//     *ppmk = pmk;
//     return pmk != NULL ? S_OK : E_FAIL;     // neg/sbb/not/and 0x80004005
// (dwWhichMoniker, in R8, is never read: it is simply left in place across the
// virtual call, which takes only dwAssign.)
// IMPLEMENTED IN PART: the E_POINTER guard depends only on the argument, so it
// is exact.  The document cannot be recovered, so the moniker cannot be asked
// for; the body then takes retail's own "no moniker" outcome, *ppmk = NULL plus
// E_FAIL.  That is a DEVIATION only in that retail might have produced a
// moniker; it is deliberately preferred to the generated `return 0`, which
// reported S_OK while leaving *ppmk uninitialised.
// Symbol: ?GetMoniker@XOleObject@COleServerDoc@@UEAAJKKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__GetMoniker_XOleObject_COleServerDoc__UEAAJKKPEAPEAUIMoniker___Z(
    void* pThisItf, unsigned long dwAssign, unsigned long dwWhichMoniker, void** ppmk)
{
    (void)pThisItf; (void)dwAssign; (void)dwWhichMoniker;
    if (!ppmk) return (long)0x80004003L;    // E_POINTER -- retail's own guard
    *ppmk = nullptr;
    return (long)0x80004005L;               // E_FAIL -- retail's no-moniker path
}

// COleServerDoc::XOleObject::GetUserClassID(CLSID*) -- retail 0x267aa0,
// transcribed in full (it is a tail-jump, so there is nothing else in it):
//     COleServerDoc* pThis = this - 0x278;
//     return ((IPersistFile*)pThis->GetInterface(&IID_IPersistFile))
//                ->GetClassID(pClassID);   // IPersist slot 3 (0x18)
// The IID at 0x2d7a88 is {0000010b-...} == IID_IPersistFile, so this asks the
// document's XPersistFile part (COleLinkingDoc's), not its XPersistStorage.
// Symbol: ?GetUserClassID@XOleObject@COleServerDoc@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetUserClassID_XOleObject_COleServerDoc__UEAAJPEAU_GUID___Z(
    void* pThisItf, GUID* pClassID)
{
    if (!pClassID) return E_POINTER;
    *pClassID = CLSID_NULL;
    if (!pThisItf) return E_UNEXPECTED;
    auto* doc = DocFromPart(pThisItf, kOff_m_xOleObject);
    auto* persist = static_cast<IPersistFile*>(doc->GetInterface(&IID_IPersistFile));
    return persist ? persist->GetClassID(pClassID) : E_NOINTERFACE;
}

// COleServerDoc::XOleObject::GetUserType(DWORD, LPOLESTR*) -- retail 0x267ae0,
// transcribed in full:
//     COleServerDoc* pThis = this - 0x278;
//     *ppszUserType = NULL;
//     CLSID clsid;
//     ((IOleObject*)pThis->GetInterface(&IID_IOleObject))
//         ->GetUserClassID(&clsid);        // IOleObject slot 15 (0x78)
//     return ::OleRegGetUserType(clsid, dwFormOfType, ppszUserType);
//                                          // ole32 import at 0x2c5ba0
// OpenMFC propagates GetUserClassID's HRESULT if the document lacks a class ID.
// Symbol: ?GetUserType@XOleObject@COleServerDoc@@UEAAJKPEAPEA_W@Z
extern "C" long MS_ABI impl__GetUserType_XOleObject_COleServerDoc__UEAAJKPEAPEA_W_Z(
    void* pThisItf, unsigned long dwFormOfType, wchar_t** ppszUserType)
{
    if (!ppszUserType) return E_POINTER;
    *ppszUserType = nullptr;
    CLSID clsid{};
    const auto result = impl__GetUserClassID_XOleObject_COleServerDoc__UEAAJPEAU_GUID___Z(pThisItf, &clsid);
    return FAILED(result) ? result : ::OleRegGetUserType(clsid, dwFormOfType, ppszUserType);
}

// Symbol: ?GetWindow@XOleInPlaceActiveObject@COleServerDoc@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(
    void* part, HWND* window) {
    if (!window) return E_POINTER;
    auto* frame = part ? DocFromPart(part, kOff_m_xOleInPlaceActiveObject)->m_retailTail.m_pInPlaceFrame : nullptr;
    *window = frame ? frame->GetSafeHwnd() : nullptr;
    return *window ? S_OK : E_FAIL;
}

// Symbol: ?GetWindow@XOleInPlaceObject@COleServerDoc@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(
    void* part, HWND* window) {
    void* active = part ? &DocFromPart(part, kOff_m_xOleInPlaceObject)->m_retailTail.m_xOleInPlaceActiveObject : nullptr;
    return impl__GetWindow_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(active, window);
}

// COleServerDoc::XPersistStorage::HandsOffStorage() -- retail RVA 0x2684d0
// (mfc140u), transcribed:
//     COleServerDoc* pThis = this - 0x270;
//     if (pThis->m_lpRootStg@0x1c8 != NULL) {
//         POSITION pos = openmfc::ole_dialog_abi::Call<71,COleClientItem*>(pThis);          // vtable 0x238
//         while ((pItem = GetNextItemOfKind(pos,              // 0x254120
//                     RUNTIME_CLASS(COleClientItem))) != NULL) {  // .rdata 0x32e788
//             IPersistStorage* p = QI(pItem->m_lpObject, IID_IPersistStorage);
//             p->HandsOffStorage(); p->Release();             // slots 9, 2
//             pItem->[0x7f] = 1;                              // BYTE flag
//         }
//         RELEASE(pThis->m_lpRootStg);                         // helper 0x26ccc4
//     }
//     return S_OK;
// Symbol: ?HandsOffStorage@XPersistStorage@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__HandsOffStorage_XPersistStorage_COleServerDoc__UEAAJXZ(
    void* pThisItf)
{
    auto* doc=DocFromPart(pThisItf,kOff_m_xPersistStorage);
    openmfc::detail::CmdTargetModuleScope module(doc->m_pModuleState);
    if(doc->m_lpRootStg) {
        POSITION pos=reinterpret_cast<POSITION>(openmfc::ole_dialog_abi::Call<71,void*>(doc));
        while(auto* item=doc->GetNextClientItem(pos)) {
            IPersistStorage* persist=nullptr;
            if(item->m_lpObject && SUCCEEDED(item->m_lpObject->QueryInterface(IID_IPersistStorage,reinterpret_cast<void**>(&persist)))) {
                persist->HandsOffStorage();persist->Release();
                item->m_bNeedCommit=TRUE;
            }
        }
        doc->m_lpRootStg->Release();doc->m_lpRootStg=nullptr;
    }
    return S_OK;
}

// COleServerDoc::XOleInPlaceObject::InPlaceDeactivate() -- retail RVA
// 0x269890 (mfc140u; 0x268650 in mfc140), transcribed from the mfc140u
// disassembly:
//     COleServerDoc* pThis = this - 0x288;        // `lea -0x288(%rcx),%rbx`
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);   // call 0x133170 =
//                                                 // ??0AFX_MAINTAIN_STATE2@@
//     pThis->InternalAddRef();                    // `lock incl 0x8(%rbx)`
//     if (pThis->m_pInPlaceFrame@0x250 != NULL)   // `cmpq $0x0,0x250(%rbx)`
//         openmfc::ole_dialog_abi::Call<92,void>(pThis);                  // vtable byte 0x2e0 (slot 92)
//     pThis->InternalRelease();                   // call 0x26cdb0
//     return S_OK;                                // `xor %edi,%edi`, stored at
//                                                 // 0x2698e0 on the normal path
// The OnDeactivate call runs inside an MFC TRY: 0x8000ffff (E_UNEXPECTED) is
// stored to the frame's result slot before it, and the catch path re-enters
// at 0x2698e6 and returns whatever that slot holds.  The normal path jumps
// over that reload, so it returns S_OK whether or not the frame existed.
// Slot 92 of the vftable at mfc140u .rdata 0x2f1ed8 -- COleServerDocEx's; the
// base class has none of its own in the image, and this slot is not
// overridden there -- holds ?OnDeactivate@COleServerDoc@@ (0x267d70), which
// is how the call is named.
// Reachability: core/ole/CDocObjectServer.cpp calls this thunk with
// m_pOwner + 0x288 (IOleDocumentView::SetInPlaceSite and ::Show), so the
// `this - 0x288` recovery lands on a real OpenMFC COleServerDoc there.
// Deviations:
//   * AFX_MANAGE_STATE is not reproduced: retail's m_pModuleState is at +0x38,
//     but OpenMFC's CCmdTarget is 32 bytes and its CDocument keeps its own
//     members from +0x20 on (m_bAutoDelete +0x34, per core/doc/CDocument.cpp),
//     so +0x38 holds no module state in an OpenMFC document.
//   * OnDeactivate is called through its thunk, not vtable slot 92, so a
//     derived override is not picked up.  The +0x250 word is zero-filled
//     padding nothing in OpenMFC writes, so the call does not run today (and
//     OnDeactivate is itself still a documented stub).
//   * the TRY/CATCH is not reproduced.
// The AddRef/Release pair is kept: net zero, since OpenMFC's InternalRelease
// never runs a final release.
// Symbol: ?InPlaceDeactivate@XOleInPlaceObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__InPlaceDeactivate_XOleInPlaceObject_COleServerDoc__UEAAJXZ(
    void* pThisItf)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleInPlaceObject);
    ::InterlockedIncrement(RefWord(pThis));
    openmfc::ole_dialog_abi::Call<92,void>(pThis);
    impl__InternalRelease_CCmdTarget__QEAAKXZ(pThis);
    return S_OK;
}

// COleServerDoc::XOleObject::InitFromData(IDataObject*, BOOL, DWORD) -- retail
// RVA 0x268950 (mfc140u), transcribed:
//     AFX_MANAGE_STATE(pThis->m_pModuleState);
//     COleServerItem* pItem = pThis->GetEmbeddedItem();       // 0x265a40
//     COleDataObject dataObject;                              // on the stack
//     dataObject.Attach(pDataObject, FALSE);                  // 0x2528e0
//     BOOL b = pItem->OnInitFromData(&dataObject, fCreation); // item vtable 0x120
//     // ~COleDataObject
//     return b ? S_OK : S_FALSE;                              // `sete`
// inside an MFC TRY whose catch path returns the processed exception code.
// Deviations: the item is GetEmbeddedServerItem() (see IsUpToDate below) and
// E_FAIL is returned when there is none (retail faults); OnInitFromData is
// called through its thunk (OpenMFC's COleServerItem declares no such
// virtual).  dwReserved is never read, as in retail.
// Symbol: ?InitFromData@XOleObject@COleServerDoc@@UEAAJPEAUIDataObject@@HK@Z
extern "C" long MS_ABI impl__InitFromData_XOleObject_COleServerDoc__UEAAJPEAUIDataObject__HK_Z(
    void* pThisItf, void* pDataObject, int fCreation, unsigned long dwReserved)
{
    (void)dwReserved;
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleObject);
    openmfc::detail::CmdTargetModuleScope state(pThis->m_pModuleState);
    try {
        COleServerItem* pItem = pThis->GetEmbeddedServerItem();
        if (!pItem) return E_FAIL;
        COleDataObject dataObject;
        dataObject.Attach(static_cast<IDataObject*>(pDataObject), FALSE);
        return impl__OnInitFromData_COleServerItem__UEAAHPEAVCOleDataObject__H_Z(pItem, &dataObject, fCreation)
            ? S_OK : S_FALSE;
    } catch (CException* error) {
        return ProcessAndDelete(error);
    } catch (...) {
        return E_UNEXPECTED;
    }
}

// COleServerDoc::XPersistStorage::InitNew(IStorage*) -- retail RVA 0x268210
// (mfc140u), transcribed:
//     AFX_MANAGE_STATE(pThis->m_pModuleState);
//     SCODE sc = S_OK;
//     TRY { pThis->OnNewEmbedding(pStg); }      // vtable 0x338 (slot 103)
//     CATCH_ALL(e) { sc = COleException::Process(e); }
//     return sc;
// OnNewEmbedding is called through its thunk (OpenMFC's COleServerDoc does not
// declare it virtual), so a derived override is not picked up.
// Symbol: ?InitNew@XPersistStorage@COleServerDoc@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__InitNew_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(
    void* pThisItf, void* pStg)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xPersistStorage);
    openmfc::detail::CmdTargetModuleScope state(pThis->m_pModuleState);
    try {
        openmfc::ole_dialog_abi::Call<103,void>(pThis,static_cast<IStorage*>(pStg));
        return S_OK;
    } catch (CException* error) {
        return ProcessAndDelete(error);
    } catch (...) {
        return E_UNEXPECTED;
    }
}

// COleServerDoc::XPersistStorage::IsDirty() -- retail RVA 0x2681e0 (mfc140u;
// 0x266fa0 in mfc140), the whole body, a tail-jump with no module state:
//     COleServerDoc* pThis = this - 0x270;     // `add $-0x270,%rcx`
//     return ((IPersistFile*)pThis->GetInterface(&IID_IPersistFile))
//                ->IsDirty();                  // call 0x26ce40, then byte 0x20
//                                              // (IPersistFile slot 4)
// The IID operand is mfc140u .rdata 0x2d9b38 = {0000010B-...} ==
// IID_IPersistFile.  COleServerDoc's retail interface map has no IPersistFile
// entry; COleLinkingDoc's (mfc140u 0x3304a8) maps it to nOffset 0x220, its
// XPersistFile part, whose IsDirty (0x25e760, `lea -0x220(%rcx)`) answers
// IsModified() ? S_OK : S_FALSE.  So the lookup lands on COleLinkingDoc's part
// unless a derived class maps IPersistFile itself.
// Deviation: OpenMFC's GetInterface returns NULL for every IID on this class
// (it walks CCmdTarget's own map; see core/runtime/CCmdTarget.cpp), where
// retail would dereference the NULL.  The GetInterface call is kept so a
// derived map is honoured once lookup works; on NULL this forwards to the part
// retail's base-class map resolves to -- COleLinkingDoc's XPersistFile at
// doc + 0x220 -- through its implemented thunk.
// Reachability: nothing hands out this doc + 0x270 part today (the OpenMFC
// interface map for COleServerDoc is empty and no in-tree caller forwards to
// this thunk); the body is written against the retail layout above.
// Symbol: ?IsDirty@XPersistStorage@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistStorage_COleServerDoc__UEAAJXZ(
    void* pThisItf)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xPersistStorage);
    IPersistFile* pPersistFile = reinterpret_cast<IPersistFile*>(
        impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &kIID_IPersistFile));
    if (pPersistFile != nullptr)
        return pPersistFile->IsDirty();
    return impl__IsDirty_XPersistFile_COleLinkingDoc__UEAAJXZ(
        reinterpret_cast<char*>(pThis) + kOff_m_xPersistFile);
}

// COleServerDoc::XOleObject::IsUpToDate() -- retail RVA 0x268c70 (mfc140u;
// 0x267a30 in mfc140), read from the mfc140u disassembly:
//     COleServerDoc* pThis = this - 0x278;      // `lea -0x278(%rcx),%rbx`
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);   // call 0x133170
//     COleServerItem* pItem = pThis->GetEmbeddedItem();   // call 0x265a40
//     BOOL b = pItem->OnQueryUpdateItems();     // item vtable byte 0xf8 (slot 31)
//     return b ? S_FALSE : S_OK;                // `xor %eax,%eax; test; setne %al`
// inside an MFC TRY whose catch path re-enters at 0x268cb5 and returns the
// frame's result slot.  (In mfc140u, ?OnQueryUpdateItems@COleServerItem@@
// (0x26a1f0) and ?OnUpdateItems@ (0x26a260) sit adjacent in .rdata at
// 0x32f220/0x32f228, consistent with slots 31/32.)  pItem is not null-checked.
// Retail's GetEmbeddedItem (0x265a40 mfc140u) is `if (m_pEmbeddedItem@0x248 ==
// NULL) { m_pEmbeddedItem = OnGetEmbeddedItem() /*vtable byte 0x2b0*/;
// <call 0x26cd80 on it>; } return m_pEmbeddedItem;`.
// Reachability: core/ole/CDocObjectServer.cpp's XOleObject::IsUpToDate calls
// this thunk with m_pOwner + 0x278, so `this - 0x278` lands on a real OpenMFC
// COleServerDoc there.
// Deviations, stated:
//   * The item is NOT obtained the retail way.  OpenMFC's exported
//     GetEmbeddedItem (core/ole/Thunks.cpp) returns
//     COleServerDoc::GetEmbeddedItem() -> OnGetEmbeddedItem(), a
//     COleClientItem cast to COleServerItem*, so it cannot be used, and
//     retail's m_pEmbeddedItem@0x248 is not modeled.  This uses
//     GetEmbeddedServerItem() (defined earlier in this file): the first
//     COleServerItem registered for this document in the ServerDocState side
//     table (the COleServerItem constructor registers it through
//     AddServerDocItem, detail/OlecoreSupport.cpp, which sets both the item's
//     m_pServerDoc and m_pDocument to this document).  Base
//     COleServerItem::OnQueryUpdateItems (retail RVA 0x26a1f0 (mfc140u;
//     0x268fb0 in mfc140), transcribed in core/ole/COleServerItem.cpp) reads
//     only the item's document -- retail m_pDocument@0x40, the OpenMFC
//     transcription GetDocument() == m_pServerDoc -- and walks that
//     document's client items, so for the base implementation any server
//     item of this document gives the same answer as retail's embedded item.
//   * No lazy creation: retail creates the embedded item through
//     OnGetEmbeddedItem when none exists; here, when the document has no
//     server item, the body returns S_OK (nothing is known to be stale)
//     instead of creating one.
//   * OnQueryUpdateItems is called through its thunk, not item vtable slot 31,
//     so a derived override is not picked up.
//   * AFX_MANAGE_STATE and the TRY/CATCH are not reproduced (the +0x38 word is
//     not a module-state pointer in an OpenMFC document; see
//     XOleInPlaceObject::InPlaceDeactivate above).
// Symbol: ?IsUpToDate@XOleObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__IsUpToDate_XOleObject_COleServerDoc__UEAAJXZ(
    void* pThisItf)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleObject);
    COleServerItem* pItem = pThis->GetEmbeddedServerItem();
    if (pItem == nullptr)
        return S_OK;                              // deviation: retail never gets here
    return impl__OnQueryUpdateItems_COleServerItem__UEAAHXZ(pItem) ? S_FALSE : S_OK;
}

// COleServerDoc::XPersistStorage::Load(IStorage*) -- retail RVA 0x268280
// (mfc140u), transcribed:
//     AFX_MANAGE_STATE(pThis->m_pModuleState);
//     SCODE sc = S_OK;
//     TRY {
//         ++pThis->m_bDeferErrors@0x1f0;          // BeginDeferErrors (inline)
//         pThis->OnOpenEmbedding(pStg);           // vtable 0x340 (slot 104)
//     } CATCH_ALL(e) { sc = COleException::Process(e); }
//     return pThis->EndDeferErrors(sc);           // 0x25e650
// The depth counter is OpenMFC's S_COleLinkingDocExtra::nDeferErrors (see
// DeferErrorDepth); OnOpenEmbedding goes through its thunk.
// Symbol: ?Load@XPersistStorage@COleServerDoc@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__Load_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(
    void* pThisItf, void* pStg)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xPersistStorage);
    openmfc::detail::CmdTargetModuleScope state(pThis->m_pModuleState);
    long sc = S_OK;
    try {
        ++DeferErrorDepth(pThis);
        openmfc::ole_dialog_abi::Call<104,void>(pThis,static_cast<IStorage*>(pStg));
    } catch (CException* error) {
        sc = ProcessAndDelete(error);
    } catch (...) {
        sc = E_UNEXPECTED;
    }
    return impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(pThis, sc);
}

// Symbol: ?OnDocWindowActivate@XOleInPlaceActiveObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__OnDocWindowActivate_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(
    void* part, int active) {
    if (!part) return E_POINTER;
    auto* document = DocFromPart(part, kOff_m_xOleInPlaceActiveObject);
    try {
        openmfc::detail::CmdTargetModuleScope state(document->m_pModuleState);
        ServerDocAccess::NotifyDocWindowActivate(document, active);
        return S_OK;
    } catch (CException* error) {
        if (!error) return E_UNEXPECTED;
        const auto result = impl__Process_COleException__SAJPEBVCException___Z(error);
        error->Delete();
        return result;
    } catch (...) {
        return E_UNEXPECTED;
    }
}

// COleServerDoc::XOleInPlaceActiveObject::OnFrameWindowActivate(BOOL) -- retail
// RVA 0x269c50 (mfc140u), transcribed:
//     COleServerDoc* pThis = this - 0x290;
//     AFX_MANAGE_STATE(pThis->m_pModuleState);
//     SCODE sc = E_UNEXPECTED;
//     TRY { pThis->OnFrameWindowActivate(fActivate);   // vtable 0x310 (slot 98)
//           sc = S_OK; } END_TRY
//     return sc;
// OnFrameWindowActivate goes through its thunk (not declared virtual in
// OpenMFC's COleServerDoc).
// Symbol: ?OnFrameWindowActivate@XOleInPlaceActiveObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__OnFrameWindowActivate_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(
    void* pThisItf, int fActivate)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleInPlaceActiveObject);
    openmfc::detail::CmdTargetModuleScope state(pThis->m_pModuleState);
    try {
        impl__OnFrameWindowActivate_COleServerDoc__MEAAXH_Z(pThis, fActivate);
        return S_OK;
    } catch (CException* error) {
        if (error) error->Delete();
        return E_UNEXPECTED;
    } catch (...) {
        return E_UNEXPECTED;
    }
}

// COleServerDoc::XDataObject::QueryGetData -- retail RVA 0x269380 (mfc140u):
// ForwardToEmbeddedItem shape to the item's IDataObject, slot 5 (0x28).
// Symbol: ?QueryGetData@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@@Z
extern "C" long MS_ABI impl__QueryGetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC___Z(
    void* pThisItf, void* pformatetc)
{
    return ForwardToEmbeddedItem<IDataObject>(pThisItf, kOff_m_xDataObject, ItemDataObject, [&](IDataObject* data) {
        return data->QueryGetData(static_cast<FORMATETC*>(pformatetc));
    });
}

// COleServerDoc::XOleInPlaceObject::ReactivateAndUndo() -- retail 0x268800,
// transcribed in full:
//     COleServerDoc* pThis = this - 0x288;
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);
//     BOOL b = pThis->OnReactivateAndUndo();   // vtable slot 97 (0x308)
//     return b ? S_OK : INPLACE_E_NOTUNDOABLE; // 0x800401a0; neg/sbb/not/and
// IMPLEMENTED: slot 97 of the COleServerDoc vftable holds 0x7260, which is the
// shared `xor %eax,%eax ; ret`, so the base class returns FALSE and retail's
// answer for a document that does not override is INPLACE_E_NOTUNDOABLE.
// OpenMFC's own COleServerDoc::OnReactivateAndUndo (in this file, decoded from
// mfc140u 0x71e0) likewise returns FALSE, so this result is determinate here.
// A derived document that overrode OnReactivateAndUndo could return S_OK in
// retail; that case cannot be reached at all in OpenMFC.  The generated
// `return 0` claimed the undo had succeeded.
// Symbol: ?ReactivateAndUndo@XOleInPlaceObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__ReactivateAndUndo_XOleInPlaceObject_COleServerDoc__UEAAJXZ(
    void* pThisItf)
{
    (void)pThisItf;
    return (long)0x800401A0L;               // INPLACE_E_NOTUNDOABLE
}

// Symbol: ?ResizeBorder@XOleInPlaceActiveObject@COleServerDoc@@UEAAJPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" long MS_ABI impl__ResizeBorder_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    void* part, LPCRECT border, IOleInPlaceUIWindow* window, BOOL main) {
    if (!part || !window) return E_POINTER;
    auto* document = DocFromPart(part, kOff_m_xOleInPlaceActiveObject);
    try {
        openmfc::detail::CmdTargetModuleScope state(document->m_pModuleState);
        ServerDocAccess::NotifyResizeBorder(document, border, window, main);
        return S_OK;
    } catch (CException* error) {
        if (!error) return E_UNEXPECTED;
        const auto result = impl__Process_COleException__SAJPEBVCException___Z(error);
        error->Delete();
        return result;
    } catch (...) {
        return E_UNEXPECTED;
    }
}

// COleServerDoc::XPersistStorage::Save(IStorage*, BOOL) -- retail RVA 0x268310
// (mfc140u), transcribed:
//     AFX_MANAGE_STATE(pThis->m_pModuleState);
//     if (fSameAsLoad && !openmfc::ole_dialog_abi::Call<26,BOOL>(pThis))    // vtable 0xd0
//         return S_OK;
//     SCODE sc = S_OK;
//     TRY {
//         ++pThis->m_bDeferErrors@0x1f0;
//         pThis->m_bRemember@0x1d4 = FALSE;
//         pThis->m_bSameAsLoad@0x1d0 = fSameAsLoad;
//         pThis->OnSaveEmbedding(pStgSave);       // vtable 0x348 (slot 105)
//         if (fSameAsLoad) {
//             openmfc::ole_dialog_abi::Call<27,void>(pThis,FALSE);      // vtable 0xd8
//             pThis->NotifyAllItems(OLE_SAVED, 0);   // 0x265ba0
//         }
//     } CATCH_ALL(e) { sc = COleException::Process(e); }
//     sc = pThis->EndDeferErrors(sc);             // 0x25e650
//     pThis->m_bRemember = TRUE;
//     return sc;
// Symbol: ?Save@XPersistStorage@COleServerDoc@@UEAAJPEAUIStorage@@H@Z
extern "C" long MS_ABI impl__Save_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage__H_Z(
    void* pThisItf, void* pStgSave, int fSameAsLoad)
{
    using openmfc::ole_dialog_abi::Call;
    auto* doc=DocFromPart(pThisItf,kOff_m_xPersistStorage);
    openmfc::detail::CmdTargetModuleScope module(doc->m_pModuleState);
    if(fSameAsLoad && !Call<26,BOOL>(doc))return S_OK;
    long sc=S_OK;
    try {
        ++doc->m_bDeferErrors;doc->m_bRemember=FALSE;doc->m_bSameAsLoad=fSameAsLoad;
        Call<105,void>(doc,static_cast<IStorage*>(pStgSave));
        if(fSameAsLoad) {
            Call<27,void>(doc,FALSE);
            impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(doc,1,0);
        }
    } catch(CException* error) { sc=ProcessAndDelete(error); }
    sc=impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(doc,sc);
    doc->m_bRemember=TRUE;
    return sc;
}

// COleServerDoc::XPersistStorage::SaveCompleted(IStorage*) -- retail RVA
// 0x268420 (mfc140u), transcribed:
//     AFX_MANAGE_STATE(pThis->m_pModuleState);
//     pThis->CommitItems(pStgNew != NULL, pStgNew);       // 0x254510
//     if (pStgNew != NULL) {
//         pStgNew->AddRef();
//         RELEASE(pThis->m_lpRootStg@0x1c8); pThis->m_lpRootStg = pStgNew;
//         pThis->m_strPathName@0x48.Empty();              // CSimpleStringT<wchar_t>
//         pThis->m_bEmbedded@0x124 = TRUE;
//         pThis->NotifyAllItems(OLE_SAVED, 0);            // 0x265ba0
//     }
//     return S_OK;
// Symbol: ?SaveCompleted@XPersistStorage@COleServerDoc@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__SaveCompleted_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(
    void* pThisItf, void* pStgNew)
{
    auto* doc=DocFromPart(pThisItf,kOff_m_xPersistStorage);
    openmfc::detail::CmdTargetModuleScope module(doc->m_pModuleState);
    auto* storage=static_cast<IStorage*>(pStgNew);
    impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(doc,storage!=nullptr,storage);
    if(storage) {
        storage->AddRef();if(doc->m_lpRootStg)doc->m_lpRootStg->Release();
        doc->m_lpRootStg=storage;doc->m_strPathName.Empty();doc->m_bEmbedded=TRUE;
        impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(doc,1,0);
    }
    return S_OK;
}

// Symbol: ?SetClientSite@XOleObject@COleServerDoc@@UEAAJPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__SetClientSite_XOleObject_COleServerDoc__UEAAJPEAUIOleClientSite___Z(
    void* part, IOleClientSite* site) {
    if (!part) return E_UNEXPECTED;
    auto* object = static_cast<COleServerDoc::XOleObject*>(part);
    return object->COleServerDoc::XOleObject::SetClientSite(site);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetClientSite(IOleClientSite* site) {
    auto* document = DocFromPart(this, kOff_m_xOleObject);
    openmfc::detail::CmdTargetModuleScope module(document->m_pModuleState);
    auto& tail = document->m_retailTail;
    if (tail.m_inPlaceTransition()) return site == tail.m_clientSite ? S_OK : E_UNEXPECTED;
    const auto release = [](IUnknown* value) { value->Release(); };
    if (site) site->AddRef();
    std::unique_ptr<IOleClientSite, decltype(release)> newClient(site, release);

    IOleDocumentSite* queried = nullptr;
    if (site) site->QueryInterface(IID_IOleDocumentSite, reinterpret_cast<void**>(&queried));
    std::unique_ptr<IOleDocumentSite, decltype(release)> newSite(queried, release);

    auto* server = tail.m_pDocObjectServer ? tail.m_pDocObjectServer : tail.m_ownedDocObjectServer();
    if (!server && newSite) {
        try {
            server = openmfc::ole_dialog_abi::Call<90,CDocObjectServer*>(document,newSite.get());
        } catch (CException* error) {
            if (error) error->Delete();
            return E_UNEXPECTED;
        } catch (const std::bad_alloc&) {
            return E_OUTOFMEMORY;
        } catch (...) {
            return E_UNEXPECTED;
        }
        if (server) {
            newSite.release();
            tail.m_ownedDocObjectServer() = server;
        }
    } else if (server) {
        // Keep the server allocated while COM parts can still retain the document.
        if (!newSite || site != tail.m_clientSite)
            server->m_xOleDocumentView.SetInPlaceSite(nullptr);
        server->SetDocSite(newSite.release());
    }

    if (site != tail.m_clientSite && (tail.m_inPlaceState() || tail.m_pInPlaceFrame))
        openmfc::ole_dialog_abi::Call<92,void>(document);
    tail.m_pDocObjectServer = server && server->m_pDocSite ? server : nullptr;
    auto* previous = std::exchange(tail.m_clientSite, newClient.release());
    if (previous) previous->Release();
    return S_OK;
}

// COleServerDoc::XOleObject::SetColorScheme(LOGPALETTE*) -- retail 0x267f50,
// transcribed in full:
//     COleServerDoc* pThis = this - 0x278;
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);
//     COleServerItem* pItem = pThis->GetEmbeddedItem();   // 0x2647f0
//     BOOL b = pItem->OnSetColorScheme(lpLogpal);  // item vtable slot 29
//                                                  // (0xe8)
//     return b ? S_OK : E_NOTIMPL;                 // 0x80004001 preloaded,
//                                                  // cmovne clears it
// IMPLEMENTED: slot 29 of the COleServerItem vftable (base 0x32cf68) holds
// 0x7260 == `xor %eax,%eax ; ret`, so the base item returns FALSE and retail's
// answer for an item that does not override OnSetColorScheme is E_NOTIMPL.
// OpenMFC's own COleServerItem::OnSetColorScheme (core/ole/COleServerItem.cpp)
// also returns FALSE, so E_NOTIMPL is the determinate result here.  A derived
// item that overrode it could yield S_OK in retail; that path cannot be reached
// in OpenMFC.  The generated `return 0` claimed the palette had been accepted.
// Symbol: ?SetColorScheme@XOleObject@COleServerDoc@@UEAAJPEAUtagLOGPALETTE@@@Z
extern "C" long MS_ABI impl__SetColorScheme_XOleObject_COleServerDoc__UEAAJPEAUtagLOGPALETTE___Z(
    void* pThisItf, void* lpLogpal)
{
    (void)pThisItf; (void)lpLogpal;
    return (long)0x80004001L;               // E_NOTIMPL
}

// COleServerDoc::XDataObject::SetData -- retail RVA 0x269430 (mfc140u):
// ForwardToEmbeddedItem shape to the item's IDataObject, slot 7 (0x38).
// Symbol: ?SetData@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" long MS_ABI impl__SetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(
    void* pThisItf, void* pformatetc, void* pmedium, int fRelease)
{
    return ForwardToEmbeddedItem<IDataObject>(pThisItf, kOff_m_xDataObject, ItemDataObject, [&](IDataObject* data) {
        return data->SetData(static_cast<FORMATETC*>(pformatetc), static_cast<STGMEDIUM*>(pmedium), fRelease);
    });
}

// COleServerDoc::XOleObject::SetExtent(DWORD, SIZEL*) -- retail 0x267b60,
// transcribed in full:
//     COleServerDoc* pThis = this - 0x278;
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);
//     if (lpsizel == NULL)                     // %r8, the 2nd argument
//         return E_INVALIDARG;                 // 0x80070057
//     COleServerItem* pItem = pThis->GetEmbeddedItem();   // 0x2647f0
//     CSize size = *lpsizel;                   // copied to the stack first
//     BOOL b = pItem->OnSetExtent(dwDrawAspect, size);    // item vtable slot
//                                                         // 26 (0xd0)
//     return b ? S_OK : E_FAIL;                // neg/sbb/not/and 0x80004005
// (Retail COleServerItem::OnSetExtent, 0x2690a0, stores the size only for
// DVASPECT_CONTENT and returns FALSE for every other aspect.)
// IMPLEMENTED IN PART: the E_INVALIDARG guard depends only on the argument, so
// it is exact.  With no document there is no item to store the extent in, so
// the body then reports E_FAIL -- retail's own "the item refused" outcome, and
// an honest one here because nothing was stored.  DEVIATION: retail with a
// DVASPECT_CONTENT extent and a live item would have returned S_OK.  The
// generated `return 0` claimed the resize had been accepted.
// Symbol: ?SetExtent@XOleObject@COleServerDoc@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__SetExtent_XOleObject_COleServerDoc__UEAAJKPEAUtagSIZE___Z(
    void* pThisItf, unsigned long dwDrawAspect, SIZE* lpsizel)
{
    (void)pThisItf; (void)dwDrawAspect;
    if (!lpsizel) return (long)0x80070057L;  // E_INVALIDARG -- retail's guard
    return (long)0x80004005L;                // E_FAIL -- extent not stored
}

// COleServerDoc::XOleObject::SetHostNames(LPCOLESTR, LPCOLESTR) -- retail RVA
// 0x2686a0 (mfc140u), transcribed:
//     AFX_MANAGE_STATE(pThis->m_pModuleState);
//     CString strHost(szContainerApp), strHostObj(szContainerObj);  // 0xdcb0
//     openmfc::ole_dialog_abi::Call<88,void>(pThis,szContainerApp ? (LPCTSTR)strHost : NULL,
//                           szContainerObj ? (LPCTSTR)strHostObj : NULL);
//                                                  // vtable 0x2c0; neg/sbb/and
//     return S_OK;
// OnSetHostNames is OpenMFC's declared virtual, so this dispatches the same way.
// Symbol: ?SetHostNames@XOleObject@COleServerDoc@@UEAAJPEB_W0@Z
extern "C" long MS_ABI impl__SetHostNames_XOleObject_COleServerDoc__UEAAJPEB_W0_Z(
    void* pThisItf, const wchar_t* szContainerApp, const wchar_t* szContainerObj)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleObject);
    openmfc::detail::CmdTargetModuleScope state(pThis->m_pModuleState);
    const CString strHost(szContainerApp);
    const CString strHostObj(szContainerObj);
    openmfc::ole_dialog_abi::Call<88,void>(pThis,szContainerApp ? static_cast<const wchar_t*>(strHost) : nullptr,
                          szContainerObj ? static_cast<const wchar_t*>(strHostObj) : nullptr);
    return S_OK;
}

// COleServerDoc::XOleObject::SetMoniker(DWORD, IMoniker*) -- retail 0x2675e0,
// transcribed in full:
//     COleServerDoc* pThis = this - 0x278;
//     LPOLECLIENTSITE pSite = pThis->m_lpClientSite@0x230;
//     if (pSite == NULL)
//         return E_FAIL;                     // 0x80004005
//     LPMONIKER pmk = NULL;
//     if (pSite->GetMoniker(OLEGETMONIKER_ONLYIFTHERE /*1*/,
//                           OLEWHICHMK_OBJFULL /*3*/, &pmk) != S_OK)
//         pmk = NULL;                        // IOleClientSite slot 4 (0x20);
//                                            // r8d = edx + 2 with edx = 1
//     POSITION pos = openmfc::ole_dialog_abi::Call<71,COleClientItem*>(pThis);      // vtable slot 71 (0x238)
//     COleClientItem* pItem;
//     while ((pItem = (COleClientItem*)COleDocument::GetNextItemOfKind(
//                 pThis, pos, RUNTIME_CLASS(COleClientItem))) != NULL) {
//         // CRuntimeClass at 0x32c5f8, name "COleClientItem" read from .rdata
//         if (pItem->[0x7d] != 0)            // BYTE flag
//             pItem->m_lpObject@0x48->SetMoniker(OLEWHICHMK_CONTAINER /*1*/,
//                                                pmk);   // IOleObject slot 7
//     }
//     pThis->NotifyAllItems(3 /*OLE_RENAMED*/, pmk);     // 0x264950
//     RELEASE(pmk);
//     return S_OK;
// IMPLEMENTED (wave-6 review).  The previous revision left `return 0` here with
// the note that the E_FAIL branch "is reached by reading doc+0x230, which is not
// recoverable here, so the value is not asserted".  That is the same situation
// as XOleInPlaceActiveObject::GetWindow above, which reads doc+0x250 and IS
// implemented on the grounds that OpenMFC can never populate that member -- so
// the two were inconsistent.  OpenMFC has no m_lpClientSite: COleServerDoc
// declares only m_bEmbedded plus padding (afxole.h), the side table
// detail/OlecoreSupport.h ServerDocState carries no client site either, and
// XOleObject::SetClientSite above stores nothing.  A COleServerDoc here
// therefore always takes retail's first branch, which returns E_FAIL and does
// nothing else -- no moniker is fetched, no item is renamed, no OLE_RENAMED is
// sent.  That is transcribed exactly; the previous S_OK claimed the rename had
// been distributed to every contained item.
// Symbol: ?SetMoniker@XOleObject@COleServerDoc@@UEAAJKPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__SetMoniker_XOleObject_COleServerDoc__UEAAJKPEAUIMoniker___Z(
    void* pThisItf, unsigned long dwWhichMoniker, void* pmk)
{
    (void)pThisItf; (void)dwWhichMoniker; (void)pmk;
    return (long)0x80004005L;               // E_FAIL -- no client site, ever
}

// COleServerDoc::XOleInPlaceObject::SetObjectRects(LPCRECT, LPCRECT) -- retail
// 0x268780, transcribed in full:
//     COleServerDoc* pThis = this - 0x288;
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);
//     openmfc::ole_dialog_abi::Call<96,void>(pThis,lprcPosRect, lprcClipRect);
//                                       // vtable slot 96 (0x300), retail
//                                       // 0x266da0
//     return S_OK;                      // the 0x8000ffff stored first is the
//                                       // unwind value only
// Stubbed: needs the document; the S_OK return value already matches.
// Symbol: ?SetObjectRects@XOleInPlaceObject@COleServerDoc@@UEAAJPEBUtagRECT@@0@Z
extern "C" long MS_ABI impl__SetObjectRects_XOleInPlaceObject_COleServerDoc__UEAAJPEBUtagRECT__0_Z(
    void* pThisItf, const RECT* lprcPosRect, const RECT* lprcClipRect)
{
    if (!pThisItf) return E_UNEXPECTED;
    auto* part = static_cast<COleServerDoc::XOleInPlaceObject*>(pThisItf);
    return part->COleServerDoc::XOleInPlaceObject::SetObjectRects(lprcPosRect, lprcClipRect);
}

// Symbol: ?TranslateAcceleratorW@XOleInPlaceActiveObject@COleServerDoc@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAUtagMSG___Z(
    void* part, void* message) {
    if (!message) return E_POINTER;
    auto* frame = part ? DocFromPart(part, kOff_m_xOleInPlaceActiveObject)->m_retailTail.m_pInPlaceFrame : nullptr;
    return frame && frame->PreTranslateMessage(static_cast<MSG*>(message)) ? S_OK : S_FALSE;
}

// COleServerDoc::XOleInPlaceObject::UIDeactivate() -- retail RVA 0x269920
// (mfc140u; 0x2686e0 in mfc140), transcribed from the mfc140u disassembly:
//     COleServerDoc* pThis = this - 0x288;         // `lea -0x288(%rcx),%rbx`
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);    // call 0x133170
//     pThis->InternalAddRef();                     // `lock incl 0x8(%rbx)`
//     COleIPFrameWnd* pFrame = pThis->m_pInPlaceFrame@0x250;
//     if (pFrame != NULL && pFrame->[0x1d8] != 0)  // retail m_bUIActive
//         openmfc::ole_dialog_abi::Call<93,void>(pThis,FALSE);            // vtable byte 0x2e8 (slot 93),
//                                                  // `xor %edx,%edx` = FALSE
//     pThis->InternalRelease();                    // call 0x26cdb0
//     return S_OK;                                 // `xor %edi,%edi` at 0x26997b
// As in InPlaceDeactivate, the call runs inside an MFC TRY: 0x8000ffff is the
// preloaded result the catch path (re-entering at 0x269983) returns; the
// normal path stores S_OK and jumps past that reload.  Slot 93 of the vftable
// at mfc140u .rdata 0x2f1ed8 (COleServerDocEx's -- COleServerDoc has none of
// its own in the image -- and not overridden there) holds
// ?OnDeactivateUI@COleServerDoc@@ (0x267e50).
// Reachability: core/ole/CDocObjectServer.cpp's IOleDocumentView::UIActivate
// calls this thunk with m_pOwner + 0x288 for fUIActivate == 0.
// Deviations:
//   * the m_bUIActive test is not made here.  Retail's word is at frame
//     +0x1d8, where OpenMFC's COleIPFrameWnd has m_pResizeBar instead (see
//     core/ole/COleIPFrameWnd.cpp), so reading it would test the wrong member.
//     It is left to OnDeactivateUI, whose retail body (0x267e50) opens with
//     the identical guard (`mov 0x250(%rcx),%rbx; test; je` then
//     `cmpl $0x0,0x1d8(%rbx); je` to its return), so for the base class the
//     outcome is the same.  (OpenMFC's OnDeactivateUI above is still a no-op
//     stub and does not itself make that test; with it, a frame that is
//     present but not UI-active reaches a call retail would skip, which is
//     harmless only while that body stays empty.)
//   * OnDeactivateUI is called through its thunk, not vtable slot 93, so a
//     derived override is not picked up.  The +0x250 word is zero-filled
//     padding nothing in OpenMFC writes, so the call does not run today.
//   * AFX_MANAGE_STATE and the TRY/CATCH are not reproduced (see
//     InPlaceDeactivate above).
// Symbol: ?UIDeactivate@XOleInPlaceObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__UIDeactivate_XOleInPlaceObject_COleServerDoc__UEAAJXZ(
    void* pThisItf)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleInPlaceObject);
    ::InterlockedIncrement(RefWord(pThis));
    openmfc::ole_dialog_abi::Call<93,void>(pThis,FALSE);
    impl__InternalRelease_CCmdTarget__QEAAKXZ(pThis);
    return S_OK;
}

// COleServerDoc::XOleObject::Unadvise(DWORD) -- retail RVA 0x268fb0 (mfc140u):
// ForwardToEmbeddedItem shape to the item's IOleObject (IID at .rdata
// 0x2d9b98, i.e. COleServerItem::GetOleObject), slot 20 (0xa0) Unadvise.
// Symbol: ?Unadvise@XOleObject@COleServerDoc@@UEAAJK@Z
extern "C" long MS_ABI impl__Unadvise_XOleObject_COleServerDoc__UEAAJK_Z(
    void* pThisItf, unsigned long dwConnection)
{
    return ForwardToEmbeddedItem<IOleObject>(pThisItf, kOff_m_xOleObject, ItemOleObject, [&](IOleObject* object) {
        return object->Unadvise(dwConnection);
    });
}

// COleServerDoc::XOleObject::Update() -- retail RVA 0x268c00 (mfc140u;
// 0x2679c0 in mfc140), read from the mfc140u disassembly:
//     COleServerDoc* pThis = this - 0x278;      // `lea -0x278(%rcx),%rdi`
//     AFX_MANAGE_STATE(pThis->m_pModuleState@0x38);   // call 0x133170
//     COleServerItem* pItem = pThis->GetEmbeddedItem();   // call 0x265a40
//     pItem->OnUpdateItems();                   // item vtable byte 0x100 (slot 32)
//     return S_OK;                              // EBX, zeroed before the call
// inside an MFC TRY: the catch path re-enters at 0x268c40 and returns the
// frame's result slot instead, so S_OK is the normal-path value only.
// pItem is not null-checked.
// Reachability: core/ole/CDocObjectServer.cpp's XOleObject::Update calls this
// thunk with m_pOwner + 0x278.
// Deviations: the same four as XOleObject::IsUpToDate above -- the item comes
// from GetEmbeddedServerItem() (the first server item registered for this
// document) rather than retail's lazily created m_pEmbeddedItem@0x248;
// base COleServerItem::OnUpdateItems (retail RVA 0x26a260 (mfc140u; 0x269020
// in mfc140), transcribed in core/ole/COleServerItem.cpp) reads only the
// item's document (retail m_pDocument@0x40; OpenMFC GetDocument()), so any
// server item of this document drives the same update; with no server item
// the call is skipped and S_OK returned; OnUpdateItems is called through its
// thunk, not vtable slot 32; AFX_MANAGE_STATE and TRY/CATCH are not reproduced.
// Symbol: ?Update@XOleObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__Update_XOleObject_COleServerDoc__UEAAJXZ(
    void* pThisItf)
{
    COleServerDoc* pThis = DocFromPart(pThisItf, kOff_m_xOleObject);
    COleServerItem* pItem = pThis->GetEmbeddedServerItem();
    if (pItem != nullptr)                         // deviation: retail does not check
        impl__OnUpdateItems_COleServerItem__UEAAXXZ(pItem);
    return S_OK;
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::QueryInterface(REFIID iid, void** result) {
    return DocFromPart(this, kOff_m_xOleInPlaceObject)->m_retailTail.m_xOleObject.QueryInterface(iid, result);
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::AddRef() {
    return DocFromPart(this, kOff_m_xOleInPlaceObject)->m_retailTail.m_xOleObject.AddRef();
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::Release() {
    return DocFromPart(this, kOff_m_xOleInPlaceObject)->m_retailTail.m_xOleObject.Release();
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::GetWindow(HWND* window) {
    return impl__GetWindow_XOleInPlaceObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(this, window);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::ContextSensitiveHelp(BOOL enter) {
    return impl__ContextSensitiveHelp_XOleInPlaceObject_COleServerDoc__UEAAJH_Z(this, enter);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::InPlaceDeactivate() {
    return impl__InPlaceDeactivate_XOleInPlaceObject_COleServerDoc__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::UIDeactivate() {
    return impl__UIDeactivate_XOleInPlaceObject_COleServerDoc__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::SetObjectRects(LPCRECT position, LPCRECT clip) {
    if (!position || !clip) return E_POINTER;
    auto* document = DocFromPart(this, kOff_m_xOleInPlaceObject);
    openmfc::detail::CmdTargetModuleScope module(document->m_pModuleState);
    openmfc::ole_dialog_abi::Call<96,void>(document,position, clip);
    return S_OK;
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::ReactivateAndUndo() {
    return impl__ReactivateAndUndo_XOleInPlaceObject_COleServerDoc__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::QueryInterface(REFIID iid, void** result) {
    return DocFromPart(this, kOff_m_xOleInPlaceActiveObject)->m_retailTail.m_xOleObject.QueryInterface(iid, result);
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::AddRef() {
    return DocFromPart(this, kOff_m_xOleInPlaceActiveObject)->m_retailTail.m_xOleObject.AddRef();
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::Release() {
    return DocFromPart(this, kOff_m_xOleInPlaceActiveObject)->m_retailTail.m_xOleObject.Release();
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::GetWindow(HWND* window) {
    return impl__GetWindow_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(this, window);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::ContextSensitiveHelp(BOOL enter) {
    return impl__ContextSensitiveHelp_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(this, enter);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::TranslateAccelerator(LPMSG message) {
    return impl__TranslateAcceleratorW_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAUtagMSG___Z(this, message);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::OnFrameWindowActivate(BOOL active) {
    return impl__OnFrameWindowActivate_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(this, active);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::OnDocWindowActivate(BOOL active) {
    return impl__OnDocWindowActivate_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(this, active);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::ResizeBorder(
    LPCRECT border, IOleInPlaceUIWindow* window, BOOL frame) {
    return impl__ResizeBorder_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
        this, border, window, frame);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::EnableModeless(BOOL enable) {
    return impl__EnableModeless_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(this, enable);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetClientSite(IOleClientSite** site) {
    return impl__GetClientSite_XOleObject_COleServerDoc__UEAAJPEAPEAUIOleClientSite___Z(this, site);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetHostNames(LPCOLESTR app, LPCOLESTR object) {
    return impl__SetHostNames_XOleObject_COleServerDoc__UEAAJPEB_W0_Z(this, app, object);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::Close(DWORD save) {
    auto* document = DocFromPart(this, kOff_m_xOleObject);
    openmfc::detail::CmdTargetModuleScope module(document->m_pModuleState);
    if (document->m_retailTail.m_inPlaceTransition()) return E_UNEXPECTED;
    ::InterlockedIncrement(RefWord(document));
    HRESULT status = S_OK;
    try {
        openmfc::ole_dialog_abi::Call<87,void>(document,static_cast<OLECLOSE>(save));
    } catch (CException* error) {
        status = error ? impl__Process_COleException__SAJPEBVCException___Z(error) : E_UNEXPECTED;
        if (error) error->Delete();
    } catch (...) {
        status = E_UNEXPECTED;
    }
    impl__InternalRelease_CCmdTarget__QEAAKXZ(document);
    return status;
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetMoniker(DWORD which, IMoniker* moniker) {
    return impl__SetMoniker_XOleObject_COleServerDoc__UEAAJKPEAUIMoniker___Z(this, which, moniker);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetMoniker(DWORD assign, DWORD which, IMoniker** moniker) {
    return impl__GetMoniker_XOleObject_COleServerDoc__UEAAJKKPEAPEAUIMoniker___Z(this, assign, which, reinterpret_cast<void**>(moniker));
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::InitFromData(IDataObject* data, BOOL creation, DWORD reserved) {
    return impl__InitFromData_XOleObject_COleServerDoc__UEAAJPEAUIDataObject__HK_Z(this, data, creation, reserved);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetClipboardData(DWORD reserved, IDataObject** data) {
    return impl__GetClipboardData_XOleObject_COleServerDoc__UEAAJKPEAPEAUIDataObject___Z(this, reserved, reinterpret_cast<void**>(data));
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::DoVerb(LONG verb, MSG* message, IOleClientSite* site, LONG index, HWND parent, LPCRECT position) {
    return impl__DoVerb_XOleObject_COleServerDoc__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(this, verb, message, site, index, parent, position);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::EnumVerbs(IEnumOLEVERB** verbs) {
    return impl__EnumVerbs_XOleObject_COleServerDoc__UEAAJPEAPEAUIEnumOLEVERB___Z(this, reinterpret_cast<void**>(verbs));
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::Update() {
    return impl__Update_XOleObject_COleServerDoc__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::IsUpToDate() {
    return impl__IsUpToDate_XOleObject_COleServerDoc__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetUserClassID(CLSID* clsid) {
    return impl__GetUserClassID_XOleObject_COleServerDoc__UEAAJPEAU_GUID___Z(this, clsid);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetUserType(DWORD form, LPOLESTR* name) {
    return impl__GetUserType_XOleObject_COleServerDoc__UEAAJKPEAPEA_W_Z(this, form, name);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetExtent(DWORD aspect, SIZEL* size) {
    return impl__SetExtent_XOleObject_COleServerDoc__UEAAJKPEAUtagSIZE___Z(this, aspect, size);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetExtent(DWORD aspect, SIZEL* size) {
    return impl__GetExtent_XOleObject_COleServerDoc__UEAAJKPEAUtagSIZE___Z(this, aspect, size);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::Advise(IAdviseSink* sink, DWORD* connection) {
    return impl__Advise_XOleObject_COleServerDoc__UEAAJPEAUIAdviseSink__PEAK_Z(this, sink, connection);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::Unadvise(DWORD connection) {
    return impl__Unadvise_XOleObject_COleServerDoc__UEAAJK_Z(this, connection);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::EnumAdvise(IEnumSTATDATA** advise) {
    return impl__EnumAdvise_XOleObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z(this, reinterpret_cast<void**>(advise));
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetMiscStatus(DWORD aspect, DWORD* status) {
    return impl__GetMiscStatus_XOleObject_COleServerDoc__UEAAJKPEAK_Z(this, aspect, status);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetColorScheme(LOGPALETTE* palette) {
    return impl__SetColorScheme_XOleObject_COleServerDoc__UEAAJPEAUtagLOGPALETTE___Z(this, palette);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
        DocFromPart(this, kOff_m_xOleObject), &iid, result);
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleObject::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(DocFromPart(this, kOff_m_xOleObject));
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleObject::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(DocFromPart(this, kOff_m_xOleObject));
}
