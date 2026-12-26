#ifndef GAME_AVORTEXMONSTER_H
#define GAME_AVORTEXMONSTER_H

#include "game/AFXCompositionInstance.h"
#include "game/AVisibleEntity.h"
#include "game/AHealthBar.h"
#include "game/ATriggerUtil.h"
#include "toshi/TString8.h"
#include "toshi/T2GenericDynamicStack.h"

struct AWaypointDataPath;

// The settings of the vortex monster (its type's data).
struct AVortexMonsterData {
    const TCHAR *m_szName;         // 0x0: the type's name, "AVortexMonster"; not read
    const TCHAR *m_szModelName;    // 0x4: not read; the code names the model itself
    TINT m_iMaxLife;               // 0x8: 14, not read: m_iMaxHealth counts
    const TVector4 *m_pHalfSize;   // 0xC
    TFLOAT m_fSubmergeTime;        // 0x10
    TFLOAT m_fMaxSpeed;            // 0x14
    TFLOAT m_fAcceleration;        // 0x18
    // The points of its path, as numbers in a text: by floor, phase and how
    // little health it has left.
    const TCHAR *m_aszFloor1[6];   // 0x1C
    const TCHAR *m_aszFloor2[7];   // 0x34
    const TCHAR *m_aszFloor3[4];   // 0x50: the first three and the seventh
    TFLOAT m_fUnused60;            // 0x60: 0.9
    TINT m_iFistDamage;            // 0x64
    TINT m_iFistRecoil;            // 0x68
    TFLOAT m_fUnused6C;            // 0x6C: 10
    TFLOAT m_fUnused70;            // 0x70: 0.9
    TINT m_iVomitDamage;           // 0x74
    TINT m_iVomitRecoil;           // 0x78
    TFLOAT m_fUnused7C;            // 0x7C: 10
    TFLOAT m_fUnused80;            // 0x80: 1
    TINT m_iBallDamage;            // 0x84
    TINT m_iBallRecoil;            // 0x88
    TFLOAT m_fBallSpeed;           // 0x8C
    TFLOAT m_fBallGravity;         // 0x90: times 9.8
    TFLOAT m_fBallRadius;          // 0x94
    TFLOAT m_fUnused98;            // 0x98: 10
    TFLOAT m_fFistTime;            // 0x9C: how long phase 3 lasts
    TINT m_iUnusedA0;              // 0xA0: 1
    TINT m_iUnusedA4;              // 0xA4: 1
    TFLOAT m_fUnusedA8;            // 0xA8: 0.25
    TINT m_iUnusedAC;              // 0xAC: 14
    TINT m_iUnusedB0;              // 0xB0: 16
    TINT m_iMaxHealth;             // 0xB4
    TFLOAT m_fFistRange;           // 0xB8
    TFLOAT m_fMaxVomitSpeed;       // 0xBC
    TFLOAT m_fVomitRange;          // 0xC0
    TFLOAT m_fVomitWidth;          // 0xC4
    const TCHAR *m_aszFloor3Phase2[3]; // 0xC8
};

// The vortex monster, a boss (0xE00 bytes). It fights on three floors; on the
// first it throws balls that enemies come out of, on the next it also vomits,
// and on the last it hits with its fists. Code in game/AVortexMonster.cpp.
class AVortexMonster : public AVisibleEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    enum {
        NUM_FLOORS = 3,
        NUM_PHASES = 3,
        NUM_HEALTH_STAGES = 3,
        MAX_POINTS = 15,
        MAX_LOOKATS = 20,
        MAX_BALLS = 3
    };

    enum PHASE {
        PHASE_Throw,
        PHASE_Vomit,
        PHASE_Fist
    };

    enum STATE {
        STATE_Move,
        STATE_MoveLeft = 3,
        STATE_MoveRight,
        STATE_Emerge = 7,
        STATE_Submerge,
        STATE_StartThrow,
        STATE_EndThrow,
        STATE_StartVomit,
        STATE_Vomit,
        STATE_EndVomit,
        STATE_StartFist,
        STATE_Fist,
        STATE_Flinch,
        STATE_Submerged = 18,
        STATE_Leave1,
        STATE_Leave2,
        STATE_Death
    };

    typedef T2DynamicStack<TString8> StringStack;

    struct Ball {
        TINT m_iUnused0;
        TINT m_iUnused4;
    };

    AVortexMonster();
    virtual ~AVortexMonster();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pParams);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    // Before GetCollisionObject, as the original writes them out.
    virtual TINT IsTargetable() { return TTRUE; }
    virtual ACollisionObject *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize);
    virtual TVector4 GetBasePosition();
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();

    // A ball landed: an enemy comes out.
    void CreateEnemy(const TVector4 &a_rcPosition);

