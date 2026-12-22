// COleDBRecordView — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/OlecoreSupport.h"


namespace {
// m_bOnFirstRecord and m_bOnLastRecord, the members that follow CFormView.
const BOOL* RecordEnds(const void* view) {
    return reinterpret_cast<const BOOL*>(static_cast<const BYTE*>(view) + sizeof(CFormView));
}
}

// Symbol: ?OnInitialUpdate@COleDBRecordView@@UEAAXXZ
extern "C" void MS_ABI impl__OnInitialUpdate_COleDBRecordView__UEAAXXZ(void* pThis) {
    if (auto* pView = static_cast<CRecordView*>(pThis)) {
        pView->CRecordView::OnInitialUpdate();
    }
}
// Symbol: ?OnMove@COleDBRecordView@@UEAAHI@Z
extern "C" int MS_ABI impl__OnMove_COleDBRecordView__UEAAHI_Z(void* pThis, unsigned int nIDMoveCommand) {
    if (auto* pView = static_cast<CRecordView*>(pThis)) {
        return static_cast<int>(pView->CRecordView::OnMove(nIDMoveCommand));
    }
    return 0;
}
// Symbol: ?OnUpdateRecordFirst@COleDBRecordView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateRecordFirst_COleDBRecordView__IEAAXPEAVCCmdUI___Z(void* view, CCmdUI* ui) {
    if (view && ui) ui->Enable(!RecordEnds(view)[0]);
}
// Symbol: ?OnUpdateRecordLast@COleDBRecordView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateRecordLast_COleDBRecordView__IEAAXPEAVCCmdUI___Z(void* view, CCmdUI* ui) {
    if (view && ui) ui->Enable(!RecordEnds(view)[1]);
}
// Symbol: ?OnUpdateRecordNext@COleDBRecordView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateRecordNext_COleDBRecordView__IEAAXPEAVCCmdUI___Z(void* view, CCmdUI* ui) {
    if (view && ui) ui->Enable(!RecordEnds(view)[1]);
}
// Symbol: ?OnUpdateRecordPrev@COleDBRecordView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateRecordPrev_COleDBRecordView__IEAAXPEAVCCmdUI___Z(void* view, CCmdUI* ui) {
    if (view && ui) ui->Enable(!RecordEnds(view)[0]);
}
