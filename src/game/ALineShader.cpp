// Unit 0x7F036ED4-0x7F037284: ALineShader, ALineMaterial and ALineMesh.
#include <new>
#include "game/ALineShader.h"

ALineShader *TSingleton<ALineShader>::ms_pSingleton = TNULL;

TDEFINE_CLASS_NORUNTIME(ALineShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ALineMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ALineMesh, TMesh, 0x10000, 1);

ALineShader::ALineShader() {}

ALineShader::~ALineShader() {}

TBOOL ALineShader::Create()
{
    return TShader::Create();
}

ALineMaterial::ALineMaterial() {}

ALineMaterial::~ALineMaterial() {}

ALineMesh::ALineMesh() {}

ALineMesh::~ALineMesh() {}
