#ifndef GAME_AVISIBLEENTITY_H
#define GAME_AVISIBLEENTITY_H

#include "toshi/TBitField.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"

class TVector4;

class AVisibleEntity : public TObject {
public:
    AVisibleEntity() __asm__("fn_7F0CBD9C");
    virtual ~AVisibleEntity();

    virtual void Unk7F0FD10C(TFLOAT a_f) __asm__("fn_7F0FD10C");
    virtual void Unk7F0CC204() __asm__("fn_7F0CC204");
    virtual void Unk7F0FCCC8();
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0(TBOOL a_bFlag) __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C(const TVector4 &a_rcVec) __asm__("fn_7F0C289C");
    virtual void *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void Unk7F0C2974() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C2284() __asm__("fn_7F0C2284");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0FD08C(TINT a_iEvent) __asm__("fn_7F0FD08C");
    virtual void Unk7F0FCDB8(TINT a_iEvent) __asm__("fn_7F0FCDB8");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0CBFA4() __asm__("fn_7F0CBFA4");
    virtual void UnkPure38() = 0;

    static TClass ms_oClass;

    TUINT8 m_aUnk4[0xC];
    TMatrix44 m_oTransform;
    TUINT8 m_aUnk50[0x20];
    TBitField<32> *m_pUnk70;
    TUINT8 m_aUnk74[0x1C];
    TUINT8 m_aUnk90[0x90];
};

#endif
