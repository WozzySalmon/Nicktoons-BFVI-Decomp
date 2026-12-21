// Unit 0x7F0FEF50-0x7F10C694: APlayerEntity.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"

class APropClimbable {
public:
    static TClass ms_oClass;
};

class TUnk80135580 {
public:
    TUINT8 m_aUnk00[0x14];
    TFLOAT m_fUnk14;
    TUINT8 m_aUnk18[0x0C];
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x30];
    TFLOAT m_fUnk58;
    TUINT8 m_aUnk5C[0x124 - 0x5C];
    TFLOAT m_fUnk124;
    TFLOAT m_fUnk128;
    TFLOAT m_fUnk12C;
    TFLOAT m_fUnk130;
    TFLOAT m_fUnk134;
};

static TUnk80135580 *ms_pUnk80135580 __asm__("lbl_80135580");

struct TUnk7F0933C8 {
    TINT m_iUnk00;
    TUINT8 m_aUnk04[0xCC];

    TBOOL IsActive() const { return m_iUnk00 & 1; }
    void Unk7F093670(const TMatrix44 &a_rcMatrix) __asm__("fn_7F093670");
    void Unk7F093A6C() __asm__("fn_7F093A6C");
};

struct TUnkSlot96 {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x14 - 0x0C];
    TINT m_iUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TINT m_iUnk20;
    TINT m_iUnk24;
    TINT m_iUnk28;
    TINT m_iUnk2C;
    TINT m_iUnk30;
    TINT m_iUnk34;
    TINT m_iUnk38;
    TINT m_iUnk3C;
    TINT m_iUnk40;
    TINT m_iUnk44;
    TINT m_iUnk48;
    TINT m_iUnk4C;
    TINT m_iUnk50;
    TINT m_iUnk54;
    TINT m_iUnk58;
    TINT m_iUnk5C;
    TINT m_iUnk60;
    TUINT8 m_aUnk64[0x68 - 0x64];
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
    TINT m_iUnk74;
    TINT m_iUnk78;
    TINT m_iUnk7C;
    TINT m_iUnk80;
    TINT m_iUnk84;
    TINT m_iUnk88;
    TINT m_iUnk8C;
    TINT m_iUnk90;
    TINT m_iUnk94;
    TINT m_iUnk98;
    TINT m_iUnk9C;
    TINT m_iUnkA0;
    TINT m_iUnkA4;
    TINT m_iUnkA8;
    TINT m_iUnkAC;
    TUINT8 m_aUnkB0[0xC8 - 0xB0];
    TINT m_iUnkC8;
    TUINT8 m_aUnkCC[0xD4 - 0xCC];
    TINT m_iUnkD4;
};

struct TUnkSlot102 {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TINT m_iUnk20;
};

class TUnk7F12385CPair {
public:
    void *m_pUnk0;
    void *m_pUnk4;

    TBOOL IsValid() const
    {
        TBOOL bValid = TTRUE;
        if (m_pUnk0 == TNULL)
            bValid = TFALSE;
        return bValid;
    }
};

struct TUnk1B0 {
    TUINT8 m_aUnk00[0x08];
    TUnk7F12385CPair m_oPair;
    TUINT8 m_aUnk10[0x1C - 0x10];
    TFLOAT m_fUnk1C;
    TUINT8 m_aUnk20[0x110 - 0x20];
    TFLOAT m_fUnk110;
    TUINT8 m_aUnk114[0x120 - 0x114];
    TINT m_iUnk120;
    TINT m_iUnk124;
};

struct TUnk4A00 {
    TUINT8 m_aUnk00[0x28];
    TFLOAT m_fUnk28;
};

struct TUnkModel {
    TUINT8 m_aUnk00[0x30];
    TVector4 m_vUnk30;
    TUINT8 m_aUnk40[0x04];
    TFLOAT m_fUnk44;
    TUINT8 m_aUnk48[0x290 - 0x48];
    TVector4 m_vUnk290;
    TBOOL Unk7F0BF3E0(TFLOAT a_fUnk) __asm__("fn_7F0BF3E0");
    void Unk7F0C1170(const TVector4 &a_rcVec) __asm__("fn_7F0C1170");
};

