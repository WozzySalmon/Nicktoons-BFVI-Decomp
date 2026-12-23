// Unit 0x7F12E5FC-0x7F12F718: APropCrustyShell, the shell of the crabs.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACrustyArmoured.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/APropCrustyShell.h"
#include "game/TUnk7F07DB04.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F0BE9A4.h"
#include "game/TUnk7F11B5E0.h"
#include "game/TUnk7F1636E4.h"
#include "game/TUnk80135530.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/Unk7F17BC10.h"

extern const TFLOAT g_fPi __asm__("lbl_80136CAC");

TDEFINE_CLASS(APropCrustyShell, AProp, 0x10000, 16);

APropCrustyShell::APropCrustyShell()
    : m_pExplosion(TNULL), m_fExplosionRadius(2.0f), m_iExplosionDamage(1), m_iExplosionRecoil(1)
{
    Unk7F0C2808(TFALSE);
    Unk7F0C2134(0);
    m_pFlags->m_uFlags |= 0x100;
    m_iUnk60 = 0;
}

APropCrustyShell::~APropCrustyShell()
{
    delete m_pExplosion;
}

void APropCrustyShell::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    ABaseEntity::Unk7F0C23A4(a_pProperties);
    Unk7F0CBFA4();
    CreateCollision();
    SetState(STATE_Idle);
    Unk7F0C2808(TTRUE);
    CreateExplosion();
}

void APropCrustyShell::Unk7F0C2284(TVector4 a_vHalfSize)
{
    TVector4 vHalfSize(0.4f, 0.3f, 0.4f, 1.0f);
    ABaseEntity::Unk7F0C2284(vHalfSize);
    m_fUnk68 = vHalfSize.Magnitude();
    Unk7F0C2974()->SetHalfSize(vHalfSize);
}

void APropCrustyShell::Initialise(ACrustyArmoured *a_pOwner)
{
    Unk7F0CBFA4();
    CreateCollision();
    m_pOwner = a_pOwner;
    Unk7F0C2974()->m_iUnk8C = 0;
    CreateExplosion();
    SetState(STATE_Free);
}

void APropCrustyShell::SetActive(TBOOL a_bActive, TBOOL a_bHiding)
{
    if (a_bActive) {
        SetState(STATE_Idle);
        Unk7F0C2134(1);
        m_pExplosion->Unk7F0C4B90();
        if (a_bHiding) {
            SetState(STATE_Hiding);
        } else {
            m_iUnk60 = 0;
            SetState(STATE_Worn);
            ACrustyArmoured *pOwner = m_pOwner;
            m_fExplosionRadius = pOwner->Unk7F0E5570();
            m_iExplosionDamage = pOwner->Unk7F0E5550();
            m_iExplosionRecoil = pOwner->Unk7F0E5560();
        }
        Unk7F0C2918()->m_pModelInstance->m_pUnk4C->SetOpacity(1.0f);
        Unk7F0C2808(TTRUE);
    } else {
        SetState(STATE_Free);
        SetOwner(TNULL);
    }
}

void APropCrustyShell::CreateCollision()
{
    if (!Unk7F0C2974()) {
        m_pUnk138 = new TUnk7F082750(this, 1, -1);
        Unk7F0C2284(TVector4::VEC_ZERO);
    }
}

void APropCrustyShell::CreateExplosion()
{
    m_pExplosion = new TUnk7F11B5E0(this, 1.0f, 2, 1);
    m_oEffect.Initialize("Wpn_Expl_CrustyBoomerang");
}

const TCHAR *APropCrustyShell::GetModelName() { return "CrustyShell.trb"; }

void APropCrustyShell::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (GetState() < 0)
        return;
    switch (a_rcPacket.m_iUnk0) {
    case 2:
        if (GetState() != STATE_Uncovered && GetState() != STATE_Worn && GetState() != STATE_Thrown && GetState() != STATE_Hiding)
            OnHit(a_pCaller, a_rcPacket);
        break;
    case 14:
    case 24:
        m_pExplosion->Unk7F0C4B9C(a_pCaller, a_rcPacket);
        break;
    }
}

void APropCrustyShell::OnHit(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (m_pOwner) {
        if (GetState() == STATE_Hiding) {
            m_iUnk60 = 0;
            Unk7F0C2974()->m_iUnk8C = 0;
            SetState(STATE_Uncovered);
        }
    } else if (GetState() == STATE_Idle || GetState() == STATE_Targeted) {
        m_pHitter = a_pCaller;
        SetState(STATE_Hit);
        m_pExplosion->Unk7F0C4B9C(a_pCaller, a_rcPacket);
    }
}

