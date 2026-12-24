#ifndef GAME_AGREATCARAPACEHEAD_H
#define GAME_AGREATCARAPACEHEAD_H

#include "game/ABaseEntity.h"

class AGreatCarapace;

// The great carapace's head (0xA0 bytes): passes its hits on to the boss. Code
// in game/AGreatCarapaceHead.cpp.
class AGreatCarapaceHead : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AGreatCarapaceHead();
    virtual ~AGreatCarapaceHead();

    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual ACollisionObject *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize);
    virtual TVector4 GetBasePosition();

    void CreateHead(AGreatCarapace *a_pOwner);

private:
    AGreatCarapace *m_pOwner;   // 0x90
    ACollisionObject *m_pCollision; // 0x94
};

#endif
