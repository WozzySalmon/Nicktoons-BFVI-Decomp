// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandGruntMissile: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGrunt : public TObject {
public:
    virtual ~ASandGrunt();
    static TClass ms_oClass;
};

struct TUnk7F0DB674Data {
    TUINT8 m_aUnk00[4];
    TUINT32 m_u04;
    TUINT32 m_u08;
    TUINT8 m_aUnk0C[4];
    TFLOAT m_f10;
    TFLOAT m_f14;
    TFLOAT m_f18;
    TFLOAT m_f1C;
    TUINT32 m_u20;
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_f3C;
    TUINT8 m_aUnk40[8];
    TFLOAT m_f48;
};

struct TUnk7F0DB674Holder {
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DB674Data *m_p14;
};

class ASandGruntMissile : public ASandGrunt {
    TDECLARE_CLASS();

public:
    virtual ~ASandGruntMissile();

    ASandGruntMissile() __asm__("fn_7F0DBAA0");

    TUINT32 Unk7F0DC56C();
    TUINT32 Unk7F0DC57C();
    TFLOAT Unk7F0DC58C();
    TFLOAT Unk7F0DC59C();
    TFLOAT Unk7F0DC5AC();
    TUINT32 Unk7F0DC5BC();
    TFLOAT Unk7F0DC5CC();
    TFLOAT Unk7F0DC5DC();
    TBOOL Unk7F0DC5EC();
    TBOOL Unk7F0DC6A0();

    TUINT8 m_aUnk[0x74];
    TUnk7F0DB674Holder *m_pUnk78;
    TUINT8 m_aUnkTail[0x1b4];
};

TClass *ASandGruntMissile::GetClass() const { return &ms_oClass; }
TObject *ASandGruntMissile::CreateTObject() { return (TObject *)new ASandGruntMissile(); }
TObject *ASandGruntMissile::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandGruntMissile(); }
void ASandGruntMissile::InitialiseClass() {}
void ASandGruntMissile::DeinitialiseClass() {}
TClass ASandGruntMissile::ms_oClass("ASandGruntMissile", &ASandGrunt::ms_oClass, ASandGruntMissile::CreateTObject, ASandGruntMissile::CreateTObjectInPlace,
                       ASandGruntMissile::InitialiseClass, ASandGruntMissile::DeinitialiseClass, 0x10000,
                       sizeof(ASandGruntMissile), 16);

ASandGruntMissile::~ASandGruntMissile() {}

TUINT32 ASandGruntMissile::Unk7F0DC56C() { return m_pUnk78->m_p14->m_u04; }
TUINT32 ASandGruntMissile::Unk7F0DC57C() { return m_pUnk78->m_p14->m_u08; }
TFLOAT ASandGruntMissile::Unk7F0DC58C() { return m_pUnk78->m_p14->m_f14; }
TFLOAT ASandGruntMissile::Unk7F0DC59C() { return m_pUnk78->m_p14->m_f18; }
TFLOAT ASandGruntMissile::Unk7F0DC5AC() { return m_pUnk78->m_p14->m_f10; }
TUINT32 ASandGruntMissile::Unk7F0DC5BC() { return m_pUnk78->m_p14->m_u20; }
TFLOAT ASandGruntMissile::Unk7F0DC5CC() { return m_pUnk78->m_p14->m_f48; }
TFLOAT ASandGruntMissile::Unk7F0DC5DC() { return m_pUnk78->m_p14->m_f1C; }
TBOOL ASandGruntMissile::Unk7F0DC5EC() { return 0; }
TBOOL ASandGruntMissile::Unk7F0DC6A0() { return 1; }
