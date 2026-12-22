// Unit 0x7F03D404-0x7F03D8DC: AConfirmLoadLevelState.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F086C1C.h"

class AInGameState {
public:
    static TClass ms_oClass;
};

class AConfirmLoadLevelState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AConfirmLoadLevelState();
    AConfirmLoadLevelState(const TCHAR *a_szLevel);
    virtual ~AConfirmLoadLevelState();

    virtual TBOOL Unk7F045AFC();
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT Unk7F045B0C();

    TString8 m_oUnk15CC; // 0x15CC: the level's name
};

// The localised texts.
class TUnk7F18EC00 {
public:
    const TWCHAR *Unk7F18ECE0(TINT a_iId) __asm__("fn_7F18ECE0");
};

struct TUnk80135224Data {
    TUINT8 m_aUnk00[0x34];
    TUINT8 m_aUnk34[0x10C - 0x34];
    TUINT8 m_aUnk10C[0x374 - 0x10C];
    TUINT8 m_aUnk374[0x3EC - 0x374];
    TUINT8 m_aUnk3EC[0x580 - 0x3EC];
    TUINT8 m_aUnk580[4];
};

struct TUnk80135224 {
    TUINT8 m_aUnk[0x58];
    TUnk80135224Data *m_pUnk58;
};

struct TUnk7F03D638Key {
    TUINT32 m_uiUnk0;
    TUINT32 m_uiUnk4;
};

struct TUnk80135098 {
    TUINT8 m_aUnk[0x138];
    TUnk7F03D638Key m_oUnk138;
};

// The stack of game states.
class TUnk801351C8 {
public:
    AGameState *Unk7F04640C() __asm__("fn_7F04640C");
    void Unk7F046234() __asm__("fn_7F046234");
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk801351C8 *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TClass *AConfirmLoadLevelState::GetClass() const { return &ms_oClass; }
TObject *AConfirmLoadLevelState::CreateTObject() { return (TObject *)new AConfirmLoadLevelState(); }
TObject *AConfirmLoadLevelState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmLoadLevelState(); }
void AConfirmLoadLevelState::InitialiseClass() {}
void AConfirmLoadLevelState::DeinitialiseClass() {}
TClass AConfirmLoadLevelState::ms_oClass("AConfirmLoadLevelState", &ABaseMenuState::ms_oClass, AConfirmLoadLevelState::CreateTObject, AConfirmLoadLevelState::CreateTObjectInPlace,
                       AConfirmLoadLevelState::InitialiseClass, AConfirmLoadLevelState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmLoadLevelState), 4);

AConfirmLoadLevelState::AConfirmLoadLevelState() {}

AConfirmLoadLevelState::AConfirmLoadLevelState(const TCHAR *a_szLevel)
    : m_oUnk15CC(a_szLevel)
{
}

AConfirmLoadLevelState::~AConfirmLoadLevelState() {}

void AConfirmLoadLevelState::OnInsertion()
{
    const TWCHAR *wszTitle = lbl_80135774->Unk7F18ECE0(0x10);
    const TWCHAR *wszYes = lbl_80135774->Unk7F18ECE0(0x31);
    const TWCHAR *wszNo = lbl_80135774->Unk7F18ECE0(0x32);
    m_oUnk2C.Unk7F06BA6C(wszTitle, &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(wszYes, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(wszNo, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmLoadLevelState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        ABaseMenuState::OnRemoval();

        TUnk7F03D638Key oZero;
        oZero.m_uiUnk0 = 0;
        oZero.m_uiUnk4 = 0;
        lbl_80135098->m_oUnk138 = oZero;

        TUnk7F086C1C *pUnk = lbl_801352C8;
        if (!pUnk->Unk7F089E9C() && !pUnk->Unk7F08A040())
            lbl_801351E8->Unk7F050D14(1, 0);
        pUnk->Unk7F08A7E8(0);
        pUnk->Unk7F08826C();

        // Leave every state above the game itself.
        TUnk801351C8 *pStates = lbl_801351C8;
        AGameState *pState = pStates->Unk7F04640C();
        while (!pState->IsA(&AInGameState::ms_oClass)) {
            pStates->Unk7F046234();
            pState = pStates->Unk7F04640C();
        }
        lbl_801352C8->Unk7F088770(m_oUnk15CC, 1);
        return;
    }
    case 1:
        Unk7F044DEC();
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}

void AConfirmLoadLevelState::OnActivate()
{
    ABaseMenuState::OnActivate();
    lbl_801351E8->Unk7F051010(0x3F);
    lbl_801351E8->Unk7F050EAC();
}

void AConfirmLoadLevelState::OnDeactivate()
{
    lbl_801351E8->Unk7F050E54();
    ABaseMenuState::OnDeactivate();
}

inline TBOOL AConfirmLoadLevelState::Unk7F045AFC()
{
    return TTRUE;
}

inline TINT AConfirmLoadLevelState::Unk7F045B0C()
{
    return TTRUE;
}
