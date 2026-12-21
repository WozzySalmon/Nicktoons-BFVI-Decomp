// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInsectGuard: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class AEnemy : public TObject {
public:
    AEnemy() __asm__("fn_7F0CC5E8");
    virtual ~AEnemy();
    void Unk7F0C2090(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    TBOOL Unk7F0C21CC() __asm__("fn_7F0C21CC");
    TBOOL Unk7F0CE7B0() __asm__("fn_7F0CE7B0");
    void Unk7F0CC7D0() __asm__("fn_7F0CC7D0");
    void Unk7F0CCC04(TBOOL a_bUnk) __asm__("fn_7F0CCC04");
    void Unk7F0CD228(TINT a_iUnk) __asm__("fn_7F0CD228");
    void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");
    void Unk7F0D9F10() __asm__("fn_7F0CDD24");
    void Unk7F0CE758() __asm__("fn_7F0CE758");
    static TClass ms_oClass;
};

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
    void *m_pUnk20;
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
    TFLOAT m_fUnk7C;
    TFLOAT m_fUnk80;
    TFLOAT m_fUnk84;
    TFLOAT m_fUnk88;
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
    TFLOAT m_fUnk94;
};

class TUnk7F0E1B94 {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E1B94Data *m_pUnk14;
};

class TUnk7F0E1DAC;
class TUnk7F0E20F8;

