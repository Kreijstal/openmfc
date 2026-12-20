#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include <new>

namespace {
// The property page owns the record. The DDP operation borrows the
// exchange function, value and property name for post-processing.
struct PropertyExchange : CObject {
    PropertyExchange(void* function, int id, int kind, void* data, UINT bytes, LPCWSTR property)
        : exchange(function), control(id), type(kind), value(data), size(bytes), name(property) {}

    void* exchange;
    int control;
    int type;
    void* value;
    UINT size;
    LPCWSTR name;
};
static_assert(sizeof(PropertyExchange) == 0x30 && offsetof(PropertyExchange, name) == 0x28);
}

// Symbol: ??0AFX_DDPDATA@@QEAA@PEAXHH0IPEB_W@Z
extern "C" void* AFXAPI impl___0AFX_DDPDATA__QEAA_PEAXHH0IPEB_W_Z(
    void* self, void* exchange, int id, int type, void* value, UINT size, LPCWSTR property) {
    return new (self) PropertyExchange(exchange, id, type, value, size, property);
}
