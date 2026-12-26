// Unit 0x7F0C6820-0x7F0C72B0: the grid that finds the entities near a point
// (include/game/AEntityHash.h).
#include <new>

#pragma implementation "AEntityHash.h"

#include "toshi/TMemory.h"
#include "game/GameWorld.h"
#include "game/ABaseEntity.h"
#include "game/AEntityHash.h"
#include "toshi/T2GUI.h"
#include "toshi/T2GUIRenderer.h"
#include "toshi/TFile.h"

AEntityHash *AEntityHash::ms_pSingleton = TNULL;
TUINT AEntityHash::sm_uiSearch = 1;

AEntityHash::AEntityHash()
    : m_pSystem(TNULL), m_fMaxX(0.0f), m_fMaxZ(0.0f), m_iCellsX(0), m_iCellsZ(0), m_fOffsetX(0.0f), m_fOffsetZ(0.0f)
{
    for (TINT i = 0; i < MAX_ITEMS; i++)
        m_aItems[i].InsertAfter(&m_oFree);
}

AEntityHash::~AEntityHash()
{
}

void AEntityHash::Remove(ABaseEntity *a_pEntity)
{
    AEntityHashRef *pItem = a_pEntity->m_pGridItems;
    while (pItem) {
        AEntityHashRef *pOld = pItem;
        pItem->Remove();
        pItem = pItem->m_pNextOfEntity;
        pOld->InsertAfter(&m_oFree);
        a_pEntity->m_pGridItems = TNULL;
    }
}

void AEntityHash::Init(AEntityFactory *a_pSystem, TFLOAT a_fMinX, TFLOAT a_fMinZ, TFLOAT a_fMaxX, TFLOAT a_fMaxZ,
                               TINT a_iCellsX, TINT a_iCellsZ)
{
    m_pSystem = a_pSystem;
    m_fMaxX = a_fMaxX;
    m_fMaxZ = a_fMaxZ;
    m_iCellsX = a_iCellsX;
    m_iCellsZ = a_iCellsZ;
    m_fCellX = (a_fMaxX - a_fMinX) / a_iCellsX;
    m_fCellZ = (a_fMaxZ - a_fMinZ) / a_iCellsZ;
    m_fInvCellX = 1.0f / m_fCellX;
    m_fInvCellZ = 1.0f / m_fCellZ;
    if (a_fMinX < 0.0f)
        m_fOffsetX = -a_fMinX;
    if (a_fMinZ < 0.0f)
        m_fOffsetZ = -a_fMinZ;
}

static inline TINT RoundDown(TFLOAT a_fValue)
{
    if (a_fValue < 0.0f)
        return (TINT)(a_fValue - 1.0f);
    return (TINT)a_fValue;
}

AEntityHashRef *AEntityHash::Add(ABaseEntity *a_pEntity, TINT a_iUnused)
{
    Remove(a_pEntity);
    TVector4 vPosition;
    vPosition = a_pEntity->GetBasePosition();
    TFLOAT fRadius = a_pEntity->m_fEntityRadius;
    TFLOAT fMinX = vPosition.x - fRadius;
    TFLOAT fMaxX = vPosition.x + fRadius;
    TFLOAT fMinZ = vPosition.z - fRadius;
    TFLOAT fMaxZ = vPosition.z + fRadius;
    fMinX += m_fOffsetX;
    fMaxX += m_fOffsetX;
    fMinZ += m_fOffsetZ;
    fMaxZ += m_fOffsetZ;
    TINT iMinX = RoundDown(fMinX * m_fInvCellX);
    TINT iMaxX = RoundDown(fMaxX * m_fInvCellX) + 1;
    TINT iMinZ = RoundDown(fMinZ * m_fInvCellZ);
    TINT iMaxZ = RoundDown(fMaxZ * m_fInvCellZ) + 1;
    AEntityHashRef *pFirst = TNULL;
    TBOOL bOther = a_pEntity->IsFlagged(AEntityFlags::FLAG_Pickup);
    for (TINT z = iMinZ; z < iMaxZ; z++) {
        for (TINT x = iMinX; x < iMaxX; x++) {
            AEntityHashBucket *pCell = GetCell(x, z);
            TBOOL bFound = TFALSE;
            for (AEntityHashRef *pItem = pFirst; pItem; pItem = pItem->m_pNextOfEntity) {
                if (pItem->m_pCell == pCell) {
                    bFound = TTRUE;
                    break;
                }
            }
            if (bFound)
                continue;
            AEntityHashRef *pList = bOther ? &pCell->m_oOthers : &pCell->m_oEntities;
            AEntityHashRef *pItem = m_oFree.m_pNext;
            pItem->Remove();
            pItem->InsertAfter(pList);
            pItem->m_pNextOfEntity = pFirst;
            pItem->m_pCell = pCell;
            pItem->m_pEntity = a_pEntity;
            pFirst = pItem;
        }
    }
    a_pEntity->m_pGridItems = pFirst;
    return pFirst;
}

