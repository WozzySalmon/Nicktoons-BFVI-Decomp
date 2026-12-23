// Unit 0x7F0482CC-0x7F04872C: ACollectiblesMenuState, an unfinished screen for the things collected.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"

// A stack of pages (0x36C bytes).
class TUnk7F070B68 : public TUnk7F18BD34 {
public:
    TUnk7F070B68() __asm__("fn_7F070B68");
    virtual ~TUnk7F070B68();

    void Unk7F070EF8(TINT a_iValue);
    TUnk7F18BD34 *Unk7F070F00(TINT a_iIndex) __asm__("Unk7F070F00__12TUnk7F070B68i");

    TUINT8 m_aUnk54[0x2B0];
    TINT m_iUnk304; // 0x304
    TUINT8 m_aUnk308[0x64];
};

class TUnk80135214 {
public:
    void Unk7F18C92C(const TWCHAR *a_wszText, TFLOAT a_fUnk) __asm__("fn_7F18C92C");
};

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk80135214 *lbl_80135214 __asm__("lbl_80135214");

// An unfinished screen for the things collected.
class ACollectiblesMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ACollectiblesMenuState();
    virtual ~ACollectiblesMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    TUnk7F070B68 m_oPages; // 0x15CC
    TUnk7F071B74 m_oText1; // 0x1938
    TUnk7F071B74 m_oText2;
    TUnk7F071B74 m_oText3;
    TUnk7F071B74 m_oText4;
};

extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

TClass *ACollectiblesMenuState::GetClass() const { return &ms_oClass; }
TObject *ACollectiblesMenuState::CreateTObject() { return (TObject *)new ACollectiblesMenuState(); }
TObject *ACollectiblesMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACollectiblesMenuState(); }
void ACollectiblesMenuState::InitialiseClass() {}
void ACollectiblesMenuState::DeinitialiseClass() {}
TClass ACollectiblesMenuState::ms_oClass("ACollectiblesMenuState", &ABaseMenuState::ms_oClass, ACollectiblesMenuState::CreateTObject, ACollectiblesMenuState::CreateTObjectInPlace,
                       ACollectiblesMenuState::InitialiseClass, ACollectiblesMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACollectiblesMenuState), 4);

ACollectiblesMenuState::ACollectiblesMenuState()
{
    m_oUnk2C.Hide();
}

ACollectiblesMenuState::~ACollectiblesMenuState() {}

TBOOL ACollectiblesMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_oPages.m_iUnk304 == 1)
        return TTRUE;
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ACollectiblesMenuState::OnInsertion()
{
    ABaseMenuState::OnInsertion();
    TUnk80135214 *pFont = lbl_80135214;
    const TWCHAR *wszScreen1 = TS16_LITERAL("\000S\000c\000r\000e\000e\000n\0001\000");
    const TWCHAR *wszScreen2 = TS16_LITERAL("\000S\000c\000r\000e\000e\000n\0002\000");
    const TWCHAR *wszScreen3 = TS16_LITERAL("\000S\000c\000r\000e\000e\000n\0003\000");
    const TWCHAR *wszScreen4 = TS16_LITERAL("\000S\000c\000r\000e\000e\000n\0004\000");
    pFont->Unk7F18C92C(wszScreen1, 1.0f);
    m_oText1.Unk7F18DFF8(pFont);
    m_oText1.Unk7F071E48(wszScreen1, TTRUE);
    pFont->Unk7F18C92C(wszScreen2, 1.0f);
    m_oText2.Unk7F18DFF8(pFont);
    m_oText2.Unk7F071E48(wszScreen2, TTRUE);
    pFont->Unk7F18C92C(wszScreen3, 1.0f);
    m_oText3.Unk7F18DFF8(pFont);
    m_oText3.Unk7F071E48(wszScreen3, TTRUE);
    pFont->Unk7F18C92C(wszScreen4, 1.0f);
    m_oText4.Unk7F18DFF8(pFont);
    m_oText4.Unk7F071E48(wszScreen4, TTRUE);
    m_oPages.Unk7F070EF8(2);
    m_oPages.Unk7F070F00(0)->Unk7F18BE50(&m_oText1);
    m_oPages.Unk7F070F00(1)->Unk7F18BE50(&m_oText2);
    lbl_80135224->Unk7F0676B4()->Unk7F18BE50(&m_oPages);
}

void ACollectiblesMenuState::OnRemoval()
{
    if (m_iUnk159C == 0)
        Unk7F044DEC();
    else
        Unk7F044DEC();
    ABaseMenuState::OnRemoval();
}

void ACollectiblesMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    lbl_80135098->Unk7F00A374(8);
}
