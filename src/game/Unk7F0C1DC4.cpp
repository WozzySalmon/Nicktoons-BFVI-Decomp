// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABaseEntity: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2Map.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"

struct AEntityIOPacket;

class ABaseEntity : public TObject {
    TDECLARE_CLASS();

public:
    ABaseEntity() __asm__("fn_7F0C1E34");

    void OnLODChanging(TINT a_iLOD);
    void PostCreate();
    void Destroy();
    void OnDataLoad();
    void *GetModelComponent();
    TINT Unk7F0C2920();
    TINT Unk7F0C2928();
    TINT Unk7F0C2930();
    void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);
    void OnTouched(void *a_pUnk1, void *a_pUnk2, void *a_pUnk3);
    void PreRenderUpdate();
    void *Unk7F0C2974();
    TINT Unk7F0C2988();
    TINT Unk7F0C2990();
    TINT Unk7F0C2998();
    TINT Unk7F0C29AC();
    TINT Unk7F0C29B4();
    void OnLeaveState(TINT a_iState);
    void OnEnterState(TINT a_iState);

    void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F0C210C");
    void Unk7F0C211C() __asm__("fn_7F0C211C");
    TFLOAT Unk7F0C27FC() __asm__("fn_7F0C27FC");
    TFLOAT Unk7F0C297C() __asm__("fn_7F0C297C");
    TFLOAT Unk7F0C29A0() __asm__("fn_7F0C29A0");
    void Unk7F0C2870(const TVector4 &a_rFacing) __asm__("fn_7F0C2870");

    struct TUnkFlags {
        TUINT32 m_uiFlags;
        void *m_pOwner;
        TINT m_iUnk8;
    };

    TUINT8 m_aUnk04[0xc];
    TMatrix44 m_oMatrix;
    TVector4 m_oVec50;
    TINT m_iUnk60;
    TINT m_iUnk64;
    TFLOAT m_fUnk68;
    TFLOAT m_fStateTime;
    TUnkFlags *m_pFlags;
    TUINT8 m_aUnk74[0x1c];
};

TClass *ABaseEntity::GetClass() const { return &ms_oClass; }
TObject *ABaseEntity::CreateTObject() { return (TObject *)new ABaseEntity(); }
TObject *ABaseEntity::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABaseEntity(); }
void ABaseEntity::InitialiseClass() {}
void ABaseEntity::DeinitialiseClass() {}
TClass ABaseEntity::ms_oClass("ABaseEntity", &TObject::ms_oClass, ABaseEntity::CreateTObject, ABaseEntity::CreateTObjectInPlace,
                       ABaseEntity::InitialiseClass, ABaseEntity::DeinitialiseClass, 0x0,
                       sizeof(ABaseEntity), 16);

void ABaseEntity::OnLODChanging(TINT a_iLOD) {}
void ABaseEntity::PostCreate() {}
void ABaseEntity::Destroy() {}
void ABaseEntity::OnDataLoad() {}
void *ABaseEntity::GetModelComponent() { return TNULL; }
TINT ABaseEntity::Unk7F0C2920() { return 0; }
TINT ABaseEntity::Unk7F0C2928() { return 0; }
TINT ABaseEntity::Unk7F0C2930() { return 0; }
void ABaseEntity::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket) {}
void ABaseEntity::OnTouched(void *a_pUnk1, void *a_pUnk2, void *a_pUnk3) {}
void ABaseEntity::PreRenderUpdate() {}
void *ABaseEntity::Unk7F0C2974() { return TNULL; }
TINT ABaseEntity::Unk7F0C2988() { return 0; }
TINT ABaseEntity::Unk7F0C2990() { return 0; }
TINT ABaseEntity::Unk7F0C2998() { return 1; }
TINT ABaseEntity::Unk7F0C29AC() { return 0; }
TINT ABaseEntity::Unk7F0C29B4() { return 1; }
void ABaseEntity::OnLeaveState(TINT a_iState) {}
void ABaseEntity::OnEnterState(TINT a_iState) {}

void ABaseEntity::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    m_fStateTime += a_fDeltaTime;
}

void ABaseEntity::Unk7F0C211C()
{
    m_pFlags->m_uiFlags |= 0x1;
}

TFLOAT ABaseEntity::Unk7F0C27FC()
{
    return 1.0f;
}

TFLOAT ABaseEntity::Unk7F0C297C()
{
    return 0.3f;
}

TFLOAT ABaseEntity::Unk7F0C29A0()
{
    return 2.5f;
}

void ABaseEntity::Unk7F0C2870(const TVector4 &a_rFacing)
{
    extern const TVector4 lbl_800D0040 __asm__("_8TVector4.VEC_NEGY");
    m_oMatrix.LookAtDirection(a_rFacing, lbl_800D0040);
}

struct TUnk7F0C24C8Comparator;
typedef T2Map<TString8, TINT, TUnk7F0C24C8Comparator> TUnk7F0C1DC4NameMap;
template TUnk7F0C1DC4NameMap::Iterator TUnk7F0C1DC4NameMap::End();
