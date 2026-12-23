// ACheatsMenuState, the menu that turns the cheats on and off, and
// CheatTrySavingState, which saves after that.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACheatsEntryMenuState.h"
#include "game/ACheatsMenuState.h"
#include "game/PoolBlocks.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F021D00.h"
#include "game/TUnk7F02EB14.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F06ListItem.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"
#include "toshi/TUtil.h"

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");
extern TUnk7F0A7C60 *lbl_800AD584[] __asm__("lbl_800AD584");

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

CheatTrySavingState::CheatTrySavingState(ACheatsMenuState *a_pMenu) : SaveLoadSKU(lbl_800AD584[0], TTRUE)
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
    void *pText0 = lbl_80135774->Unk7F18ECE0(0x72);
    void *pText1 = lbl_80135774->Unk7F18ECE0(0x73);
    void *pText2 = lbl_80135774->Unk7F18ECE0(0x74);
    void *pText3 = lbl_80135774->Unk7F18ECE0(0x42);
    void *pText4 = lbl_80135774->Unk7F18ECE0(0x3F);

    m_oUnk2C.Unk7F06BA6C(pText0, lbl_80135224->m_pUnk58->m_aUnk34);

    for (TINT i = 0; i < NUM_CHEATS; i++) {
        if (lbl_801350EC->Unk7F021DA0(i) == 1) {
            TINT iTextId = lbl_801350EC->Unk7F021D90(i);
            void *pText = lbl_80135774->Unk7F18ECE0(iTextId);
            m_apItems[i] = m_oUnk2C.Unk7F06BB7C(pText, TTRUE, lbl_80135224->m_pUnk58->m_aUnk244, lbl_80135224->m_pUnk58->m_aUnk33C);
            m_apItems[i]->Unk7F06E0A4(pText3, TTRUE);
            m_apItems[i]->Unk7F06E0A4(pText4, TTRUE);
            TINT iValue = GetChoice(lbl_801350EC->Unk7F021DB0(i));
            m_apItems[i]->m_oUnk4BC.Unk7F06B25C(iValue);
        } else {
            TUnk7F0683D0 *pItem = m_oUnk2C.Unk7F06B9DC(pText1, lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk10C);
            pItem->SetEnabled(TFALSE);
        }
    }

    m_oUnk2C.Unk7F06B9DC(pText2, lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk3EC, lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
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
            TUnk7F06ListItem *pItem = m_apItems[i];
            if (pItem) {
                TINT iOn = GetOn(pItem->GetCurrent());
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
    if (m_oUnk2C.Unk7F06CBE0() == 1)
        m_iUnk159C = m_oUnk2C.GetUnk140();
    if (m_iUnk159C > -1) {
        if (m_iUnk159C == 5)
            return TTRUE;
        CheatTrySavingState *pState = new CheatTrySavingState(this);
        pState->Unk17();
        lbl_801351C8->fn_7F0460C0(pState);
        m_iSaveState = 2;
        return TFALSE;
    }
    m_oUnk15A0.Unk7F008E50(a_fDeltaTime);
    if (m_iUnk15C0 == 0 && m_oUnk15A0.Unk7F0097D0(0) != 0) {
        m_oUnk2C.Unk7F06C534();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ACheatsMenuState::OnSaved(TBOOL a_bDone)
{
    if (a_bDone == TTRUE) {
        lbl_80135138->m_iUnk74 = a_bDone;
        m_iSaveState = a_bDone;
    } else {
        m_iSaveState = 0;
    }
}
