#ifndef GAME_ABASEENTITY_H
#define GAME_ABASEENTITY_H

#include "game/TUnk7F0CFlags.h"
#include "toshi/T2DList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class TUnk7F069E78;
class TUnk7F082750;
class APathfindingComponent;
struct TUnkEvent;

class ABaseEntity : public TObject, public T2DList<ABaseEntity>::Node {
    TDECLARE_CLASS();

public:
    ABaseEntity() __asm__("fn_7F0C1E34");
    virtual ~ABaseEntity();

    virtual void Unk7F0C210C(TFLOAT a_fValue) __asm__("fn_7F0C210C");
    virtual void Unk7F0C27F0(TINT a_iUnk) __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk7F0C211C() __asm__("fn_7F0C211C");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F0C23A4");
    virtual TFLOAT Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0C2808(TBOOL a_bValue) __asm__("fn_7F0C2808");
    virtual void Unk7F0EE530(const TVector4 &a_rVec) __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0EE29C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0C289C");
    virtual TINT Unk7F0C2918() __asm__("GetModelComponent__11ABaseEntity");
    virtual TINT Unk7F0C2920() __asm__("Unk7F0C2920__11ABaseEntity");
    // The path finding (OpenToshi's GetPathfinding), or TNULL.
    virtual APathfindingComponent *Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual TINT Unk7F0C2930() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Unk7F0EE25C(void *a_pArg1, TUnkEvent *a_pEvent) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual TVector4 Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0C2970() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual TUnk7F082750 *Unk7F0EE788() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual TFLOAT Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual TINT Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0EE484(TVector4 a_oVec) __asm__("fn_7F0C2284");
    virtual TVector4 Unk7F0EE668() __asm__("fn_7F0C29C4");
    virtual TINT Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual TINT Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual TFLOAT Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual TINT Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual TINT Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");

    const TVector4 &GetPosition() const { return (const TVector4 &)m_oMatrix.m_f41; }
    const TVector4 &GetHalfSize() const { return m_oVec50; }
    // The entity's flags (their table is somewhere else). Read as a plain
    // number: through the struct ProDG schedules the code around it
    // differently from the original.
    TUINT GetFlags() const { return *(TUINT *)m_pFlags; }
    TBOOL IsFlagged(TUINT a_uiFlag) const { return (GetFlags() & a_uiFlag) != 0; }
    // What its collision queries look for.
    TINT GetCollisionMask() const { return m_iUnk60; }

    void Unk7F0C2134(TINT a_iUnk) __asm__("fn_7F0C2134");

    TINT16 m_iUnk0C;
    TINT16 m_iUnk0E;
    TMatrix44 m_oMatrix;
    TVector4 m_oVec50;
    TINT m_iUnk60;
    TINT m_iUnk64;
    TFLOAT m_fUnk68;
    TFLOAT m_fUnk6C;
    TUnk7F0CFlags *m_pFlags;
    void *m_pUnk74;
    void *m_pUnk78;
    void *m_pUnk7C;
    TINT m_iUnk80;
    TUINT8 m_aUnk84[0xc];
};

#endif
