// Unit 0x7F1430BC-0x7F14394C: APropHunting, a bush with a wild boar in it.
#include <new>
#include "game/AEntityIOPacket.h"
#include "game/APropHunting.h"
#include "game/ARandom.h"
#include "game/AShakerComponent.h"
#include "game/ADebrisSoundData.h"
#include "game/AEntityParams.h"
#include "game/ACollisionObject.h"
#include "toshi/TStringManager.h"
#include "game/ACollisionMasks.h"

TINT FindSound(const TCHAR *a_szName) __asm__("FindSound__FPCc");
TINT PlaySoundAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq) __asm__("PlaySoundAtPosition__FiRC8TVector4if");

TDEFINE_CLASS(APropHunting, AProp, 0x10000, 16);

APropHunting::APropHunting()
    : m_bNoBoar(TFALSE), m_fMinTime(-1.0f), m_fMaxTime(-1.0f), m_fTimer(-1.0f), m_iAnimIdle(-1), m_iAnimDestroy(-1), m_bCodedAnimation(TFALSE)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_pShaker = new AShakerComponent(this);
}

APropHunting::~APropHunting()
{
    delete m_pShaker;
}

void APropHunting::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    a_pProperties->GetBoolValue(&m_bCodedAnimation, "CodedAnimation");
    m_bCodedAnimation = TTRUE;
    if (!m_bCodedAnimation) {
        m_iAnimIdle = CreateManualAnimation("anim_idle");
        m_iAnimDestroy = CreateManualAnimation("anim_destroy");
    }
    a_pProperties->GetValue(&m_fMinTime, "MinTime");
    a_pProperties->GetValue(&m_fMaxTime, "MaxTime");
    TFLOAT fProbability;
    a_pProperties->GetValue(&fProbability, "BoarProbability");
    if (ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.0f, 1.0f) < 1.0f - fProbability)
        m_bNoBoar = TTRUE;
    const TCHAR *szEffect = TNULL;
    a_pProperties->GetValue(&szEffect, "ImpactFX");
    if (TStringManager::String8Length(szEffect) != 0)
        m_oEffect.Initialize(szEffect);
    m_iSoundID = FindSound(ADebrisSoundData::ms_pSingleton->GetSound(szEffect));
    SetState(STATE_Idle);
}

void APropHunting::PostCreate()
{
    AProp::PostCreate();
    GetCollisionObject()->m_iGroups = CollisionMask_Solid;
}

void APropHunting::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    TINT iType = a_rcPacket.m_iMessage;
    if (iType == 8 || iType == 9) {
        Hit(a_pCaller, a_rcPacket);
        DeleteLevelEvent();
    } else if (HasUnlockEvent()) {
        DoLevelEvent();
    } else if (iType == 5 || iType == 7) {
        Hit(a_pCaller, a_rcPacket);
    }
}

void APropHunting::Hit(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (!m_bNoBoar) {
        TriggerAllTargets(this);
        m_bNoBoar = TTRUE;
    }
    if (GetState() == STATE_Idle) {
        if (m_bCodedAnimation)
            m_pShaker->HandleEntityIO(a_pCaller, a_rcPacket);
        else
            AddManualAnimation(m_iAnimDestroy, 0.0f, 0.15f, 1.0f, 1.0f);
        if (m_oEffect.IsFinished() && m_oEffect.HasEffect() == TTRUE) {
            m_oEffect.TriggerEffect(m_oMatrix);
            PlaySoundAtPosition(m_iSoundID, GetPosition(), -1, -1.0f);
        }
        SetState(STATE_Hit);
    }
}

void APropHunting::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    switch (m_iEntityState) {
    case STATE_Rustle:
    case STATE_Hit:
        if (m_bCodedAnimation) {
            m_pShaker->Tick(a_fDeltaTime);
            if (m_pShaker->HasFinished()) {
                SetState(STATE_Idle);
                m_pShaker->Stop();
            }
        } else if (IsManualAnimationFinished(m_iAnimDestroy)) {
            KillManualAllAnimations();
            SetState(STATE_Idle);
        }
        break;
    case STATE_Idle:
        if (!m_bNoBoar) {
            if (m_fTimer < 0.0f)
                SetState(STATE_Rustle);
            else
                m_fTimer -= a_fDeltaTime;
        }
        break;
    }
    m_oEffect.Update(a_fDeltaTime);
}

void APropHunting::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Idle:
        m_fTimer = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(m_fMinTime, m_fMaxTime);
        break;
    case STATE_Rustle:
        if (m_bCodedAnimation)
            m_pShaker->HandleEntityIO(TNULL, AEntityIOPacket::ms_oTrigger);
        else
            AddManualAnimation(m_iAnimDestroy, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropHunting_Stripped()
{
    return -1.0f;
}
