#ifndef GAME_APROPQUICKSAND_H
#define GAME_APROPQUICKSAND_H

#include "game/AInvisibleEntity.h"
#include "game/ATriggerUtil.h"

// Swallows players and sand or rock monsters. Code in game/Unk7F1266BC.cpp.
class APropQuicksand : public AInvisibleEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    APropQuicksand();
    virtual ~APropQuicksand();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PostCreate();
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT Unk7F1268FC(AInvisibleEntity *a_pEntity, TFLOAT a_fScale);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TBOOL m_bSolid;       // 0xB0
    TFLOAT m_fSolidTime;  // 0xB4
    TFLOAT m_fTimeLeft;   // 0xB8
};

#endif
