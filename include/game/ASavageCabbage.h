#ifndef GAME_ASAVAGECABBAGE_H
#define GAME_ASAVAGECABBAGE_H

#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class ABaseEntity;

class TUnk7F0F0AC {
public:
    TUINT8 m_aUnk[0xC];
    void *m_pUnk0C;
};

class TUnk7F0F2C0 {
public:
    TUINT8 m_aUnk[0x10];
    TVector4 m_vUnk10;
    TUINT8 m_aUnk20[0x6C];
    TINT m_iUnk8C;
};

class ASavageCabbageTentacle {
public:
    TUINT8 m_aUnk[0xC];
    TINT16 m_iUnk0C;
};

// The savage cabbage, a boss (0x5CC bytes). Not a real layout yet. Code in
// game/Unk7F0F23F4.cpp.
class ASavageCabbage {
    TDECLARE_CLASS();

public:
    // The balls it spits.
    struct Spit {
        TINT m_iUnk00;   // 0x0
        TINT m_iRecoil;  // 0x4
        TFLOAT m_fUnk08; // 0x8
    };

    void Unk7F0C2284(TVector4 a_v) __asm__("fn_7F0C2284");
    void Unk7F0C2090(TINT a_iUnk) __asm__("fn_7F0C2090");
    ASavageCabbage() __asm__("fn_7F0F2464");

    void Unk7F0F3538();
    TINT Unk7F0F35A0();
    void Unk7F0F369C();
    void Unk7F0F5354(TINT a_iUnk);
    void Unk7F0F6408(const TVector4 &a_rcVec);
    void Unk7F0F7388();
    TUnk7F0F2C0 *Unk7F0F751C();
    void *Unk7F0F7524();
    TBOOL Unk7F0F752C();
    // Catches a player.
    void Unk7F0F7298(ABaseEntity *a_pPlayer) __asm__("fn_7F0F7298");

    TUINT8 m_aUnk00[0x40];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x4];
    TFLOAT m_fUnk54;
    TUINT8 m_aUnk58[0x10];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x40];
    TUnk7F0F0AC *m_pUnkAC;
    TUINT8 m_aUnk0B0[0x210];
    TUnk7F0F2C0 *m_pUnk2C0;
    TUINT8 m_aUnk2C4[0x14];
    ASavageCabbageTentacle *m_apTentacle[3];
    ASavageCabbageTentacle *m_apTentacle2[3];
    void *m_aLocator[3];
    void *m_pUnk2FC;
    TUINT8 m_aUnk300[0x478 - 0x300];
    Spit m_oSpit;            // 0x478
    TUINT8 m_aUnk484[0x5CC - 0x484];
};

#endif
