#ifndef GAME_AMODELFACTORY_H
#define GAME_AMODELFACTORY_H

#include "game/AModel.h"
#include "game/TUnkSingletonBase.h"

// Makes the model instances by file name, with one AModel for each file (0x10
// bytes; OpenToshi's), kept in lbl_80135124. Code in game/AModelFactory.cpp.
class AModelFactory : public TUnkSingletonBase<AModelFactory> {
public:
    AModelFactory();
    virtual ~AModelFactory();

    AModelInstance *CreateInstance(const TCHAR *a_szFileName, TBOOL a_bSounds);
    // The same, but the model has this name.
    AModelInstance *CreateInstance(const TCHAR *a_szFileName, const TCHAR *a_szName, TBOOL a_bSounds);
    void DestroyInstance(AModelInstance *a_pInstance);
    TBOOL HasModel(const TCHAR *a_szFileName);
    // Draws the models: in the game, and on the loading screen.
    void Render();
    void RenderLoadingScreenInstances();
    void Update();
    // The file's name without its folder.
    static TString8 GetFilename(const TCHAR *a_szPath);
    // Makes a model of a loaded file, by its name in there.
    void AddModel(const TCHAR *a_szFileName, const TCHAR *a_szName, TTRB *a_pTRB);
    void RemoveModel(const TCHAR *a_szFileName);

    static AModelFactory *ms_pSingleton __asm__("lbl_80135124");

    T2DList<AModel> m_lModels; // 0x4
};

#endif
