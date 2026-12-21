// Stub written by tools/gen_class_stubs.py: only the registration of
// class AOptionsMenuState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TUnk7F072E50;

class TUnk7F05023C {
public:
    TINT m_iUnk0;             // 0x00
    TINT m_iUnk4;             // 0x04
    TINT m_iUnk8;             // 0x08
    TUINT8 m_aUnkC[0x84];     // 0x0c
    TINT m_iUnk90;            // 0x90
    TUnk7F072E50 *m_pUnk94;   // 0x94
    TINT m_iUnk98;            // 0x98

    void Unk7F050228();
    void Unk7F050D14(TINT a_iUnk4, TINT a_iUnk8);
    void Unk7F050D20(TINT a_iUnk4);
    void Unk7F050D28();
    void Unk7F050D40();
    void Unk7F050D58();
    void Unk7F050D6C();
    void Unk7F05100C();
    void Unk7F051124();
};

class TUnk7F072E50 {
public:
    TUINT8 m_aUnk[0x20];      // 0x00
    TINT m_iUnk20;            // 0x20
};

class ABaseMenuState : public TObject {
public:
    virtual ~ABaseMenuState();
    static TClass ms_oClass;

    void Unk7F050CE4(TINT a_iUnk);

    TUINT8 m_aUnk[0x15c4];    // 0x04
    TINT m_iUnk15C8;          // 0x15c8
};

class AMainMenuState : public ABaseMenuState {
public:
    AMainMenuState() __asm__("fn_7F04FD6C");
};

class AExtrasMenuState : public ABaseMenuState {
public:
    AExtrasMenuState() __asm__("fn_7F04CD8C");
};

class ACreditsMenuState : public ABaseMenuState {
public:
    ACreditsMenuState() __asm__("fn_7F049A8C");
    TUINT8 m_aUnkPad[0x1020];
};

class AInGamePauseState : public ABaseMenuState {
public:
    AInGamePauseState() __asm__("fn_7F04EB24");
    TUINT8 m_aUnkPad[0x7e4];
};

class ALoadGameMenuState : public ABaseMenuState {
public:
    ALoadGameMenuState() __asm__("fn_7F0587EC");
    TUINT8 m_aUnkPad[0x604];
};

class AInGameEnableAutosaveState : public ABaseMenuState {
public:
    AInGameEnableAutosaveState() __asm__("fn_7F0656F8");
};

class AInGameDisableAutosaveState : public ABaseMenuState {
public:
    AInGameDisableAutosaveState() __asm__("fn_7F065428");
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
    AReturnToBaseCampState() __asm__("fn_7F051500");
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
    AVideoMenuState() __asm__("fn_7F053DCC");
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
    ATestLevelSelectState() __asm__("fn_7F0522FC");
};

class AAct1MenuState : public ABaseMenuState {
public:
    AAct1MenuState() __asm__("fn_7F054210");
};

class AAct2MenuState : public ABaseMenuState {
public:
    AAct2MenuState() __asm__("__14AAct2MenuState");
};

class AAct3MenuState : public ABaseMenuState {
public:
    AAct3MenuState() __asm__("fn_7F054D3C");
};

class ABonus1MenuState : public ABaseMenuState {
public:
    ABonus1MenuState() __asm__("fn_7F05569C");
};

class ABonus2MenuState : public ABaseMenuState {
public:
    ABonus2MenuState() __asm__("fn_7F055D0C");
};

class TUnk7F043934 : public ABaseMenuState {
public:
    TUnk7F043934() __asm__("fn_7F043934");
};

class ANewGameMenuState : public ABaseMenuState {
public:
    ANewGameMenuState() __asm__("fn_7F0571F8");
    TUINT8 m_aUnkPad[0x604];
};

class APreNewGameMenuState : public ABaseMenuState {
public:
    APreNewGameMenuState() __asm__("fn_7F057F4C");
    TUINT8 m_aUnkPad[0x8];
};

class AConfirmCreateSaveGameMenuState : public ABaseMenuState {
public:
    AConfirmCreateSaveGameMenuState() __asm__("fn_7F05604C");
    TUINT8 m_aUnkPad[0x4];
};

class AChangedMemCardConfirmSaveMenuState : public ABaseMenuState {
public:
    AChangedMemCardConfirmSaveMenuState() __asm__("fn_7F0659B4");
};

class AConfirmSaveGameMenuState : public ABaseMenuState {
public:
    AConfirmSaveGameMenuState() __asm__("fn_7F0564E4");
    TUINT8 m_aUnkPad[0xc];
};

class ANewGameRestartMenuState : public ABaseMenuState {
public:
    ANewGameRestartMenuState() __asm__("fn_7F057604");
};

class ACreateSaveGameMenuState : public ABaseMenuState {
public:
    ACreateSaveGameMenuState() __asm__("fn_7F056864");
    TUINT8 m_aUnkPad[0xc];
};

class ANewGameSaveMenuState : public ABaseMenuState {
public:
    ANewGameSaveMenuState() __asm__("fn_7F057934");
    TUINT8 m_aUnkPad[0x14];
};

class AFailedAutosaveMenuState : public ABaseMenuState {
public:
    AFailedAutosaveMenuState() __asm__("__24AFailedAutosaveMenuState");
};