AEntityHashResult *AEntityHash::Query(const TVector4 &a_rcPosition, TFLOAT a_fRadius, TUINT32 *a_puiCount,
                                              AEntityHashFilter *a_pFilter, TBOOL a_bHeight, TUINT32 a_uiMax, TINT a_iUnused,
                                              TBOOL a_bSkipOthers)
{
    // DEADLOCAL: 16 bytes at 0x8 of the frame that nothing touches. The type and
    // the name are guesses (Add has such a local, for the same steps).
    TVector4 vPosition;
    NextTimeStamp();
    *a_puiCount = 0;
    TFLOAT fMinX = a_rcPosition.x - a_fRadius;
    TFLOAT fMaxX = a_rcPosition.x + a_fRadius;
    TFLOAT fMinZ = a_rcPosition.z - a_fRadius;
    TFLOAT fMaxZ = a_rcPosition.z + a_fRadius;
    fMinX += m_fOffsetX;
    fMaxX += m_fOffsetX;
    fMinZ += m_fOffsetZ;
    fMaxZ += m_fOffsetZ;
    TINT iMinX = RoundDown(fMinX * m_fInvCellX);
    TINT iMaxX = RoundDown(fMaxX * m_fInvCellX) + 1;
    TINT iMinZ = RoundDown(fMinZ * m_fInvCellZ);
    TINT iMaxZ = RoundDown(fMaxZ * m_fInvCellZ) + 1;
    for (TINT z = iMinZ; z < iMaxZ; z++) {
        for (TINT x = iMinX; x < iMaxX; x++) {
            AEntityHashBucket *pCell = GetCell(x, z);
            if (pCell->m_uiSearch == sm_uiSearch)
                continue;
            pCell->m_uiSearch = sm_uiSearch;
            if (!a_bSkipOthers && pCell->m_oOthers.IsLinked()) {
                if (!QueryList(&pCell->m_oOthers, a_rcPosition, a_fRadius, a_puiCount, a_uiMax, a_bHeight, a_pFilter))
                    return m_aResults;
            }
            if (pCell->m_oEntities.IsLinked()) {
                if (!QueryList(&pCell->m_oEntities, a_rcPosition, a_fRadius, a_puiCount, a_uiMax, a_bHeight, a_pFilter))
                    return m_aResults;
            }
        }
    }
    return m_aResults;
}

