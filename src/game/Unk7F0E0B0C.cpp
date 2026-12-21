// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVolcanicGruntMissile: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGruntMissile : public TObject {
public:
    virtual ~ASandGruntMissile();
    static TClass ms_oClass;
};

struct TGruntMissileData {
    TUINT8 m_aUnk00[0x4];
    TUINT32 m_u04;
    TUINT32 m_u08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_f10;
    TFLOAT m_f14;
    TFLOAT m_f18;
    TFLOAT m_f1c;
    TUINT32 m_u20;
    TFLOAT m_f24;
    TFLOAT m_f28;
    TFLOAT m_f2c;
    TFLOAT m_f30;
    TFLOAT m_f34;
    TUINT8 m_aUnk38[0x8];
    TUINT32 m_u40;
    TUINT32 m_u44;
    TFLOAT m_f48;
    TUINT32 m_u4c;
    TUINT8 m_aUnk50[0x18];
    TUINT32 m_u68;
    TUINT32 m_u6c;
    TUINT32 m_u70;
};

struct TGruntMissileInner {
    TUINT8 m_aUnk00[0x14];
    TGruntMissileData *m_pData;
};

class TGruntMissileEntity {
public:
    TUINT8 m_aUnk00[0x78];
    TGruntMissileInner *m_pTypeData;
};

class AVolcanicGruntMeleeBehaviour {
public:
    TGruntMissileEntity *m_pEntity;
    TUINT8 m_aUnk04[0xec];

    TUINT32 Unk7F0E0B78();
    TUINT32 Unk7F0E0B8C();
    TUINT32 Unk7F0E0BA0();
    TUINT32 Unk7F0E0BB4();
    TUINT32 Unk7F0E0BC8();
    TFLOAT Unk7F0E0CF4();
    TFLOAT Unk7F0E0D08();
    TFLOAT Unk7F0E0D1C();
    TUINT32 Unk7F0E0D30();
};

class AVolcanicGruntMeleeSchedule {
public:
    TGruntMissileEntity *m_pEntity;
    TUINT8 m_aUnk04[0x48];

    TFLOAT Unk7F0E0E80();
};

class AVolcanicGruntMissile : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    virtual ~AVolcanicGruntMissile();

    AVolcanicGruntMissile() __asm__("fn_7F0E0F38");

    TUINT32 Unk7F0E1158();
    TUINT32 Unk7F0E1168();
    TFLOAT Unk7F0E1178();
    TFLOAT Unk7F0E1188();
    TFLOAT Unk7F0E1198();
    TUINT32 Unk7F0E11A8();
    TFLOAT Unk7F0E11B8();
    TFLOAT Unk7F0E11C8();
    TINT Unk7F0E11D8();
    TINT Unk7F0E128C();

    TUINT8 m_aUnk00[0x74];
    TGruntMissileInner *m_pInner;
    TUINT8 m_aUnk7C[0x1b4];
};

TClass *AVolcanicGruntMissile::GetClass() const { return &ms_oClass; }
TObject *AVolcanicGruntMissile::CreateTObject() { return (TObject *)new AVolcanicGruntMissile(); }
TObject *AVolcanicGruntMissile::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVolcanicGruntMissile(); }
void AVolcanicGruntMissile::InitialiseClass() {}
void AVolcanicGruntMissile::DeinitialiseClass() {}
TClass AVolcanicGruntMissile::ms_oClass("AVolcanicGruntMissile", &ASandGruntMissile::ms_oClass, AVolcanicGruntMissile::CreateTObject, AVolcanicGruntMissile::CreateTObjectInPlace,
                       AVolcanicGruntMissile::InitialiseClass, AVolcanicGruntMissile::DeinitialiseClass, 0x10000,
                       sizeof(AVolcanicGruntMissile), 16);

AVolcanicGruntMissile::~AVolcanicGruntMissile() {}

TUINT32 AVolcanicGruntMissile::Unk7F0E1158() { return m_pInner->m_pData->m_u04; }
TUINT32 AVolcanicGruntMissile::Unk7F0E1168() { return m_pInner->m_pData->m_u08; }
TFLOAT AVolcanicGruntMissile::Unk7F0E1178() { return m_pInner->m_pData->m_f14; }
TFLOAT AVolcanicGruntMissile::Unk7F0E1188() { return m_pInner->m_pData->m_f18; }
TFLOAT AVolcanicGruntMissile::Unk7F0E1198() { return m_pInner->m_pData->m_f10; }
TUINT32 AVolcanicGruntMissile::Unk7F0E11A8() { return m_pInner->m_pData->m_u20; }
TFLOAT AVolcanicGruntMissile::Unk7F0E11B8() { return m_pInner->m_pData->m_f48; }
TFLOAT AVolcanicGruntMissile::Unk7F0E11C8() { return m_pInner->m_pData->m_f1c; }
TINT AVolcanicGruntMissile::Unk7F0E11D8() { return 0xC; }
TINT AVolcanicGruntMissile::Unk7F0E128C() { return 8; }

TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0B78() { return m_pEntity->m_pTypeData->m_pData->m_u68; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0B8C() { return m_pEntity->m_pTypeData->m_pData->m_u6c; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0BA0() { return m_pEntity->m_pTypeData->m_pData->m_u70; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0BB4() { return m_pEntity->m_pTypeData->m_pData->m_u40; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0BC8() { return m_pEntity->m_pTypeData->m_pData->m_u44; }
TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0CF4() { return m_pEntity->m_pTypeData->m_pData->m_f24; }
TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0D08() { return m_pEntity->m_pTypeData->m_pData->m_f28; }
TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0D1C() { return m_pEntity->m_pTypeData->m_pData->m_f2c; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0D30() { return m_pEntity->m_pTypeData->m_pData->m_u4c; }

TFLOAT AVolcanicGruntMeleeSchedule::Unk7F0E0E80() { return m_pEntity->m_pTypeData->m_pData->m_f30; }
