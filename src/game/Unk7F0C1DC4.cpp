// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABaseEntity: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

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
    void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);
    void OnTouched(void *a_pUnk1, void *a_pUnk2, void *a_pUnk3);
    void PreRenderUpdate();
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
void ABaseEntity::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket) {}
void ABaseEntity::OnTouched(void *a_pUnk1, void *a_pUnk2, void *a_pUnk3) {}
void ABaseEntity::PreRenderUpdate() {}
void ABaseEntity::OnLeaveState(TINT a_iState) {}
void ABaseEntity::OnEnterState(TINT a_iState) {}
