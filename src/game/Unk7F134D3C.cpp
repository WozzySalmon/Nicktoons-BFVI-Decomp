// APropHUBBuilding, a building of the base camp: it shows what it is when a
// player comes near, and opens a menu or a level.
#include <new>
#include "toshi/TStringManager.h"

// The compiler puts this string before those of the files below.
inline TBOOL IsStringEmpty(const TCHAR *a_szString) { return TStringManager::String8Compare(a_szString, "", -1) == 0; }

#include "toshi/TTextureNames.h"
#include "game/AArtMenuState.h"
#include "game/AConfirmLoadLevelState.h"
#include "game/ACutSceneBrowserState.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityParams.h"
#include "game/AProp.h"
#include "game/ATrophyViewerState.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F087668.h"
#include "game/TUnk80135248.h"
#include "game/TUnk8013558C.h"
#include "game/TUnkStateMgr.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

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
        INTERACTIONTYPE_Bonus1 = 0, // to 8 for the ninth
        INTERACTIONTYPE_Art = 12,
        INTERACTIONTYPE_CutScenes = 13,
        INTERACTIONTYPE_Trophies = 14
    };

    // The building's settings.
    struct Data {
        TINT m_iUnk00;
        TFLOAT m_fDescriptionTime; // 0x4
    };

    APropHUBBuilding();
    virtual ~APropHUBBuilding();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iUnk);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL Unk7F0C2990();
    virtual TFLOAT Unk7F0C29A0();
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

inline TBOOL APropHUBBuilding::Unk7F0C2990()
{
    return m_iBuildingState == STATE_Upgraded || m_iInteractionType == INTERACTIONTYPE_Trophies;
}

inline TFLOAT APropHUBBuilding::Unk7F0C29A0()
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
    a_pProperties->Unk7F0C91C0(&m_szUpgradedMesh, "Mesh2");
    a_pProperties->Unk7F0C91C0(&m_aszEvents[0], "GameEvent1");
    a_pProperties->Unk7F0C91C0(&m_aszEvents[1], "GameEvent2");
    a_pProperties->Unk7F0C91C0(&m_aszEvents[2], "GameEvent3");
    a_pProperties->Unk7F0C91C0(&m_aszEvents[3], "GameEvent4");
    a_pProperties->Unk7F0C91C0(&m_szLevelDependency, "LevelCompleteDependency");
    a_pProperties->Unk7F0C908C(&m_iInteractionType, "InteractionType");
    a_pProperties->Unk7F0C90AC(&m_fInteractionRadius, "InteractionRadius");
    const TCHAR *szID;
    if (a_pProperties->Unk7F0C910C(&szID, "DescriptionID")) {
        m_iDescription = lbl_801352C0->GetStringID(szID);
        m_iDescription = TMath::Max(0, m_iDescription);
    }
    if (a_pProperties->Unk7F0C910C(&szID, "UpgradedDescriptionID")) {
        m_iUpgradedDescription = lbl_801352C0->GetStringID(szID);
        m_iUpgradedDescription = TMath::Max(1, m_iUpgradedDescription);
    }

    TUnk7F086C1C *pLevels = lbl_801352C8;
    if (!IsStringEmpty(m_szLevelDependency)) {
        if (!pLevels->IsLevelDone(TString8(m_szLevelDependency)))
            m_iBuildingState = STATE_Hidden;
    } else {
        m_iBuildingState = STATE_Normal;
    }

    TBOOL bUpgraded = TTRUE;
    for (TINT i = 0; i < NUM_EVENTS; i++)
        bUpgraded = bUpgraded && pLevels->Unk7F08AE44(m_aszEvents[i]);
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
        Unk7F0C2134(0);
        GetCollisionObject()->m_iUnk8C = 0;
    }
    AProp::PostCreate();
}

void APropHUBBuilding::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iUnk0 != 2)
        return;

    lbl_801351C8->Unk7F04640C();
    TString8 strLevel;
    switch (m_iInteractionType) {
    case 0: strLevel = "BON1"; break;
    case 1: strLevel = "BON2"; break;
    case 2: strLevel = "BON3"; break;
    case 3: strLevel = "BON4"; break;
    case 4: strLevel = "BON5"; break;
    case 5: strLevel = "BON6"; break;
    case 6: strLevel = "BON7"; break;
    case 7: strLevel = "BON8"; break;
    case 8: strLevel = "BON9"; break;
    case 9: strLevel = "A1L5"; break;
    case 10: strLevel = "A2L4"; break;
    case 11: strLevel = "A3L3"; break;
    case INTERACTIONTYPE_Art: {
        lbl_800AD55C.Unk7F004CA0(1);
        AArtMenuState *pState = new (g_apPoolBlocks[0]) AArtMenuState();
        pState->Unk7F050CE4(0x11);
        return;
    }
    case INTERACTIONTYPE_CutScenes: {
        lbl_800AD55C.Unk7F004CA0(1);
        ACutSceneBrowserState *pState = new (g_apPoolBlocks[0]) ACutSceneBrowserState();
        pState->Unk7F050CE4(0x13);
        return;
    }
    case INTERACTIONTYPE_Trophies:
        lbl_800AD55C.Unk7F004CA0(1);
        lbl_801351C8->fn_7F0460C0(new (g_apPoolBlocks[0]) ATrophyViewerState());
        return;
    default:
        return;
    }
    TString8 &rLevel = strLevel;
    lbl_800AD55C.Unk7F004CA0(1);
    lbl_801351C8->fn_7F0460C0(new (g_apPoolBlocks[0]) AConfirmLoadLevelState(rLevel.m_pBuffer));
}

void APropHUBBuilding::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (m_iBuildingState != STATE_Hidden) {
        if (lbl_8013558C->Unk7F10E1D4(GetPosition(), m_fInteractionRadius, TTRUE) != TNULL) {
            if (!m_bPlayerNear) {
                TINT iDescription;
                TUnk80135248 *pPopup = lbl_80135248;
                if (m_iBuildingState == STATE_Normal && m_iInteractionType != INTERACTIONTYPE_Trophies)
                    iDescription = m_iDescription;
                else
                    iDescription = m_iUpgradedDescription;
                pPopup->Unk7F0765B8(iDescription, GetData()->m_fDescriptionTime);
            } else {
                lbl_80135248->m_fUnk26C = GetData()->m_fDescriptionTime;
            }
            m_bPlayerNear = TTRUE;
        } else {
            m_bPlayerNear = TFALSE;
        }
    }
}

void APropHUBBuilding::OnLODChanging(TINT a_iUnk) {}

// Left out by the linker; its constant is still there.
static TSTRIPPED TFLOAT APropHUBBuilding_Stripped() { return -1.0f; }
