// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACharEntity: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AVisibleEntity {
public:
    static TClass ms_oClass;
};

class TUnk7F14AAB4 {
public:
    TUINT8 m_aUnk00[0xC];
    void *m_pUnk0C;
};

class ACharEntity {
    TDECLARE_CLASS();

public:
    virtual TUnk7F14AAB4 *Unk7F0C4A00() { return m_pUnk164; }
    virtual TINT Unk7F0C4A08() { return m_iUnk158; }
    virtual TINT Unk7F0C49F0() { return m_iUnk160; }
    virtual TINT Unk7F0C49F8() { return m_iUnk15C; }
    virtual void *Unk7F0C4848() { return m_pUnk164->m_pUnk0C; }
    virtual TFLOAT Unk7F0C4A10() { return 0.2f; }
    virtual TFLOAT Unk7F0C4A1C() { return 5.0f; }
    virtual TFLOAT Unk7F0C4A28() { return 1.5f; }
    virtual TFLOAT Unk7F0C4A34() { return 4.0f; }
    virtual TFLOAT Unk7F0C4A40() { return 5.0f; }
    virtual TINT Unk7F0C4A5C() { return m_iUnk124 <= 0; }
    virtual TFLOAT Unk7F0C4A88() { return 1.0f; }
    virtual TINT Unk7F0C4ACC() { return 1; }
    virtual TINT Unk7F0C4AD8() { return 1; }
    virtual TINT Unk7F0C4A4C() { return 1; }
    virtual TINT Unk7F0C4A54() { return 5; }
    virtual void Unk7F0C4A74() {}
    virtual TINT Unk7F0C4A78() { return 0; }
    virtual TINT Unk7F0C4A80() { return 0; }
    virtual void Unk7F0C4A94() {}
    virtual void Unk7F0C4A98() {}
    virtual TINT Unk7F0C4A9C() { return 0; }
    virtual void Unk7F0C4AA4() {}
    virtual TINT Unk7F0C4AA8() { return 0; }
    virtual void Unk7F0C4AB0() {}
    virtual TINT Unk7F0C4AB4() { return 0; }
    virtual void Unk7F0C4ABC() {}
    virtual TINT Unk7F0C4AC0() { return 1; }
    virtual void Unk7F0C4AC8() {}
    virtual void Unk7F0C4AD4() {}

    TUINT8 m_aUnk[0x124];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[0x30];
    TINT m_iUnk158;
    TINT m_iUnk15C;
    TINT m_iUnk160;
    TUnk7F14AAB4 *m_pUnk164;
    TUINT8 m_aUnk168[4];
};

TDEFINE_CLASS_NORUNTIME(ACharEntity, AVisibleEntity, 0x10000, 1);
