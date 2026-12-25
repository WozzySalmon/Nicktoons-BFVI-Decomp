// Unit 0x7F054CCC-0x7F05517C: AAct3MenuState, the level menu of act 3.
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

class AAct3MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AAct3MenuState();
    virtual ~AAct3MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL CloseWithParent();
};


TClass *AAct3MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct3MenuState::CreateTObject() { return (TObject *)new AAct3MenuState(); }
TObject *AAct3MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct3MenuState(); }
void AAct3MenuState::InitialiseClass() {}
void AAct3MenuState::DeinitialiseClass() {}
TClass AAct3MenuState::ms_oClass("AAct3MenuState", &ABaseMenuState::ms_oClass, AAct3MenuState::CreateTObject, AAct3MenuState::CreateTObjectInPlace,
                       AAct3MenuState::InitialiseClass, AAct3MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct3MenuState), 4);

AAct3MenuState::AAct3MenuState() {}

AAct3MenuState::~AAct3MenuState() {}

void AAct3MenuState::OnInsertion()
{
    m_oMenu.AddText(TS16_LITERAL("\000A\000c\000t\000 \0003\000"), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\0000\0003\000H\0000\0001\000:\000 \000H\000u\000b\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\0000\0003\000L\0000\0002\000:\000 \000V\000o\000l\000c\000a\000n\000i\000c\000 \000A\000s\000c\000e\000n\000t\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\0000\0003\000L\0000\0003\000:\000 \000B\000o\000s\000s\000 \000V\000o\000r\000t\000e\000x\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AAct3MenuState::OnRemoval()
{
    TBOOL bLeft = TFALSE;
    if (m_iChosen != -1)
        g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_iUsed = 1;
    switch (m_iChosen) {
    case 0:
        bLeft = CloseWithParent();
        AGameEventManager::ms_pSingleton->SetLevelDone(TString8("A2L4"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("HUB3-001"), 0);
        break;
    case 1:
        bLeft = CloseWithParent();
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("A3L2"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("A3L2-001"), 0);
        break;
    case 2:
        bLeft = CloseWithParent();
        AGameEventManager::ms_pSingleton->SetRequiredDone(TString8("A3L3"));
        AGameEventManager::ms_pSingleton->DoEvent(TString8("A3L3-001"), 0);
        break;
    default:
        GoBack();
        break;
    }
    if (!bLeft)
        ABaseMenuState::OnRemoval();
}

// Leaves this menu and the state below it when it was opened as state 0x19.
TBOOL AAct3MenuState::CloseWithParent()
{
    TBOOL bLeft = TFALSE;
    if (GetMenuID() == 0x19) {
        bLeft = TTRUE;
        ABaseMenuState::OnRemoval();
        AGameStateController::ms_pSingleton->PopCurrentState();
    }
    return bLeft;
}
