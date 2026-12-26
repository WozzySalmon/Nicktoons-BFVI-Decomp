// Unit 0x7F17367C-0x7F1739E0: T2GenericDynamicVector's out-of-line functions, as in Nicktoons Unite!.

#include <new>
#include "toshi/T2DynamicVector.h"
#include "toshi/TUtil.h"

template <class T>
static inline const T &TMin(const T &a_rA, const T &a_rB)
{
    return a_rA > a_rB ? a_rB : a_rA;
}

template <class T>
static inline const T &TMax(const T &a_rA, const T &a_rB)
{
    return a_rA < a_rB ? a_rB : a_rA;
}

T2GenericDynamicVector::T2GenericDynamicVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize,
                                               TINT a_iElementSize)
{
    m_pAllocator = a_pAllocator;
    m_iGrowSize = a_iGrowSize;
    m_iNumElements = 0;
    m_iAllocSize = a_iInitialSize;
    m_poElements = (a_iInitialSize > 0) ? a_pAllocator->Malloc(a_iInitialSize * a_iElementSize) : TNULL;
}

void T2GenericDynamicVector::Grow(TINT a_iNumElements, TINT a_iElementSize)
{
    TINT iNewSize = m_iNumElements + a_iNumElements;
    if (iNewSize > m_iAllocSize) {
        TINT iCurSize = m_iAllocSize;
        do {
            if (m_iGrowSize == -1)
                iCurSize = TMax(2, iCurSize * 2);
            else
                iCurSize += m_iGrowSize;
        } while (iNewSize > iCurSize);
        Reallocate(iCurSize, a_iElementSize);
    }
}

void T2GenericDynamicVector::Reallocate(TINT a_iNewSize, TINT a_iElementSize)
{
    if (a_iNewSize != m_iAllocSize) {
        void *pElements = TNULL;
        if (a_iNewSize > 0) {
            pElements = m_pAllocator->Malloc(a_iNewSize * a_iElementSize);
            TINT iCopySize = TMin(m_iNumElements, a_iNewSize) * a_iElementSize;
            TUtil::MemCopy(pElements, m_poElements, iCopySize);
        }
        m_iAllocSize = a_iNewSize;
        m_iNumElements = TMin(m_iNumElements, m_iAllocSize);
        if (m_poElements)
            m_pAllocator->Free(m_poElements);
        m_poElements = pElements;
    }
}

void T2GenericDynamicVector::InsertGap(TINT a_iIndex, TINT a_iCount, TINT a_iElementSize)
{
    if (m_iNumElements + a_iCount > m_iAllocSize) {
        TINT iNewSize = m_iAllocSize + a_iCount;
        if (m_iGrowSize == -1)
            iNewSize = TMax(iNewSize, m_iAllocSize * 2);
        else
            iNewSize = TMax(iNewSize, m_iAllocSize + m_iGrowSize);
        void *pElements = m_pAllocator->Malloc(iNewSize * a_iElementSize);
        if (m_poElements) {
            if (a_iIndex > 0)
                TUtil::MemCopy(pElements, m_poElements, a_iIndex * a_iElementSize);
            TINT iRest = m_iNumElements - a_iIndex;
            if (iRest > 0)
                TUtil::MemCopy((TUINT8 *)pElements + (a_iIndex + a_iCount) * a_iElementSize,
                               (TUINT8 *)m_poElements + a_iIndex * a_iElementSize, iRest * a_iElementSize);
            m_pAllocator->Free(m_poElements);
        }
        m_poElements = pElements;
        m_iAllocSize = iNewSize;
        m_iNumElements += a_iCount;
    } else {
        if (a_iIndex < m_iNumElements)
            TUtil::MemMove((TUINT8 *)m_poElements + (a_iIndex + a_iCount) * a_iElementSize,
                           (TUINT8 *)m_poElements + a_iIndex * a_iElementSize,
                           (m_iNumElements - a_iIndex) * a_iElementSize);
        m_iNumElements += a_iCount;
    }
}
