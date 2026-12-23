// Unit 0x7F141604-0x7F142298: AWildBoar.
#include <new>
#include "game/APathfindingComponent.h"
#include "game/APickupSolid.h"
#include "game/APlayerEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AWildBoar.h"
#include "game/AWildBoarBehaviour.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F0BE9A4.h"
#include "game/TUnk8013558C.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"

// A random speed for something that is dropped (game/Unk7F140DF0.cpp).
TVector4 Fn7F141030(TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2) __asm__("fn_7F141030");

class TUnk7F13BD70 {
public:
    APickup *CreatePickup(TINT a_iType) __asm__("fn_7F13BFB0");
};

extern TUnk7F13BD70 *lbl_801355B4 __asm__("lbl_801355B4");

TDEFINE_CLASS(AWildBoar, AEnemy, 0x10000, 16);

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AWildBoar_StrippedZero()
{
    return 0.0f;
}

AWildBoar::AWildBoar()
    : m_fTimer(0.0f), m_fSpeedUp(0.0f), m_fHiddenTime(0.0f), m_fHitTimer(0.0f), m_iNumDropped(0), m_bDroppedAll(TFALSE), m_fLastDistance(-1.0f)
{
}

AWildBoar::~AWildBoar() {}

void AWildBoar::Unk7F0C211C() { AEnemy::Unk7F0C211C(); }

void AWildBoar::SetActive(TBOOL a_bActive, TBOOL a_bUnk)
{
    AEnemy::SetActive(a_bActive, TFALSE);
    if (a_bActive) {
        m_fTimer = 0.0f;
        m_fSpeedUp = 0.0f;
        m_fLastDistance = -1.0f;
        m_iNumDropped = 0;
        m_bDroppedAll = TFALSE;
        m_pSchedule->StartSchedule(25);
        SetAlpha(1.0f);
        Unk7F0C2928()->m_iCollisionFlags = 4;
        m_iUnk60 = 0x10;
        Unk7F0C2974()->m_iUnk8C = ~0x2B0;
    }
}

void AWildBoar::Unk7F0C27F8()
{
    Unk7F0C2284(*GetData()->m_pvHalfSize);
    AEnemy::Unk7F0C27F8();
}

void AWildBoar::CreateBehaviour() { m_pBehaviour = new AWildBoarBehaviour(this); }

void AWildBoar::CreateSchedule() { m_pSchedule = new AWildBoarSchedule(this); }

const TCHAR *AWildBoar::GetModelName() { return GetData()->m_szModelName; }
TINT AWildBoar::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT AWildBoar::GetWalkSpeed() { return GetRunSpeed(); }

TFLOAT AWildBoar::GetRunSpeed() { return GetData()->m_fMinSpeed * (1.0f - m_fSpeedUp) + GetData()->m_fMaxSpeed * m_fSpeedUp; }

TFLOAT AWildBoar::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT AWildBoar::GetMaxTasks() { return 0; }
TFLOAT AWildBoar::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT AWildBoar::GetFleeRange() { return GetData()->m_fFleeRange; }
TFLOAT AWildBoar::GetRecoilFactor() { return 0.0f; }

void AWildBoar::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iUnk0 == 5 || a_rcPacket.m_iUnk0 == 7) {
        if (m_fHitTimer > 0.0f)
            return;
        m_fHitTimer = 2.5f;
    }
    AEnemy::HandleEntityIO(a_pCaller, a_rcPacket);
}

void AWildBoar::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AEnemy::Unk7F0C210C(a_fDeltaTime);
    if (m_fHitTimer > 0.0f)
        m_fHitTimer -= a_fDeltaTime;
    if ((GetFlags() & 0xE00) != 0x800 && m_iUnk0C != STATE_Appear) {
        if (m_fHiddenTime < GetData()->m_fMaxHiddenTime)
            m_fHiddenTime += a_fDeltaTime;
        else
            ReleaseToWrapper();
        return;
    }
    m_fHiddenTime = 0.0f;
    if (m_iUnk0C == STATE_Run) {
        CheckMeleeCollision(0.0f, 6, 29, GetData()->m_fHitMinDot, GetData()->m_fHitRadius, GetHalfSize().y * 2.0f, 0.0f,
                            GetData()->m_iDamage, GetData()->m_iRecoil);
        if (IsAtLastPathPoint()) {
            // It fades out on the way to the end.
            if (m_fLastDistance == -1.0f) {
                m_fLastDistance = TVector4::Distance(GetPosition(), GetPathPoint());
            } else {
                TFLOAT fRatio = TVector4::Distance(GetPosition(), GetPathPoint()) / m_fLastDistance;
                fRatio = TMath::Max(0.0f, fRatio);
                fRatio = TMath::Min(1.0f, fRatio);
                SetAlpha(fRatio);
            }
        }
    }
}

