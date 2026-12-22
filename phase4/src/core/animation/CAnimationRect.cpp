#include "detail/AnimationObjects.h"

// Symbol: ??0CAnimationRect@@QEAA@XZ
CAnimationRect::CAnimationRect() = default;
// Symbol: ??0CAnimationRect@@QEAA@AEBVCRect@@II_K@Z
CAnimationRect::CAnimationRect(const CRect& rect, UINT groupId, UINT objectId, DWORD_PTR userData)
    : CAnimationBaseObject(groupId, objectId, userData), left(rect.left), top(rect.top),
      right(rect.right), bottom(rect.bottom), initial(rect.Size()) {}
// Symbol: ??0CAnimationRect@@QEAA@AEBVCPoint@@AEBVCSize@@II_K@Z
CAnimationRect::CAnimationRect(const CPoint& point, const CSize& size,
                               UINT groupId, UINT objectId, DWORD_PTR userData)
    : CAnimationRect(CRect(point, size), groupId, objectId, userData) {}
// Symbol: ??0CAnimationRect@@QEAA@HHHHII_K@Z
CAnimationRect::CAnimationRect(int l, int t, int r, int b, UINT groupId, UINT objectId, DWORD_PTR userData)
    : CAnimationRect(CRect(l, t, r, b), groupId, objectId, userData) {}

// Symbol: ?AddTransition@CAnimationRect@@QEAAXPEAVCBaseTransition@@000@Z
void CAnimationRect::AddTransition(CBaseTransition* l, CBaseTransition* t,
                                   CBaseTransition* r, CBaseTransition* b) {
    left.AddTransition(l);
    top.AddTransition(t);
    right.AddTransition(r);
    bottom.AddTransition(b);
}

// Symbol: ?GetAnimationVariableList@CAnimationRect@@MEAAXAEAV?$CList@PEAVCAnimationVariable@@PEAV1@@@@Z
void CAnimationRect::GetAnimationVariableList(AnimationVariables& list) {
    list.AddTail(&left);
    list.AddTail(&right);
    list.AddTail(&top);
    list.AddTail(&bottom);
}

// Symbol: ?GetDefaultValue@CAnimationRect@@QEAA?AVCRect@@XZ
CRect CAnimationRect::GetDefaultValue() {
    return CRect(static_cast<int>(left.GetDefaultValue()), static_cast<int>(top.GetDefaultValue()),
                 static_cast<int>(right.GetDefaultValue()), static_cast<int>(bottom.GetDefaultValue()));
}

// Symbol: ?SetDefaultValue@CAnimationRect@@QEAAXAEBVCRect@@@Z
void CAnimationRect::SetDefaultValue(const CRect& rect) {
    left.SetDefaultValue(rect.left);
    top.SetDefaultValue(rect.top);
    right.SetDefaultValue(rect.right);
    bottom.SetDefaultValue(rect.bottom);
    initial = rect.Size();
}

// Symbol: ?GetValue@CAnimationRect@@QEAAHAEAVCRect@@@Z
BOOL CAnimationRect::GetValue(CRect& result) {
    result = GetDefaultValue();
    int l, t, r, b;
    if (FAILED(left.GetValue(l)) || FAILED(top.GetValue(t))) return FALSE;
    if (fixed) {
        result = CRect(CPoint(l, t), initial);
    } else {
        if (FAILED(right.GetValue(r)) || FAILED(bottom.GetValue(b))) return FALSE;
        result = CRect(l, t, r, b);
    }
    return TRUE;
}
