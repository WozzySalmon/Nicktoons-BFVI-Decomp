// Unit 0x7F07DE98-0x7F081E20: the collision meshes of a model
// (include/game/TUnk7F081788.h) and the queries against them, which OPCODE
// does (game/Unk7F064A8C.cpp in Nicktoons Unite!).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACollisionFunctor.h"
#include "game/TUnk7F07B414.h"
#include "game/TUnk7F081788.h"
#include "game/TUnk7F081F48.h"
#include "opcode/Opcode.h"
#include "toshi/T2SortedVector.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TPlane.h"
#include "toshi/TTRB.h"

extern "C" TINT fn_80007FF0(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...); // sprintf
extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue); // sqrtf
const TCHAR *Unk7F17D7D4(const TCHAR *a_szName) __asm__("fn_7F17D7D4");
extern const TFLOAT g_fMaxFloat __asm__("lbl_80136CD0");
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");

// The names of the collision groups that set what touches them, and of the
// ones that say what the ground is made of.
const TCHAR *s_szCollisionChar = "collision_char";
const TCHAR *s_szCollisionWater = "collision_water";
const TCHAR *s_szCollisionGoo = "collision_goo";
const TCHAR *s_szCollisionPhase = "collision_phase";
const TCHAR *s_szCollisionDamage = "collision_damage";
const TCHAR *s_szCollisionKback = "collision_kback";
const TCHAR *s_szCollisionKbackdam = "collision_kbackdam";
const TCHAR *s_szCollisionNopathfind = "collision_nopathfind";
const TCHAR *s_szCollisionPathonly = "collision_pathonly";
const TCHAR *s_szCollisionCameraonly = "collision_cameraonly";
const TCHAR *s_szCollisionNoocclude = "collision_noocclude";
const TCHAR *s_szMaterialRock = "coll_rock";
const TCHAR *s_szMaterialSand = "coll_sand";
const TCHAR *s_szMaterialGoo = "coll_goo";
const TCHAR *s_szMaterialWater = "coll_water";
const TCHAR *s_szMaterialMetal = "coll_metal";
const TCHAR *s_szMaterialGrass = "coll_grass";
const TCHAR *s_szMaterialWood = "coll_wood";

// Nothing in the game reads or writes these four.
TINT lbl_801352A4 = -1;
TINT lbl_801352A8 = -1;
TINT lbl_801352AC = 0;
TINT lbl_801352B0 = 0;

// The colliders that all the queries share, and what they found (0x370
// bytes).
class TUnk7F07DFF8 {
public:
    TUnk7F07DFF8() __asm__("fn_7F07DFF8");
    ~TUnk7F07DFF8();

    Opcode::RayCollider m_oRayCollider;       // 0x0
    Opcode::CollisionFaces m_oFaces;          // 0xB0
    TUINT m_uiRayCache;                       // 0xC0
    Opcode::SphereCollider m_oSphereCollider __attribute__((aligned(16))); // 0xD0
    Opcode::SphereCache m_oSphereCache;       // 0x140
    Opcode::AABBCollider m_oBoxCollider; // 0x180
    Opcode::AABBCache m_oBoxCache;            // 0x240
    Opcode::LSSCollider m_oCapsuleCollider; // 0x290
    Opcode::LSSCache m_oCapsuleCache;         // 0x310
};

TUnk7F07DFF8 *lbl_801352B4 = TNULL;

// The larger of the two numbers.
static inline TFLOAT Larger(const TFLOAT &a_rf1, const TFLOAT &a_rf2)
{
    TFLOAT fLarger = a_rf1;
    if (fLarger < a_rf2)
        fLarger = a_rf2;
    return fLarger;
}

// A triangle that a sphere or box touches: its collision group, its plane's
// normal and its three corners.
struct TUnk7F07F25CRecord {
    TUnk7F07F25CRecord() {}

    TINT m_iGroup;                                   // 0x0
    TVector4 m_vNormal; // 0x10
    TFLOAT m_fUnk20;                                 // 0x20
    const TVector4 *m_apVertices[3];                 // 0x24
};

// Sorts them by m_fUnk20.
struct TUnk7F07F25CSort {
    TINT operator()(const TUnk7F07F25CRecord &a_rcRecord1, const TUnk7F07F25CRecord &a_rcRecord2) const
    {
        if (a_rcRecord2.m_fUnk20 < a_rcRecord1.m_fUnk20)
            return 1;
        if (a_rcRecord2.m_fUnk20 > a_rcRecord1.m_fUnk20)
            return -1;
        return 0;
    }
};

typedef T2Vector<TUnk7F07F25CRecord, 100> TUnk7F07F25CVector;
typedef T2SortedVector<TUnk7F07F25CRecord, TUnk7F07F25CVector, TUnk7F07F25CSort> TUnk7F07F25CHits;