struct TUnk7F0C49F8 {
    TUINT8 m_aUnk[0x20];
    TINT m_iUnk20;
    TBOOL Unk7F166F64() __asm__("fn_7F166F64");
    void SetState(TINT a_iState) __asm__("fn_7F166AFC");
};

struct TUnk7F0CC3F8 {
    TFLOAT Unk7F162534(TINT a_iState) __asm__("fn_7F162534");
};

struct TUnk7F10E2B8Result {
    TUINT8 m_aUnk[0xE0];
    TVector4 m_vUnkE0;
};

class TUnk8013558C {
public:
    TINT Unk7F10EB48(void *a_pObject) __asm__("fn_7F10EB48");
    TUnk7F10E2B8Result *Unk7F10E2B8(TINT a_iKey) __asm__("fn_7F10E2B8");
};

extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

class TUnk7F00A754 {
public:
    TINT Unk7F00CE40(void *a_pUnk, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_7F00CE40");
};

extern TUnk7F00A754 *lbl_8013509C __asm__("lbl_8013509C");

struct AEntityIOPacket {
    TINT m_iUnk0;
    void *m_pUnk4;
};

extern AEntityIOPacket lbl_80136260 __asm__("lbl_80136260");

extern TFLOAT lbl_8011F850[5] __asm__("lbl_8011F850");
extern TFLOAT lbl_8011F864[5] __asm__("lbl_8011F864");
extern TFLOAT lbl_8011F878[5] __asm__("lbl_8011F878");
extern const TFLOAT lbl_80061ABC[] __asm__("lbl_80061ABC");

struct TUnk7F090298 {
    TUINT8 m_aUnk00[0x30];
    void Unk7F09037C(void *a_pArg1, void *a_pArg2, bool a_bArg3) __asm__("fn_7F09037C");
};

class ABaseEntity : public TObject {
public:
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void HandleEntityIO(TObject *a_pCaller, const AEntityIOPacket &a_rPacket);
};

class ACharEntity : public TObject {
public:
    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x08];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x02];
    TMatrix44 m_mUnk10;
    TUINT8 m_aUnk50[0x6C - 0x50];
    TFLOAT m_fUnk6C;
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x120 - 0x74];
    TINT m_iUnk120;
    TUINT8 m_aUnk124[0x10];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[0x08];
    TVector4 m_vUnk140;
    TUINT8 m_aUnk150[0x20];
};

