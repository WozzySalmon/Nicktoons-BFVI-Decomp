#ifndef GAME_APICKUPPARROTFEATHER_H
#define GAME_APICKUPPARROTFEATHER_H

#include "game/APickupSolid.h"

// The type's data (APickup::GetTypeData) of both feathers.
struct TParrotFeatherData {
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TINT m_iUnk10;
    TFLOAT m_fLifeTime; // 0x14: how long a feather that landed stays
};

// A feather that sways down to the ground.
class APickupParrotFeather : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupParrotFeather();
    APickupParrotFeather(TINT a_iKind);

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F13C7E8();
    virtual void Unk7F13AD5C(TFLOAT a_fDeltaTime);
    virtual void SetOrigin(const TVector4 &a_rcOrigin) { m_vOrigin = a_rcOrigin; }
    virtual TINT Unk7F13CAF8() { return ((TParrotFeatherData *)GetTypeData())->m_iUnk08; }
    virtual TINT Unk7F13B5C4() { return ((TParrotFeatherData *)GetTypeData())->m_iUnk04; }
    virtual TFLOAT Unk7F13CB00() { return ((TParrotFeatherData *)GetTypeData())->m_fUnk0C; }
    virtual TINT Unk7F13CB0C() { return ((TParrotFeatherData *)GetTypeData())->m_iUnk10; }
    virtual TFLOAT GetLifeTime() { return ((TParrotFeatherData *)GetTypeData())->m_fLifeTime; }

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fUnk140;       // 0x140
    TUINT8 m_aUnk144[0xC];
    TVector4 m_vOrigin;     // 0x150: where it fell from
    TFLOAT m_fSwayX;        // 0x160
    TFLOAT m_fSwayZ;        // 0x164
    TFLOAT m_fSwayTime;     // 0x168: from 0 to 1 and back
    TBOOL m_bSwayBack;      // 0x16C
    TFLOAT m_fSwaySpeed;    // 0x170
    TFLOAT m_fTimeLeft;     // 0x174
    TUINT8 m_aUnk178[0x8];
};

#endif
