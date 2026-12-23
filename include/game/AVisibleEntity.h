#ifndef GAME_AVISIBLEENTITY_H
#define GAME_AVISIBLEENTITY_H

#include "toshi/TBitField.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class TModelInstance;
class TUnk7F069E78;
struct AEntityIOPacket;

// An entity with a model (0x120 bytes). Its real parent is ABaseEntity; the
// slots it inherits unchanged are spelled out here.
class AVisibleEntity : public TObject {
    TDECLARE_CLASS();

public:
    AVisibleEntity() __asm__("fn_7F0CBD9C");
    virtual ~AVisibleEntity();

    virtual void Unk7F0CC0A4(TFLOAT a_fDeltaTime) __asm__("fn_7F0CC0A4");
    virtual void Unk7F0CC204(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("fn_7F0CBEE0");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0(TBOOL a_bFlag) __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void *Unk7F0C2974() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C2284(TVector4 a_oVec) __asm__("fn_7F0C2284");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual TBOOL Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual TFLOAT Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual TBOOL Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual TINT Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC(TINT a_iState) __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0(TINT a_iState) __asm__("OnEnterState__11ABaseEntityi");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual const TCHAR *GetModelName() = 0;

    const TMatrix44 &GetTransform() const TSTRIPPED;
    const TVector4 &GetPosition() const TSTRIPPED;
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0CBFA4() __asm__("fn_7F0CBFA4");

    TUINT8 m_aUnk04[0xC];
    TMatrix44 m_oTransform; // 0x10
    TVector4 m_vUnk50;      // 0x50
    TINT m_iUnk60;          // 0x60
    TUINT8 m_aUnk64[0x4];
    TFLOAT m_fUnk68;        // 0x68
    TUINT8 m_aUnk6C[0x4];
    TBitField<32> *m_pUnk70; // 0x70
    void *m_pUnk74;         // 0x74
    // Its type's data; each class has its own layout at +0x14.
    struct TUnk78 {
        TUINT8 m_aUnk00[0x14];
        void *m_pUnk14;
    } *m_pUnk78;            // 0x78
    TUINT8 m_aUnk7C[0xA4];
};

inline const TMatrix44 &AVisibleEntity::GetTransform() const
{
    return m_oTransform;
}

inline const TVector4 &AVisibleEntity::GetPosition() const
{
    return GetTransform().GetTranslation();
}

#endif