class APlayerEntity : public ACharEntity {
    TDECLARE_CLASS();

public:
    virtual ~APlayerEntity();
    virtual void Vfn4() __asm__("fn_7F101590");
    virtual void Vfn5() __asm__("fn_7F0C4788");
    virtual void Vfn6() __asm__("fn_7F0FF594");
    virtual void Vfn7() __asm__("fn_7F0FF464");
    virtual void Vfn8() __asm__("Destroy__11ABaseEntity");
    virtual void VfnUnk7F0FF3DC() __asm__("fn_7F0FF3DC");
    virtual void Vfn10() __asm__("fn_7F0C23A4");
    virtual void Vfn11() __asm__("fn_7F0C27FC");
    virtual void Vfn12() __asm__("fn_7F10A088");
    virtual void Vfn13() __asm__("fn_7F1080C8");
    virtual void Vfn14() __asm__("fn_7F0C2870");
    virtual void Vfn15() __asm__("fn_7F0C289C");
    virtual void Vfn16() __asm__("fn_7F0CC3F0");
    virtual TUnk7F0CC3F8 *Vfn17() __asm__("fn_7F0CC3F8");
    virtual TUnk4A00 *Vfn18() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void Vfn19() __asm__("fn_7F0CC400");
    virtual void Vfn20() __asm__("fn_7F0FFA80");
    virtual void Vfn21() __asm__("fn_7F0C457C");
    virtual void Vfn22() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Vfn23() __asm__("fn_7F101A4C");
    virtual void *Vfn24() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual TFLOAT Unk7F10C1AC();
    virtual void Vfn26() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Vfn27() __asm__("fn_7F0C2284");
    virtual void Vfn28() __asm__("fn_7F0C29C4");
    virtual void Vfn29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Vfn30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Vfn31() __asm__("fn_7F0C29A0");
    virtual void Vfn32() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Vfn33() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Vfn34() __asm__("fn_7F0C22DC");
    virtual void Vfn35() __asm__("fn_7F101138");
    virtual void Vfn36() __asm__("fn_7F10091C");
    virtual void Vfn37() __asm__("fn_7F0CC408");
    virtual void Pure38() = 0;
    virtual void Vfn39() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual TUnk7F0C49F8 *Vfn40() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnkModel *Vfn41() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void Vfn42() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual void Vfn43() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual void Vfn44() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Vfn45() __asm__("Unk7F0C4A40__11ACharEntity");
    virtual void Vfn46() __asm__("fn_7F1085C4");
    virtual void Vfn47() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Vfn48() __asm__("fn_7F108A30");
    virtual void Vfn49(void *a_pArg1, void *a_pArg2) __asm__("fn_7F108B2C");
    virtual void Vfn50() __asm__("Unk7F0C4A54__11ACharEntity");
    virtual void Vfn51() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Vfn52() __asm__("fn_7F1078A0");
    virtual void Vfn53() __asm__("fn_7F107AE4");
    virtual void Pure54() = 0;
    virtual void Pure55() = 0;
    virtual void Vfn56() __asm__("fn_7F0C2F78");
    virtual void Vfn57() __asm__("fn_7F0C3440");
    virtual void Vfn58() __asm__("fn_7F1073D8");
    virtual void Vfn59() __asm__("fn_7F0C3174");
    virtual void Vfn60() __asm__("fn_7F108944");
    virtual void Vfn61() __asm__("fn_7F0C3EA4");
    virtual void Vfn62() __asm__("fn_7F1055E8");
    virtual TFLOAT *Vfn63() __asm__("fn_7F0FF6D8");
    virtual void Vfn64() __asm__("fn_7F107BD4");
    virtual void Vfn65() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void Vfn66() __asm__("fn_7F10BB74");
    virtual void Vfn67() __asm__("fn_7F108C8C");
    virtual void Vfn68() __asm__("Unk7F0C4A9C__11ACharEntity");
    virtual void Vfn69() __asm__("Unk7F0C4AA4__11ACharEntity");
    virtual void Vfn70() __asm__("Unk7F0C4AA8__11ACharEntity");
    virtual void Vfn71() __asm__("fn_7F108D14");
    virtual void Vfn72() __asm__("fn_7F108FA4");
    virtual void Vfn73() __asm__("fn_7F109114");
    virtual void Vfn74() __asm__("fn_7F1091BC");
    virtual void Vfn75() __asm__("fn_7F0C3380");
    virtual void Vfn76() __asm__("fn_7F0C33BC");
    virtual void Vfn77() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void Vfn78() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void Vfn79() __asm__("Unk7F0C4AD4__11ACharEntity");
    virtual void Vfn80() __asm__("Unk7F0C4AD8__11ACharEntity");
    virtual TINT Unk7F10C128();
    virtual void Vfn82(TUnk1B0 *a_pUnk1B0, TINT a_iUnk) __asm__("fn_7F0FF768");
    virtual TINT Unk7F10C130();
    virtual void Vfn84() __asm__("fn_7F109268");
    virtual void Vfn85() __asm__("fn_7F10B7E0");
    virtual TINT Unk7F10C138();
    virtual TINT Unk7F10C140();
    virtual void Vfn88() __asm__("fn_7F10A41C");
    virtual void Vfn89() __asm__("fn_7F10A030");
    virtual TBOOL Vfn90(TINT a_iUnk) __asm__("Vfn90__13APlayerEntity");
    virtual TINT VfnUnk7F10BA34() __asm__("fn_7F10BA34");
    virtual void Pure92() = 0;
    virtual void Pure93() = 0;
    virtual TINT Unk7F10BA9C();
    virtual void Vfn95() __asm__("fn_7F1007B8");
    virtual TUnkSlot96 *UnkSlot96() = 0;
    virtual void Pure97() = 0;
    virtual void Pure98() = 0;
    virtual void Pure99() = 0;
    virtual void Pure100() = 0;
    virtual void Pure101() = 0;
    virtual TUnkSlot102 *Pure102() = 0;
    virtual TINT Unk7F10C148();
    virtual TINT Unk7F10C150();
    virtual void Pure105() = 0;
    virtual TFLOAT UnkSlot106() = 0;
    virtual TINT Pure107() = 0;
    virtual TINT Unk7F10C158();
    virtual void Pure109() = 0;
    virtual void Pure110() = 0;
    virtual void Pure111() = 0;
    virtual void Vfn112() __asm__("fn_7F102094");
    virtual void Vfn113() __asm__("fn_7F101D98");
    virtual void Vfn114() __asm__("fn_7F102B80");
    virtual void Vfn115() __asm__("fn_7F104318");
    virtual void Unk7F104BF4();
    virtual void Vfn117() __asm__("fn_7F104CA4");
    virtual void Vfn118() __asm__("fn_7F1054E0");
    virtual void Vfn119() __asm__("fn_7F10833C");
    virtual void Vfn120() __asm__("fn_7F107E6C");
    virtual void Vfn121() __asm__("fn_7F105430");
    virtual void Vfn122() __asm__("fn_7F109620");
    virtual void Vfn123() __asm__("fn_7F10991C");
    virtual void Vfn124() __asm__("fn_7F10A698");
    virtual void Vfn125() __asm__("fn_7F10A984");
    virtual void Vfn126() __asm__("fn_7F1058AC");
    virtual TBOOL Vfn127(TINT a_iUnk) __asm__("fn_7F10C258");    virtual TBOOL Vfn128(TINT a_iUnk) __asm__("fn_7F10C1B8");
    virtual TBOOL Unk7F10C160(TINT a_iUnk) __asm__("Unk7F10C160__13APlayerEntity");
    virtual TBOOL Unk7F10C168(TINT a_iUnk) __asm__("Unk7F10C168__13APlayerEntity");
    virtual TBOOL Vfn131(TINT a_iUnk) __asm__("fn_7F1063B4");
    virtual TBOOL VfnUnk7F1097FC(TINT a_iUnk) __asm__("fn_7F1097FC");
    virtual void Vfn133() __asm__("fn_7F1067F4");
    virtual void Vfn134() __asm__("fn_7F106EBC");
    virtual void Vfn135() __asm__("fn_7F107134");
    virtual void Vfn136() __asm__("fn_7F107424");
    virtual void Vfn137() __asm__("fn_7F1095CC");
    virtual void Vfn138() __asm__("fn_7F108418");
    virtual void Vfn139() __asm__("fn_7F105FBC");
    virtual void Vfn140() __asm__("fn_7F105C64");
    virtual void Vfn141() __asm__("fn_7F105B84");
    virtual TINT Unk7F10C170();
    virtual void Vfn143() __asm__("fn_7F106240");
    virtual void Vfn144() __asm__("fn_7F1064C0");
    virtual void Vfn145() __asm__("fn_7F106590");
    virtual TINT Unk7F10C178();
    virtual TBOOL Vfn147() __asm__("fn_7F105354");
    virtual TINT Unk7F10C180();
    virtual TBOOL Vfn149() __asm__("fn_7F1066D8");
    virtual TINT Unk7F10C188(TINT a_iUnk) __asm__("Unk7F10C188__13APlayerEntity");
    virtual void Vfn151() __asm__("fn_7F108270");
    virtual TINT Unk7F10C190();
    virtual void Vfn153() __asm__("fn_7F10C32C");
    virtual TINT Unk7F10C198();
    virtual void Vfn155() __asm__("fn_7F10986C");
    virtual void Unk7F10C1A0();
    virtual TINT Unk7F10C1A4();
    virtual TBOOL VfnUnk7F10C4CC(TINT a_iUnk) __asm__("fn_7F10C4CC");
    virtual void Vfn159() __asm__("fn_7F10BD4C");

