// Class ADirectionalLight: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

extern void fn_7F033454(void *a_pManager) __asm__("fn_7F033454");
extern void fn_7F033568(void *a_pManager, void *a_pData) __asm__("fn_7F033568");
extern void fn_7F03359C(void *a_pManager, TUINT32 a_uiColor) __asm__("Unk7F03359C__12TUnk7F033410i");

extern TINT32 lbl_801355B8;
extern void *lbl_80135150;

class ABaseEntity : public TObject {
public:
    virtual ~ABaseEntity();

    virtual void v3() __asm__("fn_7F0C210C");
    virtual void v4() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void v5() __asm__("fn_7F0C211C");
    virtual void v6() __asm__("PostCreate__11ABaseEntity");
    virtual void v7() __asm__("Destroy__11ABaseEntity");
    virtual void v8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void v9() __asm__("fn_7F0C23A4");
    virtual void v10() __asm__("fn_7F0C27FC");
    virtual void v11() __asm__("fn_7F0C2808");
    virtual void v12() __asm__("fn_7F0C2838");
    virtual void v13() __asm__("fn_7F0C2870");
    virtual void v14() __asm__("fn_7F0C289C");
    virtual void v15() __asm__("GetModelComponent__11ABaseEntity");
    virtual void v16() __asm__("GetPoseController__11ABaseEntity");
    virtual void v17() __asm__("GetPathfinding__11ABaseEntity");
    virtual void v18() __asm__("GetStateComponent__11ABaseEntity");
    virtual void v19() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void v20() __asm__("fn_7F0C293C");
    virtual void v21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void v22() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual void v23() __asm__("GetCollisionObject__11ABaseEntity");
    virtual void v24() __asm__("fn_7F0C297C");
    virtual void v25() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void v26() __asm__("fn_7F0C2284");
    virtual void v27() __asm__("fn_7F0C29C4");
    virtual void v28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void v29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void v30() __asm__("fn_7F0C29A0");
    virtual void v31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void v32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void v33() __asm__("fn_7F0C22DC");
    virtual void v34() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void v35() __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[0x2c];
    TUINT8 m_aUnk30[0x10];
    TUINT8 m_aUnk40[0x30];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x1c];
};

class ALight : public ABaseEntity {
    TDECLARE_CLASS();

public:
    ALight() __asm__("__6ALight");
    virtual ~ALight();

    virtual void v6() __asm__("PostCreate__6ALight");
    virtual void v9() __asm__("ProcessParams__6ALightP13AEntityParams");
    virtual void v22() __asm__("PreRenderUpdate__6ALight");
    virtual void v36() __asm__("Unk36__6ALight");
    virtual void v37() = 0;
    virtual void v38() = 0;

    TUINT32 m_uiColor;
    TUINT32 m_uiUnk94;
    TFLOAT m_fUnk98;
    TUINT8 m_aUnk9c[0x14];
};

class ADirectionalLight : public ALight {
    TDECLARE_CLASS();

public:
    ADirectionalLight();
    virtual ~ADirectionalLight();
    virtual void v6() __asm__("fn_7F1447B8");
    virtual void v9() __asm__("fn_7F1447FC");
    virtual void v37() __asm__("fn_7F1448B4");
    virtual void v38() __asm__("fn_7F1448B8");
};

TClass *ADirectionalLight::GetClass() const { return &ms_oClass; }
TObject *ADirectionalLight::CreateTObject() { return (TObject *)new ADirectionalLight(); }
TObject *ADirectionalLight::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADirectionalLight(); }
void ADirectionalLight::InitialiseClass() {}
void ADirectionalLight::DeinitialiseClass() {}

ADirectionalLight::ADirectionalLight() {
    lbl_801355B8++;
    *m_pUnk70 |= 0x4000;
}

ADirectionalLight::~ADirectionalLight() {
    fn_7F033454(lbl_80135150);
    lbl_801355B8--;
}

void ADirectionalLight::v6() {
    void *pManager = lbl_80135150;
    fn_7F033568(pManager, m_aUnk30);
    fn_7F03359C(pManager, m_uiColor);
}

void ADirectionalLight::v9() {
    ALight::v9();
}

TClass ADirectionalLight::ms_oClass("ADirectionalLight", &ALight::ms_oClass, ADirectionalLight::CreateTObject, ADirectionalLight::CreateTObjectInPlace,
                       ADirectionalLight::InitialiseClass, ADirectionalLight::DeinitialiseClass, 0x0,
                       sizeof(ADirectionalLight), 16);

inline void ADirectionalLight::v37() {}
inline void ADirectionalLight::v38() {}
