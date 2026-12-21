// Seeded unit game/Unk7F1462A8.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"
#include "toshi/TVector4.h"

class TUnk7F1462A8 {
public:
    TUINT32 Unk7F147654() const;
    void Unk7F146AAC();
    void Unk7F146AB0();
    void Unk7F146AB4(TVector4 *a_pPosition, TINT a_iState);
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
};

TUINT32 TUnk7F1462A8::Unk7F147654() const { return m_uiUnk04; }

void TUnk7F1462A8::Unk7F146AAC() {}

void TUnk7F1462A8::Unk7F146AB0() {}

void TUnk7F1462A8::Unk7F146AB4(TVector4 *a_pPosition, TINT a_iState) {}

class TUnk7F1476D4 {
public:
    void Unk7F148DEC();
    TBOOL Unk7F147758(void *a_p0, void *a_p1, void *a_p2);
};

void TUnk7F1476D4::Unk7F148DEC() {}

TBOOL TUnk7F1476D4::Unk7F147758(void *a_p0, void *a_p1, void *a_p2)
{
    return TFALSE;
}

class TUnk7F148E00 {
public:
    void Unk7F149EE0();
    void *Unk7F148DF0() const;
    void *m_pUnk00;
};

void TUnk7F148E00::Unk7F149EE0() {}

void *TUnk7F148E00::Unk7F148DF0() const { return m_pUnk00; }

class TUnk7F14BF1C {
public:
    void Unk7F14D1D8(TBOOL a_bUnk);
};

void TUnk7F14BF1C::Unk7F14D1D8(TBOOL a_bUnk) {}

class TUnk7F1462A8Item : public T2DList<TUnk7F1462A8Item>::Node {};

template <>
T2DList<TUnk7F1462A8Item>::Iterator T2DList<TUnk7F1462A8Item>::Unk7F1BD934(TUnk7F1462A8Item *a_pItem) const
{
    return Iterator(a_pItem);
}

class TUnk7F148DF8Item {
public:
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
};

template <>
TINT T2Vector<TUnk7F148DF8Item, 8>::Size() const
{
    return m_iNumElements;
}

#include "toshi/T2DynamicVector.h"
#include "toshi/TStack.h"

class ANTWorldEntity;

class AAIMoveSolver {
public:
    struct Arc {
        TFLOAT m_fCenter;
        TFLOAT m_fSpan;
    };

    struct Constraint {
        TFLOAT m_fWeight;
        TINT m_eType;
        Arc m_oArc;
        TUINT8 m_uiSide;
        TFLOAT m_fDistance;
    };

    typedef T2DynamicVector<Constraint> ConstraintList;

    ConstraintList m_lConstraints;
    ConstraintList m_lTempConstraints;
};

class AAISteer {
public:
    void Unk8();

    TUINT8 m_aUnk00[0x0C];
    AAIMoveSolver m_oSolver;
    AAIMoveSolver::ConstraintList m_lSuggestions;
    TUINT8 m_aUnk54[0x0C];
    TVector4 m_vToGoal;
    TUINT8 m_uiBlockerSide;
    TUINT8 m_aUnk71[3];
    ANTWorldEntity *m_pBlocker;
    ANTWorldEntity *m_pLastBlocker;
    TFLOAT m_fLastSolution;
    TStack<ANTWorldEntity *, 20> m_lMovingBlockers;
};

void AAISteer::Unk8()
{
    m_pLastBlocker = TNULL;
    m_pBlocker = TNULL;
    m_fLastSolution = -10000.0f;
}

template <>
void TStack<ANTWorldEntity *, 20>::Reset()
{
    m_iTop = -1;
}

template <>
TINT TStack<ANTWorldEntity *, 20>::Count() const
{
    return m_iTop + 1;
}

template <>
ANTWorldEntity *&TStack<ANTWorldEntity *, 20>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
TBOOL TStack<ANTWorldEntity *, 20>::IsFull() const
{
    return m_iTop > 18;
}

template void T2DynamicVector<AAIMoveSolver::Constraint>::Clear();
template TINT T2DynamicVector<AAIMoveSolver::Constraint>::Size() const;
template void T2DynamicVector<AAIMoveSolver::Constraint>::PushBack(const AAIMoveSolver::Constraint &);

class TUnk7F14A068 {
public:
    void Unk7F14A220();

    TUINT8 m_aUnk000[0xFB8];
    TBOOL m_bUnkFB8;
};

extern TUnk7F14A068 *lbl_801355DC;

void TUnk7F14A068::Unk7F14A220()
{
    m_bUnkFB8 = TFALSE;
    if (lbl_801355DC == this)
        lbl_801355DC = TNULL;
}

template <>
T2DList<TUnk7F1462A8Item>::Iterator T2DList<TUnk7F1462A8Item>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <>
TUINT T2DList<TUnk7F1462A8Item>::Size() const
{
    return T2GenericDList::UnkSizeSList();
}
