#ifndef GAME_AINVISIBLEENTITY_H
#define GAME_AINVISIBLEENTITY_H

#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AEntityIOPacket.h"

class ABaseEntity;
class APathfindingComponent;
class TString8;
class TUnk7F069E78;
struct TUnk7F0C9A40Target;
struct TUnk7F0CFlags;
class TUnk7F0CVolumeEntity;

class AInvisibleEntity : public TObject {
public:
    static TClass ms_oClass;

    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();
    virtual TClass *GetClass() const;

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F0C210C");
    virtual void Unk7F0C27F0(TINT a_iUnk) __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk7F0C211C() __asm__("fn_7F0C211C");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProps) __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0C2808() __asm__("fn_7F0C2808");
    virtual void Unk7F0C9724(const TVector4 &a_rcPosition) __asm__("fn_7F0C9724");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C97F4() __asm__("fn_7F0C97F4");
    virtual void Unk7F0C2918() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Unk7F0C2920() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual APathfindingComponent *Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0C2930() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual TVector4 Unk7F0C293C(void *a_pUnk, TUnk7F0CVolumeEntity *a_pEntity) __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0C2970() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual TUnk7F0C9A40Target *Unk7F0C9A40() __asm__("Unk7F0C9A40__16AInvisibleEntity");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C9684(TVector4 a_vHalfSize) __asm__("fn_7F0C9684");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual TBOOL Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual TFLOAT Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");

    const TVector4 &GetPosition() const { return m_vUnk40; }
    const TVector4 &GetHalfSize() const { return m_vUnk50; }

    // The transform at 0x10 (m_vUnk40 is its last row).
    TMatrix44 &GetMatrix() { return *(TMatrix44 *)(m_aUnk04 + 0xC); }

    TUINT8 m_aUnk04[0x3c];      // 0x04..0x3f
    TVector4 m_vUnk40;          // 0x40..0x4f
    TVector4 m_vUnk50;          // 0x50..0x5f: half the size
    TINT m_iUnk60;              // 0x60
    TUINT8 m_aUnk64[0x8];       // 0x64..0x6b
    TFLOAT m_fUnk6C;            // 0x6c
    TUnk7F0CFlags *m_pUnk70;    // 0x70
    TString8 *m_pUnk74;         // 0x74
    TUINT8 m_aUnk78[0x18];      // 0x78..0x8f
    TUnk7F0C9A40Target *m_pUnk90; // 0x90
    TUINT8 m_aUnk94[0x0c];      // 0x94..0x9f
};

#endif
