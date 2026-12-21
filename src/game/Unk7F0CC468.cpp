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

class AEnemy {
    TDECLARE_CLASS();

public:
    virtual void Unk7F0CC7CC();
    virtual TBOOL Unk7F0CF07C();
    virtual void Unk7F0CF094();
    virtual void Unk7F0CF0D4();
    virtual void Unk7F0CF0E0();
    virtual void Unk7F0CF0EC();
    virtual void Unk7F0CF0F8();
    virtual void Unk7F0CF134();
    virtual void Unk7F0CF140();

    void Unk7F0CEFDC(void *a_pUnk);

    TUINT8 m_aUnk[0x1ac];
    void *m_pUnk1AC;
    TUINT8 m_aUnk1B0[0x3c];
};

TDEFINE_CLASS_NORUNTIME(AEnemy, ACharEntity, 0x10000, 1);

void AEnemy::Unk7F0CEFDC(void *a_pUnk)
{
    m_pUnk1AC = a_pUnk;
}

inline void AEnemy::Unk7F0CC7CC()
{
}

inline TBOOL AEnemy::Unk7F0CF07C()
{
    return TFALSE;
}

inline void AEnemy::Unk7F0CF094()
{
}

inline void AEnemy::Unk7F0CF0D4()
{
}

inline void AEnemy::Unk7F0CF0E0()
{
}

inline void AEnemy::Unk7F0CF0EC()
{
}

inline void AEnemy::Unk7F0CF0F8()
{
}

inline void AEnemy::Unk7F0CF134()
{
}

inline void AEnemy::Unk7F0CF140()
{
}
