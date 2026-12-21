// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileTurretFish: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileTurretMissile : public TObject {
    TDECLARE_CLASS();

public:
    AProjectileTurretMissile(TUINT32 a_uiType, const TCHAR *a_szName, TFLOAT a_fUnk) __asm__("fn_7F15B530");
    virtual ~AProjectileTurretMissile();

    virtual void V0() __asm__("fn_7F15B648");
    virtual void V1() __asm__("Unk04__24AProjectileTurretMissilef");
    virtual void V2() __asm__("fn_7F15D2D4");
    virtual void V3() __asm__("Unk06__24AProjectileTurretMissile");
    virtual void V4() __asm__("Unk07__24AProjectileTurretMissilePv");
    virtual void V5() __asm__("Unk08__24AProjectileTurretMissilePv");
    virtual void V6() __asm__("Unk09__24AProjectileTurretMissilePv");
    virtual void V7() __asm__("Unk10__24AProjectileTurretMissile");
    virtual void V8() __asm__("Unk11__24AProjectileTurretMissile");

    TUINT8 m_aUnk[0x2ec];
};

class AProjectileTurretFish : public AProjectileTurretMissile {
    TDECLARE_CLASS();

public:
    AProjectileTurretFish();
};

TClass *AProjectileTurretFish::GetClass() const { return &ms_oClass; }
TObject *AProjectileTurretFish::CreateTObject() { return (TObject *)new AProjectileTurretFish(); }
TObject *AProjectileTurretFish::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileTurretFish(); }
void AProjectileTurretFish::InitialiseClass() {}
void AProjectileTurretFish::DeinitialiseClass() {}
TClass AProjectileTurretFish::ms_oClass("AProjectileTurretFish", &AProjectileTurretMissile::ms_oClass, AProjectileTurretFish::CreateTObject, AProjectileTurretFish::CreateTObjectInPlace,
                       AProjectileTurretFish::InitialiseClass, AProjectileTurretFish::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretFish), 16);

AProjectileTurretFish::AProjectileTurretFish()
    : AProjectileTurretMissile(0xd, "fishfood.trb", 0.15f)
{
}
