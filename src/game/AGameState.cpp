// Unit 0x7F0451D4-0x7F045B74: AGameState, the base of the game's states.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "toshi/TInputInterface.h"
#include "game/AGameState.h"
#include "toshi/T2GUIElement.h"
#include "game/AAssetStreaming.h"
#include "game/ATextureLibraryManager.h"
#include "toshi/T2GUI.h"
#include "game/AGameStateController.h"


TClass *AGameState::GetClass() const { return &ms_oClass; }
TObject *AGameState::CreateTObject() { return (TObject *)new AGameState(); }
TObject *AGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGameState(); }
void AGameState::InitialiseClass() {}
void AGameState::DeinitialiseClass() {}
TClass AGameState::ms_oClass("AGameState", &TObject::ms_oClass, AGameState::CreateTObject, AGameState::CreateTObjectInPlace,
                       AGameState::InitialiseClass, AGameState::DeinitialiseClass, 0x10000,
                       sizeof(AGameState), 4);

ATextureLibrary *g_pLoadIconLibrary = TNULL;       // the picture's texture
T2GUIElement *g_pLoadIcon = TNULL; // the element over the screen
T2GUIMaterial *g_pLoadIconMaterial = TNULL; // its material

// Stripped from the retail binary, which only keeps its two constants: made
// the loading icon.
static TSTRIPPED void SetupLoadIcon()
{
    g_pLoadIconMaterial = g_pGUI->GetRenderer()->CreateMaterial("loadicon.tga");
    g_pLoadIcon->SetDimensions(50.0f, 50.0f);
}

void AGameState::DestroyLoadIcon()
{
    if (g_pLoadIcon) {
        g_pLoadIcon->RemoveSelf();
        delete g_pLoadIcon;
        g_pLoadIcon = TNULL;
    }
    if (g_pLoadIconMaterial) {
        g_pGUI->GetRenderer()->DestroyMaterial(g_pLoadIconMaterial);
        g_pLoadIconMaterial = TNULL;
    }
    if (g_pLoadIconLibrary) {
        ATextureLibraryManager::ms_pSingleton->DestroyLibrary(g_pLoadIconLibrary);
        g_pLoadIconLibrary = TNULL;
    }
}

AGameState::AGameState()
    : m_oInputButtons(1, TInputInterface::GetSingleton()->GetDeviceByIndex(&TInputDeviceKeyboard::ms_oClass, 0))
{
    m_iUnused24 = 0;
    m_uiStateFlags = TFALSE;
    m_oInputButtons.AddButton(TInputDeviceKeyboard::KEY_GRAVE);
}

AGameState::~AGameState()
{
    m_ChildStates.DeleteAll();
}

TBOOL AGameState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (g_pLoadIcon && !AAssetStreaming::ms_pSingleton->HasActiveJobs())
        g_pLoadIcon->SetVisible(TFALSE);

    for (T2DList<AGameState>::Iterator it = m_ChildStates.Begin(); it != m_ChildStates.End();) {
        AGameState *pState = it;
        ++it;
        pState->OnUpdate(a_fDeltaTime);
    }

    if (CanActivateConsoleState() == TTRUE)
        m_oInputButtons.IsButtonPressed(TInputDeviceKeyboard::KEY_GRAVE);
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

void AGameState::RemoveSelf() { AGameStateController::ms_pSingleton->PopCurrentState(); }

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
