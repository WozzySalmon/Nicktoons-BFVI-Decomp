#ifndef GAME_AINSECTGUARD_H
#define GAME_AINSECTGUARD_H

#include "toshi/TVector4.h"
#include "game/AEnemy.h"
#include "game/TUnk7F0DC700.h"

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

// Its movement helper (code in game/Unk7F0E12EC.cpp).
class TUnk7F0E12EC : public TUnk7F0DC700 {
public:
    TUnk7F0E12EC();
    virtual ~TUnk7F0E12EC();
    virtual void Unk7F0CF3C8() __asm__("Unk7F0C4B8C__15AEnemyBehaviourf");
    virtual void Unk7F0CF254() __asm__("Unk7F0C4B90__15AEnemyBehaviour");
    virtual void Unk7F0D2AA0() __asm__("Unk7F0C4B94__C15AEnemyBehaviour");
    virtual void Unk7F0CFDD0() __asm__("Unk7F0C4B9C__15AEnemyBehaviourP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0D0220() __asm__("OnScheduleStarted__15AEnemyBehaviouri");
    virtual void Unk7F0D02F0() __asm__("OnScheduleFinished__15AEnemyBehaviourii");
    virtual void Unk7F0DC76C() __asm__("fn_7F0DC76C");
    virtual void Unk7F0CF904() __asm__("UpdateEnvironment__15AEnemyBehaviour");
    virtual void Unk7F0D0038() __asm__("OnDeath__15AEnemyBehaviour");
    virtual void Unk7F0D2ACC() __asm__("SetSelectedEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void Unk7F0D17C8() __asm__("IsEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void Unk7F15F604() __asm__("ChooseAttack__12AAIBehaviourRC8TVector4ii");
    virtual void Unk7F15FD00() __asm__("EntityGroundPosition__12AAIBehaviourP8TVector4fP12TUnk7F082750i");
    virtual void Unk7F15EF58() __asm__("UpdateMemory__12AAIBehaviourf");
    virtual void Unk7F15FE18() __asm__("CustomizedUpdateEnvironment__12AAIBehaviouri");
    virtual void Unk7F0CFCE4() __asm__("OnEnemyInSight__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void Unk7F0D00C8() __asm__("JustBeenAttacked__15AEnemyBehaviourP11ABaseEntity");
    virtual void Unk7F15EFB8() __asm__("BeenAttackedTimedout__12AAIBehaviour");
    virtual void Unk7F0D2B0C() __asm__("GetLOSCollisionFunctor__15AEnemyBehaviour");
    virtual TFLOAT Unk7F0E14D4() const;
    virtual TFLOAT Unk7F0E14E8() const;
    virtual TFLOAT Unk7F0E14FC() const;
    virtual void Unk7F0D132C() __asm__("CalculateEnemyThreat__15AEnemyBehaviourPQ212AAIBehaviour5Enemyff");
    virtual void Unk7F0D0D40() __asm__("AddedNewEnemy__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual TBOOL Unk7F0E13BC(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0E13BC");
    virtual TBOOL Unk7F0E1428(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0E1428");
    virtual TFLOAT Unk7F0E1494();
    virtual void Unk7F15F760() __asm__("GetAttackTypeForRanges__12AAIBehaviouri");
    virtual void Unk7F0D2230() __asm__("GetAttackPoint__15AEnemyBehaviourP11ABaseEntityP8TVector4f");
    virtual void Unk7F0D0E74() __asm__("Unk7F0D0E74__15AEnemyBehaviourP11ABaseEntityi");
    virtual TINT Unk7F0E1394() const;
    virtual void Unk7F0D0F08() __asm__("SelectEnemy__15AEnemyBehaviour");
    virtual void Unk7F0DA8C4() __asm__("UnkSlot33__12TUnk7F0DA858");
    virtual void Unk7F0DA900() __asm__("UnkSlot34__12TUnk7F0DA858");
    virtual void Unk7F0D0C30() __asm__("SelectAttackedSchedule__15AEnemyBehaviour");
    virtual TINT Unk7F0E1358() const;
    virtual TINT Unk7F0E136C() const;
    virtual TINT Unk7F0E1380() const;
    virtual void Unk7F0E1524(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3,
                             TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6) __asm__("fn_7F0E1524");
    virtual TINT Unk7F0E13A8() const;
    virtual void Unk7F0D06F8() __asm__("GetSituation__15AEnemyBehaviour");
    virtual TINT Unk7F0E1510() const;

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TUINT8 m_aUnk0C[0x18];
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xC8];
};

// Its attack helper (code in game/Unk7F0E15B0.cpp).
class TUnk7F0E15B0 : public TUnk7F0DCA70 {
public:
    TUnk7F0E15B0();
    virtual ~TUnk7F0E15B0();
    virtual void Unk7F160544() __asm__("Unk7F0C4B8C__11AAISchedulef");
    virtual void Unk7F1604B0() __asm__("Unk7F0C4B90__11AAISchedule");
    virtual void Unk7F0D4328() __asm__("fn_7F0D4328");
    virtual void Unk7F0C4B9C() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual void *Unk7F0E1688(TINT a_i);
    virtual void Unk7F0D41F4() __asm__("fn_7F0D41F4");
    virtual void Unk7F161390() __asm__("CanScheduleInterrupt__11AAISchedulei");
    virtual void Unk7F0DCB2C() __asm__("fn_7F0DCB2C");
    virtual void Unk7F0DCCD8() __asm__("fn_7F0DCCD8");
    virtual void Unk7F0D3E94() __asm__("fn_7F0D3E94");
    virtual void Unk7F0DADB8() __asm__("UnkSlot11__12TUnk7F0DA93Cii");
    virtual TFLOAT Unk7F0E161C();
    virtual TFLOAT Unk7F0E1660() const;
    virtual TFLOAT Unk7F0E1674() const;
    virtual void Unk7F0DAD0C() __asm__("UnkSlot15__12TUnk7F0DA93CiP8TVector4");

    TFLOAT Unk7F0D41C4() __asm__("fn_7F0D41C4");

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TUINT8 m_aUnk0C[0x34];
    TUnk7F0E12EC *m_pUnk40;
    TUINT8 m_aUnk44[0x8];
};

#endif
