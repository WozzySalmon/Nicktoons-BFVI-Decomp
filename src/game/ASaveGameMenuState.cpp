// Unit 0x7F05185C-0x7F051D5C: ASaveGameMenuState, the save slot menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALoadLevelState.h"
#include "game/ABaseMenuState.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "game/PoolBlocks.h"

class ASaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ASaveGameMenuState();
    virtual ~ASaveGameMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};


TClass *ASaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ASaveGameMenuState::CreateTObject() { return (TObject *)new ASaveGameMenuState(); }
TObject *ASaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASaveGameMenuState(); }
void ASaveGameMenuState::InitialiseClass() {}
void ASaveGameMenuState::DeinitialiseClass() {}
TClass ASaveGameMenuState::ms_oClass("ASaveGameMenuState", &ABaseMenuState::ms_oClass, ASaveGameMenuState::CreateTObject, ASaveGameMenuState::CreateTObjectInPlace,
                       ASaveGameMenuState::InitialiseClass, ASaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ASaveGameMenuState), 4);

ASaveGameMenuState::ASaveGameMenuState() {}

ASaveGameMenuState::~ASaveGameMenuState() {}

void ASaveGameMenuState::OnInsertion()
{
    m_oMenu.AddText(TS16_LITERAL("\000S\000a\000v\000e\000 \000G\000a\000m\000e\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddButton(TS16_LITERAL("\000S\000l\000o\000t\000 \0001\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000S\000l\000o\000t\000 \0002\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000S\000l\000o\000t\000 \0003\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ASaveGameMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case 0:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Level1"));
        break;
    case 1:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Level1"));
        break;
    case 2:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Level1"));
        break;
    }
    ABaseMenuState::OnRemoval();
}
