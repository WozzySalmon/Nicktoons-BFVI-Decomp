// APickupData, the settings of the pickups and the ones a level needs.
#include <new>
#include "game/APickup.h"
#include "game/APickupData.h"
#include "game/AGameEventManager.h"
#include "game/AEntityFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "game/APickupTypes.h"

APickupData *APickupData::ms_pSingleton = TNULL;


// Stands in for a function the linker removed (TSTRIPPED). Only its string is
// left.
static TSTRIPPED const TCHAR *APickupData_Stripped()
{
    return "";
}

const TINT APickupData::s_aaiNumPickups[NUM_LEVELS][NUM_PICKUP_TYPES] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 1, 10, 10, 5, 5, 5, 0, 0, 0},
    {0, 0, 5, 1, 0, 0, 0, 0, 0, 0, 5, 1, 5, 1, 10, 10, 5, 5, 5, 0, 0, 0},
    {6, 1, 5, 1, 5, 1, 0, 0, 0, 0, 0, 0, 5, 1, 10, 10, 5, 5, 5, 2, 0, 0},
    {6, 1, 5, 1, 5, 1, 5, 1, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 2, 0, 0},
    {6, 1, 5, 1, 5, 1, 5, 1, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 5, 1, 5, 1, 5, 1, 0, 0, 10, 10, 5, 5, 5, 0, 0, 0},
    {0, 0, 0, 0, 5, 1, 0, 0, 5, 1, 5, 1, 0, 0, 10, 10, 5, 5, 5, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 5, 1, 5, 1, 0, 0, 10, 10, 5, 5, 5, 2, 0, 0},
    {0, 0, 0, 0, 0, 0, 5, 1, 5, 1, 5, 1, 0, 0, 10, 10, 5, 5, 5, 0, 0, 0},
    {5, 1, 5, 1, 0, 0, 0, 0, 0, 0, 10, 0, 10, 0, 10, 10, 5, 5, 5, 0, 0, 0},
    {5, 1, 5, 1, 10, 0, 0, 0, 10, 0, 0, 0, 10, 0, 10, 10, 5, 5, 5, 0, 0, 0},
    {5, 1, 5, 1, 10, 0, 0, 0, 0, 0, 10, 0, 10, 0, 10, 10, 5, 5, 5, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 5, 5, 5, 0, 5, 5},
    {6, 1, 5, 1, 5, 1, 5, 1, 5, 1, 5, 1, 5, 1, 10, 10, 5, 5, 5, 0, 5, 5},
};

APickupData::APickupData()
{
    m_ppPickups = TNULL;
    m_iNumPickups = 0;
    m_iParticleEffect = -1;
    LoadData();
}

APickupData::~APickupData()
{
    FreePickups();
    UnloadData();
}

void APickupData::CreatePickups()
{
    m_iParticleEffect = TParticleSystem::GetSingleton()->GetEffectManager()->FindEffect("Chr_GenericPickUp");
    m_iNumPickups = 0;
    TINT iLevel = AGameEventManager::ms_pSingleton->m_iLevel;
    if (iLevel == -1)
        iLevel = NUM_LEVELS - 1;
    for (TINT i = 0; i < NUM_PICKUP_TYPES; i++)
        m_iNumPickups += s_aaiNumPickups[iLevel][i];
    m_ppPickups = new APickup *[m_iNumPickups];
    TINT iPickup = 0;
    for (TINT i = 0; i < NUM_PICKUP_TYPES; i++) {
        for (TINT j = 0; j < s_aaiNumPickups[iLevel][i]; j++) {
            m_ppPickups[iPickup] = CreatePickup(i, TFALSE);
            if (m_ppPickups[iPickup]) {
                m_ppPickups[iPickup]->Hide();
                m_ppPickups[iPickup]->SetHash(0);
                m_ppPickups[iPickup]->SetVisible(TFALSE);
            }
            iPickup++;
        }
    }
}

void APickupData::FreePickups()
{
    if (m_ppPickups)
        delete[] m_ppPickups;
    m_ppPickups = TNULL;
}

