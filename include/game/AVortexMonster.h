#ifndef GAME_AVORTEXMONSTER_H
#define GAME_AVORTEXMONSTER_H

#include "game/AFXCompositionInstance.h"
#include "game/AVisibleEntity.h"
#include "game/TUnk7F076038.h"
#include "game/TUnk7F0CB7D4.h"
#include "toshi/TString8.h"
#include "toshi/TUnk7F173460.h"

struct TUnk80135554Path;

// The settings of the vortex monster (its type's data).
struct AVortexMonsterData {
    TUINT8 m_aUnk00[0xC];
    const TVector4 *m_pHalfSize;   // 0xC
    TFLOAT m_fSubmergeTime;        // 0x10
    TFLOAT m_fMaxSpeed;            // 0x14
    TFLOAT m_fAcceleration;        // 0x18
    // The points of its path, as numbers in a text: by floor, phase and how
    // little health it has left.
    const TCHAR *m_aszFloor1[6];   // 0x1C
    const TCHAR *m_aszFloor2[7];   // 0x34
    const TCHAR *m_aszFloor3[4];   // 0x50: the first three and the seventh
    TUINT8 m_aUnk60[0x4];
    TINT m_iFistDamage;            // 0x64
    TINT m_iFistRecoil;            // 0x68
    TUINT8 m_aUnk6C[0x8];
    TINT m_iVomitDamage;           // 0x74
    TINT m_iVomitRecoil;           // 0x78
    TUINT8 m_aUnk7C[0x8];
    TINT m_iBallDamage;            // 0x84
    TINT m_iBallRecoil;            // 0x88
    TFLOAT m_fBallSpeed;           // 0x8C
    TFLOAT m_fBallGravity;         // 0x90: times 9.8
    TFLOAT m_fBallRadius;          // 0x94
    TUINT8 m_aUnk98[0x4];
    TFLOAT m_fFistTime;            // 0x9C: how long phase 3 lasts
    TUINT8 m_aUnkA0[0x14];
    TINT m_iMaxHealth;             // 0xB4
    TFLOAT m_fFistRange;           // 0xB8
    TFLOAT m_fMaxVomitSpeed;       // 0xBC
    TFLOAT m_fVomitRange;          // 0xC0
    TFLOAT m_fVomitWidth;          // 0xC4
    const TCHAR *m_aszFloor3Phase2[3]; // 0xC8
};

// The vortex monster, a boss (0xE00 bytes). It fights on three floors; on the
// first it throws balls that enemies come out of, on the next it also vomits,
// and on the last it hits with its fists. Code in game/Unk7F0EE7E8.cpp.
class AVortexMonster : public AVisibleEntity, public TUnk7F0CB7D4 {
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

    typedef TUnk7F173460Stack<TString8> StringStack;

    struct Ball {
        TINT m_iUnk0;
        TINT m_iUnk4;
    };

    AVortexMonster() __asm__("fn_7F0EE858");
    virtual ~AVortexMonster();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0EF8C0");
    virtual void Create() __asm__("fn_7F0EEB08");
    virtual void PostCreate() __asm__("fn_7F0EF350");
    virtual void ProcessParams(AEntityParams *a_pParams) __asm__("fn_7F0EEC3C");
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F0F13C0");
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0F14E4");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F0EF748");
    // Before GetCollisionObject, as the original writes them out.
    virtual TINT Unk7F0C29AC() { return TTRUE; }
    virtual TUnk7F082750 *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize) __asm__("fn_7F0F131C");
    virtual TVector4 GetBasePosition() __asm__("fn_7F0F145C");
    virtual void OnEnterState(TINT a_iState) __asm__("fn_7F0F0940");
    virtual const TCHAR *GetModelName();

    // A ball landed: an enemy comes out.
    void CreateEnemy(const TVector4 &a_rcPosition) __asm__("fn_7F0F1120");

private:
    // Finds the places it looks at. a_iPath isn't used.
    void FindLookAts(TINT a_iPath) __asm__("fn_7F0EF4D0");
    TVector4 GetPointPosition(TINT a_iPoint) __asm__("fn_7F0EF624");
    // The point's number in the path, or -1.
    TINT GetPoint(TINT a_iPoint) __asm__("fn_7F0EF6D8");
    TINT GetNextPoint() TSTRIPPED;
    void UpdateDeath() __asm__("fn_7F0EFA9C");
    TBOOL IsMoving() __asm__("fn_7F0EFB98");
    TBOOL IsStateDone() __asm__("fn_7F0EFBC0");
    void UpdateThrowPhase(TFLOAT a_fDeltaTime) __asm__("fn_7F0EFC2C");
    // Turns it to between the places of this point and the next.
    void UpdateLookAt() __asm__("fn_7F0EFD94");
    void UpdateVomitPhase(TFLOAT a_fDeltaTime) __asm__("fn_7F0F0018");
    void UpdateFistPhase(TFLOAT a_fDeltaTime) __asm__("fn_7F0F0204");
    // Goes to the point that is closest to a player.
    TINT MoveToPlayer() __asm__("fn_7F0F03A0");
    void OnPointReached() __asm__("fn_7F0F05C0");
    void OnPathEnd() __asm__("fn_7F0F06FC");
    void StartMoving() __asm__("fn_7F0F0848");
    void UpdateMovement(TFLOAT a_fDeltaTime, TBOOL a_bVomiting) __asm__("fn_7F0F0B80");
    void ThrowBalls() __asm__("fn_7F0F0D70");
    // By how much health is left: 0, 1 or 2.
    TINT GetHealthStage() __asm__("fn_7F0F1290");
    void Unk7F0F1318() __asm__("fn_7F0F1318");
    void HitFists() __asm__("fn_7F0F1678");
    TVector4 GetBallTarget(const TVector4 &a_rcPlayer, TINT a_iBall) __asm__("fn_7F0F1A28");
    void HitVomit() __asm__("fn_7F0F1BE8");
    void Unk7F0F2098() __asm__("fn_7F0F2098");
    // Splits a text at the spaces and commas.
    void SplitString(const TCHAR *a_szText, StringStack &a_rStrings) __asm__("fn_7F0F209C");
    AVortexMonsterData *GetData() const TSTRIPPED;

public:
    TUnk7F082750 *m_pCollision; // 0x130
    TUnk80135554Path *m_pPath;  // 0x134
    TUnk7F076038 m_oHealthBar;  // 0x138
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
    TFLOAT m_afUnkDD4[3];       // 0xDD4
    Ball m_aBalls[MAX_BALLS];   // 0xDE0
    TFLOAT m_fNoFlinchTime;     // 0xDF8
};

#endif
