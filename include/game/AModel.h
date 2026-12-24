#ifndef GAME_AMODEL_H
#define GAME_AMODEL_H

#include "game/AMainThreadJob.h"
#include "toshi/T2DList.h"
#include "toshi/TString8.h"

class AModelInstance;
class TManagedModel;
class ACollisionModelSet;
class TModelSceneObject;

// A model file with its instances (0x3C bytes; OpenToshi's AModel2). Code in
// game/AModel.cpp.
class AModel : public T2DList<AModel>::Node {
public:
    // m_uiFlags
    enum {
        FLAG_Loaded = 2,
        FLAG_Render = 4,
        FLAG_Keep = 8 // also without instances
    };

    AModel(const TCHAR *a_szFileName);
    virtual ~AModel();

    // Takes the model that has been loaded.
    void Update();
    void Load();
    // Makes the model of a file that is loaded already.
    void LoadFromTRB(const TCHAR *a_szName, TTRB *a_pTRB);
    void Unload();
    AModelInstance *CreateInstance(TBOOL a_bSounds);
    void DestroyInstance(AModelInstance *a_pInstance);
    void RenderAllInstances();
    void RenderLoadingScreenInstances();

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TBOOL IsLoaded() const TSTRIPPED;
    TBOOL IsFlagged(TUINT8 a_uiFlag) const TSTRIPPED;
    // The model once it is loaded.
    TManagedModel *GetModel() const TSTRIPPED;

    TManagedModel *m_pModel;              // 0x8
    TString8 m_strFileName;               // 0xC
    TString8 m_strName;                   // 0x18: without the folder
    T2DList<AModelInstance> m_lInstances; // 0x24
    ACollisionModelSet *m_pCollision;           // 0x2C: the collision meshes
    AModelLoaderJob *m_pJob;              // 0x30: while it loads
    TUINT8 m_uiFlags;                     // 0x34
};

inline TBOOL AModel::IsLoaded() const { return (m_uiFlags & FLAG_Loaded) != 0; }
inline TBOOL AModel::IsFlagged(TUINT8 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
inline TManagedModel *AModel::GetModel() const { return IsLoaded() ? m_pModel : TNULL; }

#endif
