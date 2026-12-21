#ifndef TOSHI_TKEYFRAMELIBRARYMANAGER_H
#define TOSHI_TKEYFRAMELIBRARYMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TQList.h"

class TFile;
class TKeyframeLibrary;

class TKeyframeLibraryManager {
public:
    TKeyframeLibraryManager();
    ~TKeyframeLibraryManager();

    TKeyframeLibrary *LoadLibrary(TFile *a_pFile);
    TKeyframeLibrary *LoadLibrary(const TCHAR *a_szFilePath);
    void UnloadLibrary(TKeyframeLibrary *a_pLibrary);
    TKeyframeLibrary *GetLibrary(const TCHAR *a_szName);

    TQList<TKeyframeLibrary> m_List; // 0x0
    TINT m_iNumLibraries;            // 0x8
};

#endif
