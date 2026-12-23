// ACreditsMenuState, the credits.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/ACreditsMenuState.h"
#include "game/AEndOfGameState.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135760.h"
#include "toshi/TString8.h"

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk7F0A7A5C *lbl_800AD588[] __asm__("lbl_800AD588");
extern T2GUIFont *lbl_80135214 __asm__("lbl_80135214");
extern T2GUIFont *lbl_8013521C __asm__("lbl_8013521C");
extern TINT lbl_801351B4 __asm__("lbl_801351B4"); // the menus' music
extern const TINT lbl_80136A78 __asm__("lbl_80136A78"); // the usual one

void fn_7F044EB0() __asm__("fn_7F044EB0");
void fn_7F045014() __asm__("fn_7F045014");

TDEFINE_CLASS(ACreditsMenuState, ABaseMenuState, 0x10000, 4);

const TINT ACreditsMenuState::StyleIterator::ms_aiStyles[NUM_TEXTS] = {
    0, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 2,
    1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 2, 2, 2, 2, 2, 2, 1, 3,
    2, 2, 2, 2, 1, 3, 1, 3, 1, 3, 2, 2, 1, 3, 2, 1, 3, 1, 3, 2, 2, 2, 1, 3,
    1, 4, 3, 1, 3, 2, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3,
    6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5,
    6, 5, 6, 5, 6, 5, 6, 5, 6, 1, 3, 1, 3, 1, 3, 1, 3, 0, 1, 3, 1, 3, 1, 3,
    1, 3, 1, 3, 2, 1, 3, 1, 3, 2, 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3,
    2, 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 2, 2, 1, 3, 2, 2, 2, 1, 3,
    1, 3, 1, 3, 1, 3, 2, 2, 2, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1,
    3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 0, 1, 4, 3, 1, 4, 3, 1, 4,
    3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4,
    3, 1, 4, 3, 1, 4, 3, 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 2, 2, 1, 3, 2,
};

void ACreditsMenuState::StyleIterator::Reset()
{
    m_iIndex = 0;
}

const TINT *ACreditsMenuState::StyleIterator::GetNext()
{
    return &ms_aiStyles[m_iIndex++];
}

TBOOL ACreditsMenuState::StyleIterator::IsAtEnd()
{
    return m_iIndex == NUM_TEXTS;
}

ACreditsMenuState::ACreditsMenuState()
{
    m_iLine = 0;
    m_oStyles.Reset();
    const TFLOAT fNoGap = 0.0f;
    const TFLOAT fScale = 1.0f;
    m_iText = 0x221;
    m_bEndOfGame = TFALSE;
    m_aStyles[0].m_pFont = lbl_8013521C;
    m_aStyles[0].m_fGap = fNoGap;
    m_aStyles[0].m_uiColour = 0xFF9644FF;
    m_aStyles[0].m_fScale = 1.2f;
    m_aStyles[1].m_pFont = lbl_8013521C;
    m_aStyles[1].m_fGap = fNoGap;
    m_aStyles[1].m_uiColour = 0xFF9644FF;
    m_aStyles[1].m_fScale = fScale;
    m_aStyles[2].m_pFont = lbl_80135214;
    m_aStyles[2].m_fGap = 15.0f;
    m_aStyles[2].m_uiColour = 0x818926FF;
    m_aStyles[2].m_fScale = fScale;
    m_aStyles[3].m_pFont = lbl_80135214;
    m_aStyles[3].m_fGap = fNoGap;
    m_aStyles[3].m_uiColour = 0x818926FF;
    m_aStyles[3].m_fScale = fScale;
    m_aStyles[4].m_pFont = lbl_8013521C;
    m_aStyles[4].m_fGap = 20.0f;
    m_aStyles[4].m_uiColour = 0xFF9644FF;
    m_aStyles[4].m_fScale = fScale;
    m_aStyles[5].m_pFont = lbl_80135214;
    m_aStyles[5].m_fGap = fNoGap;
    m_aStyles[5].m_uiColour = 0x818926FF;
    m_aStyles[5].m_fScale = fScale;
    m_aStyles[6].m_pFont = lbl_80135214;
    m_aStyles[6].m_fGap = 15.0f;
    m_aStyles[6].m_uiColour = 0xB6AA11FF;
    m_aStyles[6].m_fScale = fScale;
    lbl_80135098->Unk7F00A374(6);
    m_oInput.Unk7F00976C(0, 0, -1.0f);
    m_oInput.Unk7F008E50(0.0f);
}

