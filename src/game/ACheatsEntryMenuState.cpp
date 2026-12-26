// The screen for the cheats' codes.
#include <new>
#include "toshi/TObject.h"
#include "game/AInputMap.h"
#include "game/ACheatsEntryMenuState.h"
#include "game/GUICommon.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

TDEFINE_CLASS(ACheatsEntryMenuState, ABaseMenuState, 0x10000, 4);

ACheatsEntryMenuState::ACheatsEntryMenuState()
{
    m_oMenu.Hide();
    m_iShowPrompts = 0;
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_CheatEntry);
    m_oInput.AddMapping(AInputMap::ACTION_Back, TFALSE, -1.0f);
}

ACheatsEntryMenuState::~ACheatsEntryMenuState()
{
    m_oScreen.RemoveSelf();
}

void ACheatsEntryMenuState::OnInsertion()
{
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oScreen);
    ABaseMenuState::OnInsertion();
}

void ACheatsEntryMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_CheatEntry);
}

void ACheatsEntryMenuState::OnRemoval()
{
    GoBack();
    ABaseMenuState::OnRemoval();
}

TBOOL ACheatsEntryMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(0) == TTRUE)
        return TTRUE;
    if (m_oScreen.IsAccepted() == TTRUE)
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}
