// Unit 0x7F29499C-0x7F295128: TQuaternion (include/toshi/TQuaternion.h), as
// in OpenToshi (de Blob).

#include <new>
#include "toshi/TQuaternion.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPlane.h"
#include "toshi/TMath.h"

// The original linker left out the functions nothing calls (TSTRIPPED in
// include/toshi/Defines.h), but their float constants are still in the
// file's .rodata (OpenToshi's SetVectorDirection has some of the ones after
// RotateVector: 0.95f and the degrees to radians). The TQuaternion_Stripped
// functions only give those constants, in the original's order.

// acosf, sinf, sqrtf, atan2f, asinf and TMath::SinCos (not identified yet).
extern "C" TFLOAT fn_7F1E77A8(TFLOAT a_fValue);
extern "C" TFLOAT fn_7F1E8E0C(TFLOAT a_fValue);
extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue);
extern "C" TFLOAT fn_7F1E7C20(TFLOAT a_fY, TFLOAT a_fX);
extern "C" TFLOAT fn_7F1E79F4(TFLOAT a_fValue);
void fn_7F16A050(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos) __asm__("SinCos__5TMathfRfT2");

// Three globals built in the file's static initialiser. The first is
// (0, 0, 0, 1), the identity, which the game uses as a quaternion; the
// second is (0, 0, 1) and the third (0, 0, 1, 1), which the game passes to
// RotateVector as a TVector4. Their names are unknown.
extern TVector3 lbl_800CFE50 __asm__("lbl_800CFE50");
extern TVector4 lbl_800CFE60 __asm__("lbl_800CFE60");
const TQuaternion TQuaternion::IDENTITY(0.0f, 0.0f, 0.0f, 1.0f);
TVector3 lbl_800CFE50(0.0f, 0.0f, 1.0f);
TVector4 lbl_800CFE60(0.0f, 0.0f, 1.0f, 1.0f);

void TPlane::Unk7F2948EC(const TVector3 &a_rcPoint1, const TVector3 &a_rcPoint2, const TVector3 &a_rcPoint3)
{
    TMath::TriangleNormalCounterClockwise(m_Normal, a_rcPoint1, a_rcPoint2, a_rcPoint3);
    m_fDistance = a_rcPoint1.x * m_Normal.x + a_rcPoint1.y * m_Normal.y + a_rcPoint1.z * m_Normal.z;
}

TQuaternion &TQuaternion::operator*=(const TQuaternion &a_rcQuat)
{
    // All sixteen products first, in order: the original's instruction order
    // needs that.
    TFLOAT fXX = x * a_rcQuat.x;
    TFLOAT fXY = x * a_rcQuat.y;
    TFLOAT fXZ = x * a_rcQuat.z;
    TFLOAT fXW = x * a_rcQuat.w;
    TFLOAT fYX = y * a_rcQuat.x;
    TFLOAT fYY = y * a_rcQuat.y;
    TFLOAT fYZ = y * a_rcQuat.z;
    TFLOAT fYW = y * a_rcQuat.w;
    TFLOAT fZX = z * a_rcQuat.x;
    TFLOAT fZY = z * a_rcQuat.y;
    TFLOAT fZZ = z * a_rcQuat.z;
    TFLOAT fZW = z * a_rcQuat.w;
    TFLOAT fWX = w * a_rcQuat.x;
    TFLOAT fWY = w * a_rcQuat.y;
    TFLOAT fWZ = w * a_rcQuat.z;
    TFLOAT fWW = w * a_rcQuat.w;
    Set(fXW + fWX + fYZ - fZY,
        fYW + fWY + fZX - fXZ,
        fZW + fWZ + fXY - fYX,
        fWW - fXX - fYY - fZZ);
    return *this;
}

TQuaternion &TQuaternion::operator*=(TFLOAT a_fScalar)
{
    x *= a_fScalar;
    y *= a_fScalar;
    z *= a_fScalar;
    w *= a_fScalar;
    return *this;
}

TQuaternion &TQuaternion::operator/=(TFLOAT a_fScalar)
{
    if (a_fScalar != 0.0f)
        *this *= 1.0f / a_fScalar;
    return *this;
}

