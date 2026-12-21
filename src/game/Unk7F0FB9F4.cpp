// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVegieBrute: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AFuriousFlora : public TObject {
public:
    virtual ~AFuriousFlora();
    static TClass ms_oClass;
};

class AVegieBrute : public AFuriousFlora {
    TDECLARE_CLASS();

public:
    virtual ~AVegieBrute();

    AVegieBrute() __asm__("fn_7F0FBA64");

    TUINT8 m_aUnk[0x1fc];
};

TClass *AVegieBrute::GetClass() const { return &ms_oClass; }
TObject *AVegieBrute::CreateTObject() { return (TObject *)new AVegieBrute(); }
TObject *AVegieBrute::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVegieBrute(); }
void AVegieBrute::InitialiseClass() {}
void AVegieBrute::DeinitialiseClass() {}
TClass AVegieBrute::ms_oClass("AVegieBrute", &AFuriousFlora::ms_oClass, AVegieBrute::CreateTObject, AVegieBrute::CreateTObjectInPlace,
                       AVegieBrute::InitialiseClass, AVegieBrute::DeinitialiseClass, 0x10000,
                       sizeof(AVegieBrute), 16);

AVegieBrute::~AVegieBrute() {}
