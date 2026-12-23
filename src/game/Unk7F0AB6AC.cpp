// Unit 0x7F0AB6AC-0x7F0ABB1C: TUnk7F0AB6AC, the memory-card job that loads
// the save file (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F0A7C60.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"

// The game code and company of the save file: this game's. External, so they
// are written in .sdata2 and not in the .rodata.
extern const TCHAR g_acSaveGameName[4] = { 'G', 'U', '6', 'E' };
extern const TCHAR g_acSaveCompany[3] = { '7', '8', '\0' };

TUnk7F0AB6AC::TUnk7F0AB6AC()
{
    m_iStep = 0;
    m_bWrongGame = TFALSE;
    m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1DF), 5.0f);
}

void TUnk7F0AB6AC::Cancel()
{
    if (m_iStep == 1) {
        while (m_iStep != 3)
            Run(0.0f);
    }
}

GCSaveLoadState *TUnk7F0AB6AC::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case 0: {
        TUnkCardStat oStat;
        m_pSKU->m_iCardResult = CARDGetStatus(0, m_pSKU->m_iFileNo, &oStat);
        if (m_pSKU->m_iCardResult != 0) {
            m_iStep = 2;
            break;
        }
        if (TStringManager::String8Compare(oStat.m_acGameName, g_acSaveGameName, 4) != 0 ||
            TStringManager::String8Compare(oStat.m_acCompany, g_acSaveCompany, 2) != 0) {
            m_iStep = 2;
            m_bWrongGame = TTRUE;
            break;
        }
        m_pSKU->m_iCardResult = CARDFastOpen(0, m_pSKU->m_iFileNo, &m_oFile);
        if (m_pSKU->m_iCardResult != 0) {
            m_iStep = 2;
            break;
        }
        m_pSKU->m_iCardResult = CARDReadAsync(&m_oFile, m_pSKU->m_pSaveData->m_pUnk8, m_pSKU->m_pSaveData->m_uiUnk4, 0, TNULL);
        m_iStep = 1;
        break;
    }
    case 1:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == -1)
            break;
        if (IsResetPressed()) {
            CARDClose(&m_oFile);
            m_iStep = 3;
            break;
        }
        if (m_pSKU->m_iCardResult == 0) {
            m_pSKU->m_iCardResult = CARDClose(&m_oFile);
            m_iStep = 2;
        } else {
            CARDClose(&m_oFile);
            m_iStep = 2;
        }
        break;
    case 2:
        if (!m_bWrongGame) {
            if (m_pSKU->m_iCardResult == -5) {
                m_pSKU->m_iResult = -1;
                delete this;
                return new TUnk7F0ABE3C(0x1EE, 0, 0, 0, 0);
            } else if (m_pSKU->m_iCardResult != 0) {
                m_pSKU->m_iResult = -5;
                delete this;
                if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk1)
                    return new TUnk7F0ABB1C(0, 1);
                return new TUnk7F0ABB1C(0, 0);
            } else if (m_pSKU->m_pSaveData->Unk7F0A7E18()) {
                m_pSKU->m_iResult = 1;
                if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Load)
                    m_pSKU->m_pSaveData->m_pUnkC->m_oUnk420.Unk7F0A7FC4();
                delete this;
                return new TUnk7F0ABB1C(1, 0);
            }
        }
        m_pSKU->m_iResult = -3;
        delete this;
        return new TUnk7F0AA9D4();
    }
    return this;
}

TUnk7F0AB6AC::~TUnk7F0AB6AC()
{
}
