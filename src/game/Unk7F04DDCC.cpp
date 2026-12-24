#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "game/AInputManager2.h"
#include "game/AGameState.h"
#include "game/AAnimatedValueSettings.h"

struct TUnkSub78 {
    TUINT8 m_aUnk[0x24];
};

class TUnkGUIElement : public T2GenericDList::Node {
public:
    virtual ~TUnkGUIElement();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void GetDimensions(TFLOAT &a_rWidth, TFLOAT &a_rHeight);
    virtual TFLOAT GetWidth();
    virtual TFLOAT GetHeight();
    virtual void SetWidth(TFLOAT a_fWidth);
    virtual void SetHeight(TFLOAT a_fHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual void Unk11();
    virtual void Unk12();
    virtual void SetColour(TUINT32 a_uiColour);
    virtual void SetAlpha(TFLOAT a_fAlpha);
    virtual void SetFocus(TBOOL a_bFocus);
    virtual void SetVisible(TBOOL a_bVisible);
    virtual TBOOL IsPointInside(const TFLOAT *a_pPoint);
};

class TUnkNodeObj : public TUnkGUIElement {
public:
    virtual ~TUnkNodeObj();
};

class AFullScreenPicture : public TUnkNodeObj {
public:
    AFullScreenPicture() __asm__("__18AFullScreenPicture");
    void Unk7F065D24(const TCHAR *a_pUnk, TINT a_iFlag) __asm__("SetPicture__18AFullScreenPicturePCci");
    TUINT32 m_uiUnk0C;
    TUINT8 m_aUnk10[0x64];
    TUINT32 m_uiUnk74;
    TUINT8 m_aUnk78[0x80];
};

class AGUIPicture : public TUnkNodeObj {
public:
    AGUIPicture() __asm__("__11AGUIPicture");
    void Unk7F070594(AAnimatedValueSettings *a_pStyle, void *a_pParent) __asm__("StartFade__11AGUIPictureRC22AAnimatedValueSettingsP12T2GUIElement");
    void Unk7F0704C4(TUINT32 a_uiFlag, TBOOL a_bSet) __asm__("SetFlag168__11AGUIPictureUli");
    void Unk7F07047C(TBOOL a_bUnk) __asm__("PlayFade__11AGUIPicturei");
    TUINT32 m_uiUnk0C;
    TUINT8 m_aUnk10[0x24];
    TINT m_iUnk34;
    TINT m_iUnk38;
    TUINT8 m_aUnk3C[0x3C];
    TUnkSub78 m_oUnk78;
    TUINT8 m_aUnk9C[0xCC];
    TUINT8 m_uiUnk168;
    TUINT8 m_aUnk169[3];
};

struct TUnk7F35760 {
    TUINT32 m_uiUnk0;
    TUnkGUIElement *m_pUnk4;
};

// The screen's picture and its text.
static AFullScreenPicture *s_pPicture = TNULL;
static AGUIPicture *s_pText = TNULL;
static const TCHAR *s_szPicture = "bkg_GCHealthScreen_ENG";

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F35760 *lbl_80135760 __asm__("lbl_80135760");

void Unlink(T2GenericDList::Node *a_pNode) __asm__("Unlink__16T2GUIElementNode");
void AddChildTail(void *a_pList, T2GenericDList::Node *a_pNode) __asm__("AddChildTail__12T2GUIElementP12T2GUIElement");
void fn_7F06F528(TUnkSub78 *a_pObj) __asm__("Reset__17AGUIFadeAnimation");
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
    TBOOL ShowTextAfterDelay(TFLOAT a_fDeltaTime) ;
    TBOOL WaitForButton(TFLOAT a_fDeltaTime) ;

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
    AFullScreenPicture *pUnk = s_pPicture;
    Unlink(pUnk);
    pUnk->m_uiUnk0C = 0;
    delete s_pPicture;
    s_pPicture = TNULL;

    AGUIPicture *pScreen = s_pText;
    Unlink(pScreen);
    pScreen->m_uiUnk0C = 0;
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
        if ((s_pPicture->m_uiUnk74 == 0) == TTRUE) {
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
            fn_7F06F528(&s_pText->m_oUnk78);
            s_pText->Unk7F07047C(TTRUE);
        }
        return TFALSE;
    }
    return TTRUE;
}

// Waits for a button or the end of the timer, then takes the text away.
TBOOL AHealthMenuState::WaitForButton(TFLOAT a_fDeltaTime)
{
    if (lbl_80135098->IsAnyButtonPressed() == TTRUE || m_fTimer < 0.0f) {
        AGUIPicture *pText = s_pText;
        Unlink(pText);
        pText->m_uiUnk0C = 0;
        return TFALSE;
    }
    return TTRUE;
}

void CreateHealthPicture()
{
    s_pPicture = new AFullScreenPicture();
    s_pPicture->Unk7F065D24(s_szPicture, 0);
}

void ShowHealthScreen()
{
    void *pList = lbl_80135760->m_pUnk4;
    AddChildTail(pList, s_pPicture);
    CreateHealthText();
    AddChildTail(pList, s_pText);
}

void CreateHealthText()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    lbl_80135760->m_pUnk4->GetDimensions(fWidth, fHeight);

    s_pText = new AGUIPicture();
    s_pText->SetDimensions(fWidth + 1.0f, 100.0f);
    s_pText->m_iUnk34 = 7;
    s_pText->m_iUnk38 = 7;

    AAnimatedValueSettings oStyle;
    oStyle.m_fUnk00 = 1.0f;
    oStyle.m_fUnk04 = 0.0f;
    oStyle.m_fUnk10 = 1.0f;
    oStyle.m_fUnk14 = 1.0f;
    oStyle.m_iUnk18 = 3;

    s_pText->SetColour(0xff);
    s_pText->Unk7F070594(&oStyle, s_pText);
    s_pText->Unk7F0704C4(1, TTRUE);
    s_pText->m_uiUnk168 |= 0x20;
    s_pText->Unk7F07047C(TFALSE);
}