class AInsectGuard : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AInsectGuard();
    virtual void UnkSlot3() __asm__("fn_7F0CCA5C");
    virtual void UnkSlot4() __asm__("fn_7F0CCCF0");
    virtual void UnkSlot5() __asm__("fn_7F0CC740");
    virtual void UnkSlot6() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void UnkSlot7() __asm__("Destroy__11ABaseEntity");
    virtual void UnkSlot8() __asm__("fn_7F0E1BB4");
    virtual void UnkSlot9() __asm__("fn_7F0C23A4");
    virtual void UnkSlot10() __asm__("fn_7F0C27FC");
    virtual void UnkSlot11() __asm__("fn_7F0CCBB0");
    virtual void UnkSlot12() __asm__("fn_7F0C4280");
    virtual void UnkSlot13() __asm__("fn_7F0C2870");
    virtual void UnkSlot14() __asm__("fn_7F0C289C");
    virtual void UnkSlot15() __asm__("fn_7F0CC3F0");
    virtual void UnkSlot16() __asm__("fn_7F0CC3F8");
    virtual void UnkSlot17() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void UnkSlot18() __asm__("fn_7F0CC400");
    virtual void UnkSlot19() __asm__("fn_7F0CDE50");
    virtual void UnkSlot20() __asm__("fn_7F0C457C");
    virtual void UnkSlot21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void UnkSlot22() __asm__("fn_7F0CC1B8");
    virtual void UnkSlot23() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void UnkSlot24() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void UnkSlot25() __asm__("fn_7F0CE2BC");
    virtual void UnkSlot26(TVector4 a_v) __asm__("fn_7F0CED54");
    virtual void UnkSlot27() __asm__("fn_7F0C29C4");
    virtual void UnkSlot28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void UnkSlot30() __asm__("fn_7F0C29A0");
    virtual void UnkSlot31() __asm__("Unk7F0CF084__6AEnemy");
    virtual void UnkSlot32() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void UnkSlot33() __asm__("fn_7F0C22DC");
    virtual void UnkSlot34(TINT a_iUnk) __asm__("fn_7F0E18B4");
    virtual void UnkSlot35() __asm__("fn_7F0E1814");
    virtual void UnkSlot36() __asm__("fn_7F0CC408");
    virtual TINT Unk7F0E1B94();
    virtual void UnkSlot38() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void UnkSlot39() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void UnkSlot40() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0E1C50();
    virtual TFLOAT Unk7F0E1C30();
    virtual TFLOAT Unk7F0E1C40();
    virtual void UnkSlot44() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0E1924(TINT a_iUnk);
    virtual void UnkSlot46() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void UnkSlot47() __asm__("fn_7F0C3DF0");
    virtual void UnkSlot48() __asm__("fn_7F0C3E38");
    virtual TINT Unk7F0E1BA4();
    virtual void UnkSlot50() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void UnkSlot51() __asm__("fn_7F0C431C");
    virtual void UnkSlot52() __asm__("fn_7F0CD290");
    virtual void Unk7F0E1784();
    virtual void Unk7F0E17CC();
    virtual void UnkSlot55() __asm__("fn_7F0C2F78");
    virtual void UnkSlot56() __asm__("fn_7F0C3440");
    virtual void UnkSlot57() __asm__("fn_7F0CE280");
    virtual void UnkSlot58() __asm__("fn_7F0C3174");
    virtual void Unk7F0E197C();
    virtual void UnkSlot60() __asm__("fn_7F0CE6C0");
    virtual void UnkSlot61() __asm__("fn_7F0C3F20");
    virtual void UnkSlot62() __asm__("fn_7F0C3F50");
    virtual void UnkSlot63() __asm__("fn_7F0CD31C");
    virtual TFLOAT Unk7F0E1C80();
    virtual void UnkSlot65() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void UnkSlot66() __asm__("fn_7F0CE4F0");
    virtual void UnkSlot67() __asm__("fn_7F0CE514");
    virtual void Unk7F0E1A4C();
    virtual TBOOL Unk7F0E1A70();
    virtual void UnkSlot70() __asm__("fn_7F0CE63C");
    virtual void UnkSlot71() __asm__("Unk7F0CF0CC__6AEnemy");
    virtual void Unk7F0E19C8();
    virtual TBOOL UnkSlot73() __asm__("fn_7F0E19EC");
    virtual void UnkSlot74() __asm__("fn_7F0C3380");
    virtual void UnkSlot75() __asm__("fn_7F0C33BC");
    virtual void UnkSlot76() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void UnkSlot77() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void Unk7F0E1AD4();
    virtual TBOOL UnkSlot79() __asm__("fn_7F0E1B1C");
    virtual TINT Unk7F0E1D4C();
    virtual void UnkSlot81() __asm__("fn_7F0CC864");
    virtual void UnkSlot82() __asm__("Unk7F0CF07C__6AEnemy");
    virtual void UnkSlot83() __asm__("fn_7F0CE208");
    virtual void UnkSlot84() __asm__("Unk7F0CF094__6AEnemy");
    virtual void *Unk7F0E1C60();
    virtual TFLOAT Unk7F0E1CA0();
    virtual TFLOAT Unk7F0E1C90();
    virtual void UnkSlot88() __asm__("fn_7F0CE184");
    virtual void UnkSlot89() __asm__("fn_7F0CF0AC");
    virtual void UnkSlot90() __asm__("Unk7F0CF0BC__6AEnemy");
    virtual void UnkSlot91() __asm__("Unk7F0CF0C4__6AEnemy");
    virtual void UnkSlot92() __asm__("Unk7F0CCE74__6AEnemy");
    virtual void UnkSlot93() __asm__("fn_7F0CCC30");
    virtual void UnkSlot94() __asm__("fn_7F0CCC80");
    virtual void UnkSlot95() __asm__("fn_7F0CE580");
    virtual void UnkSlot96() __asm__("fn_7F0CE5A4");
    virtual void UnkSlot97() __asm__("Unk7F0CF0D4__6AEnemy");
    virtual void UnkSlot98() __asm__("Unk7F0CF0D8__6AEnemy");
    virtual void UnkSlot99() __asm__("Unk7F0CF0E0__6AEnemy");
    virtual void UnkSlot100() __asm__("Unk7F0CF0E4__6AEnemy");
    virtual void UnkSlot101() __asm__("Unk7F0CF0EC__6AEnemy");
    virtual void UnkSlot102() __asm__("Unk7F0CF0F0__6AEnemy");
    virtual void UnkSlot103() __asm__("Unk7F0CF0F8__6AEnemy");
    virtual void UnkSlot104() __asm__("fn_7F0CEB54");
    virtual void UnkSlot105() __asm__("fn_7F0CEB78");
    virtual void UnkSlot106() __asm__("fn_7F0CD4FC");
    virtual void UnkSlot107() __asm__("Unk7F0CF0FC__6AEnemy");
    virtual void UnkSlot108() __asm__("Unk7F0CF108__6AEnemy");
    virtual void UnkSlot109() __asm__("Unk7F0CF114__6AEnemy");
    virtual void UnkSlot110() __asm__("Unk7F0CF120__6AEnemy");
    virtual void UnkSlot111() __asm__("Unk7F0CF12C__6AEnemy");
    virtual void UnkSlot112() __asm__("Unk7F0CF134__6AEnemy");
    virtual TFLOAT Unk7F0E1C70();
    virtual void UnkSlot114() __asm__("fn_7F0CE474");
    virtual void UnkSlot115() __asm__("fn_7F0CEC04");
    virtual void UnkSlot116() __asm__("Unk7F0CF138__6AEnemy");
    virtual void UnkSlot117() __asm__("Unk7F0CF140__6AEnemy");
    virtual void Unk7F0E1A90();
    virtual TBOOL Unk7F0E1AB4();

    AInsectGuard();

    TUINT8 m_aUnk04[0x8];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[0x54 - 0x0E];
    TFLOAT m_fUnk54;
    TUINT8 m_aUnk58[0x78 - 0x58];
    TUnk7F0E1B94 *m_pUnk78;
    TUINT8 m_aUnk7C[0x134 - 0x7C];
    TUINT m_uUnk134;
    TUINT8 m_aUnk138[0x150 - 0x138];
    TINT m_iUnk150;
    TUINT8 m_aUnk154[0x15C - 0x154];
    TUnk7F0E1DAC *m_pUnk15C;
    TUnk7F0E20F8 *m_pUnk160;
    TUINT8 m_aUnk164[0x1F0 - 0x164];
};

