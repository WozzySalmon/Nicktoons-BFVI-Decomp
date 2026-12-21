// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASavageCabbageLeaves: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

void fn_7F0268FC(void *a_pObj, const TVector4 &a_rVec) __asm__("fn_7F0268FC");
TFLOAT fn_7F1724A4(const TVector4 &a_rVec) __asm__("Magnitude__C8TVector4");

class TModelAnimInterface {
public:
    TINT Unk7F028700(const TCHAR *a_szName) __asm__("fn_7F028700");
};

class TUnk7F028700Sub44 {
public:
    TUINT8 m_aUnk00[0x2c];
    void *m_pUnk2C;
};

class AModelInstance {
public:
    TUINT8 m_aUnk00[0x44];
    TUnk7F028700Sub44 *m_pUnk44;
    TModelAnimInterface *m_pUnk48;
    void *m_pUnk4C;
};

class TUnk7F161E30 {
public:
    TUnk7F161E30(TObject *a_pOwner, const TCHAR *a_szFile) __asm__("fn_7F161E30");

    TUINT8 m_aUnk00[0x0c];
    AModelInstance *m_pUnk0C;
    TUINT8 m_aUnk10[0x04];
};

class TUnk7F1648D0 {
public:
    void Load(const TCHAR *a_szFile, TUnk7F161E30 *a_pComp) __asm__("fn_7F164A04");

    TUINT8 m_aUnk00[0x88];
};

class TUnk7F081F48 {
public:
    TUnk7F081F48() __asm__("fn_7F081F48");
    void Init(void *a_pUnk, void *a_pUnk2) __asm__("fn_7F081F8C");

    TUINT8 m_aUnk00[0x08];
    void *m_pUnk08;
    void *m_pUnk0C;
    TUINT8 m_aUnk10[0x40];
};

class TUnk7F082750 {
public:
    TUnk7F082750(TObject *a_pOwner, TINT a_iUnk, TINT a_iFlags) __asm__("fn_7F082750");

    TUINT8 m_aUnk00[0x80];
    TUINT32 m_uiFlags80;
    TUnk7F081F48 *m_pUnk84;
    TUINT8 m_aUnk88[0x04];
    TINT m_iUnk8C;
    TUINT8 m_aUnk90[0x40];
};

class ABaseEntity {
public:
    static TClass ms_oClass;
};

class ASavageCabbageLeaves : public TObject {
    TDECLARE_CLASS();

public:
    void Unk7F0C2090(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0C211C() __asm__("fn_7F0C211C");
    void Unk7F0C2284(TVector4 a_oVec) __asm__("fn_7F0C2284");
    void Unk7F0F7C00(const TVector4 &a_rVec);
    void Unk7F0F7CD4(TVector4 a_oVec);
    void Unk7F0F7ECC();
    void Unk7F0F7EFC();
    void Unk7F0F7F20();
    void Unk7F0F7F50();
    void Unk7F0F7F74();
    void Unk7F0F7738(TINT a_iUnk);
    void Unk7F0F8058();
    void *Unk7F0F8220();

    TUINT8 m_aUnk04[0x0c - 0x04];
    TINT16 m_iState;
    TINT16 m_iUnk0E;
    TUINT8 m_aUnk10[0x40 - 0x10];
    TVector4 m_vUnk40;
    TVector4 m_vUnk50;
    TUINT32 m_uiFlags60;
    TUINT8 m_aUnk64[0x68 - 0x64];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x70 - 0x6c];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x90 - 0x74];
    TINT m_iOpen30;
    TINT m_iOpen30Loop;
    TINT m_iOpen60;
    TINT m_iOpen60Loop;
    TINT m_iOpen100;
    TINT m_iOpen100Loop;
    TINT m_iClosing;
    TINT m_iClosed;
    TINT m_iShake;
    TINT m_iMunch;
    TINT m_iUnkB8;
    TINT m_iUnkBC;
    TUnk7F161E30 *m_pUnkC0;
    TUnk7F082750 *m_pUnkC4;
    TUnk7F1648D0 m_oUnkC8;
};

TDEFINE_CLASS_NORUNTIME(ASavageCabbageLeaves, ABaseEntity, 0x10000, 1);

void ASavageCabbageLeaves::Unk7F0F7C00(const TVector4 &a_rVec)
{
    m_vUnk40 = a_rVec;
    *m_pUnk70 |= 0x8000;
    fn_7F0268FC(m_pUnkC0->m_pUnk0C, a_rVec);
}

void ASavageCabbageLeaves::Unk7F0F7CD4(TVector4 a_oVec)
{
    Unk7F0C2284(a_oVec);
    m_fUnk68 = fn_7F1724A4(a_oVec);
}

void ASavageCabbageLeaves::Unk7F0F7ECC()
{
    if (m_iState != 7)
        Unk7F0C2090(6);
}

