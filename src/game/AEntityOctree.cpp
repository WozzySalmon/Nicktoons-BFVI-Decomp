// Unit 0x7F0C7868-0x7F0C8D90: the octree that finds the entities in view
// (include/game/AEntityOctree.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/AEntityOctree.h"
#include "game/ACameraManager.h"
#include "toshi/TMath.h"
#include "toshi/TRenderContext.h"
#include "toshi/TSphere.h"

AEntityOctree::AEntityOctree()
    : m_bReady(TFALSE), m_iMinSize(2)
{
    for (TINT i = 0; i < MAX_NODES; i++)
        m_oFreeCubes.PushBack(&m_aCubes[i]);
    for (TINT i = 0; i < MAX_ENTITIES; i++)
        m_oFreeItems.PushBack(&m_aItems[i]);
}

AEntityOctree::~AEntityOctree()
{
    for (TINT i = 0; i < MAX_NODES; i++)
        m_aCubes[i].m_oItems.RemoveAll();
    m_oRoot.m_oItems.RemoveAll();
    m_oFreeCubes.RemoveAll();
    m_oFreeItems.RemoveAll();
}

void AEntityOctree::Init(T2DList<ABaseEntity> &a_rEntities)
{
    TFLOAT fMinX = 0.0f, fMaxX = 0.0f;
    TFLOAT fMinY = 0.0f, fMaxY = 0.0f;
    TFLOAT fMinZ = 0.0f, fMaxZ = 0.0f;
    TINT iCount = a_rEntities.Size();
    if (iCount > 0) {
        ABaseEntity *pFirst = a_rEntities.Begin();
        TVector4 vPosition = pFirst->GetBasePosition();
        const TVector4 &rHalfSize = pFirst->GetHalfSize();
        fMinX = vPosition.x - rHalfSize.x;
        fMaxX = vPosition.x + rHalfSize.x;
        fMinY = vPosition.y - rHalfSize.y;
        fMaxY = vPosition.y + rHalfSize.y;
        fMinZ = vPosition.z - rHalfSize.z;
        fMaxZ = vPosition.z + rHalfSize.z;
        T2DList<ABaseEntity>::Iterator it = a_rEntities.Begin();
        T2DList<ABaseEntity>::Iterator itEnd = a_rEntities.End();
        for (; it != itEnd; ++it) {
            if (it->IsFlagged(AEntityFlags::FLAG_NotInOctree))
                continue;
            vPosition = it->GetBasePosition();
            if (vPosition.x - it->GetHalfSize().x < fMinX)
                fMinX = vPosition.x - it->GetHalfSize().x;
            if (vPosition.x + it->GetHalfSize().x > fMaxX)
                fMaxX = vPosition.x + it->GetHalfSize().x;
            if (vPosition.y - it->GetHalfSize().y < fMinY)
                fMinY = vPosition.y - it->GetHalfSize().y;
            if (vPosition.y + it->GetHalfSize().y > fMaxY)
                fMaxY = vPosition.y + it->GetHalfSize().y;
            if (vPosition.z - it->GetHalfSize().z < fMinZ)
                fMinZ = vPosition.z - it->GetHalfSize().z;
            if (vPosition.z + it->GetHalfSize().z > fMaxZ)
                fMaxZ = vPosition.z + it->GetHalfSize().z;
        }
    }

    // The size is a power of 2.
    TINT iSizeX = 1;
    while (iSizeX < fMaxX - fMinX)
        iSizeX <<= 1;
    TINT iSizeY = 1;
    while (iSizeY < fMaxY - fMinY)
        iSizeY <<= 1;
    TINT iSizeZ = 1;
    while (iSizeZ < fMaxZ - fMinZ)
        iSizeZ <<= 1;
    m_oRoot.m_iSize = iSizeY < iSizeX ? iSizeX : iSizeY;
    m_oRoot.m_iSize = m_oRoot.m_iSize < iSizeZ ? iSizeZ : m_oRoot.m_iSize;
    m_iMinSize = m_oRoot.m_iSize >> 10;
    if (m_iMinSize < 2)
        m_iMinSize = 2;
    m_oRoot.m_vCentre.x = (fMaxX + fMinX) * 0.5f;
    m_oRoot.m_vCentre.y = (fMaxY + fMinY) * 0.5f;
    m_oRoot.m_vCentre.z = (fMaxZ + fMinZ) * 0.5f;
    m_bReady = TTRUE;
}

void AEntityOctree::Insert(ABaseEntity *a_pEntity)
{
    if (!a_pEntity->IsFlagged(AEntityFlags::FLAG_NotInOctree))
        Insert(a_pEntity, &m_oRoot);
}

