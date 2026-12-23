// ATestState, a state for tests: a coloured rectangle and the game's name.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AGameState.h"
#include "game/TUnk7F18DC14.h"
#include "game/TUnk7F18DF4C.h"
#include "game/TUnk80135224.h"

extern T2GUIFont *lbl_80135214 __asm__("lbl_80135214");

class ATestState : public AGameState {
    TDECLARE_CLASS();

public:
    ATestState();
    virtual ~ATestState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
};

TDEFINE_CLASS(ATestState, AGameState, 0x10000, 4);

ATestState::ATestState() {}

ATestState::~ATestState() {}

TBOOL ATestState::OnUpdate(TFLOAT a_fDeltaTime)
{
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ATestState::OnInsertion()
{
    TUnk7F18DC14 *pRectangle = new TUnk7F18DC14;
    pRectangle->Unk7F18DC94(100.0f, 100.0f);
    pRectangle->SetColour(0x00FF003F);
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(pRectangle);
    TUnk7F18DF4C *pText = new TUnk7F18DF4C;
    pText->SetFont(lbl_80135214, 300.0f);
    pText->SetText(TS16_LITERAL("\000N\000i\000c\000k\000t\000o\000o\000n\000s\0000\0006\000"));
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(pText);
    AGameState::OnInsertion();
}

void ATestState::OnRemoval()
{
    AGameState::OnRemoval();
}

void ATestState::OnActivate()
{
    AGameState::OnActivate();
}

void ATestState::OnDeactivate()
{
    AGameState::OnDeactivate();
}
