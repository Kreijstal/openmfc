#include "detail/InetcoreSupport.h"

static_assert(sizeof(CGopherLocator) == 0x18);
CGopherLocator::CGopherLocator(const wchar_t* locator, DWORD length) {
    if (length > INT_MAX || (!locator && length)) AfxThrowInvalidArgException();
    if (length) {
        // The native API reserves a CString of length characters and copies
        // length bytes. Clear the unused tail to keep it safe to read as text.
        auto* output = m_Locator.GetBufferSetLength(static_cast<int>(length));
        memset(output, 0, static_cast<size_t>(length) * sizeof(*output));
        memcpy(output, locator, length);
        m_Locator.ReleaseBuffer(static_cast<int>(length));
    }
    m_dwBufferLength = length;
}

// Symbol: ??0CGopherLocator@@AEAA@PEB_WK@Z
extern "C" void* MS_ABI impl___0CGopherLocator__AEAA_PEB_WK_Z(
    void* self, const wchar_t* locator, DWORD length) {
    return new (self) CGopherLocator(locator, length);
}

// Member functions returning a class receive the return slot after this.
// Symbol: ?CreateLocator@CGopherConnection@@QEAA?AVCGopherLocator@@PEB_W0K@Z
extern "C" CGopherLocator* MS_ABI impl__CreateLocator_CGopherConnection__QEAA_AVCGopherLocator__PEB_W0K_Z(
    CGopherConnection* self, CGopherLocator* out, const wchar_t* display,
    const wchar_t* selector, DWORD type) {
    return new (out) CGopherLocator(self->CreateLocator(display, selector, type));
}
// Symbol: ?CreateLocator@CGopherConnection@@SA?AVCGopherLocator@@PEB_W@Z
extern "C" CGopherLocator* MS_ABI impl__CreateLocator_CGopherConnection__SA_AVCGopherLocator__PEB_W_Z(
    CGopherLocator* out, const wchar_t* locator) {
    return new (out) CGopherLocator(CGopherConnection::CreateLocator(locator));
}
// Symbol: ?CreateLocator@CGopherConnection@@SA?AVCGopherLocator@@PEB_W00KG@Z
extern "C" CGopherLocator* MS_ABI impl__CreateLocator_CGopherConnection__SA_AVCGopherLocator__PEB_W00KG_Z(
    CGopherLocator* out, const wchar_t* host, const wchar_t* display,
    const wchar_t* selector, DWORD type, INTERNET_PORT port) {
    return new (out) CGopherLocator(CGopherConnection::CreateLocator(host, display, selector, type, port));
}
