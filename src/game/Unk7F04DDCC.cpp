#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DList.h"

class AGameState : public TObject {
public:
    AGameState() __asm__("fn_7F045304");
    virtual ~AGameState();
    virtual void Unk7F045AF8() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk7F045AFC() __asm__("Unk7F045AFC__10AGameState");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");
    virtual void OnInsertion() __asm__("fn_7F045518");
    virtual void OnRemoval() __asm__("fn_7F0455CC");
    virtual void Unk7F045748() __asm__("fn_7F045748");
    virtual void OnResume(AGameState *a_pPrev) __asm__("fn_7F04568C");
    virtual void OnActivate() __asm__("fn_7F045820");
    virtual void OnDeactivate() __asm__("fn_7F0458D4");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TINT Unk7F045B0C() __asm__("Unk7F045B0C__10AGameState");
    virtual TINT Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    static TClass ms_oClass;
    TUINT8 m_aUnk[0x28];
};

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

struct TUnk7F0676F4 {
    TUnk7F0676F4() __asm__("fn_7F0676F4");
    TFLOAT m_f00;
    TFLOAT m_f04;
    TFLOAT m_f08;
    TINT m_i0C;
    TFLOAT m_f10;
    TFLOAT m_f14;
    TINT m_i18;
    TINT m_i1C;
};

class TUnk7F065C84 : public TUnkNodeObj {
public:
    TUnk7F065C84() __asm__("fn_7F065C84");
    void Unk7F065D24(void *a_pUnk, TINT a_iFlag) __asm__("fn_7F065D24");
    TUINT32 m_uiUnk0C;
    TUINT8 m_aUnk10[0x64];
    TUINT32 m_uiUnk74;
    TUINT8 m_aUnk78[0x80];
};

class TUnk7F0703CC : public TUnkNodeObj {
public:
    TUnk7F0703CC() __asm__("fn_7F0703CC");
    void Unk7F070594(TUnk7F0676F4 *a_pStyle, void *a_pParent) __asm__("fn_7F070594");
    void Unk7F0704C4(TUINT32 a_uiFlag, TBOOL a_bSet) __asm__("Unk7F0704C4__12TUnk7F0703CCUli");
    void Unk7F07047C(TBOOL a_bUnk) __asm__("fn_7F07047C");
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

extern TUnk7F065C84 *lbl_801351D8 __asm__("lbl_801351D8");
extern TUnk7F0703CC *lbl_801351DC __asm__("lbl_801351DC");
extern void *lbl_801351E0 __asm__("lbl_801351E0");
extern void *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F35760 *lbl_80135760 __asm__("lbl_80135760");

void fn_7F016050(void *a_pThis) __asm__("fn_7F016050");
TBOOL fn_7F00AA84(void *a_pObj) __asm__("fn_7F00AA84");
void fn_7F18BD10(T2GenericDList::Node *a_pNode) __asm__("fn_7F18BD10");
void fn_7F18BE50(void *a_pList, T2GenericDList::Node *a_pNode) __asm__("fn_7F18BE50");
void fn_7F06F528(TUnkSub78 *a_pObj) __asm__("Unk7F06F528__12TUnk7F06F378");
void Unk7F04E248();

class AHealthMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    AHealthMenuState();
    virtual ~AHealthMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    TBOOL Unk7F04E0EC(TFLOAT a_fDeltaTime) __asm__("fn_7F04E0EC");
    TBOOL Unk7F04E148(TFLOAT a_fDeltaTime) __asm__("fn_7F04E148");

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
    fn_7F016050(this);
    AGameState::OnInsertion();
}

void AHealthMenuState::OnActivate()
{
    AGameState::OnActivate();
}

void AHealthMenuState::OnDeactivate()
{
    TUnk7F065C84 *pUnk = lbl_801351D8;
    fn_7F18BD10(pUnk);
    pUnk->m_uiUnk0C = 0;
    delete lbl_801351D8;
    lbl_801351D8 = TNULL;

    TUnk7F0703CC *pScreen = lbl_801351DC;
    fn_7F18BD10(pScreen);
    pScreen->m_uiUnk0C = 0;
    delete lbl_801351DC;
    lbl_801351DC = TNULL;

    AGameState::OnDeactivate();
}

void AHealthMenuState::OnRemoval()
{
    fn_7F016050(this);
    AGameState::OnRemoval();
}

TBOOL AHealthMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iState != 0)
        m_fTimer -= a_fDeltaTime;

    switch (m_iState) {
    case 0:
        if ((lbl_801351D8->m_uiUnk74 == 0) == TTRUE) {
            m_iState = 1;
        }
        break;
    case 1:
        if (!Unk7F04E0EC(a_fDeltaTime)) {
            m_iState = 2;
            m_fTimer = 58.5f;
        }
        break;
    case 2:
        if (!Unk7F04E148(a_fDeltaTime)) {
            m_iState = 3;
        }
        break;
    case 3:
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void Unk7F04E1B8()
{
    lbl_801351D8 = new TUnk7F065C84();
    lbl_801351D8->Unk7F065D24(lbl_801351E0, 0);
}

void Unk7F04E200()
{
    void *pList = lbl_80135760->m_pUnk4;
    fn_7F18BE50(pList, lbl_801351D8);
    Unk7F04E248();
    fn_7F18BE50(pList, lbl_801351DC);
}

void Unk7F04E248()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    lbl_80135760->m_pUnk4->GetDimensions(fWidth, fHeight);

    lbl_801351DC = new TUnk7F0703CC();
    lbl_801351DC->SetDimensions(fWidth + 1.0f, 100.0f);
    lbl_801351DC->m_iUnk34 = 7;
    lbl_801351DC->m_iUnk38 = 7;

    TUnk7F0676F4 oStyle;
    oStyle.m_f00 = 1.0f;
    oStyle.m_f04 = 0.0f;
    oStyle.m_f10 = 1.0f;
    oStyle.m_f14 = 1.0f;
    oStyle.m_i18 = 3;

    lbl_801351DC->SetColour(0xff);
    lbl_801351DC->Unk7F070594(&oStyle, lbl_801351DC);
    lbl_801351DC->Unk7F0704C4(1, TTRUE);
    lbl_801351DC->m_uiUnk168 |= 0x20;
    lbl_801351DC->Unk7F07047C(TFALSE);
}
