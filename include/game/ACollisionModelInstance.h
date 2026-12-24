#ifndef GAME_ACOLLISIONMODELINSTANCE_H
#define GAME_ACOLLISIONMODELINSTANCE_H

#include "toshi/T2DList.h"
#include "toshi/TMatrix44.h"
#include "game/ACollisionModelSet.h"

class TUnk7F17BC10;

// The collision meshes of one model instance in the world (0x50 bytes;
// TUnk7F067DE0 in Nicktoons Unite!). Code in game/Unk7F081E20.cpp.
class ACollisionModelInstance : public T2DList<ACollisionModelInstance>::Node {
public:
    ACollisionModelInstance();
    ~ACollisionModelInstance();

    void Create(ACollisionModelSet *a_pMeshes, TUnk7F17BC10 *a_pInstance);
    TModelCollisionData *GetCollisionData(TINT a_iMesh);

    // These pass their arguments on to every mesh (ACollisionModel).
    TBOOL CollideRay(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, TUnk7F081930Items *a_pHits,
                      TUINT a_uiMask);
    TBOOL CollideRay(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, TUINT a_uiMask);
    TBOOL CollideSphere(const TVector4 &a_rcSphere, TFLOAT &a_rfDepth, TVector4 &a_rvNormal, TUINT a_uiMask, ACollisionFunctor *a_pFunctor);
    TBOOL Unk7F0821D0(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection, TFLOAT &a_rfTime,
                      TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask, ACollisionFunctor *a_pFunctor)
        __asm__("fn_7F0821D0");
    TBOOL CollideSweptSphere(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection, TFLOAT &a_rfTime,
                      TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask, ACollisionFunctor *a_pFunctor);
    TBOOL Unk7F082624(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUINT a_uiMask, ACollisionFunctor *a_pFunctor)
        __asm__("fn_7F082624");
    void CollideBox(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUnk7F07B414Hits *a_pHits, TUINT a_uiMask);

    // The matrix of a bone in the world, or the instance's own for a bone below 0.
    void GetTransformForBone(TINT a_iBone, TMatrix44 &a_rOutMatrix);
    TMatrix44 &Unk7F082468(TINT a_iBone) __asm__("fn_7F082468");
    void Unk7F0824D4(TINT a_iBone, TMatrix44 &a_rOutMatrix) __asm__("fn_7F0824D4");

    ACollisionModelSet *m_pMeshes;   // 0x8
    TUnk7F17BC10 *m_pInstance; // 0xC
    TMatrix44 m_oBoneMatrix;   // 0x10: Unk7F082468's result
};

// The three vertices of the triangle a hit names.
void Unk7F081E20(const TUnk7F081930Item *a_pHit, const TVector4 **a_ppVertices) __asm__("fn_7F081E20");
// The normal of the triangle a hit names, in the world.
TVector4 Unk7F081EA4(const TUnk7F081930Item *a_pHit) __asm__("fn_7F081EA4");

#endif
