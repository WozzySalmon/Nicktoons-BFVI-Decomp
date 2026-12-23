#include <new>
#include "toshi/T2DList.h"
#include "game/TUnk7F07A048.h"
#include "game/ACollisionFunctor.h"

template <>
T2DList<TUnk7F07A048>::Iterator T2DList<TUnk7F07A048>::Begin() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(m_oRoot.m_pNext));
}

template <>
TBOOL T2DList<TUnk7F07A048>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TUINT T2DList<TUnk7F07A048>::Size() const
{
    return T2GenericDList::Size();
}

template void T2DList<TUnk7F07A048>::PushBack(TUnk7F07A048 *);
template void T2DList<TUnk7F07A048>::InsertAfter(TUnk7F07A048 *);

class TUnk7F07A8F4 {
public:
    void Unk7F07A8F4(TUINT32 a_uiVal) __asm__("fn_7F07A8F4");

    TUINT32 m_uiUnk00;
};

void TUnk7F07A8F4::Unk7F07A8F4(TUINT32 a_uiVal) { m_uiUnk00 = a_uiVal; }

TBOOL ACollisionFunctor::PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle) { return TFALSE; }

TBOOL ACollisionFunctor::PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }

TBOOL ACollisionFunctor::PreFilterSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }

TBOOL ACollisionFunctor::PreFilterAABBPoly(const TVector4 &a_rcNormal) { return TFALSE; }

TBOOL ACollisionFunctor::HitNonSolidObject(TUnk7F082750 *a_pObject) { return TFALSE; }

void ACollisionFunctor::HitGroup(const TString8 &a_rcGroupName, TINT a_iUnk) {}

void ACollisionFunctor::AABBSweptHitPoly(const TVector4 *a_pTriangle, TFLOAT a_fDistance) {}