// Half the size of the box around the box a_rcHalfSize turned by a_rcMatrix.
void fn_7F07DE98(TVector4 &a_rvOut, const TVector4 &a_rcHalfSize, const TMatrix44 &a_rcMatrix) __asm__("fn_7F07DE98");
void fn_7F07DE98(TVector4 &a_rvOut, const TVector4 &a_rcHalfSize, const TMatrix44 &a_rcMatrix)
{
    TVector4 avAxes[3];
    avAxes[0].Set(a_rcHalfSize.x, 0.0f, 0.0f, 1.0f);
    avAxes[1].Set(0.0f, a_rcHalfSize.y, 0.0f, 1.0f);
    avAxes[2].Set(0.0f, 0.0f, a_rcHalfSize.z, 1.0f);
    TVector4 avTurned[3];
    TMatrix44::RotateVectorBatched(avTurned, a_rcMatrix, avAxes, 3);
    avTurned[0].Abs4();
    avTurned[1].Abs4();
    avTurned[2].Abs4();
    a_rvOut.x = Larger(avTurned[0].x, Larger(avTurned[1].x, avTurned[2].x));
    a_rvOut.y = Larger(avTurned[0].y, Larger(avTurned[1].y, avTurned[2].y));
    a_rvOut.z = Larger(avTurned[0].z, Larger(avTurned[1].z, avTurned[2].z));
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped0() TSTRIPPED;
static TFLOAT UnkStripped0()
{
    return 1.414f;
}

TUnk7F07DFF8::TUnk7F07DFF8()
{
    m_uiRayCache = (TUINT)-1;
}

TUnk7F07DFF8::~TUnk7F07DFF8()
{
}

TUnk7F07E208::TUnk7F07E208()
{
    m_pModel = TNULL;
    m_pTree = new Opcode::Model();
    m_pMesh = new Opcode::MeshInterface();
}

TUnk7F07E208::~TUnk7F07E208()
{
    Reset();
    delete m_pMesh;
    delete m_pTree;
}

void fn_7F07E308() __asm__("fn_7F07E308");
void fn_7F07E308()
{
    lbl_801352B4 = new TUnk7F07DFF8();
    lbl_801352B4->m_oBoxCache.TouchedPrimitives.SetSize(0x400);
    lbl_801352B4->m_oBoxCache.TouchedPrimitives.SetGrowthFactor(0.0f);
    lbl_801352B4->m_oSphereCache.TouchedPrimitives.SetSize(0x400);
    lbl_801352B4->m_oSphereCache.TouchedPrimitives.SetGrowthFactor(0.0f);
    lbl_801352B4->m_oCapsuleCache.TouchedPrimitives.SetSize(0x400);
    lbl_801352B4->m_oCapsuleCache.TouchedPrimitives.SetGrowthFactor(0.0f);
    // Makes room for this many faces.
    for (TINT i = 0; i < 0x400; i++) {
        Opcode::CollisionFace oFace;
        lbl_801352B4->m_oFaces.AddFace(oFace);
    }
    lbl_801352B4->m_oBoxCollider.mFlags &= ~3;
}

void fn_7F07E4B8() __asm__("fn_7F07E4B8");
void fn_7F07E4B8()
{
    if (lbl_801352B4)
        delete lbl_801352B4;
    lbl_801352B4 = TNULL;
}

TBOOL TUnk7F07E208::Unk7F07E4F0(TINT a_iMesh, TModel *a_pModel)
{
    m_iMesh = a_iMesh;
    m_pModel = a_pModel;
    TBOOL bValid = TFALSE;
    TModelCollisionData *pCollision = &a_pModel->m_pCollisionMeshes[a_iMesh];
    if ((TINT)pCollision->m_uiNumVertices > 0 && (TINT)pCollision->m_uiNumIndices > 0)
        bValid = TTRUE;
    if (!bValid)
        return TFALSE;

    TBOOL bBuilt = TFALSE;
    m_vCenter.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_fRadius = g_fMaxFloat;
    TINT iNumTris = (TINT)pCollision->m_uiNumIndices / 3;
    m_pMesh->mNbTris = iNumTris;
    TINT iNumVerts = pCollision->m_uiNumVertices;
    m_pMesh->mNbVerts = iNumVerts;
    m_pMesh->SetPointers(pCollision->m_pIndices, pCollision->m_pVertices);

    // The file can have the tree.
    TCHAR szName[0x40];
    fn_80007FF0(szName, "CollisionTree_%d", a_iMesh);
    void *pTree = a_pModel->m_pTRB->GetSymbolAddress(Unk7F17D7D4(szName));
    if (pTree) {
        TINT iNumTris = (TINT)pCollision->m_uiNumIndices / 3;
        m_pMesh->mNbTris = iNumTris;
        TINT iNumVerts = pCollision->m_uiNumVertices;
        m_pMesh->mNbVerts = iNumVerts;
        m_pMesh->SetPointers(pCollision->m_pIndices, pCollision->m_pVertices);
        Opcode::OPCODECREATE oCreate;
        oCreate.mIMesh = m_pMesh;
        oCreate.mNoLeaf = TTRUE;
        oCreate.mQuantized = TFALSE;
        oCreate.mKeepOriginal = TFALSE;
        oCreate.mCanRemap = TFALSE;
        bBuilt = m_pTree->Load(oCreate, pTree);
        const Opcode::CollisionAABB *pBox = ((Opcode::CollisionAABB **)pTree)[1];
        TVector4 vExtents(pBox->mExtents.x, pBox->mExtents.y, pBox->mExtents.z);
        m_fRadius = fn_7F1E897C(vExtents.x * vExtents.x + vExtents.y * vExtents.y + vExtents.z * vExtents.z);
        m_vCenter.Set(pBox->mCenter.x, pBox->mCenter.y, pBox->mCenter.z, 1.0f);
    } else {
        TINT iNumTris = (TINT)pCollision->m_uiNumIndices / 3;
        m_pMesh->mNbTris = iNumTris;
        TINT iNumVerts = pCollision->m_uiNumVertices;
        m_pMesh->mNbVerts = iNumVerts;
        m_pMesh->SetPointers(pCollision->m_pIndices, pCollision->m_pVertices);
        Opcode::OPCODECREATE oCreate;
        oCreate.mIMesh = m_pMesh;
        oCreate.mNoLeaf = TTRUE;
        oCreate.mQuantized = TFALSE;
        oCreate.mKeepOriginal = TFALSE;
        oCreate.mCanRemap = TFALSE;
        bBuilt = m_pTree->Build(oCreate);
        const Opcode::CollisionAABB &rBox = m_pTree->GetRootBox();
        m_vCenter = TVector4(rBox.mCenter.x, rBox.mCenter.y, rBox.mCenter.z);
        TVector4 vExtents(rBox.mExtents.x, rBox.mExtents.y, rBox.mExtents.z);
        m_fRadius = fn_7F1E897C(vExtents.x * vExtents.x + vExtents.y * vExtents.y + vExtents.z * vExtents.z);
    }

    if (bBuilt) {
        for (TINT i = 0; i < pCollision->m_vecCollGroups.Size(); i++) {
            TModelCollisionData::CollGroup *pGroup = &pCollision->m_vecCollGroups.Data()[i];
            pGroup->uiUnk3 |= 0x27;
            if (pGroup->strName == s_szCollisionChar) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~2;
            } else if (pGroup->strName == s_szCollisionWater) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_szCollisionGoo) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_szCollisionPhase) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~2;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_szCollisionDamage) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_szCollisionKback) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_szCollisionKbackdam) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_szCollisionNopathfind) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
            } else if (pGroup->strName == s_szCollisionPathonly) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 8;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~2;
            } else if (pGroup->strName == s_szCollisionCameraonly) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~2;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x10;
            } else if (pGroup->strName == s_szCollisionNoocclude) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0x20;
            } else if (pGroup->strName == s_szMaterialRock) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x200;
            } else if (pGroup->strName == s_szMaterialSand) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x400;
            } else if (pGroup->strName == s_szMaterialGoo) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x800;
            } else if (pGroup->strName == s_szMaterialWater) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x1000;
            } else if (pGroup->strName == s_szMaterialMetal) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x2000;
            } else if (pGroup->strName == s_szMaterialGrass) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x4000;
            } else if (pGroup->strName == s_szMaterialWood) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x8000;
            }
        }
    }
    return bBuilt;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped1() TSTRIPPED;
