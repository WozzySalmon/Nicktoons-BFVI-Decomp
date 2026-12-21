// Stub written by tools/gen_class_stubs.py: only the registration of
// class SaveLoad: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState : public TObject {
public:
    virtual ~AGameState();
    static TClass ms_oClass;
};

class SaveLoad : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~SaveLoad() {};

    TUINT8 m_aUnk[0x2c];
};

TDEFINE_CLASS_NORUNTIME(SaveLoad, AGameState, 0x10000, 1);

class TUnk7F0A7828 {
public:
    TINT Unk7F0A7930(TINT a_iValue);
};

TINT TUnk7F0A7828::Unk7F0A7930(TINT a_iValue)
{
    return a_iValue * 4;
}

class TUnk7F0A7F4C {
public:
    TFLOAT m_fUnk0;   // 0x00
    TFLOAT m_fUnk4;   // 0x04
    TFLOAT m_fUnk8;   // 0x08
    TUINT8 m_uiUnkC;  // 0x0C
    TUINT8 m_uiUnkD;  // 0x0D
    TUINT8 m_uiUnkE;  // 0x0E
    TUINT8 m_uiUnkF;  // 0x0F
    TUINT8 m_uiUnk10; // 0x10

    void Unk7F0A8118(TFLOAT a_fValue);
    void Unk7F0A8120(TFLOAT a_fValue);
    void Unk7F0A8128(TFLOAT a_fValue);
    void Unk7F0A8130(TUINT8 a_uiValue);
    void Unk7F0A8154(TUINT8 a_uiValue);
    void Unk7F0A815C(TUINT8 a_uiValue);
    void Unk7F0A8164(TUINT8 a_uiValue);
    TUINT8 Unk7F0A816C();
};

void TUnk7F0A7F4C::Unk7F0A8118(TFLOAT a_fValue)
{
    m_fUnk0 = a_fValue;
}

void TUnk7F0A7F4C::Unk7F0A8120(TFLOAT a_fValue)
{
    m_fUnk4 = a_fValue;
}

void TUnk7F0A7F4C::Unk7F0A8128(TFLOAT a_fValue)
{
    m_fUnk8 = a_fValue;
}

void TUnk7F0A7F4C::Unk7F0A8130(TUINT8 a_uiValue)
{
    m_uiUnkC = a_uiValue;
}

void TUnk7F0A7F4C::Unk7F0A8154(TUINT8 a_uiValue)
{
    m_uiUnkE = a_uiValue;
}

void TUnk7F0A7F4C::Unk7F0A815C(TUINT8 a_uiValue)
{
    m_uiUnkF = a_uiValue;
}

void TUnk7F0A7F4C::Unk7F0A8164(TUINT8 a_uiValue)
{
    m_uiUnk10 = a_uiValue;
}

TUINT8 TUnk7F0A7F4C::Unk7F0A816C()
{
    return m_uiUnkC;
}

TINT Unk7F0A8174(TINT a_iIndex)
{
    return 1 << a_iIndex;
}
