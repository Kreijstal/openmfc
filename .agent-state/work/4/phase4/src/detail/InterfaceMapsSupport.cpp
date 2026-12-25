#define OPENMFC_APPCORE_IMPL
#include "InterfaceMapsSupport.h"
#include "OleSiteParts.h"
#include "openmfc/afxdocob.h"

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
const AFX_INTERFACEMAP* AFXAPI gib_CHtmlControlSite() { return &g_imap_COleControlSite; }
const AFX_INTERFACEMAP_ENTRY HtmlSiteInterfaces[] = {
    { &IID_IDocHostUIHandler, sizeof(COleControlSite) },
    { nullptr, 0 }
};
const AFX_INTERFACEMAP g_imap_CHtmlControlSite = { gib_CHtmlControlSite, HtmlSiteInterfaces };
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
namespace {
const AFX_INTERFACEMAP_ENTRY oleControlInterfaces[] = {
    { &IID_IQuickActivate, offsetof(COleControl, m_xQuickActivate) },
    { &IID_IOleObject, offsetof(COleControl, m_xOleObject) },
    { &IID_IViewObjectEx, offsetof(COleControl, m_xViewObject) },
    { &IID_IPersistMemory, offsetof(COleControl, m_xPersistMemory) },
    { &IID_IPersistStreamInit, offsetof(COleControl, m_xPersistStreamInit) },
    { &IID_IProvideClassInfo2, offsetof(COleControl, m_xProvideClassInfo) },
    { &IID_IConnectionPointContainer, offsetof(COleControl, m_xConnPtContainer) },
    { &IID_IOleControl, offsetof(COleControl, m_xOleControl) },
    { &IID_IOleInPlaceObject, offsetof(COleControl, m_xOleInPlaceObject) },
    { &IID_IOleInPlaceObjectWindowless, offsetof(COleControl, m_xOleInPlaceObject) },
    { &IID_IOleInPlaceActiveObject, offsetof(COleControl, m_xOleInPlaceActiveObject) },
    { &IID_IDispatch, offsetof(COleControl, m_xDispatch) },
    { &IID_IOleCache, offsetof(COleControl, m_xOleCache) },
    { &IID_IViewObject, offsetof(COleControl, m_xViewObject) },
    { &IID_IViewObject2, offsetof(COleControl, m_xViewObject) },
    { &IID_IDataObject, offsetof(COleControl, m_xDataObject) },
    { &IID_IPersistPropertyBag, offsetof(COleControl, m_xPersistPropertyBag) },
    { &IID_ISpecifyPropertyPages, offsetof(COleControl, m_xSpecifyPropertyPages) },
    { &IID_IPerPropertyBrowsing, offsetof(COleControl, m_xPerPropertyBrowsing) },
    { &IID_IProvideClassInfo, offsetof(COleControl, m_xProvideClassInfo) },
    { &IID_IPersistStorage, offsetof(COleControl, m_xPersistStorage) },
    { &IID_IPersist, offsetof(COleControl, m_xPersistStorage) },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleControl = { gib_COleControl, oleControlInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_COleControlContainer() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
namespace {
const AFX_INTERFACEMAP_ENTRY OleControlContainerInterfaces[] = {
    { &IID_IOleInPlaceFrame, offsetof(COleControlContainer, m_xOleIPFrame) },
    { &IID_IOleContainer, offsetof(COleControlContainer, m_xOleContainer) },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleControlContainer = { gib_COleControlContainer, OleControlContainerInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_COleControlSite() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
namespace {
const AFX_INTERFACEMAP_ENTRY OleControlSiteInterfaces[] = {
    { &IID_IOleClientSite, offsetof(COleControlSite, m_xOleClientSiteVftable) },
    { &IID_IOleInPlaceSite, offsetof(COleControlSite, m_xOleIPSiteVftable) },
    { &IID_IOleInPlaceSiteEx, offsetof(COleControlSite, m_xOleIPSiteVftable) },
    { &IID_IOleInPlaceSiteWindowless, offsetof(COleControlSite, m_xOleIPSiteVftable) },
    { &IID_IOleControlSite, offsetof(COleControlSite, m_xOleControlSiteVftable) },
    { &IID_IDispatch, offsetof(COleControlSite, m_xAmbientPropsVftable) },
    { &olecore::BoundObjectSiteId, offsetof(COleControlSite, m_xBoundObjectSiteVftable) },
    { &olecore::NotifyDBEventsId, offsetof(COleControlSite, m_xNotifyDBEventsVftable) },
    { &olecore::RowsetNotifyId, offsetof(COleControlSite, m_xRowsetNotifyVftable) },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleControlSite = { gib_COleControlSite, OleControlSiteInterfaces };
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
const AFX_INTERFACEMAP* AFXAPI gib_COleLinkingDoc() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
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
const AFX_INTERFACEMAP g_imap_COleMessageFilter = { gib_COleMessageFilter, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_COleObjectFactory() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
const AFX_INTERFACEMAP g_imap_COleObjectFactory = { gib_COleObjectFactory, g_ifaceEnd };
const AFX_INTERFACEMAP* AFXAPI gib_COlePropertyPage() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
static const AFX_INTERFACEMAP_ENTRY propertyPageInterfaces[] = {
    { &IID_IPropertyPage, offsetof(COlePropertyPage, m_xPropertyPage) },
    { &IID_IPropertyPage2, offsetof(COlePropertyPage, m_xPropertyPage) },
    { nullptr, static_cast<size_t>(-1) }
};
const AFX_INTERFACEMAP g_imap_COlePropertyPage = { gib_COlePropertyPage, propertyPageInterfaces };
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
namespace {
const AFX_INTERFACEMAP_ENTRY serverItemInterfaces[] = {
    { &IID_IOleObject, offsetof(COleServerItem, m_xOleObject) },
    { &IID_IDataObject, offsetof(COleServerItem, m_xDataObject) },
    { nullptr, static_cast<size_t>(-1) }
};
}
const AFX_INTERFACEMAP g_imap_COleServerItem = { gib_COleServerItem, serverItemInterfaces };
const AFX_INTERFACEMAP* AFXAPI gib_CRichEditView() { return impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ(); }
static const AFX_INTERFACEMAP_ENTRY richEditViewInterfaces[] = {
    { &IID_IRichEditOleCallback, offsetof(CRichEditView, m_xRichEditOleCallback) },
    { nullptr, static_cast<size_t>(-1) }
};
const AFX_INTERFACEMAP g_imap_CRichEditView = { gib_CRichEditView, richEditViewInterfaces };
} } }  // namespace openmfc::detail::interfacemaps
