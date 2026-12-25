#ifndef TOSHI_TSCENEOBJECT_H
#define TOSHI_TSCENEOBJECT_H

#include "toshi/TMatrix44.h"
#include "toshi/TResource.h"

// The TScene passed to Update/Render is only used as an opaque argument here.
class TScene;
class TResourceCount {
public:
    TUINT8 m_aUnk[0x2c];
    TUINT32 m_uiCount; // 0x2c: the resources that aren't scene objects
};

// A resource that can be attached to a scene, as in OpenJPOG's TSceneObject:
// four bytes of flags after TResource, and four virtual functions that walk
// its children.
class TSceneObject : public TResource {
    TDECLARE_CLASS();

public:
    TSceneObject();
    virtual ~TSceneObject();

    virtual TBOOL Update(TScene &a_rScene);
    virtual TBOOL Render(TScene &a_rScene);
    virtual TBOOL CountResources(TResourceCount *a_pCount);
    virtual void GetIdentity(TMatrix44 *a_pMatrix);

    TUINT32 m_uiFlags; // 0x2c, FLAGS_UNK2 in OpenJPOG
};

#endif
