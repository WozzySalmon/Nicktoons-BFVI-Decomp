// Unit 0x7F064ED4-0x7F0653B8: ACheckAutosaveMenuState and ACheckAutosave.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/AGameStateController.h"
#include "game/PoolBlocks.h"
#include "game/InGameMenuStates.h"


class ACheckAutosave : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ACheckAutosave(ACheckAutosaveMenuState *a_pScreen);
    virtual ~ACheckAutosave() {};
    virtual void OnRemoval();
    virtual TBOOL WasControllerRemoved();

    ACheckAutosaveMenuState *m_pScreen; // 0x2D4
};

TClass *ACheckAutosaveMenuState::GetClass() const { return &ms_oClass; }
TObject *ACheckAutosaveMenuState::CreateTObject() { return (TObject *)new ACheckAutosaveMenuState(); }
TObject *ACheckAutosaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACheckAutosaveMenuState(); }
void ACheckAutosaveMenuState::InitialiseClass() {}
void ACheckAutosaveMenuState::DeinitialiseClass() {}

TClass *ACheckAutosave::GetClass() const { return &ms_oClass; }
TObject *ACheckAutosave::CreateTObject() { return TNULL; }
TObject *ACheckAutosave::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
void ACheckAutosave::InitialiseClass() {}
void ACheckAutosave::DeinitialiseClass() {}

TClass ACheckAutosaveMenuState::ms_oClass("ACheckAutosaveMenuState", &ABaseMenuState::ms_oClass, ACheckAutosaveMenuState::CreateTObject, ACheckAutosaveMenuState::CreateTObjectInPlace,
                       ACheckAutosaveMenuState::InitialiseClass, ACheckAutosaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACheckAutosaveMenuState), 4);

TClass ACheckAutosave::ms_oClass("ACheckAutosave", &SaveLoadSKU::ms_oClass, ACheckAutosave::CreateTObject, ACheckAutosave::CreateTObjectInPlace,
                       ACheckAutosave::InitialiseClass, ACheckAutosave::DeinitialiseClass, 0x10000,
                       sizeof(ACheckAutosave), 1);

ACheckAutosave::ACheckAutosave(ACheckAutosaveMenuState *a_pScreen)
    : SaveLoadSKU(TNULL, TTRUE)
{
    m_pScreen = a_pScreen;
}

void ACheckAutosave::OnRemoval()
{
    m_pScreen->SetResult(GetResult() == TTRUE);
    SaveLoadSKU::OnRemoval();
}

ACheckAutosaveMenuState::ACheckAutosaveMenuState()
{
    m_iState = STATE_None;
}

ACheckAutosaveMenuState::~ACheckAutosaveMenuState() {}

void ACheckAutosaveMenuState::SetResult(TBOOL a_bResult)
{
    if (a_bResult) {
        m_iState = STATE_Enabled;
    } else {
        m_iState = STATE_Disabled;
    }
}

TBOOL ACheckAutosaveMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case STATE_Start: {
        m_iState = STATE_Checking;
        ACheckAutosave *pAutosave = new ACheckAutosave(this);
        pAutosave->StartAutosaveCheck();
        AGameStateController::ms_pSingleton->PushState(pAutosave);
        break;
    }
    case STATE_Enabled:
    case STATE_Disabled:
        return TTRUE;
    }
    return TFALSE;
}

void ACheckAutosaveMenuState::OnInsertion()
{
    m_iState = STATE_Start;
    m_oMenu.Hide();
    m_oPrompts.Hide();
    ABaseMenuState::OnInsertion();
}

void ACheckAutosaveMenuState::OnRemoval()
{
    if (m_iState == STATE_Enabled) {
        AInGameEnableAutosaveState *pState = new (g_apPoolBlocks[0]) AInGameEnableAutosaveState();
        pState->Enter(MENU_EnableAutosave);
    } else {
        AInGameDisableAutosaveState *pState = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
        pState->Enter(MENU_DisableAutosave);
    }
    m_oMenu.Show();
    m_oPrompts.Show();
    ABaseMenuState::OnRemoval();
}

inline TBOOL ACheckAutosave::WasControllerRemoved() { return TTRUE; }