    TBOOL Unk7F1088E4() __asm__("fn_7F1088E4");
    void Unk7F108814(TINT a_iUnk) __asm__("fn_7F108814");
    void Unk7F109DA8() __asm__("fn_7F109DA8");
    TVector4 Unk7F10BC6C() __asm__("fn_7F10BC6C");
    TFLOAT Unk7F10BCCC() __asm__("fn_7F10BCCC");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0C3E38(void *a_pArg1, void *a_pArg2) __asm__("fn_7F0C3E38");
    void Unk7F1019BC() __asm__("fn_7F1019BC");
    void Unk7F104BF8() __asm__("fn_7F104BF8");
    void Unk7F109D0C() __asm__("fn_7F109D0C");
    TBOOL Unk7F109F9C() __asm__("fn_7F109F9C");
    TVector4 *Unk7F10B95C() __asm__("fn_7F10B95C");
    void Unk7F10BAA4(TINT a_iUnk) __asm__("fn_7F10BAA4");
    void Unk7F0FF9CC(TINT a_iState) __asm__("Unk7F0FF9CC__13APlayerEntity");

    TFLOAT m_fUnk170;
    TUINT8 m_aUnk174[0x0C];
    TUnk7F090298 m_oUnk180;
    TUnk1B0 *m_pUnk1B0;
    TINT m_iUnk1B4;
    ABaseEntity *m_pUnk1B8;
    TUINT32 m_uiUnk1BC;
    TINT m_iUnk1C0;
    TUINT8 m_uiUnk1C4;
    TUINT8 m_aUnk1C5[0x208 - 0x1C5];
    TINT m_iUnk208;
    TUINT8 m_aUnk20C[0x34];
    TUnk7F0933C8 m_oUnk240;
    TUnk7F0933C8 m_oUnk310;
    TUnk7F0933C8 m_oUnk3E0;
    TUINT8 m_aUnk4B0[0x0C];
    TFLOAT m_fUnk4BC;
    TUINT8 m_aUnk4C0[0x20];
};

