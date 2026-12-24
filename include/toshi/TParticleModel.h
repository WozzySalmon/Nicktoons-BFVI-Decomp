#ifndef TOSHI_TPARTICLEMODEL_H
#define TOSHI_TPARTICLEMODEL_H

#include "toshi/TManagedModel.h"

class TKeyframeLibrary;

// A model that particles are drawn with (0xC bytes), from the TRB. OpenToshi
// has no such class (the names are made up): there the settings hold the model.
class TParticleModel {
public:
    void Create(const TCHAR *a_szFolder);
    void Destroy();

    const TCHAR *m_szName;     // 0x0
    TManagedModel *m_pModel;   // 0x4
    TModelSceneObject *m_pInstance; // 0x8
};

// The models of a TRB (0x10 bytes).
class TParticleModelManager {
public:
    void Create(const TCHAR *a_szFolder);
    void Destroy();
    // The number of the model with this name, or -1.
    TINT FindModel(const TCHAR *a_szName);

    TINT m_iNumModels;           // 0x0
    TParticleModel *m_pModels;   // 0x4
    const TCHAR *m_szLibrary;    // 0x8
    TKeyframeLibrary *m_pLibrary; // 0xC
};

#endif
