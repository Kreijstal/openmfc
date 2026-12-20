#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxdocob.h"

static_assert(sizeof(CDocObjectServerItem) == 0xe0);

CDocObjectServerItem::CDocObjectServerItem(COleServerDoc* document, BOOL autoDelete)
    : COleServerItem(document, autoDelete) {}
CDocObjectServerItem::~CDocObjectServerItem() = default;

void CDocObjectServerItem::OnDoVerb(LONG verb) {
    if (GetDocument() && GetDocument()->m_retailTail.m_pDocObjectServer &&
        (verb == OLEIVERB_SHOW || verb == OLEIVERB_INPLACEACTIVATE)) {
        OnShow();
        return;
    }
    COleServerItem::OnDoVerb(verb);
}

void CDocObjectServerItem::OnHide() {
    if (GetDocument() && GetDocument()->m_retailTail.m_pDocObjectServer)
        AfxThrowOleException(OLEOBJ_E_INVALIDVERB);
    COleServerItem::OnHide();
}

void CDocObjectServerItem::OnShow() {
    if (GetDocument()) {
        if (auto* server = GetDocument()->m_retailTail.m_pDocObjectServer) {
            server->ActivateDocObject();
            return;
        }
    }
    COleServerItem::OnShow();
}
