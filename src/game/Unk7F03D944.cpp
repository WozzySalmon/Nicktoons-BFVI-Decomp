// Unit 0x7F03D944-0x7F03DB88: AEndLevelSaveState, which saves at the end of a level.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "game/SaveGameMenuStates.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F13BCD0.h"

class AEndLevelSaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    AEndLevelSaveState();
    virtual ~AEndLevelSaveState() {};
    virtual TBOOL Unk5() { return TTRUE; }
    virtual void OnRemoval();
    virtual void Unk11();

    TUINT8 m_aUnk04[0x2D0];
    TINT m_iUnk2D4; // 0x2D4
};

extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");

extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

TDEFINE_CLASS_NORUNTIME(AEndLevelSaveState, SaveLoadSKU, 0x10000, 1);

AEndLevelSaveState::AEndLevelSaveState()
    : SaveLoadSKU(lbl_800AD55C.m_pUnk28, TTRUE), m_iUnk2D4(0)
{
}

void AEndLevelSaveState::Unk11()
{
    SaveLoadSKU::Unk11();
    lbl_800AD55C.Unk7F004CA0(1);
}

void AEndLevelSaveState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    if (Unk26() == -7) {
        lbl_801354F0->m_iUnk35C = 2;
        AChangedMemCardConfirmSaveMenuState *pMenu = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
        pMenu->Unk7F050CE4(0x22);
    }
}
