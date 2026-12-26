// AEnemyTestState, a state for trying out an enemy. Nothing makes one.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/ACamera.h"
#include "game/AGameState.h"
#include "game/AProjectileManager.h"
#include "game/PoolBlocks.h"
#include "game/AInputHelper.h"
#include "game/ADebugMenuState.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/AEntityFactory.h"
#include "toshi/T2Locale.h"
#include "game/ACharacterLoader.h"
#include "game/AInputManager2.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/ATerrainInterface.h"
#include "game/AEnemyManager.h"
#include "game/AGameStateController.h"
#include "game/AEntityFramework.h"
#include "game/AEnemyTypes.h"
#include "game/AFontManager.h"

class T2GUIFont;


class AEnemyTestState : public AGameState {
public:
    // m_iState: a few frames with the loading text first
    enum {
        STATE_Frame1 = 0,
        STATE_Frame2 = 1,
        STATE_Load = 2,
        STATE_Run = 3
    };

    AEnemyTestState() TSTRIPPED;
    virtual ~AEnemyTestState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TINT m_iState;            // 0x2C
    TFLOAT m_fUnused30;          // 0x30
    AInputHelper m_oInput;    // 0x34
    AGUIText m_oText;     // 0x54
    AGUIPicture m_oPanel;    // 0x1C8
};

AEnemyTestState::AEnemyTestState() : m_iState(STATE_Frame1), m_fUnused30(0.0f) {}

AEnemyTestState::~AEnemyTestState() {}

TBOOL AEnemyTestState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    switch (m_iState) {
    case STATE_Frame1:
        m_iState = STATE_Frame2;
        break;
    case STATE_Frame2:
        m_iState = STATE_Load;
        break;
    case STATE_Load:
        m_oText.Hide();
        m_oPanel.Hide();
        m_iState = STATE_Run;
        break;
    case STATE_Run:
        AEntityFactory::ms_pSingleton->Tick(a_fDeltaTime, 0);
        AEnemyManager::ms_pSingleton->Tick(a_fDeltaTime);
        break;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AEnemyTestState::OnInsertion()
{
    AGameState::OnInsertion();
    TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->LookAt(TVector4(-10.0f, -20.0f, 0.0f, 1.0f), TVector4(20.0f, 0.0f, 0.0f, 1.0f));
    TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->Lock(TFALSE);

    m_oText.SetFont(g_pRekordFont, 200.0f);
    m_oText.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::LOADING), TTRUE);
    m_oText.Show();
    m_oPanel.SetColour(0x333333FF);
    m_oPanel.Show();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oPanel);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);

    AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_SandGruntBall, 10);
    AEnemyManager::ms_pSingleton->InitEnemyPool(ENEMYTYPE_SandGruntMelee, 10);
    AEnemyManager::ms_pSingleton->CreateEnemy(0, TVector4(0.0f, -15.0f, 1.0f, 1.0f), TVector4::VEC_POSX, 0, 1, 0, -1, TNULL, -1);
    m_fUnused30 = 0.0f;
}

void AEnemyTestState::OnRemoval()
{
    ATerrainInterface::ms_pSingleton->Destroy();
    AEntityFactory::ms_pSingleton->DestroyAllEntities();
    AEnemyManager::ms_pSingleton->DestroyPools();
    AProjectileManager::ms_pSingleton->DeletePools();
    g_pLevelCharacters->ReleaseAll();
    delete g_pLevelCharacters;
    AEntityFramework::Shutdown();
    m_oPanel.RemoveSelf();
    m_oText.RemoveSelf();
    AGameState::OnRemoval();
    AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) ADebugMenuState());
}

void AEnemyTestState::OnActivate()
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    m_oInput.Update(0.0f);
    AGameState::OnActivate();
}

void AEnemyTestState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

// Left out by the linker; its constant is still there.
static TSTRIPPED TFLOAT AEnemyTestState_Stripped() { return -1.0f; }
