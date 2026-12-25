#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "game/AInputManager2.h"
#include "game/AGameState.h"
#include "game/AAnimatedValueSettings.h"
#include "game/AFullScreenPicture.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/T2GUI.h"

// The screen's picture and its text.
static AFullScreenPicture *s_pPicture = TNULL;
static AGUIPicture *s_pText = TNULL;
static const TCHAR *s_szPicture = "bkg_GCHealthScreen_ENG";


void CreateHealthText();

class AHealthMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    void StopAllSounds() __asm__("StopAllSounds__Fv");
    AHealthMenuState();
    virtual ~AHealthMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    TBOOL ShowTextAfterDelay(TFLOAT a_fDeltaTime);
    TBOOL WaitForButton(TFLOAT a_fDeltaTime);

    TINT m_iState;   // 0x2c
    TFLOAT m_fTimer; // 0x30
};

TClass *AHealthMenuState::GetClass() const { return &ms_oClass; }
TObject *AHealthMenuState::CreateTObject() { return (TObject *)new AHealthMenuState(); }
TObject *AHealthMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AHealthMenuState(); }
void AHealthMenuState::InitialiseClass() {}
void AHealthMenuState::DeinitialiseClass() {}
TClass AHealthMenuState::ms_oClass("AHealthMenuState", &AGameState::ms_oClass, AHealthMenuState::CreateTObject, AHealthMenuState::CreateTObjectInPlace,
                       AHealthMenuState::InitialiseClass, AHealthMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AHealthMenuState), 4);

AHealthMenuState::AHealthMenuState()
{
    m_iState = 0;
    m_fTimer = 1.5f;
}

AHealthMenuState::~AHealthMenuState() {}

void AHealthMenuState::OnInsertion()
{
    StopAllSounds();
    AGameState::OnInsertion();
}

void AHealthMenuState::OnActivate()
{
    AGameState::OnActivate();
}

void AHealthMenuState::OnDeactivate()
{
    s_pPicture->RemoveSelf();
    delete s_pPicture;
    s_pPicture = TNULL;

    s_pText->RemoveSelf();
    delete s_pText;
    s_pText = TNULL;

    AGameState::OnDeactivate();
}

void AHealthMenuState::OnRemoval()
{
    StopAllSounds();
    AGameState::OnRemoval();
}

TBOOL AHealthMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iState != 0)
        m_fTimer -= a_fDeltaTime;

    switch (m_iState) {
    case 0:
        if ((s_pPicture->GetState() == AFullScreenPicture::STATE_Idle) == TTRUE) {
            m_iState = 1;
        }
        break;
    case 1:
        if (!ShowTextAfterDelay(a_fDeltaTime)) {
            m_iState = 2;
            m_fTimer = 58.5f;
        }
        break;
    case 2:
        if (!WaitForButton(a_fDeltaTime)) {
            m_iState = 3;
        }
        break;
    case 3:
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

// Starts showing the text once the timer has run out.
TBOOL AHealthMenuState::ShowTextAfterDelay(TFLOAT a_fDeltaTime)
{
    if (m_fTimer <= 0.0f) {
        if (s_pText) {
            s_pText->m_oFade.Reset();
            s_pText->PlayFade(TTRUE);
        }
        return TFALSE;
    }
    return TTRUE;
}

// Waits for a button or the end of the timer, then takes the text away.
TBOOL AHealthMenuState::WaitForButton(TFLOAT a_fDeltaTime)
{
    if (AInputManager2::ms_pSingleton->IsAnyButtonPressed() == TTRUE || m_fTimer < 0.0f) {
        s_pText->RemoveSelf();
        return TFALSE;
    }
    return TTRUE;
}

void CreateHealthPicture()
{
    s_pPicture = new AFullScreenPicture();
    s_pPicture->SetPicture(s_szPicture, TFALSE);
}

void ShowHealthScreen()
{
    T2GUIElement *pRoot = g_pGUI->GetRootElement();
    pRoot->AddChildTail(s_pPicture);
    CreateHealthText();
    pRoot->AddChildTail(s_pText);
}

void CreateHealthText()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);

    s_pText = new AGUIPicture();
    s_pText->SetDimensions(fWidth + 1.0f, 100.0f);
    s_pText->SetAnchors(7, 7);

    AAnimatedValueSettings oStyle;
    oStyle.m_fMax = 1.0f;
    oStyle.m_fMin = 0.0f;
    oStyle.m_fStartValue = 1.0f;
    oStyle.m_fPeriod = 1.0f;
    oStyle.m_iMode = 3;

    s_pText->SetColour(0xff);
    s_pText->StartFade(oStyle, s_pText);
    s_pText->SetAnimFlag(AGUIText::ANIMFLAG_Fades, TTRUE);
    s_pText->m_uiAnimFlags |= AGUIText::ANIMFLAG_Animated;
    s_pText->PlayFade(TFALSE);
}
