// Unit 0x7F043934-0x7F043B3C: a menu state (level select, test level select, main menu).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F06B4D4.h"
#include "game/ABaseMenuState.h"

class TUnk7F043934Res {
public:
    TUINT8 m_aUnk00[0x10c];
    TUINT8 m_aUnk10C[0x374 - 0x10c];
    TUINT8 m_aUnk374[0x3ec - 0x374];
    TUINT8 m_aUnk3EC[0x580 - 0x3ec];
    TUINT8 m_aUnk580[4];
};

class TUnk7F043934Global {
public:
    TUINT8 m_aUnk[0x58];
    TUnk7F043934Res *m_pUnk58;
};

class TUnk7F043934 : public ABaseMenuState {
public:
    TUnk7F043934();
    virtual ~TUnk7F043934();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

class ATestLevelSelectState : public ABaseMenuState {
public:
    ATestLevelSelectState() __asm__("__21ATestLevelSelectState");
};

class AArtistMenuState : public ABaseMenuState {
public:
    AArtistMenuState() __asm__("fn_7F0551EC");
};

class AMainMenuState : public ABaseMenuState {
public:
    AMainMenuState() __asm__("fn_7F04FD6C");
};

extern TUnk7F043934Global *lbl_80135224 __asm__("lbl_80135224");

extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

void fn_7F044EB0() __asm__("fn_7F044EB0");

void fn_7F045014() __asm__("fn_7F045014");

TUnk7F043934::TUnk7F043934()
{
}

TUnk7F043934::~TUnk7F043934()
{
}

void TUnk7F043934::OnInsertion()
{
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &lbl_80135224->m_pUnk58->m_aUnk374,
                          &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000T\000e\000s\000t\000 \000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &lbl_80135224->m_pUnk58->m_aUnk374,
                          &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000M\000a\000i\000n\000 \000M\000e\000n\000u\000"), &lbl_80135224->m_pUnk58->m_aUnk374,
                          &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374,
                          &lbl_80135224->m_pUnk58->m_aUnk3EC,
                          &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
    fn_7F045014();
}

void TUnk7F043934::OnRemoval()
{
    switch (m_iUnk159C) {
    case 1:
        fn_7F044EB0();
        (new (lbl_801361A0) ATestLevelSelectState())->Unk7F050CE4(0x1d);
        break;
    case 0:
        fn_7F044EB0();
        (new (lbl_801361A0) AArtistMenuState())->Unk7F050CE4(0x1c);
        break;
    case 2:
        fn_7F044EB0();
        (new (lbl_801361A0) AMainMenuState())->Unk7F050CE4(0);
        break;
    default:
        fn_7F044EB0();
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
