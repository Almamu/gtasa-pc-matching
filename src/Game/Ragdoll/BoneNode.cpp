#include "BoneNode.h"
#include "../Animation/RpAnimBlend.h"
#include "../Maths/Maths.h"
#include <rtslerp.h>
#include <math.h>

#define RADTODEG(x) (((x) * 180.0f) / PI)
#define DEGTORAD(x) (((x) * PI) / 180.0f)

BoneNode_c::BoneNode_c()
{
}

BoneNode_c::~BoneNode_c()
{
}

void BoneNode_c::AddChild(BoneNode_c *pChildBoneNode)
{
    pChildBoneNode->m_parent = this;
    m_childList.AddItem(pChildBoneNode);
}

void BoneNode_c::GetLimits(int32 axis, float *min, float *max)
{
    if (axis == 0)
    {
        *min = m_minLimit.x;
        *max = m_maxLimit.x;
    }
    else if (axis == 1)
    {
        *min = m_minLimit.y;
        *max = m_maxLimit.y;
    }
    else if (axis == 2)
    {
        *min = m_minLimit.z;
        *max = m_maxLimit.z;
    }
}

void BoneNode_c::SetLimits(int32 axis, float min, float max)
{
    if (axis == 0)
    {
        m_minLimit.x = min;
        m_maxLimit.x = max;
    }
    else if (axis == 1)
    {
        m_minLimit.y = min;
        m_maxLimit.y = max;
    }
    else if (axis == 2)
    {
        m_minLimit.z = min;
        m_maxLimit.z = max;
    }
}

float BoneNode_c::GetSpeed()
{
    return m_speed;
}

void BoneNode_c::SetSpeed(float speed)
{
    m_speed = speed;
}

void BoneNode_c::CalcWldMat(RwMatrix *pParentMat)
{
    RwMatrix thisMat;

    RtQuatConvertToMatrix(&m_keyFrameQuat, &thisMat);
    thisMat.pos = m_keyFrameTrans;
    RwMatrixMultiply(&m_wldMat, &thisMat, pParentMat);

    BoneNode_c *pChildNode = (BoneNode_c *)m_childList.GetHead();
    while (pChildNode)
    {
        pChildNode->CalcWldMat(&m_wldMat);
        pChildNode = (BoneNode_c *)m_childList.GetNext(pChildNode);
    }
}

void BoneNode_c::BlendKeyframe(float blend)
{
    if (blend >= 1.0)
    {
        m_pAnimKeyFrame->q = m_keyFrameQuat;
    }
    else if (blend > 0.0f)
    {
        RtQuat q1 = m_pAnimKeyFrame->q;
        RtQuat q2 = m_keyFrameQuat;
        RtQuatSlerpCache slerpCache;

        RtQuatSetupSlerpCache(&q1, &q2, &slerpCache);
        RtQuatSlerp(&m_pAnimKeyFrame->q, &q1, &q2, blend, &slerpCache);
    }
}

int32 BoneNode_c::GetIdFromBoneTag(int32 boneTag)
{
    for (int32 i = 0; i < 32; i++)
    {
        if (boneTag == BoneNodeManager_c::ms_boneInfos[i].boneTag)
            return i;
    }

    return -1;
}

