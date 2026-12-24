#ifndef GAME_ACAMERA_H
#define GAME_ACAMERA_H

#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TPlane.h"
#include "toshi/TVector4.h"

// The default field of view.
extern TFLOAT lbl_801361C0 __asm__("lbl_801361C0");

class ACamera;

// One of a camera's shakes.
class TUnk7F028E10 {
public:
    TUnk7F028E10() {}
    void Init(const TVector4 &a_rcVec, TFLOAT a_fStart, TFLOAT a_fDuration, TFLOAT a_fNear, TFLOAT a_fFar, TINT a_iMode);
    // Lets the time pass; TFALSE when it is over.
    TBOOL Update(TFLOAT a_fDeltaTime);

    TVector4 m_vPosition;   // 0x0
    TFLOAT m_fStart;        // 0x10: how strong it is at first
    TFLOAT m_fNear;         // 0x14: it is full until this distance,
    TFLOAT m_fFar;          // 0x18: and not felt from this one on
    TFLOAT m_fFarSq;        // 0x1C
    TFLOAT m_fDuration;     // 0x20
    TINT m_iMode;           // 0x24: 0 stays, 1 and 2 get weaker
    TFLOAT m_fValue;        // 0x28: how strong it is now
    TFLOAT m_fTime;         // 0x2C
};

// A game camera (0x300 bytes). Code in game/ACamera.cpp.
class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        MAX_SHAKES = 10
    };

    ACamera();
    virtual ~ACamera();
    virtual void Update(TFLOAT a_fDeltaTime);
    // Switches the camera on or off.
    virtual void Unk7F029BF0(TBOOL a_bEnabled);
    virtual TBOOL Unk7F029BF4();

    // From a point, at a point.
    void LookAt(const TVector4 &a_rcFrom, const TVector4 &a_rcAt);
    void LookAtDirection(const TVector4 &a_rcVec);
    void SetMatrix(const TMatrix44 &a_rcMatrix);
    void SetShakeMatrix(const TMatrix44 &a_rcMatrix);
    TBOOL IsPointInsideFrustum(const TVector4 &a_rcPoint);
    void RotateAroundWorldUp(TFLOAT a_fAngle);
    // At most a_fLimit away from straight up or down.
    void RotateAroundRight(TFLOAT a_fAngle, TFLOAT a_fLimit);
    void RotateAroundAxis(const TVector4 &a_rcAxis, TFLOAT a_fAngle);
    // Whether a sphere is in the cone that the camera sees, a_fLength long.
    TBOOL IsInViewCone(const TVector4 &a_rcCenter, TFLOAT a_fRadius, TFLOAT a_fLength);
    void SetViewPlanes(const TPlane *a_pPlanes, TINT a_iNumPlanes);
    // Starts a shake.
    void Unk7F0296C0(TINT a_iMode, TFLOAT a_fStart, TFLOAT a_fDuration);
    // Moves the shake matrix by all shakes together.
    void UpdateShake();

    const TMatrix44 &GetMatrix() const TSTRIPPED;

    struct CameraMatrix {
        CameraMatrix()
        {
            m_mMatrix = TMatrix44::IDENTITY;
            m_mShakeMatrix = TMatrix44::IDENTITY;
            m_fNear = 1.0f;
            m_fFar = 200.0f;
            m_fFOV = lbl_801361C0;
            m_fProjectionCentreX = 0.5f;
            m_fProjectionCentreY = 0.5f;
        }

        TMatrix44 m_mMatrix;          // 0x00
        TMatrix44 m_mShakeMatrix;     // 0x40
        TFLOAT m_fNear;               // 0x80
        TFLOAT m_fFar;                // 0x84
        TFLOAT m_fFOV;                // 0x88
        TFLOAT m_fProjectionCentreX;  // 0x8C
        TFLOAT m_fProjectionCentreY;  // 0x90
    };

    CameraMatrix m_oMatrix;        // 0x10
    TPlane m_aViewPlanes[6];       // 0xB0
    TUnk7F028E10 m_aShakes[MAX_SHAKES]; // 0x110
    TINT m_iNumShakes;             // 0x2F0
};

inline const TMatrix44 &ACamera::GetMatrix() const { return m_oMatrix.m_mMatrix; }

#endif
