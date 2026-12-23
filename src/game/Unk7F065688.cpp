// Unit 0x7F065688-0x7F065944: AInGameEnableAutosaveState, says that autosave is now on.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"

// Says that autosave is now on.
class AInGameEnableAutosaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AInGameEnableAutosaveState();
    virtual ~AInGameEnableAutosaveState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};


TClass *AInGameEnableAutosaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameEnableAutosaveState::CreateTObject() { return (TObject *)new AInGameEnableAutosaveState(); }
TObject *AInGameEnableAutosaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameEnableAutosaveState(); }
void AInGameEnableAutosaveState::InitialiseClass() {}
void AInGameEnableAutosaveState::DeinitialiseClass() {}
TClass AInGameEnableAutosaveState::ms_oClass("AInGameEnableAutosaveState", &ABaseMenuState::ms_oClass, AInGameEnableAutosaveState::CreateTObject, AInGameEnableAutosaveState::CreateTObjectInPlace,
                       AInGameEnableAutosaveState::InitialiseClass, AInGameEnableAutosaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameEnableAutosaveState), 4);

AInGameEnableAutosaveState::AInGameEnableAutosaveState() {}

AInGameEnableAutosaveState::~AInGameEnableAutosaveState() {}

void AInGameEnableAutosaveState::OnInsertion()
{
    AAutosaveManager::GetSingleton()->m_bEnabled = 1;
    const void *pTitle = T2Locale::ms_pSingleton->GetString(0x2b);
    const void *pText1 = T2Locale::ms_pSingleton->GetString(0x60);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk04);
    m_oUnk2C.Unk7F06B9DC(pText1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AInGameEnableAutosaveState::OnRemoval()
{
    Unk7F044DEC();
    ABaseMenuState::OnRemoval();
}