void AWildBoar::Unk7F0C29C0(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Run:
        if (m_iNumDropped < GetData()->m_iNumPickups)
            m_fTimer = 0.0f;
        AEnemy::Unk7F0C29C0(STATE_Run);
        break;
    case STATE_Recoil1:
        if (!m_bDroppedAll) {
            DropAllPickups();
            m_bDroppedAll = TTRUE;
        }
        GetMotor()->Launch(TVector4::VEC_NEGY * GetData()->m_fRecoilSpeed, 0.0f, 0.0f, TTRUE);
        AEnemy::Unk7F0C29C0(STATE_Recoil1);
        break;
    case STATE_Appear:
        m_fHitTimer = 2.5f;
        GetMotor()->Launch(TVector4::VEC_NEGY * GetData()->m_fAppearSpeed, 0.0f, 0.0f, TTRUE);
        break;
    default:
        AEnemy::Unk7F0C29C0(a_iState);
        break;
    }
}

void AWildBoar::InitMoveState() { SetState(STATE_Run); }

TBOOL AWildBoar::UpdateMoveState(TFLOAT a_fDeltaTime)
{
    if (m_iNumDropped >= GetData()->m_iNumPickups) {
        if (m_fTimer < 4.0f) {
            m_fTimer += a_fDeltaTime;
            m_fSpeedUp = m_fTimer * 0.25f;
            if (m_fTimer >= 4.0f)
                m_fSpeedUp = 1.0f;
        }
    } else if (m_fTimer < GetData()->m_fDropInterval) {
        m_fTimer += a_fDeltaTime;
    } else {
        DropPickup(0);
        m_fTimer = 0.0f;
    }
    return TFALSE;
}

ABaseEntity *AWildBoar::GetClosestPlayer()
{
    APlayerEntity *apPlayers[4];
    lbl_8013558C->Unk7F10E480(apPlayers);
    TFLOAT fClosest = GetVisualRange() * GetVisualRange();
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < 4; i++) {
        if (apPlayers[i] && apPlayers[i]->m_iUnk120) {
            TFLOAT fDistance = TVector4::DistanceSqXZ(apPlayers[i]->GetPosition(), GetPosition());
            if (fDistance < fClosest) {
                pClosest = apPlayers[i];
                fClosest = fDistance;
            }
        }
    }
    return pClosest;
}

TBOOL AWildBoar::UpdateIdleState(TFLOAT a_fDeltaTime) { return TTRUE; }

void AWildBoar::InitTask28State() { SetState(STATE_Appear); }

TBOOL AWildBoar::UpdateTask28State(TFLOAT a_fDeltaTime) { return Unk7F0C21CC(); }

void AWildBoar::DropPickup(TINT a_iType)
{
    if (m_iNumDropped < GetData()->m_iNumPickups || a_iType == 1) {
        TVector4 vVelocity = Fn7F141030(2, GetData()->m_fDropSpeed, GetData()->m_fDropSpeedUp, 4);
        APickup *pPickup = lbl_801355B4->CreatePickup(a_iType);
        if (pPickup) {
            pPickup->Unk7F0C2838(GetPosition());
            pPickup->Unk7F0C289C(m_oMatrix);
            pPickup->Unk7F13C7E8(this, vVelocity);
            pPickup->Unk7F0C2808(TTRUE);
            if (pPickup->IsA(&APickupSolid::ms_oClass))
                ((APickupSolid *)pPickup)->Unk7F13C870();
            m_iNumDropped++;
        }
    }
}

void AWildBoar::DropAllPickups()
{
    while (m_iNumDropped < GetData()->m_iNumPickups)
        DropPickup(0);
    DropPickup(1);
}

void AWildBoar::ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection) { OnRecoil(1); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AWildBoar_Stripped()
{
    return -1.0f;
}

inline TBOOL AWildBoar::IsDead() { return TFALSE; }
inline TINT AWildBoar::GetSquad() { return 22; }
