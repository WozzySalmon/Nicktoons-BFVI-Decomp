// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupParrotFeather: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "toshi/TStringManager.h"

class APickupSolid {
public:
    static TClass ms_oClass;
};

class ARandom : public TObject, public TSingleton<ARandom> {
public:
    TRandom m_oRandom;
};

extern ARandom *lbl_801350B8;

class APickupParrotFeather {
    TDECLARE_CLASS();

public:
    APickupParrotFeather() __asm__("fn_7F13CE8C");
    void Unk7F13C7E8() __asm__("fn_7F13C7E8");
    virtual void Unk7F13D100();

    TUINT8 m_aUnk[0x160];
    TFLOAT m_fUnk160;
    TFLOAT m_fUnk164;
    TUINT8 m_aUnk168[0x14];
};

TClass *APickupParrotFeather::GetClass() const { return &ms_oClass; }
TObject *APickupParrotFeather::CreateTObject() { return (TObject *)new APickupParrotFeather(); }
TObject *APickupParrotFeather::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupParrotFeather(); }
void APickupParrotFeather::InitialiseClass() {}
void APickupParrotFeather::DeinitialiseClass() {}
TClass APickupParrotFeather::ms_oClass("APickupParrotFeather", &APickupSolid::ms_oClass, APickupParrotFeather::CreateTObject, APickupParrotFeather::CreateTObjectInPlace,
                       APickupParrotFeather::InitialiseClass, APickupParrotFeather::DeinitialiseClass, 0x10000,
                       sizeof(APickupParrotFeather), 16);

void APickupParrotFeather::Unk7F13D100()
{
    Unk7F13C7E8();
    TFLOAT fX = lbl_801350B8->m_oRandom.GetFloat();
    TFLOAT fZ = lbl_801350B8->m_oRandom.GetFloat();
    TVector4 vDirection(fX, 0.0f, fZ);
    vDirection.Normalise();
    m_fUnk160 = vDirection.x * 3.0f;
    m_fUnk164 = vDirection.z * 3.0f;
}

TINT Unk7F13CB74(const TCHAR *a_szName)
{
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BoarTusks", -1) == 0)
        return 0;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BoarTusksGolden", -1) == 0)
        return 1;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_AlienFruit", -1) == 0)
        return 4;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_AlienFruitGolden", -1) == 0)
        return 5;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Statuette", -1) == 0)
        return 6;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_StatuetteGolden", -1) == 0)
        return 7;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Crystal", -1) == 0)
        return 8;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_CrystalGolden", -1) == 0)
        return 9;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Cogs", -1) == 0)
        return 10;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_CogsGolden", -1) == 0)
        return 11;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Shell", -1) == 0)
        return 12;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_ShellGolden", -1) == 0)
        return 13;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Health", -1) == 0)
        return 14;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Ammo", -1) == 0)
        return 15;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_SpeedBoost", -1) == 0)
        return 16;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_DamageBoost", -1) == 0)
        return 17;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Invulnerability", -1) == 0)
        return 18;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_SamPowerSuit", -1) == 0)
        return 19;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BonusLevel", -1) == 0)
        return 20;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BonusLevelTime", -1) == 0)
        return 21;
    return 23;
}
