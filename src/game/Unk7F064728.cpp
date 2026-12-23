// ACheatsMenuState, the menu that turns the cheats on and off, and
// CheatTrySavingState, which saves after that.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AApplication.h"
#include "game/ACheatsEntryMenuState.h"
#include "game/ACheatsMenuState.h"
#include "game/PoolBlocks.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F021D00.h"
#include "game/ARenderer.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F06E174.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"
#include "toshi/TUtil.h"


class CheatTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    CheatTrySavingState(ACheatsMenuState *a_pMenu);
    virtual ~CheatTrySavingState() {}

    virtual void OnRemoval();

    ACheatsMenuState *m_pMenu; // 0x2D4
};

TDEFINE_CLASS(ACheatsMenuState, ABaseMenuState, 0x10000, 4);
TDEFINE_CLASS_NORUNTIME(CheatTrySavingState, SaveLoadSKU, 0x10000, 1);

CheatTrySavingState::CheatTrySavingState(ACheatsMenuState *a_pMenu) : SaveLoadSKU(g_oTheApp.m_pUnk28, TTRUE)
{
    m_pMenu = a_pMenu;
}

void CheatTrySavingState::OnRemoval()
{
    TBOOL bDone = TFALSE;
    switch (Unk26()) {
    case -6:
    case -5:
    case -4:
    case -1:
    case 0:
    case 1:
        bDone = TTRUE;
        break;
    }
    m_pMenu->OnSaved(bDone);
    SaveLoadSKU::OnRemoval();
}

ACheatsMenuState::ACheatsMenuState()
{
    m_iSaveState = 0;
    ClearItems();
}

ACheatsMenuState::~ACheatsMenuState() {}

void ACheatsMenuState::OnInsertion()
{
    const TWCHAR *pText0 = T2Locale::ms_pSingleton->GetString(0x72);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(0x73);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(0x74);
    const TWCHAR *pText3 = T2Locale::ms_pSingleton->GetString(0x42);
    const TWCHAR *pText4 = T2Locale::ms_pSingleton->GetString(0x3F);

    m_oUnk2C.AddText(pText0, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);

    for (TINT i = 0; i < NUM_CHEATS; i++) {
        if (lbl_801350EC->Unk7F021DA0(i) == 1) {
            TINT iTextId = lbl_801350EC->Unk7F021D90(i);
            const TWCHAR *pText = T2Locale::ms_pSingleton->GetString(iTextId);
            m_apItems[i] = m_oUnk2C.AddChoice(pText, TTRUE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk244, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk33C);
            m_apItems[i]->AddValue(pText3, TTRUE);
            m_apItems[i]->AddValue(pText4, TTRUE);
            TINT iValue = GetChoice(lbl_801350EC->Unk7F021DB0(i));
            m_apItems[i]->m_oValues.Choose(iValue);
        } else {
            TUnk7F0683D0 *pItem = m_oUnk2C.AddButton(pText1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
            pItem->SetEnabled(TFALSE);
        }
    }

    m_oUnk2C.AddButton(pText2, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ACheatsMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        for (TINT i = 0; i < NUM_CHEATS; i++) {
            TUnk7F06DE8C *pItem = m_apItems[i];
            if (pItem) {
                TINT iOn = GetOn(pItem->m_oValues.GetChosen());
                lbl_801350EC->Unk7F021D1C(i, iOn);
            }
        }
        Unk7F044DEC();
        break;
    case 5: {
        ACheatsEntryMenuState *pMenu = new (g_apPoolBlocks[0]) ACheatsEntryMenuState();
        pMenu->Unk7F050CE4(0x15);
        break;
    }
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}

void ACheatsMenuState::ClearItems()
{
    TUtil::MemClear(m_apItems, sizeof(m_apItems));
}

TINT ACheatsMenuState::GetChoice(TINT a_iOn)
{
    if (a_iOn == 1)
        return 0;
    return 1;
}

TINT ACheatsMenuState::GetOn(TINT a_iChoice)
{
    switch (a_iChoice) {
    case 0:
        return 1;
    case 1:
        return 0;
    default:
        return 0;
    }
}

TBOOL ACheatsMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iSaveState == 1)
        return TTRUE;
    if (m_oUnk2C.IsPressed() == 1)
        m_iUnk159C = m_oUnk2C.GetPressed();
    if (m_iUnk159C > -1) {
        if (m_iUnk159C == 5)
            return TTRUE;
        CheatTrySavingState *pState = new CheatTrySavingState(this);
        pState->Unk17();
        TUnkStateMgr::ms_pSingleton->PushState(pState);
        m_iSaveState = 2;
        return TFALSE;
    }
    m_oUnk15A0.Unk7F008E50(a_fDeltaTime);
    if (m_iUnk15C0 == 0 && m_oUnk15A0.Unk7F0097D0(0) != 0) {
        m_oUnk2C.PlayBackSound();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ACheatsMenuState::OnSaved(TBOOL a_bDone)
{
    if (a_bDone == TTRUE) {
        ARenderer::ms_pSingleton->m_bSkipFrame = a_bDone;
        m_iSaveState = a_bDone;
    } else {
        m_iSaveState = 0;
    }
}
