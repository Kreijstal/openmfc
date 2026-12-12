#pragma once
#include <oleidl.h>
namespace openmfc { namespace detail {
HGLOBAL CreateOleObjectDescriptor(IOleObject*,const wchar_t*,DWORD,POINT,const SIZE*);
} }
