// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AWorldShaderHAL, AWorldMaterialHAL and AWorldMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AWorldShader {
public:
    static TClass ms_oClass;
};

class AWorldMaterial {
public:
    static TClass ms_oClass;
};

class AWorldMesh {
public:
    static TClass ms_oClass;
};

class AWorldShaderHAL {
    TDECLARE_CLASS();

public:
    AWorldShaderHAL() __asm__("fn_7F03A190");

    TUINT8 m_aUnk[0x10c];
};

class AWorldMaterialHAL {
    TDECLARE_CLASS();

public:
    AWorldMaterialHAL() __asm__("fn_7F03A5E0");

    TUINT8 m_aUnk[0x98];
};

class AWorldMeshHAL {
    TDECLARE_CLASS();

public:
    AWorldMeshHAL() __asm__("fn_7F03B758");

    TUINT8 m_aUnk[0x1c];
};

TClass *AWorldShaderHAL::GetClass() const { return &ms_oClass; }
TObject *AWorldShaderHAL::CreateTObject() { return (TObject *)new AWorldShaderHAL(); }
TObject *AWorldShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWorldShaderHAL(); }
void AWorldShaderHAL::InitialiseClass() {}
void AWorldShaderHAL::DeinitialiseClass() {}
TClass AWorldShaderHAL::ms_oClass("AWorldShaderHAL", &AWorldShader::ms_oClass, AWorldShaderHAL::CreateTObject, AWorldShaderHAL::CreateTObjectInPlace,
                       AWorldShaderHAL::InitialiseClass, AWorldShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(AWorldShaderHAL), 16);

TClass *AWorldMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *AWorldMaterialHAL::CreateTObject() { return (TObject *)new AWorldMaterialHAL(); }
TObject *AWorldMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWorldMaterialHAL(); }
void AWorldMaterialHAL::InitialiseClass() {}
void AWorldMaterialHAL::DeinitialiseClass() {}
TClass AWorldMaterialHAL::ms_oClass("AWorldMaterialHAL", &AWorldMaterial::ms_oClass, AWorldMaterialHAL::CreateTObject, AWorldMaterialHAL::CreateTObjectInPlace,
                       AWorldMaterialHAL::InitialiseClass, AWorldMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(AWorldMaterialHAL), 4);

TClass *AWorldMeshHAL::GetClass() const { return &ms_oClass; }
TObject *AWorldMeshHAL::CreateTObject() { return (TObject *)new AWorldMeshHAL(); }
TObject *AWorldMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWorldMeshHAL(); }
void AWorldMeshHAL::InitialiseClass() {}
void AWorldMeshHAL::DeinitialiseClass() {}
TClass AWorldMeshHAL::ms_oClass("AWorldMeshHAL", &AWorldMesh::ms_oClass, AWorldMeshHAL::CreateTObject, AWorldMeshHAL::CreateTObjectInPlace,
                       AWorldMeshHAL::InitialiseClass, AWorldMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(AWorldMeshHAL), 4);
