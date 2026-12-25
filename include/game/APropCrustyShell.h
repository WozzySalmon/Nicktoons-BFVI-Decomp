#ifndef GAME_APROPCRUSTYSHELL_H
#define GAME_APROPCRUSTYSHELL_H

#include "game/AFXCompositionInstance.h"
#include "game/AProp.h"

class ACrustyArmoured;
class APickupableComponent;

// The shell of an ACrustyArmoured (0x250 bytes). It explodes when it is thrown
// off or hit. Code in game/APropCrustyShell.cpp.
class APropCrustyShell : public AProp {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Idle = 0,
        STATE_Uncovered = 1, // the crab it hides was hit
        STATE_Worn = 2,
        STATE_Thrown = 3,
        STATE_Hiding = 4,    // a crab waits under it
        STATE_Targeted = 5,  // a crab is on its way to it
        STATE_Hit = 6,
        STATE_Unk7 = 7,
        STATE_Triggered = 8,
        STATE_Exploding = 9,
        STATE_FadeOut = 10,
        STATE_Free = 11
    };

    APropCrustyShell();
    virtual ~APropCrustyShell();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void SetBBox(TVector4 a_vHalfSize);
    virtual TINT IsInteractable() { return 1; }
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();

    // For the crabs' shells, which are kept for all of them.
    void Initialise(ACrustyArmoured *a_pOwner);
    void SetActive(TBOOL a_bActive, TBOOL a_bHiding);
    void CreateCollision();
    void CreatePickupable();
    void OnHit(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    void Throw(const TVector4 &a_rcVelocity);
    void SetOwner(ACrustyArmoured *a_pOwner);
    void PutOn(ACrustyArmoured *a_pOwner);
    void SetTargeted(TBOOL a_bTargeted);

    TBOOL IsState6Or7() const TSTRIPPED;
    TBOOL IsState8Or9() const TSTRIPPED;

    ACrustyArmoured *m_pOwner;        // 0x140: the crab that wears it, or TNULL
    TINT m_iUnused144;                   // 0x144: not used
    APickupableComponent *m_pPickupable;       // 0x148
    ABaseEntity *m_pHitter;           // 0x14C
    TVector4 m_vVelocity;             // 0x150: while it is thrown
    TFLOAT m_fThrowTime;              // 0x160
    TFLOAT m_fGravity;                // 0x164
    TFLOAT m_fRiseTime;               // 0x168: until it starts to fall
    TFLOAT m_fExplosionRadius;        // 0x16C
    TINT m_iExplosionDamage;          // 0x170
    TINT m_iExplosionRecoil;          // 0x174
    AFXCompositionInstance m_oEffect; // 0x180
};

inline TBOOL APropCrustyShell::IsState6Or7() const { return GetState() == STATE_Hit || GetState() == STATE_Unk7; }
inline TBOOL APropCrustyShell::IsState8Or9() const { return GetState() == STATE_Triggered || GetState() == STATE_Exploding; }

#endif
