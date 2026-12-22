#pragma once
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"
#include <UIAnimation.h>

// The runtime descriptors live in core/animation/RuntimeClasses.cpp.
#define ANIMATION_RUNTIME(Type) \
    extern "C" CRuntimeClass* impl__GetThisClass_##Type##__SAPEAUCRuntimeClass__XZ()
ANIMATION_RUNTIME(CBaseKeyFrame);
ANIMATION_RUNTIME(CKeyFrame);
ANIMATION_RUNTIME(CBaseTransition);
ANIMATION_RUNTIME(CAnimationBaseObject);
ANIMATION_RUNTIME(CAnimationValue);
ANIMATION_RUNTIME(CAnimationPoint);
ANIMATION_RUNTIME(CAnimationSize);
ANIMATION_RUNTIME(CAnimationColor);
ANIMATION_RUNTIME(CAnimationRect);
ANIMATION_RUNTIME(CAnimationController);
#undef ANIMATION_RUNTIME

#define ANIMATION_CLASS(Type) \
    static CRuntimeClass* GetThisClass() { \
        return impl__GetThisClass_##Type##__SAPEAUCRuntimeClass__XZ(); \
    } \
    CRuntimeClass* GetRuntimeClass() const override { \
        return impl__GetThisClass_##Type##__SAPEAUCRuntimeClass__XZ(); \
    }

class CBaseKeyFrame : public CObject {
public:
    ANIMATION_CLASS(CBaseKeyFrame)
    UI_ANIMATION_KEYFRAME key = UI_ANIMATION_KEYFRAME_STORYBOARD_START;
    BOOL added = TRUE;
    BOOL atOffset = TRUE;
    virtual BOOL AddToStoryboard(IUIAnimationStoryboard* storyboard, BOOL deep);
};
static_assert(sizeof(CBaseKeyFrame) == 24);

class CKeyFrame : public CBaseKeyFrame {
public:
    ANIMATION_CLASS(CKeyFrame)
    CKeyFrame(CBaseKeyFrame* existing, double offset);
    explicit CKeyFrame(CBaseTransition* transition);
    BOOL AddToStoryboard(IUIAnimationStoryboard* board, BOOL deep) override;
    BOOL AddToStoryboardAfterTransition(IUIAnimationStoryboard* board, BOOL deep);
    virtual BOOL AddToStoryboardAtOffset(IUIAnimationStoryboard* board, BOOL deep);

    CBaseTransition* transition = nullptr;
    double offset = 0;
    CBaseKeyFrame* existing = nullptr;
};
static_assert(sizeof(CKeyFrame) == 48);

class CBaseTransition : public CObject {
public:
    ANIMATION_CLASS(CBaseTransition)
    ~CBaseTransition() override { if (transition) transition->Release(); }
    IUIAnimationTransition* GetTransition(IUIAnimationTransitionLibrary*, IUIAnimationTransitionFactory*);
    BOOL AddToStoryboard(IUIAnimationStoryboard*);
    BOOL AddToStoryboardAtKeyframes(IUIAnimationStoryboard*);

    int type = 0;
    IUIAnimationTransition* transition = nullptr;
    CBaseKeyFrame* start = nullptr;
    CBaseKeyFrame* end = nullptr;
    CAnimationVariable* variable = nullptr;
    BOOL added = FALSE;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL Create(IUIAnimationTransitionLibrary*, IUIAnimationTransitionFactory*) = 0;
};
static_assert(sizeof(CBaseTransition) == 56 && offsetof(CBaseTransition, variable) == 0x28);

using AnimationVariables = CList<CAnimationVariable*, CAnimationVariable*>;

