#define OPENMFC_APPCORE_IMPL
#include "InterfaceMapsSupport.h"
#include "openmfc/afxdocob.h"
#include "OleDocumentItemsSupport.h"

extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetThisInterfaceMap_CWnd__KAPEBUAFX_INTERFACEMAP__XZ();
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetThisInterfaceMap_CDocument__KAPEBUAFX_INTERFACEMAP__XZ();
namespace openmfc { namespace detail { namespace interfacemaps {
const AFX_INTERFACEMAP* AFXAPI gib_CDocObjectServer() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
namespace {
const AFX_INTERFACEMAP_ENTRY docObjectServerInterfaces[] = {
    { &IID_IOleObject, offsetof(CDocObjectServer, m_xOleObject) },
    { &IID_IOleDocument, offsetof(CDocObjectServer, m_xOleDocument) },
    { &IID_IOleDocumentView, offsetof(CDocObjectServer, m_xOleDocumentView) },
    { &IID_IOleCommandTarget, offsetof(CDocObjectServer, m_xOleCommandTarget) },
    { &IID_IPrint, offsetof(CDocObjectServer, m_xPrint) },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_CDocObjectServer = { gib_CDocObjectServer, docObjectServerInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_CEnumConnPoints() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
const AFX_INTERFACEMAP g_imap_CEnumConnPoints = { gib_CEnumConnPoints, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_CEnumConnections() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
const AFX_INTERFACEMAP g_imap_CEnumConnections = { gib_CEnumConnections, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_CEnumUnknown() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
const AFX_INTERFACEMAP g_imap_CEnumUnknown = { gib_CEnumUnknown, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_CHtmlControlSite() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
const AFX_INTERFACEMAP g_imap_CHtmlControlSite = { gib_CHtmlControlSite, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_CMFCBaseAccessibleObject() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
const AFX_INTERFACEMAP g_imap_CMFCBaseAccessibleObject = { gib_CMFCBaseAccessibleObject, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_COleClientItem() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
namespace {
constexpr size_t itemTail = offsetof(COleClientItem, m_retailTail);
constexpr size_t clientSite = itemTail + offsetof(COleClientItem::RetailTailStorage, m_xOleClientSite);
constexpr size_t adviseSink = itemTail + offsetof(COleClientItem::RetailTailStorage, m_xAdviseSink);
constexpr size_t inPlaceSite = itemTail + offsetof(COleClientItem::RetailTailStorage, m_xOleIPSite);
static_assert(clientSite == 0xd8 && adviseSink == 0xe0 && inPlaceSite == 0xe8);
const AFX_INTERFACEMAP_ENTRY clientItemInterfaces[] = {
    { &IID_IOleClientSite, clientSite },
    { &IID_IAdviseSink, adviseSink },
    { &IID_IOleWindow, inPlaceSite },
    { &IID_IOleInPlaceSite, inPlaceSite },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleClientItem = { gib_COleClientItem, clientItemInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_COleControl() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
const AFX_INTERFACEMAP g_imap_COleControl = { gib_COleControl, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_COleControlContainer() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
static const AFX_INTERFACEMAP_ENTRY entriesCOleControlContainer[] = {
    { &IID_IOleInPlaceFrame, 0xe8 },
    { &IID_IOleContainer, 0xf0 },
    { nullptr, static_cast<size_t>(-1) }
};
const AFX_INTERFACEMAP g_imap_COleControlContainer = { gib_COleControlContainer, entriesCOleControlContainer };
const AFX_INTERFACEMAP* AFXAPI gib_COleControlSite() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
static const GUID siteIID0={0x118,0x0,0x0,{0xc0,0x0,0x0,0x0,0x0,0x0,0x0,0x46}};
static const GUID siteIID1={0x119,0x0,0x0,{0xc0,0x0,0x0,0x0,0x0,0x0,0x0,0x46}};
static const GUID siteIID2={0x9c2cad80,0x3424,0x11cf,{0xb6,0x70,0x0,0xaa,0x0,0x4c,0xd6,0xd8}};
static const GUID siteIID3={0x922eada0,0x3424,0x11cf,{0xb6,0x70,0x0,0xaa,0x0,0x4c,0xd6,0xd8}};
static const GUID siteIID4={0xb196b289,0xbab4,0x101a,{0xb6,0x9c,0x0,0xaa,0x0,0x34,0x1d,0x7}};
static const GUID siteIID5={0x20400,0x0,0x0,{0xc0,0x0,0x0,0x0,0x0,0x0,0x0,0x46}};
static const GUID siteIID6={0x9bfbbc01,0xeff1,0x101a,{0x84,0xed,0x0,0xaa,0x0,0x34,0x1d,0x7}};
static const GUID siteIID7={0xdb526cc0,0xd188,0x11cd,{0xad,0x48,0x0,0xaa,0x0,0x3c,0x9c,0xb6}};
static const GUID siteIID8={0xc733a83,0x2a1c,0x11ce,{0xad,0xe5,0x0,0xaa,0x0,0x44,0x77,0x3d}};
static const AFX_INTERFACEMAP_ENTRY entriesCOleControlSite[]={
    {&siteIID0,0x138},
    {&siteIID1,0x140},
    {&siteIID2,0x140},
    {&siteIID3,0x140},
    {&siteIID4,0x148},
    {&siteIID5,0x150},
    {&siteIID6,0x168},
    {&siteIID7,0x170},
    {&siteIID8,0x178},
    {nullptr,static_cast<size_t>(-1)}
};
const AFX_INTERFACEMAP g_imap_COleControlSite = { gib_COleControlSite, entriesCOleControlSite };
const AFX_INTERFACEMAP* AFXAPI gib_COleDocObjectItem() { return impl__GetThisInterfaceMap_COleClientItem__KAPEBUAFX_INTERFACEMAP__XZ(); }
namespace {
constexpr size_t documentSite = offsetof(COleDocObjectItem, m_retailTail) +
    offsetof(COleDocObjectItem::RetailTailStorage, m_xOleDocumentSite);
static_assert(documentSite == 0x110);
const AFX_INTERFACEMAP_ENTRY docObjectInterfaces[] = {
    { &IID_IOleDocumentSite, documentSite },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleDocObjectItem = { gib_COleDocObjectItem, docObjectInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_COleFrameHook() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
namespace {
constexpr size_t framePart = offsetof(COleFrameHook, m_retailTail) +
                             offsetof(COleFrameHook::RetailTailStorage, m_xOleInPlaceFrame);
constexpr size_t commandPart = offsetof(COleFrameHook, m_retailTail) +
                               offsetof(COleFrameHook::RetailTailStorage, m_xOleCommandTarget);
const AFX_INTERFACEMAP_ENTRY frameHookInterfaces[] = {
    { &IID_IOleWindow, framePart },
    { &IID_IOleInPlaceUIWindow, framePart },
    { &IID_IOleInPlaceFrame, framePart },
    { &IID_IOleCommandTarget, commandPart },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleFrameHook = { gib_COleFrameHook, frameHookInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_COleLinkingDoc() { return impl__GetThisInterfaceMap_CDocument__KAPEBUAFX_INTERFACEMAP__XZ(); }
namespace {
constexpr size_t persistFile = offsetof(COleLinkingDoc, m_xPersistFile);
constexpr size_t itemContainer = offsetof(COleLinkingDoc, m_xOleItemContainer);
static_assert(persistFile == 0x220 && itemContainer == 0x228);
const AFX_INTERFACEMAP_ENTRY linkingDocInterfaces[] = {
    { &IID_IPersistFile, persistFile },
    { &IID_IPersist, persistFile },
    { &IID_IParseDisplayName, itemContainer },
    { &IID_IOleContainer, itemContainer },
    { &IID_IOleItemContainer, itemContainer },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleLinkingDoc = { gib_COleLinkingDoc, linkingDocInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_COleMessageFilter() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
static const AFX_INTERFACEMAP_ENTRY entriesCOleMessageFilter[] = {
    { &IID_IMessageFilter, 0x60 },
    { nullptr, static_cast<size_t>(-1) }
};
const AFX_INTERFACEMAP g_imap_COleMessageFilter = { gib_COleMessageFilter, entriesCOleMessageFilter };
const AFX_INTERFACEMAP* AFXAPI gib_COleObjectFactory() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
static const AFX_INTERFACEMAP_ENTRY entriesCOleObjectFactory[] = {
    { &IID_IClassFactory, 0x80 },
    { &IID_IClassFactory2, 0x80 },
    { nullptr, static_cast<size_t>(-1) }
};
const AFX_INTERFACEMAP g_imap_COleObjectFactory = { gib_COleObjectFactory, entriesCOleObjectFactory };
const AFX_INTERFACEMAP* AFXAPI gib_COlePropertyPage() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
const AFX_INTERFACEMAP g_imap_COlePropertyPage = { gib_COlePropertyPage, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_COleServerDoc() { return impl__GetThisInterfaceMap_COleLinkingDoc__KAPEBUAFX_INTERFACEMAP__XZ(); }
namespace {
constexpr auto serverObject = offsetof(COleServerDoc, m_retailTail) +
    offsetof(COleServerDoc::RetailTailStorage, m_xOleObject);
static_assert(serverObject == 0x278);
constexpr auto serverInPlaceObject = offsetof(COleServerDoc, m_retailTail) +
    offsetof(COleServerDoc::RetailTailStorage, m_xOleInPlaceObject);
constexpr auto serverInPlaceActiveObject = offsetof(COleServerDoc, m_retailTail) +
    offsetof(COleServerDoc::RetailTailStorage, m_xOleInPlaceActiveObject);
static_assert(serverInPlaceObject == 0x288 && serverInPlaceActiveObject == 0x290);
const AFX_INTERFACEMAP_ENTRY serverDocInterfaces[] = {
    { &IID_IOleObject, serverObject },
    { &IID_IOleWindow, serverInPlaceObject },
    { &IID_IOleInPlaceObject, serverInPlaceObject },
    { &IID_IOleInPlaceActiveObject, serverInPlaceActiveObject },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleServerDoc = { gib_COleServerDoc, serverDocInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_COleServerItem() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
// Retail map entries at 0x347a70: object +0xd0, data +0xd8.
static const AFX_INTERFACEMAP_ENTRY serverItemInterfaces[] = {
    { &IID_IOleObject, offsetof(oledocitems::ServerParts, object) }, { &IID_IDataObject, offsetof(oledocitems::ServerParts, data) }, { nullptr, static_cast<size_t>(-1) }
};
const AFX_INTERFACEMAP g_imap_COleServerItem = { gib_COleServerItem, serverItemInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_CRichEditView() { return impl__GetThisInterfaceMap_CWnd__KAPEBUAFX_INTERFACEMAP__XZ(); }
// Retail map 0x335a18 / entries 0x34f160 identifies the callback as IUnknown.
static const AFX_INTERFACEMAP_ENTRY richViewInterfaces[] = {
    { &IID_IUnknown, offsetof(oledocitems::ViewParts, callback) }, { nullptr, static_cast<size_t>(-1) }
};
const AFX_INTERFACEMAP g_imap_CRichEditView = { gib_CRichEditView, richViewInterfaces };
} } }  // namespace openmfc::detail::interfacemaps
