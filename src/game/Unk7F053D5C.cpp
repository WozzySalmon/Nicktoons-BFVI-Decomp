// Unit 0x7F053D5C-0x7F0541A0: AVideoMenuState, the video menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AMovieState.h"
#include "game/AVideoMenuState.h"
#include "toshi/T2Locale.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"
#include "game/PoolBlocks.h"


TClass *AVideoMenuState::GetClass() const { return &ms_oClass; }
TObject *AVideoMenuState::CreateTObject() { return (TObject *)new AVideoMenuState(); }
TObject *AVideoMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVideoMenuState(); }
void AVideoMenuState::InitialiseClass() {}
void AVideoMenuState::DeinitialiseClass() {}
TClass AVideoMenuState::ms_oClass("AVideoMenuState", &ABaseMenuState::ms_oClass, AVideoMenuState::CreateTObject, AVideoMenuState::CreateTObjectInPlace,
                       AVideoMenuState::InitialiseClass, AVideoMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AVideoMenuState), 4);

// The movies in the menu's order.
static const TCHAR *s_aszMovies[] = { "Sponge", "Barnyard", "Avatar", "nickp1" };

AVideoMenuState::AVideoMenuState() {}

AVideoMenuState::~AVideoMenuState() {}

void AVideoMenuState::OnInsertion()
{
    T2Locale *pTexts = T2Locale::ms_pSingleton;
    const void *pTitle = pTexts->GetString(0x21);
    const void *pText1 = pTexts->GetString(0x49);
    const void *pText2 = pTexts->GetString(0x4a);
    const void *pText3 = pTexts->GetString(0x4b);
    const void *pText4 = pTexts->GetString(0x4c);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(pText1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText2, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText3, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText4, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AVideoMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0:
    case 1:
    case 2:
    case 3: {
        TCHAR *szName = m_szUnk15CC;
        TUnk801350BC::ms_pSingleton->Unk7F0121C8(1, 0.0f, 0);
        AVideoMenuState *pMenu = new (g_apPoolBlocks[0]) AVideoMenuState();
        pMenu->m_iUnk15C8 = 0x12;
        TString8 strName(s_aszMovies[m_iUnk159C]);
        TStringManager::String8Copy(szName, strName.GetBuffer(), sizeof(m_szUnk15CC));
        TUnkStateMgr::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AMovieState(szName, 1, 0, pMenu));
        break;
    }
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}

void AVideoMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    TUnk801350BC::ms_pSingleton->Unk7F0121C8(0, 0.0f, 0);
}
