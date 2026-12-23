#ifndef GAME_AINSECTGUARD_H
#define GAME_AINSECTGUARD_H

#include "toshi/TVector4.h"
#include "game/AEnemyStandIn.h"

// The attributes of an AInsectGuard.
class TUnk7F0E1B94Data {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TVector4 *m_pVec0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TUINT32 m_uiUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
    TFLOAT m_fUnk3C;
    TINT m_iUnk40;
    TINT m_iUnk44;
    TFLOAT m_fUnk48;
    TINT m_iUnk4C;
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
    TFLOAT m_fUnk74;
    TFLOAT m_fUnk78;
    TINT m_iUnk7C;
    union { // read as a float in one place and as an int in another
        TFLOAT m_fUnk80;
        TINT m_iUnk80;
    };
    TFLOAT m_fUnk84;
    TFLOAT m_fUnk88;
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
    TFLOAT m_fUnk94;
    TFLOAT m_fUnk98;
    TFLOAT m_fUnk9C;
};

inline TUnk7F0E1B94Data *GuardData(const AEnemy *a_pGuard) { return (TUnk7F0E1B94Data *)a_pGuard->m_pUnk78->m_pUnk14; }

// A guard enemy (code in game/Unk7F0E16A8.cpp).
class AInsectGuard : public AEnemy {
    TDECLARE_CLASS();

public:
    AInsectGuard();
    virtual ~AInsectGuard();
    virtual void Unk7F0CC7D0();
    virtual void Unk7F0DD190(TINT a_iUnk);
    virtual void Unk7F0DD0F4(TINT a_iUnk);
    virtual TUINT32 Unk7F0DD578();
    virtual TFLOAT Unk7F0DD5B8();
    virtual TFLOAT Unk7F0DD598();
    virtual TFLOAT Unk7F0DD5A8();
    virtual void Unk7F0DD050(TINT a_iUnk);
    virtual TUINT32 Unk7F0DD588();
    virtual void Unk7F0DD4E8();
    virtual void Unk7F0DD530();
    virtual void Unk7F0DD0A8();
    virtual TFLOAT Unk7F0DD5E8();
    virtual void UnkSlot69();
    virtual TBOOL UnkSlot70();
    virtual void Unk7F0DD74C();
    virtual TBOOL Unk7F0DD770();
    virtual void UnkSlot79();
    virtual TBOOL UnkSlot80();
    virtual TINT Unk7F0DD8EC() { return 9; }
    virtual TUINT32 Unk7F0DD5C8();
    virtual TFLOAT Unk7F0DD840();
    virtual TFLOAT UnkSlot88();
    virtual TFLOAT Unk7F0DD5D8();
    virtual void Unk7F0DD208();
    virtual TBOOL Unk7F0DD2C4();

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
