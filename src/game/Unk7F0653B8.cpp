// Unit 0x7F0653B8-0x7F065688: AInGameDisableAutosaveState, says that autosave is now off.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"


TClass *AInGameDisableAutosaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameDisableAutosaveState::CreateTObject() { return (TObject *)new AInGameDisableAutosaveState(); }
TObject *AInGameDisableAutosaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameDisableAutosaveState(); }
void AInGameDisableAutosaveState::InitialiseClass() {}
void AInGameDisableAutosaveState::DeinitialiseClass() {}
TClass AInGameDisableAutosaveState::ms_oClass("AInGameDisableAutosaveState", &ABaseMenuState::ms_oClass, AInGameDisableAutosaveState::CreateTObject, AInGameDisableAutosaveState::CreateTObjectInPlace,
                       AInGameDisableAutosaveState::InitialiseClass, AInGameDisableAutosaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameDisableAutosaveState), 4);

AInGameDisableAutosaveState::AInGameDisableAutosaveState()
    : m_iUnk15CC(1)
{
}

AInGameDisableAutosaveState::~AInGameDisableAutosaveState() {}

void AInGameDisableAutosaveState::OnInsertion()
{
    AAutosaveManager::GetSingleton()->m_bEnabled = 0;
    const void *pTitle = T2Locale::ms_pSingleton->GetString(0x2c);
    const void *pText1 = T2Locale::ms_pSingleton->GetString(0x60);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk04);
    m_oUnk2C.Unk7F06B9DC(pText1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AInGameDisableAutosaveState::OnRemoval()
{
    if (m_iUnk15CC)
        Unk7F044DEC();
    ABaseMenuState::OnRemoval();
}