void AEntityOctree::Remove(ABaseEntity *a_pEntity)
{
    if (a_pEntity->IsFlagged(AEntityFlags::FLAG_NotInOctree))
        return;
    Cube *pCube = a_pEntity->m_pOctreeCube;
    RemoveItem(a_pEntity, pCube);
    while (pCube->m_oItems.Size() == 0) {
        if (pCube->HasChildren())
            break;
        if (!pCube->m_pParent)
            break;
        for (TINT i = 0; i < 8; i++) {
            if (pCube == pCube->m_pParent->m_apChildren[i]) {
                pCube->m_pParent->m_apChildren[i] = TNULL;
                break;
            }
        }
        Cube *pEmpty = pCube;
        pCube = pCube->m_pParent;
        pEmpty->Reset();
        m_oFreeCubes.InsertAfter(pEmpty);
    }
}

void AEntityOctree::Cull()
{
    const TPlane *pPlanes = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->m_aViewPlanes;
    Cull(&m_oRoot, 0x3F, pPlanes);
}

void AEntityOctree::Update(ABaseEntity *a_pEntity)
{
    if (a_pEntity->IsFlagged(AEntityFlags::FLAG_NotInOctree))
        return;
    Cube *pCube = a_pEntity->m_pOctreeCube;
    if (Contains(a_pEntity, pCube) == TTRUE) {
        TINT iIndex = GetChildIndex(a_pEntity, pCube);
        if (iIndex >= 0) {
            Cube *pChild = GetChild(pCube, iIndex);
            if (pChild) {
                RemoveItem(a_pEntity, pCube);
                Insert(a_pEntity, pChild);
            }
        }
    } else {
        RemoveItem(a_pEntity, pCube);
        while (pCube->m_oItems.Size() == 0) {
            if (pCube->HasChildren() || !pCube->m_pParent || Contains(a_pEntity, pCube))
                break;
            for (TINT i = 0; i < 8; i++) {
                if (pCube == pCube->m_pParent->m_apChildren[i])
                    pCube->m_pParent->m_apChildren[i] = TNULL;
            }
            Cube *pEmpty = pCube;
            pCube = pCube->m_pParent;
            pEmpty->Reset();
            m_oFreeCubes.InsertAfter(pEmpty);
        }
        while (pCube->m_pParent && !Contains(a_pEntity, pCube))
            pCube = pCube->m_pParent;
        Insert(a_pEntity, pCube);
    }
}

void AEntityOctree::DebugDraw()
{
    DebugDraw(&m_oRoot, 0);
}

TINT AEntityOctree::GetChildIndex(ABaseEntity *a_pEntity, Cube *a_pCube)
{
    if (a_pCube->m_iSize != m_iMinSize) {
        TVector4 vPosition = a_pEntity->GetBasePosition();
        TVector4 vHalfSize = a_pEntity->GetHalfSize();
        TFLOAT fMinX = vPosition.x - vHalfSize.x;
        TFLOAT fMaxX = vPosition.x + vHalfSize.x;
        TFLOAT fMinY = vPosition.y - vHalfSize.y;
        TFLOAT fMaxY = vPosition.y + vHalfSize.y;
        TFLOAT fMinZ = vPosition.z - vHalfSize.z;
        TFLOAT fMaxZ = vPosition.z + vHalfSize.z;
        if (fMaxX < a_pCube->m_vCentre.x) {
            if (fMaxY < a_pCube->m_vCentre.y) {
                if (fMaxZ < a_pCube->m_vCentre.z)
                    return 4;
                if (fMinZ > a_pCube->m_vCentre.z)
                    return 6;
            } else if (fMinY > a_pCube->m_vCentre.y) {
                if (fMaxZ < a_pCube->m_vCentre.z)
                    return 0;
                if (fMinZ > a_pCube->m_vCentre.z)
                    return 2;
            }
        } else if (fMinX > a_pCube->m_vCentre.x) {
            if (fMaxY < a_pCube->m_vCentre.y) {
                if (fMaxZ < a_pCube->m_vCentre.z)
                    return 5;
                if (fMinZ > a_pCube->m_vCentre.z)
                    return 7;
            } else if (fMinY > a_pCube->m_vCentre.y) {
                if (fMaxZ < a_pCube->m_vCentre.z)
                    return 1;
                if (fMinZ > a_pCube->m_vCentre.z)
                    return 3;
            }
        }
    }
    return -1;
}

inline void AEntityOctree::AddItem(ABaseEntity *a_pEntity, Cube *a_pCube)
{
    Item *pItem = m_oFreeItems.PopFront();
    a_pEntity->m_pOctreeCube = a_pCube;
    pItem->m_pEntity = a_pEntity;
    a_pCube->m_oItems.PushBack(pItem);
}

void AEntityOctree::Insert(ABaseEntity *a_pEntity, Cube *a_pCube)
{
    Cube *pChild = GetChild(a_pCube, GetChildIndex(a_pEntity, a_pCube));
    if (pChild) {
        if (pChild->m_iSize > m_iMinSize)
            Insert(a_pEntity, pChild);
        else
            AddItem(a_pEntity, pChild);
    } else {
        AddItem(a_pEntity, a_pCube);
    }
}

