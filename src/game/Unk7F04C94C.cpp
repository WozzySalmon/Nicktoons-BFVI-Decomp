// Unit 0x7F04C94C-0x7F04CD1C: AEndOfGameState, the text at the end of the game.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"

// The text at the end of the game.
class AEndOfGameState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AEndOfGameState();
    virtual ~AEndOfGameState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    TUnk7F008A70 m_oUnk15CC; // 0x15CC
};

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");

TClass *AEndOfGameState::GetClass() const { return &ms_oClass; }
TObject *AEndOfGameState::CreateTObject() { return (TObject *)new AEndOfGameState(); }
TObject *AEndOfGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEndOfGameState(); }
void AEndOfGameState::InitialiseClass() {}
void AEndOfGameState::DeinitialiseClass() {}
TClass AEndOfGameState::ms_oClass("AEndOfGameState", &ABaseMenuState::ms_oClass, AEndOfGameState::CreateTObject, AEndOfGameState::CreateTObjectInPlace,
                       AEndOfGameState::InitialiseClass, AEndOfGameState::DeinitialiseClass, 0x10000,
                       sizeof(AEndOfGameState), 4);

AEndOfGameState::AEndOfGameState()
{
    m_iUnk15C0 = 1;
    lbl_80135098->Unk7F00A374(0);
    m_oUnk15CC.Unk7F00976C(1, 0, -1.0f);
    m_oUnk15CC.Unk7F008E50(0.0f);
}

AEndOfGameState::~AEndOfGameState() {}

void AEndOfGameState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(lbl_80135774->Unk7F18ECE0(0x76), &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06BA6C(lbl_80135774->Unk7F18ECE0(0x77), &lbl_80135224->m_pUnk58->m_aUnk04);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AEndOfGameState::OnRemoval()
{
    ABaseMenuState::OnRemoval();
    lbl_801352C8->Unk7F08BB20();
    lbl_800AD55C.Unk7F004CA0(0);
}

void AEndOfGameState::OnActivate()
{
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

TBOOL AEndOfGameState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oUnk15CC.Unk7F008E50(a_fDeltaTime);
    if (m_oUnk2C.m_iUnk25C == 3 && m_oUnk15CC.Unk7F0097D0(1))
        Unk7F044C88(0);
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
