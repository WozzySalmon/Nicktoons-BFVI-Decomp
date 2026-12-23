#ifndef GAME_ACAMERA_H
#define GAME_ACAMERA_H

#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TPlane.h"
#include "toshi/TVector4.h"

// The default field of view.
extern TFLOAT lbl_801361C0 __asm__("lbl_801361C0");

// One of a camera's shakes.
class TUnk7F028E10 {
public:
    TUnk7F028E10() {}
    void Init(const TVector4 &a_rcVec, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TINT a_iUnk) __asm__("fn_7F028E10");

    TVector4 m_vUnk00;      // 0x0
    TFLOAT m_fUnk10;        // 0x10
    TFLOAT m_fUnk14;        // 0x14
    TFLOAT m_fUnk18;        // 0x18
    TFLOAT m_fUnk1C;        // 0x1C
    TFLOAT m_fUnk20;        // 0x20
    TINT m_iUnk24;          // 0x24
    TFLOAT m_fUnk28;        // 0x28
    TFLOAT m_fUnk2C;        // 0x2C
};

// A game camera (0x300 bytes). Code in game/Unk7F024474.cpp.
class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    ACamera();
    virtual ~ACamera();
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F029068");
    // Switches the camera on or off.
    virtual void Unk7F029BF0(TBOOL a_bEnabled) __asm__("fn_7F029BF0");
    virtual TBOOL Unk7F029BF4() __asm__("fn_7F029BF4");

    void LookAtDirection(const TVector4 &a_rcVec) __asm__("fn_7F029218");
    void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F029530");
    void SetShakeMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F02959C");
    TBOOL IsPointInsideFrustum(const TVector4 &a_rcPoint) __asm__("fn_7F02965C");
    void RotateAroundWorldUp(TFLOAT a_fAngle) __asm__("fn_7F029244");
    // At most a_fLimit away from straight up or down.
    void RotateAroundRight(TFLOAT a_fAngle, TFLOAT a_fLimit) __asm__("fn_7F02926C");
    void Unk7F0296C0(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2) __asm__("fn_7F0296C0");

    const TMatrix44 &GetMatrix() const { return m_oMatrix.m_mMatrix; }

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

    TUINT8 m_aUnk04[0xC];          // 0x4
    CameraMatrix m_oMatrix;        // 0x10
    TUINT8 m_aUnkA4[0xC];          // 0xA4
    TPlane m_aViewPlanes[6];       // 0xB0
    TUnk7F028E10 m_aUnk110[10];    // 0x110
    TINT m_iUnk2F0;                // 0x2F0
    TUINT8 m_aUnk2F4[0xC];         // 0x2F4
};

#endif
