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

class ACharEntity {
    TDECLARE_CLASS();

public:
    virtual TINT Unk7F0C49F0() { return m_iUnk160; }
    virtual TINT Unk7F0C49F8() { return m_iUnk15C; }
    virtual void Unk7F0C4A74() {}
    virtual void Unk7F0C4A94() {}
    virtual void Unk7F0C4A98() {}
    virtual void Unk7F0C4AA4() {}
    virtual void Unk7F0C4AB0() {}
    virtual void Unk7F0C4ABC() {}
    virtual void Unk7F0C4AC8() {}
    virtual void Unk7F0C4AD4() {}

    TUINT8 m_aUnk[0x158];
    TINT m_iUnk158;
    TINT m_iUnk15C;
    TINT m_iUnk160;
    TINT m_iUnk164;
    TUINT8 m_aUnk168[4];
};

TDEFINE_CLASS_NORUNTIME(ACharEntity, AVisibleEntity, 0x10000, 1);
