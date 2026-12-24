// The screen for the cheats' codes.
#include <new>
#include "toshi/TObject.h"
#include "game/ACheatsEntryMenuState.h"
#include "game/GUICommon.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

TDEFINE_CLASS(ACheatsEntryMenuState, ABaseMenuState, 0x10000, 4);

ACheatsEntryMenuState::ACheatsEntryMenuState()
{
    m_oUnk2C.Hide();
    m_iUnk15C4 = 0;
    AInputManager2::ms_pSingleton->Unk7F00A374(9);
    m_oInput.Unk7F00976C(0, TFALSE, -1.0f);
}

ACheatsEntryMenuState::~ACheatsEntryMenuState()
{
    m_oScreen.RemoveSelf();
}

void ACheatsEntryMenuState::OnInsertion()
{
    AGUIManager::ms_pSingleton->GetRootElement()->AddChildTail(&m_oScreen);
    ABaseMenuState::OnInsertion();
}

void ACheatsEntryMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    AInputManager2::ms_pSingleton->Unk7F00A374(9);
}

void ACheatsEntryMenuState::OnRemoval()
{
    Unk7F044DEC();
    ABaseMenuState::OnRemoval();
}

TBOOL ACheatsEntryMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_oInput.Unk7F0097D0(0) == TTRUE)
        return TTRUE;
    if (m_oScreen.IsAccepted() == TTRUE)
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}
