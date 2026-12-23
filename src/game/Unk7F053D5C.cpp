// Unit 0x7F053D5C-0x7F0541A0: AVideoMenuState, the video menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AMovieState.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"

class AVideoMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AVideoMenuState();
    virtual ~AVideoMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    TCHAR m_szUnk15CC[0x40]; // 0x15CC: the name of the movie to play
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");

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
    TUnk7F18EC00 *pTexts = lbl_80135774;
    const void *pTitle = pTexts->Unk7F18ECE0(0x21);
    const void *pText1 = pTexts->Unk7F18ECE0(0x49);
    const void *pText2 = pTexts->Unk7F18ECE0(0x4a);
    const void *pText3 = pTexts->Unk7F18ECE0(0x4b);
    const void *pText4 = pTexts->Unk7F18ECE0(0x4c);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(pText1, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText2, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText3, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText4, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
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
        lbl_801350BC->Unk7F0121C8(1, 0, 0.0f);
        AVideoMenuState *pMenu = new (lbl_801361A0) AVideoMenuState();
        pMenu->m_iUnk15C8 = 0x12;
        TString8 strName(s_aszMovies[m_iUnk159C]);
        TStringManager::String8Copy(szName, strName.GetBuffer(), sizeof(m_szUnk15CC));
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) AMovieState(szName, 1, 0, pMenu));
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
    lbl_801350BC->Unk7F0121C8(0, 0, 0.0f);
}
