// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEnemy: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACharEntity {
public:
    static TClass ms_oClass;
};

struct TUnk80135560Inner {
    TUINT8 m_aUnk00[0x18];
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TUINT8 m_aUnk20[0x34];
    TFLOAT m_fUnk54;
};

struct TUnk80135560 {
    TUINT8 m_aUnk00[0x350];
    TUnk80135560Inner *m_pUnk350;
};

extern TUnk80135560 *lbl_80135560 __asm__("lbl_80135560");

class TUnk7F170644 {
public:
    ~TUnk7F170644();
};

class TUnk7F0CC468 {
public:
    ~TUnk7F0CC468();

    TUINT8 m_aUnk00[0x4];
    void *m_pUnk04;
    void *m_pUnk08;
    TUnk7F170644 *m_pUnk0C;
};

extern TUnk7F0CC468 *lbl_80135554 __asm__("lbl_80135554");

class TUnk7F090298 {
public:
    void SetFlag2(TBOOL a_bUnk)
    {
        if (a_bUnk)
            m_ucFlags |= 2;
        else
            m_ucFlags &= ~2;
    }

    void SetFlag4(TBOOL a_bUnk)
    {
        if (a_bUnk)
            m_ucFlags |= 4;
        else
            m_ucFlags &= ~4;
    }

    TUINT8 m_aUnk00[0x20];
    TINT16 m_iUnk20;
    TUINT8 m_ucFlags;
    TUINT8 m_aUnk23[0x9];
};

class AEnemy {
    TDECLARE_CLASS();

public:
    virtual void Unk7F0CC7CC();
    virtual TBOOL Unk7F0CF07C();
    virtual TBOOL Unk7F0CF084();
    virtual TBOOL Unk7F0CF08C();
    virtual void Unk7F0CF094();
    virtual TBOOL Unk7F0CF098();
    virtual TBOOL Unk7F0CF0BC();
    virtual TBOOL Unk7F0CF0C4();
    virtual TBOOL Unk7F0CF0CC();
    virtual void Unk7F0CF0D4();
    virtual TBOOL Unk7F0CF0D8();
    virtual void Unk7F0CF0E0();
    virtual TBOOL Unk7F0CF0E4();
    virtual void Unk7F0CF0EC();
    virtual TBOOL Unk7F0CF0F0();
    virtual void Unk7F0CF0F8();
    virtual TBOOL Unk7F0CF12C();
    virtual void Unk7F0CF134();
    virtual void Unk7F0CF140();
    virtual void Unk7F0CCE74();
    virtual TFLOAT Unk7F0CED24();
    virtual TFLOAT Unk7F0CED34();
    virtual TFLOAT Unk7F0CED44();
    virtual TFLOAT Unk7F0CF0A0();
    virtual TFLOAT Unk7F0CF0FC();
    virtual TFLOAT Unk7F0CF108();
    virtual TFLOAT Unk7F0CF114();
    virtual TFLOAT Unk7F0CF120();
    virtual TBOOL Unk7F0CF138();

    void Unk7F0CEFDC(void *a_pUnk);

    TBOOL Unk7F0CE2BC();
    void Unk7F0CE4F0();
    void Unk7F0CE580();
    TBOOL Unk7F0CE5A4();
    void Unk7F0CE5BC();
    void Unk7F0CEB54();
    void Unk7F0CF0AC(TINT a_iAmount);

    void Unk7F0CC808() __asm__("fn_7F0CC808");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0CC2B0(TBOOL a_bUnk) __asm__("fn_7F0CC2B0");

    void Unk7F0CCBB0(TBOOL a_bUnk);
    void Unk7F0CCC04(TBOOL a_bUnk);
    void Unk7F0CEF04();

    TUINT8 m_aUnk00[0xc];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[0x116];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[0xc];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[0x8];
    TUINT8 m_aUnk140[0x58];
    TUINT32 m_uiUnk198;
    TUINT8 m_aUnk19C[0x10];
    void *m_pUnk1AC;
    TINT m_iUnk1B0;
    TINT m_iUnk1B4;
    TINT m_iUnk1B8;
    TINT m_iUnk1BC;
    TUnk7F090298 m_oUnk1C0;
};

TDEFINE_CLASS_NORUNTIME(AEnemy, ACharEntity, 0x10000, 1);

