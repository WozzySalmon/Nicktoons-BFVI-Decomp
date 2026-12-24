// ATestState, a state for tests: a coloured rectangle and the game's name.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AGameState.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextBox.h"
#include "game/AGUIManager.h"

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
    T2GUIRectangle *pRectangle = new T2GUIRectangle;
    pRectangle->Unk7F18DC94(100.0f, 100.0f);
    pRectangle->SetColour(0x00FF003F);
    AGUIManager::ms_pSingleton->GetRootElement()->AddChildTail(pRectangle);
    T2GUITextBox *pText = new T2GUITextBox;
    pText->SetFont(lbl_80135214, 300.0f);
    pText->SetText(TS16_LITERAL("\000N\000i\000c\000k\000t\000o\000o\000n\000s\0000\0006\000"));
    AGUIManager::ms_pSingleton->GetRootElement()->AddChildTail(pText);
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
