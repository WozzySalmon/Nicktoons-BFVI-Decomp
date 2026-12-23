#ifndef GAME_AGREATCARAPACEBACK_H
#define GAME_AGREATCARAPACEBACK_H

#include "game/ABaseEntity.h"

class AGreatCarapace;

// A part of the great carapace's shell (0x110 bytes), which breaks off. Code in
// game/Unk7F0ECF50.cpp.
class AGreatCarapaceBack : public ABaseEntity {
    TDECLARE_CLASS();

public:
    enum PART {
        PART_LeftShoulder,
        PART_RightShoulder,
        PART_Carapace
    };

    enum {
        NUM_SHAKES = 4
    };

    // It turns this way and back again.
    struct Shake {
        TINT m_iDirection; // 0x0: 0 and 1 around z, 2 and 3 around x
        TFLOAT m_fAngle;   // 0x4
    };

    AGreatCarapaceBack() __asm__("fn_7F0ECFC0");
    virtual ~AGreatCarapaceBack();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0ED9BC");
    virtual void SetVisible(TBOOL a_bVisible) __asm__("fn_7F0ED884");
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F0ED6C4");
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0ED3B8");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F0ED374");
    virtual void PreRenderUpdate() __asm__("fn_7F0ED904");
    virtual TUnk7F082750 *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize) __asm__("fn_7F0ED618");
    virtual TVector4 GetBasePosition() __asm__("fn_7F0ED7FC");
    // a_szDebris isn't used.
    virtual void CreatePart(AGreatCarapace *a_pOwner, TINT a_iPart, const TCHAR *a_szDebris) __asm__("fn_7F0ED1C8");

    void StartShaking() __asm__("fn_7F0EDA4C");
    void UpdateShaking(TFLOAT a_fDeltaTime) __asm__("fn_7F0EDCC0");
    // Shows it again.
    void Reset() __asm__("fn_7F0EDED4");

private:
    TINT m_iPart;                    // 0x90
    AGreatCarapace *m_pOwner;        // 0x94
    AEntityModelComponent *m_pModel; // 0x98
    TUnk7F082750 *m_pCollision;      // 0x9C
    TMatrix44 m_oRestMatrix;         // 0xA0: the last one while it didn't shake
    TINT m_iShake;                   // 0xE0: -1 for none
    TFLOAT m_fShakeAngle;            // 0xE4
    TBOOL m_bShakeBack;              // 0xE8
    Shake m_aShakes[NUM_SHAKES];     // 0xEC
};

#endif
