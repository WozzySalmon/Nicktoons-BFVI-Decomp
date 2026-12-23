#ifndef GAME_AINVISIBLEENTITY_H
#define GAME_AINVISIBLEENTITY_H

#include "game/ABaseEntity.h"
#include "game/TUnk7F082750.h"

// An entity without a model (0xA0 bytes): triggers, volumes, hints. It only
// has a box that things collide with. Code in game/AInvisibleEntity.cpp.
class AInvisibleEntity : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();

    virtual void Unk7F0C2838(const TVector4 &a_rcPosition) __asm__("fn_7F0C9724");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0C97F4");
    virtual TUnk7F082750 *Unk7F0C2974();
    virtual void Unk7F0C2284(TVector4 a_vHalfSize) __asm__("fn_7F0C9684");

    TUnk7F082750 *m_pCollision; // 0x90
    TUINT8 m_aUnk94[0xc];
};

inline TUnk7F082750 *AInvisibleEntity::Unk7F0C2974() { return m_pCollision; }

#endif
