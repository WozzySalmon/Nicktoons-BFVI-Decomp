// Unit 0x7F04ACD4-0x7F04C94C: AEndLevelMenuState.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TMemory.h"

class TUnk7F18BD34Node : public T2GenericDList::Node {
public:
    virtual ~TUnk7F18BD34Node();
    virtual void Unk7F18BED0() __asm__("fn_7F18BED0");
    virtual void Unk7F18BF44() __asm__("fn_7F18BF44");
    virtual void Unk7F18C320() __asm__("fn_7F18C320");
    virtual void Unk7F18C3F0() __asm__("fn_7F18C3F0");
    virtual void Unk7F18C4A8() __asm__("fn_7F18C4A8");
    virtual void Unk7F18C750() __asm__("fn_7F18C750");
    virtual void Unk7F18C758() __asm__("fn_7F18C758");
    virtual void Unk7F18C740() __asm__("fn_7F18C740");
    virtual void Unk7F18C748() __asm__("fn_7F18C748");
    virtual void Unk7F18C4BC() __asm__("fn_7F18C4BC");
    virtual void Unk7F18C4C8() __asm__("fn_7F18C4C8");
    virtual void Unk7F18C534() __asm__("fn_7F18C534");
    virtual void Unk7F18C710() __asm__("fn_7F18C710");
    virtual void Unk7F18C67C() __asm__("fn_7F18C67C");
    virtual void Unk7F18C718() __asm__("fn_7F18C718");
    virtual void Unk7F18C654() __asm__("fn_7F18C654");
    virtual void Unk7F18C5A0() __asm__("fn_7F18C5A0");
};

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

class AGameState : public TObject {
public:
    virtual ~AGameState();
    virtual void Unk7F045AF8() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk7F045AFC() __asm__("Unk7F045AFC__10AGameState");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");
    virtual void OnInsertion() __asm__("fn_7F045518");
    virtual void OnRemoval() __asm__("fn_7F0455CC");
    virtual void Unk7F045748() __asm__("fn_7F045748");
    virtual void OnResume(AGameState *a_pPrev) __asm__("fn_7F04568C");
    virtual void OnActivate() __asm__("fn_7F045820");
    virtual void OnDeactivate() __asm__("fn_7F0458D4");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TINT Unk7F045B0C() __asm__("Unk7F045B0C__10AGameState");
    virtual TINT Unk7F045B14() __asm__("Unk7F045B14__10AGameState");

    static TClass ms_oClass;
    TUINT8 m_aUnk[0x28];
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

class ABaseMenuState : public TObject {
public:
    virtual ~ABaseMenuState();
    void Unk7F050CE4(TINT a_iUnk) __asm__("Unk7F050CE4__14ABaseMenuStatei");
};

class AMainMenuState : public ABaseMenuState {
public:
    AMainMenuState() __asm__("fn_7F04FD6C");

    TUINT8 m_aUnk[0x15C8];
};

class TUnk7F05023C {
public:
    void Unk7F050D14(TINT a_iUnk4, TINT a_iUnk8) __asm__("Unk7F050D14__12TUnk7F05023Cii");

    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
};

class TUnk7F02EB14 {
public:
    TUINT8 m_aUnk[0x74];
    TINT m_iUnk74;
};

class TUnk7F086C1C {
public:
    void Unk7F088808() __asm__("fn_7F088808");
    void Unk7F089424() __asm__("fn_7F089424");
};

class TUnk7F067140 {
public:
    void Unk7F0674FC(TINT a_iUnk) __asm__("fn_7F0674FC");
};

class TUnk801350BC {
public:
    void Unk7F0128C0() __asm__("fn_7F0128C0");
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
