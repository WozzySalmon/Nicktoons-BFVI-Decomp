#ifndef GAME_AFAIRY_H
#define GAME_AFAIRY_H

#include "game/AVisibleEntity.h"
#include "toshi/TVector4.h"

class TUnkAFairyData {
public:
    TUINT8 m_aUnk[0x88];
    TFLOAT m_fUnk88;
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
    TFLOAT m_fUnk94;
    TFLOAT m_fUnk98;
};

class TUnkAFairyInner {
public:
    TUINT8 m_aUnk[0x14];
    TUnkAFairyData *m_pUnk14;
};

class TUnkAFairyModel {
public:
    TUINT8 m_aUnk[0x40];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x28];
    TUnkAFairyInner *m_pUnk78;
};

// A fairy that flies around the player (Cosmo or Wanda).
class AFairy : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    AFairy(TFLOAT a_f) __asm__("fn_7F0FCBC0");
    virtual ~AFairy();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F0FD10C");
    virtual void Unk7F0C211C() __asm__("Unk7F0FCCC8__6AFairy");
    virtual void Unk7F0C29BC(TINT a_iState) __asm__("fn_7F0FD08C");
    virtual void Unk7F0C29C0(TINT a_iState) __asm__("fn_7F0FCDB8");
    virtual TINT Unk7F1186DC() = 0;

    TUnkAFairyData *Unk7F0FCDA8();
    TVector4 Unk7F0FD5DC(TFLOAT a_fUnk) __asm__("fn_7F0FD5DC");

    TUnkAFairyModel *m_pUnk120;
    TFLOAT m_fUnk124;
    TUINT8 m_aUnk128[8];
    TVector4 m_vUnk130;
    TVector4 m_vUnk140;
    TVector4 m_vUnk150;
};

#endif
