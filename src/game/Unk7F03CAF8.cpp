// Unit 0x7F03CAF8-0x7F03CEA8: AAutosaveWaitState, which shows a text until the autosave is done.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AGameState.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnk7F18BD34.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

class AAutosaveWaitState : public AGameState {
    TDECLARE_CLASS();

public:
    AAutosaveWaitState();
    virtual ~AAutosaveWaitState();

    virtual TBOOL Unk7F045AFC() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    // The text, a GUI element of 0x268 bytes.
    class TUnk7F07237C : public TUnk7F18BD34 {
    public:
        TUnk7F07237C() __asm__("fn_7F07237C");
        virtual ~TUnk7F07237C();

        void Unk7F0724E8(void *a_pStyle) __asm__("fn_7F0724E8");
        void Unk7F072418(const void *a_pText) __asm__("fn_7F072418");

        TUINT8 m_aUnk54[0x214];
    } m_oText;       // 0x2C
    TINT m_iOldMask; // 0x294
};

struct TUnk80135760 {
    TUINT32 m_uiUnk0;
    TUnk7F18BD34 *m_pUnk4;
};

extern TINT lbl_80135764 __asm__("lbl_80135764");
extern TUnk80135760 *lbl_80135760 __asm__("lbl_80135760");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

void Unk7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");

TClass *AAutosaveWaitState::GetClass() const { return &ms_oClass; }
TObject *AAutosaveWaitState::CreateTObject() { return (TObject *)new AAutosaveWaitState(); }
TObject *AAutosaveWaitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAutosaveWaitState(); }
void AAutosaveWaitState::InitialiseClass() {}
void AAutosaveWaitState::DeinitialiseClass() {}
TClass AAutosaveWaitState::ms_oClass("AAutosaveWaitState", &AGameState::ms_oClass, AAutosaveWaitState::CreateTObject, AAutosaveWaitState::CreateTObjectInPlace,
                       AAutosaveWaitState::InitialiseClass, AAutosaveWaitState::DeinitialiseClass, 0,
                       sizeof(AAutosaveWaitState), 4);

AAutosaveWaitState::AAutosaveWaitState()
    : m_iOldMask(0)
{
}

AAutosaveWaitState::~AAutosaveWaitState() {}

TBOOL AAutosaveWaitState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (lbl_801354F0->m_iUnk04 == 0)
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AAutosaveWaitState::OnInsertion()
{
    m_oText.SetUnk50(0x40);
    m_oText.Unk7F0724E8(&lbl_80135224->m_pUnk58->m_aUnk04);
    m_oText.Unk7F072418(lbl_80135774->Unk7F18ECE0(0x65));
    m_oText.Show();
    AGameState::OnInsertion();
}

void AAutosaveWaitState::OnRemoval()
{
    m_oText.ClearUnk0C();
    AGameState::OnRemoval();
}

void AAutosaveWaitState::OnActivate()
{
    m_iOldMask = lbl_80135764;
    Unk7F18C6E4(0x40);
    lbl_801351E8->Unk7F051010(0x42);
    lbl_801351E8->Unk7F050EAC();
    lbl_80135760->m_pUnk4->Unk7F18BE50(&m_oText);
    AGameState::OnActivate();
}

void AAutosaveWaitState::OnDeactivate()
{
    Unk7F18C6E4(m_iOldMask);
    lbl_801351E8->Unk7F050E54();
    m_oText.ClearUnk0C();
    AGameState::OnDeactivate();
}
