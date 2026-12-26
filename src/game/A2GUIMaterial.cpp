// A2GUIMaterial: the material of the GUI's pictures.
#include <new>
#include "game/A2GUIMaterial.h"

TDEFINE_CLASS(A2GUIMaterial, TMaterial, 0x10000, 4);

A2GUIMaterial::A2GUIMaterial()
{
    m_iNumTextures = 1;
    m_eBlendMode = BLENDMODE_TRANSLUCENT;
}

A2GUIMaterial::~A2GUIMaterial()
{
}
