#ifndef GAME_TUNK7F065C84_H
#define GAME_TUNK7F065C84_H

#include "game/AMainThreadJob.h"
#include "game/TUnk7F18BD34.h"
#include "game/TUnk7F18D968.h"

class ATextureLibrary;

// A GUI element that fills the screen with a picture (0xF8 bytes): six
// textures of a library of their own. Code in game/Unk7F065C84.cpp.
class TUnk7F065C84 : public TUnk7F18BD34 {
public:
    enum {
        NUM_ROWS = 2,
        NUM_COLUMNS = 3
    };

    // m_eState
    enum {
        STATE_Idle,
        STATE_Loading,
        STATE_Waiting // to be loaded
    };

    TUnk7F065C84();
    virtual ~TUnk7F065C84();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Shows data/matlibs/<a_szName>.ttl, loaded now or in the background.
    void SetPicture(const TCHAR *a_szName, TBOOL a_bInBackground);
    void Unload();
    void LoadLibrary(const TCHAR *a_szName, TBOOL a_bInBackground);
    void CreatePictures();

    TINT GetState() const TSTRIPPED;

    ATextureLibrary *m_pLibrary;                       // 0x54
    TUnk7F18D968 *m_apPictures[NUM_ROWS * NUM_COLUMNS]; // 0x58
    AMatLibLoaderJob *m_pJob;                          // 0x70
    TINT m_eState;                                     // 0x74
    TCHAR m_szName[0x80];                              // 0x78
};

inline TINT TUnk7F065C84::GetState() const { return m_eState; }

#endif
