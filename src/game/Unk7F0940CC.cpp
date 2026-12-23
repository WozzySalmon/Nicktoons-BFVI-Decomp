// Unit 0x7F0940CC-0x7F09427C: AFXCompositionManager, as in OpenToshi (de Blob).
#include <new>
#include "toshi/TMemory.h"
#include "game/AFXCompositionManager.h"
#include "game/TUnk7F005200.h"
#include "game/TUnk80135080.h"
#include "toshi/TTRB.h"

extern TUnk80135080 *lbl_80135080;

AFXCompositionManager::AFXCompositionManager()
{
    m_pLoadJob = TNULL;
    m_pTRB = TNULL;
    m_pFXDataList = TNULL;
}

AFXCompositionManager::~AFXCompositionManager()
{
    UnLoad();
}

TBOOL AFXCompositionManager::Load(const TCHAR *a_szFileName)
{
    m_pLoadJob = lbl_80135080->Unk7F005464(3);
    m_pLoadJob->Unk7F0063A0(new TTRB(), a_szFileName);
    lbl_80135080->Unk7F005838(m_pLoadJob);
    return TTRUE;
}

TBOOL AFXCompositionManager::IsDoneLoading()
{
    if (m_pLoadJob && m_pLoadJob->m_pUnk08) {
        m_pTRB = m_pLoadJob->m_pUnk20;
        m_pFXDataList = m_pTRB->GetSymbolAddress("FXData");
        if (m_pFXDataList == TNULL)
            return TFALSE;
        lbl_80135080->Unk7F005490(m_pLoadJob);
        m_pLoadJob = TNULL;
        return TTRUE;
    }
    return TFALSE;
}

void AFXCompositionManager::UnLoad()
{
    m_pFXDataList = TNULL;
    delete m_pTRB;
    m_pTRB = TNULL;
}

void AFXCompositionManager::Update(TFLOAT a_fDeltaTime)
{
}
