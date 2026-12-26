#ifndef TOSHI_TMODEL_H
#define TOSHI_TMODEL_H

#include "toshi/TObject.h"
#include "toshi/TMesh.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TSphere.h"
#include "toshi/TVector4.h"

class TFile;
class TModelInstance;
class TResource;
class TSkeleton;
class TSkeletonInstance;
class TTRB;
struct TTMD;

// The global allocator object, in toshi/TMemory.cpp.


// A model's collision mesh (0x2C bytes), as in OpenBarnyard. Its vectors
// have no virtual destructor, and their template copies are written out as
// ordinary functions at the end of src/toshi/TModel.cpp (address names).
class TModelCollisionData {
public:
    // A pair of 16-bit values (OpenBarnyard: nothing reads them).
    struct S1 {
        S1() {}
        ~S1() {}

        TUINT16 uiUnused1; // 0x0
        TUINT16 uiUnused2; // 0x2
    };

    class S1Vector : public T2GenericDynamicVector {
    public:
        S1Vector() : T2GenericDynamicVector(&g_oGlobalAllocator, 0x40, 0x40, sizeof(S1)) {}
        ~S1Vector()
        {
            Clear();
            if (m_pAllocator)
                Reallocate(0, sizeof(S1));
            else
                m_poElements = TNULL;
        }

        // T2DynamicVector<T>::Clear for an element without a destructor,
        // the copy in AApplication.
        void Clear();
        struct Iterator {
            Iterator(TINT a_iIndex, S1Vector *a_pVector) : m_iIndex(a_iIndex), m_pVector(a_pVector) {}
            Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}
            TINT m_iIndex;
            S1Vector *m_pVector;
        };

        Iterator Erase(Iterator a_itFrom, Iterator a_itTo);
        void SetSize(TINT a_iNewSize);
        S1 &operator[](TINT a_iIndex) { return *(S1 *)(a_iIndex * sizeof(S1) + (TUINT)m_poElements); }
    };

    // One collision group (0x2C bytes).
    struct CollGroup {
        CollGroup() : uiUnused1(0), uiNumFaces(0), uiGroupMask(0) {}

        TString8 strName;   // 0x0
        TUINT32 uiUnused1;     // 0xC
        TUINT32 uiNumFaces; // 0x10
        S1Vector vecS1;     // 0x14
        TUINT32 uiGroupMask;     // 0x28
    };

    class CollGroupVector : public T2GenericDynamicVector {
    public:
        CollGroupVector() : T2GenericDynamicVector(&g_oGlobalAllocator, 0x40, 0x40, sizeof(CollGroup)) {}
        ~CollGroupVector()
        {
            Clear();
            if (m_pAllocator)
                Reallocate(0, sizeof(CollGroup));
            else
                m_poElements = TNULL;
        }

        void Clear();
        // T2DynamicVector<T>::Size, a copy in AApplication.
        TINT Size() const;
        struct Iterator {
            Iterator(TINT a_iIndex, CollGroupVector *a_pVector) : m_iIndex(a_iIndex), m_pVector(a_pVector) {}
            Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}
            TINT m_iIndex;
            CollGroupVector *m_pVector;
        };

        Iterator Erase(Iterator a_itFrom, Iterator a_itTo);
        void SetSize(TINT a_iNewSize);
        // OpenBarnyard's Data(): the element pointer (indexing it adds the
        // element pointer first, operator[] the offset first).
        CollGroup *Data() { return (CollGroup *)m_poElements; }
        // The offset comes first in the original's adds.
        CollGroup &operator[](TINT a_iIndex) { return *(CollGroup *)(a_iIndex * sizeof(CollGroup) + (TUINT)m_poElements); }
    };

    TModelCollisionData();
    ~TModelCollisionData();

    // Frees the vertices and indices and clears the groups.
    void Free();
    // The group that a_iFace is in (OpenBarnyard's?).
    TINT GetGroupForTriangleImp(TINT a_iFace);
    // The three vertices of a triangle.
    void GetTriangle(TINT a_iTriangle, const TVector4 **a_ppVertices) const TSTRIPPED;
    // The group of a triangle.
    TINT GetGroup(TINT a_iTriangle) TSTRIPPED;

    TINT m_iBoneID;              // 0x0
    TVector4 *m_pVertices;       // 0x4
    TUINT32 m_uiNumVertices;     // 0x8
    TUINT16 *m_pIndices;         // 0xC: three per triangle
    TUINT32 m_uiNumIndices;      // 0x10
    CollGroupVector m_vecCollGroups; // 0x14
    TBOOL m_bOneGroup;              // 0x28: whether it has only one group
};

inline void TModelCollisionData::GetTriangle(TINT a_iTriangle, const TVector4 **a_ppVertices) const
{
    const TUINT16 *pIndices = &m_pIndices[a_iTriangle * 3];
    a_ppVertices[0] = &m_pVertices[pIndices[0]];
    a_ppVertices[1] = &m_pVertices[pIndices[1]];
    a_ppVertices[2] = &m_pVertices[pIndices[2]];
}

