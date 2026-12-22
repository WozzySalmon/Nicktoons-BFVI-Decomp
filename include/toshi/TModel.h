#ifndef TOSHI_TMODEL_H
#define TOSHI_TMODEL_H

#include "toshi/Defines.h"

class TModelInstance;

class TFile;

class TModel {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Delete();
    virtual void Unk3();

    TModelInstance *CreateInstance() __asm__("fn_7F17D58C");
    TBOOL LoadTRB(TFile *a_pFile) __asm__("fn_7F17D0C4");
    TBOOL LoadTRB() __asm__("fn_7F17D17C");

    TUINT8 m_aUnk[0xE0];
};

#endif
