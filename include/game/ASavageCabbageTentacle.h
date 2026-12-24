#ifndef GAME_ASAVAGECABBAGETENTACLE_H
#define GAME_ASAVAGECABBAGETENTACLE_H

#include "game/ABaseEntity.h"
#include "game/TUnk7F1648D0.h"

class ASavageCabbage;
class AModelInstance;
class TUnk7F10E30CEntry;

// One of the three tentacles at the roots of the savage cabbage (0x2E0
// bytes). It attacks a player from below: first with up to six small tips
// one after the other, then with a large one. Code in
// game/Unk7F0F8280.cpp.
class ASavageCabbageTentacle : public ABaseEntity {
    TDECLARE_CLASS();

public:
    enum {
        MAX_SMALL_TIPS = 6
    };

    // Each has an animation.
    enum STATE {
        STATE_Idle,
        STATE_StartAttack,
        STATE_Attack,
        STATE_EndAttack,
        STATE_Dead,
        STATE_Recover,
        NUM_STATES
    };

    // The parts of an attack.
    enum STEP {
        STEP_None,
        STEP_Delay,
        STEP_Burst,     // a shadow shows where the next tip comes out
        STEP_Interval,
        STEP_LargeTip
    };

    enum TIP {
        TIP_StartAttack,
        TIP_Attack,
        TIP_EndAttack,
        TIP_Death,
        TIP_Recover,
        TIP_Flinch,
        NUM_TIP_STATES
    };

    ASavageCabbageTentacle(ASavageCabbage *a_pOwner = TNULL);
    virtual ~ASavageCabbageTentacle();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetVisible(TBOOL a_bVisible) __asm__("Unk7F0F90C0__22ASavageCabbageTentacleb");
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void PreRenderUpdate();
    virtual ACollisionObject *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize);
    virtual TVector4 GetBasePosition();
    virtual TINT IsTargetable() { return m_iLargeTipState == TIP_Attack; }
    virtual void OnLeaveState(TINT a_iState) __asm__("Unk7F0F94F8__22ASavageCabbageTentacle");
    virtual void OnEnterState(TINT a_iState);
    // Makes it, with a number of small tips.
    virtual void CreateTentacle(TINT a_iNumSmallTips);

    // Moves it with the cabbage's roots.
    void SetTransform(const TMatrix44 &a_rcMatrix) __asm__("Unk7F0F91A8__22ASavageCabbageTentacle");
    // Attacks a player after a_fDelay.
    void Attack(TUnk7F10E30CEntry *a_pTarget, TFLOAT a_fDelay) __asm__("Unk7F0F92D8__22ASavageCabbageTentaclePvf");
    // Grows back.
    void Recover();
    TBOOL IsAttacking() const __asm__("Unk7F0FB8D0__C22ASavageCabbageTentacle");

private:
    void UpdateState(TFLOAT a_fDeltaTime);
    // Where the player will be.
    TVector4 PredictTarget(TFLOAT a_fDeltaTime);
    void StartSmallTip();
    void StartLargeTip();
    void UpdateSmallTips(TFLOAT a_fDeltaTime);
    void UpdateLargeTip(TFLOAT a_fDeltaTime);
    void CheckSmallTipHits(TINT a_iTip);
    void CheckLargeTipHits();
    TBOOL IsLargeTipTouched();
    void PlaceLargeShadow(const TVector4 &a_rcPosition);
    void PlaceSmallShadow(TINT a_iTip, const TVector4 &a_rcPosition);
    TINT GetFreeSmallTip() const __asm__("Unk7F0FB878__C22ASavageCabbageTentacle");

public:
    ASavageCabbage *m_pOwner;           // 0x90
    AEntityModelComponent *m_pModel;    // 0x94
    TINT m_aiAnimations[NUM_STATES];    // 0x98
    TUnk7F1648D0 m_oFX;                 // 0xB0
    AEntityModelComponent *m_pLargeTip; // 0x130
    ACollisionObject *m_pCollision;         // 0x134: the large tip's
    TINT m_aiLargeTipAnimations[NUM_TIP_STATES]; // 0x138
    TBOOL m_bLargeTip;                  // 0x150: it is out
    TFLOAT m_fLargeTipTime;             // 0x154: of its animation
    TFLOAT m_fLargeTipAttackTime;       // 0x158
    TINT m_iLargeTipState;              // 0x15C
    TINT m_iHits;                       // 0x160: the damage it has taken
    AModelInstance *m_pLargeShadow;     // 0x164
    TUnk7F1648D0 m_oLargeTipFX;         // 0x168
    TINT m_iNumSmallTips;               // 0x1E8
    AEntityModelComponent *m_apSmallTips[MAX_SMALL_TIPS]; // 0x1EC
    TINT m_aiSmallTipAnimations[NUM_TIP_STATES];          // 0x204: no flinch
    TBOOL m_abSmallTips[MAX_SMALL_TIPS];         // 0x21C: they are out
    TFLOAT m_afSmallTipTimes[MAX_SMALL_TIPS];    // 0x234
    TINT m_aiSmallTipStates[MAX_SMALL_TIPS];     // 0x24C
    ACollisionObject *m_pSmallCollision;             // 0x264
    AModelInstance *m_apSmallShadows[MAX_SMALL_TIPS]; // 0x268
    TVector4 m_vAttackPosition;                  // 0x280
    TINT m_iSmallTip;                            // 0x290: the next one
    TUnk7F1648D0 *m_apSmallTipFX[MAX_SMALL_TIPS]; // 0x294
    TUnk7F10E30CEntry *m_pTarget;                // 0x2AC
    TVector4 m_vLastTarget;                      // 0x2B0: where it was in the last frame
    TINT m_iStep;                                // 0x2C0
    TFLOAT m_fStepTime;                          // 0x2C4
    TINT m_iNumSmallAttacks;                     // 0x2C8
    TFLOAT m_fAttackDelay;                       // 0x2CC
    TFLOAT m_fAnimationOffset;                   // 0x2D0: so that they don't move together
    TINT m_iUnk2D4;
    TFLOAT m_fShrinkTime;                        // 0x2D8
};

#endif
