#ifndef GAME_APARROT_H
#define GAME_APARROT_H

#include "game/AProp.h"
#include "toshi/TVector4.h"

// A parrot that flies away when it is hit and loses its feathers (0x170
// bytes). Code in game/AParrot.cpp.
class AParrot : public AProp {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Wait,
        STATE_Hit,
        STATE_Fly
    };

    enum {
        NUM_FEATHERS = 5 // the last one is golden
    };

    // The data of its type (ABaseEntity::GetTypeData).
    struct Data {
        const TCHAR *m_szName; // 0x0: the type's name, like "AParrot"; not read
        TFLOAT m_fFeatherTime; // 0x4: between two feathers,
        TFLOAT m_fGoldenTime;  // 0x8: and after the golden one
        TFLOAT m_fSpeed;       // 0xC
    };

    AParrot();
    virtual ~AParrot();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);

    void UpdateFeathers(TFLOAT a_fDeltaTime);
    TFLOAT GetSpeed();
    void DropFeather(TBOOL a_bGolden);

    const Data *GetData() const TSTRIPPED;

    TINT m_iNumFeathers;  // 0x140: that it has lost
    TFLOAT m_fTime;       // 0x144: until the next one
    TVector4 m_vDirection; // 0x150
    TINT m_iState;        // 0x160
    TINT m_iHitAnimation; // 0x164
    TINT m_iFlyAnimation; // 0x168
    TBOOL m_bHit;         // 0x16C
};

inline const AParrot::Data *AParrot::GetData() const { return (const Data *)GetTypeData(); }

#endif
