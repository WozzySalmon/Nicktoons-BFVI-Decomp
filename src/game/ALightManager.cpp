// Unit 0x7F144F04-0x7F145128: ALightManager, which holds the level's lights.
#include <new>
#include "game/ALight.h"

ALightManager *g_pLightManager = TNULL;

ALightNode::ALightNode() {}

ALightManager::ALightManager()
    : m_iNumLights(0), m_iLightIndex(0)
{
    g_pLightManager = this;
    for (TINT i = 0; i < MAX_NODES; i++)
        m_oFreeNodes.PushBack(&m_aNodes[i]);
}

ALightManager::~ALightManager()
{
    g_pLightManager = TNULL;
    m_oFreeNodes.RemoveAll();
}

void ALightManager::UpdateNextLight(TFLOAT a_fDelta)
{
    if (m_iNumLights != 0) {
        ALight *pLight = m_apLights[m_iLightIndex];
        pLight->FindEntities();
        if (++m_iLightIndex >= m_iNumLights) {
            m_iLightIndex = 0;
        }
    }
}

void ALightManager::AddLight(ALight *a_pLight)
{
    m_apLights[m_iNumLights++] = a_pLight;
}

ALightNode *ALightManager::AllocNode()
{
    ALightNode *pNode;
    if (!m_oFreeNodes.IsEmpty())
        pNode = m_oFreeNodes.PopBack();
    else
        pNode = TNULL;
    return pNode;
}

void ALightManager::FreeNode(ALightNode *a_pNode)
{
    m_oFreeNodes.PushBack(a_pNode);
}
