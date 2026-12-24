// Unit 0x7F12C6D0-0x7F12CCEC: APropVolume, a box that blocks or hurts what
// touches it.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityTouch.h"
#include "game/AInvisibleEntity.h"
#include "game/AEntityParams.h"
#include "game/ACollisionObject.h"
#include "game/AEntityFlags.h"
#include "game/AAttackMessage.h"

extern TFLOAT lbl_80136C44;

class APropVolume : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropVolume();
    virtual ~APropVolume();

    virtual void ProcessParams(AEntityParams *a_pProps);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TVector4 GetReactionForce(void *a_pUnk, ABaseEntity *a_pEntity);

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_iUnkA0; // 0xa0
    TINT m_iUnkA4; // 0xa4
    TINT m_iUnkA8; // 0xa8
    TINT m_iUnkAC; // 0xac
    TINT m_iUnkB0; // 0xb0
    TINT m_iUnkB4; // 0xb4
    TINT m_iUnkB8; // 0xb8
};

TClass *APropVolume::GetClass() const { return &ms_oClass; }
TObject *APropVolume::CreateTObject() { return (TObject *)new APropVolume(); }
TObject *APropVolume::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropVolume(); }
void APropVolume::InitialiseClass() {}
void APropVolume::DeinitialiseClass() {}
TClass APropVolume::ms_oClass("APropVolume", &AInvisibleEntity::ms_oClass, APropVolume::CreateTObject, APropVolume::CreateTObjectInPlace,
                       APropVolume::InitialiseClass, APropVolume::DeinitialiseClass, 0x10000,
                       sizeof(APropVolume), 16);

APropVolume::APropVolume()
{
    m_iUnkA0 = 0;
    m_iUnkA4 = 0;
    m_iUnkA8 = 0;
    m_iUnkAC = 0;
    m_iUnkB0 = 0;
    m_iUnkB4 = 0;
    m_iUnkB8 = 0;
    m_pFlags->m_uFlags |= 0x4000;
}

APropVolume::~APropVolume() {}

void APropVolume::ProcessParams(AEntityParams *a_pProps)
{
    AInvisibleEntity::ProcessParams(a_pProps);
    a_pProps->GetBoolValue(&m_iUnkA0, "SwitchBlockOnTriggered");
    a_pProps->GetBoolValue(&m_iUnkA4, "SwitchAttackOnTriggered");
    a_pProps->GetBoolValue(&m_iUnkA8, "Block");
    a_pProps->GetBoolValue(&m_iUnkAC, "Attack");
    if (m_iUnkA8 == 1 || m_iUnkAC == 1) {
        GetCollisionObject()->m_iGroups = -1;
    }
    a_pProps->GetValue(&m_iUnkB0, "Damage");
    a_pProps->GetValue(&m_iUnkB4, "Recoil");
    a_pProps->GetBoolValue(&m_iUnkB8, "AffectEnemies");
}

TVector4 APropVolume::GetReactionForce(void *a_pUnk, ABaseEntity *a_pEntity)
{
    if (m_iUnkAC == 1) {
        TVector4 vDirection = a_pEntity->GetPosition() - GetPosition();
        vDirection.NormaliseXZ();
        return vDirection * 4.5f;
    }
    return TVector4::VEC_ZERO;
}

void APropVolume::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    AInvisibleEntity *pSender = (AInvisibleEntity *)a_pEntity;
    if (a_rPacket.m_iMessage == 3) {
        AEntityTouch *pTouch = (AEntityTouch *)a_rPacket.m_pData;
        if (m_iUnkAC == 0) {
            return;
        }
        TUINT32 uiFlags = pSender->m_pFlags->m_uFlags;
        if ((uiFlags & 0x10) == 0) {
            if (m_iUnkB8 == 0) {
                return;
            }
            TBOOL bAttack = TTRUE;
            if ((uiFlags & 0x20) == 0) {
                bAttack = TFALSE;
            }
            if (bAttack == 0) {
                return;
            }
        }
        TVector4 vDirection;
        if (-pTouch->m_vNormal.y < lbl_80136C44) {
            vDirection = pTouch->m_vNormal;
        } else {
            vDirection = pTouch->m_vPosition - GetPosition();
        }
        vDirection.NormaliseXZ();
        AAttackMessage oHit(0, pTouch->m_vPosition, m_iUnkB0, m_iUnkB4, vDirection, 0);
        AEntityIOPacket oPacket(7, &oHit);
        pSender->HandleEntityIO((ABaseEntity *)(TObject *)this, oPacket);
    } else if (a_rPacket.m_iMessage == 1) {
        if (m_iUnkA4 != 0) {
            m_iUnkAC ^= 1;
        }
        if (m_iUnkA0 != 0) {
            m_iUnkA8 ^= 1;
        }
        if (m_iUnkA8 != 0 || m_iUnkAC != 0)
            GetCollisionObject()->m_iGroups = -1;
        else
            GetCollisionObject()->m_iGroups = 0;
    }
}

TFLOAT APropVolume::UnkStripped() { return -1.0f; }
