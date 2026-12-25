#ifndef GAME_APROPPLATFORM_H
#define GAME_APROPPLATFORM_H

#include "game/AProp.h"

class ABounceMatComponent;
struct AWaypointDataPath;
struct AWaypointDataPoint;

// How a platform goes down and up again when somebody lands on it, and how it
// bobs (0x24 bytes).
class APlatformOscillator {
public:
    enum {
        FLAG_Rest = 0x1,
        FLAG_Up = 0x2,
        FLAG_Start = 0x4,
        FLAG_Bob = 0x8,      // like a boat, always
        FLAG_BobOnEnd = 0x10,
        FLAG_BobPending = 0x20,
        FLAG_BobAtEnd = 0x40 // it bobs until it stands still
    };

    APlatformOscillator();

    void Start(TFLOAT a_fAccelDown, TFLOAT a_fAccelUp, TFLOAT a_fDistance, TFLOAT a_fDampening);
    // Returns how far down it is.
    TFLOAT Update(TFLOAT a_fDeltaTime);

    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;
    void SetFlag(TUINT8 a_uiFlag) TSTRIPPED;

    TFLOAT m_fAccelDown; // 0x00
    TFLOAT m_fAccelUp;   // 0x04
    TFLOAT m_fDistance;  // 0x08
    TFLOAT m_fAmplitude; // 0x0C: of the bobbing, 1 at first
    TFLOAT m_fDampening; // 0x10
    TFLOAT m_fSpeed;     // 0x14
    TFLOAT m_fOffset;    // 0x18
    TFLOAT m_fPhase;     // 0x1C
    TUINT8 m_uiFlags;    // 0x20
};

inline TBOOL APlatformOscillator::IsFlagged(TUINT a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
inline void APlatformOscillator::SetFlag(TUINT8 a_uiFlag) { m_uiFlags |= a_uiFlag; }

// A platform that may move along a path, sink under the players, break and
// hurt (0x240 bytes). Code in game/APropPlatform.cpp.
class APropPlatform : public AProp {
    TDECLARE_CLASS();

public:
    enum PLATFORMFLAG {
        PLATFORMFLAG_Linear = 0x1,      // straight from point to point
        PLATFORMFLAG_Unused2 = 0x2,
        PLATFORMFLAG_Continuous = 0x4,  // starts again at the end
        PLATFORMFLAG_Reset = 0x8,
        PLATFORMFLAG_Reverse = 0x10,    // goes back at the end
        PLATFORMFLAG_Reversing = 0x20,
        PLATFORMFLAG_RotateYOnly = 0x40,
        PLATFORMFLAG_LockAllAxis = 0x80,
        PLATFORMFLAG_Branch = 0x100,    // takes the second way at a fork
        PLATFORMFLAG_LinearSpeed = 0x200,
        PLATFORMFLAG_Stopped = 0x400,   // until it gets a packet
        PLATFORMFLAG_DamageOnTouch = 0x800,
        PLATFORMFLAG_Unbreakable = 0x1000,
        PLATFORMFLAG_UnbalancePlayers = 0x8000,
        PLATFORMFLAG_Mat = 0x10000,
        PLATFORMFLAG_Oscillate = 0x20000
    };

    enum PLATFORMSTATE {
        PLATFORMSTATE_Moving,
        PLATFORMSTATE_Waiting
    };

    // The Hermite curve to the next point.
    struct Curve {
        TVector4 m_vStart;
        TVector4 m_vStartTangent;
        TVector4 m_vEnd;
        TVector4 m_vEndTangent;
    };

    APropPlatform();
    virtual ~APropPlatform();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TVector4 GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity);

    void UpdateSpeedScale(TINT a_iPoint1, TINT a_iPoint2);
    void Damage(ABaseEntity *a_pEntity);
    void DamageAround();
    void Shatter();
    // Waits at a point if the path says so.
    void WaitAtPoint(TINT a_iPoint);
    void Unk7F12573C(); // does nothing
    // The curve from a point to the next, and the two points after it.
    void PlanForward(TINT a_iFrom, TINT a_iTo, Curve &a_rCurve, TINT *a_piNext);
    void PlanReverse(TINT a_iFrom, TINT a_iTo, Curve &a_rCurve, TINT *a_piNext);
    AWaypointDataPoint *GetNextPoint(TINT a_iPoint, TBOOL a_bReverse, TBOOL a_bBranch, TINT *a_piNext);
    TBOOL IsPathEnd(TINT a_iPoint, TBOOL a_bReverse);
    void FaceAlong(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TFLOAT a_fDeltaTime, TVector4 &a_rvUp);
    // The longest way between two points of the path.
    TFLOAT GetLongestDistance();

    TBOOL HasPlatformFlag(TUINT a_uiFlag) const TSTRIPPED;
    void SetPlatformFlag(TUINT a_uiFlag, TBOOL a_bSet) TSTRIPPED;

    TUINT m_uiPlatformFlags;          // 0x140
    TINT m_iAnimIdle;                 // 0x144
    TAnimation *m_pAnimation;         // 0x148
    TFLOAT m_fSpeed;                  // 0x14C
    TFLOAT m_fProgress;               // 0x150: 0 to 1 along the curve
    AWaypointDataPath *m_pPath;        // 0x154
    TINT m_iStartPoint;               // 0x158
    TFLOAT m_fWaitTime;               // 0x15C
    TFLOAT m_fLongest;                // 0x160
    TFLOAT m_fSpeedScale;             // 0x164
    TVector4 m_vStart;                // 0x170
    TINT m_iPoint;                    // 0x180: where it goes to
    TINT m_aiNext[2];                 // 0x184
    TINT m_ePlatformState;            // 0x18C
    TVector4 m_vVelocity;             // 0x190
    Curve m_oCurve;                   // 0x1A0
    TINT m_iAnimTouch;                // 0x1E0
    TFLOAT m_fTouchTimer;             // 0x1E4
    ABounceMatComponent *m_pMat;             // 0x1E8
    APlatformOscillator m_oOscillator; // 0x1EC
    TFLOAT m_fDistance;               // 0x210: how far it sinks
    TFLOAT m_fAccelDown;              // 0x214
    TFLOAT m_fAccelUp;                // 0x218
    TFLOAT m_fDampening;              // 0x21C
    TINT m_iHitPoints;                // 0x220: -1: it can't be broken
    TFLOAT m_fDamageRadius;           // 0x224
    TINT m_iDamage;                   // 0x228
    TINT m_iRecoil;                   // 0x22C
    TFLOAT m_fAngularSpeed;           // 0x230
};

inline TBOOL APropPlatform::HasPlatformFlag(TUINT a_uiFlag) const { return (m_uiPlatformFlags & a_uiFlag) != 0; }

inline void APropPlatform::SetPlatformFlag(TUINT a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiPlatformFlags |= a_uiFlag;
    else
        m_uiPlatformFlags &= ~a_uiFlag;
}

#endif
