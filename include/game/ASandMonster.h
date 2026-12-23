#ifndef GAME_ASANDMONSTER_H
#define GAME_ASANDMONSTER_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"

struct TUnk158;
class TUnk7F0BE9A4;
struct TUnk7F0D7CD8Mid;
struct TUnk7F0D7CFlags;
class TUnk7F0D93E4;
class TUnk7F0D98B4;
class TUnk7F163B80;
class TUnkObj;

class ASandMonster : public TObject {
    TDECLARE_CLASS();

public:
    ASandMonster() __asm__("fn_7F0D791C");
    virtual ~ASandMonster();

    virtual void Unk7F0D82CC(TFLOAT a_fDeltaTime); virtual void Unk7F0CCCF0() __asm__("Unk7F0C27F0__6AEnemyi"); virtual void Unk7F0CC740() __asm__("Unk7F0C211C__6AEnemy"); virtual void Unk7F0CC7CC() __asm__("Unk7F0C27F4__6AEnemy"); virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity"); virtual void Unk7F0CC7D0() __asm__("Unk7F0C27F8__6AEnemy");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4"); virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC"); virtual void Unk7F0CCBB0(TBOOL a_bUnk) __asm__("Unk7F0C2808__6AEnemyi"); virtual void Unk7F0C4280(const TVector4 &a_rVec) __asm__("fn_7F0C4280"); virtual void Unk7F0C2870() __asm__("fn_7F0C2870"); virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0"); virtual void * Unk7F0CC3F8() __asm__("fn_7F0CC3F8"); virtual void Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity"); virtual void * Unk7F0CC400() __asm__("fn_7F0CC400"); virtual void Unk7F0CDE50() __asm__("HandleEntityIO__6AEnemyP11ABaseEntityRC15AEntityIOPacket"); virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21"); virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8"); virtual TUnk158 * Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity"); virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity"); virtual void Unk7F0CE2BC() __asm__("Unk7F0C2988__6AEnemy"); virtual void Unk7F0CED54() __asm__("Unk7F0C2284__6AEnemyG8TVector4");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4"); virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity"); virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity"); virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0"); virtual void Unk7F0CF084() __asm__("Unk7F0C29AC__6AEnemy"); virtual void Unk7F0CF08C() __asm__("Unk7F0C29B4__6AEnemy");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC"); virtual void Unk7F0D82AC(TINT a_iState); virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("Unk7F0C29C0__6AEnemyi"); virtual void Unk7F0CC408() __asm__("fn_7F0CC408"); virtual TINT Unk7F0D7CD8() const; virtual TUnkObj * Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual TUnkObj * Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity"); virtual TUnk7F0BE9A4 * Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity"); virtual TFLOAT Unk7F0D7D18() const; virtual TFLOAT Unk7F0D7CF8() const; virtual TFLOAT Unk7F0D7D08() const; virtual void Unk7F0CED24() __asm__("GetFleeRange__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("StartStatesForTask__6AEnemyi"); virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity"); virtual void Unk7F0C3DF0() __asm__("HandleTaskFailed__11ACharEntityi"); virtual void Unk7F0C3E38() __asm__("HandleTaskFinished__11ACharEntityii"); virtual TINT Unk7F0D7CE8() const; virtual TBOOL Unk7F0D8BBC();
    virtual void Unk7F0C431C() __asm__("fn_7F0C431C"); virtual void Unk7F0CD290() __asm__("OnRecoil__6AEnemyi"); virtual void Unk7F0D7C48(); virtual void Unk7F0D7C90(); virtual void Unk7F0C2F78() __asm__("fn_7F0C2F78"); virtual void Unk7F0C3440() __asm__("fn_7F0C3440");
    virtual TBOOL Unk7F0D8008(ASandMonster *a_pEntity); virtual void Unk7F0C3174() __asm__("fn_7F0C3174"); virtual void Unk7F0D9F10() __asm__("UpdateCurrentStateTask__6AEnemyf"); virtual void Unk7F0CE6C0() __asm__("UpdateFacing__6AEnemyf"); virtual void Unk7F0C3F20() __asm__("fn_7F0C3F20"); virtual void Unk7F0C3F50() __asm__("fn_7F0C3F50");
    virtual void Unk7F0CD31C() __asm__("UpdateKnock__6AEnemyf"); virtual TFLOAT Unk7F0D7D78() const; virtual void Unk7F0C4A94() __asm__("Unk7F0C4A94__11ACharEntity"); virtual void Unk7F0D8610(); virtual TBOOL Unk7F0D8674(TFLOAT a_fValue); virtual void Unk7F0CE5BC() __asm__("InitFidgetState__6AEnemy");
    virtual void Unk7F0CE5E0() __asm__("UpdateFidgetState__6AEnemyf"); virtual void Unk7F0CE63C() __asm__("InitMoveState__6AEnemy"); virtual void Unk7F0CF0CC() __asm__("UpdateMoveState__6AEnemyf"); virtual void Unk7F0C4ABC() __asm__("Unk7F0C4ABC__11ACharEntity"); virtual void Unk7F0C4AC0() __asm__("Unk7F0C4AC0__11ACharEntity"); virtual void Unk7F0C3380() __asm__("fn_7F0C3380");
    virtual void Unk7F0C33BC() __asm__("fn_7F0C33BC"); virtual void Unk7F0C4AC8() __asm__("Unk7F0C4AC8__11ACharEntity"); virtual void Unk7F0C4ACC() __asm__("Unk7F0C4ACC__11ACharEntity"); virtual void Unk7F0CE758() __asm__("InitDeathState__6AEnemy"); virtual void Unk7F0CE7B0() __asm__("UpdateDeathState__6AEnemyf"); virtual TINT Unk7F0D937C() const;
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("SetActive__6AEnemyii"); virtual TBOOL Unk7F0D7FC8(); virtual void Unk7F0CE208() __asm__("OnDeath__6AEnemyRC15AEntityIOPacket"); virtual void Unk7F0CF094() __asm__("Unk85__6AEnemy"); virtual TINT Unk7F0D7D28() const; virtual void Unk7F0CF0A0() __asm__("GetLeaderRange__6AEnemy");
    virtual void Unk7F0CED44() __asm__("GetFidgetFreq__6AEnemy"); virtual void Unk7F0CE184() __asm__("Unk89__6AEnemyP11ABaseEntity"); virtual void Unk7F0CF0AC() __asm__("TakeDamage__6AEnemyi"); virtual TINT Unk7F0D9384() const; virtual void Unk7F0CF0C4() __asm__("CanChangeEnemy__6AEnemy"); virtual void Unk7F0CCE74() __asm__("OnInactiveTimeOut__6AEnemy");
    virtual void Unk7F0CCC30() __asm__("UpdateLowLOD__6AEnemyf"); virtual void Unk7F0CCC80() __asm__("UpdateMediumLOD__6AEnemyf"); virtual void Unk7F0CE580() __asm__("InitTask12State__6AEnemy"); virtual void Unk7F0CE5A4() __asm__("UpdateTask12State__6AEnemyf"); virtual void Unk7F0CF0D4() __asm__("InitTask31State__6AEnemy"); virtual void Unk7F0CF0D8() __asm__("UpdateTask31State__6AEnemyf");
    virtual void Unk7F0DA24C() __asm__("InitTask28State__6AEnemy"); virtual TBOOL Unk7F0DA270() __asm__("UpdateTask28State__6AEnemyf"); virtual void Unk7F0D87AC(); virtual void Unk7F0CF0F0() __asm__("UpdateTask34State__6AEnemyf"); virtual void Unk7F0CF0F8() __asm__("Unk104__6AEnemyf"); virtual void Unk7F0CEB54() __asm__("InitFallState__6AEnemy");
    virtual void Unk7F0CEB78() __asm__("UpdateFallState__6AEnemyf"); virtual void Unk7F0CD4FC() __asm__("StartJump__6AEnemyRC8TVector4i"); virtual void Unk7F0CF0FC() __asm__("GetJumpSpeed__6AEnemy"); virtual void Unk7F0CF108() __asm__("GetJumpMin__6AEnemy"); virtual void Unk7F0CF114() __asm__("GetJumpMax__6AEnemy"); virtual void Unk7F0CF120() __asm__("GetJumpExtra__6AEnemy");
    virtual void Unk7F0CF12C() __asm__("Unk112__6AEnemyP11ABaseEntity"); virtual void Unk7F0CF134() __asm__("Unk113__6AEnemy"); virtual void Unk7F0CED34() __asm__("GetWidthScale__6AEnemy"); virtual void Unk7F0CE474(TFLOAT a_fUnk) __asm__("SetAlpha__6AEnemyf"); virtual void Unk7F0CEC04() __asm__("CanPlayFallSchedule__6AEnemy"); virtual void Unk7F0CF138() __asm__("Unk117__6AEnemyR8TVector4i");
    virtual void Unk7F0CF140() __asm__("Unk118__6AEnemy"); virtual void Unk7F0DA350(); virtual TBOOL Unk7F0DA374(); virtual void Unk7F0DA73C(); virtual TBOOL Unk7F0DA7F8(); virtual TFLOAT Unk7F0D7D48() const;
    virtual TFLOAT Unk7F0D7D58() const; virtual TFLOAT Unk7F0D7D68() const;

    TFLOAT Unk7F0D7D38() const;
    void Unk7F0D8BD4();
    TBOOL Unk7F0D920C();
    TBOOL Unk7F0D9268();
    void Unk7F0D9294();
    void Unk7F0D92B8();
    TBOOL Unk7F0D9234();
    void Unk7F0D8B6C(TINT a_iState);
    void Unk7F0C2090(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0DA12C(TINT a_iState) __asm__("Unk7F0C29BC__10ASandGrunti");
    void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("Unk7F0C210C__10ASandGruntf");
    TBOOL Unk7F0D9E54() __asm__("IsInvulnerable__10ASandGrunt");
    TBOOL Unk7F0CE514(TFLOAT a_fValue) __asm__("UpdateIdleState__6AEnemyf");

    TUINT8 m_aUnk04[0x08];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[0x32];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x20];
    TUnk7F0D7CFlags *m_pUnk70;
    TUINT8 m_aUnk74[0x04];
    TUnk7F0D7CD8Mid *m_pUnk78;
    TUINT8 m_aUnk7C[0xA8];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[0x34];
    TUnk7F0D93E4 *m_pUnk15C;
    TUnk7F0D98B4 *m_pUnk160;
    TUINT8 m_aUnk164[0x04];
    TBOOL m_bUnk168;
    TUINT8 m_aUnk16C[0x18C];
    TUnk7F163B80 *m_pUnk2F8;
    TFLOAT m_fUnk2FC;
    TINT m_iUnk300;
    TUINT8 m_aUnk304[0x04];
    TINT m_iUnk308;
    TUINT8 m_aUnk30C[0x10];
    TUINT8 m_aUnk31C[0x04];
};

#endif
