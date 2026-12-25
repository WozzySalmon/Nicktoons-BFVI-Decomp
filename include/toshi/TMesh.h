#ifndef TOSHI_TMESH_H
#define TOSHI_TMESH_H

#include "toshi/TObject.h"

class TMaterial;
class TShader;

class TMesh : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    TMesh() TSTRIPPED;

    virtual TBOOL Validate()
    {
        m_State |= State_Validated;
        return TTRUE;
    }
    virtual void Invalidate() { m_State &= ~State_Validated; }
    virtual TBOOL Create()
    {
        m_State |= State_Created;
        return TTRUE;
    }
    virtual TBOOL Render() { return TTRUE; }
    virtual void OnDestroy() { m_State &= ~State_Created; }

    virtual ~TMesh() {}

    void DestroyResource();

    TMaterial *m_pMaterial;
    TShader *m_pOwnerShader;
    TUINT32 m_State;
};

inline TMesh::TMesh()
{
    m_pMaterial = TNULL;
    m_pOwnerShader = TNULL;
    m_State = 0;
}

#endif