// Android's, but for the x and z angles, which PC keeps in floats like yr: the asm multiplies all four by 180.0f and
// 1 / PI in single precision
void BoneNode_c::QuatToEuler(RtQuat *quat, RwV3d *euler)
{
    float matrix[3][3];
    float cx, sx;
    float sy, cy, yr;
    float xr, zr;
    float cz, sz;

    matrix[0][0] = 1.0f - (2.0f * quat->imag.y * quat->imag.y) - (2.0f * quat->imag.z * quat->imag.z);
    matrix[1][0] = (2.0f * quat->imag.x * quat->imag.y) + (2.0f * quat->real * quat->imag.z);
    matrix[2][0] = (2.0f * quat->imag.x * quat->imag.z) - (2.0f * quat->real * quat->imag.y);
    matrix[2][1] = (2.0f * quat->imag.y * quat->imag.z) + (2.0f * quat->real * quat->imag.x);
    matrix[2][2] = 1.0f - (2.0f * quat->imag.x * quat->imag.x) - (2.0f * quat->imag.y * quat->imag.y);

    sy = -matrix[2][0];
    cy = sqrt(1 - (sy * sy));
    yr = atan2(sy, cy);
    euler->y = (yr * 180.0f) / PI;

    if (sy != 1.0f && sy != -1.0f)
    {
        cx = matrix[2][2] / cy;
        sx = matrix[2][1] / cy;
        xr = atan2(sx, cx);
        euler->x = (xr * 180.0f) / PI;

        cz = matrix[0][0] / cy;
        sz = matrix[1][0] / cy;
        zr = atan2(sz, cz);
        euler->z = (zr * 180.0f) / PI;
    }
    else
    {
        matrix[1][1] = 1.0f - (2.0f * quat->imag.x * quat->imag.x) - (2.0f * quat->imag.z * quat->imag.z);
        matrix[1][2] = (2.0f * quat->imag.y * quat->imag.z) - (2.0f * quat->real * quat->imag.x);
        cx = matrix[1][1];
        sx = -matrix[1][2];
        xr = atan2(sx, cx);
        euler->x = (xr * 180.0f) / PI;

        cz = 1.0f;
        sz = 0.0f;
        zr = atan2(sz, cz);
        euler->z = (zr * 180.0f) / PI;
    }
}

// A draft, and out of the #ifdef as the code of Limit, which matches, depends on seeing this.
// Android's form, written into quat and divided by the magnitude: 4 bytes off, as the original loads `quat` into eax
// before the magnitude sum's z term (fld st(1); fmul st(2)) and cl after it. The same sum with oneOverMag locals kept
// oneOverMag in a register (56 bytes off); writing the sum with the real part first changed nothing
void BoneNode_c::EulerToQuat(RwV3d *euler, RtQuat *quat)
{
    float rx, ry, rz;
    float tx, ty, tz;
    float cx, cy, cz;
    float sx, sy, sz;
    float cc, cs, sc, ss;
    float magnitude;

    rx = DEGTORAD(euler->x);
    ry = DEGTORAD(euler->y);
    rz = DEGTORAD(euler->z);

    tx = rx * 0.5f;
    ty = ry * 0.5f;
    tz = rz * 0.5f;

    cx = CMaths::Cos(tx);
    cy = CMaths::Cos(ty);
    cz = CMaths::Cos(tz);
    sx = CMaths::Sin(tx);
    sy = CMaths::Sin(ty);
    sz = CMaths::Sin(tz);

    cc = cx * cz;
    cs = cx * sz;
    sc = cz * sx;
    ss = sx * sz;

    quat->imag.x = cy * sc - sy * cs;
    quat->imag.y = cc * sy + cy * ss;
    quat->imag.z = cy * cs - sy * sc;
    quat->real = cy * cc + sy * ss;

    magnitude = quat->imag.x * quat->imag.x + quat->imag.y * quat->imag.y + quat->imag.z * quat->imag.z +
                quat->real * quat->real;

    quat->imag.x /= magnitude;
    quat->imag.y /= magnitude;
    quat->imag.z /= magnitude;
    quat->real /= magnitude;
}

BoneNodeManager_c g_boneNodeMan;

BoneNodeManager_c::BoneNodeManager_c()
{
}

BoneNodeManager_c::~BoneNodeManager_c()
{
}

bool8 BoneNodeManager_c::Init()
{
    for (int32 i = 0; i < 128; i++)
        m_boneNodePool.AddItem(&m_boneNodes[i]);

    return true;
}

void BoneNodeManager_c::Exit()
{
    m_boneNodePool.RemoveAll();
}

void BoneNodeManager_c::Reset()
{
    Exit();
    Init();
}

BoneNode_c *BoneNodeManager_c::GetBoneNode()
{
    return (BoneNode_c *)m_boneNodePool.RemoveHead();
}

void BoneNodeManager_c::ReturnBoneNode(BoneNode_c *pBoneNode)
{
    m_boneNodePool.AddItem(pBoneNode);
}

int32 BoneNodeManager_c::GetNumBoneNodesLeft()
{
    return m_boneNodePool.GetNumItems();
}

