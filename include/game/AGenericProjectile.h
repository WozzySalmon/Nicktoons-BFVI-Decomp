#ifndef GAME_AGENERICPROJECTILE_H
#define GAME_AGENERICPROJECTILE_H

#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class TUnk7F15C758;

class AGenericProjectile : public TObject {
    TDECLARE_CLASS();

public:
    AGenericProjectile(TINT a_iUnk, TUnk7F15C758 *a_pUnk) __asm__("fn_7F15CB5C");
    virtual ~AGenericProjectile();
    virtual void Unk03(void *a_pUnk) __asm__("fn_7F15CD84");
    virtual void Unk04(TFLOAT a_fDeltaTime) __asm__("fn_7F15CF50");
    virtual void Unk05(TINT a_iUnk) __asm__("fn_7F15D2D4");
    virtual void Unk06(void *a_pUnk) __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk07(void *a_pUnk) __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk08(void *a_pUnk) __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk09(void *a_pUnk) __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual TINT Unk10() __asm__("fn_7F15D5C0");

    const TVector4 &GetPosition() const { return m_vUnk20; }
    const TVector4 &GetVelocity() const { return m_vUnk30; }

    // Its position, turned to where it flies.
    void GetMatrix(TMatrix44 &a_rMatrix) const
    {
        a_rMatrix.GetTranslation() = GetPosition();
        TVector4 vDirection = GetVelocity();
        vDirection.Normalise();
        a_rMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
    }

    void SetPosition(const TVector4 &a_rcVec) { m_vUnk20 = a_rcVec; }
    void SetVelocity(const TVector4 &a_rcVec) { m_vUnk30 = a_rcVec; }
    void SetUnk40(const TVector4 &a_rcVec) { m_vUnk40 = a_rcVec; }
    TObject *GetUnk08() const { return (TObject *)m_pUnk08; }

    void Unk7F15D494(void *a_pUnk) __asm__("Unk7F15D494__18AGenericProjectileP18TUnk7F15C448Result");
    void Unk7F15D4B8(void *a_pActor) __asm__("fn_7F15D4B8");

    void Unk7F15D600() __asm__("fn_7F15D600");
    void Unk7F15D7C0(const TVector4 *a_pUnk) __asm__("fn_7F15D7C0");

    TUINT8 m_bUnk04;
    TUINT8 m_aUnk05[3];
    void *m_pUnk08;
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TVector4 m_vUnk20;
    TVector4 m_vUnk30;
    TVector4 m_vUnk40;
    void *m_pUnk50;
    TINT m_iUnk54;
    TINT m_iUnk58;
    TINT m_iUnk5C;
    TFLOAT m_fUnk60;
    TUINT32 m_uiUnk64;
    TUINT8 m_aUnk68[0x278];
};

#endif