TDEFINE_CLASS_NORUNTIME(APlayerEntity, ACharEntity, 0x0, 1);

TINT APlayerEntity::Unk7F10C128() { return -1; }
TINT APlayerEntity::Unk7F10C130() { return m_iUnk208; }
TINT APlayerEntity::Unk7F10C138() { return 0; }
TINT APlayerEntity::Unk7F10C140() { return 0; }
TINT APlayerEntity::Unk7F10C148() { return -1; }
TINT APlayerEntity::Unk7F10C150() { return 0; }
TINT APlayerEntity::Unk7F10C158() { return -1; }
TBOOL APlayerEntity::Unk7F10C160(TINT a_iUnk) { return TFALSE; }
TBOOL APlayerEntity::Unk7F10C168(TINT a_iUnk) { return TFALSE; }
TINT APlayerEntity::Unk7F10C170() { return 0; }
TINT APlayerEntity::Unk7F10C178() { return 0; }
TINT APlayerEntity::Unk7F10C180() { return 0; }
TINT APlayerEntity::Unk7F10C188(TINT a_iUnk) { return 0; }
TINT APlayerEntity::Unk7F10C190() { return 0; }
TINT APlayerEntity::Unk7F10C198() { return 0; }
TINT APlayerEntity::Unk7F10C1A4() { return 1; }
TFLOAT APlayerEntity::Unk7F10C1AC() { return ms_pUnk80135580->m_fUnk58; }
TINT APlayerEntity::Unk7F10BA9C() { return 0x34; }
void APlayerEntity::Unk7F104BF4() {}
void APlayerEntity::Unk7F10C1A0() {}

TINT fn_7F169F80(TFLOAT a_fValue) __asm__("fn_7F169F80");

void APlayerEntity::VfnUnk7F0FF3DC()
{
    Vfn41()->m_fUnk44 = ms_pUnk80135580->m_fUnk14;
    Vfn18()->m_fUnk28 = ms_pUnk80135580->m_fUnk24;
    Vfn18();
}

void APlayerEntity::Unk7F108814(TINT a_iUnk)
{
    m_iUnk208 = a_iUnk;
    if (a_iUnk != 0) {
        Vfn41()->Unk7F0C1170(TVector4::VEC_ZERO);
    }
    if (!m_oUnk240.IsActive()) {
        m_oUnk3E0.Unk7F093670(m_mUnk10);
        m_oUnk240.Unk7F093A6C();
    }
}

TBOOL APlayerEntity::Unk7F1088E4()
{
    if (m_iUnk120 == 0)
        return VfnUnk7F10C4CC(m_iUnk0C) != 0;
    return TTRUE;
}

TBOOL APlayerEntity::VfnUnk7F1097FC(TINT a_iUnk)
{
    TUnkSlot96 *pSlot = UnkSlot96();
    return pSlot->m_iUnk44 == a_iUnk || pSlot->m_iUnk48 == a_iUnk || pSlot->m_iUnk4C == a_iUnk;
}

void APlayerEntity::Unk7F109DA8()
{
    SetState(UnkSlot96()->m_iUnk00);
    m_uiUnk1BC &= ~0xC00u;
    m_fUnk4BC = 0.0f;
}

