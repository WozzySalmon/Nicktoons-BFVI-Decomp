#ifndef GAME_APLAYERINLINES_H
#define GAME_APLAYERINLINES_H

#include "game/APlayerEntity.h"
#include "game/APlayer.h"
#include "game/AInputManager2.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMathConstants.h"

// Small helpers that the player characters' files share: their player's stick
// and buttons, and the angles of a rotation. The original has only inlined
// copies of them.

extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue);              // sqrtf
extern "C" TFLOAT __ieee754_atan2f(TFLOAT a_fY, TFLOAT a_fX);     // atan2f
extern "C" TFLOAT __ieee754_asinf(TFLOAT a_fValue);              // asinf

// Does its player move the stick?
static inline TBOOL HasStick(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_bHuman)
        return TFALSE;
    TVector2 vStick;
    AInputManager2::ms_pSingleton->GetStick(&vStick, a_pPlayer->m_pEntry->GetController());
    return vStick.MagnitudeSq() > g_fEpsilon;
}

// Has its player pushed the button (since it was used)?
static inline TBOOL IsJumpDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Jump) &&
        AInputManager2::ms_pSingleton->GetButtonDown(APlayerEntity::ACTION_Jump, a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsJumpPressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_bHuman)
        return TFALSE;
    return IsJumpDown(a_pPlayer);
}

static inline TBOOL IsAttackDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Attack) &&
        AInputManager2::ms_pSingleton->GetButtonDown(a_pPlayer->GetAttackAction(), a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsAttackPressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_bHuman)
        return TFALSE;
    return IsAttackDown(a_pPlayer);
}

static inline TBOOL IsSpecialDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Special) &&
        AInputManager2::ms_pSingleton->GetButtonDown(a_pPlayer->GetSpecialAction(), a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsSpecialPressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_bHuman)
        return TFALSE;
    return IsSpecialDown(a_pPlayer);
}

static inline TBOOL IsUseDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Use) &&
        AInputManager2::ms_pSingleton->GetButtonDown(APlayerEntity::ACTION_Use, a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsUsePressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_bHuman)
        return TFALSE;
    return IsUseDown(a_pPlayer);
}

static inline TBOOL IsSwapDown(APlayerEntity *a_pPlayer)
{
    TBOOL bDown = TFALSE;
    if (!(a_pPlayer->m_uiButtons & APlayerEntity::BUTTON_Swap) &&
        AInputManager2::ms_pSingleton->GetButtonDown(APlayerEntity::ACTION_Swap, a_pPlayer->m_pEntry->GetController()))
        bDown = TTRUE;
    return bDown;
}

static inline TBOOL IsSwapPressed(APlayerEntity *a_pPlayer)
{
    if (!a_pPlayer->m_bHuman)
        return TFALSE;
    return IsSwapDown(a_pPlayer);
}

// The Euler angles of a rotation matrix.
static inline void GetEulerXYZ(const TMatrix44 &a_rcMatrix, TVector3 &a_rvEuler)
{
    TFLOAT fSin = a_rcMatrix.m_f31;
    if (fSin < -1.0f)
        fSin = -1.0f;
    if (fSin > 1.0f)
        fSin = 1.0f;
    TFLOAT fCos = __ieee754_sqrtf(1.0f - fSin * fSin);
    if (a_rcMatrix.m_f11 < 0.0f && a_rcMatrix.m_f33 < 0.0f)
        fCos = -fCos;
    if (fCos > 0.001f || fCos < -0.001f) {
        TFLOAT fInvCos = 1.0f / fCos;
        a_rvEuler.x = __ieee754_atan2f(a_rcMatrix.m_f32 * fInvCos, a_rcMatrix.m_f33 * fInvCos);
        a_rvEuler.y = __ieee754_atan2f(fSin, fCos);
        a_rvEuler.z = __ieee754_atan2f(a_rcMatrix.m_f21 * fInvCos, a_rcMatrix.m_f11 * fInvCos);
    } else {
        a_rvEuler.x = __ieee754_atan2f(-a_rcMatrix.m_f32, a_rcMatrix.m_f22);
        a_rvEuler.y = -__ieee754_asinf(fSin);
        a_rvEuler.z = 0.0f;
    }
}

#endif
