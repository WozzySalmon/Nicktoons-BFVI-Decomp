// Unit 0x7F14394C-0x7F144148: AParrot (include/game/AParrot.h).
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityParams.h"
#include "game/AParrot.h"
#include "game/APickupData.h"
#include "game/APickupParrotFeather.h"
#include "game/GameWorld.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS(AParrot, AProp, 0x10000, 16);

AParrot::AParrot()
    : m_iNumFeathers(0), m_fTime(-1.0f), m_vDirection(TVector4::VEC_ZERO), m_iState(STATE_Wait), m_iHitAnimation(-1), m_iFlyAnimation(-1),
      m_bHit(TFALSE)
{
    SetVisible(TFALSE);
}

AParrot::~AParrot() {}

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

void AParrot::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    TFLOAT fAngle = 0.0f;
    a_pProperties->GetValue(&fAngle, "FlyDirectionAngle");
    TFLOAT fRad = DegToRad(fAngle);
    m_vDirection = TVector4::VEC_POSX;
    m_vDirection.RotateY(fRad);
    m_vDirection.Normalise();
    m_iHitAnimation = CreateManualAnimation("hit");
    m_iFlyAnimation = CreateManualAnimation("fly");
}

void AParrot::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger && !m_bHit) {
        m_bHit = TTRUE;
        SetVisible(TTRUE);
        m_iState = STATE_Hit;
        AddManualAnimation(m_iHitAnimation, 0.0f, 0.15f, 1.0f, 1.0f);
        TMatrix44 oMatrix = GetTransform();
        oMatrix.LookAtDirection(m_vDirection, TVector4::VEC_NEGY);
        SetMatrix(oMatrix);
    }
}

void AParrot::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);

    switch (m_iState) {
    case STATE_Hit:
        if (IsManualAnimationFinished(m_iHitAnimation)) {
            m_iState = STATE_Fly;
            AddManualAnimation(m_iFlyAnimation, 0.0f, 0.15f, 1.0f, 1.0f);
            m_fTime = GetData()->m_fFeatherTime;
        }
        break;
    case STATE_Fly:
        if (IsManualAnimationFinished(m_iFlyAnimation))
            AddManualAnimation(m_iFlyAnimation, 0.0f, 0.15f, 1.0f, 1.0f);
        TVector4 vPosition = GetPosition();
        TVector4 vVelocity = m_vDirection * GetSpeed();
        TVector4 vMove = vVelocity * a_fDeltaTime;
        vPosition.Add(vMove);
        SetPosition(vPosition);
        UpdateFeathers(a_fDeltaTime);
        if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
            // It is far away.
            m_iState = STATE_Wait;
            SetVisible(TFALSE);
            SetHash(0);
        }
        break;
    }
}

void AParrot::UpdateFeathers(TFLOAT a_fDeltaTime)
{
    m_fTime -= a_fDeltaTime;
    if (m_fTime < 0.0f) {
        m_iNumFeathers++;
        if (m_iNumFeathers < NUM_FEATHERS) {
            m_fTime = GetData()->m_fFeatherTime;
            DropFeather(TFALSE);
        } else if (m_iNumFeathers <= NUM_FEATHERS) {
            m_fTime = GetData()->m_fGoldenTime;
            DropFeather(TTRUE);
        }
    }
}

TFLOAT AParrot::GetSpeed()
{
    if (m_iNumFeathers <= NUM_FEATHERS)
        return GetData()->m_fSpeed;
    return GetData()->m_fSpeed * 1.5f;
}

void AParrot::DropFeather(TBOOL a_bGolden)
{
    TINT iType = 3;
    if (!a_bGolden)
        iType = 2;
    APickupParrotFeather *pFeather = (APickupParrotFeather *)APickupData::ms_pSingleton->GetPickup(iType);
    TVector4 vVelocity = TVector4::VEC_ZERO;
    if (pFeather) {
        pFeather->SetPosition(GetPosition());
        pFeather->SetMatrix(GetTransform());
        pFeather->Drop(this, vVelocity);
        pFeather->SetOrigin(GetPosition());
        pFeather->StartDying();
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AParrot_Stripped()
{
    return -1.0f;
}
