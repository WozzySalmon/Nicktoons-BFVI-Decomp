#ifndef GAME_ASAVAGECABBAGE_H
#define GAME_ASAVAGECABBAGE_H

#include "game/ABaseEntity.h"
#include "game/AConsoleVar.h"
#include "game/AFXCompositionInstance.h"
#include "game/TUnk7F1648D0.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class APlayerEntity;
class ASavageCabbageLeaves;
class ASavageCabbageTentacle;
class TUnk7F081F48;

// The savage cabbage, a boss (0x5D0 bytes). It has three heads, one after
// the other: the first only has tentacles, the second also spits, and the
// third vomits. Code in game/Unk7F0F23F4.cpp.
class ASavageCabbage : public ABaseEntity {
    TDECLARE_CLASS();

public:
    enum {
        NUM_HEADS = 3,
        NUM_TENTACLES = 3,
        NUM_LEAVES = 3,
        MAX_PLAYERS = 4
    };

    enum STATE {
        STATE_Idle,
        STATE_AmusingIdle,
        STATE_Angry,
        STATE_Flinch,
        STATE_StartGrab = 5,
        STATE_Grab,
        STATE_EndGrab,
        STATE_StartSpit,
        STATE_Spit,
        STATE_EndSpit,
        STATE_StartSpitUp,
        STATE_SpitUp,
        STATE_EndSpitUp,
        STATE_StartVomit,
        STATE_Vomit,
        STATE_EndVomit,
        STATE_Close,     // the leaves close; it swallows who is in them
        STATE_Shake,
        STATE_Munch,
        STATE_SpitOut1,  // the swallowed players come out again
        STATE_SpitOut2,
        STATE_SpitOut3,
        STATE_SpitOut4,
        STATE_NextHead
    };

    // A head's animations.
    enum ANIMATION {
        ANIMATION_Idle,
        ANIMATION_AmusingIdle,
        ANIMATION_Angry,
        ANIMATION_Flinch,
        ANIMATION_Death,
        ANIMATION_Spit,
        ANIMATION_SpitUp,
        ANIMATION_VomitStart,
        ANIMATION_VomitLoop,
        ANIMATION_VomitEnd,
        ANIMATION_VomitFlinch,
        NUM_ANIMATIONS
    };

    struct HeadAnimations {
        TINT m_aiIDs[NUM_ANIMATIONS];
    };

    // How the tentacles attack.
    struct TentacleSettings {
        TFLOAT m_fDelay;             // 0x0
        TFLOAT m_fInterval;          // 0x4
        TFLOAT m_fBurstDelay;        // 0x8
        TFLOAT m_fPredictionLow;     // 0xC
        TFLOAT m_fPredictionHigh;    // 0x10
        TINT m_iSmallCount;          // 0x14
        TFLOAT m_fSmallAttackLength; // 0x18
        TFLOAT m_fLargeAttackLength; // 0x1C
        TINT m_iHitPoints;           // 0x20
        TINT m_iSmallDamage;         // 0x24
        TINT m_iLargeDamage;         // 0x28
        TINT m_iSmallKnockback;      // 0x2C
        TINT m_iLargeKnockback;      // 0x30
    };

    // The balls it spits.
    struct Spit {
        TINT m_iDamage;     // 0x0
        TINT m_iRecoil;     // 0x4
        TFLOAT m_fBindTime; // 0x8
    };

    ASavageCabbage() __asm__("fn_7F0F2464");
    virtual ~ASavageCabbage();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0F3C30");
    virtual void Create() __asm__("fn_7F0F2D20");
    virtual void PostCreate() __asm__("fn_7F0F3430");
    virtual void ProcessParams(AEntityParams *a_pParams) __asm__("fn_7F0F29D8");
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F0F646C");
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0F626C");
    virtual TUnk7F082750 *GetCollisionObject() { return m_pCollision; }
    virtual AEntityStateComponent *GetStateComponent() { return m_pState; }
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F0F5F38");
    virtual void PreRenderUpdate() __asm__("fn_7F0F6680");
    virtual void SetBBox(TVector4 a_vHalfSize) __asm__("Unk7F0F6408__14ASavageCabbageRC8TVector4");
    virtual TVector4 GetBasePosition() __asm__("fn_7F0F65F8");
    virtual TINT Unk7F0C29AC() { return TTRUE; }
    virtual void OnLeaveState(TINT a_iState) __asm__("Unk7F0F5354__14ASavageCabbagei");
    virtual void OnEnterState(TINT a_iState) __asm__("fn_7F0F3E34");

    // A tentacle died: the leaves open further.
    void OpenLeaves() __asm__("Unk7F0F369C__14ASavageCabbage");
    // A ball hit a player: the tentacles take them.
    void Catch(APlayerEntity *a_pPlayer) __asm__("fn_7F0F7298");

private:
    void UpdateTentacles() __asm__("Unk7F0F3538__14ASavageCabbage");
    TINT GetNumDeadTentacles() __asm__("Unk7F0F35A0__14ASavageCabbage");
    // The index of a living tentacle that isn't a_iExcept, or -1.
    TINT GetRandomTentacle(TINT a_iExcept) __asm__("fn_7F0F35D4");
    TBOOL CanGrab() __asm__("fn_7F0F36E8");
    void SelectHead(TINT a_iHead) __asm__("fn_7F0F3804");
    void TurnToPlayer(TFLOAT a_fDeltaTime) __asm__("fn_7F0F3974");
    void UpdateHead1(TFLOAT a_fDeltaTime) __asm__("fn_7F0F5374");
    void UpdateHead2(TFLOAT a_fDeltaTime) __asm__("fn_7F0F56DC");
    void UpdateHead3(TFLOAT a_fDeltaTime) __asm__("fn_7F0F5CC4");
    // Sweeps the vomit from side to side; TTRUE at the end.
    TBOOL UpdateVomit(TFLOAT a_fDeltaTime) __asm__("fn_7F0F6738");
    void CheckVomitHits() __asm__("fn_7F0F6B98");
    // Whether a player is in reach of a tentacle.
    TBOOL CanGrabAfterSpitUp() __asm__("fn_7F0F70A0");
    void Unk7F0F7388() __asm__("Unk7F0F7388__14ASavageCabbage");

