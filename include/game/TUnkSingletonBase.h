#ifndef GAME_TUNKSINGLETONBASE_H
#define GAME_TUNKSINGLETONBASE_H

#include "toshi/Defines.h"

// The singleton base of the classes that begin with 4 unused bytes (an empty
// first base class still takes them). Unlike TSingleton<T>'s, the pointer is
// the class's own static member. The same class is in Nicktoons Unite!.
template <class T>
class TUnkSingletonBase {
public:
    TUnkSingletonBase() { T::ms_pSingleton = static_cast<T *>(this); }
    ~TUnkSingletonBase() { T::ms_pSingleton = TNULL; }

    static T *GetSingleton() { return T::ms_pSingleton; }
    static TBOOL IsSingletonCreated() { return T::ms_pSingleton != TNULL; }
};

#endif
