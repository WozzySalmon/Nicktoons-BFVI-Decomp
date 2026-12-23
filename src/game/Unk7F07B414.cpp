// Unit 0x7F07B414-0x7F07B6C0: TUnk7F07B414 (include/game/TUnk7F07B414.h), a pool of
// lists for what a box touches.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F07B414.h"

// The linker left these functions out; only their constants are left of them.
static TSTRIPPED void TUnk7F07B414_Stripped1(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TUnk7F07B414_Stripped2(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void TUnk7F07B414_Stripped3(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TUnk7F07B414_Stripped4(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TUnk7F07B414_Stripped5(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TUnk7F07B414_Stripped6(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void TUnk7F07B414_Stripped7(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TUnk7F07B414_Stripped8(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; }

TUnk7F07B414::TUnk7F07B414()
    : m_oFree(-1), m_oInUse(-1)
{
    for (TINT i = 0; i < 32; i++) {
        TUnk7F07B414Hits *pHits = new TUnk7F07B414Hits(0);
        m_oFree.Push(pHits);
    }
}

TUnk7F07B414::~TUnk7F07B414()
{
    Unk7F07B650();
    while (!m_oFree.IsEmpty()) {
        delete m_oFree.Top();
        m_oFree.Pop();
    }
}

TUnk7F07B414Hits *TUnk7F07B414::Unk7F07B508(TINT a_iUnk)
{
    if (m_oFree.IsEmpty() || m_oInUse.IsFull())
        return TNULL;
    TUnk7F07B414Hits *pHits = TNULL;
    pHits = m_oFree.Top();
    m_oFree.Pop();
    pHits->m_iUnk00 = a_iUnk;
    m_oInUse.Push(pHits);
    return pHits;
}

void TUnk7F07B414::Unk7F07B590(TUnk7F07B414Hits *a_pHits)
{
    m_oInUse.Pop();
    a_pHits->Clear();
    m_oFree.Push(a_pHits);
}

void TUnk7F07B414::Unk7F07B5E0()
{
    while (!m_oInUse.IsEmpty()) {
        TUnk7F07B414Hits *pHits = m_oInUse.Top();
        m_oInUse.Pop();
        pHits->Clear();
        m_oFree.Push(pHits);
    }
}

void TUnk7F07B414::Unk7F07B650()
{
    while (!m_oInUse.IsEmpty()) {
        TUnk7F07B414Hits *pHits = m_oInUse.Top();
        m_oInUse.Pop();
        pHits->Clear();
        m_oFree.Push(pHits);
    }
}
