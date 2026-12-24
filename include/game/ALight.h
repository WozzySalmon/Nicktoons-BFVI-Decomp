#ifndef GAME_ALIGHT_H
#define GAME_ALIGHT_H

#include "toshi/T2DList.h"
#include "game/ABaseEntity.h"

class ALight;
class AModelInstance;

// An entity a light shines on.
class ALightNode : public T2DList<ALightNode>::Node {
public:
    ALightNode();
    ~ALightNode() {}

    ABaseEntity *m_pEntity; // 0x8
};

// The level's lights (0x1E0 bytes; code in game/Unk7F144F04.cpp).
class ALightManager {
public:
    enum {
        MAX_LIGHTS = 20,
        MAX_NODES = 32
    };

    ALightManager();
    ~ALightManager();

    void UpdateNextLight(TFLOAT a_fDelta);
    void AddLight(ALight *a_pLight);
    ALightNode *AllocNode();
    void FreeNode(ALightNode *a_pNode);

    ALight *m_apLights[MAX_LIGHTS];  // 0x0
    TINT m_iNumLights;               // 0x50
    TINT m_iLightIndex;              // 0x54
    ALightNode m_aNodes[MAX_NODES];  // 0x58
    T2DList<ALightNode> m_oFreeNodes; // 0x1D8
};

extern ALightManager *lbl_801355BC __asm__("lbl_801355BC");

// What an entity's model component points at.
struct TUnkModelComponent {
    TUINT8 m_aUnk00[0xC];
    AModelInstance *m_pModel; // 0xC
};

// The base of the lights (0xB0 bytes; code in game/Unk7F144914.cpp).
class ALight : public ABaseEntity {
    TDECLARE_CLASS();

public:
    ALight();
    virtual ~ALight();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PreRenderUpdate();
    virtual void FindEntities();                          // looks for the entities in range
    virtual void LightEntity(ABaseEntity *a_pEntity) = 0; // lights an entity
    virtual void Unk38() = 0;

    TUINT32 m_uiColour;          // 0x90
    TUINT32 m_uiFlags;           // 0x94
    TFLOAT m_fRadius;            // 0x98
    T2DList<ALightNode> m_oList; // 0x9C: the entities it shines on
};

inline TUINT32 LightColour(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB)
{
    return ((TUINT32)(TUINT8)(a_fR * 255.0f) << 24) | ((TUINT32)(TUINT8)(a_fG * 255.0f) << 16) |
           ((TUINT32)(TUINT8)(a_fB * 255.0f) << 8);
}

inline void UnpackColour(TUINT32 a_uiColour, TFLOAT &a_rfR, TFLOAT &a_rfG, TFLOAT &a_rfB)
{
    a_rfR = (a_uiColour >> 24) * (1.0f / 255.0f);
    a_rfG = ((a_uiColour >> 16) & 0xFF) * (1.0f / 255.0f);
    a_rfB = ((a_uiColour >> 8) & 0xFF) * (1.0f / 255.0f);
}

#endif