void APropCrustyShell::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AProp::Unk7F0C210C(a_fDeltaTime);
    m_pExplosion->Unk7F0C4B8C(a_fDeltaTime);
    switch (m_iUnk0C) {
    case STATE_Thrown: {
        TVector4 vGravity(0.0f, m_fGravity, 0.0f, 1.0f);
        Unk7F0C2838(GetPosition() + m_vVelocity * a_fDeltaTime);
        m_vVelocity += vGravity * a_fDeltaTime;
        if (m_vVelocity.y > 100.0f) {
            SetState(STATE_Exploding);
            return;
        }
        if (m_fThrowTime < m_fRiseTime * 2.0f) {
            m_fThrowTime += a_fDeltaTime;
            TFLOAT fAngle = TMath::Abs(a_fDeltaTime / m_fRiseTime) * g_fPi;
            TMatrix44 oMatrix = GetTransform();
            oMatrix.Unk7F293358(fAngle);
            Unk7F0C289C(oMatrix);
        }
        TFLOAT fDistance = 0.2f;
        TUnk7F082750 *pHit = TUnk7F07DB04::GetSingleton()->Unk7F07D228(GetPosition(), TVector4::VEC_POSY, fDistance, Unk7F0C2974(), TNULL, 0, ~0xB0, 39);
        if (pHit && !pHit->m_pOwner->IsA(&ACrustyArmoured::ms_oClass)) {
            m_pOwner = TNULL;
            if (pHit->m_iType == 1 || pHit->m_iType == 2)
                SetState(STATE_Triggered);
            else
                SetState(STATE_Idle);
        }
        break;
    }
    case STATE_Triggered:
        SetState(STATE_Exploding);
        break;
    case STATE_Idle:
        if (m_fUnk6C > 3.5f)
            SetState(STATE_FadeOut);
        break;
    case STATE_FadeOut: {
        TFLOAT fAlpha = TMath::Max(0.0f, 1.0f - m_fUnk6C);
        Unk7F0C2918()->m_pModelInstance->m_pUnk4C->SetOpacity(fAlpha);
        if (fAlpha == 0.0f)
            SetState(STATE_Free);
        break;
    }
    case STATE_Exploding:
        SetState(STATE_Free);
        break;
    }
    if (m_pExplosion->m_iState == TUnk7F11B5E0::State_Done && GetState() != STATE_Exploding && GetState() != STATE_Free)
        SetState(STATE_Triggered);
    m_oEffect.Update(a_fDeltaTime);
}

void APropCrustyShell::Throw(const TVector4 &a_rcVelocity)
{
    SetState(STATE_Thrown);
    m_vVelocity = a_rcVelocity;
    m_fThrowTime = 0.0f;
    m_fGravity = m_pOwner->GetMotor()->GetGravity();
    m_fRiseTime = TMath::Abs(m_vVelocity.y / m_fGravity);
}

void APropCrustyShell::Unk7F0C29BC(TINT a_iState) {}

void APropCrustyShell::Unk7F0C29C0(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Hiding:
        m_iUnk60 = 0x200;
        Unk7F0C2974()->m_iUnk8C = ~0xB0;
        break;
    case STATE_Exploding: {
        Unk7F0C2808(TFALSE);
        Unk7F0C2134(0);
        TMatrix44 oMatrix = GetTransform();
        TVector4 vPosition = oMatrix.GetTranslation();
        vPosition.y -= GetHalfSize().y;
        oMatrix.SetTranslation(vPosition);
        m_oEffect.TriggerEffect(oMatrix);
        TUINT32 uiCount;
        TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(GetPosition(), m_fExplosionRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
        for (TUINT32 i = 0; i < uiCount; i++) {
            ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
            if (pEntity->IsA(&APlayerEntity::ms_oClass)) {
                TVector4 vDirection = pEntity->GetPosition() - GetPosition();
                vDirection.Normalise();
                TUnk7F1636E4 oHit(0, pEntity->GetPosition(), m_iExplosionDamage, m_iExplosionRecoil, vDirection, 0);
                AEntityIOPacket oPacket(7, &oHit);
                pEntity->HandleEntityIO(this, oPacket);
            }
        }
        break;
    }
    case STATE_Idle:
        m_iUnk60 = 0x200;
        Unk7F0C2974()->m_iUnk8C = ~0xB0;
        break;
    case STATE_Thrown:
        Unk7F0C2974()->m_iUnk8C = ~0xB0;
        break;
    case STATE_Worn:
        Unk7F0C2974()->m_iUnk8C = 0;
        m_iUnk60 = 0;
        break;
    case STATE_FadeOut:
        Unk7F0C2974()->m_iUnk8C = 0x40;
        m_iUnk60 = 0x40;
        break;
    case STATE_Free:
        Unk7F0C2808(TFALSE);
        Unk7F0C2134(0);
        SetOwner(TNULL);
        break;
    }
}

void APropCrustyShell::SetOwner(ACrustyArmoured *a_pOwner) { m_pOwner = a_pOwner; }

void APropCrustyShell::PutOn(ACrustyArmoured *a_pOwner)
{
    SetOwner(a_pOwner);
    SetState(STATE_Worn);
}

void APropCrustyShell::SetTargeted(TBOOL a_bTargeted)
{
    if (a_bTargeted == TTRUE) {
        SetState(STATE_Targeted);
    } else if (a_bTargeted == TFALSE) {
        if (GetState() == STATE_Targeted)
            SetState(STATE_Idle);
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropCrustyShell_Stripped()
{
    return -1.0f;
}