static TFLOAT UnkStripped1()
{
    return 0.0f;
}

void TUnk7F07E208::Reset()
{
    m_pModel = TNULL;
}

TBOOL TUnk7F07E208::Unk7F07ECB8(TUnk7F081F48 *a_pList, const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                                TUnk7F081930Items *a_pHits, TUINT a_uiMask)
{
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    const TMatrix44 &rMatrix = a_pList->Unk7F082468(pMesh->m_iBoneID);
    {
        TVector4 vCenter = m_vCenter;
        rMatrix.TransformVector(vCenter);
        TFLOAT fNear;
        TFLOAT fFar;
        if (!TMath::RayVsCircle3D(a_rcOrigin, a_rcDirection, vCenter, m_fRadius, fNear, fFar) || fNear > a_rfDistance)
            return TFALSE;
    }

    TBOOL bFound;
    Ice::Ray oRay;
    oRay.mOrig = a_rcOrigin;
    oRay.mDir = a_rcDirection;
    lbl_801352B4->m_oRayCollider.mClosestHit = TFALSE;
    lbl_801352B4->m_oRayCollider.mCulling = TFALSE;
    lbl_801352B4->m_oRayCollider.mMaxDist = a_rfDistance;
    lbl_801352B4->m_oRayCollider.mStabbedFaces = &lbl_801352B4->m_oFaces;
    bFound = TTRUE;
    lbl_801352B4->m_oRayCollider.Collide(oRay, *m_pTree, &rMatrix, &lbl_801352B4->m_uiRayCache);
    if (!lbl_801352B4->m_oRayCollider.GetContactStatus())
        bFound = TFALSE;
    if (bFound) {
        TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
        TINT iNumHits = lbl_801352B4->m_oFaces.GetNbFaces();
        TFLOAT fBest = a_rfDistance;
        TINT iBest = -1;
        TINT i;
        for (i = 0; i < iNumHits; i++) {
            const Opcode::CollisionFace *pFace = &lbl_801352B4->m_oFaces.GetFaces()[i];
            if (pFace->mDistance < fBest) {
                TINT iGroup = pCollision->GetGroup(pFace->mFaceID);
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
                TBOOL bMatch = (rGroup.uiUnk3 & a_uiMask) != 0;
                if (bMatch) {
                    fBest = pFace->mDistance;
                    iBest = pFace->mFaceID;
                }
            }
        }
        if (iBest != -1) {
            if (a_pHits) {
                for (TINT j = 0; j < a_pHits->Size(); j++) {
                    if (a_pHits->m_aItems[j].m_fDistance > fBest)
                        a_pHits->Erase(a_pHits->GetIterator(j));
                }
            }
        } else {
            bFound = TFALSE;
        }
        if (a_pHits) {
            for (i = 0; i < iNumHits; i++) {
                const Opcode::CollisionFace *pFace = &lbl_801352B4->m_oFaces.GetFaces()[i];
                TFLOAT fDistance = pFace->mDistance;
                TINT iGroup = pCollision->GetGroup(pFace->mFaceID);
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
                if (rGroup.uiUnk3 & a_uiMask) {
                    TUnk7F081930Item *pItem = a_pHits->PushBack();
                    pItem->m_pList = a_pList;
                    pItem->m_iMesh = m_iMesh;
                    pItem->m_iTriangle = pFace->mFaceID;
                    pItem->m_fDistance = fDistance;
                }
            }
            if (bFound) {
                TUnk7F081930Item *pItem = a_pHits->PushBack();
                pItem->m_pList = a_pList;
                pItem->m_iMesh = m_iMesh;
                pItem->m_iTriangle = iBest;
                pItem->m_fDistance = fBest;
            }
        }
        if (bFound)
            a_rfDistance = fBest;
    }
    return bFound;
}

TBOOL TUnk7F07E208::Unk7F07F01C(TUnk7F081F48 *a_pList, const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                                TUINT a_uiMask)
{
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    const TMatrix44 &rMatrix = a_pList->Unk7F082468(pMesh->m_iBoneID);
    TVector4 vCenter = m_vCenter;
    rMatrix.TransformVector(vCenter);
    TFLOAT fNear;
    TFLOAT fFar;
    if (!TMath::RayVsCircle3D(a_rcOrigin, a_rcDirection, vCenter, m_fRadius, fNear, fFar) || fNear > a_rfDistance)
        return TFALSE;

    TBOOL bFound;
    Ice::Ray oRay;
    oRay.mOrig = a_rcOrigin;
    oRay.mDir = a_rcDirection;
    lbl_801352B4->m_oRayCollider.mClosestHit = TTRUE;
    lbl_801352B4->m_oRayCollider.mCulling = TFALSE;
    lbl_801352B4->m_oRayCollider.mMaxDist = a_rfDistance;
    lbl_801352B4->m_oRayCollider.mStabbedFaces = &lbl_801352B4->m_oFaces;
    bFound = TTRUE;
    lbl_801352B4->m_oRayCollider.Collide(oRay, *m_pTree, &rMatrix, &lbl_801352B4->m_uiRayCache);
    if (!lbl_801352B4->m_oRayCollider.GetContactStatus())
        bFound = TFALSE;
    if (bFound) {
        TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
        TINT iNumHits = lbl_801352B4->m_oFaces.GetNbFaces();
        TFLOAT fBest = a_rfDistance;
        TINT iBest = -1;
        for (TINT i = 0; i < iNumHits; i++) {
            const Opcode::CollisionFace *pFace = &lbl_801352B4->m_oFaces.GetFaces()[i];
            if (pFace->mDistance < fBest) {
                TINT iGroup = pCollision->GetGroup(pFace->mFaceID);
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
                TBOOL bMatch = (rGroup.uiUnk3 & a_uiMask) != 0;
                if (bMatch) {
                    fBest = pFace->mDistance;
                    iBest = pFace->mFaceID;
                }
            }
        }
        if (iBest == -1)
            bFound = TFALSE;
        if (bFound)
            a_rfDistance = fBest;
    }
    return bFound;
}

