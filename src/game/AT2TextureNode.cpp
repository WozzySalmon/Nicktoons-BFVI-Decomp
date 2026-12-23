// A texture of a loaded library.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ATextureLibraryManager.h"
#include "game/TUnk7F18585C.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "string.h"

void AT2TextureNode::Load(void *a_pDescription)
{
    m_pLoaded = new TUnk7F087060();
    m_pLoaded->Unk7F08709C(a_pDescription);
    strcpy(m_szName, static_cast<TTextureDescription *>(a_pDescription)->m_szName);
    m_pTexture = m_pLoaded->m_pTexture;
    m_bShared = TFALSE;
}

void AT2TextureNode::Share(TUnk7F086EB4Texture *a_pTexture)
{
    strcpy(m_szName, a_pTexture->m_oName.m_pBuffer);
    m_pLoaded = &a_pTexture->m_oUnk00;
    m_pTexture = m_pLoaded->m_pTexture;
    m_bShared = TTRUE;
}

void AT2TextureNode::Unload()
{
    m_pTexture = TNULL;
    if (!m_bShared) {
        m_pLoaded->Unk7F087230();
        delete m_pLoaded;
    }
    m_pLoaded = TNULL;
    m_szName[0] = '\0';
}

// Writes out what is known about the texture. The linker dropped it; only its
// texts are left.
void AT2TextureNode::Print()
{
    TDebug_FinalPrintf("Texture [%s]\n", m_szName);
    TDebug_FinalPrintf("\tSize (%d, %d)\n", m_pTexture->m_uiUnk6C, m_pTexture->m_iUnk70);
    switch (m_pTexture->m_uiFlags) {
    case 0:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_RGB565'\n");
        break;
    case 1:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_RGB5A3'\n");
        break;
    case 2:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_RGBA8'\n");
        break;
    case 3:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_CMPR'\n");
        break;
    case 4:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_Z8'\n");
        break;
    case 5:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_Z16'\n");
        break;
    case 6:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_Z24X8'\n");
        break;
    case 7:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INDEX4'\n");
        break;
    case 8:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INDEX8'\n");
        break;
    case 9:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INDEX14X2'\n");
        break;
    case 10:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INTENSITY4'\n");
        break;
    case 11:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INTENSITY4A'\n");
        break;
    case 12:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INTENSITY8'\n");
        break;
    case 13:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INTENSITY8A'\n");
        break;
    default:
        TDebug_FinalPrintf("\tFormat Unknown!'\n");
        break;
    }
}
