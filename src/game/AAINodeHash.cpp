// Unit 0x7F152690-0x7F152F7C: AAINodeHash, as in OpenToshi.
#include <new>
#include "toshi/TMemory.h"
#include "game/AAINode.h"
#include "toshi/TMath.h"

AAINodeHash *TSingleton<AAINodeHash>::ms_pSingleton = TNULL;

inline TSingleton<AAINodeHash>::TSingleton()
{
    ms_pSingleton = static_cast<AAINodeHash *>(this);
}

inline TSingleton<AAINodeHash>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

AAINodeHash::AAINodeHash(TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX, TFLOAT a_fMaxY, TUINT a_uiDivX, TUINT a_uiDivY)
{
    m_uiDivX = a_uiDivX;
    m_fOffsetX = 0.0f;
    m_fOffsetY = 0.0f;
    m_uiDivY = a_uiDivY;

    if (a_fMinX < 0.0f)
        m_fOffsetX = -a_fMinX;

    if (a_fMinY < 0.0f)
        m_fOffsetY = -a_fMinY;

    TFLOAT fRangeX = a_fMaxX - a_fMinX;
    TFLOAT fRangeY = a_fMaxY - a_fMinY;

    m_fInvCellSizeX = 1.0f / (fRangeX / TFLOAT(m_uiDivX));
    m_fInvCellSizeY = 1.0f / (fRangeY / TFLOAT(m_uiDivY));

    AddFreeRefs();
}

AAINodeHash::~AAINodeHash()
{
    for (TUINT x = 0; x < BUCKETS_DIV; x++) {
        for (TUINT y = 0; y < BUCKETS_DIV; y++)
            m_aBuckets[x][y].DeleteAll();
    }

    m_oFreeRefs.DeleteAll();
}

void AAINodeHash::Hash(AAINode *a_pNode)
{
    TVector4 vPosition = a_pNode->m_vPosition;
    // Each coordinate is loaded into its variable and then offset: the
    // original keeps the loaded z and fYL in one register (f10).
    TFLOAT fXL = vPosition.x;
    fXL += m_fOffsetX;
    TFLOAT fYL = vPosition.z;
    fYL += m_fOffsetY;
    TINT iX = GetX(fXL);
    TINT iY = GetY(fYL);

    if (m_oFreeRefs.IsEmpty())
        AddFreeRefs();

    HashRef *pRef = static_cast<HashRef *>(m_oFreeRefs.PopBack());
    pRef->m_pNode = a_pNode;
    m_aBuckets[iX & (BUCKETS_DIV - 1)][iY & (BUCKETS_DIV - 1)].PushBack(pRef);
}

void AAINodeHash::Release(AAINode *a_pNode)
{
    HashBucket *pBucket = GetBucket(a_pNode->m_vPosition.x, a_pNode->m_vPosition.z);

    for (HashBucket::Iterator it = pBucket->Begin(), end = pBucket->End(); it != end; it++) {
        if (it->m_pNode == a_pNode) {
            pBucket->Erase(it);
            m_oFreeRefs.PushBack(it);
            return;
        }
    }
}

AAINodeHash::HashBucket *AAINodeHash::GetBucket(TFLOAT a_fX, TFLOAT a_fY)
{
    TFLOAT fXL = a_fX + m_fOffsetX;
    TFLOAT fYL = a_fY + m_fOffsetY;
    return &GetBucket(GetX(fXL), GetY(fYL));
}

AAINodeHash::NodeRef *AAINodeHash::VicinityHashCompare(const TVector4 &a_rcPosition, TFLOAT a_fRange, TUINT &a_ruiNumNodes,
                                                       TUINT a_uiMaxNodes, TUINT8 a_uiNodeMaskFlags)
{
    a_ruiNumNodes = 0;

    TFLOAT fXL = (a_rcPosition.x - a_fRange) + m_fOffsetX;
    TFLOAT fXU = (a_rcPosition.x + a_fRange) + m_fOffsetX;
    TFLOAT fYL = (a_rcPosition.z - a_fRange) + m_fOffsetY;
    TFLOAT fYU = (a_rcPosition.z + a_fRange) + m_fOffsetY;

    fXL = TMath::Max(fXL, 0.0f);
    fXU = TMath::Max(fXU, 0.0f);
    fYL = TMath::Max(fYL, 0.0f);
    fYU = TMath::Max(fYU, 0.0f);

    TUINT iXL = GetX(fXL);
    TUINT iXU = GetX(fXU) + 1;
    TUINT iYL = GetY(fYL);
    TUINT iYU = GetY(fYU) + 1;

    // The upper bounds are clamped to the last cell, which is never searched.
    iYU = TMath::Min(iYU, m_uiDivY - 1);
    iXU = TMath::Min(iXU, m_uiDivX - 1);
    iYL = TMath::Min(iYL, m_uiDivY - 1);
    iXL = TMath::Min(iXL, m_uiDivX - 1);

    TFLOAT fRangeSq = a_fRange * a_fRange;
    HashBucket::Iterator it, end;

    for (TUINT iY = iYL; iY < iYU; iY++) {
        for (TUINT iX = iXL; iX < iXU; iX++) {
            HashBucket &rBucket = GetBucket(TINT(iX), TINT(iY));
            for (it = rBucket.Begin(), end = rBucket.End(); it != end; it++) {
                AAINode *pNode = it->m_pNode;

                if (pNode->m_uiFlags & a_uiNodeMaskFlags) {
                    TFLOAT fDistSq = TVector4::DistanceSq(pNode->m_vPosition, a_rcPosition);
                    if (fDistSq > fRangeSq)
                        continue;

                    m_aResults[a_ruiNumNodes].m_pNode = it->m_pNode;
                    m_aResults[a_ruiNumNodes].m_fDistSq = fDistSq;
                    a_ruiNumNodes++;

                    if (a_ruiNumNodes >= a_uiMaxNodes)
                        return m_aResults;
                }
            }
        }
    }

    return m_aResults;
}

TFLOAT AAINodeHash::UnkStripped(TINT a_iValue)
{
    return (TFLOAT)a_iValue;
}