ACreditsMenuState::~ACreditsMenuState() {}

void ACreditsMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    m_oUnk290.Unk7F069764();
    m_oUnk2C.RemoveSelf();
    lbl_80135098->Unk7F00A374(6);
}

void ACreditsMenuState::OnInsertion()
{
    TFLOAT fScreenWidth, fScreenHeight;
    lbl_80135760->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    TUnk7F18BD34 *pRoot = lbl_80135224->Unk7F0676B4();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    for (TINT i = 0; i < NUM_LINES; i++) {
        m_aLines[i].Unk7F072138(fWidth, fScreenHeight);
        pRoot->AddChildTail(&m_aLines[i]);
    }

    TINT iStyle = *m_oStyles.GetNext();
    m_aLines[m_iLine].Unk7F072198((const TWCHAR *)lbl_80135774->Unk7F18ECE0(m_iText), m_aStyles[iStyle].m_pFont, m_aStyles[iStyle].m_fGap);
    m_aLines[m_iLine].SetColour(m_aStyles[iStyle].m_uiColour);
    m_aLines[m_iLine].SetScale(m_aStyles[iStyle].m_fScale);
    m_aLines[m_iLine].GetDimensions(m_fWidth, m_fHeight);

    lbl_801351B4 = 25;
    fn_7F045014();
    ABaseMenuState::OnInsertion();
    lbl_80135098->Unk7F00A374(6);
    m_oUnk2C.RemoveSelf();
}

void ACreditsMenuState::OnRemoval()
{
    lbl_801351B4 = lbl_80136A78;
    fn_7F044EB0();
    if (m_bEndOfGame == TTRUE) {
        TUnk7F086C1C *pLevels = lbl_801352C8;
        pLevels->Unk7F08B2A8(TString8("A3L3"));
        pLevels->Unk7F08A550(12, TNULL, 0, 1);
        pLevels->Unk7F08A550(12, lbl_800AD588[0], 0, 1);
    }
    Unk7F044DEC();
    ABaseMenuState::OnRemoval();
    if (m_bEndOfGame == TTRUE) {
        AEndOfGameState *pState = new (g_apPoolBlocks[0]) AEndOfGameState();
        pState->Unk7F050CE4(5);
    }
}

TBOOL ACreditsMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TBOOL bDone = TFALSE;
    if (IsSkipped(a_fDeltaTime) == TTRUE) {
        bDone = TTRUE;
    } else if (m_oStyles.IsAtEnd()) {
        if (!m_aLines[m_iLine].IsVisible())
            bDone = TTRUE;
    } else if (m_aLines[m_iLine].Unk7F07235C()) {
        m_iLine = (m_iLine + 1) % NUM_LINES;
        TINT iStyle = *m_oStyles.GetNext();
        m_aLines[m_iLine].Unk7F072198((const TWCHAR *)lbl_80135774->Unk7F18ECE0(++m_iText), m_aStyles[iStyle].m_pFont, m_fHeight - m_aStyles[iStyle].m_fGap);
        m_aLines[m_iLine].SetColour(m_aStyles[iStyle].m_uiColour);
        m_aLines[m_iLine].SetScale(m_aStyles[iStyle].m_fScale);
        m_aLines[m_iLine].GetDimensions(m_fWidth, m_fHeight);
    }
    return bDone;
}

TBOOL ACreditsMenuState::IsSkipped(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    return m_oInput.Unk7F0097D0(0) == 1;
}
