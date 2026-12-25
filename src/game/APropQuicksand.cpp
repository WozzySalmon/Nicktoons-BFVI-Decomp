// Unit 0x7F1266BC-0x7F126C48: APropQuicksand, which swallows players and sand or rock monsters.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMath.h"
#include "game/APropQuicksand.h"
#include "game/ARockMonster.h"
#include "game/ASandMonster.h"
#include "game/AEntityParams.h"
#include "game/ACollisionObject.h"
#include "game/AEntityFlags.h"
#include "game/ACollisionMasks.h"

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

void APropQuicksand::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->GetValue(&m_fSolidTime, "SolidTime");
    m_iCollisionMask = CollisionMask_Enemies;
    GetCollisionObject()->m_iGroups = CollisionMask_Enemies;
}

void APropQuicksand::PostCreate()
{
    ATriggerUtil::PostCreate();
}

void APropQuicksand::Tick(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Tick(a_fDeltaTime);
    if (m_bSolid == TTRUE && m_fTimeLeft > 0.0f) {
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft <= 0.0f)
            m_bSolid = TFALSE;
    }
}

// If a_pEntity is well inside the box, the sand goes solid for a while.
TINT APropQuicksand::TryTrap(AInvisibleEntity *a_pEntity, TFLOAT a_fScale)
{
    const TVector4 &rSize = m_oVec50;
    const TVector4 &rOther = a_pEntity->m_oVec50;
    TFLOAT fX = TMath::Abs(GetPosition().x - a_pEntity->GetPosition().x);
    TFLOAT fZ = TMath::Abs(GetPosition().z - a_pEntity->GetPosition().z);
    if (fX < rSize.x - a_fScale * rOther.x && fZ < rSize.z - a_fScale * rOther.z) {
        TriggerAllTargets((ABaseEntity *)this);
        m_bSolid = TTRUE;
        m_fTimeLeft = m_fSolidTime;
        return TTRUE;
    }
    return TFALSE;
}

void APropQuicksand::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iMessage != AEntityIOPacket::MESSAGE_Touched)
        return;

    AInvisibleEntity *pEntity = (AInvisibleEntity *)a_pEntity;
    if ((pEntity->m_pFlags->m_uFlags & AEntityFlags::FLAG_Player) != 0) {
        ABaseEntity *pThis = (ABaseEntity *)(AInvisibleEntity *)this;
        pEntity->HandleEntityIO(pThis, AEntityIOPacket(AEntityIOPacket::MESSAGE_WalkZone, TNULL));
        pEntity->HandleEntityIO(pThis, AEntityIOPacket(AEntityIOPacket::MESSAGE_NoJumpZone, TNULL));
        pEntity->HandleEntityIO(pThis, AEntityIOPacket(AEntityIOPacket::MESSAGE_Quicksand, TNULL));
        return;
    }
    if (m_bSolid != 0)
        return;
    TClass *pSandClass = &ASandMonster::ms_oClass;
    if (pEntity->GetClass()->IsA(pSandClass)) {
        TFLOAT fScale = ((ASandMonster *)pEntity)->GetQuicksandScale();
        if (TryTrap(pEntity, fScale) == 1) {
            ((ASandMonster *)pEntity)->OnQuicksand();
        }
    } else {
        TClass *pRockClass = &ARockMonster::ms_oClass;
        if (pEntity->GetClass()->IsA(pRockClass)) {
            TFLOAT fScale = ((ARockMonster *)pEntity)->GetQuicksandScale();
            if (TryTrap(pEntity, fScale) == 1) {
                ((ARockMonster *)pEntity)->Kill();
            }
        }
    }
}

TFLOAT APropQuicksand::UnkStripped() { return -1.0f; }
