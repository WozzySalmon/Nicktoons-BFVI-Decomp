// TUnk80135250, the pictures of the button that uses an entity.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/ABaseEntity.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk80135250.h"
#include "toshi/TMemory.h"

// The button of each kind of use.
static const TINT s_aiButtons[] = { 15 };

inline void TUnk7F07A048::Show(TINT a_iKind)
{
    m_oElement.Show();
    m_oElement.Unk7F069058(s_aiButtons[a_iKind], 1.0f, 2);
}

const TINT TUnk80135250::MAX_PICTURES = 50;

TUnk80135250::TUnk80135250()
{
    for (TINT i = 0; i < MAX_PICTURES; i++)
        m_oFree.PushBack(new TUnk7F07A048());
}

TUnk80135250::~TUnk80135250()
{
    m_oFree.DeleteAll();
    m_oInUse.DeleteAll();
}

void TUnk80135250::Update(TFLOAT a_fDeltaTime)
{
    T2DList<TUnk7F07A048>::Iterator it = m_oInUse.Begin();
    T2DList<TUnk7F07A048>::Iterator itEnd = m_oInUse.End();
    for (; it != itEnd; ++it)
        it->Update(a_fDeltaTime);
}

TUnk7F07A048 *TUnk80135250::Unk7F07A63C(TINT a_iKind)
{
    if (m_oFree.Size() == 0)
        return TNULL;
    TUnk7F07A048 *pPicture = m_oFree.PopBack();
    m_oInUse.InsertAfter(pPicture);
    pPicture->Show(a_iKind);
    return pPicture;
}

void TUnk80135250::Unk7F07A6D0(TUnk7F07A048 *a_pPicture)
{
    if (a_pPicture) {
        T2DList<TUnk7F07A048>::Iterator it = m_oInUse.Begin();
        T2DList<TUnk7F07A048>::Iterator itEnd = m_oInUse.End();
        for (; it != itEnd;) {
            TUnk7F07A048 *pPicture = it;
            ++it;
            if (pPicture == a_pPicture) {
                pPicture->Unk7F07A128();
                pPicture->Remove();
                m_oFree.InsertAfter(pPicture);
                return;
            }
        }
    }
}

TBOOL TUnk80135250::Functor::HitIgnorableObject(TUnk7F082750 *a_pObject)
{
    if (!a_pObject || !a_pObject->GetOwner() || !a_pObject->GetOwner()->IsA(&ABaseEntity::ms_oClass))
        return TFALSE;
    return !((ABaseEntity *)a_pObject->GetOwner())->IsFlagged(4);
}

// The original has these after the list's functions (docs/units).
TBOOL ACollisionFunctor::PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle) { return TFALSE; }

TBOOL ACollisionFunctor::PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }

TBOOL ACollisionFunctor::PreFilterSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }

TBOOL ACollisionFunctor::PreFilterAABBPoly(const TVector4 &a_rcNormal) { return TFALSE; }

TBOOL ACollisionFunctor::HitNonSolidObject(TUnk7F082750 *a_pObject) { return TFALSE; }

void ACollisionFunctor::HitGroup(const TString8 &a_rcGroupName, TINT a_iUnk) {}

void ACollisionFunctor::AABBSweptHitPoly(const TVector4 *a_pTriangle, TFLOAT a_fDistance) {}

// Left out by the linker; its constant is still there.
static TSTRIPPED TFLOAT TUnk80135250_Stripped() { return -1.0f; }
