// Stub written by tools/gen_class_stubs.py: only the registration of
// class SaveLoad: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector4.h"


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
    TBOOL Unk7F0A8074() __asm__("fn_7F0A8074");
    void Unk7F0A7FC4() __asm__("fn_7F0A7FC4");
};

class TUnk7F0A7938 {
public:
    TFLOAT m_fUnk0;
    TINT16 m_iUnk4;
    TINT16 m_iUnk6;
    TINT m_iUnk8;

    TUnk7F0A7938();
    void Unk7F0A7968();
    TBOOL Unk7F0A798C() __asm__("fn_7F0A798C");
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

class TUnk7F0A7A5C : public TUnk7F0A79E0 {
public:
    TINT m_aiUnk1C[44];     // 0x1C
    TUINT8 m_aUnkCC[8];     // 0xCC
    TINT m_iUnkD4;          // 0xD4
    TUINT8 m_auiUnkD8[13];  // 0xD8
    TUINT8 m_aUnkE5[3];     // 0xE5
    TUnk7F0A7938 m_aoUnkE8[9]; // 0xE8
    TUINT8 m_uiUnk154;      // 0x154

    TBOOL Unk7F0A7B44() __asm__("fn_7F0A7B44");
};

class TUnk7F0A7C28Record {
public:
    TINT m_iUnk0;
    TUnk7F0A7A5C m_oUnk4;

    TBOOL Unk7F0A7C28() __asm__("fn_7F0A7C28");
};

class TUnk7F0A7D38 {
public:
    TCHAR m_szMagic[4];
    TINT m_iUnk4;
    TINT m_iUnk8;
    TUnk7F0A7C28Record m_aoUnkC[3];
    TUnk7F0A7F4C m_oUnk420;

    void Unk7F0A7D38();
};

class TUnk7F0A7C60 {
public:
    TUINT m_uiUnk0;
    TUINT m_uiUnk4;
    TUINT8 *m_pUnk8;
    TUnk7F0A7D38 *m_pUnkC;

    void Unk7F0A7C60() __asm__("fn_7F0A7C60");
    void Unk7F0A7D5C();
    void Unk7F0A7DE4();
    void Unk7F0A7F20(TUnk7F0A7C60 *a_pSrc);
    TINT Unk7F0A7ED4() __asm__("fn_7F0A7ED4");
    TBOOL Unk7F0A7E18() __asm__("fn_7F0A7E18");
};

class TUnk7F0A4968 {
public:
    TUINT8 m_aUnk00[0xF0];
    TVector4 m_avUnkF0[4];
};

extern TUnk7F0A4968 *lbl_80135470 __asm__("lbl_80135470");

class TUnk7F0A5AF0Item {
public:
    TUINT8 m_aUnk00[0x3C];
    TVector3 *m_pUnk3C;