inline TINT TModelCollisionData::GetGroup(TINT a_iTriangle)
{
    if (m_bOneGroup)
        return 0;
    return GetGroupForTriangleImp(a_iTriangle);
}

// One level of detail (0x20 bytes).
struct TModelLOD {
    TModelLOD()
    {
        m_BoundingSphere.Set(0.0f, 0.0f, 0.0f, 0.0f);
        iNumMeshes = 0;
        ppMeshes = TNULL;
    }

    // The resource interface of mesh a_iIndex (a mesh is a render resource;
    // the terrain callback destroys the meshes through it).
    TResource *GetMeshResource(TINT a_iIndex) { return (TResource *)ppMeshes[a_iIndex]; }

    TSphere m_BoundingSphere;    // 0x0
    TINT iNumMeshes;             // 0x10
    TMesh **ppMeshes;            // 0x14
} __attribute__((aligned(16)));  // the gaps in TModel and after TModelHAL come from it

// A loaded model (0xF0 bytes), as in OpenBarnyard's TModel without the
// asset files. The code is in src/toshi/TModel.cpp.
class TModel {
public:
    enum { MAX_NUM_LODS = 5 };
    enum { FLAGS_CREATED = 1 << 0, FLAGS_LOADED = 1 << 1 };

    typedef TBOOL (*t_ModelLoaderTRBCallback)(TTRB *a_pTRB, TModel *a_pModel);

    TModel();
    // The name with the prefix of the asset pack that is loading, if there is one.
    static const TCHAR *TranslateSymbolName(const TCHAR *a_szName);
    virtual TBOOL Create(const TCHAR *a_szFileName, TBOOL a_bLoad) = 0;
    virtual TBOOL Create(TTMD *a_pTMD, TBOOL a_bLoad) = 0;
    virtual void Delete() = 0;
    virtual TBOOL LoadFromFile(const TCHAR *a_szFileName) = 0;
    virtual void Unload() = 0;
    virtual ~TModel();
    virtual TBOOL GetUnknownFlag() = 0;

    TBOOL Unk7F17D0B4();
    TBOOL Unk7F17D0BC();
    TBOOL LoadTRB(const TCHAR *a_szFileName);
    TBOOL LoadTRB(TTRB *a_pTRB, TBOOL a_bIsAssetFile);
    TBOOL LoadTRB();
    // Lets go of the loaded file and the collision meshes.
    void UnloadTRB();
    TModelInstance *CreateInstance();

    // No inline member functions: ~TModel is the class's first non-inline
    // virtual, so TModel.cpp would emit every inline member out of line,
    // and the original's TModel.cpp has none (callers read m_LODs).
    static t_ModelLoaderTRBCallback ms_cbModelLoaderTRB;

    TUINT32 m_eFlags;                          // 0x0
    TINT m_iNumInstances;                      // 0x4
    TINT m_iNumLODs;                           // 0x8
    TFLOAT m_fRenderDistance;                  // 0xC: OpenBarnyard's name; APropDoor doubles it with LOD 0's radius
    TSkeleton *m_pSkeleton;                    // 0x10
    TModelLOD m_LODs[MAX_NUM_LODS];            // 0x20
    TFLOAT m_aLODDistances[4];                 // 0xC0: LOD i + 1 is used beyond distance i
    TINT m_iNumCollisionMeshes;                // 0xD0
    TModelCollisionData *m_pCollisionMeshes;   // 0xD4
    TTRB *m_pTRB;                              // 0xD8
    TBOOL m_bIsAssetFile;                      // 0xDC: whether the file is the model's own
    // 0xE0: the vtable pointer.
};

// One instance of a model (0x1C bytes), as in OpenBarnyard.
class TModelInstance {
public:
    typedef void (*t_PreRenderCB)(TModelInstance *a_pInstance);
    typedef void (*t_CustomRenderCB)(TModelInstance *a_pInstance, void *a_pUserData);

    TModelInstance(TModel *a_pModel);
    ~TModelInstance();

    void Delete();
    void Update(TFLOAT a_fDeltaTime);
    void Render();

    TModel *GetModel() const { return m_pModel; }
    void SetLOD(TINT a_iLOD) { m_iCurrentLOD = a_iLOD; }

    TModel *m_pModel;                       // 0x0
    TSkeletonInstance *m_pSkeletonInstance; // 0x4
    t_PreRenderCB m_fnPreRenderCb;          // 0x8
    t_CustomRenderCB m_fnCustomRenderCb;    // 0xC
    void *m_pCustomRenderCbUserData;        // 0x10
    TINT m_iCurrentLOD;                     // 0x14
    TINT m_iUnused18;                          // 0x18
};

// The name of the asset being loaded, for messages.
extern const TCHAR *g_szLoadingAsset;

#endif
