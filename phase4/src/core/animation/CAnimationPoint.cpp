#include "detail/AnimationObjects.h"

// Symbol: ??0CAnimationPoint@@QEAA@XZ
CAnimationPoint::CAnimationPoint() = default;
// Symbol: ??0CAnimationPoint@@QEAA@AEBVCPoint@@II_K@Z
CAnimationPoint::CAnimationPoint(const CPoint& point, UINT groupId, UINT objectId, DWORD_PTR userData)
    : CAnimationBaseObject(groupId, objectId, userData), x(point.x), y(point.y) {}

// Symbol: ?AddTransition@CAnimationPoint@@QEAAXPEAVCBaseTransition@@0@Z
void CAnimationPoint::AddTransition(CBaseTransition* horizontal, CBaseTransition* vertical) {
    x.AddTransition(horizontal);
    y.AddTransition(vertical);
}

// Symbol: ?GetAnimationVariableList@CAnimationPoint@@MEAAXAEAV?$CList@PEAVCAnimationVariable@@PEAV1@@@@Z
void CAnimationPoint::GetAnimationVariableList(AnimationVariables& list) {
    list.AddTail(&x);
    list.AddTail(&y);
}

// Symbol: ?GetDefaultValue@CAnimationPoint@@QEAA?AVCPoint@@XZ
CPoint CAnimationPoint::GetDefaultValue() {
    return CPoint(static_cast<int>(x.GetDefaultValue()), static_cast<int>(y.GetDefaultValue()));
}

// Symbol: ?SetDefaultValue@CAnimationPoint@@QEAAXAEBUtagPOINT@@@Z
void CAnimationPoint::SetDefaultValue(const POINT& point) {
    x.SetDefaultValue(point.x);
    y.SetDefaultValue(point.y);
}

// Symbol: ?GetValue@CAnimationPoint@@QEAAHAEAVCPoint@@@Z
BOOL CAnimationPoint::GetValue(CPoint& result) {
    double horizontal, vertical;
    if (FAILED(x.GetValue(horizontal)) || FAILED(y.GetValue(vertical))) {
        result = GetDefaultValue();
        return FALSE;
    }
    result = CPoint(static_cast<int>(horizontal), static_cast<int>(vertical));
    return TRUE;
}