APickup *APickupData::GetPickup(TINT a_iType)
{
    if (a_iType == NUM_LEVELS)
        return TNULL;
    TINT iLevel = AGameEventManager::ms_pSingleton->m_iLevel;
    TINT iCount = s_aaiNumPickups[iLevel][a_iType];
    TINT iFirst = 0;
    for (TINT i = 0; a_iType > i; i++)
        iFirst += s_aaiNumPickups[iLevel][i];
    for (TINT i = iFirst; i < iFirst + iCount; i++) {
        if (m_ppPickups[i] && m_ppPickups[i]->m_uiPickupState == APickup::PICKUPSTATE_Collected) {
            m_ppPickups[i]->SetHash(1);
            m_ppPickups[i]->SetVisible(TTRUE);
            m_ppPickups[i]->Show();
            return m_ppPickups[i];
        }
    }
    return TNULL;
}

APickup *APickupData::CreatePickup(TINT a_iType, TBOOL a_bUnused)
{
    switch (a_iType) {
    case PICKUPTYPE_BoarTusks:
    case PICKUPTYPE_BoarTusksGolden:
    case PICKUPTYPE_AlienFruit:
    case PICKUPTYPE_AlienFruitGolden:
    case PICKUPTYPE_Statuette:
    case PICKUPTYPE_StatuetteGolden:
    case PICKUPTYPE_Crystal:
    case PICKUPTYPE_CrystalGolden:
    case PICKUPTYPE_Cogs:
    case PICKUPTYPE_CogsGolden:
    case PICKUPTYPE_Shell:
    case PICKUPTYPE_ShellGolden: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupGeneric");
        pPickup->SetPickupType(a_iType, TTRUE);
        return pPickup;
    }
    case PICKUPTYPE_ParrotFeather: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupParrotFeather");
        pPickup->LoadModel();
        return pPickup;
    }
    case PICKUPTYPE_ParrotFeatherGolden: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupParrotFeatherGolden");
        pPickup->LoadModel();
        return pPickup;
    }
    case PICKUPTYPE_Health: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupHealth");
        pPickup->InitCollision();
        return pPickup;
    }
    case PICKUPTYPE_Ammo: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupAmmo");
        pPickup->InitCollision();
        return pPickup;
    }
    case PICKUPTYPE_SpeedBoost: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupSpeedBoost");
        pPickup->LoadModel();
        return pPickup;
    }
    case PICKUPTYPE_DamageBoost: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupDamageBoost");
        pPickup->InitCollision();
        return pPickup;
    }
    case PICKUPTYPE_Invulnerability: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupInvulnerability");
        pPickup->InitCollision();
        return pPickup;
    }
    case PICKUPTYPE_SamPowerSuit: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupSamPowerSuit");
        pPickup->LoadModel();
        return pPickup;
    }
    case PICKUPTYPE_BonusLevel: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupBonusLevel");
        pPickup->InitCollision();
        return pPickup;
    }
    case PICKUPTYPE_BonusLevelTime: {
        APickup *pPickup = (APickup *)AEntityFactory::ms_pSingleton->CreateEntity("APickupBonusLevelTime");
        pPickup->InitCollision();
        return pPickup;
    }
    }
    return TNULL;
}

void APickupData::LoadData()
{
    TString8 strFile("data/entities/Pickups/data.trb");
    m_pTRB = new TTRB;
    if (m_pTRB->Load(strFile.GetBuffer(), 0) != 0)
        return;
    m_pData = (Data *)m_pTRB->GetSymbolAddress("Main");
}

void APickupData::UnloadData()
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

