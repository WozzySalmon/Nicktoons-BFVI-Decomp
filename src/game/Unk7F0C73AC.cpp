// Unit 0x7F0C73AC-0x7F0C7868: makes a level's entities from its data file, a
// few each frame (include/game/AEntityLoader.h).
#include <new>
#include "game/GameWorld.h"
#include "game/AEntityLoader.h"
#include "game/AAssetStreaming.h"
#include "game/AEntityHash.h"
#include "toshi/THPTimer.h"
#include "toshi/TString8.h"


AEntityLoader::AEntityLoader(const TCHAR *a_szPath)
    : m_pUnk00(TNULL), m_pTRB04(TNULL), m_eState(STATE_Loading), m_pData(TNULL), m_iNumCreated(0)
{
    m_pTRB04 = new TTRB();
    m_pUnk00 = static_cast<ATRBLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB));

    TString8 strPath(a_szPath);
    strPath += "LevelData.trb";
    m_pUnk00->InitJob(m_pTRB04, strPath.GetBuffer());
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pUnk00);
}

AEntityLoader::~AEntityLoader()
{
    AAssetStreaming::ms_pSingleton->FreeJob(m_pUnk00);
    delete m_pTRB04;
}

TBOOL AEntityLoader::Update(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_Loading:
        if (m_pUnk00->IsFinished()) {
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
            if (AAssetStreaming::ms_pSingleton->HasActiveJobs())
                break;
            AEntityParams *pProperties = &m_pData->m_pEntities[m_iNumCreated++];
            ABaseEntity *pEntity = lbl_8013552C->Unk7F0C521C(pProperties->m_szClass);
            pEntity->SetID(pProperties->m_iID);
            pEntity->ProcessParams(pProperties);
            pEntity->SetBBox(*pProperties->m_pvHalfSize);
            pEntity->SetMatrix(*pProperties->m_pMatrix);
            pEntity->SetPosition(pProperties->m_pMatrix->GetTranslation());
            lbl_80135530->Unk7F0C6A88(pEntity, 0);
            pEntity->PreRenderUpdate();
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
            m_itEntity->PostCreate();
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
