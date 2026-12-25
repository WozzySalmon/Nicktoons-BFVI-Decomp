// Unit 0x7F0547A8-0x7F054CCC: AAct2MenuState, the level menu of act 2.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/AApplication.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"

class AAct2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AAct2MenuState();
    virtual ~AAct2MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL CloseWithParent();
};


TClass *AAct2MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct2MenuState::CreateTObject() { return (TObject *)new AAct2MenuState(); }
TObject *AAct2MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct2MenuState(); }
void AAct2MenuState::InitialiseClass() {}
void AAct2MenuState::DeinitialiseClass() {}
TClass AAct2MenuState::ms_oClass("AAct2MenuState", &ABaseMenuState::ms_oClass, AAct2MenuState::CreateTObject, AAct2MenuState::CreateTObjectInPlace,
                       AAct2MenuState::InitialiseClass, AAct2MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct2MenuState), 4);

AAct2MenuState::AAct2MenuState() {}

AAct2MenuState::~AAct2MenuState() {}

void AAct2MenuState::OnInsertion()
{
    m_oMenu.AddText(TS16_LITERAL("\000A\000c\000t\000 \0002\000"), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\0000\0002\000H\0000\0001\000:\000 \000H\000u\000b\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\0000\0002\000L\0000\0001\000:\000 \000R\000u\000i\000n\000F\000o\000r\000e\000s\000t\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\0000\0002\000L\0000\0002\000:\000 \000V\000e\000g\000T\000o\000w\000n\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\0000\0002\000L\0000\0004\000:\000 \000B\000o\000s\000s\000C\000a\000b\000b\000a\000g\000e\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AAct2MenuState::OnRemoval()
{
    TBOOL bLeft = TFALSE;
    if (m_iChosen != -1)
        g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_iUsed = 1;
    switch (m_iChosen) {
    case 0:
        bLeft = CloseWithParent();
        AGameEventManager::ms_pSingleton->SetLevelDone(TString8("A1L5"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("HUB2-001"), 0);
        break;
    case 1:
        bLeft = CloseWithParent();
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("A2L1"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("A2L1-001"), 0);
        break;
    case 2:
        bLeft = CloseWithParent();
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("A2L2"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("A2L2-001"), 0);
        break;
    case 3:
        bLeft = CloseWithParent();
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("A2L4"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("A2L4-001"), 0);
        break;
    default:
        GoBack();
        break;
    }
    if (!bLeft)
        ABaseMenuState::OnRemoval();
}

// Leaves this menu and the state below it when it was opened as state 0x18.
TBOOL AAct2MenuState::CloseWithParent()
{
    TBOOL bLeft = TFALSE;
    if (GetMenuID() == 0x18) {
        bLeft = TTRUE;
        ABaseMenuState::OnRemoval();
        AGameStateController::ms_pSingleton->PopCurrentState();
    }
    return bLeft;
}
