// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASavageCabbageLeaves: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

void fn_7F0268FC(void *a_pObj, const TVector4 &a_rVec) __asm__("fn_7F0268FC");
TFLOAT fn_7F1724A4(const TVector4 &a_rVec) __asm__("fn_7F1724A4");

class TUnk7F161E30 {
public:
    TUINT8 m_aUnk00[0x0c];
    void *m_pUnk0C;
};

class ABaseEntity {
public:
    static TClass ms_oClass;
};

class ASavageCabbageLeaves : public TObject {
    TDECLARE_CLASS();

public:
    void Unk7F0C2090(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0C2284(TVector4 a_oVec) __asm__("fn_7F0C2284");
    void Unk7F0F7C00(const TVector4 &a_rVec);
    void Unk7F0F7CD4(TVector4 a_oVec);
    void Unk7F0F7ECC();
    void Unk7F0F7EFC();
    void Unk7F0F7F20();
    void Unk7F0F7F50();
    void Unk7F0F7F74();
    void Unk7F0F8058();
    void *Unk7F0F8220();

    TUINT8 m_aUnk04[0x0c - 0x04];
    TINT16 m_iState;
    TINT16 m_iUnk0E;
    TUINT8 m_aUnk10[0x40 - 0x10];
    TVector4 m_vUnk40;
    TVector4 m_vUnk50;
    TUINT8 m_aUnk60[0x68 - 0x60];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x70 - 0x6c];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0xc0 - 0x74];
    TUnk7F161E30 *m_pUnkC0;
    void *m_pUnkC4;
    TUINT8 m_aUnkC8[0x150 - 0xc8];
};

TDEFINE_CLASS_NORUNTIME(ASavageCabbageLeaves, ABaseEntity, 0x10000, 1);

void ASavageCabbageLeaves::Unk7F0F7C00(const TVector4 &a_rVec)
{
    m_vUnk40 = a_rVec;
    *m_pUnk70 |= 0x8000;
    fn_7F0268FC(m_pUnkC0->m_pUnk0C, a_rVec);
}

void ASavageCabbageLeaves::Unk7F0F7CD4(TVector4 a_oVec)
{
    Unk7F0C2284(a_oVec);
    m_fUnk68 = fn_7F1724A4(a_oVec);
}

void ASavageCabbageLeaves::Unk7F0F7ECC()
{
    if (m_iState != 7)
        Unk7F0C2090(6);
}

void ASavageCabbageLeaves::Unk7F0F7EFC()
{
    Unk7F0C2090(8);
}

void ASavageCabbageLeaves::Unk7F0F7F20()
{
    if (m_iState == 8)
        Unk7F0C2090(5);
}

void ASavageCabbageLeaves::Unk7F0F7F50()
{
    Unk7F0C2090(9);
}

void ASavageCabbageLeaves::Unk7F0F7F74()
{
    Unk7F0C2090(7);
}

void ASavageCabbageLeaves::Unk7F0F8058()
{
}

void *ASavageCabbageLeaves::Unk7F0F8220()
{
    return m_pUnkC4;
}
