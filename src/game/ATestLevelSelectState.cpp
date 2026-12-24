// Unit 0x7F05228C-0x7F0526EC: ATestLevelSelectState, the test level menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALoadLevelState.h"
#include "game/ABaseMenuState.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "game/PoolBlocks.h"

class ATestLevelSelectState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ATestLevelSelectState();
    virtual ~ATestLevelSelectState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};


TClass *ATestLevelSelectState::GetClass() const { return &ms_oClass; }
TObject *ATestLevelSelectState::CreateTObject() { return (TObject *)new ATestLevelSelectState(); }
TObject *ATestLevelSelectState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATestLevelSelectState(); }
void ATestLevelSelectState::InitialiseClass() {}
void ATestLevelSelectState::DeinitialiseClass() {}
TClass ATestLevelSelectState::ms_oClass("ATestLevelSelectState", &ABaseMenuState::ms_oClass, ATestLevelSelectState::CreateTObject, ATestLevelSelectState::CreateTObjectInPlace,
                       ATestLevelSelectState::InitialiseClass, ATestLevelSelectState::DeinitialiseClass, 0x10000,
                       sizeof(ATestLevelSelectState), 4);

ATestLevelSelectState::ATestLevelSelectState() {}

ATestLevelSelectState::~ATestLevelSelectState() {}

void ATestLevelSelectState::OnInsertion()
{
    m_oMenu.AddText(TS16_LITERAL("\000T\000e\000s\000t\000 \000L\000e\000v\000e\000l\000 \000S\000t\000a\000t\000e\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddButton(TS16_LITERAL("\000O\000l\000d\000 \000T\000e\000s\000t\000 \000L\000e\000v\000e\000l\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\0000\0001\000 \000-\000 \000T\000r\000e\000v\000'\000s\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\0000\0002\000 \000-\000 \000O\000l\000l\000i\000e\000'\000s\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\0000\0003\000 \000-\000 \000H\000'\000s\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\0000\0004\000 \000-\000 \000B\000l\000a\000k\000e\000'\000s\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\0000\0005\000 \000-\000 \000A\000n\000t\000h\000o\000n\000y\000'\000s\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ATestLevelSelectState::OnRemoval()
{
    switch (m_iChosen) {
    case 0:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Level1"));
        break;
    case 1:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Testlevel01"));
        break;
    case 2:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Testlevel02"));
        break;
    case 3:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Testlevel03"));
        break;
    case 4:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Testlevel04"));
        break;
    case 5:
        AGameStateController::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Testlevel05"));
        break;
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
