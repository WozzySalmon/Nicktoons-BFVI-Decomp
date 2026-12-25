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
    : m_pLoadJob(TNULL), m_pTRB04(TNULL), m_eState(STATE_Loading), m_pData(TNULL), m_iNumCreated(0)
{
    m_pTRB04 = new TTRB();
    m_pLoadJob = static_cast<ATRBLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB));

    TString8 strPath(a_szPath);
    strPath += "LevelData.trb";
    m_pLoadJob->InitJob(m_pTRB04, strPath.GetBuffer());
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pLoadJob);
}

AEntityLoader::~AEntityLoader()
{
    AAssetStreaming::ms_pSingleton->FreeJob(m_pLoadJob);
    delete m_pTRB04;
}

TBOOL AEntityLoader::Update(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_Loading:
        if (m_pLoadJob->IsFinished()) {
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
            ABaseEntity *pEntity = AEntityFactory::ms_pSingleton->CreateEntity(pProperties->m_szClass);
            pEntity->SetID(pProperties->m_iID);
            pEntity->ProcessParams(pProperties);
            pEntity->SetBBox(*pProperties->m_pvHalfSize);
            pEntity->SetMatrix(*pProperties->m_pMatrix);
            pEntity->SetPosition(pProperties->m_pMatrix->GetTranslation());
            AEntityHash::ms_pSingleton->Add(pEntity, 0);
            pEntity->PreRenderUpdate();
            oTimer.Update();
            fTime += oTimer.GetDelta();
            if (m_iNumCreated >= m_pData->m_iNumEntities) {
                m_itEntity = AEntityFactory::ms_pSingleton->m_oEntities.Begin();
                AEntityFactory::ms_pSingleton->m_oOctree.Init(AEntityFactory::ms_pSingleton->m_oEntities);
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
            if (m_itEntity->GetFlags() & AEntityFlags::FLAG_Hashed)
                AEntityHash::ms_pSingleton->Add(pEntity, 0);
            AEntityFactory::ms_pSingleton->m_oOctree.Insert(pEntity);
            oTimer.Update();
            ++m_itEntity;
            fDelta = oTimer.GetDelta();
            fTime += fDelta;
            if (m_itEntity == AEntityFactory::ms_pSingleton->m_oEntities.End()) {
                AEntityFactory::ms_pSingleton->CreatePools();
                return TFALSE;
            }
        } while (fTime + fDelta < 0.015f);
        break;
    }
    }
    return TTRUE;
}
