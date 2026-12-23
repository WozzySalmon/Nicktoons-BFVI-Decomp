// Unit 0x7F059958-0x7F059C64: ABonusLevelObjectiveMenuState, a bonus level's objective screen.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"

class ABonusLevelObjectiveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonusLevelObjectiveMenuState();
    virtual ~ABonusLevelObjectiveMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    ABaseMenuState *m_pUnk15CC; // 0x15CC: the state to enter after this one
    TINT m_iUnk15D0;            // 0x15D0: its number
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
    m_pUnk15CC = TNULL;
    m_iUnk15D0 = -1;
}

ABonusLevelObjectiveMenuState::~ABonusLevelObjectiveMenuState() {}

void ABonusLevelObjectiveMenuState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(T2Locale::ms_pSingleton->GetString(0x7f), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(0x80), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void ABonusLevelObjectiveMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

void ABonusLevelObjectiveMenuState::OnRemoval()
{
    ABaseMenuState::OnRemoval();
    if (m_pUnk15CC)
        m_pUnk15CC->Unk7F050CE4(m_iUnk15D0);
}