TBOOL TUnk7F07E208::Unk7F07F25C(TUnk7F081F48 *a_pList, const TVector4 &a_rcSphere, TFLOAT &a_rfDepth, TVector4 &a_rvNormal, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->Unk7F082398(pMesh->m_iBoneID, oMatrix);
    TVector4 vCenter = m_vCenter;
    oMatrix.TransformVector(vCenter);
    if (TVector4::DistanceSq(vCenter, a_rcSphere) > (m_fRadius + a_rcSphere.w) * (m_fRadius + a_rcSphere.w))
        return TFALSE;

    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TVector4 vSphere = a_rcSphere;
    vSphere.w = 1.0f;
    TMatrix44::TransformVector(vCenter, oInverse, vSphere);
    Ice::Sphere oSphere;
    oSphere.mCenter = vCenter;
    oSphere.mRadius = a_rcSphere.w;
    lbl_801352B4->m_oSphereCollider.mFlags &= ~0x13;
    lbl_801352B4->m_oSphereCollider.Collide(lbl_801352B4->m_oSphereCache, oSphere, *m_pTree, TNULL, TNULL);
    if (!lbl_801352B4->m_oSphereCollider.GetContactStatus())
        return TFALSE;

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    TINT iCount = lbl_801352B4->m_oSphereCollider.GetNbTouchedPrimitives();
    const TUINT *pFaces = lbl_801352B4->m_oSphereCollider.GetTouchedPrimitives();
    if (iCount > 100)
        iCount = 100;

    // DEADLOCAL: 16 bytes of the original's frame, before vWorld, that no
    // instruction touches (Nicktoons Unite!'s version has them too). The type and
    // name are guesses, after the two vectors fn_7F080D24 has at this place.
    TVector4 vPlaneNormal;
    TVector4 vWorld;
    TUnk7F07F25CHits oHits;
    TUnk7F07F25CRecord oHit;
    TPlane oPlane;
    for (TINT i = 0; i < iCount; i++) {
        TINT iFace = pFaces[i];
        pCollision->GetTriangle(iFace, oHit.m_apVertices);
        oHit.m_iGroup = pCollision->GetGroup(iFace);
        TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[oHit.m_iGroup];
        if (rGroup.uiUnk3 & a_uiMask) {
            oPlane.Unk7F2948EC(oHit.m_apVertices[0]->AsVector3(), oHit.m_apVertices[1]->AsVector3(), oHit.m_apVertices[2]->AsVector3());
            if (oPlane.GetDistance(vCenter) < -oSphere.mRadius)
                continue;
            oHit.m_vNormal = oPlane.GetNormal();
            if (a_pFunctor) {
                TMatrix44::RotateVector(vWorld, oMatrix, oHit.m_vNormal);
                if (a_pFunctor->PreFilterSpherePoly(vWorld))
                    continue;
            }
            oHit.m_fUnk20 = 1.0f;
            oHits.Push(oHit);
        }
    }

    TINT iHits = 0;
    iCount = oHits.Size();
    TINT iGroup = -1;
    TVector4 vSum = TVector4::VEC_ZERO;
    TFLOAT fDepth = 0.0f;
    TPlane oPlane2;
    for (TINT j = 0; j < iCount; j++) {
        TUnk7F07F25CRecord &rHit = oHits.m_aItems[j];
        oPlane2.Unk7F2948EC(rHit.m_apVertices[0]->AsVector3(), rHit.m_apVertices[1]->AsVector3(), rHit.m_apVertices[2]->AsVector3());
        TFLOAT fDistance = TMath::Abs(oPlane2.GetDistance(vCenter));
        if (fDistance >= oSphere.mRadius)
            continue;
        TVector4 vNormal;
        vNormal.Set(oPlane2.GetNormal());
        fDepth += fDistance;
        iHits++;
        vSum.Add(vNormal);
        iGroup = rHit.m_iGroup;
    }

    if (iHits > 0) {
        TFLOAT fScale = 1.0f / iHits;
        TVector4 vAverage = vSum * fScale;
        a_rvNormal = vAverage;
        a_rfDepth = fDepth * fScale;
        a_rvNormal.Normalise();
        oMatrix.RotateVector(a_rvNormal);
        if (a_pFunctor) {
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
            a_pFunctor->HitGroup(rGroup.strName, rGroup.uiUnk3);
        }
    }
    return iHits > 0;
}

void TUnk7F07E208::Unk7F07F940(TUnk7F081F48 *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUnk7F07B414Hits *a_pHits,
                               TUINT a_uiMask)
{
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    const TMatrix44 &rMatrix = a_pList->Unk7F082468(pMesh->m_iBoneID);
    TBOOL bTurned = TFALSE;
    TBOOL bMoved = rMatrix.GetTranslation().MagnitudeSq() > g_fEpsilon;
    if (rMatrix.m_f11 < 0.99f || rMatrix.m_f22 < 0.99f || rMatrix.m_f33 < 0.99f)
        bTurned = TTRUE;
    TVector4 vCenter;
    TVector4 vHalfSize;
    TMatrix44 oInverse;
    if (bTurned || bMoved)
        oInverse.InvertOrthogonal(rMatrix);
    if (bMoved)
        TMatrix44::TransformVector(vCenter, oInverse, a_rcCenter);
    else
        vCenter = a_rcCenter;
    if (bTurned)
        fn_7F07DE98(vHalfSize, a_rcHalfSize, oInverse);
    else
        vHalfSize = a_rcHalfSize;

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    Opcode::CollisionAABB oBox;
    oBox.mCenter = vCenter;
    oBox.mExtents = vHalfSize;
    lbl_801352B4->m_oBoxCollider.Collide(lbl_801352B4->m_oBoxCache, oBox, *m_pTree);
    if (lbl_801352B4->m_oBoxCollider.GetContactStatus()) {
        TINT iNumFaces = lbl_801352B4->m_oBoxCollider.GetNbTouchedPrimitives();
        const TUINT *pFaces = lbl_801352B4->m_oBoxCollider.GetTouchedPrimitives();
        TINT iNumHits = a_pHits->m_iCount;
        TUnk7F07B414Hits::Item *pItem = &a_pHits->m_aItems[iNumHits];
        for (TINT i = 0; i < iNumFaces; i++) {
            TINT iFace = pFaces[i];
            TINT iGroup = pCollision->GetGroup(iFace);
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
            if (rGroup.uiUnk3 & a_uiMask) {
                pItem->m_uiType = 0;
                pCollision->GetTriangle(iFace, pItem->m_apVertices);
                TMath::TriangleUnscaledNormalCounterClockwise(pItem->m_vCenter, pItem->m_apVertices);
                pItem->m_vCenter.Normalise();
                if (bTurned || bMoved) {
                    TMatrix44::TransformVectorBatched(&pItem->m_vHalfSize, rMatrix, pItem->m_apVertices, 3);
                    TMatrix44::Unk7F16D3AC(pItem->m_vCenter, rMatrix, pItem->m_vCenter);
                    pItem->m_uiUnk4C = 0;
                } else {
                    pItem->m_uiUnk4C = 1;
                }
                pItem++;
                iNumHits++;
            }
        }
        a_pHits->m_iCount = iNumHits;
    }
}

