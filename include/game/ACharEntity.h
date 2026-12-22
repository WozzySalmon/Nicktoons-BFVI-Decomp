#ifndef GAME_ACHARENTITY_H
#define GAME_ACHARENTITY_H

#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class ACharEntity : public TObject {
public:
    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x08];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x02];
    TMatrix44 m_mUnk10;
    TUINT8 m_aUnk50[0x6C - 0x50];
    TFLOAT m_fUnk6C;
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x120 - 0x74];
    TINT m_iUnk120;
    TUINT8 m_aUnk124[0x10];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[0x08];
    TVector4 m_vUnk140;
    TUINT8 m_aUnk150[0x20];
};

#endif
