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
#include "game/TUnk7F0A7C60.h"

extern TINT lbl_80135764 __asm__("lbl_80135764");

void Unk7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");

TDEFINE_CLASS_NORUNTIME(SaveLoad, AGameState, 0x10000, 1);

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");

SaveLoad::SaveLoad()
    : m_iUnk2C(0)
{
    lbl_80135098->Unk7F00A374(0);
}

void SaveLoad::OnActivate()
{
    m_iUnk2C = lbl_80135764;
    Unk7F18C6E4(0x40);
    AGameState::OnActivate();
}

void SaveLoad::OnDeactivate()
{
    Unk7F18C6E4(m_iUnk2C);
    AGameState::OnDeactivate();
}
