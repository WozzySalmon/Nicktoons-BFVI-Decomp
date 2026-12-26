// APropHUBBuilding, a building of the base camp: it shows what it is when a
// player comes near, and opens a menu or a level.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AArtMenuState.h"
#include "game/AConfirmLoadLevelState.h"
#include "game/ACutSceneBrowserState.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityParams.h"
#include "game/AProp.h"
#include "game/ATrophyViewerState.h"
#include "game/PoolBlocks.h"
#include "game/AApplication.h"
#include "game/ACollisionObject.h"
#include "game/AGameEventManager.h"
#include "game/ALocaleEnumMap.h"
#include "game/AMessageBox.h"
#include "game/APlayerManager.h"
#include "game/AGameStateController.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"


class APropHUBBuilding : public AProp {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Hidden = 0,
        STATE_Normal = 1,
        STATE_Upgraded = 2,

        NUM_EVENTS = 4
    };

    enum INTERACTIONTYPE {
        INTERACTIONTYPE_Bonus1,
        INTERACTIONTYPE_Bonus2,
        INTERACTIONTYPE_Bonus3,
        INTERACTIONTYPE_Bonus4,
        INTERACTIONTYPE_Bonus5,
        INTERACTIONTYPE_Bonus6,
        INTERACTIONTYPE_Bonus7,
        INTERACTIONTYPE_Bonus8,
        INTERACTIONTYPE_Bonus9,
        INTERACTIONTYPE_A1L5,
        INTERACTIONTYPE_A2L4,
        INTERACTIONTYPE_A3L3,
        INTERACTIONTYPE_Art,
        INTERACTIONTYPE_CutScenes,
        INTERACTIONTYPE_Trophies
    };

    // The building's settings.
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "APropHubBuilding"; not read
        TFLOAT m_fDescriptionTime; // 0x4
    };

    APropHUBBuilding();
    virtual ~APropHUBBuilding();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL IsInteractable();
    virtual TFLOAT GetInteractionRadius();
    virtual const TCHAR *GetModelName();

    Data *GetData() const TSTRIPPED;

    TINT m_iBuildingState;                   // 0x140
    const TCHAR *m_szUpgradedMesh;           // 0x144
    const TCHAR *m_aszEvents[NUM_EVENTS];    // 0x148: all of them upgrade it
    const TCHAR *m_szLevelDependency;        // 0x158: the level that must be done
    TFLOAT m_fInteractionRadius;             // 0x15C
    TINT m_iInteractionType;                 // 0x160
    TINT m_iDescription;                     // 0x164
    TINT m_iUpgradedDescription;             // 0x168
    TBOOL m_bPlayerNear;                     // 0x16C
};

inline APropHUBBuilding::Data *APropHUBBuilding::GetData() const { return (Data *)GetTypeData(); }

inline TBOOL APropHUBBuilding::IsInteractable()
{
    return m_iBuildingState == STATE_Upgraded || m_iInteractionType == INTERACTIONTYPE_Trophies;
}

inline TFLOAT APropHUBBuilding::GetInteractionRadius()
{
    return m_fInteractionRadius;
}

TDEFINE_CLASS(APropHUBBuilding, AProp, 0x10000, 16);

APropHUBBuilding::APropHUBBuilding()
{
    m_iBuildingState = STATE_Normal;
    m_iDescription = 0;
    m_iUpgradedDescription = 0;
    m_bPlayerNear = TFALSE;
}

APropHUBBuilding::~APropHUBBuilding() {}

void APropHUBBuilding::ProcessParams(AEntityParams *a_pProperties)
{
    a_pProperties->GetString(&m_szUpgradedMesh, "Mesh2");
    a_pProperties->GetString(&m_aszEvents[0], "GameEvent1");
    a_pProperties->GetString(&m_aszEvents[1], "GameEvent2");
    a_pProperties->GetString(&m_aszEvents[2], "GameEvent3");
    a_pProperties->GetString(&m_aszEvents[3], "GameEvent4");
    a_pProperties->GetString(&m_szLevelDependency, "LevelCompleteDependency");
    a_pProperties->GetInt(&m_iInteractionType, "InteractionType");
    a_pProperties->GetFloat(&m_fInteractionRadius, "InteractionRadius");
    const TCHAR *szID;
    if (a_pProperties->GetValue(&szID, "DescriptionID")) {
        m_iDescription = ALocaleEnumMap::ms_pSingleton->GetStringID(szID);
        m_iDescription = TMath::Max(0, m_iDescription);
    }
    if (a_pProperties->GetValue(&szID, "UpgradedDescriptionID")) {
        m_iUpgradedDescription = ALocaleEnumMap::ms_pSingleton->GetStringID(szID);
        m_iUpgradedDescription = TMath::Max(1, m_iUpgradedDescription);
    }

    AGameEventManager *pLevels = AGameEventManager::ms_pSingleton;
    if (TStringManager::String8Compare(m_szLevelDependency, "", -1) != 0) {
        if (!pLevels->IsLevelDone(TString8(m_szLevelDependency)))
            m_iBuildingState = STATE_Hidden;
    } else {
        m_iBuildingState = STATE_Normal;
    }

    TBOOL bUpgraded = TTRUE;
    for (TINT i = 0; i < NUM_EVENTS; i++)
        bUpgraded = bUpgraded && pLevels->IsSubQuestDone(m_aszEvents[i]);
    if (bUpgraded)
        m_iBuildingState = STATE_Upgraded;

    AProp::ProcessParams(a_pProperties);
}

