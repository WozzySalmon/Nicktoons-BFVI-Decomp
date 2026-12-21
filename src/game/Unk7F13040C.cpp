// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropWaterSoak: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity : public TObject {
public:
    static TClass ms_oClass;

    virtual void Unk3();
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk80();
};

class AInvisibleEntity : public TObject {
public:
    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();
    static TClass ms_oClass;

    virtual void Unk3() __asm__("fn_7F0C210C");
    virtual void Unk4() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk5() __asm__("fn_7F0C211C");
    virtual void Unk6() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7() __asm__("Destroy__11ABaseEntity");
    virtual void Unk8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(void *a_pArg) __asm__("fn_7F0C23A4");
    virtual void Unk10() __asm__("fn_7F0C27FC");
    virtual void Unk11() __asm__("fn_7F0C2808");
    virtual void Unk12() __asm__("fn_7F0C9724");
    virtual void Unk13() __asm__("fn_7F0C2870");
    virtual void Unk14() __asm__("fn_7F0C97F4");
    virtual void Unk15() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Unk16() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual void Unk17() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk18() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Unk7F0C2938(TObject *a_pObject, TINT *a_pState) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk20() __asm__("fn_7F0C293C");
    virtual void Unk21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk22() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual void Unk23() __asm__("Unk7F0C9A40__16AInvisibleEntity");
    virtual void Unk24() __asm__("fn_7F0C297C");
    virtual void Unk25() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk26() __asm__("fn_7F0C9684");
    virtual void Unk27() __asm__("fn_7F0C29C4");
    virtual TBOOL Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual TBOOL Unk29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk30() __asm__("fn_7F0C29A0");
    virtual void Unk31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Unk33() __asm__("fn_7F0C22DC");
    virtual void Unk34() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk35() __asm__("OnEnterState__11ABaseEntityi");
};

class APropWaterSoak : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropWaterSoak();

    APropWaterSoak();

    virtual void Unk7F0C23A4(void *a_pArg);
    virtual void Unk7F0C2938(TObject *a_pObject, TINT *a_pState);
    virtual TBOOL Unk7F0C2990() { return TTRUE; }

    TUINT8 m_aUnk[0x9c];
};

TClass *APropWaterSoak::GetClass() const { return &ms_oClass; }
TObject *APropWaterSoak::CreateTObject() { return (TObject *)new APropWaterSoak(); }
TObject *APropWaterSoak::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWaterSoak(); }
void APropWaterSoak::InitialiseClass() {}
void APropWaterSoak::DeinitialiseClass() {}
TClass APropWaterSoak::ms_oClass("APropWaterSoak", &AInvisibleEntity::ms_oClass, APropWaterSoak::CreateTObject, APropWaterSoak::CreateTObjectInPlace,
                       APropWaterSoak::InitialiseClass, APropWaterSoak::DeinitialiseClass, 0x10000,
                       sizeof(APropWaterSoak), 16);

APropWaterSoak::APropWaterSoak() {}

APropWaterSoak::~APropWaterSoak() {}

void APropWaterSoak::Unk7F0C23A4(void *a_pArg)
{
    AInvisibleEntity::Unk7F0C23A4(a_pArg);
}

void APropWaterSoak::Unk7F0C2938(TObject *a_pObject, TINT *a_pState)
{
    if (*a_pState == 2) {
        if (a_pObject->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            ((APlayerEntity *)a_pObject)->Unk80();
        }
    }
}
