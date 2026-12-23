// Unit 0x7F04CD1C-0x7F04D05C: AExtrasMenuState, the extras menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ACheatsMenuState.h"
#include "game/AVideoMenuState.h"
#include "game/MainMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"
#include "game/PoolBlocks.h"

// The extras menu.

TClass *AExtrasMenuState::GetClass() const { return &ms_oClass; }
TObject *AExtrasMenuState::CreateTObject() { return (TObject *)new AExtrasMenuState(); }
TObject *AExtrasMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AExtrasMenuState(); }
void AExtrasMenuState::InitialiseClass() {}
void AExtrasMenuState::DeinitialiseClass() {}
TClass AExtrasMenuState::ms_oClass("AExtrasMenuState", &ABaseMenuState::ms_oClass, AExtrasMenuState::CreateTObject, AExtrasMenuState::CreateTObjectInPlace,
                       AExtrasMenuState::InitialiseClass, AExtrasMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AExtrasMenuState), 4);

AExtrasMenuState::AExtrasMenuState() {}

AExtrasMenuState::~AExtrasMenuState() {}

void AExtrasMenuState::OnInsertion()
{
    const void *pTitle = T2Locale::ms_pSingleton->GetString(0x1d);
    const void *pText1 = T2Locale::ms_pSingleton->GetString(0x21);
    const void *pText2 = T2Locale::ms_pSingleton->GetString(0x72);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.Unk7F06B9DC(pText1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText2, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AExtrasMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        AVideoMenuState *pMenu = new (g_apPoolBlocks[0]) AVideoMenuState();
        pMenu->Unk7F050CE4(0x12);
        break;
    }
    case 1: {
        ACheatsMenuState *pMenu = new (g_apPoolBlocks[0]) ACheatsMenuState();
        pMenu->Unk7F050CE4(0x14);
        break;
    }
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
