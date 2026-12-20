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

class ASandGruntMissile : public ASandGrunt {
    TDECLARE_CLASS();

public:
    virtual ~ASandGruntMissile();

    ASandGruntMissile() __asm__("fn_7F0DBAA0");

    TUINT8 m_aUnk[0x22c];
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
