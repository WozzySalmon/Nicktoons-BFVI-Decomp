#ifndef GAME_AKEYFRAMELIBRARYMANAGER_H
#define GAME_AKEYFRAMELIBRARYMANAGER_H

#include "toshi/T2Map.h"
#include "toshi/TMutex.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"

class TKeyframeLibrary;

// The keyframe libraries by name (0x38 bytes). Code in
// game/AKeyFrameLibraryManager.cpp.
class AKeyFrameLibraryManager : public TObject, public TSingleton<AKeyFrameLibraryManager> {
    TDECLARE_CLASS();

public:
    struct NameComparator {
        static TINT Compare(const TString8 &a_rFirst, const TString8 &a_rSecond) { return a_rFirst.Compare(a_rSecond, -1); }
    };
    typedef T2Map<TString8, TKeyframeLibrary *, NameComparator> LibraryMap;

    AKeyFrameLibraryManager();
    virtual ~AKeyFrameLibraryManager();

    void UnloadAllLibraries();
    void UnloadLibrary(const LibraryMap::Iterator &a_rcLibrary);

    LibraryMap m_oLibraries; // 0x8
    TMutex m_oMutex;         // 0x20
};

#endif
