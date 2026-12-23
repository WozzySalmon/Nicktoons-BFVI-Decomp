#ifndef GAME_APROPQUICKSAND_H
#define GAME_APROPQUICKSAND_H

#include "game/AInvisibleEntity.h"
#include "game/TUnk7F0CB7D4.h"

// Swallows players and sand or rock monsters. Code in game/Unk7F1266BC.cpp.
class APropQuicksand : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    APropQuicksand();
    virtual ~APropQuicksand();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F4();
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT Unk7F1268FC(AInvisibleEntity *a_pEntity, TFLOAT a_fScale);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TBOOL m_bSolid;       // 0xB0
    TFLOAT m_fSolidTime;  // 0xB4
    TFLOAT m_fTimeLeft;   // 0xB8
};

#endif
