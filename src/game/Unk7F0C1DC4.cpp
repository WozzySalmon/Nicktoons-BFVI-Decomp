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

struct AEntityIOPacket;

class ABaseEntity {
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

    TUINT8 m_aUnk[0x8c];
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

struct TUnk7F0C24C8Comparator;
typedef T2Map<TString8, TINT, TUnk7F0C24C8Comparator> TUnk7F0C1DC4NameMap;
template TUnk7F0C1DC4NameMap::Iterator TUnk7F0C1DC4NameMap::End();
