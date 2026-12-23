// Class AFrontEndNewGameSave: the save state a new game opens.
#include <new>
#include "game/AFrontEndSaveStates.h"
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/TUnk7F02EB14.h"

class AAutosaveState {
public:
    TUINT8 m_aUnk[0x35c];
    TINT m_iUnk35C;
};

extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");
extern AAutosaveState *lbl_801354F0 __asm__("lbl_801354F0");

TDEFINE_CLASS_NORUNTIME(AFrontEndNewGameSave, SaveLoadSKU, 0x10000, 1);

AFrontEndNewGameSave::AFrontEndNewGameSave(TINT *a_piResult, TUnk7F0A7C60 *a_pSaveData)
    : SaveLoadSKU(a_pSaveData, 1)
{
    m_piResult = a_piResult;
    m_pGivenSaveData = a_pSaveData;
}

void AFrontEndNewGameSave::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    lbl_80135138->m_iUnk74 = 1;

    switch (Unk26()) {
    case 1:
    case -1:
        *m_piResult = 1;
        break;
    case -7:
        *m_piResult = 2;
        break;
    default:
        *m_piResult = 0;
        break;
    }
}

TBOOL AFrontEndNewGameSave::Unk7F045AFC()
{
    return lbl_801354F0->m_iUnk35C != 0;
}