TVector4 APlayerEntity::Unk7F10BC6C()
{
    return m_vUnk140 * 1.7f;
}

TFLOAT APlayerEntity::Unk7F10BCCC()
{
    switch (m_iUnk134) {
    case 1:
        return ms_pUnk80135580->m_fUnk124;
    case 2:
        return ms_pUnk80135580->m_fUnk128;
    case 4:
        return ms_pUnk80135580->m_fUnk130;
    case 3:
        return ms_pUnk80135580->m_fUnk12C;
    case 5:
        return ms_pUnk80135580->m_fUnk134;
    default:
        return 0.0f;
    }
}

TFLOAT *APlayerEntity::Vfn63()
{
    if (Vfn128(m_iUnk0C) == TTRUE)
        return lbl_8011F864;
    if (VfnUnk7F10C4CC(m_iUnk0C) != TFALSE)
        return lbl_8011F878;
    return lbl_8011F850;
}

void APlayerEntity::Unk7F1019BC()
{
    bool bActive = (*m_pUnk70 & 0x4) != 0;
    if (bActive) {
        void *pUnk = Vfn24();
        bool bFlag = (*m_pUnk70 & 0x8000) != 0;
        m_oUnk180.Unk7F09037C(&m_mUnk10, pUnk, bFlag);
    }
}

void APlayerEntity::Unk7F104BF8()
{
    if (m_iUnk120 == 0) {
        bool bSet = (m_uiUnk1BC & 0x4) != 0;
        if (!bSet) {
            if (Vfn147() == TTRUE) {
                if (Vfn40()->Unk7F166F64() != 0)
                    m_uiUnk1BC |= 0x4u;
                else
                    m_uiUnk1BC &= ~0x4u;
            }
        }
    }
}

void APlayerEntity::Vfn67()
{
    if (m_uiUnk1BC & 0x100)
        SetState(UnkSlot96()->m_iUnkAC);
    else
        SetState(UnkSlot96()->m_iUnk00);
}

void APlayerEntity::Vfn73()
{
    if (Vfn40()->m_iUnk20 != 0) {
        m_uiUnk1BC |= 0x2u;
        m_iUnk1C0 = Pure107();
        m_iUnk1B4 = Vfn40()->m_iUnk20;
        m_uiUnk1C4 = 1;
        SetState(m_iUnk1C0);
    }
}

void APlayerEntity::Unk7F109D0C()
{
    TINT iState = UnkSlot96()->m_iUnkD4;
    SetState(iState);
    m_fUnk170 = Vfn17()->Unk7F162534(iState);
    m_pUnk1B8->HandleEntityIO(this, lbl_80136260);
}

TBOOL APlayerEntity::Unk7F109F9C()
{
    if (UnkSlot96()->m_iUnkD4 == m_iUnk0C) {
        if (m_fUnk6C >= m_fUnk170) {
            SetState(UnkSlot96()->m_iUnk00);
        } else {
            return TFALSE;
        }
    }
    return TTRUE;
}

TVector4 *APlayerEntity::Unk7F10B95C()
{
    TUnk7F10E2B8Result *pResult = lbl_8013558C->Unk7F10E2B8(lbl_8013558C->Unk7F10EB48(this));
    if (pResult != TNULL) {
        if (TVector4::VEC_ZERO.IsEqual(pResult->m_vUnkE0) != TTRUE)
            return &pResult->m_vUnkE0;
    }
    return &Vfn41()->m_vUnk290;
}

void APlayerEntity::Unk7F10BAA4(TINT a_iUnk)
{
    if (m_pUnk1B0 == TNULL)
        return;
    TUnk7F12385CPair oPair = m_pUnk1B0->m_oPair;
    if (oPair.IsValid() == TTRUE)
        lbl_8013509C->Unk7F00CE40(oPair.m_pUnk4, a_iUnk, lbl_8013558C->Unk7F10EB48(this), 0, 0);
}

TBOOL APlayerEntity::Vfn128(TINT a_iUnk)
{
    TBOOL bResult = TFALSE;
    if (Unk7F10C168(a_iUnk) != 0 || Unk7F10C160(a_iUnk) != 0 || UnkSlot96()->m_iUnkC8 == a_iUnk)
        bResult = TTRUE;
    return bResult;
}