TBOOL AEntityHash::QueryList(AEntityHashRef *a_pList, const TVector4 &a_rcPosition, TFLOAT a_fRadius, TUINT32 *a_puiCount,
                                TUINT32 a_uiMax, TBOOL a_bHeight, AEntityHashFilter *a_pFilter)
{
    for (AEntityHashRef *pItem = a_pList->m_pNext; pItem != a_pList; pItem = pItem->m_pNext) {
        ABaseEntity *pEntity = pItem->m_pEntity;
        if (sm_uiSearch == pEntity->m_uiSearch)
            continue;
        pEntity->m_uiSearch = sm_uiSearch;
        if (a_pFilter && !a_pFilter->Accept(pEntity))
            continue;
        TVector4 vOffset;
        vOffset = pEntity->GetBasePosition();
        TFLOAT fRadius = pEntity->m_fEntityRadius;
        vOffset -= a_rcPosition;
        TFLOAT fDistanceSq;
        if (!a_bHeight)
            fDistanceSq = vOffset.x * vOffset.x + vOffset.z * vOffset.z;
        else
            fDistanceSq = vOffset.x * vOffset.x + vOffset.y * vOffset.y + vOffset.z * vOffset.z;
        TFLOAT fReach = a_fRadius + fRadius;
        TFLOAT fReachSq = fReach * fReach;
        if (fDistanceSq < fReachSq) {
            m_aResults[*a_puiCount].m_fDistance = fReachSq - fRadius * fRadius;
            m_aResults[(*a_puiCount)++].m_pEntity = pEntity;
            if (*a_puiCount == a_uiMax)
                return TFALSE;
        }
    }
    return TTRUE;
}

TUINT AEntityHash::NextTimeStamp()
{
    TUINT uiOld = sm_uiSearch++;
    if (uiOld > sm_uiSearch) {
        // The number has started from 0 again.
        sm_uiSearch = 1;
        if (m_pSystem)
            m_pSystem->SetAllUnitTimeStamps(0);
    }
    return sm_uiSearch;
}

void AEntityHash::DumpBucketCounts(const TCHAR *a_szFileName)
{
    TFile *pFile = TFile::Create(TString8(a_szFileName, TNULL), TFILEMODE_CREATENEW);
    if (pFile) {
        for (TINT i = 0; i < NUM_CELLS; i++) {
            AEntityHashBucket &rCell = m_aCells[i];
            TINT iNumEntities = 0;
            for (AEntityHashRef *pItem = rCell.m_oEntities.m_pNext; pItem != &rCell.m_oEntities; pItem = pItem->m_pNext)
                iNumEntities++;
            TINT iNumOthers = 0;
            for (AEntityHashRef *pItem = rCell.m_oOthers.m_pNext; pItem != &rCell.m_oOthers; pItem = pItem->m_pNext)
                iNumOthers++;
            pFile->CPrintf("%i,%i,%i\n", iNumOthers + iNumEntities, iNumEntities, iNumOthers);
        }
        pFile->Destroy();
    }
}

void AEntityHash::DebugRenderBucketCounts()
{
    T2GUIRenderer *pRenderer = g_pGUI->GetRenderer();
    TINT iX = -256;
    for (TINT i = 0; i < NUM_CELLS; i++) {
        AEntityHashBucket &rCell = m_aCells[i];
        TINT iNumEntities = 0;
        for (AEntityHashRef *pItem = rCell.m_oEntities.m_pNext; pItem != &rCell.m_oEntities; pItem = pItem->m_pNext)
            iNumEntities++;
        TINT iNumOthers = 0;
        for (AEntityHashRef *pItem = rCell.m_oOthers.m_pNext; pItem != &rCell.m_oOthers; pItem = pItem->m_pNext)
            iNumOthers++;
        pRenderer->SetColour(0x7FFFFFFF);
        pRenderer->RenderLine(iX, -100.0f, iX, -100.0f - (iNumOthers + iNumEntities));
        pRenderer->SetColour(0x7FFF0000);
        pRenderer->RenderLine(iX, 0.0f, iX, -iNumEntities);
        pRenderer->SetColour(0x7F00FF00);
        pRenderer->RenderLine(iX, 100.0f, iX, 100.0f - iNumOthers);
        iX++;
    }
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}

TBOOL AHasModelFilter::Accept(ABaseEntity *a_pEntity)
{
    if (a_pEntity->IsFlagged(AEntityFlags::FLAG_HasModel))
        return TTRUE;
    return TFALSE;
}

TBOOL AAllButOneFilter::Accept(ABaseEntity *a_pEntity)
{
    return m_pIgnore != a_pEntity;
}
