#ifndef GAME_AGREATCARAPACEHEAD_H
#define GAME_AGREATCARAPACEHEAD_H

#include "game/ABaseEntity.h"

class AGreatCarapace;

// The great carapace's head (0xA0 bytes): passes its hits on to the boss. Code
// in game/Unk7F0EE004.cpp.
class AGreatCarapaceHead : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AGreatCarapaceHead() __asm__("fn_7F0EE074");
    virtual ~AGreatCarapaceHead();

    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F0EE530");
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0EE29C");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TUnk7F082750 *GetCollisionObject() { return m_pCollision; }
    virtual void SetBBox(TVector4 a_vHalfSize) __asm__("fn_7F0EE484");
    virtual TVector4 GetBasePosition() __asm__("fn_7F0EE668");

    void CreateHead(AGreatCarapace *a_pOwner) __asm__("fn_7F0EE1A0");

private:
    AGreatCarapace *m_pOwner;   // 0x90
    TUnk7F082750 *m_pCollision; // 0x94
};

#endif
