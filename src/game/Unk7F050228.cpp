// Registers class AOptionsMenuState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/TUnk7F05023C.h"
#include "game/ABaseMenuState.h"
#include "game/PoolBlocks.h"

class TUnk7F072E50;

class TUnk7F072E50 {
public:
    TUINT8 m_aUnk[0x20];      // 0x00
    TINT m_iUnk20;            // 0x20
};

class AMainMenuState : public ABaseMenuState {
public:
    AMainMenuState() __asm__("__14AMainMenuState");
};

class AExtrasMenuState : public ABaseMenuState {
public:
    AExtrasMenuState() __asm__("__16AExtrasMenuState");
};

class ACreditsMenuState : public ABaseMenuState {
public:
    ACreditsMenuState() __asm__("fn_7F049A8C");
    TUINT8 m_aUnkPad[0x1020];
};

class AInGamePauseState : public ABaseMenuState {
public:
    AInGamePauseState() __asm__("__17AInGamePauseState");
    TUINT8 m_aUnkPad[0x7e4];
};

class ALoadGameMenuState : public ABaseMenuState {
public:
    ALoadGameMenuState() __asm__("__18ALoadGameMenuState");
    TUINT8 m_aUnkPad[0x604];
};

class AInGameEnableAutosaveState : public ABaseMenuState {
public:
    AInGameEnableAutosaveState() __asm__("__26AInGameEnableAutosaveState");
};

class AInGameDisableAutosaveState : public ABaseMenuState {
public:
    AInGameDisableAutosaveState() __asm__("__27AInGameDisableAutosaveState");
    TUINT8 m_aUnkPad[0x4];
};

class ACheckAutosaveMenuState : public ABaseMenuState {
public:
    ACheckAutosaveMenuState() __asm__("fn_7F065014");
    TUINT8 m_aUnkPad[0x4];
};

class AInGameQuitState : public ABaseMenuState {
public:
    AInGameQuitState() __asm__("fn_7F04F9BC");
};

class AInGameLeaveState : public ABaseMenuState {
public:
    AInGameLeaveState() __asm__("__17AInGameLeaveState");
};

class AReturnToBaseCampState : public ABaseMenuState {
public:
    AReturnToBaseCampState() __asm__("__22AReturnToBaseCampState");
};

class AAudioSettingsMenuState : public ABaseMenuState {
public:
    AAudioSettingsMenuState() __asm__("__23AAudioSettingsMenuState");
    TUINT8 m_aUnkPad[0x34];
};

class AControllerHelpMenuState : public ABaseMenuState {
public:
    AControllerHelpMenuState() __asm__("fn_7F04888C");
    TUINT8 m_aUnkPad[0x214];
};

class AArtMenuState : public ABaseMenuState {
public:
    AArtMenuState() __asm__("fn_7F046CF4");
    TUINT8 m_aUnkPad[0xb0];
};

class AVideoMenuState : public ABaseMenuState {
public:
    AVideoMenuState() __asm__("__15AVideoMenuState");
    TUINT8 m_aUnkPad[0x40];
};

class ACheatsMenuState : public ABaseMenuState {
public:
    ACheatsMenuState() __asm__("fn_7F064888");
    TUINT8 m_aUnkPad[0x18];
};

class ACheatsEntryMenuState : public ABaseMenuState {
public:
    ACheatsEntryMenuState() __asm__("fn_7F064410");
    TUINT8 m_aUnkPad[0x9ca8];
};

class AArtistMenuState : public ABaseMenuState {
public:
    AArtistMenuState() __asm__("fn_7F0551EC");
};

class ATestLevelSelectState : public ABaseMenuState {
public:
    ATestLevelSelectState() __asm__("__21ATestLevelSelectState");
};

class AAct1MenuState : public ABaseMenuState {
public:
    AAct1MenuState() __asm__("__14AAct1MenuState");
};

class AAct2MenuState : public ABaseMenuState {
public:
    AAct2MenuState() __asm__("__14AAct2MenuState");
};

class AAct3MenuState : public ABaseMenuState {
public:
    AAct3MenuState() __asm__("__14AAct3MenuState");
};

class ABonus1MenuState : public ABaseMenuState {
public:
    ABonus1MenuState() __asm__("__16ABonus1MenuState");
};

class ABonus2MenuState : public ABaseMenuState {
public:
    ABonus2MenuState() __asm__("__16ABonus2MenuState");
};

class TUnk7F043934 : public ABaseMenuState {
public:
    TUnk7F043934() __asm__("__12TUnk7F043934");
};

class ANewGameMenuState : public ABaseMenuState {
public:
    ANewGameMenuState() __asm__("__17ANewGameMenuState");
    TUINT8 m_aUnkPad[0x604];
};

class APreNewGameMenuState : public ABaseMenuState {
public:
    APreNewGameMenuState() __asm__("__20APreNewGameMenuState");
    TUINT8 m_aUnkPad[0x8];
};

