// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASavageCabbageTentacle: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

void fn_7F165344(void *a_pObj) __asm__("fn_7F165344");
void fn_7F161F18(void *a_pObj) __asm__("fn_7F161F18");
void fn_7F0C2090(void *a_pObj, TBOOL a_bFlag) __asm__("fn_7F0C2090");

struct TUnk7F0F8280Flags70 {
    TUINT32 m_uFlags;
};

struct TUnk7F0F8280Obj5C {
    TUINT8 m_aUnk[0x5c];
    TUINT16 m_uFlags;

    void SetEnabled(bool a_bSet)
    {
        if (a_bSet)
            m_uFlags |= 1;
        else
            m_uFlags &= ~1;
    }
};

struct TUnk7F0F8280Ref94 {
    TUINT8 m_aUnk[0x0c];
    TUnk7F0F8280Obj5C *m_pUnk0C;
};

class ABaseEntity {
public:
    static TClass ms_oClass;
};

class ASavageCabbageTentacle {
    TDECLARE_CLASS();

public:
    TUINT8 m_aUnk04[0x0c];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x40 - 0x0e];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x54 - 0x50];
    TFLOAT m_fUnk54;
    TUINT8 m_aUnk58[0x70 - 0x58];
    TUnk7F0F8280Flags70 *m_pUnk70;
    TUINT8 m_aUnk74[0x90 - 0x74];
    void *m_pUnk90;
    TUnk7F0F8280Ref94 *m_pUnk94;
    TUINT8 m_aUnk98[0xb0 - 0x98];
    TUINT8 m_aUnkB0[0x134 - 0xb0];
    void *m_pUnk134;
    TUINT8 m_aUnk138[0x15c - 0x138];
    TINT m_iUnk15C;
    TUINT8 m_aUnk160[0x1e8 - 0x160];
    TINT m_iUnk1E8;
    TUINT8 m_aUnk1EC[0x21c - 0x1ec];
    void *m_apUnk21C[0x24];
    void *m_pUnk2AC;
    TVector4 m_vUnk2B0;
    TUINT8 m_aUnk2C0[0x2c4 - 0x2c0];
    TFLOAT m_fUnk2C4;
    TINT m_iUnk2C8;
    TFLOAT m_fUnk2CC;
    TFLOAT m_fUnk2D0;
    TUINT8 m_aUnk2D4[0x2d8 - 0x2d4];
    TFLOAT m_fUnk2D8;

    void Unk7F0F90C0(bool a_bFlag);
    void Unk7F0F91A8();
    void Unk7F0F92D8(void *a_pPtr, TFLOAT a_fValue);
    void Unk7F0F94F8();
    TINT Unk7F0FB878() const;
    TBOOL Unk7F0FB8D0() const;
    void *Unk7F0FB980() const;
    TBOOL Unk7F0FB988() const;
};

TDEFINE_CLASS_NORUNTIME(ASavageCabbageTentacle, ABaseEntity, 0x10000, 1);

void ASavageCabbageTentacle::Unk7F0F90C0(bool a_bFlag)
{
    if (a_bFlag)
        m_pUnk70->m_uFlags |= 4;
    else
        m_pUnk70->m_uFlags &= ~4;
    if (m_pUnk94 != TNULL)
        m_pUnk94->m_pUnk0C->SetEnabled(a_bFlag);
    fn_7F165344(&m_aUnkB0[0]);
}

void ASavageCabbageTentacle::Unk7F0F91A8()
{
    fn_7F161F18(m_pUnk94);
}

void ASavageCabbageTentacle::Unk7F0F92D8(void *a_pPtr, TFLOAT a_fValue)
{
    m_pUnk2AC = a_pPtr;
    m_fUnk2C4 = 0.0f;
    m_iUnk2C8 = 0;
    m_fUnk2CC = a_fValue;
    fn_7F0C2090(this, 1);
}

void ASavageCabbageTentacle::Unk7F0F94F8()
{
}

TINT ASavageCabbageTentacle::Unk7F0FB878() const
{
    TINT iFound = -1;
    for (TINT i = 0; i < m_iUnk1E8; i++)
    {
        if (m_apUnk21C[i] == TNULL)
        {
            iFound = i;
            break;
        }
    }
    return iFound;
}

TBOOL ASavageCabbageTentacle::Unk7F0FB8D0() const
{
    TINT iState = m_iUnk0C;
    return iState >= 1 && iState <= 3;
}

void *ASavageCabbageTentacle::Unk7F0FB980() const
{
    return m_pUnk134;
}

TBOOL ASavageCabbageTentacle::Unk7F0FB988() const
{
    return m_iUnk15C == 1;
}
