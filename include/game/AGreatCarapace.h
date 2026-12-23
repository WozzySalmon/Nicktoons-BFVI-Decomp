#ifndef GAME_AGREATCARAPACE_H
#define GAME_AGREATCARAPACE_H

#include "game/AAttackMessage.h"
#include "game/AConsoleVar.h"
#include "game/AFXCompositionInstance.h"
#include "game/AVisibleEntity.h"
#include "game/TUnk7F0CB7D4.h"

class AGreatCarapaceBack;
class AGreatCarapaceHead;
class APlayerEntity;
class APropCatapult;

// The great carapace, a boss (0x1A80 bytes): a crab that is driven back into
// the water with catapults, while parts of its shell break off. Code in
// game/Unk7F0E8FF4.cpp.
class AGreatCarapace : public AVisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    enum {
        NUM_CATAPULTS = 3,
        NUM_ATTACK_POSITIONS = 5,
        NUM_POSITIONS = 4,
        NUM_BREAKS = 3,
        MAX_BOUND = 7
    };

    enum STATE {
        STATE_Idle,
        STATE_StartAttack,
        STATE_EndAttack,
        STATE_Recover,
        STATE_Attack1,             // to 8: hits one of the attack positions
        STATE_AttackAgain1 = 9,    // to 13: the same one again
        STATE_BreakCatapult = 14,  // after the first break
        STATE_Break2,
        STATE_Break3,
        STATE_StepBack,
        STATE_FallIntoWater,
        STATE_LeaveWater,
        STATE_Death,
        STATE_StepForward,
        STATE_StepForwardFar,
        STATE_Flinch1,             // to 25
        STATE_StartSandBlast = 26,
        STATE_SandBlast1,          // this and the next three cover a catapult
        STATE_SandBlast2,
        STATE_SandBlast3,
        STATE_SandBlast4,
        STATE_EndSandBlast
    };

    // Where it stands.
    enum POSITION {
        POSITION_Close,
        POSITION_Medium,
        POSITION_Far,
        POSITION_Water
    };

    // A player that the sand holds (0x280 bytes).
    struct Bound {
        Bound() : m_pPlayer(TNULL), m_fTime(-1.0f), m_fStruggleTime(-1.0f) {}
        ~Bound()
        {
            if (m_pPlayer)
                m_pPlayer = TNULL;
        }

        APlayerEntity *m_pPlayer;            // 0x0
        TFLOAT m_fTime;                      // 0x4: until it is free
        TFLOAT m_fStruggleTime;              // 0x8: until it can struggle again
        AFXCompositionInstance m_oPileFX;     // 0x10
        AFXCompositionInstance m_oStruggleFX; // 0xE0
        AFXCompositionInstance m_oFreeFX;     // 0x1B0
    };

    AGreatCarapace() __asm__("fn_7F0E9064");
    virtual ~AGreatCarapace();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0E9C58");
    virtual void Create() __asm__("fn_7F0E98C0");
    virtual void PostCreate() __asm__("fn_7F0E9AE0");
    virtual void ProcessParams(AEntityParams *a_pParams) __asm__("fn_7F0E9498");
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F0EBFDC");
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0EBDA4");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
        __asm__("Unk7F0EB68C__14AGreatCarapacePvP15AEntityIOPacket");
    virtual TUnk7F082750 *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize) __asm__("fn_7F0EBF38");
    virtual TVector4 GetBasePosition() __asm__("fn_7F0EC114");
    virtual void OnLeaveState(TINT a_iState) __asm__("Unk7F0EA6F0__14AGreatCarapace");
    virtual void OnEnterState(TINT a_iState) __asm__("fn_7F0EA158");
    virtual const TCHAR *GetModelName();

    // A catapult hit a part of the shell, or the head.
    void OnPartHit(ABaseEntity *a_pCatapult, TINT a_iPart) __asm__("fn_7F0EB6F0");
    void OnHeadHit(ABaseEntity *a_pCatapult) __asm__("fn_7F0EBBA8");