void AEntityOctree::Cull(Cube *a_pCube, TINT a_iClipFlags, const TPlane *a_pPlanes)
{
    if (a_iClipFlags) {
        TFLOAT fHalfSize = a_pCube->m_iSize >> 1;
        a_iClipFlags = TRenderContext::CullAABoxToFrustum(a_pCube->m_vCentre, TVector4(fHalfSize, fHalfSize, fHalfSize), a_pPlanes, a_iClipFlags, -1);
        if (a_iClipFlags < 0)
            return;
    }
    if (!a_pCube->m_oItems.IsEmpty()) {
        T2DList<Item>::Iterator it = a_pCube->m_oItems.Begin();
        T2DList<Item>::Iterator itEnd = a_pCube->m_oItems.End();
        for (; it != itEnd; ++it) {
            ABaseEntity *pEntity = it->m_pEntity;
            TSphere oSphere(pEntity->GetBasePosition().AsVector3(), pEntity->m_fEntityRadius);
            if (a_iClipFlags == 0 || TRenderContext::CullSphereToFrustumSimple(oSphere, a_pPlanes, a_iClipFlags) == TTRUE) {
                pEntity->SetLOD(AEntityFlags::LOD_High);
            }
        }
    }
    for (TINT i = 0; i < 8; i++) {
        if (a_pCube->m_apChildren[i])
            Cull(a_pCube->m_apChildren[i], a_iClipFlags, a_pPlanes);
    }
}

AEntityOctree::Cube *AEntityOctree::GetChild(Cube *a_pCube, TINT a_iIndex)
{
    if (a_iIndex < 0)
        return TNULL;
    Cube *pChild = a_pCube->m_apChildren[a_iIndex];
    if (!pChild) {
        pChild = m_oFreeCubes.PopFront();
        if (pChild) {
            a_pCube->m_apChildren[a_iIndex] = pChild;
            pChild->m_pParent = a_pCube;
            pChild->m_iSize = a_pCube->m_iSize >> 1;
            if (a_iIndex == 4 || a_iIndex == 6 || a_iIndex == 5 || a_iIndex == 7)
                pChild->m_vCentre.y = a_pCube->m_vCentre.y - (pChild->m_iSize >> 1);
            else
                pChild->m_vCentre.y = a_pCube->m_vCentre.y + (pChild->m_iSize >> 1);
            if (a_iIndex == 2 || a_iIndex == 6 || a_iIndex == 0 || a_iIndex == 4)
                pChild->m_vCentre.x = a_pCube->m_vCentre.x - (pChild->m_iSize >> 1);
            else
                pChild->m_vCentre.x = a_pCube->m_vCentre.x + (pChild->m_iSize >> 1);
            if (a_iIndex == 0 || a_iIndex == 4 || a_iIndex == 1 || a_iIndex == 5)
                pChild->m_vCentre.z = a_pCube->m_vCentre.z - (pChild->m_iSize >> 1);
            else
                pChild->m_vCentre.z = a_pCube->m_vCentre.z + (pChild->m_iSize >> 1);
        }
    }
    return pChild;
}

void AEntityOctree::RemoveItem(ABaseEntity *a_pEntity, Cube *a_pCube)
{
    T2DList<Item>::Iterator it = a_pCube->m_oItems.Begin();
    T2DList<Item>::Iterator itEnd = a_pCube->m_oItems.End();
    for (; it != itEnd; ++it) {
        if (it->m_pEntity == a_pEntity) {
            Item *pItem = it;
            a_pEntity->m_pOctreeCube = TNULL;
            pItem->Remove();
            pItem->m_pEntity = TNULL;
            m_oFreeItems.InsertAfter(pItem);
            break;
        }
    }
}

void AEntityOctree::DebugDraw(Cube *a_pCube, TINT a_iDepth)
{
}

// Inline, but defined after its uses: the compiler writes it out at the end of
// the unit.
inline TBOOL AEntityOctree::Contains(ABaseEntity *a_pEntity, Cube *a_pCube)
{
    TVector4 vPosition = a_pEntity->GetBasePosition();
    TVector4 vHalfSize = a_pEntity->GetHalfSize();
    TFLOAT fHalf = a_pCube->m_iSize >> 1;
    TFLOAT fMinX = vPosition.x - vHalfSize.x;
    TFLOAT fMaxX = vPosition.x + vHalfSize.x;
    TFLOAT fMinY = vPosition.y - vHalfSize.y;
    TFLOAT fMaxY = vPosition.y + vHalfSize.y;
    TFLOAT fMinZ = vPosition.z - vHalfSize.z;
    TFLOAT fMaxZ = vPosition.z + vHalfSize.z;
    return fMinX > a_pCube->m_vCentre.x - fHalf && fMaxX < a_pCube->m_vCentre.x + fHalf &&
           fMinY > a_pCube->m_vCentre.y - fHalf && fMaxY < a_pCube->m_vCentre.y + fHalf &&
           fMinZ > a_pCube->m_vCentre.z - fHalf && fMaxZ < a_pCube->m_vCentre.z + fHalf;
}
