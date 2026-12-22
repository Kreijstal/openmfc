#include "detail/AnimationObjects.h"

// Symbol: ??0CAnimationValue@@QEAA@XZ
CAnimationValue::CAnimationValue() = default;
// Symbol: ??0CAnimationValue@@QEAA@NII_K@Z
CAnimationValue::CAnimationValue(double initial, UINT groupId, UINT objectId, DWORD_PTR userData)
    : CAnimationBaseObject(groupId, objectId, userData), value(initial) {}

// Symbol: ?AddTransition@CAnimationValue@@QEAAXPEAVCBaseTransition@@@Z
void CAnimationValue::AddTransition(CBaseTransition* transition) { value.AddTransition(transition); }
// Symbol: ?GetAnimationVariableList@CAnimationValue@@MEAAXAEAV?$CList@PEAVCAnimationVariable@@PEAV1@@@@Z
void CAnimationValue::GetAnimationVariableList(AnimationVariables& list) { list.AddTail(&value); }

// Symbol: ?GetValue@CAnimationValue@@QEAAHAEAN@Z
BOOL CAnimationValue::GetValue(double& result) {
    if (SUCCEEDED(value.GetValue(result))) return TRUE;
    result = value.GetDefaultValue();
    return FALSE;
}
// Symbol: ?GetValue@CAnimationValue@@QEAAHAEAH@Z
BOOL CAnimationValue::GetValue(int& result) {
    if (SUCCEEDED(value.GetValue(result))) return TRUE;
    result = static_cast<int>(value.GetDefaultValue());
    return FALSE;
}
