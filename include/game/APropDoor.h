#ifndef GAME_APROPDOOR_H
#define GAME_APROPDOOR_H

#include "game/AProp.h"

struct AEntityIOPacket;

// A door (0x150 bytes). Code in game/Unk7F120160.cpp.
class APropDoor : public AProp {
    TDECLARE_CLASS();

public:
    // m_eState
    enum {
        State_Opening = 0,
        State_Open = 1,
        State_Closing = 2,
        State_Closed = 3
    };

    APropDoor();
    virtual ~APropDoor();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    void Unk7F1203C4();
    void Open();
    void Close();

    TINT m_iAnimOpen;   // 0x140
    TINT m_iAnimClose;  // 0x144
    TBOOL m_bStartOpen; // 0x148
    TINT m_eState;      // 0x14C

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
