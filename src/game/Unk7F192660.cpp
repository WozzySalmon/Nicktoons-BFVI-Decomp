// Unit 0x7F192660-0x7F192AB8: TModelHAL (include/toshi/TModelHAL.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TModelHAL.h"
#include "toshi/TSkeleton.h"

TModelHAL::TModelHAL()
{
}

TModelHAL::~TModelHAL()
{
}

TBOOL TModelHAL::Create(const TCHAR *a_szFileName, TBOOL a_bLoad)
{
    m_eFlags |= FLAGS_CREATED;
    if (a_bLoad == TTRUE && !LoadFromFile(a_szFileName)) {
        m_eFlags &= ~FLAGS_CREATED;
        return TFALSE;
    }
    return TTRUE;
}

TBOOL TModelHAL::Create(TTMD *a_pTMD, TBOOL a_bLoad)
{
    m_eFlags |= FLAGS_CREATED;
    if (a_bLoad == TTRUE && !LoadFromTMD(a_pTMD)) {
        m_eFlags &= ~FLAGS_CREATED;
        return TFALSE;
    }
    return TTRUE;
}

TBOOL TModelHAL::CreateTRB(const TCHAR *a_szFileName, TBOOL a_bLoad)
{
    m_eFlags |= FLAGS_CREATED;
    if (a_bLoad == TTRUE && !LoadFromTRB(a_szFileName)) {
        m_eFlags &= ~FLAGS_CREATED;
        return TFALSE;
    }
    return TTRUE;
}

TBOOL TModelHAL::LoadFromFile(const TCHAR *a_szFileName)
{
    if (m_eFlags & FLAGS_LOADED)
        return TTRUE;
    if (!Unk7F17D0BC())
        return TFALSE;
    m_eFlags |= FLAGS_LOADED;
    return TTRUE;
}

TBOOL TModelHAL::LoadFromTMD(TTMD *a_pTMD)
{
    if (m_eFlags & FLAGS_LOADED)
        return TTRUE;
    if (!Unk7F17D0B4())
        return TFALSE;
    m_eFlags |= FLAGS_LOADED;
    return TTRUE;
}

TBOOL TModelHAL::LoadFromTRB(const TCHAR *a_szFileName)
{
    if (m_eFlags & FLAGS_LOADED)
        return TTRUE;
    if (!LoadTRB(a_szFileName))
        return TFALSE;
    m_eFlags |= FLAGS_LOADED;
    return TTRUE;
}

void TModelHAL::Unload()
{
    if (m_eFlags & FLAGS_LOADED) {
        if (m_iNumInstances != 0)
            return;

        if (m_pSkeleton) {
            m_pSkeleton->m_KeyLibraryInstance.Destroy();
            m_pSkeleton = TNULL;
        }

        for (TINT i = 0; i < m_iNumLODs; i++) {
            TModelLOD &rLOD = m_LODs[i];
            if (rLOD.ppMeshes) {
                for (TINT k = 0; k < rLOD.iNumMeshes; k++) {
                    if (rLOD.ppMeshes[k]) {
                        rLOD.ppMeshes[k]->DestroyResource();
                        rLOD.ppMeshes[k] = TNULL;
                    }
                }
                TFree(rLOD.ppMeshes);
                rLOD.ppMeshes = TNULL;
                rLOD.iNumMeshes = 0;
            }
        }

        Unk7F17D488();
    }
    m_eFlags &= ~FLAGS_LOADED;
}

void TModelHAL::Delete()
{
    Unload();
    delete this;
}

TBOOL TModelHAL::GetUnknownFlag()
{
    return TTRUE;
}
