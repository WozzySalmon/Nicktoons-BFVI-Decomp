// Unit 0x7F1266BC-0x7F126C48: APropQuicksand, which swallows players and sand or rock monsters.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMath.h"
#include "game/AInvisibleEntity.h"
#include "game/ASandMonster.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F0C9A40Target.h"
#include "game/TUnk7F0CB7D4.h"
#include "game/TUnk7F0CFlags.h"

class APropQuicksand : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    APropQuicksand();
    virtual ~APropQuicksand();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F4();
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT Unk7F1268FC(AInvisibleEntity *a_pEntity, TFLOAT a_fScale);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TUINT8 m_aUnkA8[0x8];
    TBOOL m_bSolid;       // 0xB0
    TFLOAT m_fSolidTime;  // 0xB4
    TFLOAT m_fTimeLeft;   // 0xB8
    TUINT8 m_aUnkBC[0x4];
};

struct TPacket : public AEntityIOPacket {
    TPacket(TINT a_iType, void *a_pData)
    {
        m_iUnk0 = a_iType;
        m_pUnk4 = a_pData;
    }
};

class ARockMonster : public AInvisibleEntity {
public:
    static TClass ms_oClass;

    TFLOAT Unk7F0DEF90();
    void Unk7F0DEFA0() __asm__("Unk7F0DEFA0__12ARockMonster");
};

TClass *APropQuicksand::GetClass() const { return &ms_oClass; }
TObject *APropQuicksand::CreateTObject() { return (TObject *)new APropQuicksand(); }
TObject *APropQuicksand::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropQuicksand(); }
void APropQuicksand::InitialiseClass() {}
void APropQuicksand::DeinitialiseClass() {}
TClass APropQuicksand::ms_oClass("APropQuicksand", &AInvisibleEntity::ms_oClass, APropQuicksand::CreateTObject, APropQuicksand::CreateTObjectInPlace,
                       APropQuicksand::InitialiseClass, APropQuicksand::DeinitialiseClass, 0x10000,
                       sizeof(APropQuicksand), 16);

APropQuicksand::APropQuicksand()
    : m_bSolid(TFALSE), m_fSolidTime(0.0f), m_fTimeLeft(0.0f)
{
}

APropQuicksand::~APropQuicksand() {}

void APropQuicksand::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AInvisibleEntity::Unk7F0C23A4(a_pProperties);
    TUnk7F0CB7D4::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8E44(&m_fSolidTime, "SolidTime");
    m_iUnk60 = 2;
    Unk7F0C9A40()->m_iUnk8C = 2;
}

void APropQuicksand::Unk7F0C27F4()
{
    TUnk7F0CB7D4::Unk7F0C27F4();
}

void APropQuicksand::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Unk7F0C210C(a_fDeltaTime);
    if (m_bSolid == TTRUE && !(m_fTimeLeft <= 0.0f)) {
        m_fTimeLeft -= a_fDeltaTime;
        if (!(m_fTimeLeft > 0.0f))
            m_bSolid = TFALSE;
    }
}

// If a_pEntity is well inside the box, the sand goes solid for a while.
TINT APropQuicksand::Unk7F1268FC(AInvisibleEntity *a_pEntity, TFLOAT a_fScale)
{
    const TVector4 &rSize = m_vUnk50;
    const TVector4 &rOther = a_pEntity->m_vUnk50;
    TFLOAT fX = TMath::Abs(m_vUnk40.x - a_pEntity->m_vUnk40.x);
    TFLOAT fZ = TMath::Abs(m_vUnk40.z - a_pEntity->m_vUnk40.z);
    if (!(fX >= rSize.x - a_fScale * rOther.x) && !(fZ >= rSize.z - a_fScale * rOther.z)) {
        Unk7F0CBAC4(this);
        m_bSolid = TTRUE;
        m_fTimeLeft = m_fSolidTime;
        return TTRUE;
    }
    return TFALSE;
}

void APropQuicksand::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iUnk0 != 3)
        return;

    AInvisibleEntity *pEntity = (AInvisibleEntity *)a_pEntity;
    if ((pEntity->m_pUnk70->m_uFlags & 0x10) != 0) {
        ABaseEntity *pThis = (ABaseEntity *)(AInvisibleEntity *)this;
        pEntity->HandleEntityIO(pThis, TPacket(0x11, TNULL));
        pEntity->HandleEntityIO(pThis, TPacket(0x12, TNULL));
        pEntity->HandleEntityIO(pThis, TPacket(0x1b, TNULL));
        return;
    }
    if (m_bSolid != 0)
        return;
    TClass *pSandClass = &ASandMonster::ms_oClass;
    if (pEntity->GetClass()->IsA(pSandClass)) {
        TFLOAT fScale = ((ASandMonster *)pEntity)->Unk7F0D7D38();
        if (Unk7F1268FC(pEntity, fScale) == 1) {
            ((ASandMonster *)pEntity)->Unk7F0D8BD4();
        }
    } else {
        TClass *pRockClass = &ARockMonster::ms_oClass;
        if (pEntity->GetClass()->IsA(pRockClass)) {
            TFLOAT fScale = ((ARockMonster *)pEntity)->Unk7F0DEF90();
            if (Unk7F1268FC(pEntity, fScale) == 1) {
                ((ARockMonster *)pEntity)->Unk7F0DEFA0();
            }
        }
    }
}

TFLOAT APropQuicksand::UnkStripped() { return -1.0f; }
