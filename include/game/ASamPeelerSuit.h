#ifndef GAME_ASAMPEELERSUIT_H
#define GAME_ASAMPEELERSUIT_H

#include "game/ASam.h"

// Sam in her peeler suit (0x510 bytes): the pickup APickupSamPowerSuit puts
// her in it, and she leaves it when its boosts are over. Code in
// game/ASamPeelerSuit.cpp.
class ASamPeelerSuit : public ASam {
    TDECLARE_CLASS();

public:
    // The states are ASam's, but for this one.
    enum {
        STATE_SuitCelebrate = 84
    };

    // The data of this type (ABaseEntity::GetTypeData): ASam's, without the
    // visual range.
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "ASamPeelerSuit"; not read
        const TCHAR *m_szModel;       // 0x04
        const TCHAR *m_szIcon;        // 0x08
        TFLOAT m_fTargetRange;        // 0x0C (ASam reads her visual range here)
        TFLOAT m_fTargetMinDot;       // 0x10
        TFLOAT m_fTargetAngle;        // 0x14
        TFLOAT m_fSpecialRange;       // 0x18
        TFLOAT m_fSpecialMinDot;      // 0x1C
        TFLOAT m_fSpecialAngle;       // 0x20
        TFLOAT m_fLungeSpeed;         // 0x24: of the first two attacks
        TFLOAT m_fLungeDrag;          // 0x28
        TINT m_iDamage;               // 0x2C
        TINT m_iRecoil;               // 0x30
        TFLOAT m_fAttackAngle;        // 0x34
        TFLOAT m_fAttackMinDot;       // 0x38
        TFLOAT m_fAttackHeight;       // 0x3C
        TFLOAT m_fAttackRadius;       // 0x40
        TFLOAT m_fLunge3Speed;        // 0x44: and of the third one
        TFLOAT m_fLunge3Drag;         // 0x48
        TINT m_iDamage3;              // 0x4C
        TINT m_iRecoil3;              // 0x50
        TFLOAT m_fAttack3Angle;       // 0x54
        TFLOAT m_fAttack3MinDot;      // 0x58
        TFLOAT m_fAttack3Height;      // 0x5C
        TFLOAT m_fAttack3Radius;      // 0x60
        TFLOAT m_fPeelerSpeed;        // 0x64
        TFLOAT m_fPeelerDeceleration; // 0x68
        TFLOAT m_fPeelerGravity;      // 0x6C
        TFLOAT m_fPeelerLifetime;     // 0x70
        TINT m_iPeelerDamage;         // 0x74
        TFLOAT m_fSpecialCost;        // 0x78
        TINT m_iPeelerRecoil;         // 0x7C
    };

    virtual ~ASamPeelerSuit() {}

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pParams);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual void InitBlockState();
    virtual TBOOL UpdateBlockState(TFLOAT a_fDeltaTime);
    virtual void SetPlayer(APlayer *a_pEntry, TBOOL a_bEndSuit);
    virtual TFLOAT GetTargetRange();
    virtual const TCHAR *GetIconSection();
    virtual const States *GetStates();
    virtual TFLOAT GetTargetMinDot();
    virtual TFLOAT GetTargetAngle();
    virtual TFLOAT GetSpecialRange();
    virtual TFLOAT GetSpecialMinDot();
    virtual TFLOAT GetSpecialAngle();
    virtual const ClimbStates *GetClimbStates();
    virtual TINT Unk103() { return 1; }
    virtual TINT GetSpecialState();
    virtual TFLOAT GetSpecialCost();
    virtual TINT GetFirstAttackState();
    virtual TINT GetNextAttackState(TINT a_iState);
    virtual TINT GetNumFidgets() { return 0; }
    virtual TINT GetFidgetState(TINT a_iIndex) { return -1; }
    virtual TBOOL IsFidgetState(TINT a_iState) { return TFALSE; }
    virtual void UpdateAttack(TFLOAT a_fDeltaTime);
    virtual TBOOL IsSpecialState(TINT a_iState);
    virtual TBOOL IsComboState(TINT a_iState);
    virtual TBOOL CanJumpFromState(TINT a_iState);
    virtual TBOOL CanDoubleJump();
    virtual TBOOL CanAttackFromState(TINT a_iState);
    virtual TBOOL CanChainFromState(TINT a_iState);
    virtual TBOOL CanSwap();
    virtual TBOOL CanSwapFromState(TINT a_iState);

    const Data *GetData() const TSTRIPPED;

    static const States ms_oStates;
    static const ClimbStates ms_oClimbStates;

    ASam *m_pSam; // 0x500: her without it
};

inline const ASamPeelerSuit::Data *ASamPeelerSuit::GetData() const { return (const Data *)GetTypeData(); }

#endif
