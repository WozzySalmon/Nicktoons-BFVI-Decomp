// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSpawnPoint: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

struct TUnk7F139580Node {
    TUINT32 m_uiFlags;
    TUINT8 m_aUnk[8];
};

class AInvisibleEntity : public TObject {
public:
    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();
    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x3c];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x20];
    TUnk7F139580Node *m_pUnk70;
    TUINT8 m_aUnk74[0x2c];
};

void fn_7F10D620(void *a_pObj, const TVector4 *a_pVec) __asm__("fn_7F10D620");

static void *lbl_8013558C __asm__("lbl_8013558C");

class APropSpawnPoint : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropSpawnPoint();
    APropSpawnPoint() __asm__("fn_7F1395F0");

    void Unk7F1396F8();

    bool m_bUnkA0;
    TUINT8 m_aUnkA4[0xc];
};

TClass *APropSpawnPoint::GetClass() const { return &ms_oClass; }
TObject *APropSpawnPoint::CreateTObject() { return (TObject *)new APropSpawnPoint(); }
TObject *APropSpawnPoint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropSpawnPoint(); }
void APropSpawnPoint::InitialiseClass() {}
void APropSpawnPoint::DeinitialiseClass() {}
TClass APropSpawnPoint::ms_oClass("APropSpawnPoint", &AInvisibleEntity::ms_oClass, APropSpawnPoint::CreateTObject, APropSpawnPoint::CreateTObjectInPlace,
                       APropSpawnPoint::InitialiseClass, APropSpawnPoint::DeinitialiseClass, 0x10000,
                       sizeof(APropSpawnPoint), 16);

APropSpawnPoint::~APropSpawnPoint() {}

void APropSpawnPoint::Unk7F1396F8()
{
    if (m_bUnkA0 == 1)
        fn_7F10D620(lbl_8013558C, &m_vUnk40);
}
