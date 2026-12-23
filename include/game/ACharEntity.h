#ifndef GAME_ACHARENTITY_H
#define GAME_ACHARENTITY_H

#include "game/ABaseEntity.h"

class AAIBehaviour;
class AAIHint;
class AAISchedule;
class TUnk7F0BE9A4;

// A character (OpenToshi's; there AVisibleEntity is in between, whose own
// slots and fields aren't named here yet): it has a motor, a path finding, a
// behaviour and a schedule. Code in game/Unk7F0C2A84.cpp.
class ACharEntity : public ABaseEntity {
public:
    static TClass ms_oClass;

    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual const TCHAR *GetModelName() = 0;
    virtual AAISchedule *GetSchedule() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual AAIBehaviour *GetBehaviour() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnk7F0BE9A4 *GetMotor() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0C4A1C() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT Unk7F0C4A28() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F0C4A34() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual TFLOAT GetFleeRange() __asm__("Unk7F0C4A40__11ACharEntity");
    // Runs the states of an AI task (AAISchedule::StartTask).
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void HandleTaskFailed(TINT a_eTask);
    virtual void HandleTaskFinished(TINT a_eTask, TBOOL a_bScheduleDone);
    virtual TINT Unk7F0C4A54() __asm__("Unk7F0C4A54__11ACharEntity");
    virtual TBOOL IsDead() __asm__("Unk7F0C4A5C__11ACharEntity");

    // Being hit: the kind and the direction (made level and normalised).
    void Unk7F0C33F0(TINT a_iUnk, const TVector4 &a_rcDirection) __asm__("fn_7F0C33F0");
    void StartInvalidTask() __asm__("fn_7F0C3D70");
    TVector4 GetEyePosition() __asm__("fn_7F0C4204");

    TUINT8 m_aUnk90[0x90];
    TINT m_iUnk120;                                  // 0x120
    TINT m_iHealth;                                  // 0x124
    TUINT8 m_aUnk128[0x4];
    TINT m_iTurnFlags;                               // 0x12C
    TUINT8 m_aUnk130[0x4];
    TINT m_iUnk134;                                  // 0x134
    TVector4 m_vUnk140 __attribute__((aligned(16))); // 0x140
    TINT m_eCurrentTask;                             // 0x150: -1 for none
    TUINT8 m_aUnk154[0x14];
    TBOOL m_bAttackFailed;                           // 0x168
    AAIHint *m_pHint;                                // 0x16C
};

#endif
