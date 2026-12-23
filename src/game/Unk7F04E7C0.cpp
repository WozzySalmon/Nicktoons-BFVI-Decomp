// Unit 0x7F04E7C0-0x7F04EAB4: AInGameMenuState, an in-game test menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"

class AInGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AInGameMenuState();
    virtual ~AInGameMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");

TClass *AInGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AInGameMenuState::CreateTObject() { return (TObject *)new AInGameMenuState(); }
TObject *AInGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameMenuState(); }
void AInGameMenuState::InitialiseClass() {}
void AInGameMenuState::DeinitialiseClass() {}
TClass AInGameMenuState::ms_oClass("AInGameMenuState", &ABaseMenuState::ms_oClass, AInGameMenuState::CreateTObject, AInGameMenuState::CreateTObjectInPlace,
                       AInGameMenuState::InitialiseClass, AInGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameMenuState), 4);

AInGameMenuState::AInGameMenuState() {}

AInGameMenuState::~AInGameMenuState() {}

void AInGameMenuState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(TS16_LITERAL("\000I\000n\000 \000G\000a\000m\000e\000 \000M\000e\000n\000u\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000M\000a\000i\000n\000 \000M\000e\000n\000u\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000D\000o\000 \000N\000o\000t\000h\000i\000n\000g\0002\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000D\000o\000 \000N\000o\000t\000h\000i\000n\000g\0003\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AInGameMenuState::OnRemoval()
{
    lbl_80135098->Unk7F00A374(2);
    ABaseMenuState::OnRemoval();
    if (m_iUnk159C == 0)
        TUnkStateMgr::ms_pSingleton->PopCurrentState();
}
