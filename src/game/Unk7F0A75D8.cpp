// Stub written by tools/gen_class_stubs.py: only the registration of
// class SaveLoad: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TUtil.h"


extern TINT lbl_80135764 __asm__("lbl_80135764");
void Unk7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");

class AGameState : public TObject {
public:
    virtual ~AGameState();
    virtual void OnActivate() __asm__("fn_7F045820");
    virtual void OnDeactivate() __asm__("fn_7F0458D4");
    static TClass ms_oClass;
};

class SaveLoad : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~SaveLoad() {};
    virtual void OnActivate();
    virtual void OnDeactivate();

    TUINT8 m_aUnk[0x28];
    TINT m_iUnk2C;
};

TDEFINE_CLASS_NORUNTIME(SaveLoad, AGameState, 0x10000, 1);

class TUnk7F0A7828 {
public:
    TUINT8 m_aUnk[0x30];
    TFLOAT m_fUnk30;

    TINT Unk7F0A7930(TINT a_iValue);
    void Unk7F0A7894();
    void Unk7F0A78A4();
    TBOOL Unk7F0A78C4(TFLOAT a_fValue);
    void Unk7F0A4380() __asm__("fn_7F0A4380");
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
    void Unk7F0A8138(void *a_pValue);
    void Unk7F0A8120(TFLOAT a_fValue);
    void Unk7F0A8128(TFLOAT a_fValue);
    void Unk7F0A8130(TUINT8 a_uiValue);
    void Unk7F0A8154(TUINT8 a_uiValue);
    void Unk7F0A815C(TUINT8 a_uiValue);
    void Unk7F0A8164(TUINT8 a_uiValue);
    TUINT8 Unk7F0A816C();
    void Unk7F0A7F4C() __asm__("fn_7F0A7F4C");
};

class TUnk7F0A7D38 {
public:
    TUINT8 m_aUnk0[8];
    TINT m_iUnk8;
    TUINT8 m_aUnkC[0x414];
    TUnk7F0A7F4C m_oUnk420;

    void Unk7F0A7D38();
};

class TUnk7F0A7C60 {
public:
    TUINT m_uiUnk0;
    TUINT m_uiUnk4;
    TUINT8 *m_pUnk8;
    TUnk7F0A7D38 *m_pUnkC;

    void Unk7F0A7D5C();
    void Unk7F0A7DE4();
    void Unk7F0A7F20(TUnk7F0A7C60 *a_pSrc);
    TINT Unk7F0A7ED4() __asm__("fn_7F0A7ED4");
};

class TUnk7F0A7938 {
public:
    TFLOAT m_fUnk0;
    TINT16 m_iUnk4;
    TINT16 m_iUnk6;
    TINT m_iUnk8;

    TUnk7F0A7938();
    void Unk7F0A7968();
};

class TUnk7F0A79E0 {
public:
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;

    TUnk7F0A79E0();
    void Unk7F0A7A10();
    TBOOL Unk7F0A7A38();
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

void TUnk7F0A7828::Unk7F0A7894()
{
    m_fUnk30 = 0.0f;
}

void TUnk7F0A7828::Unk7F0A78A4()
{
    Unk7F0A4380();
}

TBOOL TUnk7F0A7828::Unk7F0A78C4(TFLOAT a_fValue)
{
    m_fUnk30 += a_fValue;
    return m_fUnk30 <= 3.0f;
}

void TUnk7F0A7938::Unk7F0A7968()
{
    m_fUnk0 = -1.0f;
    m_iUnk4 = 0;
    m_iUnk6 = 0;
    m_iUnk8 = 0;
}

void TUnk7F0A79E0::Unk7F0A7A10()
{
    m_iUnk4 = -1;
    m_iUnk0 = -1;
    m_iUnk8 = 0;
    m_iUnkC = 0;
    m_iUnk10 = 0;
    m_iUnk14 = 0;
    m_iUnk18 = 0;
}

TBOOL TUnk7F0A79E0::Unk7F0A7A38()
{
    if (m_iUnk4 < 0)
        return TFALSE;
    return m_iUnk0 >= 0;
}

void TUnk7F0A7D38::Unk7F0A7D38()
{
    m_oUnk420.Unk7F0A7F4C();
}

void TUnk7F0A7C60::Unk7F0A7D5C()
{
    m_pUnkC->Unk7F0A7D38();
}

void TUnk7F0A7F4C::Unk7F0A8138(void *a_pValue)
{
    if (a_pValue != TNULL)
        m_uiUnkD = 1;
    else
        m_uiUnkD = 0;
}

TINT Unk7F0A8180(TINT a_iIndex1, TINT a_iIndex2)
{
    return (1 << a_iIndex1) | (1 << a_iIndex2);
}

TUnk7F0A7938::TUnk7F0A7938()
{
    Unk7F0A7968();
}

TUnk7F0A79E0::TUnk7F0A79E0()
{
    Unk7F0A7A10();
}

void TUnk7F0A7C60::Unk7F0A7DE4()
{
    m_pUnkC->m_iUnk8 = Unk7F0A7ED4();
}

void TUnk7F0A7C60::Unk7F0A7F20(TUnk7F0A7C60 *a_pSrc)
{
    TUtil::MemCopy(m_pUnk8, a_pSrc->m_pUnk8, m_uiUnk0);
}

void SaveLoad::OnActivate()
{
    m_iUnk2C = lbl_80135764;
    Unk7F18C6E4(0x40);
    AGameState::OnActivate();
}

void SaveLoad::OnDeactivate()
{
    Unk7F18C6E4(m_iUnk2C);
    AGameState::OnDeactivate();
}
