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

class TUnkNodeObj : public T2GenericDList::Node {
public:
    virtual ~TUnkNodeObj();
};

class TUnk7F065C84 : public TUnkNodeObj {
public:
    TUnk7F065C84() __asm__("fn_7F065C84");
    TUINT32 m_uiUnk0C;
    TUINT8 m_aUnk10[0x64];
    TUINT32 m_uiUnk74;
    TUINT8 m_aUnk78[0x80];
};

class TUnk7F0703CC : public TUnkNodeObj {
public:
    TUINT32 m_uiUnk0C;
    TUINT8 m_aUnk10[0x68];
    TUnkSub78 m_oUnk78;
    TUINT8 m_aUnk9C[0xD0];
};

struct TUnk7F35760 {
    TUINT32 m_uiUnk0;
    void *m_pUnk4;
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
void fn_7F06F528(TUnkSub78 *a_pObj) __asm__("fn_7F06F528");
void fn_7F07047C(TUnk7F0703CC *a_pObj, TINT a_iFlag) __asm__("fn_7F07047C");
void fn_7F065D24(TUnk7F065C84 *a_pObj, void *a_pUnk, TINT a_iFlag) __asm__("fn_7F065D24");
void fn_7F04E248() __asm__("fn_7F04E248");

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
    fn_7F065D24(lbl_801351D8, lbl_801351E0, 0);
}

void Unk7F04E200()
{
    void *pList = lbl_80135760->m_pUnk4;
    fn_7F18BE50(pList, lbl_801351D8);
    fn_7F04E248();
    fn_7F18BE50(pList, lbl_801351DC);
}