class TUnk7F0E1DAC {
public:
    TUnk7F0E1DAC(AInsectGuard *a_pOwner) __asm__("fn_7F0E1DAC");

    TUINT8 m_aUnk[0xF0];
};

class TUnk7F0E20F8 {
public:
    TUnk7F0E20F8(AInsectGuard *a_pOwner) __asm__("fn_7F0E20F8");

    TUINT8 m_aUnk[0x4C];
};

class TUnkRootData {
public:
    AInsectGuard *m_pOwner;
    TINT m_iUnk04;
};

class TUnk7F0DC700 : public TUnkRootData {
public:
    TUnk7F0DC700() __asm__("fn_7F0DC700");
    virtual ~TUnk7F0DC700();
    TFLOAT Unk7F0DC954() __asm__("fn_7F0DC954");
    TBOOL Unk7F0DC87C(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0DC87C");
    TBOOL Unk7F0DC8E8(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0DC8E8");
};

class TUnk7F0DCA70 : public TUnkRootData {
public:
    TUnk7F0DCA70() __asm__("fn_7F0DCA70");
    virtual ~TUnk7F0DCA70();
    void *Unk7F0DCE10(TINT a_i) __asm__("fn_7F0DCE10");
};

class TUnk7F0E12EC : public TUnk7F0DC700 {
public:
    TUnk7F0E12EC();
    virtual ~TUnk7F0E12EC();
    virtual void Unk7F0CF3C8() __asm__("Unk7F0CF3C8__12TUnk7F0CF19Cf");
    virtual void Unk7F0CF254() __asm__("fn_7F0CF254");
    virtual void Unk7F0D2AA0() __asm__("fn_7F0D2AA0");
    virtual void Unk7F0CFDD0() __asm__("fn_7F0CFDD0");
    virtual void Unk7F0D0220() __asm__("fn_7F0D0220");
    virtual void Unk7F0D02F0() __asm__("fn_7F0D02F0");
    virtual void Unk7F0DC76C() __asm__("fn_7F0DC76C");
    virtual void Unk7F0CF904() __asm__("fn_7F0CF904");
    virtual void Unk7F0D0038() __asm__("fn_7F0D0038");
    virtual void Unk7F0D2ACC() __asm__("fn_7F0D2ACC");
    virtual void Unk7F0D17C8() __asm__("fn_7F0D17C8");
    virtual void Unk7F15F604() __asm__("fn_7F15F604");
    virtual void Unk7F15FD00() __asm__("fn_7F15FD00");
    virtual void Unk7F15EF58() __asm__("fn_7F15EF58");
    virtual void Unk7F15FE18() __asm__("Unk7F15FE18__12TUnk7F15DDE0");
    virtual void Unk7F0CFCE4() __asm__("fn_7F0CFCE4");
    virtual void Unk7F0D00C8() __asm__("fn_7F0D00C8");
    virtual void Unk7F15EFB8() __asm__("fn_7F15EFB8");
    virtual void Unk7F0D2B0C() __asm__("Unk7F0D2B0C__12TUnk7F0CF19C");
    virtual TFLOAT Unk7F0E14D4() const;
    virtual TFLOAT Unk7F0E14E8() const;
    virtual TFLOAT Unk7F0E14FC() const;
    virtual void Unk7F0D132C() __asm__("fn_7F0D132C");
    virtual void Unk7F0D0D40() __asm__("fn_7F0D0D40");
    virtual TBOOL Unk7F0E13BC(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0E13BC");
    virtual TBOOL Unk7F0E1428(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0E1428");
    virtual TFLOAT Unk7F0E1494();
    virtual void Unk7F15F760() __asm__("fn_7F15F760");
    virtual void Unk7F0D2230() __asm__("fn_7F0D2230");
    virtual void Unk7F0D0E74() __asm__("fn_7F0D0E74");
    virtual TINT Unk7F0E1394() const;
    virtual void Unk7F0D0F08() __asm__("fn_7F0D0F08");
    virtual void Unk7F0DA8C4() __asm__("fn_7F0DA8C4");
    virtual void Unk7F0DA900() __asm__("fn_7F0DA900");
    virtual void Unk7F0D0C30() __asm__("fn_7F0D0C30");
    virtual TINT Unk7F0E1358() const;
    virtual TINT Unk7F0E136C() const;
    virtual TINT Unk7F0E1380() const;
    virtual void Unk7F0E1524(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3,
                             TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6) __asm__("fn_7F0E1524");
    virtual TINT Unk7F0E13A8() const;
    virtual void Unk7F0D06F8() __asm__("fn_7F0D06F8");
    virtual TINT Unk7F0E1510() const;

    TUINT8 m_aUnk0C[0x18];
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xC8];
};

class TUnk7F0E15B0 : public TUnk7F0DCA70 {
public:
    TUnk7F0E15B0();
    virtual ~TUnk7F0E15B0();
    virtual void Unk7F160544() __asm__("fn_7F160544");
    virtual void Unk7F1604B0() __asm__("fn_7F1604B0");
    virtual void Unk7F0D4328() __asm__("fn_7F0D4328");
    virtual void Unk7F0C4B9C() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual void *Unk7F0E1688(TINT a_i);
    virtual void Unk7F0D41F4() __asm__("fn_7F0D41F4");
    virtual void Unk7F161390() __asm__("fn_7F161390");
    virtual void Unk7F0DCB2C() __asm__("fn_7F0DCB2C");
    virtual void Unk7F0DCCD8() __asm__("fn_7F0DCCD8");
    virtual void Unk7F0D3E94() __asm__("fn_7F0D3E94");
    virtual void Unk7F0DADB8() __asm__("fn_7F0DADB8");
    virtual TFLOAT Unk7F0E161C();
    virtual TFLOAT Unk7F0E1660() const;
    virtual TFLOAT Unk7F0E1674() const;
    virtual void Unk7F0DAD0C() __asm__("fn_7F0DAD0C");

    TFLOAT Unk7F0D41C4() __asm__("fn_7F0D41C4");

    TUINT8 m_aUnk0C[0x34];
    TUnk7F0E12EC *m_pUnk40;
    TUINT8 m_aUnk44[0x8];
};

TClass *AInsectGuard::GetClass() const { return &ms_oClass; }
TObject *AInsectGuard::CreateTObject() { return (TObject *)new AInsectGuard(); }
TObject *AInsectGuard::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInsectGuard(); }
void AInsectGuard::InitialiseClass() {}
void AInsectGuard::DeinitialiseClass() {}
TClass AInsectGuard::ms_oClass("AInsectGuard", &AEnemy::ms_oClass, AInsectGuard::CreateTObject, AInsectGuard::CreateTObjectInPlace,
                       AInsectGuard::InitialiseClass, AInsectGuard::DeinitialiseClass, 0x10000,
                       sizeof(AInsectGuard), 16);

AInsectGuard::~AInsectGuard() {}

TINT AInsectGuard::Unk7F0E1B94() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT AInsectGuard::Unk7F0E1BA4() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT AInsectGuard::Unk7F0E1C30() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT AInsectGuard::Unk7F0E1C40() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT AInsectGuard::Unk7F0E1C50() { return m_pUnk78->m_pUnk14->m_fUnk10; }
void *AInsectGuard::Unk7F0E1C60() { return m_pUnk78->m_pUnk14->m_pUnk20; }
TFLOAT AInsectGuard::Unk7F0E1C70() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT AInsectGuard::Unk7F0E1C80() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT AInsectGuard::Unk7F0E1C90() { return m_pUnk78->m_pUnk14->m_fUnk74; }
TINT AInsectGuard::Unk7F0E1D4C() { return 9; }

TINT TUnk7F0E12EC::Unk7F0E1358() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk68; }
TINT TUnk7F0E12EC::Unk7F0E136C() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk6C; }
TINT TUnk7F0E12EC::Unk7F0E1380() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk70; }
TINT TUnk7F0E12EC::Unk7F0E1394() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk40; }
TINT TUnk7F0E12EC::Unk7F0E13A8() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk44; }
TFLOAT TUnk7F0E12EC::Unk7F0E14D4() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0E12EC::Unk7F0E14E8() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E12EC::Unk7F0E14FC() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk2C; }
TINT TUnk7F0E12EC::Unk7F0E1510() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk4C; }
TFLOAT TUnk7F0E15B0::Unk7F0E1660() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk30; }
TFLOAT TUnk7F0E15B0::Unk7F0E1674() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk34; }
void *TUnk7F0E15B0::Unk7F0E1688(TINT a_i) { return Unk7F0DCE10(a_i); }
TUnk7F0E15B0::~TUnk7F0E15B0() {}
TUnk7F0E12EC::~TUnk7F0E12EC() {}
void AInsectGuard::Unk7F0E19C8() { Unk7F0C2090(0x13); }
void AInsectGuard::Unk7F0E1A4C() { Unk7F0C2090(1); }
TBOOL AInsectGuard::Unk7F0E1A70() { return Unk7F0C471C(); }
void AInsectGuard::Unk7F0E1A90() { Unk7F0C2090(0x15); }
TBOOL AInsectGuard::Unk7F0E1AB4() { return Unk7F0C471C(); }
TFLOAT AInsectGuard::Unk7F0E1CA0() { return m_pUnk78->m_pUnk14->m_fUnk3C * m_pUnk78->m_pUnk14->m_fUnk3C; }

