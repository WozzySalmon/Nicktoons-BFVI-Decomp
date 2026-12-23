#ifndef GAME_APROPTRIGGER_H
#define GAME_APROPTRIGGER_H

#include "game/AInvisibleEntity.h"
#include "game/TUnk7F0CB7D4.h"
#include "toshi/TObject.h"

class APropTrigger : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    APropTrigger() __asm__("fn_7F128B40");
    virtual ~APropTrigger();

    virtual void Unk7F0C210C(TFLOAT a_fDelta);
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F128C84");
    virtual void Unk7F0C27F4() __asm__("fn_7F128DB4");
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) __asm__("fn_7F1290CC");
    virtual TBOOL Unk7F0CBD18() __asm__("fn_7F129420");
    // The number of the object that sets it off, or 0.
    virtual TINT Unk7F129278(void *a_pObject) __asm__("fn_7F129278");
    virtual void Unk7F128DD8() __asm__("fn_7F128DD8");
    virtual void Unk7F128EF8() __asm__("fn_7F128EF8");

    void Unk7F128E28(TINT a_iUnk) __asm__("fn_7F128E28");

    TUINT8 m_aUnkA8[8];
    TINT m_iUnkB0;
    TUINT8 m_aUnkB4[0x0c];
    TFLOAT m_fUnkC0;
    TUINT8 m_aUnkC4[0x18];
    void *m_pUnkDC; // 0xDC: what set it off
    TUINT8 m_aUnkE0[0x44];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[8];
};

#endif
