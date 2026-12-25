// Unit 0x7F07B414-0x7F07B6C0: ACollisionHitPool (include/game/ACollisionHitPool.h), a pool of
// lists for what a box touches.
#include <new>
#include "toshi/TMemory.h"
#include "game/ACollisionHitPool.h"

// The linker left these functions out; only their constants are left of them.
static TSTRIPPED void ACollisionHitPool_Stripped1(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void ACollisionHitPool_Stripped2(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void ACollisionHitPool_Stripped3(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void ACollisionHitPool_Stripped4(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void ACollisionHitPool_Stripped5(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void ACollisionHitPool_Stripped6(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void ACollisionHitPool_Stripped7(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void ACollisionHitPool_Stripped8(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; }

ACollisionHitPool::ACollisionHitPool()
    : m_oFree(-1), m_oInUse(-1)
{
    for (TINT i = 0; i < 32; i++) {
        ACollisionHits *pHits = new ACollisionHits(0);
        m_oFree.Push(pHits);
    }
}

ACollisionHitPool::~ACollisionHitPool()
{
    Destroy();
    while (!m_oFree.IsEmpty()) {
        delete m_oFree.Top();
        m_oFree.Pop();
    }
}

ACollisionHits *ACollisionHitPool::Allocate(TINT a_iObject)
{
    if (m_oFree.IsEmpty() || m_oInUse.IsFull())
        return TNULL;
    ACollisionHits *pHits = TNULL;
    pHits = m_oFree.Top();
    m_oFree.Pop();
    pHits->m_iObject = a_iObject;
    m_oInUse.Push(pHits);
    return pHits;
}

void ACollisionHitPool::Free(ACollisionHits *a_pHits)
{
    m_oInUse.Pop();
    a_pHits->Clear();
    m_oFree.Push(a_pHits);
}

void ACollisionHitPool::FreeAll()
{
    while (!m_oInUse.IsEmpty()) {
        ACollisionHits *pHits = m_oInUse.Top();
        m_oInUse.Pop();
        pHits->Clear();
        m_oFree.Push(pHits);
    }
}

void ACollisionHitPool::Destroy()
{
    while (!m_oInUse.IsEmpty()) {
        ACollisionHits *pHits = m_oInUse.Top();
        m_oInUse.Pop();
        pHits->Clear();
        m_oFree.Push(pHits);
    }
}
