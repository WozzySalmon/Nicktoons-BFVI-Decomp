// Unit 0x7F058C0C-0x7F058E1C: ANoUsedSlotsMenuState, the menu shown when no save slot is used.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ANoUsedSlotsMenuState.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"


TClass *ANoUsedSlotsMenuState::GetClass() const { return &ms_oClass; }
TObject *ANoUsedSlotsMenuState::CreateTObject() { return (TObject *)new ANoUsedSlotsMenuState(); }
TObject *ANoUsedSlotsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANoUsedSlotsMenuState(); }
void ANoUsedSlotsMenuState::InitialiseClass() {}
void ANoUsedSlotsMenuState::DeinitialiseClass() {}
TClass ANoUsedSlotsMenuState::ms_oClass("ANoUsedSlotsMenuState", &ABaseMenuState::ms_oClass, ANoUsedSlotsMenuState::CreateTObject, ANoUsedSlotsMenuState::CreateTObjectInPlace,
                       ANoUsedSlotsMenuState::InitialiseClass, ANoUsedSlotsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANoUsedSlotsMenuState), 4);

ANoUsedSlotsMenuState::ANoUsedSlotsMenuState()
{
    m_iUnk15C0 = 1;
}

ANoUsedSlotsMenuState::~ANoUsedSlotsMenuState() {}

void ANoUsedSlotsMenuState::OnInsertion()
{
    const void *pTitle = T2Locale::ms_pSingleton->GetString(0x1da);
    const void *pBack = T2Locale::ms_pSingleton->GetString(0x64);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pBack, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void ANoUsedSlotsMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

void ANoUsedSlotsMenuState::OnRemoval()
{
    Unk7F044DEC();
    ABaseMenuState::OnRemoval();
}
