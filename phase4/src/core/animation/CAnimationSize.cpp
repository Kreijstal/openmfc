#include "detail/AnimationObjects.h"

// Symbol: ??0CAnimationSize@@QEAA@XZ
CAnimationSize::CAnimationSize() = default;
// Symbol: ??0CAnimationSize@@QEAA@AEBVCSize@@II_K@Z
CAnimationSize::CAnimationSize(const CSize& size, UINT groupId, UINT objectId, DWORD_PTR userData)
    : CAnimationBaseObject(groupId, objectId, userData), cx(size.cx), cy(size.cy) {}

// Symbol: ?AddTransition@CAnimationSize@@QEAAXPEAVCBaseTransition@@0@Z
void CAnimationSize::AddTransition(CBaseTransition* horizontal, CBaseTransition* vertical) {
    cx.AddTransition(horizontal);
    cy.AddTransition(vertical);
}

// Symbol: ?GetAnimationVariableList@CAnimationSize@@MEAAXAEAV?$CList@PEAVCAnimationVariable@@PEAV1@@@@Z
void CAnimationSize::GetAnimationVariableList(AnimationVariables& list) {
    list.AddTail(&cx);
    list.AddTail(&cy);
}

// Symbol: ?GetDefaultValue@CAnimationSize@@QEAA?AVCSize@@XZ
CSize CAnimationSize::GetDefaultValue() {
    return CSize(static_cast<int>(cx.GetDefaultValue()), static_cast<int>(cy.GetDefaultValue()));
}

// Symbol: ?SetDefaultValue@CAnimationSize@@QEAAXAEBVCSize@@@Z
void CAnimationSize::SetDefaultValue(const CSize& size) {
    cx.SetDefaultValue(size.cx);
    cy.SetDefaultValue(size.cy);
}

// Symbol: ?GetValue@CAnimationSize@@QEAAHAEAVCSize@@@Z
BOOL CAnimationSize::GetValue(CSize& result) {
    double horizontal, vertical;
    if (FAILED(cx.GetValue(horizontal)) || FAILED(cy.GetValue(vertical))) {
        result = GetDefaultValue();
        return FALSE;
    }
    result = CSize(static_cast<int>(horizontal), static_cast<int>(vertical));
    return TRUE;
}
