// Unit 0x7F0CC468-0x7F0CC5C4: the paths of a level (TUnk80135554).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/TUnk7F005200.h"
#include "game/TUnk80135080.h"
#include "game/TUnk80135554.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"

extern TUnk80135080 *lbl_80135080;



TUnk80135554::TUnk80135554(const TCHAR *a_szFileName)
{
    lbl_80135554 = this;
    m_pJob = TNULL;
    m_pUnk08 = TNULL;
    m_pTRB = TNULL;
    m_pJob = lbl_80135080->Unk7F005464(3);
    m_pJob->Unk7F0063A0(new TTRB(), a_szFileName);
    lbl_80135080->Unk7F005838(m_pJob);
}

TUnk80135554::~TUnk80135554()
{
    delete m_pTRB;
    m_pTRB = TNULL;
    lbl_80135554 = TNULL;
}

TBOOL TUnk80135554::Update()
{
    if (m_pJob->m_pUnk08) {
        m_pTRB = m_pJob->m_pUnk20;
        m_pUnk08 = (TUnk80135554Data *)m_pTRB->GetSymbolAddress("Main");
        lbl_80135080->Unk7F005490(m_pJob);
        m_pJob = TNULL;
        return TTRUE;
    }
    return TFALSE;
}
