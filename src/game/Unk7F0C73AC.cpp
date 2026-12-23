// Unit 0x7F0C73AC-0x7F0C7868: makes a level's entities from its data file, a
// few each frame (include/game/TUnk7F0C73AC.h).
#include <new>
#include "game/GameWorld.h"
#include "game/TUnk7F0C73AC.h"
#include "game/TUnk80135080.h"
#include "game/TUnk80135530.h"
#include "toshi/THPTimer.h"
#include "toshi/TString8.h"

extern TUnk80135080 *lbl_80135080;

TUnk7F0C73AC::TUnk7F0C73AC(const TCHAR *a_szPath)
    : m_pUnk00(TNULL), m_pTRB04(TNULL), m_eState(STATE_Loading), m_pData(TNULL), m_iNumCreated(0)
{
    m_pTRB04 = new TTRB();
    m_pUnk00 = lbl_80135080->Unk7F005464(3);

    TString8 strPath(a_szPath);
    strPath += "LevelData.trb";
    m_pUnk00->Unk7F0063A0(m_pTRB04, strPath.GetBuffer());
    lbl_80135080->Unk7F005838(m_pUnk00);
}

TUnk7F0C73AC::~TUnk7F0C73AC()
{
    lbl_80135080->Unk7F005490(m_pUnk00);
    delete m_pTRB04;
}

TBOOL TUnk7F0C73AC::Update(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_Loading:
        if (m_pUnk00->m_pUnk08) {
            m_eState = STATE_Creating;
            m_pData = (Data *)m_pTRB04->GetSymbolAddress("Main");
            if (m_pData->m_iNumEntities == 0)
                return TFALSE;
        }
        break;
    case STATE_Creating: {
        THPTimer oTimer;
        oTimer.Reset();
        oTimer.Update();
        TFLOAT fTime = 0.0f;
        do {
            if (lbl_80135080->Unk7F005708())
                break;
            TUnk7F069E78 *pProperties = &m_pData->m_pEntities[m_iNumCreated++];
            ABaseEntity *pEntity = lbl_8013552C->Unk7F0C521C(pProperties->m_szClass);
            pEntity->SetID(pProperties->m_iID);
            pEntity->Unk7F0C23A4(pProperties);
            pEntity->Unk7F0C2284(*pProperties->m_pvHalfSize);
            pEntity->Unk7F0C289C(*pProperties->m_pMatrix);
            pEntity->Unk7F0C2838(pProperties->m_pMatrix->GetTranslation());
            lbl_80135530->Unk7F0C6A88(pEntity, 0);
            pEntity->Unk7F0C2970();
            oTimer.Update();
            fTime += oTimer.GetDelta();
            if (m_iNumCreated >= m_pData->m_iNumEntities) {
                m_itEntity = lbl_8013552C->m_oEntities.Begin();
                lbl_8013552C->m_oOctree.Init(lbl_8013552C->m_oEntities);
                m_eState = STATE_Finishing;
                break;
            }
        } while (fTime + oTimer.GetDelta() < 0.015f);
        break;
    }
    case STATE_Finishing: {
        THPTimer oTimer;
        oTimer.Reset();
        oTimer.Update();
        TFLOAT fTime = 0.0f;
        TFLOAT fDelta;
        do {
            ABaseEntity *pEntity = m_itEntity;
            m_itEntity->Unk7F0C27F4();
            if (m_itEntity->GetFlags() & 0x2)
                lbl_80135530->Unk7F0C6A88(pEntity, 0);
            lbl_8013552C->m_oOctree.Insert(pEntity);
            oTimer.Update();
            ++m_itEntity;
            fDelta = oTimer.GetDelta();
            fTime += fDelta;
            if (m_itEntity == lbl_8013552C->m_oEntities.End()) {
                lbl_8013552C->Unk7F0C5B0C();
                return TFALSE;
            }
        } while (fTime + fDelta < 0.015f);
        break;
    }
    }
    return TTRUE;
}