TSTRIPPED void TQuaternion_Stripped1(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.5f;
}

TQuaternion TQuaternion::operator*(const TQuaternion &a_rcQuat) const
{
    TQuaternion qResult = *this;
    qResult *= a_rcQuat;
    return qResult;
}

void TQuaternion::RotateAroundAxis(const TVector3 &a_rcAxis, TFLOAT a_fAngle)
{
    TFLOAT fSin;
    TFLOAT fCos;
    fn_7F16A050(a_fAngle * 0.5f, fSin, fCos);
    TQuaternion qRotation;
    qRotation.x = a_rcAxis.x * fSin;
    qRotation.y = a_rcAxis.y * fSin;
    qRotation.z = a_rcAxis.z * fSin;
    qRotation.w = fCos;
    *this *= qRotation;
}

void TQuaternion::SetRotation(const TVector3 &a_rcAxis, TFLOAT a_fAngle)
{
    TFLOAT fSin;
    TFLOAT fCos;
    fn_7F16A050(a_fAngle * 0.5f, fSin, fCos);
    x = a_rcAxis.x * fSin;
    y = a_rcAxis.y * fSin;
    z = a_rcAxis.z * fSin;
    w = fCos;
}

void TQuaternion::Multiply(TQuaternion &a_rOut, const TQuaternion &a_rcQuat1, const TQuaternion &a_rcQuat2)
{
    a_rOut = a_rcQuat1;
    a_rOut *= a_rcQuat2;
}

TSTRIPPED void TQuaternion_Stripped2(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.0f;
}

void TQuaternion::Slerp(TQuaternion &a_rOut, const TQuaternion &a_rStart, const TQuaternion &a_rEnd, TFLOAT a_fProgress)
{
    if (a_fProgress == 0.0f) {
        a_rOut.x = a_rStart.x;
        a_rOut.y = a_rStart.y;
        a_rOut.z = a_rStart.z;
        a_rOut.w = a_rStart.w;
        return;
    }
    if (a_fProgress == 1.0f) {
        a_rOut.x = a_rEnd.x;
        a_rOut.y = a_rEnd.y;
        a_rOut.z = a_rEnd.z;
        a_rOut.w = a_rEnd.w;
        return;
    }

    TFLOAT fDot = a_rStart.x * a_rEnd.x + a_rStart.y * a_rEnd.y + a_rStart.z * a_rEnd.z + a_rStart.w * a_rEnd.w;
    TVector4 vEnd;
    if (fDot < 0.0f) {
        vEnd.Set(-a_rEnd.x, -a_rEnd.y, -a_rEnd.z, -a_rEnd.w);
        fDot = -fDot;
    } else {
        vEnd = a_rEnd.AsVector4();
    }

    TFLOAT fScale0;
    TFLOAT fScale1;
    if (1.0f - fDot > 0.001f) {
        TFLOAT fOmega = fn_7F1E77A8(fDot);
        TFLOAT fOneOverSin = 1.0f / fn_7F1E8E0C(fOmega);
        fScale0 = fn_7F1E8E0C((1.0f - a_fProgress) * fOmega) * fOneOverSin;
        fScale1 = fn_7F1E8E0C(a_fProgress * fOmega) * fOneOverSin;
    } else {
        fScale0 = 1.0f - a_fProgress;
        fScale1 = a_fProgress;
    }

    a_rOut.x = fScale0 * a_rStart.x + fScale1 * vEnd.x;
    a_rOut.y = fScale0 * a_rStart.y + fScale1 * vEnd.y;
    a_rOut.z = fScale0 * a_rStart.z + fScale1 * vEnd.z;
    a_rOut.w = fScale0 * a_rStart.w + fScale1 * vEnd.w;
}