void AEnemy::Unk7F0CEFDC(void *a_pUnk)
{
    m_pUnk1AC = a_pUnk;
}

void AEnemy::Unk7F0CCBB0(TBOOL a_bUnk)
{
    Unk7F0CC2B0(a_bUnk);
    m_oUnk1C0.SetFlag2(a_bUnk);
}

void AEnemy::Unk7F0CCC04(TBOOL a_bUnk)
{
    m_oUnk1C0.SetFlag4(a_bUnk);
}

void AEnemy::Unk7F0CEF04()
{
    if (m_iUnk1B0 == 0)
        return;
    if (--m_iUnk1B8 >= 0)
        return;
    if (m_iUnk1BC != 0)
        m_iUnk1B8 = m_iUnk1B4;
    else
        m_iUnk1B8 = -1;
}

TUnk7F0CC468::~TUnk7F0CC468()
{
    delete m_pUnk0C;
    m_pUnk0C = TNULL;
    lbl_80135554 = TNULL;
}

TBOOL AEnemy::Unk7F0CE2BC()
{
    Unk7F0CC808();
    return TTRUE;
}

void AEnemy::Unk7F0CE4F0()
{
    SetState(0);
}

void AEnemy::Unk7F0CE580()
{
    SetState(0);
}

TBOOL AEnemy::Unk7F0CE5A4()
{
    if (m_iState == 0)
        return TFALSE;
    return TTRUE;
}

void AEnemy::Unk7F0CE5BC()
{
    SetState(1);
}

void AEnemy::Unk7F0CEB54()
{
    SetState(0x11);
}

void AEnemy::Unk7F0CF0AC(TINT a_iAmount)
{
    m_iUnk124 -= a_iAmount;
}

inline void AEnemy::Unk7F0CC7CC()
{
}

inline TBOOL AEnemy::Unk7F0CF07C()
{
    return TFALSE;
}

inline TBOOL AEnemy::Unk7F0CF084()
{
    return TTRUE;
}

inline TBOOL AEnemy::Unk7F0CF08C()
{
    return TTRUE;
}

inline void AEnemy::Unk7F0CF094()
{
}

inline TBOOL AEnemy::Unk7F0CF098()
{
    return TFALSE;
}

inline TBOOL AEnemy::Unk7F0CF0BC()
{
    return TFALSE;
}

inline TBOOL AEnemy::Unk7F0CF0C4()
{
    return TTRUE;
}

inline TBOOL AEnemy::Unk7F0CF0CC()
{
    return TFALSE;
}

inline void AEnemy::Unk7F0CF0D4()
{
}

inline TBOOL AEnemy::Unk7F0CF0D8()
{
    return TTRUE;
}

inline void AEnemy::Unk7F0CF0E0()
{
}

inline TBOOL AEnemy::Unk7F0CF0E4()
{
    return TTRUE;
}

inline void AEnemy::Unk7F0CF0EC()
{
}

inline TBOOL AEnemy::Unk7F0CF0F0()
{
    return TTRUE;
}

inline void AEnemy::Unk7F0CF0F8()
{
}

inline TBOOL AEnemy::Unk7F0CF12C()
{
    return TFALSE;
}

inline void AEnemy::Unk7F0CF134()
{
}

inline void AEnemy::Unk7F0CF140()
{
}

inline void AEnemy::Unk7F0CCE74()
{
    m_uiUnk198 |= 1;
}

inline TFLOAT AEnemy::Unk7F0CED24()
{
    return lbl_80135560->m_pUnk350->m_fUnk18;
}

inline TFLOAT AEnemy::Unk7F0CED34()
{
    return lbl_80135560->m_pUnk350->m_fUnk1C;
}

inline TFLOAT AEnemy::Unk7F0CED44()
{
    return lbl_80135560->m_pUnk350->m_fUnk54;
}

inline TFLOAT AEnemy::Unk7F0CF0A0()
{
    return 0.0f;
}

inline TFLOAT AEnemy::Unk7F0CF0FC()
{
    return 0.0f;
}

inline TFLOAT AEnemy::Unk7F0CF108()
{
    return 0.0f;
}

inline TFLOAT AEnemy::Unk7F0CF114()
{
    return 0.0f;
}

inline TFLOAT AEnemy::Unk7F0CF120()
{
    return 0.0f;
}

inline TBOOL AEnemy::Unk7F0CF138()
{
    return TFALSE;
}