void APlayerEntity::Unk7F0FF9CC(TINT a_iState)
{
    if (a_iState != 4) {
        TUnk1B0 *pUnk = m_pUnk1B0;
        Vfn82(TNULL, 0);
        m_pUnk1B0 = pUnk;
        Vfn40()->SetState(a_iState);
        return;
    }
    if (m_iUnk120 == 0 && m_pUnk1B0 != TNULL) {
        Vfn82(m_pUnk1B0, 0);
    }
}

TBOOL APlayerEntity::Vfn90(TINT a_iUnk)
{
    TUnkSlot96 *pSlot = UnkSlot96();
    if (pSlot->m_iUnk70 == a_iUnk || pSlot->m_iUnk74 == a_iUnk || pSlot->m_iUnk78 == a_iUnk ||
        pSlot->m_iUnk7C == a_iUnk || pSlot->m_iUnk80 == a_iUnk || pSlot->m_iUnk84 == a_iUnk ||
        pSlot->m_iUnk88 == a_iUnk || pSlot->m_iUnk8C == a_iUnk || pSlot->m_iUnk90 == a_iUnk)
        return TTRUE;
    return TFALSE;
}

TBOOL APlayerEntity::Vfn131(TINT a_iUnk)
{
    TUnkSlot96 *pSlot = UnkSlot96();
    TBOOL bResult = TFALSE;
    if (a_iUnk == pSlot->m_iUnk14 || a_iUnk == pSlot->m_iUnk18 || a_iUnk == pSlot->m_iUnk1C ||
        a_iUnk == pSlot->m_iUnk20 || a_iUnk == pSlot->m_iUnk24 || a_iUnk == pSlot->m_iUnk28 ||
        a_iUnk == pSlot->m_iUnk2C || a_iUnk == pSlot->m_iUnk30 || a_iUnk == pSlot->m_iUnk34 ||
        a_iUnk == pSlot->m_iUnk38 || a_iUnk == pSlot->m_iUnk3C || a_iUnk == pSlot->m_iUnk40 ||
        a_iUnk == pSlot->m_iUnk50 || a_iUnk == pSlot->m_iUnk58 || a_iUnk == pSlot->m_iUnk54 ||
        a_iUnk == pSlot->m_iUnk5C)
        bResult = TTRUE;
    return bResult;
}

void APlayerEntity::Vfn49(void *a_pArg1, void *a_pArg2)
{
    TUnkSlot96 *pSlot = UnkSlot96();
    TINT iState = m_iUnk0C;
    TUnkSlot102 *pSlot102 = Pure102();
    TBOOL bMatch = (pSlot102->m_iUnk00 == iState || pSlot102->m_iUnk04 == iState ||
                    pSlot102->m_iUnk08 == iState || pSlot102->m_iUnk0C == iState ||
                    pSlot102->m_iUnk10 == iState || pSlot102->m_iUnk14 == iState ||
                    pSlot102->m_iUnk18 == iState || pSlot102->m_iUnk1C == iState ||
                    pSlot102->m_iUnk20 == iState) ? TTRUE : TFALSE;
    if (bMatch) {
        SetState(Pure102()->m_iUnk00);
        return;
    }
    if (pSlot->m_iUnk18 == iState || pSlot->m_iUnk24 == iState ||
        pSlot->m_iUnk30 == iState || pSlot->m_iUnk3C == iState) {
        SetState(iState + 1);
        return;
    }
    Unk7F0C3E38(a_pArg1, a_pArg2);
}

TBOOL APlayerEntity::Vfn149()
{
    if (Vfn41()->Unk7F0BF3E0(lbl_80061ABC[0]) == TFALSE) {
        TINT iUnk = m_iUnk0C;
        TUnkSlot96 *pSlot = UnkSlot96();
        TBOOL bUnk = TFALSE;
        if (pSlot->m_iUnk68 == iUnk || pSlot->m_iUnk6C == iUnk)
            bUnk = TTRUE;
        if (bUnk == TFALSE)
            return TFALSE;
    }
    TINT iUnk = m_iUnk0C;
    if (Vfn127(iUnk) == TTRUE)
        return TTRUE;
    if (Unk7F10C188(iUnk) == 1)
        return TTRUE;
    return UnkSlot96()->m_iUnk68 == iUnk;
}
