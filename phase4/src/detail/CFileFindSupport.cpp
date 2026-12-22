#include "CFileFindSupport.h"

namespace openmfc::detail::filefind {
HANDLE FirstFile(const wchar_t* pattern, WIN32_FIND_DATAW* info,
                 ATL::CAtlTransactionManager* manager) {
    if (manager) {
        // CAtlTransactionManager has no virtual functions. Its first member is
        // the transaction handle, followed by the allow-fallback flag.
        struct Transaction { HANDLE handle; BOOL fallback; } transaction;
        memcpy(&transaction, manager, sizeof(transaction));
        if (transaction.handle && transaction.handle != INVALID_HANDLE_VALUE) {
            return ::FindFirstFileTransactedW(pattern, FindExInfoStandard, info,
                FindExSearchNameMatch, nullptr, 0, transaction.handle);
        }
        if (!transaction.fallback) {
            ::SetLastError(ERROR_INVALID_TRANSACTION);
            return INVALID_HANDLE_VALUE;
        }
    }
    return ::FindFirstFileW(pattern, info);
}
}
