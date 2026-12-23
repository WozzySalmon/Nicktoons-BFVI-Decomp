// Unit 0x7F081E20-0x7F082750: the collision meshes of an instance
// (include/game/TUnk7F081F48.h), as in Nicktoons Unite!.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "toshi/Unk7F17BC10.h"
#include "game/TUnk7F081F48.h"

// Mesh a_i, with the offset first in the address as the original has it.
#define MESH(a_i) (*(TUnk7F07E208 **)((a_i) * 4 + (TUINT)m_pMeshes->GetMeshes()))

// Left out by the original linker: only their constants are in the file's
// .rodata, after the texture strings.
TSTRIPPED static TFLOAT TUnk7F081F48_StrippedFloats0(TFLOAT a_fValue)
{
    return a_fValue * 0.01f;
}

TSTRIPPED static TFLOAT TUnk7F081F48_StrippedFloats1(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5)
{
    return (a_f1 + 1.0f) * a_f2 * 0.01f + (a_f3 + 0.0f) * a_f4 * 0.1f + a_f5 * 0.004f;
}

TSTRIPPED static TFLOAT TUnk7F081F48_StrippedFloats2(TFLOAT a_fValue)
{
    return a_fValue < 1.0f ? -1.0f : a_fValue;
}

void Unk7F081E20(const TUnk7F081930Item *a_pHit, const TVector4 **a_ppVertices)
{
    a_pHit->m_pList->Unk7F081F98(a_pHit->m_iMesh)->GetTriangle(a_pHit->m_iTriangle, a_ppVertices);
}

TVector4 Unk7F081EA4(const TUnk7F081930Item *a_pHit)
{
    const TVector4 *apVertices[3];
    Unk7F081E20(a_pHit, apVertices);
    TVector4 vNormal;
    TMath::TriangleUnscaledNormalCounterClockwise(vNormal, apVertices);
    vNormal.Normalise();
    TMatrix44 oMatrix;
    TINT iBone = a_pHit->m_pList->Unk7F081F98(a_pHit->m_iMesh)->m_iBoneID;
    a_pHit->m_pList->Unk7F082398(iBone, oMatrix);
    TMatrix44::RotateVector(vNormal, oMatrix, vNormal);
    return vNormal;
}

TUnk7F081F48::TUnk7F081F48()
    : m_pMeshes(TNULL), m_pInstance(TNULL)
{
}

TUnk7F081F48::~TUnk7F081F48()
{
}

void TUnk7F081F48::Init(TUnk7F081788 *a_pMeshes, TUnk7F17BC10 *a_pInstance)
{
    m_pMeshes = a_pMeshes;
    m_pInstance = a_pInstance;
}

TModelCollisionData *TUnk7F081F48::Unk7F081F98(TINT a_iMesh)
{
    return MESH(a_iMesh)->Unk7F081608();
}

TBOOL TUnk7F081F48::Unk7F081FC8(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TINT iFirst = m_pMeshes->m_iFirstMesh;
    TBOOL bResult = TFALSE;
    TINT iEnd = m_pMeshes->Size();
    for (TINT i = iFirst; i < iEnd; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F07ECB8(this, a_i1, a_i2, a_i3, a_i4, a_i5) != 0);
    return bResult;
}

TBOOL TUnk7F081F48::Unk7F082084(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++) {
        if (MESH(i)->Unk7F07F01C(this, a_i1, a_i2, a_i3, a_i4))
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk7F081F48::Unk7F08211C(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F07F25C(this, a_i1, a_i2, a_i3, a_i4, a_i5) != 0);
    return bResult;
}

TBOOL TUnk7F081F48::Unk7F0821D0(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TINT a_i6, TINT a_i7, TINT a_i8)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F080414(this, a_i1, a_i2, a_i3, a_i4, a_i5, a_f1, a_i6, a_i7, a_i8) != 0);
    return bResult;
}

TBOOL TUnk7F081F48::Unk7F0822AC(TINT a_i1, TFLOAT a_f1, TINT a_i2, TINT a_i3, TINT a_i4, TFLOAT a_f2, TINT a_i5, TINT a_i6, TINT a_i7)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++) {
        bResult = (bResult != 0) | (MESH(i)->Unk7F080D24(this, a_i1, a_f1, a_i2, a_i3, a_i4, a_f2, a_i5, a_i6, a_i7) != 0);
        if (bResult)
            break;
    }
    return bResult;
}

void TUnk7F081F48::Unk7F082398(TINT a_iBone, TMatrix44 &a_rOutMatrix)
{
    if (a_iBone < 0)
        a_rOutMatrix = m_pInstance->m_TransformObject.GetLocalMatrix();
    else
        Unk7F0824D4(a_iBone, a_rOutMatrix);
}

TMatrix44 &TUnk7F081F48::Unk7F082468(TINT a_iBone)
{
    if (a_iBone < 0)
        return m_pInstance->m_TransformObject.GetLocalMatrix();
    Unk7F0824D4(a_iBone, m_oBoneMatrix);
    return m_oBoneMatrix;
}

void TUnk7F081F48::Unk7F0824D4(TINT a_iBone, TMatrix44 &a_rOutMatrix)
{
    TMatrix44 oBone;
    m_pInstance->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, oBone);
    a_rOutMatrix = m_pInstance->m_TransformObject.GetLocalMatrix();
    a_rOutMatrix.Multiply(oBone);
}

TBOOL TUnk7F081F48::Unk7F082624(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F07FC6C(this, a_i1, a_i2, a_i3, a_i4) != 0);
    return bResult;
}

void TUnk7F081F48::Unk7F0826D0(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        MESH(i)->Unk7F07F940(this, a_i1, a_i2, a_i3, a_i4);
}