private:
    // Finds the places it looks at. a_iPath isn't used.
    void FindLookAts(TINT a_iPath);
    TVector4 GetPointPosition(TINT a_iPoint);
    // The point's number in the path, or -1.
    TINT GetPoint(TINT a_iPoint);
    TINT GetNextPoint() TSTRIPPED;
    void UpdateDeath();
    TBOOL IsMoving();
    TBOOL IsStateDone();
    void UpdateThrowPhase(TFLOAT a_fDeltaTime);
    // Turns it to between the places of this point and the next.
    void UpdateLookAt();
    void UpdateVomitPhase(TFLOAT a_fDeltaTime);
    void UpdateFistPhase(TFLOAT a_fDeltaTime);
    // Goes to the point that is closest to a player.
    TINT MoveToPlayer();
    void OnPointReached();
    void OnPathEnd();
    void StartMoving();
    void UpdateMovement(TFLOAT a_fDeltaTime, TBOOL a_bVomiting);
    void ThrowBalls();
    // By how much health is left: 0, 1 or 2.
    TINT GetHealthStage();
    void Unk7F0F1318() __asm__("fn_7F0F1318");
    void HitFists();
    TVector4 GetBallTarget(const TVector4 &a_rcPlayer, TINT a_iBall);
    void HitVomit();
    void Unk7F0F2098() __asm__("fn_7F0F2098");
    // Splits a text at the spaces and commas.
    void SplitString(const TCHAR *a_szText, StringStack &a_rStrings);
    AVortexMonsterData *GetData() const TSTRIPPED;

public:
    ACollisionObject *m_pCollision; // 0x130
    AWaypointDataPath *m_pPath;  // 0x134
    AHealthBar m_oHealthBar;  // 0x138
    TINT m_aiPoints[NUM_FLOORS][NUM_PHASES][NUM_HEALTH_STAGES][MAX_POINTS]; // 0x44C: -1 at the end
    TVector4 m_avLookAts[MAX_LOOKATS]; // 0xAA0: by the path's point; VEC_ZERO for none
    TINT m_iPhase;              // 0xBE0
    TINT m_iFloor;              // 0xBE4
    TFLOAT m_fSpeed;            // 0xBE8
    TFLOAT m_fSubmergeTime;     // 0xBEC
    TFLOAT m_fFistTime;         // 0xBF0
    TINT m_iLastState;          // 0xBF4: before it flinched
    TINT m_iHealth;             // 0xBF8
    TINT m_iMaxHealth;          // 0xBFC
    TINT m_iPoint;              // 0xC00
    TINT m_iThrowNode;          // 0xC04
    TINT m_iVomitNode;          // 0xC08
    TINT m_iLeftHandNode;       // 0xC0C
    TINT m_iRightHandNode;      // 0xC10
    TINT m_iTrailNode;          // 0xC14
    TINT m_iPath;               // 0xC18
    TBOOL m_bVomitNext;         // 0xC1C
    TBOOL m_bActive;            // 0xC20
    AFXCompositionInstance m_oVomitFX; // 0xC30
    AFXCompositionInstance m_oTailFX;  // 0xD00
    TINT m_iNumThrown;          // 0xDD0
    TFLOAT m_afUnusedDD4[3];       // 0xDD4
    Ball m_aBalls[MAX_BALLS];   // 0xDE0
    TFLOAT m_fNoFlinchTime;     // 0xDF8
};

#endif
