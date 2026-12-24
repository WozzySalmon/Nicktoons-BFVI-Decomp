#ifndef TOSHI_TMANAGEDMODEL_H
#define TOSHI_TMANAGEDMODEL_H

#include "toshi/Defines.h"

class TModel;
class TModelSceneObject;

// Holds one model (4 bytes), with the model's lifetime and scene-object
// creation, as in OpenBarnyard.
class TManagedModel {
public:
    TManagedModel();
    ~TManagedModel();

    TBOOL Create(const TCHAR *a_szFileName);
    TBOOL CreateFromTRB(const TCHAR *a_szFileName);
    TBOOL SetModel(TModel *a_pModel);
    void Destroy();
    // The name isn't used.
    TModelSceneObject *CreateSceneObject(const TCHAR *a_szName);

    TModel *GetModel() const { return m_pModel; }

    TModel *m_pModel; // 0x0
};

#endif