void BoneNode_c::InitLimits()
{
    BoneInfo_t boneInfo = BoneNodeManager_c::ms_boneInfos[GetIdFromBoneTag(m_boneTag)];

    m_minLimit.x = boneInfo.poseRots[0] - boneInfo.xLimits[0];
    m_minLimit.y = boneInfo.poseRots[1] - boneInfo.yLimits[0];
    m_minLimit.z = boneInfo.poseRots[2] - boneInfo.zLimits[0];
    m_maxLimit.x = boneInfo.poseRots[0] + boneInfo.xLimits[1];
    m_maxLimit.y = boneInfo.poseRots[1] + boneInfo.yLimits[1];
    m_maxLimit.z = boneInfo.poseRots[2] + boneInfo.zLimits[1];
}

void BoneNode_c::ClampLimitsDefault(bool8 xAxis, bool8 yAxis, bool8 zAxis)
{
    static bool bTestSkipClampDefault = true;

    if (!bTestSkipClampDefault)
    {
        BoneInfo_t boneInfo = BoneNodeManager_c::ms_boneInfos[GetIdFromBoneTag(m_boneTag)];

        if (xAxis)
            m_minLimit.x = m_maxLimit.x = boneInfo.poseRots[0];
        if (yAxis)
            m_minLimit.y = m_maxLimit.y = boneInfo.poseRots[1];
        if (zAxis)
            m_minLimit.z = m_maxLimit.z = boneInfo.poseRots[2];
    }
}

void BoneNode_c::ClampLimitsCurrent(bool8 xAxis, bool8 yAxis, bool8 zAxis)
{
    static bool bTestSkipClampCurrent = true;

    if (!bTestSkipClampCurrent)
    {
        RwV3d angles;
        QuatToEuler(&m_keyFrameQuat, &angles);

        if (xAxis)
            m_minLimit.x = m_maxLimit.x = angles.x;
        if (yAxis)
            m_minLimit.y = m_maxLimit.y = angles.y;
        if (zAxis)
            m_minLimit.z = m_maxLimit.z = angles.z;
    }
}

void BoneNode_c::Limit(float blend)
{
    RwV3d angles;
    float fTempMinY, fTempMaxY;
    float fTempMinZ, fTempMaxZ;

    QuatToEuler(&m_keyFrameQuat, &angles);

    if (angles.x < m_minLimit.x)
        angles.x = m_minLimit.x;
    if (angles.x > m_maxLimit.x)
        angles.x = m_maxLimit.x;

    fTempMinY = m_minLimit.y;
    fTempMaxY = m_maxLimit.y;

    if (angles.y < fTempMinY)
        angles.y = fTempMinY;
    if (angles.y > fTempMaxY)
        angles.y = fTempMaxY;

    fTempMinZ = m_minLimit.z;
    fTempMaxZ = m_maxLimit.z;

    if (m_boneTag == 5)
    {
        BoneInfo_t boneInfo = BoneNodeManager_c::ms_boneInfos[GetIdFromBoneTag(m_boneTag)];
        float fLimitRange = CMaths::Max(0.0f, 1.0f - CMaths::Abs(angles.x) / 45.0f);
        fTempMinZ = boneInfo.poseRots[2] + (fTempMinZ - boneInfo.poseRots[2]) * fLimitRange;
        fTempMaxZ = boneInfo.poseRots[2] + (fTempMaxZ - boneInfo.poseRots[2]) * fLimitRange;
    }

    if (angles.z < fTempMinZ)
        angles.z = fTempMinZ;
    if (angles.z > fTempMaxZ)
        angles.z = fTempMaxZ;

    EulerToQuat(&angles, &m_keyFrameQuat);
}

bool8 BoneNode_c::Init(int32 boneTag, RpHAnimBlendInterpFrame *pAnimKeyFrame)
{
    m_boneTag = boneTag;
    m_pAnimKeyFrame = pAnimKeyFrame;
    m_keyFrameQuat = pAnimKeyFrame->q;
    m_keyFrameTrans = pAnimKeyFrame->t;
    m_parent = NULL;
    m_childList.RemoveAll();

    InitLimits();

    m_speed = 1.0f;

    return true;
}