void ASavageCabbageLeaves::Unk7F0F7EFC()
{
    Unk7F0C2090(8);
}

void ASavageCabbageLeaves::Unk7F0F7F20()
{
    if (m_iState == 8)
        Unk7F0C2090(5);
}

void ASavageCabbageLeaves::Unk7F0F7F50()
{
    Unk7F0C2090(9);
}

void ASavageCabbageLeaves::Unk7F0F7F74()
{
    Unk7F0C2090(7);
}

void ASavageCabbageLeaves::Unk7F0F8058()
{
}

void ASavageCabbageLeaves::Unk7F0F7738(TINT a_iUnk)
{
    m_iUnkBC = a_iUnk;
    Unk7F0C211C();
    switch (a_iUnk) {
    case 0: {
        m_pUnkC0 = new TUnk7F161E30(this, "InnerLeaves.trb");
        m_oUnkC8.Load("InnerLeaves.trb", m_pUnkC0);
        TModelAnimInterface *pAnim = m_pUnkC0->m_pUnk0C->m_pUnk48;
        m_iClosed = pAnim->Unk7F028700("closed_inl");
        m_iClosing = pAnim->Unk7F028700("closing_inl");
        m_iOpen30 = pAnim->Unk7F028700("open30_inl");
        m_iOpen60 = pAnim->Unk7F028700("open60_inl");
        m_iOpen100 = pAnim->Unk7F028700("open100_inl");
        m_iOpen30Loop = pAnim->Unk7F028700("open30loop_inl");
        m_iOpen60Loop = pAnim->Unk7F028700("open60loop_inl");
        m_iOpen100Loop = pAnim->Unk7F028700("open100loop_inl");
        m_iShake = pAnim->Unk7F028700("shake_inl");
        m_iMunch = pAnim->Unk7F028700("munch_inl");
        break;
    }
    case 1: {
        m_pUnkC0 = new TUnk7F161E30(this, "MiddleLeaves.trb");
        m_oUnkC8.Load("MiddleLeaves.trb", m_pUnkC0);
        TModelAnimInterface *pAnim = m_pUnkC0->m_pUnk0C->m_pUnk48;
        m_iClosed = pAnim->Unk7F028700("closed_mdl");
        m_iClosing = pAnim->Unk7F028700("closing_mdl");
        m_iOpen30 = pAnim->Unk7F028700("open30_mdl");
        m_iOpen60 = pAnim->Unk7F028700("open60_mdl");
        m_iOpen100 = pAnim->Unk7F028700("open100_mdl");
        m_iOpen30Loop = pAnim->Unk7F028700("open30loop_mdl");
        m_iOpen60Loop = pAnim->Unk7F028700("open60loop_mdl");
        m_iOpen100Loop = pAnim->Unk7F028700("open100loop_mdl");
        m_iShake = pAnim->Unk7F028700("shake_mdl");
        m_iMunch = pAnim->Unk7F028700("munch_mdl");
        break;
    }
    case 2: {
        m_pUnkC0 = new TUnk7F161E30(this, "OuterLeaves.trb");
        m_oUnkC8.Load("OuterLeaves.trb", m_pUnkC0);
        TModelAnimInterface *pAnim = m_pUnkC0->m_pUnk0C->m_pUnk48;
        m_iClosed = pAnim->Unk7F028700("closed_otl");
        m_iClosing = pAnim->Unk7F028700("closing_otl");
        m_iOpen30 = pAnim->Unk7F028700("open30_otl");
        m_iOpen60 = pAnim->Unk7F028700("open60_otl");
        m_iOpen100 = pAnim->Unk7F028700("open100_otl");
        m_iOpen30Loop = pAnim->Unk7F028700("open30loop_otl");
        m_iOpen60Loop = pAnim->Unk7F028700("open60loop_otl");
        m_iOpen100Loop = pAnim->Unk7F028700("open100loop_otl");
        m_iShake = pAnim->Unk7F028700("shake_otl");
        m_iMunch = pAnim->Unk7F028700("munch_otl");
        break;
    }
    }
    if (m_pUnkC4 == TNULL) {
        m_pUnkC4 = new TUnk7F082750(this, 1, -1);
        void *pUnk = m_pUnkC0->m_pUnk0C->m_pUnk44->m_pUnk2C;
        TUnk7F081F48 *pData = new TUnk7F081F48();
        pData->Init(pUnk, m_pUnkC0->m_pUnk0C->m_pUnk4C);
        m_pUnkC4->m_pUnk84 = pData;
        m_pUnkC4->m_uiFlags80 |= 1;
        m_pUnkC4->m_iUnk8C = 0;
    }
    m_uiFlags60 = 0x200;
    Unk7F0C2090(7);
}

void *ASavageCabbageLeaves::Unk7F0F8220()
{
    return m_pUnkC4;
}
