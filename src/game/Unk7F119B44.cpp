// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASamPeelerSuit: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASam : public TObject {
public:
    virtual ~ASam();
    static TClass ms_oClass;
};

struct TUnk7F119B44Inner {
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TUINT8 m_aUnk24[0x78 - 0x24];
    TFLOAT m_fUnk78;
};

struct TUnk7F119B44Mid {
    TUINT8 m_aUnk[0x14];
    TUnk7F119B44Inner *m_pUnk14;
};

class TUnk7F119B44 {
public:
    void Unk7F11A31C();

    TUINT8 m_aUnk00[0x18];
    TINT m_iUnk18;
    TINT m_iUnk1C;
    void *m_pUnk20;
};

class ASamPeelerSuit : public ASam {
    TDECLARE_CLASS();

public:
    virtual ~ASamPeelerSuit() {};

    TINT Unk7F11AB24() const;
    TINT Unk7F11AB2C() const;
    TINT Unk7F11B568() const;
    TINT Unk7F11B570() const;
    TINT Unk7F11B578() const;
    TINT Unk7F11B580() const;
    TFLOAT Unk7F11B2B0() const;
    TFLOAT Unk7F11B2C0() const;
    TFLOAT Unk7F11B2D0() const;
    TFLOAT Unk7F11B38C() const;
    TFLOAT Unk7F11B39C() const;
    TFLOAT Unk7F11B3AC() const;
    TFLOAT Unk7F11B3BC() const;
    TINT Unk7F11B480() const;
    TINT Unk7F11B490() const;
    TINT Unk7F11B420(TINT a_iValue) const;
    TINT Unk7F11B278(TINT a_iValue) const;
    const TINT *Unk7F11B3CC() const;
    const TINT *Unk7F11B474() const;

    TUINT8 m_aUnk04[0x74];
    TUnk7F119B44Mid *m_pUnk78;
    TUINT8 m_aUnk7C[0x510 - 0x7c];
};

extern const TINT lbl_80065720[];
extern const TINT lbl_80065744[];

TDEFINE_CLASS_EXTERN(ASamPeelerSuit, ASam, 0x10000, 16);

void TUnk7F119B44::Unk7F11A31C() { m_iUnk18 = 0xff; }

TINT ASamPeelerSuit::Unk7F11AB24() const { return 0; }
TINT ASamPeelerSuit::Unk7F11AB2C() const { return 0; }
TINT ASamPeelerSuit::Unk7F11B568() const { return 1; }
TINT ASamPeelerSuit::Unk7F11B570() const { return 0; }
TINT ASamPeelerSuit::Unk7F11B578() const { return -1; }
TINT ASamPeelerSuit::Unk7F11B580() const { return 0; }

TFLOAT ASamPeelerSuit::Unk7F11B2B0() const {
    return m_pUnk78->m_pUnk14->m_fUnk0C;
}
TFLOAT ASamPeelerSuit::Unk7F11B2C0() const {
    return m_pUnk78->m_pUnk14->m_fUnk10;
}
TFLOAT ASamPeelerSuit::Unk7F11B2D0() const {
    return m_pUnk78->m_pUnk14->m_fUnk14;
}
TFLOAT ASamPeelerSuit::Unk7F11B38C() const {
    return m_pUnk78->m_pUnk14->m_fUnk78;
}
TFLOAT ASamPeelerSuit::Unk7F11B39C() const {
    return m_pUnk78->m_pUnk14->m_fUnk18;
}
TFLOAT ASamPeelerSuit::Unk7F11B3AC() const {
    return m_pUnk78->m_pUnk14->m_fUnk1C;
}
TFLOAT ASamPeelerSuit::Unk7F11B3BC() const {
    return m_pUnk78->m_pUnk14->m_fUnk20;
}
TINT ASamPeelerSuit::Unk7F11B480() const {
    return m_pUnk78->m_pUnk14->m_iUnk04;
}
TINT ASamPeelerSuit::Unk7F11B490() const {
    return m_pUnk78->m_pUnk14->m_iUnk08;
}
TINT ASamPeelerSuit::Unk7F11B420(TINT a_iValue) const {
    return a_iValue == 0x1f;
}
TINT ASamPeelerSuit::Unk7F11B278(TINT a_iValue) const {
    switch (a_iValue) {
    case 0x17: case 0x18: case 0x19: case 0x1a:
    case 0x1b: case 0x1c: case 0x1d: case 0x1e:
        return 1;
    default:
        return 0;
    }
}

const TINT *ASamPeelerSuit::Unk7F11B3CC() const { return lbl_80065720; }
const TINT *ASamPeelerSuit::Unk7F11B474() const { return lbl_80065744; }