TBOOL TUnk7F07E208::Unk7F07FC6C(TUnk7F081F48 *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    TVector4 vCenter;
    TVector4 vHalfSize;
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->Unk7F082398(pMesh->m_iBoneID, oMatrix);
    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vCenter, oInverse, a_rcCenter);
    if (pMesh->m_iBoneID >= 0)
        fn_7F07DE98(vHalfSize, a_rcHalfSize, oInverse);
    else
        vHalfSize = a_rcHalfSize;

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    Opcode::CollisionAABB oBox;
    oBox.mCenter = vCenter;
    oBox.mExtents = vHalfSize;
    lbl_801352B4->m_oBoxCollider.Collide(lbl_801352B4->m_oBoxCache, oBox, *m_pTree);
    if (lbl_801352B4->m_oBoxCollider.GetContactStatus()) {
        TINT iNumHits = 0;
        TINT iNumFaces = lbl_801352B4->m_oBoxCollider.GetNbTouchedPrimitives();
        const TUINT *pFaces = lbl_801352B4->m_oBoxCollider.GetTouchedPrimitives();
        TVector4 vWorld;
        TUnk7F07F25CRecord oRecord;
        for (TINT i = 0; i < iNumFaces; i++) {
            TINT iFace = pFaces[i];
            pCollision->GetTriangle(iFace, oRecord.m_apVertices);
            TMath::TriangleUnscaledNormalCounterClockwise(oRecord.m_vNormal, oRecord.m_apVertices);
            if (a_pFunctor) {
                TMatrix44::RotateVector(vWorld, oMatrix, oRecord.m_vNormal);
                vWorld.Normalise();
                if (a_pFunctor->PreFilterAABBPoly(vWorld))
                    continue;
            }
            TINT iGroup = pCollision->GetGroup(iFace);
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
            if (rGroup.uiUnk3 & a_uiMask)
                iNumHits++;
        }
        return iNumHits > 0;
    }
    return TFALSE;
}

// How far down the line from a_rcStart to a_rcEnd the point beside a_rcPoint
// is (TFALSE if it isn't on the line).
TBOOL fn_7F07FF74(const TVector4 &a_rcPoint, const TVector4 &a_rcStart, const TVector4 &a_rcEnd, TVector4 &a_rvOut) __asm__("fn_7F07FF74");
TBOOL fn_7F07FF74(const TVector4 &a_rcPoint, const TVector4 &a_rcStart, const TVector4 &a_rcEnd, TVector4 &a_rvOut)
{
    TVector4 vToPoint = a_rcPoint - a_rcStart;
    TVector4 vLine = a_rcEnd - a_rcStart;
    TFLOAT fAlong = TVector4::DotProduct3(vLine, vToPoint);
    if (fAlong < 0.0f)
        return TFALSE;
    TFLOAT fLength = vLine.Magnitude();
    fAlong /= fLength;
    if (fAlong <= fLength) {
        vLine.Divide(fLength);
        TVector4 vOnLine = a_rcStart + vLine * fAlong;
        a_rvOut = vOnLine;
        return TTRUE;
    }
    return TFALSE;
}

// The slope between two points.
TFLOAT fn_7F08014C(const TVector4 &a_rcPoint1, const TVector4 &a_rcPoint2) __asm__("fn_7F08014C");
TFLOAT fn_7F08014C(const TVector4 &a_rcPoint1, const TVector4 &a_rcPoint2)
{
    TFLOAT fHeight = a_rcPoint1.y - a_rcPoint2.y;
    TFLOAT fDistance = TVector4::DistanceXZ(a_rcPoint1, a_rcPoint2);
    if (fDistance >= TMath::Abs(fHeight))
        return fHeight / fDistance;
    else
        return 0.0f;
}

// The box a_rcHalfSize around a_rcCenter moving along a_rcDirection for the
// time a_fTime: the box around all of it.
void fn_7F18F7D0(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection, TFLOAT a_fTime,
                 TVector4 &a_rvOutCenter, TVector4 &a_rvOutHalfSize) __asm__("fn_7F18F7D0");
// That box against a triangle: when it hits it.
TBOOL fn_7F18F30C(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                  const TVector4 *const *a_ppVertices, TFLOAT &a_rfTime) __asm__("fn_7F18F30C");

// How far a box, whose bottom is at a_rcBottom, has to go up to step onto the
// triangle, or -1 when that is more than a_fMaxStep. (y points down.)
void fn_7F0801A0(const TVector4 *const *a_ppVertices, const TVector4 &a_rcBottom, TFLOAT a_fMaxStep, TFLOAT &a_rfStep,
                 const TVector4 &a_rcHalfSize) __asm__("fn_7F0801A0");
