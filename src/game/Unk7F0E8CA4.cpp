// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGreatCarapace: the TClass object, GetClass, the functions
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

class AGreatCarapace {
    TDECLARE_CLASS();

public:
    AGreatCarapace() __asm__("fn_7F0E9064");

    TUINT8 m_aUnk0[0x194];
    TUINT32 m_iUnk194;
    TUINT8 m_aUnk1[0x18e4];

    TUINT32 Unk7F0ECEE8();
    const TCHAR *Unk7F0ECEF0();
    void Unk7F0EA6F0();
    void Unk7F0ECC64();
};

extern const TCHAR *lbl_80135574;

TClass *AGreatCarapace::GetClass() const { return &ms_oClass; }
TObject *AGreatCarapace::CreateTObject() { return (TObject *)new AGreatCarapace(); }
TObject *AGreatCarapace::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGreatCarapace(); }
void AGreatCarapace::InitialiseClass() {}
void AGreatCarapace::DeinitialiseClass() {}
TClass AGreatCarapace::ms_oClass("AGreatCarapace", &AVisibleEntity::ms_oClass, AGreatCarapace::CreateTObject, AGreatCarapace::CreateTObjectInPlace,
                       AGreatCarapace::InitialiseClass, AGreatCarapace::DeinitialiseClass, 0x10000,
                       sizeof(AGreatCarapace), 16);

struct TUnk7F0E8CA4Inner {
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x18];
    TUINT32 m_iUnk40;
    TUINT32 m_iUnk44;
    TUINT8 m_aUnk48[0x20];
    TUINT32 m_iUnk68;
    TUINT32 m_iUnk6C;
    TUINT32 m_iUnk70;
};

struct TUnk7F0E8CA4Mid2 {
    TUINT8 m_aUnk[0x14];
    TUnk7F0E8CA4Inner *m_pUnk14;
};

struct TUnk7F0E8CA4Mid1 {
    TUINT8 m_aUnk[0x78];
    TUnk7F0E8CA4Mid2 *m_pUnk78;
};

class TUnk7F0E8CA4 {
public:
    TUnk7F0E8CA4Mid1 *m_pUnk0;
    TUINT8 m_aUnk[0xEC];

    TUINT32 Unk7F0E8D10() const;
    TUINT32 Unk7F0E8D24() const;
    TUINT32 Unk7F0E8D38() const;
    TUINT32 Unk7F0E8D4C() const;
    TUINT32 Unk7F0E8D60() const;
    TFLOAT Unk7F0E8E8C() const;
};

TUINT32 TUnk7F0E8CA4::Unk7F0E8D10() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk68; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D24() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk6C; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D38() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk70; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D4C() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk40; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D60() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk44; }
TFLOAT TUnk7F0E8CA4::Unk7F0E8E8C() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk24; }

TUINT32 AGreatCarapace::Unk7F0ECEE8() { return m_iUnk194; }
const TCHAR *AGreatCarapace::Unk7F0ECEF0() { return lbl_80135574; }
void AGreatCarapace::Unk7F0EA6F0() {}
void AGreatCarapace::Unk7F0ECC64() {}
