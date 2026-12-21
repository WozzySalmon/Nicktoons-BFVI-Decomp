// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupParrotFeatherGolden: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupParrotFeather {
public:
    static TClass ms_oClass;
};

struct TUnk7F13D6BCInner {
    TUINT8 m_aUnk0[4];
    TINT m_iUnk4;
    TINT m_iUnk8;
    TFLOAT m_fUnkC;
    TINT m_iUnk10;
    TFLOAT m_fUnk14;
};

struct TUnk7F13D6BCOuter {
    TUINT8 m_aUnk0[0x14];
    TUnk7F13D6BCInner *m_pUnk14;
};

class TUnk7F13D6BCVTable {
public:
    virtual TClass *GetClass() const;
};

class APickupParrotFeatherGolden : public TUnk7F13D6BCVTable {
    TDECLARE_CLASS();

public:
    APickupParrotFeatherGolden() __asm__("fn_7F13D72C");

    TINT GetUnk8() const { return m_pUnk78->m_pUnk14->m_iUnk8; }
    TINT GetUnk4() const { return m_pUnk78->m_pUnk14->m_iUnk4; }
    TFLOAT GetUnkC() const { return m_pUnk78->m_pUnk14->m_fUnkC; }
    TINT GetUnk10() const { return m_pUnk78->m_pUnk14->m_iUnk10; }
    TFLOAT GetUnk14() const { return m_pUnk78->m_pUnk14->m_fUnk14; }

    TUINT8 m_aUnk4[0x74];
    TUnk7F13D6BCOuter *m_pUnk78;
    TUINT8 m_aUnk7C[0x104];
};

TClass *APickupParrotFeatherGolden::GetClass() const { return &ms_oClass; }
TObject *APickupParrotFeatherGolden::CreateTObject() { return (TObject *)new APickupParrotFeatherGolden(); }
TObject *APickupParrotFeatherGolden::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupParrotFeatherGolden(); }
void APickupParrotFeatherGolden::InitialiseClass() {}
void APickupParrotFeatherGolden::DeinitialiseClass() {}
TClass APickupParrotFeatherGolden::ms_oClass("APickupParrotFeatherGolden", &APickupParrotFeather::ms_oClass, APickupParrotFeatherGolden::CreateTObject, APickupParrotFeatherGolden::CreateTObjectInPlace,
                       APickupParrotFeatherGolden::InitialiseClass, APickupParrotFeatherGolden::DeinitialiseClass, 0x10000,
                       sizeof(APickupParrotFeatherGolden), 16);