void fn_7F0801A0(const TVector4 *const *a_ppVertices, const TVector4 &a_rcBottom, TFLOAT a_fMaxStep, TFLOAT &a_rfStep,
                 const TVector4 &a_rcHalfSize)
{
    TFLOAT fStep = 0.0f;
    TFLOAT fSlope1 = 0.0f;
    TFLOAT fSlope2 = 0.0f;
    TINT iTop = 0;
    TFLOAT fTop = a_ppVertices[0]->y;
    TBOOL bOnEdge1 = TFALSE;
    TBOOL bOnEdge2 = TFALSE;
    if (a_ppVertices[1]->y < fTop) {
        fTop = a_ppVertices[1]->y;
        iTop = 1;
    }
    if (a_ppVertices[2]->y < fTop) {
        fTop = a_ppVertices[2]->y;
        iTop = 2;
    }

    // The places beside the box on the two edges from the top corner.
    TVector4 vEdge1;
    TVector4 vEdge2;
    switch (iTop) {
    case 0:
        bOnEdge1 = fn_7F07FF74(a_rcBottom, *a_ppVertices[0], *a_ppVertices[1], vEdge1);
        bOnEdge2 = fn_7F07FF74(a_rcBottom, *a_ppVertices[0], *a_ppVertices[2], vEdge2);
        if (bOnEdge1)
            fSlope1 = fn_7F08014C(*a_ppVertices[0], *a_ppVertices[1]);
        if (bOnEdge2)
            fSlope2 = fn_7F08014C(*a_ppVertices[0], *a_ppVertices[2]);
        break;
    case 1:
        bOnEdge1 = fn_7F07FF74(a_rcBottom, *a_ppVertices[1], *a_ppVertices[0], vEdge1);
        bOnEdge2 = fn_7F07FF74(a_rcBottom, *a_ppVertices[1], *a_ppVertices[2], vEdge2);
        if (bOnEdge1)
            fSlope1 = fn_7F08014C(*a_ppVertices[1], *a_ppVertices[0]);
        if (bOnEdge2)
            fSlope2 = fn_7F08014C(*a_ppVertices[1], *a_ppVertices[2]);
        break;
    case 2:
        bOnEdge1 = fn_7F07FF74(a_rcBottom, *a_ppVertices[2], *a_ppVertices[0], vEdge1);
        bOnEdge2 = fn_7F07FF74(a_rcBottom, *a_ppVertices[2], *a_ppVertices[1], vEdge2);
        if (bOnEdge1)
            fSlope1 = fn_7F08014C(*a_ppVertices[2], *a_ppVertices[0]);
        if (bOnEdge2)
            fSlope2 = fn_7F08014C(*a_ppVertices[2], *a_ppVertices[1]);
        break;
    }

    if (!bOnEdge1 || !bOnEdge2) {
        a_rfStep = -1.0f;
    } else {
        TFLOAT fLength = a_rcHalfSize.MagnitudeXZ();
        TFLOAT fHeight = vEdge1.y;
        TFLOAT fRise = fLength * fSlope1;
        if (vEdge2.y < fHeight) {
            fRise = fLength * fSlope2;
            fHeight = vEdge2.y;
        }
        if (fHeight < fTop)
            fHeight = fTop;
        fStep = a_rcBottom.y - fHeight;
        if (fStep <= a_fMaxStep && fRise <= a_fMaxStep - fStep) {
            a_rfStep = fStep - fRise + 0.05f;
        } else {
            a_rfStep = -1.0f;
        }
    }
}

TBOOL TUnk7F07E208::Unk7F080414(TUnk7F081F48 *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                                TFLOAT &a_rfTime, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    TBOOL bTurned = TFALSE;
    const TMatrix44 &rMatrix = a_pList->Unk7F082468(pMesh->m_iBoneID);
    TBOOL bMoved = rMatrix.GetTranslation().MagnitudeSq() > g_fEpsilon;
    if (rMatrix.m_f11 < 0.99f || rMatrix.m_f22 < 0.99f || rMatrix.m_f33 < 0.99f)
        bTurned = TTRUE;
    a_rfStep = -1.0f;
    TMatrix44 oInverse;
    TVector4 vCenter;
    TVector4 vHalfSize;
    TVector4 vDirection;
    if (bTurned || bMoved)
        oInverse.InvertOrthogonal(rMatrix);
    if (bTurned)
        TMatrix44::RotateVector(vDirection, oInverse, a_rcDirection);
    else
        vDirection = a_rcDirection;
    if (bMoved)
        TMatrix44::TransformVector(vCenter, oInverse, a_rcCenter);
    else
        vCenter = a_rcCenter;
    if (bTurned)
        fn_7F07DE98(vHalfSize, a_rcHalfSize, oInverse);
    else
        vHalfSize = a_rcHalfSize;

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    Opcode::CollisionAABB oBox;
    TVector4 vSweptCenter;
    TVector4 vSweptHalfSize;
    fn_7F18F7D0(vCenter, vHalfSize, vDirection, a_rfTime, vSweptCenter, vSweptHalfSize);
    oBox.mCenter = vSweptCenter;
    oBox.mExtents = vSweptHalfSize;
    lbl_801352B4->m_oBoxCollider.Collide(lbl_801352B4->m_oBoxCache, oBox, *m_pTree);
    if (lbl_801352B4->m_oBoxCollider.GetContactStatus()) {
        TUnk7F07F25CHits oHits;
        TUnk7F07F25CHits &rHits = oHits;
        TINT iNumFaces = lbl_801352B4->m_oBoxCollider.GetNbTouchedPrimitives();
        const TUINT *pFaces = lbl_801352B4->m_oBoxCollider.GetTouchedPrimitives();
        TVector4 vWorld;
        {
            TUnk7F07F25CRecord aRecords[100];
            TVector4 vSide1;
            TVector4 vSide2;
            for (TINT i = 0; i < iNumFaces; i++) {
                TINT iFace = pFaces[i];
                aRecords[i].m_iGroup = pCollision->GetGroup(iFace);
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[aRecords[i].m_iGroup];
                if (!(rGroup.uiUnk3 & a_uiMask)) {
                    aRecords[i].m_iGroup = -1;
                    continue;
                }
                pCollision->GetTriangle(iFace, aRecords[i].m_apVertices);
                vSide1.Substract(*aRecords[i].m_apVertices[1], *aRecords[i].m_apVertices[0]);
                vSide2.Substract(*aRecords[i].m_apVertices[2], *aRecords[i].m_apVertices[0]);
                aRecords[i].m_vNormal.CrossProduct(vSide1, vSide2);
                aRecords[i].m_vNormal.Normalise();
                aRecords[i].m_fUnk20 = TVector4::DotProduct3(aRecords[i].m_vNormal, vDirection);
            }
            for (TINT j = 0; j < iNumFaces; j++) {
                if (aRecords[j].m_iGroup < 0 || aRecords[j].m_fUnk20 >= 0.0f)
                    continue;
                if (a_pFunctor) {
                    TVector4 avCorners[3];
                    if (bMoved) {
                        TMatrix44::TransformVectorBatched(avCorners, rMatrix, aRecords[j].m_apVertices, 3);
                    } else {
                        avCorners[0] = *aRecords[j].m_apVertices[0];
                        avCorners[1] = *aRecords[j].m_apVertices[1];
                        avCorners[2] = *aRecords[j].m_apVertices[2];
                    }
                    if (bTurned) {
                        TMatrix44::RotateVector(vWorld, rMatrix, aRecords[j].m_vNormal);
                        if (a_pFunctor->PreFilterSweptAABBPoly(vWorld, avCorners))
                            continue;
                    } else {
                        if (a_pFunctor->PreFilterSweptAABBPoly(aRecords[j].m_vNormal, avCorners))
                            continue;
                    }
                }
                rHits.Push(aRecords[j]);
            }
        }

        iNumFaces = rHits.Size();
        if (iNumFaces <= 0)
            return TFALSE;
        TUnk7F07F25CRecord *pBest = TNULL;
        TBOOL bHit = TFALSE;
        for (TINT j = 0; j < iNumFaces; j++) {
            TUnk7F07F25CRecord &rRecord = rHits.m_aItems[j];
            TFLOAT fOldTime = a_rfTime;
            if (fn_7F18F30C(vCenter, vHalfSize, vDirection, rRecord.m_apVertices, a_rfTime) && a_rfTime < fOldTime) {
                bHit = TTRUE;
                pBest = &rRecord;
                if (a_rfTime < 0.0f) {
                    a_rfTime = 0.0f;
                    break;
                }
            }
        }
        if (bHit) {
            if (bTurned)
                TMatrix44::RotateVector(a_rvNormal, rMatrix, pBest->m_vNormal);
            else
                a_rvNormal = pBest->m_vNormal;
            TVector4 vBottom = vCenter;
            vBottom.y += vHalfSize.y;
            if (a_fMaxStep > 0.0f)
                fn_7F0801A0(pBest->m_apVertices, vBottom, a_fMaxStep, a_rfStep, vHalfSize);
            else
                a_rfStep = -1.0f;
            if (a_pFunctor) {
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[pBest->m_iGroup];
                a_pFunctor->HitGroup(rGroup.strName, rGroup.uiUnk3);
                TVector4 avCorners[3];
                if (bMoved) {
                    TMatrix44::TransformVectorBatched(avCorners, rMatrix, pBest->m_apVertices, 3);
                } else {
                    avCorners[0] = *pBest->m_apVertices[0];
                    avCorners[1] = *pBest->m_apVertices[1];
                    avCorners[2] = *pBest->m_apVertices[2];
                }
                a_pFunctor->AABBSweptHitPoly(avCorners, a_rfTime);
            }
            return TTRUE;
        }
    }
    return TFALSE;
}

