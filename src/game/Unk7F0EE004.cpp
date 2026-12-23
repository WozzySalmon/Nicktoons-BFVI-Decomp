#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "game/ABaseEntity.h"
#include "game/TUnk7F082750.h"

struct TUnkFlagEntry {
    TINT m_iFlags;
    TINT m_iUnk4;
    TINT m_iUnk8;
};

class AGreatCarapaceHead : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AGreatCarapaceHead() __asm__("fn_7F0EE074");
    virtual ~AGreatCarapaceHead();

    virtual void Unk7F0C2838(const TVector4 &a_rVec);
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0EE29C");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TUnk7F082750 *Unk7F0C2974();
    virtual void Unk7F0C2284(TVector4 a_oVec);
    virtual TVector4 Unk7F0C29C4();

    void Unk7F0EE1A0(ABaseEntity *a_pOwner);

    ABaseEntity *m_pOwner90;
    TUnk7F082750 *m_pEffect94;
    TUINT8 m_aUnk98[8];
};

TFLOAT Unk7F1724A4(TVector4 *a_pVec) __asm__("Magnitude__C8TVector4");
void Unk7F0EBBA8(void *a_pOwner, void *a_pArg) __asm__("fn_7F0EBBA8");

TClass *AGreatCarapaceHead::GetClass() const { return &ms_oClass; }
TObject *AGreatCarapaceHead::CreateTObject() { return (TObject *)new AGreatCarapaceHead(); }
TObject *AGreatCarapaceHead::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGreatCarapaceHead(); }
void AGreatCarapaceHead::InitialiseClass() {}
void AGreatCarapaceHead::DeinitialiseClass() {}
TClass AGreatCarapaceHead::ms_oClass("AGreatCarapaceHead", &ABaseEntity::ms_oClass, AGreatCarapaceHead::CreateTObject, AGreatCarapaceHead::CreateTObjectInPlace,
                       AGreatCarapaceHead::InitialiseClass, AGreatCarapaceHead::DeinitialiseClass, 0x10000,
                       sizeof(AGreatCarapaceHead), 16);

AGreatCarapaceHead::~AGreatCarapaceHead() {
    if (m_pEffect94 != TNULL) {
        delete m_pEffect94;
    }
}

void AGreatCarapaceHead::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) {
    if (a_rcPacket.m_iUnk0 == 5 && *(TINT *)a_rcPacket.m_pUnk4 == 0x10) {
        Unk7F0EBBA8(m_pOwner90, a_pCaller);
    }
}

TUnk7F082750 *AGreatCarapaceHead::Unk7F0C2974() {
    return m_pEffect94;
}
