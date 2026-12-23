#ifndef TOSHI_TMODELHAL_H
#define TOSHI_TMODELHAL_H

#include "toshi/TModel.h"

// The model that the GameCube renderer makes (0xF0 bytes; the name is
// OpenBarnyard's). Code in game/Unk7F192660.cpp.
class TModelHAL : public TModel {
public:
    TModelHAL();
    virtual TBOOL Create(const TCHAR *a_szFileName, TBOOL a_bLoad);
    virtual TBOOL Create(TTMD *a_pTMD, TBOOL a_bLoad);
    virtual void Delete();
    virtual TBOOL LoadFromFile(const TCHAR *a_szFileName);
    virtual void Unload();
    virtual ~TModelHAL();
    virtual TBOOL GetUnknownFlag();
    virtual TBOOL LoadFromTMD(TTMD *a_pTMD);
    virtual TBOOL LoadFromTRB(const TCHAR *a_szFileName);

    // The same as Create with a TRB file, which is what the game's models are.
    TBOOL CreateTRB(const TCHAR *a_szFileName, TBOOL a_bLoad);

    TUINT8 m_aUnkE4[0xC]; // 0xE4
};

#endif
