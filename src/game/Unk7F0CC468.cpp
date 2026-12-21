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

    TUINT8 m_aUnk00[0xc];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[0x116];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[0x70];
    TUINT32 m_uiUnk198;
    TUINT8 m_aUnk19C[0x10];
    void *m_pUnk1AC;
    TUINT8 m_aUnk1B0[0x3c];
};

TDEFINE_CLASS_NORUNTIME(AEnemy, ACharEntity, 0x10000, 1);

void AEnemy::Unk7F0CEFDC(void *a_pUnk)
{
    m_pUnk1AC = a_pUnk;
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
