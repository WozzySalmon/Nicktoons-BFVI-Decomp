#ifndef GAME_AINVISIBLEENTITY_H
#define GAME_AINVISIBLEENTITY_H

#include "game/ABaseEntity.h"
#include "game/ACollisionObject.h"

// An entity without a model (0xA0 bytes): triggers, volumes, hints. It only
// has a box that things collide with. Code in game/AInvisibleEntity.cpp.
class AInvisibleEntity : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AInvisibleEntity();
    virtual ~AInvisibleEntity();

    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual ACollisionObject *GetCollisionObject();
    virtual void SetBBox(TVector4 a_vHalfSize);

    ACollisionObject *m_pCollision; // 0x90
};

inline ACollisionObject *AInvisibleEntity::GetCollisionObject() { return m_pCollision; }

#endif
