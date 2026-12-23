// AMesh: a mesh with animated texture coordinates.
#include <new>
#include "game/AMesh.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS_NORUNTIME(AMesh, TMesh, 0x10000, 1);

AMesh::AMesh() : m_pLibrary(TNULL), m_pAnimation(TNULL)
{
}

AMesh::~AMesh()
{
}