const TCHAR *APropHUBBuilding::GetModelName()
{
    if (m_iBuildingState == STATE_Upgraded)
        return m_szUpgradedMesh;
    return m_szMesh;
}

void APropHUBBuilding::PostCreate()
{
    if (m_iBuildingState == STATE_Hidden) {
        SetVisible(TFALSE);
        SetHash(0);
        GetCollisionObject()->m_iGroups = 0;
    }
    AProp::PostCreate();
}

void APropHUBBuilding::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iMessage != AEntityIOPacket::MESSAGE_Use)
        return;

    AGameStateController::ms_pSingleton->GetCurrentState();
    TString8 strLevel;
    switch (m_iInteractionType) {
    case INTERACTIONTYPE_Bonus1: strLevel = "BON1"; break;
    case INTERACTIONTYPE_Bonus2: strLevel = "BON2"; break;
    case INTERACTIONTYPE_Bonus3: strLevel = "BON3"; break;
    case INTERACTIONTYPE_Bonus4: strLevel = "BON4"; break;
    case INTERACTIONTYPE_Bonus5: strLevel = "BON5"; break;
    case INTERACTIONTYPE_Bonus6: strLevel = "BON6"; break;
    case INTERACTIONTYPE_Bonus7: strLevel = "BON7"; break;
    case INTERACTIONTYPE_Bonus8: strLevel = "BON8"; break;
    case INTERACTIONTYPE_Bonus9: strLevel = "BON9"; break;
    case INTERACTIONTYPE_A1L5: strLevel = "A1L5"; break;
    case INTERACTIONTYPE_A2L4: strLevel = "A2L4"; break;
    case INTERACTIONTYPE_A3L3: strLevel = "A3L3"; break;
    case INTERACTIONTYPE_Art: {
        g_oTheApp.SetPaused(1);
        AArtMenuState *pState = new (g_apPoolBlocks[0]) AArtMenuState();
        pState->Enter(MENU_Art);
        return;
    }
    case INTERACTIONTYPE_CutScenes: {
        g_oTheApp.SetPaused(1);
        ACutSceneBrowserState *pState = new (g_apPoolBlocks[0]) ACutSceneBrowserState();
        pState->Enter(MENU_CutSceneBrowser);
        return;
    }
    case INTERACTIONTYPE_Trophies:
        g_oTheApp.SetPaused(1);
        AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) ATrophyViewerState());
        return;
    default:
        return;
    }
    TString8 &rLevel = strLevel;
    g_oTheApp.SetPaused(1);
    AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AConfirmLoadLevelState(rLevel.m_pBuffer));
}

void APropHUBBuilding::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (m_iBuildingState != STATE_Hidden) {
        if (APlayerManager::ms_pSingleton->GetCharacterInRange(GetPosition(), m_fInteractionRadius, TTRUE) != TNULL) {
            if (!m_bPlayerNear) {
                TINT iDescription;
                AMessageBox *pPopup = AMessageBox::ms_pSingleton;
                if (m_iBuildingState == STATE_Normal && m_iInteractionType != INTERACTIONTYPE_Trophies)
                    iDescription = m_iDescription;
                else
                    iDescription = m_iUpgradedDescription;
                pPopup->ShowText(iDescription, GetData()->m_fDescriptionTime);
            } else {
                AMessageBox::ms_pSingleton->m_fTime = GetData()->m_fDescriptionTime;
            }
            m_bPlayerNear = TTRUE;
        } else {
            m_bPlayerNear = TFALSE;
        }
    }
}

void APropHUBBuilding::OnLODChanging(TINT a_iLOD) {}

// Left out by the linker; its constant is still there.
static TSTRIPPED TFLOAT APropHUBBuilding_Stripped() { return -1.0f; }
