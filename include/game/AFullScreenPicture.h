#ifndef GAME_AFULLSCREENPICTURE_H
#define GAME_AFULLSCREENPICTURE_H

#include "game/AMainThreadJob.h"
#include "toshi/T2GUIElement.h"
#include "toshi/T2GUIPolygon.h"

class ATextureLibrary;

// A GUI element that fills the screen with a picture (0xF8 bytes): six
// textures of a library of their own. Code in game/AFullScreenPicture.cpp.
class AFullScreenPicture : public T2GUIElement {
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

    AFullScreenPicture();
    virtual ~AFullScreenPicture();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Shows data/matlibs/<a_szName>.ttl, loaded now or in the background.
    void SetPicture(const TCHAR *a_szName, TBOOL a_bInBackground);
    void Unload();
    void LoadLibrary(const TCHAR *a_szName, TBOOL a_bInBackground);
    void CreatePictures();

    TINT GetState() const TSTRIPPED;

    ATextureLibrary *m_pLibrary;                       // 0x54
    T2GUIPolygon *m_apPictures[NUM_ROWS * NUM_COLUMNS]; // 0x58
    AMatLibLoaderJob *m_pJob;                          // 0x70
    TINT m_eState;                                     // 0x74
    TCHAR m_szName[0x80];                              // 0x78
};

inline TINT AFullScreenPicture::GetState() const { return m_eState; }

#endif
