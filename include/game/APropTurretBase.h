#ifndef GAME_APROPTURRETBASE_H
#define GAME_APROPTURRETBASE_H

#include "game/AVisibleEntity.h"

// What a turret stands on (0x140 bytes). Code in game/Unk7F12C39C.cpp.
class APropTurretBase : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    APropTurretBase() TSTRIPPED;
    APropTurretBase(const TCHAR *a_szModelName);
    virtual ~APropTurretBase() {}
    virtual const TCHAR *GetModelName() { return m_szModelName; }

    TVector4 &GetTurretPosition() __asm__("fn_7F12C4C4");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    const TCHAR *m_szModelName;  // 0x120
    TVector4 m_vTurretPosition;  // 0x130: where the turret's node is, once asked for
};

inline APropTurretBase::APropTurretBase() {}

#endif
