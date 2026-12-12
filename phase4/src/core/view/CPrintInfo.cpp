// CPrintInfo — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/OleDocObjectPrintingSupport.h"
#include <new>

using namespace openmfc::detail::oledocobjectprinting;

// Symbol: ??0CPrintInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0CPrintInfo__QEAA_XZ(void* pThis) {
    if (pThis != nullptr) {
        // Retail 0x2830a0-0x283154: owned dialog, CString and printing defaults.
        auto* info = new(pThis) PrintInfoView;
        info->dialog = reinterpret_cast<PrintDialogView*>(new CPrintDialog(FALSE, 0x40004));
        info->dialog->pd->nMinPage = 1;
        info->dialog->pd->nMaxPage = 0xffff;
        info->docObject = info->preview = info->direct = FALSE;
        info->continuePrinting = TRUE;
        info->currentPage = 1;
        info->userData = nullptr;
        info->draw = {};
        info->jobNumber = -1;
        info->offsetPage = info->flags = 0;
        TrackCPrintInfo(pThis);
    }
    return pThis;
}
// Symbol: ??1CPrintInfo@@QEAA@XZ
extern "C" void MS_ABI impl___1CPrintInfo__QEAA_XZ(void* pThis) {
    if (pThis == nullptr) {
        return;
    }
    // Retail 0x283171-0x2831d2 deletes the DC, dialog and page-description string.
    auto* info = static_cast<PrintInfoView*>(pThis);
    if (info->dialog && info->dialog->pd->hDC) {
        ::DeleteDC(info->dialog->pd->hDC);
        info->dialog->pd->hDC = nullptr;
    }
    delete reinterpret_cast<CPrintDialog*>(info->dialog);
    info->PrintInfoView::~PrintInfoView();
    UntrackCPrintInfo(pThis);
}