    void Unk7F0A75D8(TINT a_iOffset, TINT a_iUnk, const TVector3 &a_rPos) __asm__("fn_7F0A75D8");
};

class TUnk7F005200 {
public:
    void Unk7F00A3B4(TINT a_iValue) __asm__("fn_7F00A3B4");
};

class TUnk7F00A754 {
public:
    void Unk7F00D180(TINT a_iValue) __asm__("fn_7F00D180");
};

class TUnk7F021D00 {
public:
    void Unk7F021CD0(TINT a_iValue) __asm__("fn_7F021CD0");
};

extern TUnk7F005200 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F00A754 *lbl_8013509C __asm__("lbl_8013509C");
extern TUnk7F021D00 *lbl_801350EC __asm__("lbl_801350EC");

void *TMemalign(TUINT a_uiAlignment, TUINT a_uiSize) __asm__("fn_7F176B0C");
void fn_7F015B84(TFLOAT a_fValue) __asm__("fn_7F015B84");
void fn_7F015BD8(TFLOAT a_fValue) __asm__("fn_7F015BD8");
void fn_7F015C48(TFLOAT a_fValue) __asm__("fn_7F015C48");
void fn_7F015F7C(TINT a_iValue) __asm__("fn_7F015F7C");
TINT fn_800194E8() __asm__("fn_800194E8");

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

void TUnk7F0A5AF0Item::Unk7F0A75D8(TINT a_iOffset, TINT a_iUnk, const TVector3 &a_rPos)
{
    TVector4 v0;
    TVector4 v1;
    TVector4 v2;
    TVector4 v3;

    v0.Multiply(lbl_80135470->m_avUnkF0[0], 3.0f);
    v2.Multiply(lbl_80135470->m_avUnkF0[2], 3.0f);
    v1.Multiply(lbl_80135470->m_avUnkF0[1], 3.0f);
    v3.Multiply(lbl_80135470->m_avUnkF0[3], 3.0f);

    m_pUnk3C[a_iOffset].x = v0.x + a_rPos.x;
    m_pUnk3C[a_iOffset].y = v0.y + a_rPos.y;
    m_pUnk3C[a_iOffset].z = v0.z + a_rPos.z;

    m_pUnk3C[a_iOffset + 1].x = v2.x + a_rPos.x;
    m_pUnk3C[a_iOffset + 1].y = v2.y + a_rPos.y;
    m_pUnk3C[a_iOffset + 1].z = v2.z + a_rPos.z;

    m_pUnk3C[a_iOffset + 2].x = v1.x + a_rPos.x;
    m_pUnk3C[a_iOffset + 2].y = v1.y + a_rPos.y;
    m_pUnk3C[a_iOffset + 2].z = v1.z + a_rPos.z;

    m_pUnk3C[a_iOffset + 3].x = v3.x + a_rPos.x;
    m_pUnk3C[a_iOffset + 3].y = v3.y + a_rPos.y;
    m_pUnk3C[a_iOffset + 3].z = v3.z + a_rPos.z;
}

TBOOL TUnk7F0A7A5C::Unk7F0A7B44()
{
    if (!Unk7F0A7A38())
        return TFALSE;

    for (TINT i = 0; i < 22; i++) {
        for (TINT j = 0; j < 2; j++) {
            if (m_aiUnk1C[i * 2 + j] < 0)
                return TFALSE;
        }
    }

    if (m_iUnkD4 < 0)
        return TFALSE;

    for (TINT i = 0; i < 13; i++) {
        if (m_auiUnkD8[i] > 4)
            return TFALSE;
    }

    for (TINT i = 0; i < 9; i++) {
        if (!m_aoUnkE8[i].Unk7F0A798C())
            return TFALSE;
    }

    return m_uiUnk154 <= 0x3F;
}

void TUnk7F0A7C60::Unk7F0A7C60()
{
    m_uiUnk4 = 0x4000;
    m_uiUnk0 = 0x2474;
    m_pUnk8 = (TUINT8 *)TMemalign(0x20, 0x4000);
    TUtil::MemSet(m_pUnk8, 0, m_uiUnk4);
    m_pUnkC = (TUnk7F0A7D38 *)(m_pUnk8 + 0x2040);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_iUnk4 = 0x434;
    Unk7F0A7D5C();
}

TBOOL TUnk7F0A7C60::Unk7F0A7E18()
{
    if (TStringManager::String8CompareNoCase(m_pUnkC->m_szMagic, "NT", 2) != 0)
        return TFALSE;

    if (m_pUnkC->m_iUnk4 != 0x434)
        return TFALSE;

    if (m_pUnkC->m_iUnk8 != Unk7F0A7ED4())
        return TFALSE;

    if (!m_pUnkC->m_oUnk420.Unk7F0A8074())
        return TFALSE;

    for (TINT i = 0; i < 3; i++) {
        if (!m_pUnkC->m_aoUnkC[i].Unk7F0A7C28())
            return TFALSE;
    }

    return TTRUE;
}

void TUnk7F0A7F4C::Unk7F0A7FC4()
{
    fn_7F015BD8(m_fUnk0);
    fn_7F015C48(m_fUnk4);
    fn_7F015B84(m_fUnk8);
    if (fn_800194E8() == 0)
        m_uiUnkC = 0;
    else
        m_uiUnkC = 1;
    fn_7F015F7C(Unk7F0A816C());
    TBOOL bHasManager = lbl_8013509C != TNULL;
    if (bHasManager) {
        lbl_8013509C->Unk7F00D180(m_uiUnkD == 1);
    }
    lbl_80135098->Unk7F00A3B4(m_uiUnkE);
    lbl_801350EC->Unk7F021CD0(m_uiUnk10);
}

TBOOL TUnk7F0A7F4C::Unk7F0A8074()
{
    if (m_fUnk0 < 0.0f || !(m_fUnk0 <= 1.0f))
        return TFALSE;
    if (m_fUnk4 < 0.0f || m_fUnk4 > 1.0f)
        return TFALSE;
    if (m_fUnk8 < 0.0f || m_fUnk8 > 1.0f)
        return TFALSE;
    if (m_uiUnkC > 1 || m_uiUnkD > 1 || m_uiUnkE > 1)
        return TFALSE;
    if (m_uiUnkF > 2)
        return TFALSE;
    return m_uiUnk10 <= 0x1F;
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
