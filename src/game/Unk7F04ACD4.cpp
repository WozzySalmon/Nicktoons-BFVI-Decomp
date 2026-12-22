// Unit 0x7F04ACD4-0x7F04C94C: AEndLevelMenuState.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TMemory.h"
#include "game/AGameState.h"
#include "game/TUnk7F02EB14.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F18BD34Node.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk801350BC.h"

class TUnk7F18BD34 : public TUnk7F18BD34Node {
public:
    void Unk7F18BD10() __asm__("fn_7F18BD10");
    void ClearUnk0C() { Unk7F18BD10(); m_uiUnk0C = 0; }

    TUINT32 m_uiUnk0C;
    TUINT8 m_aUnk10[0x44];
};

class TUnk7F0694B0 : public TUnk7F18BD34 {
public:
    virtual ~TUnk7F0694B0();
    virtual void Unk7F069764() __asm__("fn_7F069764");
};

class AEndLevelMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~AEndLevelMenuState();

    virtual void OnRemoval();
    void Unk7F04BB34() __asm__("fn_7F04BB34");
    void Unk7F04C470();

    TUINT8 m_aUnk2C[0x0C];
    TINT m_iState;
    TUINT8 m_aUnk3C[0x20];
    TUnk7F18BD34 *m_pUnk5C;
    TUnk7F18BD34 *m_pUnk60;
    TUnk7F18BD34 *m_pUnk64;
    TUnk7F0694B0 *m_pUnk68;
    TUnk7F18BD34 *m_pUnk6C;
    TUnk7F18BD34 *m_pUnk70;
    TUnk7F18BD34 *m_pUnk74;
    TUnk7F18BD34 *m_pUnk78;
    TUnk7F18BD34 *m_pUnk7C;
    TUnk7F18BD34 *m_pUnk80;
    TUnk7F18BD34 *m_pUnk84;
    TUnk7F18BD34 *m_pUnk88;
    TUnk7F18BD34 *m_pUnk8C;
    TUnk7F18BD34 *m_pUnk90;
    TUnk7F18BD34 *m_pUnk94;
    TWCHAR m_awUnk98[4];
    TUnk7F18BD34 *m_pUnkA0;
    TWCHAR m_awUnkA4[4];
    TUnk7F18BD34 *m_pUnkAC;
    TUnk7F18BD34 *m_pUnkB0;
    TUnk7F18BD34 *m_pUnkB4;
    TUINT8 m_aUnkB8[0x0C];
    TUnk7F18BD34 *m_pUnkC4;
    TINT m_iUnkC8;
    TUnk7F18BD34 m_oUnkCC;
};

class AMainMenuState : public ABaseMenuState {
public:
    AMainMenuState() __asm__("fn_7F04FD6C");

};

class TUnk7F067140 {
public:
    void Unk7F0674FC(TINT a_iUnk) __asm__("fn_7F0674FC");
};

extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");
extern TUnk7F067140 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

TDEFINE_CLASS_NORUNTIME(AEndLevelMenuState, AGameState, 0x10000, 1);

void AEndLevelMenuState::Unk7F04BB34()
{
    {
        TUnk7F18BD34 *p = m_pUnk64;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk64;
    }

    {
        TUnk7F18BD34 *p = m_pUnk60;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk60;
    }

    {
        TUnk7F18BD34 *p = m_pUnk78;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk78;
    }

    {
        TUnk7F18BD34 *p = m_pUnk7C;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk7C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk80;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk80;
    }

    {
        TUnk7F18BD34 *p = m_pUnk74;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk74;
    }

    {
        TUnk7F18BD34 *p = m_pUnk70;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk70;
    }

    {
        TUnk7F18BD34 *p = m_pUnk8C;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk8C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk90;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk90;
    }

    {
        TUnk7F18BD34 *p = m_pUnk94;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk94;
    }

    {
        TUnk7F18BD34 *p = m_pUnk88;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk88;
    }

    {
        TUnk7F18BD34 *p = m_pUnk84;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk84;
    }

    {
        TUnk7F18BD34 *p = m_pUnkA0;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnkA0;
    }

    {
        TUnk7F18BD34 *p = m_pUnkAC;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnkAC;
    }

    {
        TUnk7F18BD34 *p = m_pUnk6C;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk6C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk5C;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk5C;
    }

    {
        TUnk7F0694B0 *p = m_pUnk68;
        p->Unk7F069764();
        delete m_pUnk68;
    }
}

void AEndLevelMenuState::Unk7F04C470()
{
    {
        TUnk7F18BD34 *p = m_pUnk64;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk64;
    }

    {
        TUnk7F18BD34 *p = m_pUnk60;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk60;
    }

    {
        TUnk7F18BD34 *p = m_pUnkB0;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnkB0;
    }

    {
        TUnk7F18BD34 *p = m_pUnkB4;
        if (p != TNULL) {
            p->Unk7F18BD10();
            p->m_uiUnk0C = 0;
            delete m_pUnkB4;
        }
    }

    {
        TUnk7F18BD34 *p = m_pUnkC4;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnkC4;
    }

    {
        TUnk7F18BD34 *p = m_pUnk6C;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk6C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk5C;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk5C;
    }

    m_pUnk68->Unk7F069764();
    delete m_pUnk68;
}

void AEndLevelMenuState::OnRemoval()
{
    lbl_801350BC->Unk7F0128C0();

    if (m_iState == 1)
        Unk7F04BB34();
    else if (m_iState == 2)
        Unk7F04C470();

    lbl_80135224->Unk7F0674FC(2);
    lbl_80135224->Unk7F0674FC(3);
    lbl_80135224->Unk7F0674FC(4);

    TUnk7F086C1C *pMgr = lbl_801352C8;
    if (lbl_801351E8->m_iUnk8 == 2) {
        lbl_80135138->m_iUnk74 = 1;
        pMgr->Unk7F088808();
        lbl_80135138->m_iUnk74 = 1;
    } else if (lbl_801351E8->m_iUnk8 == 1) {
        lbl_80135138->m_iUnk74 = 1;
        pMgr->Unk7F089424();
        lbl_80135138->m_iUnk74 = 1;
    } else if (lbl_801351E8->m_iUnk8 == 0) {
        AMainMenuState *pState = new (lbl_801361A0) AMainMenuState();
        pState->Unk7F050CE4(0);
    }

    lbl_801351E8->Unk7F050D14(0, 2);
    m_oUnkCC.ClearUnk0C();
    AGameState::OnRemoval();
}
