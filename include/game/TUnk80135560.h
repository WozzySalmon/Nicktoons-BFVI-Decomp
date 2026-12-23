#ifndef GAME_TUNK80135560_H
#define GAME_TUNK80135560_H

#include "toshi/T2DList.h"

class ABaseEntity;
class ACharEntity;
class TVector4;
struct TUnk80135554Path;

// The values all enemies share.
struct TUnk80135560Inner {
    TUINT8 m_aUnk00[0x14];
    TINT m_iMaxBehaviourTasks; // 0x14: the size of AEnemyBehaviour's pool
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_afThreatFactors[6]; // 0x20
    TFLOAT m_fFrustrationStep;   // 0x38
    TFLOAT m_fFrustrationMax;    // 0x3C
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fMaxInactiveTime; // 0x58
};

// The enemy manager (like OpenToshi's AEnemyManager).
class TUnk80135560 {
public:
    // An enemy of a squad.
    struct SquadMember : public T2DList<SquadMember>::Node {
        ACharEntity *m_pEnemy; // 0x8
    };

    // a_pEnemy's target or leader changes.
    void Unk7F0D65A8(ABaseEntity *a_pEnemy, ABaseEntity *a_pTarget, TBOOL a_bUnk) __asm__("fn_7F0D65A8");
    void Unk7F0D66EC(ABaseEntity *a_pEnemy, ABaseEntity *a_pLeader) __asm__("fn_7F0D66EC");
    // How many of the squad have this target.
    TINT Unk7F0D6604(ABaseEntity *a_pTarget, TINT a_iSquad) __asm__("fn_7F0D6604");
    // Is this point beside a_pTarget still free?
    TBOOL Unk7F0D6B8C(ABaseEntity *a_pEnemy, ABaseEntity *a_pTarget, const TVector4 &a_rcPoint) __asm__("fn_7F0D6B8C");
    // The enemies of a squad, and how many more it can take.
    T2DList<SquadMember> *Unk7F0D6DAC(TINT a_iSquad) __asm__("fn_7F0D6DAC");
    TINT Unk7F0D6E54(TINT a_iSquad) __asm__("fn_7F0D6E54");
    // Takes an enemy of a squad, and gives it back.
    ABaseEntity *Unk7F0D4CE0(TINT a_iSquad, const TVector4 &a_rcPosition, const TVector4 &a_rcFacing, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3,
                             TINT a_iUnk4, TUnk80135554Path *a_pPath, TINT a_iPathPoint) __asm__("fn_7F0D4CE0");
    // A nearer level of detail.
    void Unk7F0D5FC4(ABaseEntity *a_pEnemy, TINT a_iLOD) __asm__("fn_7F0D5FC4");
    void Unk7F0D508C(ABaseEntity *a_pEnemy) __asm__("fn_7F0D508C");
    // Takes the target for an attack (only one enemy at a time has it), and
    // gives it back.
    TBOOL Unk7F0D6998(ABaseEntity *a_pEnemy, ABaseEntity *a_pTarget) __asm__("fn_7F0D6998");
    void Unk7F0D6A6C(ABaseEntity *a_pEnemy, ABaseEntity *a_pTarget) __asm__("fn_7F0D6A6C");
    void Unk7F0D7094(TINT a_iUnk) __asm__("fn_7F0D7094");
    // Makes a_iCount enemies of a kind.
    void Unk7F0D4864(TINT a_iKind, TINT a_iCount) __asm__("fn_7F0D4864");
    void Unk7F0D54AC(TINT a_iCount) __asm__("fn_7F0D54AC");
    void Unk7F0D674C(TINT a_iCount) __asm__("fn_7F0D674C");
    TUnk80135560() __asm__("fn_7F0D4380");
    virtual ~TUnk80135560();
    virtual void Unk1();
    virtual void Unk2(TFLOAT a_fDelta);

    TUINT8 m_aUnk00[0x320];
    TBOOL m_bCanSearchPoint; // 0x320: one search of a point beside a player each frame
    TUINT8 m_aUnk324[0x2C];
    TUnk80135560Inner *m_pUnk350;
};

extern TUnk80135560 *lbl_80135560 __asm__("lbl_80135560");

#endif
