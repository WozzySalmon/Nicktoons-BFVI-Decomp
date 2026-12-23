#ifndef GAME_AENEMY_H
#define GAME_AENEMY_H

#include "toshi/TObject.h"
#include "game/TUnkRootData.h"

class TModelInstance;
class TVector4;

class TUnk7F0DD324Ref {
public:
    TUINT8 m_aUnk00[0x14];
    void *m_pUnk14; // the enemy's attributes; each enemy has its own class for them
};

class AEnemy : public TObject {
public:
    AEnemy() __asm__("fn_7F0CC5E8");

    virtual ~AEnemy();
    virtual void UnkSlot4() __asm__("fn_7F0CCA5C");
    virtual void UnkSlot5() __asm__("fn_7F0CCCF0");
    virtual void Unk7F0DD414() __asm__("fn_7F0CC740");
    virtual void UnkSlot7() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void UnkSlot8() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0CC7D0() __asm__("fn_7F0CC7D0");
    virtual void UnkSlot10() __asm__("fn_7F0C23A4");
    virtual void UnkSlot11() __asm__("fn_7F0C27FC");
    virtual void Unk12(TBOOL a_bUnk) __asm__("Unk7F0CCBB0__6AEnemyi");
    virtual void UnkSlot13() __asm__("fn_7F0C4280");
    virtual void UnkSlot14() __asm__("fn_7F0C2870");
    virtual void UnkSlot15() __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void UnkSlot17() __asm__("fn_7F0CC3F8");
    virtual void UnkSlot18() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void UnkSlot19() __asm__("fn_7F0CC400");
    virtual void UnkSlot20() __asm__("fn_7F0CDE50");
    virtual void UnkSlot21() __asm__("fn_7F0C457C");
    virtual void UnkSlot22() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void UnkSlot23() __asm__("fn_7F0CC1B8");
    virtual void UnkSlot24() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void UnkSlot25() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void UnkSlot26() __asm__("Unk7F0CE2BC__6AEnemy");
    virtual void UnkSlot27(TVector4 a_v) __asm__("fn_7F0CED54");
    virtual void UnkSlot28() __asm__("fn_7F0C29C4");
    virtual void UnkSlot29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void UnkSlot31() __asm__("fn_7F0C29A0");
    virtual void UnkSlot32() __asm__("Unk7F0CF084__6AEnemy");
    virtual void UnkSlot33() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void UnkSlot34() __asm__("fn_7F0C22DC");
    virtual void Unk7F0DD190(TINT a_iUnk) __asm__("fn_7F0CD228");
    virtual void Unk7F0DD0F4(TINT a_iUnk) __asm__("fn_7F0CCE84");
    virtual void UnkSlot37() __asm__("fn_7F0CC408");
    virtual TUINT32 Unk7F0DD578() = 0;
    virtual void *Unk39() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void UnkSlot40() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void UnkSlot41() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0DD5B8() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT Unk7F0DD598() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F0DD5A8() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void UnkSlot45() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0DD050(TINT a_iUnk) __asm__("fn_7F0CDC24");
    virtual void UnkSlot47() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void UnkSlot48() __asm__("HandleTaskFailed__11ACharEntityi");
    virtual void UnkSlot49() __asm__("HandleTaskFinished__11ACharEntityii");
    virtual TUINT32 Unk7F0DD588() = 0;
    virtual void UnkSlot51() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void UnkSlot52() __asm__("fn_7F0C431C");
    virtual void UnkSlot53() __asm__("fn_7F0CD290");
    virtual void Unk7F0DD4E8() = 0;
    virtual void Unk7F0DD530() = 0;
    virtual void UnkSlot56() __asm__("fn_7F0C2F78");
    virtual void UnkSlot57(TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TINT a_iUnk3, TINT a_iUnk4, TFLOAT a_fUnk4, TFLOAT a_fUnk5) __asm__("fn_7F0C3440");
    virtual void UnkSlot58() __asm__("fn_7F0CE280");
    virtual void UnkSlot59() __asm__("fn_7F0C3174");
    virtual void Unk7F0DD0A8() __asm__("fn_7F0CDD24");
    virtual void UnkSlot61() __asm__("fn_7F0CE6C0");
    virtual void UnkSlot62() __asm__("fn_7F0C3F20");
    virtual void UnkSlot63() __asm__("fn_7F0C3F50");
    virtual void UnkSlot64() __asm__("fn_7F0CD31C");
    virtual TFLOAT Unk7F0DD5E8() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void UnkSlot66() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void Unk7F0DD654() __asm__("Unk7F0CE4F0__6AEnemy");
    virtual TBOOL UnkSlot68(TFLOAT a_fUnk) __asm__("fn_7F0CE514");
    virtual void UnkSlot69() __asm__("Unk7F0CE5BC__6AEnemy");
    virtual TBOOL UnkSlot70() __asm__("fn_7F0CE5E0");
    virtual void UnkSlot71() __asm__("fn_7F0CE63C");
    virtual void UnkSlot72() __asm__("Unk7F0CF0CC__6AEnemy");
    virtual void Unk7F0DD74C() __asm__("Unk7F0C4ABC__11ACharEntity");
    virtual TBOOL Unk7F0DD770() __asm__("Unk7F0C4AC0__11ACharEntity");
    virtual void UnkSlot75() __asm__("fn_7F0C3380");
    virtual void UnkSlot76() __asm__("fn_7F0C33BC");
    virtual void UnkSlot77() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void UnkSlot78() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void UnkSlot79() __asm__("fn_7F0CE758");
    virtual TBOOL UnkSlot80() __asm__("fn_7F0CE7B0");
    virtual TINT Unk7F0DD8EC() = 0;
    virtual void Unk7F0DCF60(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F0CC864");
    virtual TBOOL Unk7F0DD01C() __asm__("Unk7F0CF07C__6AEnemy");
    virtual void UnkSlot84() __asm__("fn_7F0CE208");
    virtual void UnkSlot85() __asm__("Unk7F0CF094__6AEnemy");
    virtual TUINT32 Unk7F0DD5C8() __asm__("Unk7F0CF098__6AEnemy");
    virtual TFLOAT Unk7F0DD840() __asm__("Unk7F0CF0A0__6AEnemy");
    virtual TFLOAT UnkSlot88() __asm__("Unk7F0CED44__6AEnemy");
    virtual void UnkSlot89() __asm__("fn_7F0CE184");
    virtual void UnkSlot90() __asm__("Unk7F0CF0AC__6AEnemyi");
    virtual void UnkSlot91() __asm__("Unk7F0CF0BC__6AEnemy");
    virtual void UnkSlot92() __asm__("Unk7F0CF0C4__6AEnemy");
    virtual void UnkSlot93() __asm__("Unk7F0CCE74__6AEnemy");
    virtual void UnkSlot94() __asm__("fn_7F0CCC30");
    virtual void UnkSlot95() __asm__("fn_7F0CCC80");
    virtual void UnkSlot96() __asm__("Unk7F0CE580__6AEnemy");
    virtual void UnkSlot97() __asm__("Unk7F0CE5A4__6AEnemy");
    virtual void UnkSlot98() __asm__("Unk7F0CF0D4__6AEnemy");
    virtual void UnkSlot99() __asm__("Unk7F0CF0D8__6AEnemy");
    virtual void Unk7F0DD1C4() __asm__("Unk7F0CF0E0__6AEnemy");
    virtual TBOOL Unk7F0DD1E8() __asm__("Unk7F0CF0E4__6AEnemy");
    virtual void UnkSlot102() __asm__("Unk7F0CF0EC__6AEnemy");
    virtual void UnkSlot103() __asm__("Unk7F0CF0F0__6AEnemy");
    virtual void UnkSlot104() __asm__("Unk7F0CF0F8__6AEnemy");
    virtual void UnkSlot105() __asm__("Unk7F0CEB54__6AEnemy");
    virtual void UnkSlot106() __asm__("fn_7F0CEB78");
    virtual void UnkSlot107() __asm__("fn_7F0CD4FC");
    virtual void UnkSlot108() __asm__("Unk7F0CF0FC__6AEnemy");
    virtual void UnkSlot109() __asm__("Unk7F0CF108__6AEnemy");
    virtual void UnkSlot110() __asm__("Unk7F0CF114__6AEnemy");
    virtual void UnkSlot111() __asm__("Unk7F0CF120__6AEnemy");
    virtual void UnkSlot112() __asm__("Unk7F0CF12C__6AEnemy");
    virtual void UnkSlot113() __asm__("Unk7F0CF134__6AEnemy");
    virtual TFLOAT Unk7F0DD5D8() __asm__("Unk7F0CED34__6AEnemy");
    virtual void UnkSlot115() __asm__("fn_7F0CE474");
    virtual void UnkSlot116() __asm__("fn_7F0CEC04");
    virtual void UnkSlot117() __asm__("Unk7F0CF138__6AEnemy");
    virtual void UnkSlot118() __asm__("Unk7F0CF140__6AEnemy");
    virtual void Unk7F0DD208();
    virtual TBOOL Unk7F0DD2C4();

    // The trigger that it belongs to.
    void Unk7F0CEFDC(void *a_pTrigger);
    void UnkInit() __asm__("fn_7F0CC5E8");
    void Unk7F0C2090(TINT a_iUnk) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C21CC() __asm__("fn_7F0C21CC");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    void Unk7F0CC2B0(TBOOL a_bUnk) __asm__("fn_7F0CC2B0");
    void Unk7F0CC808() __asm__("fn_7F0CC808");
    void Unk7F0CCC04(TBOOL a_bUnk) __asm__("Unk7F0CCC04__6AEnemyi");
    TVector4 Unk7F0CEE68() __asm__("fn_7F0CEE68");
    TBOOL Unk7F0CEF48() __asm__("fn_7F0CEF48");

    TBOOL HasFlag170(TUINT a_uiFlag) const TSTRIPPED;

    static TClass ms_oClass;

    TUINT8 m_aUnk04[8];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x54 - 0x0E];
    TFLOAT m_fUnk54;
    TUINT8 m_aUnk58[0x78 - 0x58];
    TUnk7F0DD324Ref *m_pUnk78;
    TUINT8 m_aUnk7C[0x134 - 0x7C];
    TUINT m_uUnk134;
    TUINT8 m_aUnk138[0x150 - 0x138];
    TINT m_iUnk150;
    TUINT8 m_aUnk154[4];
    TUINT8 m_aUnk158[4];
    TUnkRootData *m_pUnk15C;
    TUnkRootData *m_pUnk160;
    TUINT8 m_aUnk164[0x170 - 0x164];
    TUINT m_uiFlags170; // 0x170: 1: it is in the level
    TFLOAT m_fUnk174;
    TUINT8 m_aUnk178[0x1F0 - 0x178];
};

inline TBOOL AEnemy::HasFlag170(TUINT a_uiFlag) const { return (m_uiFlags170 & a_uiFlag) != 0; }

#endif
