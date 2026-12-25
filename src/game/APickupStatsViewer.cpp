// Unit 0x7F03D8DC-0x7F03D944: APickupStatsViewer, which holds the pickups' statistics (its other functions are inline).
#include <new>
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "game/SaveGameMenuStates.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
#include "game/AInputHelper.h"
#include "game/AAutosaveManager.h"
#include "game/PoolBlocks.h"
#include "game/APickupStatsDisplay.h"

class APickupStatsViewer;

// Its pointer is TSingleton<APickupStatsViewer>::ms_pSingleton.
template <> class TSingleton<APickupStatsViewer> {
public:
    ~TSingleton();
    static APickupStatsViewer *ms_pSingleton;
};

class APickupStatsViewer : public TSingleton<APickupStatsViewer> {
public:
    AInputHelper m_oInput; // 0x4
    TUINT8 m_aUnk24[0xC];
    APickupStatsDisplay m_oDisplay; // 0x30

    virtual ~APickupStatsViewer();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

APickupStatsViewer *TSingleton<APickupStatsViewer>::ms_pSingleton = TNULL;

inline TSingleton<APickupStatsViewer>::~TSingleton() { ms_pSingleton = TNULL; }

TFLOAT APickupStatsViewer::UnkStripped() { return -1.0f; }

APickupStatsViewer::~APickupStatsViewer() {}
