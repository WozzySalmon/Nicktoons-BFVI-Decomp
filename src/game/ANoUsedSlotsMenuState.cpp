// Unit 0x7F058C0C-0x7F058E1C: ANoUsedSlotsMenuState, the menu shown when no save slot is used.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ANoUsedSlotsMenuState.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"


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
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(0x1da);
    const TWCHAR *pBack = T2Locale::ms_pSingleton->GetString(0x64);
    m_oUnk2C.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk4C);
    m_oUnk2C.AddButton(pBack, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk3EC, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ANoUsedSlotsMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
}

void ANoUsedSlotsMenuState::OnRemoval()
{
    GoBack();
    ABaseMenuState::OnRemoval();
}