const TCHAR *APickupData::GetModelName(TUINT8 a_uiType)
{
    switch (a_uiType) {
    case PICKUPTYPE_BoarTusks:
        return m_pData->m_aCurrencies[0].m_aszModels[0];
    case PICKUPTYPE_BoarTusksGolden:
        return m_pData->m_aCurrencies[0].m_aszModels[1];
    case PICKUPTYPE_AlienFruit:
        return m_pData->m_aCurrencies[1].m_aszModels[0];
    case PICKUPTYPE_AlienFruitGolden:
        return m_pData->m_aCurrencies[1].m_aszModels[1];
    case PICKUPTYPE_Statuette:
        return m_pData->m_aCurrencies[2].m_aszModels[0];
    case PICKUPTYPE_StatuetteGolden:
        return m_pData->m_aCurrencies[2].m_aszModels[1];
    case PICKUPTYPE_Crystal:
        return m_pData->m_aCurrencies[3].m_aszModels[0];
    case PICKUPTYPE_CrystalGolden:
        return m_pData->m_aCurrencies[3].m_aszModels[1];
    case PICKUPTYPE_Cogs:
        return m_pData->m_aCurrencies[4].m_aszModels[0];
    case PICKUPTYPE_CogsGolden:
        return m_pData->m_aCurrencies[4].m_aszModels[1];
    case PICKUPTYPE_Shell:
        return m_pData->m_aCurrencies[5].m_aszModels[0];
    case PICKUPTYPE_ShellGolden:
        return m_pData->m_aCurrencies[5].m_aszModels[1];
    }
    return "";
}

TINT APickupData::GetPrice(TINT a_iType, TINT a_iPrice)
{
    switch (a_iType) {
    case PICKUPTYPE_BoarTusks:
    case PICKUPTYPE_BoarTusksGolden:
        if (a_iPrice == 1)
            return m_pData->m_aCurrencies[0].m_aiPrices[0];
        if (a_iPrice == 2)
            return m_pData->m_aCurrencies[0].m_aiPrices[1];
        return m_pData->m_aCurrencies[0].m_aiPrices[2];
    case PICKUPTYPE_ParrotFeather:
    case PICKUPTYPE_ParrotFeatherGolden:
        if (a_iPrice == 1)
            return m_pData->m_aiFeatherPrices[0];
        if (a_iPrice == 2)
            return m_pData->m_aiFeatherPrices[1];
        return m_pData->m_aiFeatherPrices[2];
    case PICKUPTYPE_AlienFruit:
    case PICKUPTYPE_AlienFruitGolden:
        if (a_iPrice == 1)
            return m_pData->m_aCurrencies[1].m_aiPrices[0];
        if (a_iPrice == 2)
            return m_pData->m_aCurrencies[1].m_aiPrices[1];
        return m_pData->m_aCurrencies[1].m_aiPrices[2];
    case PICKUPTYPE_Statuette:
    case PICKUPTYPE_StatuetteGolden:
        if (a_iPrice == 1)
            return m_pData->m_aCurrencies[2].m_aiPrices[0];
        if (a_iPrice == 2)
            return m_pData->m_aCurrencies[2].m_aiPrices[1];
        return m_pData->m_aCurrencies[2].m_aiPrices[2];
    case PICKUPTYPE_Crystal:
    case PICKUPTYPE_CrystalGolden:
        if (a_iPrice == 1)
            return m_pData->m_aCurrencies[3].m_aiPrices[0];
        if (a_iPrice == 2)
            return m_pData->m_aCurrencies[3].m_aiPrices[1];
        return m_pData->m_aCurrencies[3].m_aiPrices[2];
    case PICKUPTYPE_Cogs:
    case PICKUPTYPE_CogsGolden:
        if (a_iPrice == 1)
            return m_pData->m_aCurrencies[4].m_aiPrices[0];
        if (a_iPrice == 2)
            return m_pData->m_aCurrencies[4].m_aiPrices[1];
        return m_pData->m_aCurrencies[4].m_aiPrices[2];
    case PICKUPTYPE_Shell:
    case PICKUPTYPE_ShellGolden:
        if (a_iPrice == 1)
            return m_pData->m_aCurrencies[5].m_aiPrices[0];
        if (a_iPrice == 2)
            return m_pData->m_aCurrencies[5].m_aiPrices[1];
        return m_pData->m_aCurrencies[5].m_aiPrices[2];
    }
    return 0;
}

TBOOL APickupData::HasPickups(TINT a_iType, TINT a_iLevel)
{
    return s_aaiNumPickups[a_iLevel][a_iType] > 0;
}
