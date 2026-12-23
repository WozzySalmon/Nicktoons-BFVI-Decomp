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

    // Being hit: the kind and the direction (made level and normalised).
    void Unk7F0C33F0(TINT a_iUnk, const TVector4 &a_rcDirection) __asm__("fn_7F0C33F0");

    TUINT8 m_aUnk90[0x90];
    TINT m_iUnk120;                                  // 0x120
    TINT m_iUnk124;                                  // 0x124
    TUINT8 m_aUnk128[0xC];
    TINT m_iUnk134;                                  // 0x134
    TVector4 m_vUnk140 __attribute__((aligned(16))); // 0x140
    TUINT8 m_aUnk150[0x1C];
    AAIHint *m_pHint;                                // 0x16C
};

#endif
