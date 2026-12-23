// Unit 0x7F043F4C-0x7F044260: ATerrainLoadingStallState, shown while the game
// waits for the terrain to load.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AGameState.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F06FFA8.h"
#include "game/TUnk80135760.h"

class ATerrainLoadingStallState : public AGameState {
    TDECLARE_CLASS();

public:
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    ATerrainLoadingStallState();
    virtual ~ATerrainLoadingStallState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    TUnk7F06FFA8 m_oText; // 0x2C
    TINT m_iOldMask;      // 0x3A8
};

class TUnk7F08CDD8Host {
public:
    TBOOL Unk7F08CDD8() __asm__("fn_7F08CDD8");
};

extern TUnk7F08CDD8Host *lbl_801352EC __asm__("lbl_801352EC");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");

TClass *ATerrainLoadingStallState::GetClass() const { return &ms_oClass; }
TObject *ATerrainLoadingStallState::CreateTObject() { return (TObject *)new ATerrainLoadingStallState(); }
TObject *ATerrainLoadingStallState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATerrainLoadingStallState(); }
void ATerrainLoadingStallState::InitialiseClass() {}
void ATerrainLoadingStallState::DeinitialiseClass() {}
TClass ATerrainLoadingStallState::ms_oClass("ATerrainLoadingStallState", &AGameState::ms_oClass, ATerrainLoadingStallState::CreateTObject, ATerrainLoadingStallState::CreateTObjectInPlace,
                       ATerrainLoadingStallState::InitialiseClass, ATerrainLoadingStallState::DeinitialiseClass, 0x10000,
                       sizeof(ATerrainLoadingStallState), 4);

TFLOAT ATerrainLoadingStallState::UnkStripped() { return -1.0f; }

ATerrainLoadingStallState::ATerrainLoadingStallState()
    : m_iOldMask(0)
{
    m_oText.SetUnk50(0x80);
}

ATerrainLoadingStallState::~ATerrainLoadingStallState() {}

void ATerrainLoadingStallState::OnActivate()
{
    m_iOldMask = lbl_80135764;
    Unk7F18C6E4(0x80);
    lbl_801351E8->Unk7F051010(0x41);
    lbl_801351E8->Unk7F050EAC();
    lbl_80135760->GetRootElement()->AddChildTail(&m_oText);
    AGameState::OnActivate();
}

void ATerrainLoadingStallState::OnDeactivate()
{
    Unk7F18C6E4(m_iOldMask);
    lbl_801351E8->Unk7F050E54();
    m_oText.RemoveSelf();
    AGameState::OnDeactivate();
}

TBOOL ATerrainLoadingStallState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (lbl_801352EC->Unk7F08CDD8())
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}
