// Unit 0x7F043934-0x7F043B3C: a menu state (level select, test level select, main menu).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F06B4D4.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk80135224.h"
#include "game/PoolBlocks.h"
#include "game/MainMenuStates.h"
#include "game/TUnk7F043934.h"

class ATestLevelSelectState : public ABaseMenuState {
public:
    ATestLevelSelectState() __asm__("__21ATestLevelSelectState");
};

class AArtistMenuState : public ABaseMenuState {
public:
    AArtistMenuState() __asm__("__16AArtistMenuState");
};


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
    m_oUnk2C.AddButton(TS16_LITERAL("\000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374,
                          &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000T\000e\000s\000t\000 \000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374,
                          &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000M\000a\000i\000n\000 \000M\000e\000n\000u\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374,
                          &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374,
                          &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC,
                          &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(0);
    ABaseMenuState::OnInsertion();
    fn_7F045014();
}

void TUnk7F043934::OnRemoval()
{
    switch (m_iUnk159C) {
    case 1:
        fn_7F044EB0();
        (new (g_apPoolBlocks[0]) ATestLevelSelectState())->Unk7F050CE4(0x1d);
        break;
    case 0:
        fn_7F044EB0();
        (new (g_apPoolBlocks[0]) AArtistMenuState())->Unk7F050CE4(0x1c);
        break;
    case 2:
        fn_7F044EB0();
        (new (g_apPoolBlocks[0]) AMainMenuState())->Unk7F050CE4(0);
        break;
    default:
        fn_7F044EB0();
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
