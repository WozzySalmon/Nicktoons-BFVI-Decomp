// Unit 0x7F03D8DC-0x7F03D944: TUnk7F03D8DC, which holds the pickups' statistics (its other functions are inline).
#include <new>
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "game/SaveGameMenuStates.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
#include "game/AInputHelper.h"
#include "game/AAutosaveManager.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F13BCD0.h"

class TUnk7F03D8DC;

// Its pointer is lbl_80135198.
template <> class TSingleton<TUnk7F03D8DC> {
public:
    ~TSingleton();
    static TUnk7F03D8DC *ms_pSingleton __asm__("lbl_80135198");
};

class TUnk7F03D8DC : public TSingleton<TUnk7F03D8DC> {
public:
    AInputHelper m_oUnk04; // 0x4
    TUINT8 m_aUnk24[0xC];
    TUnk7F13BCD0 m_oUnk30; // 0x30

    virtual ~TUnk7F03D8DC();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

inline TSingleton<TUnk7F03D8DC>::~TSingleton() { ms_pSingleton = TNULL; }

TFLOAT TUnk7F03D8DC::UnkStripped() { return -1.0f; }

TUnk7F03D8DC::~TUnk7F03D8DC() {}
