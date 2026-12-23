// Unit 0x7F15AB5C-0x7F15B1A8: AProjectileSeedPod, which bursts where it lands.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AGenericProjectile.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk7F15C758.h"
#include "game/TUnk7F1636E4.h"
#include "game/TUnk80135530.h"

// What a projectile hit.
struct TUnk7F15AB5CHit {
    ABaseEntity *m_pEntity;
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vPosition; // 0x10
};

inline TBOOL HasFlag(const ABaseEntity *a_pEntity, TUINT32 a_uiFlag)
{
    TBOOL bFlag = TTRUE;
    if (!(((TUnk7F0CFlags *)a_pEntity->m_pFlags)->m_uFlags & a_uiFlag))
        bFlag = TFALSE;
    return bFlag;
}

class AProjectileSeedPod : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileSeedPod(TINT a_iUnk);
    virtual ~AProjectileSeedPod();

    virtual void Unk06(void *a_pUnk);
    virtual void Unk08(void *a_pUnk);

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fUnk2E0;      // 0x2E0
    TUINT8 m_aUnk2E4[0xC]; // 0x2E4
};

TClass *AProjectileSeedPod::GetClass() const { return &ms_oClass; }
TObject *AProjectileSeedPod::CreateTObject() { return new AProjectileSeedPod(0xB); }
TObject *AProjectileSeedPod::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileSeedPod(0xB); }
void AProjectileSeedPod::InitialiseClass() {}
void AProjectileSeedPod::DeinitialiseClass() {}
TClass AProjectileSeedPod::ms_oClass("AProjectileSeedPod", &AGenericProjectile::ms_oClass, AProjectileSeedPod::CreateTObject, AProjectileSeedPod::CreateTObjectInPlace,
                       AProjectileSeedPod::InitialiseClass, AProjectileSeedPod::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileSeedPod), 16);

AProjectileSeedPod::AProjectileSeedPod(TINT a_iUnk)
    : AGenericProjectile(a_iUnk, new TUnk7F15C758(this, 0.279f, -0x93, 0))
{
    m_fUnk2E0 = 0.0f;
}

AProjectileSeedPod::~AProjectileSeedPod() {}

void AProjectileSeedPod::Unk06(void *a_pUnk)
{
    TUnk7F15AB5CHit *pHit = (TUnk7F15AB5CHit *)a_pUnk;
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(GetPosition(), m_fUnk60, &uiCount, TNULL, 1, 500, 0, 1);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        ABaseEntity *pOwner = (ABaseEntity *)m_pUnk08;
        if (pOwner == pEntity || pEntity->Unk7F0C2974() == TNULL)
            continue;
        // A player's pod bursts on enemies, an enemy's on players.
        if ((((TUnk7F0CFlags *)((ABaseEntity *)m_pUnk08)->m_pFlags)->m_uFlags & 0x10) && !HasFlag(pEntity, 0x20) && !HasFlag(pEntity, 0x40))
            continue;
        if (HasFlag((ABaseEntity *)m_pUnk08, 0x20) && !(((TUnk7F0CFlags *)pEntity->m_pFlags)->m_uFlags & 0x10))
            continue;
        TVector4 vDirection = pEntity->m_oMatrix.GetTranslation() - pHit->m_vPosition;
        TFLOAT fDistance = vDirection.Magnitude() - pEntity->m_fUnk68;
        if (fDistance > m_fUnk60)
            continue;
        vDirection.NormaliseXZ();
        TUnk7F15AC88Hit oHit(GetPosition() + vDirection * fDistance, m_iUnk58, m_iUnk5C, vDirection, m_fUnk2E0);
        AEntityIOPacket oPacket(32, &oHit);
        pEntity->HandleEntityIO((ABaseEntity *)m_pUnk08, (const AEntityIOPacket &)oPacket);
    }
    Unk05(1);
}

void AProjectileSeedPod::Unk08(void *a_pUnk)
{
    TUnk7F15AB5CHit *pHit = (TUnk7F15AB5CHit *)a_pUnk;
    TVector4 vDirection = pHit->m_pEntity->m_oMatrix.GetTranslation() - GetPosition();
    vDirection.NormaliseXZ();
    TUnk7F15AC88Hit oHit(GetPosition(), m_iUnk58, m_iUnk5C, vDirection, m_fUnk2E0);
    AEntityIOPacket oPacket(32, &oHit);
    pHit->m_pEntity->HandleEntityIO((ABaseEntity *)m_pUnk08, (const AEntityIOPacket &)oPacket);
    Unk05(1);
}

TFLOAT AProjectileSeedPod::UnkStripped() { return -1.0f; }
