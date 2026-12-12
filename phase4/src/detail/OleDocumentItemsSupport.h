#pragma once
#include "openmfc/afxole.h"
#include <richole.h>

namespace openmfc { namespace detail { namespace oledocitems {
// Retail constructors: CRichEditView 0x283380, COleServerItem 0x269e80.
// The native view header embeds a control over the retail cached-interface
// slot; retail clients use this exact layout.
struct RichOleImage { BYTE prefix[0x110]; IRichEditOle* ole; };
struct ViewDefaults {
    BYTE prefix[0x108]; int wordWrap; BYTE gap[0x3c]; RECT margins; SIZE paper;
};
static_assert(offsetof(ViewDefaults, wordWrap) == 0x108);
static_assert(offsetof(ViewDefaults, margins) == 0x148);
static_assert(offsetof(ViewDefaults, paper) == 0x158);
static_assert(sizeof(ViewDefaults) <= sizeof(CRichEditView));
struct FirstSearchImage { BYTE prefix[0x140]; BOOL first; };
static_assert(offsetof(FirstSearchImage, first) == 0x140);
static_assert(sizeof(FirstSearchImage) <= sizeof(CRichEditView));
struct ViewParts { BYTE prefix[0x2c0]; void* callback; };
struct ServerParts { BYTE prefix[0xd0]; void* object; void* data; };
struct ServerDataSourceImage { BYTE prefix[0x70]; BYTE source[sizeof(COleDataSource)]; };
static_assert(offsetof(ServerDataSourceImage, source) == 0x70);
static_assert(sizeof(ServerDataSourceImage) == offsetof(ServerParts, object));
static_assert(offsetof(COleServerItem, m_bAutoDelete) + sizeof(BOOL) <= offsetof(ServerDataSourceImage, source));
static_assert(offsetof(RichOleImage, ole) == 0x110);
static_assert(sizeof(RichOleImage) <= sizeof(CRichEditView));
static_assert(offsetof(ViewParts, callback) == 0x2c0);
static_assert(sizeof(ViewParts) == sizeof(CRichEditView));
static_assert(offsetof(ServerParts, object) == 0xd0);
static_assert(offsetof(ServerParts, data) == 0xd8);
static_assert(sizeof(ServerParts) == sizeof(COleServerItem));
static_assert(offsetof(COleServerItem, m_bAutoDelete) + sizeof(BOOL) <= offsetof(ServerParts, object));
} } }
