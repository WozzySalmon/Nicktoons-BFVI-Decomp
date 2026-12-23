// Unit 0x7F047E60-0x7F0482CC: AChoosePlayersState, which asks for one or two players.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F086C1C.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"

// Which asks for one or two players.
class AChoosePlayersState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AChoosePlayersState();
    virtual ~AChoosePlayersState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    TUnk7F0683D0 *m_pOne;   // 0x15CC
    TUnk7F0683D0 *m_pTwo;   // 0x15D0: off while there is one controller
    TINT m_iPlayers;        // 0x15D4
};

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TClass *AChoosePlayersState::GetClass() const { return &ms_oClass; }
TObject *AChoosePlayersState::CreateTObject() { return (TObject *)new AChoosePlayersState(); }
TObject *AChoosePlayersState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AChoosePlayersState(); }
void AChoosePlayersState::InitialiseClass() {}
void AChoosePlayersState::DeinitialiseClass() {}
TClass AChoosePlayersState::ms_oClass("AChoosePlayersState", &ABaseMenuState::ms_oClass, AChoosePlayersState::CreateTObject, AChoosePlayersState::CreateTObjectInPlace,
                       AChoosePlayersState::InitialiseClass, AChoosePlayersState::DeinitialiseClass, 0x10000,
                       sizeof(AChoosePlayersState), 4);

AChoosePlayersState::AChoosePlayersState()
    : m_iPlayers(0)
{
}

AChoosePlayersState::~AChoosePlayersState() {}

void AChoosePlayersState::OnInsertion()
{
    const void *pTitle = T2Locale::ms_pSingleton->GetString(0x44);
    const void *pOne = T2Locale::ms_pSingleton->GetString(0x45);
    const void *pTwo = T2Locale::ms_pSingleton->GetString(0x46);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pOne = m_oUnk2C.Unk7F06B9DC(pOne, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_pTwo = m_oUnk2C.Unk7F06B9DC(pTwo, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_iPlayers = lbl_80135098->Unk7F00A198();
    if (m_iPlayers == 2) {
        m_oUnk2C.Unk7F06BD38(1);
    } else {
        m_pTwo->SetEnabled(TFALSE);
        m_oUnk2C.Unk7F06BD38(0);
    }
    ABaseMenuState::OnInsertion();
}

void AChoosePlayersState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0:
        lbl_801352C8->Unk7F0894AC(TString8("A1L1-001"), 0);
        return;
    case 1:
        lbl_801352C8->Unk7F0894AC(TString8("A1L1-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}

TBOOL AChoosePlayersState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TINT iPlayers = lbl_80135098->Unk7F00A198();
    if (m_iPlayers != iPlayers) {
        m_iPlayers = iPlayers;
        if (iPlayers == 2)
            m_pTwo->SetEnabled(TTRUE);
        else
            m_pTwo->SetEnabled(TFALSE);
        m_oUnk2C.Unk7F06BF38(0);
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