// A triangle the moving sphere touches: its collision group, its plane, the
// sphere's distance from the plane and its three corners.
struct TUnk7F080D24Record {
    TUnk7F080D24Record() {}
    TUnk7F080D24Record &operator=(const TUnk7F080D24Record &a_rcOther)
    {
        m_iGroup = a_rcOther.m_iGroup;
        m_oPlane = a_rcOther.m_oPlane;
        m_fDistance = a_rcOther.m_fDistance;
        for (TINT i = 0; i < 3; i++)
            m_apVertices[i] = a_rcOther.m_apVertices[i];
        return *this;
    }

    TINT m_iGroup;                                  // 0x0
    TPlane m_oPlane;   // 0x10
    TFLOAT m_fDistance;                             // 0x20
    const TVector4 *m_apVertices[3];                // 0x24
};

// Sorts them by the distance.
struct TUnk7F080D24Sort {
    TINT operator()(const TUnk7F080D24Record &a_rcRecord1, const TUnk7F080D24Record &a_rcRecord2) const
    {
        TFLOAT fDifference = a_rcRecord1.m_fDistance - a_rcRecord2.m_fDistance;
        if (fDifference > 0.0f)
            return 1;
        if (fDifference < 0.0f)
            return -1;
        return 0;
    }
};

typedef T2Vector<TUnk7F080D24Record, 100> TUnk7F080D24Vector;
typedef T2SortedVector<TUnk7F080D24Record, TUnk7F080D24Vector, TUnk7F080D24Sort> TUnk7F080D24Hits;

