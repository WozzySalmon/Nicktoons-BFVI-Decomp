// Original code for class AScriptedSequenceState and the menu state whose
// OnInsertion/OnRemoval live in this unit.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"

class TUnk7F06B4D4 {
public:
    void Unk7F06B9DC(const void *a_pText, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06B9DC");
    void Unk7F06C580(void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
    void Unk7F06BD38(TINT a_iArg) __asm__("fn_7F06BD38");

    TUINT8 m_aUnk[0x1570];
};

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

class AGameState : public TObject {
public:
    AGameState() __asm__("fn_7F045304");
    virtual ~AGameState();

    TUINT8 m_aUnk[0x28];
};

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();

    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    void Unk7F044DEC() __asm__("fn_7F044DEC");
    void Unk7F050CE4(TINT a_iArg) __asm__("Unk7F050CE4__14ABaseMenuStatei");

    TUINT8 m_aUnk04[0x28];
    TUnk7F06B4D4 m_oUnk2C;
    TINT m_iUnk159C;
    TUINT8 m_aUnk15A0[0x2c];
};

class TUnk7F043934 : public ABaseMenuState {
public:
    virtual ~TUnk7F043934();
    virtual void OnInsertion();
    virtual void OnRemoval();
};

class ATestLevelSelectState : public ABaseMenuState {
public:
    ATestLevelSelectState() __asm__("fn_7F0522FC");
};

class AArtistMenuState : public ABaseMenuState {
public:
    AArtistMenuState() __asm__("fn_7F0551EC");
};

class AMainMenuState : public ABaseMenuState {
public:
    AMainMenuState() __asm__("fn_7F04FD6C");
};

class AScriptedSequenceState : public AGameState {
    TDECLARE_CLASS();

public:
    AScriptedSequenceState(const TCHAR *a_szName = "") __asm__("fn_7F043BBC");
    virtual ~AScriptedSequenceState();

    TString8 m_oString; // 0x2c
    TINT m_iUnk38;      // 0x38
};

extern TUnk7F043934Global *lbl_80135224 __asm__("lbl_80135224");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUINT16 lbl_8004A470[] __asm__("lbl_8004A470");
extern TUINT16 lbl_8004A48C[] __asm__("lbl_8004A48C");
extern TUINT16 lbl_8004A4B0[] __asm__("lbl_8004A4B0");

void fn_7F044EB0() __asm__("fn_7F044EB0");
void fn_7F045014() __asm__("fn_7F045014");

TDEFINE_CLASS_EXTERN(AScriptedSequenceState, TObject, 0x10000, 4);

AScriptedSequenceState::AScriptedSequenceState(const TCHAR *a_szName)
    : AGameState(), m_oString(a_szName), m_iUnk38(0)
{
}

AScriptedSequenceState::~AScriptedSequenceState()
{
}

void TUnk7F043934::OnInsertion()
{
    m_oUnk2C.Unk7F06B9DC(lbl_8004A470, &lbl_80135224->m_pUnk58->m_aUnk374,
                          &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(lbl_8004A48C, &lbl_80135224->m_pUnk58->m_aUnk374,
                          &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(lbl_8004A4B0, &lbl_80135224->m_pUnk58->m_aUnk374,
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
