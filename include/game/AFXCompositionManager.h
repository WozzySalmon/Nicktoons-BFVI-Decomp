#ifndef GAME_AFXCOMPOSITIONMANAGER_H
#define GAME_AFXCOMPOSITIONMANAGER_H

#include "toshi/TSingleton.h"

class TTRB;
class ATRBLoaderJob;

class AFXCompositionManager;

template <> class TSingleton<AFXCompositionManager> {
public:
    TSingleton();
    ~TSingleton();

    static AFXCompositionManager *GetSingleton() { return ms_pSingleton; }

    static AFXCompositionManager *ms_pSingleton __asm__("lbl_80135320");
};

// Owns the level's effect composition TRB (0x10 bytes): the symbol "FXData"
// and one for each composition (OpenToshi's (de Blob)). Code in
// game/AFXCompositionManager.cpp.
class AFXCompositionManager : public TSingleton<AFXCompositionManager> {
public:
    AFXCompositionManager();
    ~AFXCompositionManager();

    // Starts loading a file.
    TBOOL Load(const TCHAR *a_szFileName);
    // TTRUE once the TRB started by Load is loaded.
    TBOOL IsDoneLoading();
    void UnLoad();
    void Update(TFLOAT a_fDeltaTime);

    TTRB *GetTRB() const { return m_pTRB; }

    ATRBLoaderJob *m_pLoadJob; // 0x4
    TTRB *m_pTRB;             // 0x8
    void *m_pFXDataList;      // 0xC: "FXData"
};

inline TSingleton<AFXCompositionManager>::TSingleton()
{
    ms_pSingleton = static_cast<AFXCompositionManager *>(this);
}

inline TSingleton<AFXCompositionManager>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

#endif