TBOOL TUnk7F07E208::Unk7F080D24(TUnk7F081F48 *a_pList, const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                                TFLOAT &a_rfTime, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    a_rfStep = -1.0f;
    TVector4 vStart;
    TVector4 vDirection;
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->Unk7F082398(pMesh->m_iBoneID, oMatrix);
    TMatrix44 oInverse = oMatrix;
    TBOOL bHit = TFALSE;
    TINT iGroup = -1;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vStart, oInverse, a_rcCenter);
    TMatrix44::RotateVector(vDirection, oInverse, a_rcDirection);

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    lbl_801352B4->m_oCapsuleCollider.mFlags &= ~3;
    Ice::LSS oCapsule;
    const TVector4 &rcStart = vStart;
    const TVector4 &rcDirection = vDirection;
    oCapsule.mP0 = rcStart;
    oCapsule.mP1 = rcStart + rcDirection * a_rfTime;
    oCapsule.mRadius = a_fRadius;
    lbl_801352B4->m_oCapsuleCollider.Collide(lbl_801352B4->m_oCapsuleCache, oCapsule, *m_pTree, TNULL, TNULL);

    TUnk7F080D24Hits oHits;
    if (lbl_801352B4->m_oCapsuleCollider.GetContactStatus()) {
        TVector4 vNormal(0.0f, 0.0f, 0.0f, 1.0f);
        TVector4 vWorld;
        TVector4 vPlaneNormal;
        TFLOAT fStep = -1.0f;
        TINT iCount = lbl_801352B4->m_oCapsuleCollider.GetNbTouchedPrimitives();
        const TUINT *pFaces = lbl_801352B4->m_oCapsuleCollider.GetTouchedPrimitives();
        if (iCount > 100)
            iCount = 100;

        TUnk7F080D24Record oHit;
        TPlane oPlane;
        for (TINT i = 0; i < iCount; i++) {
            TINT iFace = pFaces[i];
            pCollision->GetTriangle(iFace, oHit.m_apVertices);
            oPlane.Unk7F2948EC(oHit.m_apVertices[0]->AsVector3(), oHit.m_apVertices[1]->AsVector3(), oHit.m_apVertices[2]->AsVector3());
            oHit.m_oPlane = oPlane;
            oHit.m_iGroup = pCollision->GetGroup(iFace);
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[oHit.m_iGroup];
            if (!(rGroup.uiUnk3 & a_uiMask))
                continue;
            if (a_pFunctor) {
                vPlaneNormal = oHit.m_oPlane.m_Normal;
                TMatrix44::RotateVector(vWorld, oMatrix, vPlaneNormal);
                vWorld.Normalise();
                if (a_pFunctor->PreFilterSweptSpherePoly(vWorld))
                    continue;
            }
            if (oHit.m_oPlane.AsVector4().Unk7F299154(rcDirection) >= 0.0f)
                continue;
            oHit.m_fDistance = TVector3::DotProduct(rcStart.AsVector3(), oHit.m_oPlane.m_Normal) - oHit.m_oPlane.m_fDistance;
            oHits.Push(oHit);
        }

        TFLOAT fTime = a_rfTime;
        TFLOAT fNearest = g_fMaxFloat;
        TFLOAT fClosest = fNearest;
        iCount = oHits.Size();
        TFLOAT fBottom = rcStart.y + a_fRadius;
        for (TINT j = 0; j < iCount; j++) {
            TUnk7F080D24Record &rHit = oHits.m_aItems[j];
            TVector4 vFrom;
            vFrom = rcStart;
            TVector4 vHitNormal;
            TVector4 vAlong;
            vAlong = rcDirection;
            vHitNormal = rHit.m_oPlane.m_Normal;
            TFLOAT fOldTime = a_rfTime;
            if (!TMath::SweptSphereVsTriangle(rcStart, a_fRadius, rcDirection, rHit.m_apVertices, fTime, rHit.m_oPlane,
                                              vHitNormal))
                continue;
            a_rfTime = fTime;
            fTime += 1.0f;
            if (fTime > a_rfTime)
                fTime = a_rfTime;
            if (a_rfTime >= fOldTime)
                continue;
            if (fNearest < a_rfTime)
                continue;

            vNormal.Add(vHitNormal);
            TVector4 vPoint = rcStart + rcDirection * a_rfTime;
            TFLOAT fDistance = rHit.m_oPlane.GetDistance(vPoint);
            if (fClosest > fDistance)
                fClosest = fDistance;
            if (fNearest < a_rfTime)
                continue;

            fNearest = a_rfTime;
            bHit = TTRUE;
            iGroup = rHit.m_iGroup;
            if (a_fMaxStep > 0.0f) {
                const TVector4 *pVertex3 = rHit.m_apVertices[2];
                const TVector4 *pVertex2 = rHit.m_apVertices[1];
                TFLOAT fTop = rHit.m_apVertices[0]->y;
                if (fTop > pVertex2->y)
                    fTop = pVertex2->y;
                if (fTop > pVertex3->y)
                    fTop = pVertex3->y;
                TFLOAT fHeight = fBottom - fTop;
                fStep = fHeight > a_fMaxStep ? -1.0f : fHeight;
            }
        }

        if (bHit) {
            a_rvNormal = vNormal;
            a_rvNormal.Normalise();
            TMatrix44::RotateVector(a_rvNormal, oMatrix, a_rvNormal);
            a_rfStep = fStep;
            if (a_pFunctor) {
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
                a_pFunctor->HitGroup(rGroup.strName, rGroup.uiUnk3);
            }
        }
    }
    return bHit;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped2() TSTRIPPED;
static TFLOAT UnkStripped2()
{
    return 0.0f;
}

TModelCollisionData *TUnk7F07E208::Unk7F081608()
{
    return &m_pModel->m_pCollisionMeshes[m_iMesh];
}

TVector4 TUnk7F07E208::Unk7F081620(TUnk7F081F48 *a_pList)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->Unk7F082398(pMesh->m_iBoneID, oMatrix);
    const Opcode::CollisionAABB &rBox = m_pTree->GetRootBox();
    TVector4 vCenter(rBox.mCenter.x, rBox.mCenter.y, rBox.mCenter.z);
    TMatrix44::TransformVector(vCenter, oMatrix, vCenter);
    return vCenter;
}

TVector4 TUnk7F07E208::Unk7F0816D4(TUnk7F081F48 *a_pList)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->Unk7F082398(pMesh->m_iBoneID, oMatrix);
    const Opcode::CollisionAABB &rBox = m_pTree->GetRootBox();
    TVector4 vHalfSize(rBox.mExtents.x, rBox.mExtents.y, rBox.mExtents.z);
    TVector4 vTurned;
    fn_7F07DE98(vTurned, vHalfSize, oMatrix);
    return vTurned;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped3() TSTRIPPED;
static TFLOAT UnkStripped3()
{
    return -1.0f;
}

TUnk7F081788::TUnk7F081788() : m_pModel(TNULL), m_iNumMeshes(0), m_iFirstMesh(0)
{
}

TUnk7F081788::~TUnk7F081788()
{
    TINT iCount = Size();
    for (TINT i = 0; i < iCount; i++)
        delete m_aItems[i];
    Clear();
}

TBOOL TUnk7F081788::Unk7F08184C(TModel *a_pModel)
{
    m_pModel = a_pModel;
    TBOOL bResult = TTRUE;
    TINT iCount = a_pModel->m_iNumCollisionMeshes;
    for (TINT i = 0; i < iCount; i++) {
        TUnk7F07E208 *pMesh = new TUnk7F07E208();
        TBOOL bLoaded = pMesh->Unk7F07E4F0(i, a_pModel);
        bResult = (bResult != 0) & (bLoaded != 0);
        PushBack(pMesh);
    }
    if (iCount > 1) {
        m_iNumMeshes = iCount;
        m_iFirstMesh = 0;
    } else {
        m_iNumMeshes = 1;
        m_iFirstMesh = 0;
    }
    return bResult;
}