class AConfirmCreateSaveGameMenuState : public ABaseMenuState {
public:
    AConfirmCreateSaveGameMenuState() __asm__("__31AConfirmCreateSaveGameMenuState");
    TUINT8 m_aUnkPad[0x4];
};

class AChangedMemCardConfirmSaveMenuState : public ABaseMenuState {
public:
    AChangedMemCardConfirmSaveMenuState() __asm__("__35AChangedMemCardConfirmSaveMenuState");
};

class AConfirmSaveGameMenuState : public ABaseMenuState {
public:
    AConfirmSaveGameMenuState() __asm__("__25AConfirmSaveGameMenuState");
    TUINT8 m_aUnkPad[0xc];
};

class ANewGameRestartMenuState : public ABaseMenuState {
public:
    ANewGameRestartMenuState() __asm__("__24ANewGameRestartMenuState");
};

class ACreateSaveGameMenuState : public ABaseMenuState {
public:
    ACreateSaveGameMenuState() __asm__("__24ACreateSaveGameMenuState");
    TUINT8 m_aUnkPad[0xc];
};

class ANewGameSaveMenuState : public ABaseMenuState {
public:
    ANewGameSaveMenuState() __asm__("__21ANewGameSaveMenuState");
    TUINT8 m_aUnkPad[0x14];
};

class AFailedAutosaveMenuState : public ABaseMenuState {
public:
    AFailedAutosaveMenuState() __asm__("__24AFailedAutosaveMenuState");
};

class APreLoadGameMenuState : public ABaseMenuState {
public:
    APreLoadGameMenuState() __asm__("__21APreLoadGameMenuState");
    TUINT8 m_aUnkPad[0x8];
};

class ANoUsedSlotsMenuState : public ABaseMenuState {
public:
    ANoUsedSlotsMenuState() __asm__("__21ANoUsedSlotsMenuState");
};

class AChoosePlayersState : public ABaseMenuState {
public:
    AChoosePlayersState() __asm__("__19AChoosePlayersState");
    TUINT8 m_aUnkPad[0xc];
};

class ABonusLevelObjectiveMenuState : public ABaseMenuState {
public:
    ABonusLevelObjectiveMenuState() __asm__("__29ABonusLevelObjectiveMenuState");
    TUINT8 m_aUnkPad[0x8];
};

class AOptionsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AOptionsMenuState();

    AOptionsMenuState() __asm__("fn_7F0511C0");
};

extern void *lbl_801351C8 __asm__("lbl_801351C8");
void fn_7F0460C0(void *a_pUnk, void *a_pState) __asm__("fn_7F0460C0");
void fn_7F073294(TUnk7F072E50 *a_pUnk) __asm__("fn_7F073294");
void fn_7F05043C(TINT a_iId) __asm__("fn_7F05043C");

TClass *AOptionsMenuState::GetClass() const { return &ms_oClass; }
TObject *AOptionsMenuState::CreateTObject() { return (TObject *)new AOptionsMenuState(); }
TObject *AOptionsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOptionsMenuState(); }
void AOptionsMenuState::InitialiseClass() {}
void AOptionsMenuState::DeinitialiseClass() {}
TClass AOptionsMenuState::ms_oClass("AOptionsMenuState", &ABaseMenuState::ms_oClass, AOptionsMenuState::CreateTObject, AOptionsMenuState::CreateTObjectInPlace,
                       AOptionsMenuState::InitialiseClass, AOptionsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AOptionsMenuState), 4);

AOptionsMenuState::~AOptionsMenuState() {}

void ABaseMenuState::Unk7F050CE4(TINT a_iUnk)
{
    m_iUnk15C8 = a_iUnk;
    fn_7F0460C0(lbl_801351C8, this);
}

void TUnk7F05023C::Unk7F050228()
{
    m_iUnk0 = 0;
    m_iUnk4 = 2;
}

void TUnk7F05023C::Unk7F050D14(TINT a_iUnk4, TINT a_iUnk8)
{
    m_iUnk4 = a_iUnk4;
    m_iUnk8 = a_iUnk8;
}

void TUnk7F05023C::Unk7F050D20(TINT a_iUnk4)
{
    m_iUnk4 = a_iUnk4;
}

void TUnk7F05023C::Unk7F050D28()
{
    m_iUnk90 = 1;
    m_iUnk98 = 1;
    m_pUnk94->m_iUnk20 = 1;
}

void TUnk7F05023C::Unk7F050D40()
{
    m_iUnk90 = 0;
    m_iUnk98 = 0;
    m_pUnk94->m_iUnk20 = 0;
}

void TUnk7F05023C::Unk7F050D58()
{
    m_iUnk90 = 1;
    m_pUnk94->m_iUnk20 = 1;
}

void TUnk7F05023C::Unk7F050D6C()
{
    m_iUnk90 = 0;
    m_pUnk94->m_iUnk20 = 0;
}

