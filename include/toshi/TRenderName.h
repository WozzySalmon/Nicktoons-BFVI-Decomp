#ifndef TOSHI_TRENDERNAME_H
#define TOSHI_TRENDERNAME_H

#include "toshi/Defines.h"
#include "toshi/TStringManager.h"

// Only an inline SetName, like OpenBarnyard's TMaterial::SetName (the class
// has a made-up name). The render files (TScene, TShader, TTransformObject,
// TVertexFactoryResourceInterface, TLightingNode...) have an empty string
// right after their "bad_alloc" and no code that uses it: a header they all
// include has an inline function with it. In Nicktoons Unite! the function
// also prints an "[ERROR] %s is to long" message; here only the files with
// their own SetName (TShader, TResource, TSkeleton) have that text.
class TRenderName {
public:
    void SetName(const TCHAR *a_szName)
    {
        if (a_szName == TNULL)
            a_szName = "";
        TStringManager::String8Copy(m_szName, a_szName, 0x20);
    }

    TCHAR m_szName[0x20];
};

#endif
