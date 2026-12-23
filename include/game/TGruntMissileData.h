#ifndef GAME_TGRUNTMISSILEDATA_H
#define GAME_TGRUNTMISSILEDATA_H

#include "toshi/TVector4.h"

// The volcanic grunt's tuning data, and the bases of its behaviour and
// schedules that read it.
struct TGruntMissileData {
    TUINT8 m_aUnk00[0x4];
    TUINT32 m_u04;
    TUINT32 m_u08;
    TVector4 *m_pVec0C;
    TFLOAT m_f10;
    TFLOAT m_f14;
    TFLOAT m_f18;
    TFLOAT m_f1c;
    TUINT32 m_u20;
    TFLOAT m_f24;
    TFLOAT m_f28;
    TFLOAT m_f2c;
    TFLOAT m_f30;
    TFLOAT m_f34;
    TUINT8 m_aUnk38[0x4];
    TFLOAT m_f3c;
    TUINT32 m_u40;
    TUINT32 m_u44;
    TFLOAT m_f48;
    TUINT32 m_u4c;
    TFLOAT m_f50;
    TFLOAT m_f54;
    TFLOAT m_f58;
    TFLOAT m_f5c;
    TFLOAT m_f60;
    TFLOAT m_f64;
    TUINT32 m_u68;
    TUINT32 m_u6c;
    TUINT32 m_u70;
    TUINT32 m_u74;
    TUINT32 m_u78;
    TUINT32 m_u7C;
    TFLOAT m_f80;
    TFLOAT m_f84;
    TFLOAT m_f88;
    TFLOAT m_f8C;
    TFLOAT m_f90;
    TFLOAT m_f94;
};

struct TGruntMissileInner {
    TUINT8 m_aUnk00[0x14];
    TGruntMissileData *m_pData;
};

class TGruntMissileEntity {
public:
    TUINT8 m_aUnk00[0x78];
    TGruntMissileInner *m_pTypeData;
};

class TUnk7F15ED1C {
public:
    TGruntMissileEntity *m_pEntity;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F15ED1C();
};

class AEnemyBehaviour : public TUnk7F15ED1C {
public:
    AEnemyBehaviour() __asm__("__15AEnemyBehaviourP11ABaseEntity");
    virtual ~AEnemyBehaviour();
    TUINT8 m_aUnk0C[0x18];
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xc8];
};

#endif
