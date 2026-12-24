#ifndef GAME_AINVISIBLEENTITY_H
#define GAME_AINVISIBLEENTITY_H

#include "game/ABaseEntity.h"
#include "game/TUnk7F082750.h"

// An entity without a model (0xA0 bytes): triggers, volumes, hints. It only
// has a box that things collide with. Code in game/AInvisibleEntity.cpp.
class AInvisibleEntity : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AInvisibleEntity();
    virtual ~AInvisibleEntity();

    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual TUnk7F082750 *GetCollisionObject();
    virtual void SetBBox(TVector4 a_vHalfSize);

    TUnk7F082750 *m_pCollision; // 0x90
};

inline TUnk7F082750 *AInvisibleEntity::GetCollisionObject() { return m_pCollision; }

#endif