void TUnk7F05023C::Unk7F05100C()
{
}

void TUnk7F05023C::Unk7F051124()
{
    if (m_pUnk94 != TNULL)
        fn_7F073294(m_pUnk94);
}

void fn_7F05043C(TINT a_iId)
{
    ABaseMenuState *pState = TNULL;
    switch (a_iId) {
    case 0x00:
        pState = new (g_apPoolBlocks[0]) AMainMenuState();
        break;
    case 0x02:
        pState = new (g_apPoolBlocks[0]) AOptionsMenuState();
        break;
    case 0x03:
        pState = new (g_apPoolBlocks[0]) AExtrasMenuState();
        break;
    case 0x04:
        pState = new (g_apPoolBlocks[0]) ACreditsMenuState();
        break;
    case 0x06:
        pState = new (g_apPoolBlocks[0]) AInGamePauseState();
        break;
    case 0x01:
    case 0x08:
        pState = new (g_apPoolBlocks[0]) ALoadGameMenuState();
        break;
    case 0x09:
        pState = new (g_apPoolBlocks[0]) AInGameEnableAutosaveState();
        break;
    case 0x0a:
        pState = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
        break;
    case 0x0b:
        pState = new (g_apPoolBlocks[0]) ACheckAutosaveMenuState();
        break;
    case 0x0c:
        pState = new (g_apPoolBlocks[0]) AInGameQuitState();
        break;
    case 0x0d:
        pState = new (g_apPoolBlocks[0]) AInGameLeaveState();
        break;
    case 0x0e:
        pState = new (g_apPoolBlocks[0]) AReturnToBaseCampState();
        break;
    case 0x07:
    case 0x0f:
        pState = new (g_apPoolBlocks[0]) AAudioSettingsMenuState();
        break;
    case 0x10:
        pState = new (g_apPoolBlocks[0]) AControllerHelpMenuState();
        break;
    case 0x11:
        pState = new (g_apPoolBlocks[0]) AArtMenuState();
        break;
    case 0x12:
        pState = new (g_apPoolBlocks[0]) AVideoMenuState();
        break;
    case 0x15:
        pState = new (g_apPoolBlocks[0]) ACheatsEntryMenuState();
        break;
    case 0x14:
    case 0x16:
        pState = new (g_apPoolBlocks[0]) ACheatsMenuState();
        break;
    case 0x1c:
        pState = new (g_apPoolBlocks[0]) AArtistMenuState();
        break;
    case 0x1d:
        pState = new (g_apPoolBlocks[0]) ATestLevelSelectState();
        break;
    case 0x17:
    case 0x2e:
        pState = new (g_apPoolBlocks[0]) AAct1MenuState();
        break;
    case 0x18:
    case 0x2f:
        pState = new (g_apPoolBlocks[0]) AAct2MenuState();
        break;
    case 0x19:
    case 0x30:
        pState = new (g_apPoolBlocks[0]) AAct3MenuState();
        break;
    case 0x1a:
    case 0x31:
        pState = new (g_apPoolBlocks[0]) ABonus1MenuState();
        break;
    case 0x1b:
    case 0x32:
        pState = new (g_apPoolBlocks[0]) ABonus2MenuState();
        break;
    case 0x33:
        pState = new (g_apPoolBlocks[0]) TUnk7F043934();
        break;
    case 0x1f:
        pState = new (g_apPoolBlocks[0]) ANewGameMenuState();
        break;
    case 0x20:
        pState = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        break;
    case 0x21:
        pState = new (g_apPoolBlocks[0]) AConfirmCreateSaveGameMenuState();
        break;
    case 0x22:
        pState = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
        break;
    case 0x23:
        pState = new (g_apPoolBlocks[0]) AConfirmSaveGameMenuState();
        break;
    case 0x26:
        pState = new (g_apPoolBlocks[0]) ANewGameRestartMenuState();
        break;
    case 0x24:
        pState = new (g_apPoolBlocks[0]) ACreateSaveGameMenuState();
        break;
    case 0x25:
        pState = new (g_apPoolBlocks[0]) ANewGameSaveMenuState();
        break;
    case 0x27:
        pState = new (g_apPoolBlocks[0]) AFailedAutosaveMenuState();
        break;
    case 0x28:
        pState = new (g_apPoolBlocks[0]) APreLoadGameMenuState();
        break;
    case 0x2b:
        pState = new (g_apPoolBlocks[0]) ANoUsedSlotsMenuState();
        break;
    case 0x2c:
        pState = new (g_apPoolBlocks[0]) AChoosePlayersState();
        break;
    case 0x2d:
        pState = new (g_apPoolBlocks[0]) AChoosePlayersState();
        break;
    case 0x35:
        pState = new (g_apPoolBlocks[0]) ABonusLevelObjectiveMenuState();
        break;
    }
    pState->Unk7F050CE4(a_iId);
}