    // Hits all entities around it.
    void HitAllAround(TFLOAT a_fRadius) TSTRIPPED;

public:
    TBOOL m_bUnk90;
    TINT m_iStage;                  // 0x94: the head it fights with
    TINT m_iHead;                   // 0x98: the head that is shown
    TINT m_iUnk9C;
    TBOOL m_bAllDead;               // 0xA0: the players, in the last frame
    TFLOAT m_fWaitTime;             // 0xA4
    APlayerEntity *m_pCaught;       // 0xA8
    AEntityModelComponent *m_pRoots;             // 0xAC
    AEntityModelComponent *m_apHeads[NUM_HEADS]; // 0xB0
    TUnk7F1648D0 m_oHeadFX1;        // 0xBC
    TUnk7F1648D0 m_oHeadFX2;        // 0x13C
    TUnk7F1648D0 m_oHeadFX3;        // 0x1BC
    HeadAnimations m_aAnimations[NUM_HEADS]; // 0x23C
    TUnk7F082750 *m_pCollision;     // 0x2C0
    TUnk7F081F48 *m_apMeshes[NUM_HEADS]; // 0x2C4
    TINT m_iHits;                   // 0x2D0: the damage this head has taken
    TFLOAT m_fTurnSpeed;            // 0x2D4
    ASavageCabbageLeaves *m_apLeaves[NUM_LEAVES];          // 0x2D8
    ASavageCabbageTentacle *m_apTentacles[NUM_TENTACLES];  // 0x2E4
    TINT m_aiTentacleNodes[NUM_TENTACLES];                 // 0x2F0
    AEntityStateComponent *m_pState; // 0x2FC
    TFLOAT m_fNoTentacleTime;       // 0x300
    TINT m_iNumSpits;               // 0x304
    TINT m_iNumSpitUps;             // 0x308
    TINT m_iVomitStep;              // 0x30C
    TBOOL m_bVomitRight;            // 0x310
    TVector4 m_vVomitStart;         // 0x320
    TVector4 m_vVomitTarget;        // 0x330
    AFXCompositionInstance m_oVomitFX; // 0x340
    APlayerEntity *m_apSwallowed[MAX_PLAYERS]; // 0x410
    TBOOL m_bUnk420;                // 0x420: hits don't count
    TFLOAT m_fNoHitTime;            // 0x424
    // From here on: the level's settings.
    TINT m_aiHitPoints[NUM_HEADS];  // 0x428
    TFLOAT m_fResetTime;            // 0x434
    TentacleSettings m_oTentacle;   // 0x438
    TFLOAT m_fShakePenetrate;       // 0x46C
    TFLOAT m_fShakeSmall;           // 0x470
    TFLOAT m_fShakeLarge;           // 0x474
    Spit m_oSpit;                   // 0x478
    TFLOAT m_fVomitArc;             // 0x484
    TFLOAT m_fVomitRange;           // 0x488
    TFLOAT m_fVomitHeight;          // 0x48C
    TINT m_iVomitDamage;            // 0x490
    TINT m_iVomitKnockback;         // 0x494
    TINT m_iSpitNode;               // 0x498
    TINT m_iVomitNode;              // 0x49C
    TFLOAT m_fVomitTurnSpeed;       // 0x4A0
    TINT m_iUnk4A4;
    TFLOAT m_fSpitRadius;           // 0x4A8
    TINT m_iSpitUpCount;            // 0x4AC
    TINT m_iSpitForwardCount;       // 0x4B0
    TFLOAT m_fChewSpitTime;         // 0x4B4
    TFLOAT m_fChewSpitXZSpeed;      // 0x4B8
    TFLOAT m_fChewSpitYSpeed;       // 0x4BC
    TFLOAT m_fChewSpitDecel;        // 0x4C0
    AConsoleVar m_cvSpitVelocity;   // 0x4C4
    AConsoleVar m_cvSpitDrop;       // 0x4D0
    AConsoleVar m_cvSpitMass;       // 0x4DC
    AConsoleVar m_cvSpitAir;        // 0x4E8
    AConsoleVar m_cvSpitUpVelocity; // 0x4F4
    AConsoleVar m_cvSpitUpDrop;     // 0x500
    AConsoleVar m_cvSpitUpMass;     // 0x50C
    AConsoleVar m_cvSpitUpAir;      // 0x518
    AConsoleVar m_cvShowSpit;       // 0x524
    AConsoleVar m_cvVomitShow;      // 0x530
    AConsoleVar m_cvVomitArc;       // 0x53C
    AConsoleVar m_cvVomitRadius;    // 0x548
    AConsoleVar m_cvVomitHeight;    // 0x554
    AConsoleVar m_cvVomitDamage;    // 0x560
    AConsoleVar m_cvVomitKnockback; // 0x56C
    AConsoleVar m_cvChewTime;       // 0x578
    AConsoleVar m_cvChewXZSpeed;    // 0x584
    AConsoleVar m_cvChewYSpeed;     // 0x590
    AConsoleVar m_cvChewDecel;      // 0x59C
    AConsoleVar m_cvVomitRange;     // 0x5A8
    TBOOL m_bVomitTwoPlayers;       // 0x5B4
    TVector4 m_vVomitTarget2;       // 0x5C0
};

#endif
