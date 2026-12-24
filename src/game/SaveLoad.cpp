// Unit 0x7F0A8194-0x7F0A83A0: SaveLoad, the state that reads or writes the save data.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/AVibrationManager.h"
#include "game/SaveLoad.h"
#include "game/AInputManager2.h"
#include "toshi/TVector4.h"
#include "game/ASaveFile.h"

extern TINT lbl_80135764 __asm__("lbl_80135764");

void SetRenderMask(TINT a_iValue) __asm__("SetRenderMask__Fi");

TDEFINE_CLASS_NORUNTIME(SaveLoad, AGameState, 0x10000, 1);

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");

SaveLoad::SaveLoad()
    : m_iOldRenderMask(0)
{
    lbl_80135098->SetContext(0);
}

void SaveLoad::OnActivate()
{
    m_iOldRenderMask = lbl_80135764;
    SetRenderMask(0x40);
    AGameState::OnActivate();
}

void SaveLoad::OnDeactivate()
{
    SetRenderMask(m_iOldRenderMask);
    AGameState::OnDeactivate();
}
