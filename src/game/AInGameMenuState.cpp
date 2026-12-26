// Unit 0x7F04E7C0-0x7F04EAB4: AInGameMenuState, an in-game test menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInputMap.h"
#include "game/ABaseMenuState.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"

class AInGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AInGameMenuState();
    virtual ~AInGameMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};


TClass *AInGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AInGameMenuState::CreateTObject() { return (TObject *)new AInGameMenuState(); }
TObject *AInGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameMenuState(); }
void AInGameMenuState::InitialiseClass() {}
void AInGameMenuState::DeinitialiseClass() {}
TClass AInGameMenuState::ms_oClass("AInGameMenuState", &ABaseMenuState::ms_oClass, AInGameMenuState::CreateTObject, AInGameMenuState::CreateTObjectInPlace,
                       AInGameMenuState::InitialiseClass, AInGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameMenuState), 4);

AInGameMenuState::AInGameMenuState() {}

AInGameMenuState::~AInGameMenuState() {}

void AInGameMenuState::OnInsertion()
{
    m_oMenu.AddText(TS16_LITERAL("\000I\000n\000 \000G\000a\000m\000e\000 \000M\000e\000n\000u\000"), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(TS16_LITERAL("\000M\000a\000i\000n\000 \000M\000e\000n\000u\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000D\000o\000 \000N\000o\000t\000h\000i\000n\000g\0002\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000D\000o\000 \000N\000o\000t\000h\000i\000n\000g\0003\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AInGameMenuState::OnRemoval()
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Game);
    ABaseMenuState::OnRemoval();
    if (m_iChosen == 0)
        AGameStateController::ms_pSingleton->PopCurrentState();
}
