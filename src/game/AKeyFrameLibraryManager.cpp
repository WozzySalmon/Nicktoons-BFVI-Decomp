// AKeyFrameLibraryManager, which keeps the keyframe libraries by name.
#include <new>
#include "game/AKeyFrameLibraryManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRenderInterface.h"

extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(AKeyFrameLibraryManager, TObject, 0x10000, 4);

template <>
AKeyFrameLibraryManager *TSingleton<AKeyFrameLibraryManager>::ms_pSingleton = TNULL;

AKeyFrameLibraryManager::AKeyFrameLibraryManager() : m_oLibraries(&g_oGlobalAllocator)
{
    m_oMutex.Create();
}

AKeyFrameLibraryManager::~AKeyFrameLibraryManager()
{
    UnloadAllLibraries();
    m_oMutex.Destroy();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its strings
// are left.
static TSTRIPPED const TCHAR *AKeyFrameLibraryManager_Stripped(TBOOL a_bValue)
{
    return a_bValue ? "" : "%s.tkl";
}

void AKeyFrameLibraryManager::UnloadAllLibraries()
{
    TMutexLock oLock(&m_oMutex);
    LibraryMap::Iterator it = m_oLibraries.Begin();
    LibraryMap::Iterator itEnd = m_oLibraries.End();
    LibraryMap::Iterator itCurrent;
    while (it != itEnd) {
        itCurrent = it;
        ++it;
        oLock.Destroy();
        UnloadLibrary(itCurrent);
        oLock.Create(&m_oMutex);
    }
    m_oLibraries.Clear();
}

void AKeyFrameLibraryManager::UnloadLibrary(const LibraryMap::Iterator &a_rcLibrary)
{
    TMutexLock oLock(&m_oMutex);
    if (a_rcLibrary == m_oLibraries.End())
        return;
    TRenderInterface::GetSingleton()->m_oKeyframeLibraryManager.UnloadLibrary(a_rcLibrary->m_Second);
    m_oLibraries.Remove(a_rcLibrary);
}
