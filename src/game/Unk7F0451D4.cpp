// Unit 0x7F0451D4-0x7F045B74: AGameState, the base of the game's states.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "toshi/TInputInterface.h"
#include "game/AGameState.h"
#include "game/TUnk7F18BD34.h"
#include "game/TUnk80135080.h"
#include "game/TUnk80135140.h"
#include "game/TUnk80135760.h"
#include "game/TUnkStateMgr.h"

extern TUnk80135080 *lbl_80135080 __asm__("lbl_80135080");
extern TUnk80135140 *lbl_80135140 __asm__("lbl_80135140");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");

TClass *AGameState::GetClass() const { return &ms_oClass; }
TObject *AGameState::CreateTObject() { return (TObject *)new AGameState(); }
TObject *AGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGameState(); }
void AGameState::InitialiseClass() {}
void AGameState::DeinitialiseClass() {}
TClass AGameState::ms_oClass("AGameState", &TObject::ms_oClass, AGameState::CreateTObject, AGameState::CreateTObjectInPlace,
                       AGameState::InitialiseClass, AGameState::DeinitialiseClass, 0x10000,
                       sizeof(AGameState), 4);

void *lbl_801351BC = TNULL;         // the picture's texture
TUnk7F18BD34 *lbl_801351C0 = TNULL; // the element over the screen
T2GUIMaterial *lbl_801351C4 = TNULL; // its material

// Stripped from the retail binary, which only keeps its two constants: made
// the loading icon.
static TSTRIPPED void SetupLoadIcon()
{
    lbl_801351C4 = lbl_80135760->Unk7F18BAC4()->CreateMaterial("loadicon.tga");
    lbl_801351C0->SetDimensions(50.0f, 50.0f);
}

void AGameState::Unk7F045244()
{
    if (lbl_801351C0) {
        lbl_801351C0->RemoveSelf();
        delete lbl_801351C0;
        lbl_801351C0 = TNULL;
    }
    if (lbl_801351C4) {
        lbl_80135760->Unk7F18BAC4()->DestroyMaterial(lbl_801351C4);
        lbl_801351C4 = TNULL;
    }
    if (lbl_801351BC) {
        lbl_80135140->Unk7F031668(lbl_801351BC);
        lbl_801351BC = TNULL;
    }
}

AGameState::AGameState()
    : m_oUnk14(1, TInputInterface::GetSingleton()->GetDeviceByIndex(&TInputDeviceKeyboard::ms_oClass, 0))
{
    m_iUnk24 = 0;
    m_bUnk28 = TFALSE;
    m_oUnk14.Unk7F009A88(TInputDeviceKeyboard::KEY_GRAVE);
}

AGameState::~AGameState()
{
    m_ChildStates.DeleteAll();
}

TBOOL AGameState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (lbl_801351C0 && !lbl_80135080->Unk7F005708())
        lbl_801351C0->SetVisible(TFALSE);

    for (T2DList<AGameState>::Iterator it = m_ChildStates.Begin(); it != m_ChildStates.End();) {
        AGameState *pState = it;
        ++it;
        pState->OnUpdate(a_fDeltaTime);
    }

    if (Unk7F045B04() == TTRUE)
        m_oUnk14.Unk7F009C40(TInputDeviceKeyboard::KEY_GRAVE);
    return TFALSE;
}

void AGameState::OnInsertion()
{
    T2DList<AGameState>::Iterator it;
    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnInsertion();
}

void AGameState::OnRemoval()
{
    T2DList<AGameState>::Iterator it;
    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnRemoval();
    m_ChildStates.DeleteAll();
}

void AGameState::OnResume(AGameState *a_pPrev)
{
    T2DList<AGameState>::Iterator it;
    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnResume(a_pPrev);
}

void AGameState::OnSuspend()
{
    T2DList<AGameState>::Iterator it;
    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnDeactivate();
}

void AGameState::Unk7F0457FC() { lbl_801351C8->Unk7F046234(); }

void AGameState::OnActivate()
{
    T2DList<AGameState>::Iterator it;
    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnActivate();
}

void AGameState::OnDeactivate()
{
    T2DList<AGameState>::Iterator it;
    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnDeactivate();
}