private:
    void CreateParts(const TCHAR *a_szDebris) __asm__("fn_7F0E9E20");
    // Moves the parts to their bones.
    void UpdateParts() __asm__("fn_7F0E9FD4");
    void UpdateState(TFLOAT a_fDeltaTime) __asm__("fn_7F0EA6F4");
    // Attacks where the player is.
    void ChooseAttack() __asm__("fn_7F0EB2DC");
    // Hits what is around the attack position.
    void HitAttackPosition() __asm__("fn_7F0EB420");
    // Starts the fight again.
    void Reset() __asm__("fn_7F0EC19C");
    TBOOL HasBound() __asm__("Unk7F0EC328__14AGreatCarapace");
    TBOOL IsPlayingFX() __asm__("Unk7F0EC364__14AGreatCarapace");
    void UpdateBound(TFLOAT a_fDeltaTime) __asm__("fn_7F0EC3AC");
    void Release(Bound *a_pBound) __asm__("Unk7F0EC67C__14AGreatCarapacePQ214AGreatCarapace6TStage");
    Bound *GetFreeBound() __asm__("Unk7F0EC6D0__14AGreatCarapace");
    TBOOL IsBound(ABaseEntity *a_pEntity) __asm__("Unk7F0EC700__14AGreatCarapacei");
    // Binds or hits what the sand blast reaches.
    void HitSandBlast() __asm__("fn_7F0EC730");
    void Unk7F0ECC64() __asm__("Unk7F0ECC64__14AGreatCarapace");
    void Bind(APlayerEntity *a_pPlayer) TSTRIPPED;

public:
    TINT m_iPosition;       // 0x130
    TBOOL m_bActive;        // 0x134
    TINT m_iNumBreaks;      // 0x138: how many parts have broken off
    TINT m_iPartHits;       // 0x13C
    TINT m_iNumAttacks;     // 0x140: until it recovers
    TBOOL m_bBreakShown1;   // 0x144
    TBOOL m_bBreakShown2;   // 0x148
    TBOOL m_bBreakShown3;   // 0x14C
    TINT m_iPlayer;         // 0x150: the player who hit it last, or -1
    TINT m_iAttackPosition; // 0x154
    TBOOL m_bHasHit;        // 0x158: in this state
    TFLOAT m_fMoveTime;     // 0x15C
    TFLOAT m_fMoveLength;   // 0x160
    TVector4 m_vMoveStart;  // 0x170
    TINT m_iCarapaceNode;   // 0x180
    TINT m_iLeftShoulderNode;  // 0x184
    TINT m_iRightShoulderNode; // 0x188
    TINT m_iHeadNode;       // 0x18C
    TINT m_iSandBlastNode;  // 0x190
    TUnk7F082750 *m_pCollision;          // 0x194
    AGreatCarapaceHead *m_pHead;         // 0x198
    AGreatCarapaceBack *m_pCarapace;     // 0x19C
    AGreatCarapaceBack *m_pLeftShoulder; // 0x1A0
    AGreatCarapaceBack *m_pRightShoulder; // 0x1A4
    APropCatapult *m_apCatapults[NUM_CATAPULTS]; // 0x1A8
    TBOOL m_bUnk1B4;        // 0x1B4: A1L5-006 has happened
    TINT m_iFlinches;       // 0x1B8
    TFLOAT m_fFlinchTime;   // 0x1BC: then m_iFlinches starts again
    TINT m_iNextState;      // 0x1C0: after the flinch, or -1
    TFLOAT m_fSandTime;     // 0x1C4: until the catapults are free
    AFXCompositionInstance m_aSandPileFX[NUM_CATAPULTS];   // 0x1D0
    AFXCompositionInstance m_aSandDebrisFX[NUM_CATAPULTS]; // 0x440
    Bound m_aBound[MAX_BOUND];     // 0x6B0
    AAttackMessage m_oBindMessage;    // 0x1830
    AAttackMessage m_oReleaseMessage; // 0x1880
    // From here on: the level's settings.
    TINT m_aiBreakHits[NUM_BREAKS];      // 0x18D0
    TINT m_aiNumAttacks[NUM_BREAKS + 1]; // 0x18DC
    TINT m_iRecoil;                      // 0x18EC
    TINT m_iDamage;                      // 0x18F0
    TFLOAT m_aafIdleTimes[3][4];         // 0x18F4: by position and breaks
    TFLOAT m_afKnockbackRanges[NUM_ATTACK_POSITIONS]; // 0x1924
    TINT m_iMaxFlinches;                 // 0x1938
    TFLOAT m_fFlinchTimeout;             // 0x193C
    TFLOAT m_fCatapultSandTimer;         // 0x1940
    TFLOAT m_fSandBindLength;            // 0x1944
    TFLOAT m_fSandBindReduction;         // 0x1948
    TFLOAT m_fSandStruggleInterval;      // 0x194C
    TFLOAT m_fSandBlastRange;            // 0x1950
    TFLOAT m_fSandBlastArc;              // 0x1954
    AConsoleVar m_cvShowRanges;          // 0x1958
    AConsoleVar m_cvShowSandBlast;       // 0x1964
    TVector4 m_avPositions[NUM_POSITIONS]; // 0x1970
    AFXCompositionInstance m_oBreakFX;   // 0x19B0
};

#endif