TUnk7F0E12EC::TUnk7F0E12EC()
{
}

TUnk7F0E15B0::TUnk7F0E15B0()
{
}

AInsectGuard::AInsectGuard()
{
}

TFLOAT TUnk7F0E12EC::Unk7F0E1494()
{
    if (m_iUnk24 == 1)
        return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk90;
    return Unk7F0DC954();
}

TFLOAT TUnk7F0E15B0::Unk7F0E161C()
{
    if (m_pUnk40->m_iUnk24 == 1)
        return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk94;
    return Unk7F0D41C4();
}

void AInsectGuard::Unk7F0E1784()
{
    m_pUnk15C = new TUnk7F0E1DAC(this);
}

void AInsectGuard::Unk7F0E17CC()
{
    m_pUnk160 = new TUnk7F0E20F8(this);
}

void AInsectGuard::Unk7F0E1924(TINT a_iUnk)
{
    if (a_iUnk == 0x2d)
        Unk7F0E1A90();
    AEnemy::Unk7F0D9E90(a_iUnk);
}

void AInsectGuard::Unk7F0E197C()
{
    if (m_iUnk150 != 0x2d) {
        AEnemy::Unk7F0D9F10();
    } else {
        Unk7F0E1AB4();
    }
}

void AInsectGuard::Unk7F0E1AD4()
{
    AEnemy::Unk7F0CE758();
    if (m_uUnk134 + 1 > 1)
        Unk7F0C2090(0xf);
}

