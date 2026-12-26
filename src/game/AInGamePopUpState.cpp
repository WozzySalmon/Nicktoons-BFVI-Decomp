// The reward's menu.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AInGamePopUpState.h"
#include "game/GUICommon.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

TDEFINE_CLASS(AInGamePopUpState, ABaseMenuState, 0x10000, 4);

AInGamePopUpState::AInGamePopUpState() {}

AInGamePopUpState::~AInGamePopUpState() {}

void AInGamePopUpState::OnInsertion()
{
    const TWCHAR *wszTitle = TS16_LITERAL("\000I\000n\000G\000a\000m\000e\000 \000R\000e\000w\000a\000r\000d\000 \000P\000o\000p\000U\000p\000");
    const TWCHAR *wszButton = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Done);
    m_oMenu.AddText(wszTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(wszButton, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    m_oInput.AddMapping(AInputMap::ACTION_Pause, TFALSE, -1.0f);
    m_oInput.Update(0.0f);
    ABaseMenuState::OnInsertion();
}

void AInGamePopUpState::OnRemoval()
{
    AInputManager2::ms_pSingleton->m_oActiveDevice = AInputDeviceHandle();
    ABaseMenuState::OnRemoval();
}

TBOOL AInGamePopUpState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(6) == TTRUE)
        return TTRUE;
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
