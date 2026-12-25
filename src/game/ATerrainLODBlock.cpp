// The memory of the terrain's models (the rest of the terrain is in
// ATerrainSection.cpp and ATerrainVISGroup.cpp).
#include <new>
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "game/ATerrainInterface.h"

extern const TFLOAT g_fMaxFloat; // the largest number

TMemory::MemBlock *Unk7F175EFC() __asm__("fn_7F175EFC");

ATerrainLODBlock *ATerrainInterface::AllocateLODBlock(TINT a_eLODType, ATerrainVISGroup *a_pGroup)
{
    TFLOAT fOldest = g_fMaxFloat;
    TINT iFound = -1;
    TINT iNumBlocks;
    ATerrainLODBlock **ppBlocks;
    if (a_eLODType == ATerrainLODType_High) {
        iNumBlocks = m_pVIS->m_iNumHighBlocks;
        ppBlocks = m_pVIS->m_ppHighBlocks;
    } else {
        iNumBlocks = m_pVIS->m_iNumLowBlocks;
        ppBlocks = m_pVIS->m_ppLowBlocks;
    }
    for (TINT i = 0; i < iNumBlocks; i++) {
        if (ppBlocks[i]->m_bUnused) {
            ATerrainVISGroup *pGroup = ppBlocks[i]->m_pGroup;
            if (!pGroup || pGroup->IsLODLoading(a_eLODType) != TTRUE) {
                if (!ppBlocks[i]->m_pGroup) {
                    iFound = i;
                    break;
                }
                if (ppBlocks[i]->m_fLastAccessTime < fOldest) {
                    fOldest = ppBlocks[i]->m_fLastAccessTime;
                    iFound = i;
                }
            }
        }
    }
    if (iFound < 0)
        return TNULL;

    ATerrainLODBlock *pBlock = ppBlocks[iFound];
    if (pBlock->m_pGroup && pBlock->m_pGroup->IsLODReady(a_eLODType)) {
        pBlock->m_pGroup->SetLODReady(a_eLODType, TFALSE);
        return TNULL;
    }
    ATerrainVISGroup *pGroup = pBlock->m_pGroup;
    if (pGroup &&
        pGroup->IsFlagSet((ATerrainVISGroup::FLAG_Loaded << a_eLODType) | (ATerrainVISGroup::FLAG_Loading << a_eLODType) |
                                    (ATerrainVISGroup::FLAG_Queued << a_eLODType))) {
        if (pGroup->IsMatLibLoaded(pBlock->m_eLODType)) {
            pGroup->SetLODReady(pBlock->m_eLODType, TFALSE);
            if (pBlock->m_pGroup)
                pBlock->m_pGroup->UnloadMatlib(pBlock->m_eLODType);
        } else {
            if (pBlock->m_pGroup)
                pBlock->m_pGroup->DestroyLOD(pBlock->m_eLODType);
        }
        return TNULL;
    }
    if (pBlock && pBlock->m_pGroup)
        pBlock->m_pGroup->DestroyLOD(pBlock->m_eLODType);
    pBlock->Assign(a_pGroup, a_eLODType);
    return pBlock;
}

ATerrainLODBlock::ATerrainLODBlock(TUINT a_uiHeapSize, const TCHAR *a_szName)
    : m_pGroup(TNULL), m_eLODType(ATerrainLODType_None), m_fLastAccessTime(0.0f),
      m_uiHeapSize(a_uiHeapSize), m_pMemBlock(Unk7F175EFC()), m_bUnused(TTRUE)
{
    T2MemoryAllocator *pAllocator = &m_oAllocator;
    m_pMemBlock = TMemory::GetSingleton()->CreateMemBlock(m_uiHeapSize, a_szName, TMemory::GetSingleton()->GetGlobalBlock(), 0);
    pAllocator->m_pMemBlock = m_pMemBlock;
}

ATerrainLODBlock::~ATerrainLODBlock()
{
    static TUINT32 s_uiTRBAllocatedSize = 0;
    static TUINT32 s_uiAllocatedSize = 0;
    TMemory::GetSingleton()->DestroyMemBlock(m_pMemBlock);
    m_pMemBlock = Unk7F175EFC();
    m_oAllocator.m_pMemBlock = TNULL;
    m_oContext.m_puiAllocatedSize = &s_uiAllocatedSize;
    m_oTRBContext.m_puiAllocatedSize = &s_uiTRBAllocatedSize;
}

void ATerrainLODBlock::Assign(ATerrainVISGroup *a_pGroup, TINT a_eLODType)
{
    Unassign();
    m_eLODType = a_eLODType;
    m_pGroup = a_pGroup;
    if (m_pGroup)
        UpdateLastAccessTime();
    else
        m_bUnused = TTRUE;
}

void ATerrainLODBlock::Unassign()
{
    if (m_pGroup) {
        m_pGroup->DestroyLOD(m_eLODType);
        m_pGroup = TNULL;
        m_eLODType = ATerrainLODType_None;
    }
    m_fLastAccessTime = 0.0f;
}

void ATerrainLODBlock::UpdateLastAccessTime()
{
    m_fLastAccessTime = TKernelInterface::GetSingleton()->m_pScheduler->m_TotalTime;
}

void ATerrainLODBlock::SetupTRB(TTRB *a_pTRB, TRBContext *a_pContext)
{
    a_pContext->m_pBlock = this;
    a_pTRB->SetMemoryFunctions(TRBAlloc, TRBFree, a_pContext);
}

void *ATerrainLODBlock::TRBAlloc(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnused, void *a_pUserData)
{
    TRBContext *pContext = (TRBContext *)a_pUserData;
    if (pContext->m_puiAllocatedSize)
        *pContext->m_puiAllocatedSize += a_uiSize;
    return TMemalign(0x80, a_uiSize, pContext->m_pBlock->m_pMemBlock);
}

void ATerrainLODBlock::TRBFree(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnused, void *a_pUserData)
{
    TFree(a_pMem);
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT ATerrainLODBlock_Stripped() { return -1.0f; }
