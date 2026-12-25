// Unit 0x7F05562C-0x7F055C9C: ABonus1MenuState, the first bonus level menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/AApplication.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AGUIManager.h"

class ABonus1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonus1MenuState();
    virtual ~ABonus1MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};


TClass *ABonus1MenuState::GetClass() const { return &ms_oClass; }
TObject *ABonus1MenuState::CreateTObject() { return (TObject *)new ABonus1MenuState(); }
TObject *ABonus1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonus1MenuState(); }
void ABonus1MenuState::InitialiseClass() {}
void ABonus1MenuState::DeinitialiseClass() {}
TClass ABonus1MenuState::ms_oClass("ABonus1MenuState", &ABaseMenuState::ms_oClass, ABonus1MenuState::CreateTObject, ABonus1MenuState::CreateTObjectInPlace,
                       ABonus1MenuState::InitialiseClass, ABonus1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonus1MenuState), 4);

ABonus1MenuState::ABonus1MenuState() {}

ABonus1MenuState::~ABonus1MenuState() {}

void ABonus1MenuState::OnInsertion()
{
    m_oMenu.AddText(TS16_LITERAL("\000B\000o\000n\000u\000s\000 \000S\000e\000l\000e\000c\000t\000i\000o\000n\000 \000A\000"), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0001\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0002\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0003\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0004\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0005\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0006\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ABonus1MenuState::OnRemoval()
{
    if (m_iChosen != -1)
        g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_iUsed = 1;
    switch (m_iChosen) {
    case 0:
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("HUB3"));
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("BON1"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("BON1-001"), 0);
        break;
    case 1:
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("HUB3"));
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("BON2"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("BON2-001"), 0);
        break;
    case 2:
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("HUB3"));
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("BON3"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("BON3-001"), 0);
        break;
    case 3:
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("HUB3"));
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("BON4"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("BON4-001"), 0);
        break;
    case 4:
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("HUB3"));
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("BON5"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("BON5-001"), 0);
        break;
    case 5:
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("HUB3"));
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("BON6"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("BON6-001"), 0);
        break;
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