class CAnimationBaseObject : public CObject {
    friend class CAnimationController;
    friend class CAnimationGroup;
public:
    ANIMATION_CLASS(CAnimationBaseObject)
    CAnimationBaseObject();
    CAnimationBaseObject(UINT group, UINT object, DWORD_PTR data);
    ~CAnimationBaseObject() override;
    BOOL CreateTransitions();
    void SetID(UINT object, UINT group);
protected:
    UINT group = 0;
    UINT object = 0;
    DWORD_PTR data = 0;
    BOOL destroyTransitions = TRUE;
    CAnimationController* controller = nullptr;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL ApplyTransitions(IUIAnimationStoryboard*, BOOL keyed);
    virtual void ClearTransitions(BOOL destroy);
    virtual void EnableValueChangedEvent(CAnimationController*, BOOL);
    virtual void EnableIntegerValueChangedEvent(CAnimationController*, BOOL);
    virtual BOOL ContainsVariable(IUIAnimationVariable*);
    virtual void GetAnimationVariableList(AnimationVariables& list) = 0;
protected:
    virtual void SetParentAnimationObjects();
public:
};
static_assert(sizeof(CAnimationBaseObject) == 40);

class CAnimationValue : public CAnimationBaseObject {
public:
    ANIMATION_CLASS(CAnimationValue)
    CAnimationValue();
    CAnimationValue(double, UINT, UINT, DWORD_PTR);
    void AddTransition(CBaseTransition*);
    BOOL GetValue(int&);
    BOOL GetValue(double&);
protected:
    void GetAnimationVariableList(AnimationVariables&) override;
    CAnimationVariable value;
};

class CAnimationPoint : public CAnimationBaseObject {
public:
    ANIMATION_CLASS(CAnimationPoint)
    CAnimationPoint();
    CAnimationPoint(const CPoint&, UINT, UINT, DWORD_PTR);
    void AddTransition(CBaseTransition*, CBaseTransition*);
    CPoint GetDefaultValue();
    void SetDefaultValue(const POINT&);
    BOOL GetValue(CPoint&);
protected:
    void GetAnimationVariableList(AnimationVariables&) override;
    CAnimationVariable x, y;
};

class CAnimationSize : public CAnimationBaseObject {
public:
    ANIMATION_CLASS(CAnimationSize)
    CAnimationSize();
    CAnimationSize(const CSize&, UINT, UINT, DWORD_PTR);
    void AddTransition(CBaseTransition*, CBaseTransition*);
    CSize GetDefaultValue();
    void SetDefaultValue(const CSize&);
    BOOL GetValue(CSize&);
protected:
    void GetAnimationVariableList(AnimationVariables&) override;
    CAnimationVariable cx, cy;
};

class CAnimationColor : public CAnimationBaseObject {
public:
    ANIMATION_CLASS(CAnimationColor)
    CAnimationColor();
    CAnimationColor(COLORREF, UINT, UINT, DWORD_PTR);
    void AddTransition(CBaseTransition*, CBaseTransition*, CBaseTransition*);
    COLORREF GetDefaultValue();
    void SetDefaultValue(COLORREF);
    BOOL GetValue(COLORREF&);
protected:
    void GetAnimationVariableList(AnimationVariables&) override;
    CAnimationVariable red, green, blue;
};

class CAnimationRect : public CAnimationBaseObject {
public:
    ANIMATION_CLASS(CAnimationRect)
    CAnimationRect();
    CAnimationRect(const CRect&, UINT, UINT, DWORD_PTR);
    CAnimationRect(const CPoint&, const CSize&, UINT, UINT, DWORD_PTR);
    CAnimationRect(int, int, int, int, UINT, UINT, DWORD_PTR);
    void AddTransition(CBaseTransition*, CBaseTransition*, CBaseTransition*, CBaseTransition*);
    CRect GetDefaultValue();
    void SetDefaultValue(const CRect&);
    BOOL GetValue(CRect&);
protected:
    void GetAnimationVariableList(AnimationVariables&) override;
    CAnimationVariable left, top, right, bottom;
    CSize initial;
    BOOL fixed = FALSE;
};
static_assert(sizeof(CAnimationValue) == 136);
static_assert(sizeof(CAnimationPoint) == 232 && sizeof(CAnimationSize) == 232);
static_assert(sizeof(CAnimationColor) == 328 && sizeof(CAnimationRect) == 440);
#undef ANIMATION_CLASS
