// Unit 0x7F058F0C-0x7F059390: APreLoadGameMenuState, which reads the save file before a game is loaded.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AFrontEndSaveStates.h"
#include "game/ANoUsedSlotsMenuState.h"
#include "game/SaveGameMenuStates.h"
#include "game/ASaveFile.h"
#include "game/AGameStateController.h"
#include "game/PoolBlocks.h"


TClass *APreLoadGameMenuState::GetClass() const { return &ms_oClass; }
TObject *APreLoadGameMenuState::CreateTObject() { return (TObject *)new APreLoadGameMenuState(); }
TObject *APreLoadGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APreLoadGameMenuState(); }
void APreLoadGameMenuState::InitialiseClass() {}
void APreLoadGameMenuState::DeinitialiseClass() {}
TClass APreLoadGameMenuState::ms_oClass("APreLoadGameMenuState", &ABaseMenuState::ms_oClass, APreLoadGameMenuState::CreateTObject, APreLoadGameMenuState::CreateTObjectInPlace,
                       APreLoadGameMenuState::InitialiseClass, APreLoadGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(APreLoadGameMenuState), 4);

APreLoadGameMenuState::APreLoadGameMenuState()
    : m_iState(STATE_None), m_pFile(TNULL)
{
}

APreLoadGameMenuState::~APreLoadGameMenuState() {}

TBOOL APreLoadGameMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case STATE_Start: {
        m_iState = STATE_Loading;
        AFrontEndLoadGameLoad *pLoad = new AFrontEndLoadGameLoad(this, m_pFile);
        pLoad->StartLoadGameLoad();
        AGameStateController::ms_pSingleton->PushState(pLoad);
        break;
    }
    case STATE_HasGames:
    case STATE_NoGames:
    case STATE_Failed:
        return TTRUE;
    }
    return TFALSE;
}

void APreLoadGameMenuState::FreeSaveFile()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void APreLoadGameMenuState::OnInsertion()
{
    m_iState = STATE_Start;
    m_pFile = new ASaveFile();
    m_oMenu.Hide();
    m_oPrompts.Hide();
    ABaseMenuState::OnInsertion();
}

void APreLoadGameMenuState::OnRemoval()
{
    switch (m_iState) {
    case STATE_HasGames: {
        ALoadGameMenuState *pMenu = new (g_apPoolBlocks[0]) ALoadGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Enter(MENU_LoadGame);
        break;
    }
    case STATE_NoGames: {
        ANoUsedSlotsMenuState *pMenu = new (g_apPoolBlocks[0]) ANoUsedSlotsMenuState();
        pMenu->Enter(MENU_NoUsedSlots);
        FreeSaveFile();
        break;
    }
    default:
        FreeSaveFile();
        GoBack();
        break;
    }
    m_oMenu.Show();
    m_oPrompts.Show();
    ABaseMenuState::OnRemoval();
}

void APreLoadGameMenuState::OnLoadResult(TBOOL a_bResult)
{
    if (a_bResult) {
        TBOOL bUsed = TFALSE;
        for (TINT i = 0; i < 3; i++) {
            if (m_pFile->m_pData->GetSlot(i).m_iUsed) {
                bUsed = TTRUE;
                break;
            }
        }
        if (bUsed)
            m_iState = STATE_HasGames;
        else
            m_iState = STATE_NoGames;
    } else {
        m_iState = STATE_Failed;
    }
}