TBOOL TUnk7F0E12EC::Unk7F0E13BC(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;
    if (a_iUnk == 1) {
        *a_pUnk1 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk80;
        *a_pUnk2 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk84;
        return TTRUE;
    }
    return Unk7F0DC87C(a_pUnk1, a_pUnk2, a_iUnk);
}

TBOOL TUnk7F0E12EC::Unk7F0E1428(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;
    if (a_iUnk == 1) {
        *a_pUnk1 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk88;
        *a_pUnk2 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk8C;
        return TTRUE;
    }
    return Unk7F0DC8E8(a_pUnk1, a_pUnk2, a_iUnk);
}

void TUnk7F0E12EC::Unk7F0E1524(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3,
                             TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
{
    *a_pUnk1 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk50;
    *a_pUnk2 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk60;
    *a_pUnk3 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk54;
    *a_pUnk4 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk64;
    *a_pUnk5 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk58;
    *a_pUnk6 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk5C;
}

void AInsectGuard::UnkSlot8()
{
    UnkSlot26(*m_pUnk78->m_pUnk14->m_pVec0C);
    Unk7F0CC7D0();
}

void AInsectGuard::UnkSlot34(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x0F:
    case 0x10:
        Unk7F0CCC04(TFALSE);
        break;
    case 0x13:
    case 0x14:
        Unk7F0CCC04(TFALSE);
        return;
    default:
        break;
    }
    Unk7F0CD228(a_iUnk);
}


TBOOL AInsectGuard::UnkSlot73()
{
    if (m_iState == 0x13) {
        if (Unk7F0C21CC() != TFALSE)
            Unk7F0C2090(m_iState + 1);
        return TFALSE;
    }
    return Unk7F0C21CC();
}

TBOOL AInsectGuard::UnkSlot79()
{
    switch (m_iState) {
    case 0x0F:
        if (Unk7F0CE7B0() != TFALSE)
            Unk7F0C2090(0x10);
        break;
    case 0x10:
        return Unk7F0CE7B0();
    default:
        return TTRUE;
    }
    return TFALSE;
}
