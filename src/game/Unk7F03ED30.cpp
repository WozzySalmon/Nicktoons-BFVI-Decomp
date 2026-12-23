// The reward's menu.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "game/AInGamePopUpState.h"
#include "game/GUICommon.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"

TDEFINE_CLASS(AInGamePopUpState, ABaseMenuState, 0x10000, 4);

AInGamePopUpState::AInGamePopUpState() {}

AInGamePopUpState::~AInGamePopUpState() {}

void AInGamePopUpState::OnInsertion()
{
    const TWCHAR *wszTitle = TS16_LITERAL("\000I\000n\000G\000a\000m\000e\000 \000R\000e\000w\000a\000r\000d\000 \000P\000o\000p\000U\000p\000");
    const TWCHAR *wszButton = T2Locale::ms_pSingleton->GetString(0x39);
    m_oUnk2C.AddText(wszTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(wszButton, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(0);
    m_oInput.Unk7F00976C(6, TFALSE, -1.0f);
    m_oInput.Unk7F008E50(0.0f);
    ABaseMenuState::OnInsertion();
}

void AInGamePopUpState::OnRemoval()
{
    TUnk80135098::ms_pSingleton->m_oUnk138 = TUnk80135098Controller();
    ABaseMenuState::OnRemoval();
}

TBOOL AInGamePopUpState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_oInput.Unk7F0097D0(6) == TTRUE)
        return TTRUE;
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
