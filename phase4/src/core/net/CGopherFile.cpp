#include "detail/InetcoreSupport.h"

static_assert(sizeof(CGopherFile) == 0x98 && offsetof(CGopherFile, m_Locator) == 0x80);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CGopherFile__SAPEAUCRuntimeClass__XZ();

CGopherFile::CGopherFile(HINTERNET file, CGopherLocator& locator, CGopherConnection* connection)
    : CInternetFile(file, L"", connection, TRUE), m_Locator(locator) {}

CGopherFile::CGopherFile(HINTERNET file, HINTERNET session, const wchar_t* locator,
                         DWORD length, DWORD_PTR context)
    : CInternetFile(file, session, L"", L"", context, TRUE), m_Locator(locator, length) {}

CGopherFile::~CGopherFile() = default;

CRuntimeClass* CGopherFile::GetRuntimeClass() const {
    return impl__GetThisClass_CGopherFile__SAPEAUCRuntimeClass__XZ();
}

void CGopherFile::Write(const void*, UINT) { AfxThrowNotSupportedException(); }
void CGopherFile::WriteString(const wchar_t*) { AfxThrowNotSupportedException(); }

// Symbol: ??0CGopherFile@@IEAA@PEAXAEAVCGopherLocator@@PEAVCGopherConnection@@@Z
extern "C" void* MS_ABI impl___0CGopherFile__IEAA_PEAXAEAVCGopherLocator__PEAVCGopherConnection___Z(
    void* self, HINTERNET file, CGopherLocator* locator, CGopherConnection* connection) {
    return new (self) CGopherFile(file, *locator, connection);
}
// Symbol: ??0CGopherFile@@IEAA@PEAX0PEB_WK_K@Z
extern "C" void* MS_ABI impl___0CGopherFile__IEAA_PEAX0PEB_WK_K_Z(
    void* self, HINTERNET file, HINTERNET session, const wchar_t* locator,
    DWORD length, DWORD_PTR context) {
    return new (self) CGopherFile(file, session, locator, length, context);
}
// Symbol: ?Write@CGopherFile@@UEAAXPEBXI@Z
extern "C" void MS_ABI impl__Write_CGopherFile__UEAAXPEBXI_Z(
    CGopherFile* self, const void* data, UINT count) {
    self->CGopherFile::Write(data, count);
}
// Symbol: ?WriteString@CGopherFile@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__WriteString_CGopherFile__UEAAXPEB_W_Z(
    CGopherFile* self, const wchar_t* text) {
    self->CGopherFile::WriteString(text);
}
