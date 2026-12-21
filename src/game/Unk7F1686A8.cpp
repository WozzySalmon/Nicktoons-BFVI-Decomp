// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileVegieBruteSeedPod: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileSeedPod : public TObject {
public:
    AProjectileSeedPod(TUINT a_iType) __asm__("__18AProjectileSeedPodi");
    virtual ~AProjectileSeedPod();

    virtual void vfn_7F15CD84() __asm__("fn_7F15CD84");
    virtual void vfn_7F15CF50() __asm__("fn_7F15CF50");
    virtual void vfn_7F15D2D4() __asm__("fn_7F15D2D4");
    virtual void vfn_7F15AC88() __asm__("fn_7F15AC88");
    virtual void vfn_7F15DC38() __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void vfn_7F15AF70() __asm__("fn_7F15AF70");
    virtual void vfn_7F15DC40() __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void vfn_7F15D5C0() __asm__("fn_7F15D5C0");

    static TClass ms_oClass;
};

class AProjectileVegieBruteSeedPod : public AProjectileSeedPod {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileVegieBruteSeedPod();

    AProjectileVegieBruteSeedPod();

    TUINT8 m_aUnk[0x2ec];
};

TClass *AProjectileVegieBruteSeedPod::GetClass() const { return &ms_oClass; }
TObject *AProjectileVegieBruteSeedPod::CreateTObject() { return (TObject *)new AProjectileVegieBruteSeedPod(); }
TObject *AProjectileVegieBruteSeedPod::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileVegieBruteSeedPod(); }
void AProjectileVegieBruteSeedPod::InitialiseClass() {}
void AProjectileVegieBruteSeedPod::DeinitialiseClass() {}
TClass AProjectileVegieBruteSeedPod::ms_oClass("AProjectileVegieBruteSeedPod", &AProjectileSeedPod::ms_oClass, AProjectileVegieBruteSeedPod::CreateTObject, AProjectileVegieBruteSeedPod::CreateTObjectInPlace,
                       AProjectileVegieBruteSeedPod::InitialiseClass, AProjectileVegieBruteSeedPod::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileVegieBruteSeedPod), 16);

AProjectileVegieBruteSeedPod::AProjectileVegieBruteSeedPod() : AProjectileSeedPod(0x14) {}

AProjectileVegieBruteSeedPod::~AProjectileVegieBruteSeedPod() {}
