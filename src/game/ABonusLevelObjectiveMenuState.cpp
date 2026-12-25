// Unit 0x7F059958-0x7F059C64: ABonusLevelObjectiveMenuState, a bonus level's objective screen.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"

class ABonusLevelObjectiveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonusLevelObjectiveMenuState();
    virtual ~ABonusLevelObjectiveMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    ABaseMenuState *m_pNextState; // 0x15CC: the state to enter after this one
    TINT m_iNextStateArgument;            // 0x15D0: its number
};


TClass *ABonusLevelObjectiveMenuState::GetClass() const { return &ms_oClass; }
TObject *ABonusLevelObjectiveMenuState::CreateTObject() { return (TObject *)new ABonusLevelObjectiveMenuState(); }
TObject *ABonusLevelObjectiveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonusLevelObjectiveMenuState(); }
void ABonusLevelObjectiveMenuState::InitialiseClass() {}
void ABonusLevelObjectiveMenuState::DeinitialiseClass() {}
TClass ABonusLevelObjectiveMenuState::ms_oClass("ABonusLevelObjectiveMenuState", &ABaseMenuState::ms_oClass, ABonusLevelObjectiveMenuState::CreateTObject, ABonusLevelObjectiveMenuState::CreateTObjectInPlace,
                       ABonusLevelObjectiveMenuState::InitialiseClass, ABonusLevelObjectiveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonusLevelObjectiveMenuState), 4);

ABonusLevelObjectiveMenuState::ABonusLevelObjectiveMenuState()
{
    m_pNextState = TNULL;
    m_iNextStateArgument = -1;
}

ABonusLevelObjectiveMenuState::~ABonusLevelObjectiveMenuState() {}

void ABonusLevelObjectiveMenuState::OnInsertion()
{
    m_oMenu.AddText(T2Locale::ms_pSingleton->GetString(0x7f), &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_oMenu.AddButton(T2Locale::ms_pSingleton->GetString(0x80), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ABonusLevelObjectiveMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
}

void ABonusLevelObjectiveMenuState::OnRemoval()
{
    ABaseMenuState::OnRemoval();
    if (m_pNextState)
        m_pNextState->Enter(m_iNextStateArgument);
}