// Goes the short way round, then makes the result a unit quaternion.
void TQuaternion::Nlerp(TQuaternion &a_rOut, const TQuaternion &a_rStart, const TQuaternion &a_rEnd, TFLOAT a_fProgress)
{
    if (TVector4::DotProduct4(a_rStart.AsVector4(), a_rEnd.AsVector4()) < 0.0f) {
        TQuaternion qStep;
        Add(qStep, a_rEnd, a_rStart);
        qStep.AsVector4().Multiply4(qStep.AsVector4(), a_fProgress);
        Subtract(a_rOut, qStep, a_rStart);
    } else {
        TQuaternion qStep;
        Subtract(qStep, a_rEnd, a_rStart);
        qStep.AsVector4().Multiply4(qStep.AsVector4(), a_fProgress);
        Add(a_rOut, qStep, a_rStart);
    }
    a_rOut /= fn_7F1E897C(a_rOut.x * a_rOut.x + a_rOut.y * a_rOut.y + a_rOut.z * a_rOut.z + a_rOut.w * a_rOut.w);
}

TSTRIPPED void TQuaternion_Stripped3(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.0f;
    a_pfOut[1] = 1.0f;
}

TSTRIPPED void TQuaternion_Stripped4(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.0f;
}

void TQuaternion::RotateVector(TVector4 &a_rOut, const TQuaternion &a_rcQuat, const TVector4 &a_rcVec)
{
    TQuaternion qConjugate = a_rcQuat;
    qConjugate.SetConjugate();
    TQuaternion qVec(a_rcVec.x, a_rcVec.y, a_rcVec.z, 0.0f);
    TQuaternion qResult;
    qResult = a_rcQuat * qVec * qConjugate;
    a_rOut.Set(qResult.x, qResult.y, qResult.z, 1.0f);
}

TSTRIPPED void TQuaternion_Stripped5(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 1.0f;
    a_pfOut[1] = 0.0f;
    a_pfOut[2] = 0.95f;
    a_pfOut[3] = 90.0f;
    a_pfOut[4] = 0.017453294f;
    a_pfOut[5] = 180.0f;
}

void TQuaternion::GetEulerXYZ(TVector3 &a_rOutVec) const
{
    TMatrix44 matrix;
    matrix.SetFromQuaternion(*this);

    TFLOAT fVal1 = matrix.m_f31;
    if (fVal1 < -1.0f)
        fVal1 = -1.0f;
    if (fVal1 > 1.0f)
        fVal1 = 1.0f;

    TFLOAT fVal2 = fn_7F1E897C(1.0f - fVal1 * fVal1);
    if (matrix.m_f11 < 0.0f && matrix.m_f33 < 0.0f)
        fVal2 = -fVal2;

    if (fVal2 > 0.001f || fVal2 < -0.001f) {
        TFLOAT fVal3 = 1.0f / fVal2;
        a_rOutVec.x = fn_7F1E7C20(matrix.m_f32 * fVal3, matrix.m_f33 * fVal3);
        a_rOutVec.y = fn_7F1E7C20(fVal1, fVal2);
        a_rOutVec.z = fn_7F1E7C20(matrix.m_f21 * fVal3, matrix.m_f11 * fVal3);
    } else {
        a_rOutVec.x = fn_7F1E7C20(-matrix.m_f32, matrix.m_f22);
        a_rOutVec.y = -fn_7F1E79F4(fVal1);
        a_rOutVec.z = 0.0f;
    }
}

void TQuaternion::SetFromEulerYX(const TFLOAT *a_pfAngles)
{
    TFLOAT fSin;
    TFLOAT fCos;
    fn_7F16A050(a_pfAngles[0] * 0.5f, fSin, fCos);
    TQuaternion qX;
    qX.x = fSin;
    qX.y = 0.0f;
    qX.z = 0.0f;
    qX.w = fCos;
    fn_7F16A050(a_pfAngles[1] * 0.5f, fSin, fCos);
    TQuaternion qY;
    // DEADLOCAL: 16 bytes of the original's frame, after qY, that no instruction
    // touches. The type and name are guesses (a third one, for the Z axis?).
    TQuaternion qZ;
    qY.x = 0.0f;
    qY.y = fSin;
    qY.z = 0.0f;
    qY.w = fCos;
    Multiply(*this, qY, qX);
}

TSTRIPPED void TQuaternion_Stripped6(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.5f;
    a_pfOut[1] = 1.0f;
}