class APreLoadGameMenuState : public ABaseMenuState {
public:
    APreLoadGameMenuState() __asm__("fn_7F058F7C");
    TUINT8 m_aUnkPad[0x8];
};

class ANoUsedSlotsMenuState : public ABaseMenuState {
public:
    ANoUsedSlotsMenuState() __asm__("fn_7F058C7C");
};

class AChoosePlayersState : public ABaseMenuState {
public:
    AChoosePlayersState() __asm__("fn_7F047ED0");
    TUINT8 m_aUnkPad[0xc];
};

class ABonusLevelObjectiveMenuState : public ABaseMenuState {
public:
    ABonusLevelObjectiveMenuState() __asm__("fn_7F0599C8");
    TUINT8 m_aUnkPad[0x8];
};

class AOptionsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AOptionsMenuState();

    AOptionsMenuState() __asm__("fn_7F0511C0");
};

extern void *lbl_801351C8 __asm__("lbl_801351C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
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
        pState = new (lbl_801361A0) AMainMenuState();
        break;
    case 0x02:
        pState = new (lbl_801361A0) AOptionsMenuState();
        break;
    case 0x03:
        pState = new (lbl_801361A0) AExtrasMenuState();
        break;
    case 0x04:
        pState = new (lbl_801361A0) ACreditsMenuState();
        break;
    case 0x06:
        pState = new (lbl_801361A0) AInGamePauseState();
        break;
    case 0x01:
    case 0x08:
        pState = new (lbl_801361A0) ALoadGameMenuState();
        break;
    case 0x09:
        pState = new (lbl_801361A0) AInGameEnableAutosaveState();
        break;
    case 0x0a:
        pState = new (lbl_801361A0) AInGameDisableAutosaveState();
        break;
    case 0x0b:
        pState = new (lbl_801361A0) ACheckAutosaveMenuState();
        break;
    case 0x0c:
        pState = new (lbl_801361A0) AInGameQuitState();
        break;
    case 0x0d:
        pState = new (lbl_801361A0) AInGameLeaveState();
        break;
    case 0x0e:
        pState = new (lbl_801361A0) AReturnToBaseCampState();
        break;
    case 0x07:
    case 0x0f:
        pState = new (lbl_801361A0) AAudioSettingsMenuState();
        break;
    case 0x10:
        pState = new (lbl_801361A0) AControllerHelpMenuState();
        break;
    case 0x11:
        pState = new (lbl_801361A0) AArtMenuState();
        break;
    case 0x12:
        pState = new (lbl_801361A0) AVideoMenuState();
        break;
    case 0x15:
        pState = new (lbl_801361A0) ACheatsEntryMenuState();
        break;
    case 0x14:
    case 0x16:
        pState = new (lbl_801361A0) ACheatsMenuState();
        break;
    case 0x1c:
        pState = new (lbl_801361A0) AArtistMenuState();
        break;
    case 0x1d:
        pState = new (lbl_801361A0) ATestLevelSelectState();
        break;
    case 0x17:
    case 0x2e:
        pState = new (lbl_801361A0) AAct1MenuState();
        break;
    case 0x18:
    case 0x2f:
        pState = new (lbl_801361A0) AAct2MenuState();
        break;
    case 0x19:
    case 0x30:
        pState = new (lbl_801361A0) AAct3MenuState();
        break;
    case 0x1a:
    case 0x31:
        pState = new (lbl_801361A0) ABonus1MenuState();
        break;
    case 0x1b:
    case 0x32:
        pState = new (lbl_801361A0) ABonus2MenuState();
        break;
    case 0x33:
        pState = new (lbl_801361A0) TUnk7F043934();
        break;
    case 0x1f:
        pState = new (lbl_801361A0) ANewGameMenuState();
        break;
    case 0x20:
        pState = new (lbl_801361A0) APreNewGameMenuState();
        break;
    case 0x21:
        pState = new (lbl_801361A0) AConfirmCreateSaveGameMenuState();
        break;
    case 0x22:
        pState = new (lbl_801361A0) AChangedMemCardConfirmSaveMenuState();
        break;
    case 0x23:
        pState = new (lbl_801361A0) AConfirmSaveGameMenuState();
        break;
    case 0x26:
        pState = new (lbl_801361A0) ANewGameRestartMenuState();
        break;
    case 0x24:
        pState = new (lbl_801361A0) ACreateSaveGameMenuState();
        break;
    case 0x25:
        pState = new (lbl_801361A0) ANewGameSaveMenuState();
        break;
    case 0x27:
        pState = new (lbl_801361A0) AFailedAutosaveMenuState();
        break;
    case 0x28:
        pState = new (lbl_801361A0) APreLoadGameMenuState();
        break;
    case 0x2b:
        pState = new (lbl_801361A0) ANoUsedSlotsMenuState();
        break;
    case 0x2c:
        pState = new (lbl_801361A0) AChoosePlayersState();
        break;
    case 0x2d:
        pState = new (lbl_801361A0) AChoosePlayersState();
        break;
    case 0x35:
        pState = new (lbl_801361A0) ABonusLevelObjectiveMenuState();
        break;
    }
    pState->Unk7F050CE4(a_iId);
}
