// Unit 0x7F04ACD4-0x7F04C94C: AEndLevelMenuState.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TMemory.h"
#include "game/AGameState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk80135080.h"
#include "game/TUnk80135098.h"
#include "game/TUnk7F02EB14.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F18BD34.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk801350BC.h"

class TUnk7F0694B0 : public TUnk7F18BD34 {
public:
    virtual ~TUnk7F0694B0();
    virtual void Unk7F069764() __asm__("fn_7F069764");
};

class AEndLevelMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    AEndLevelMenuState(const TString8 &a_rString);
    virtual ~AEndLevelMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT Unk7F045B0C();

    void Unk7F04AF44();
    void Unk7F04AF90() __asm__("fn_7F04AF90");
    void Unk7F04BB34() __asm__("fn_7F04BB34");
    void Unk7F04BF3C() __asm__("fn_7F04BF3C");
    void Unk7F04C470();
    void Unk7F04C818();

    TString8 m_oUnk2C;
    TINT m_iState;
    TUnk7F008A70 m_oUnk3C;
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
    void Unk7F067474(TINT a_iUnk) __asm__("fn_7F067474");
    TUnk7F18BD34 *Unk7F0676B4() __asm__("Unk7F0676B4__12TUnk7F067140");
    void Unk7F0674FC(TINT a_iUnk) __asm__("fn_7F0674FC");
};

extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");
extern TUnk7F067140 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

extern TUnk80135080 *lbl_80135080 __asm__("lbl_80135080");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");

TDEFINE_CLASS_NORUNTIME(AEndLevelMenuState, AGameState, 0x10000, 1);

AEndLevelMenuState::AEndLevelMenuState(const TString8 &a_rString)
    : m_oUnk2C(a_rString), m_iState(0), m_iUnkC8(0)
{
    lbl_80135098->Unk7F00A374(0);
    m_oUnk3C.Unk7F00976C(1, 0, -1.0f);
}

AEndLevelMenuState::~AEndLevelMenuState() {}

TBOOL AEndLevelMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oUnk3C.Unk7F008E50(a_fDeltaTime);
    if (m_iState == 0) {
        if (lbl_80135080->Unk7F005708())
            return AGameState::OnUpdate(a_fDeltaTime);
        Unk7F04AF44();
        Unk7F04AF90();
        m_iState = 1;
    }
    if (m_oUnk3C.Unk7F0097D0(1)) {
        if (m_iState != 1)
            return TTRUE;
        Unk7F04BB34();
        m_iState = 2;
        Unk7F04BF3C();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AEndLevelMenuState::OnInsertion()
{
    TUnk7F067140 *pUnk = lbl_80135224;
    pUnk->Unk7F067474(2);
    pUnk->Unk7F067474(4);
    pUnk->Unk7F067474(3);
    m_iState = 0;

    TFLOAT fWidth;
    TFLOAT fHeight;
    pUnk->Unk7F0676B4()->Unk7F18C4A8(&fWidth, &fHeight);
    m_oUnkCC.TUnk7F18BD34Node::Unk7F18C4BC(fWidth, fHeight);
    AGameState::OnInsertion();
}

void AEndLevelMenuState::Unk7F04AF44()
{
    if (lbl_801350BC->m_iUnk08 != 0x1D) {
        lbl_801350BC->Unk7F0128C0();
        lbl_801350BC->Unk7F011FA0(0x1D, 1.0f, 30.0f);
    }
}

void AEndLevelMenuState::Unk7F04BB34()
{
    {
        TUnk7F18BD34 *p = m_pUnk64;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk64;
    }

    {
        TUnk7F18BD34 *p = m_pUnk60;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk60;
    }

    {
        TUnk7F18BD34 *p = m_pUnk78;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk78;
    }

    {
        TUnk7F18BD34 *p = m_pUnk7C;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk7C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk80;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk80;
    }

    {
        TUnk7F18BD34 *p = m_pUnk74;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk74;
    }

    {
        TUnk7F18BD34 *p = m_pUnk70;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk70;
    }

    {
        TUnk7F18BD34 *p = m_pUnk8C;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk8C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk90;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk90;
    }

    {
        TUnk7F18BD34 *p = m_pUnk94;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk94;
    }

    {
        TUnk7F18BD34 *p = m_pUnk88;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk88;
    }

    {
        TUnk7F18BD34 *p = m_pUnk84;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk84;
    }

    {
        TUnk7F18BD34 *p = m_pUnkA0;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnkA0;
    }

    {
        TUnk7F18BD34 *p = m_pUnkAC;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnkAC;
    }

    {
        TUnk7F18BD34 *p = m_pUnk6C;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk6C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk5C;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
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
        p->m_iUnk0C = 0;
        delete m_pUnk64;
    }

    {
        TUnk7F18BD34 *p = m_pUnk60;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk60;
    }

    {
        TUnk7F18BD34 *p = m_pUnkB0;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnkB0;
    }

    {
        TUnk7F18BD34 *p = m_pUnkB4;
        if (p != TNULL) {
            p->Unk7F18BD10();
            p->m_iUnk0C = 0;
            delete m_pUnkB4;
        }
    }

    {
        TUnk7F18BD34 *p = m_pUnkC4;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnkC4;
    }

    {
        TUnk7F18BD34 *p = m_pUnk6C;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
        delete m_pUnk6C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk5C;
        p->Unk7F18BD10();
        p->m_iUnk0C = 0;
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

void AEndLevelMenuState::OnActivate()
{
    lbl_801351E8->Unk7F051010(0x3B);
    lbl_801351E8->Unk7F050EAC();
    lbl_80135224->Unk7F0676B4()->Unk7F18BE50(&m_oUnkCC);
}

void AEndLevelMenuState::OnDeactivate()
{
    m_oUnkCC.ClearUnk0C();
    lbl_801351E8->Unk7F050E54();
}

void AEndLevelMenuState::Unk7F04C818()
{
    m_iUnkC8 = 1;
    lbl_801351E8->Unk7F050D14(1, 0);
}

TINT AEndLevelMenuState::Unk7F045B0C()
{
    return TTRUE;
}
