#include "bacamera.h"

#include "pipe/p2/bapipe.h"
#include "plcore/baerr.h"

#define RWCAMERAGLOBAL(var) (RWPLUGINOFFSET(rwCameraGlobals, RwEngineInstance, cameraModule.globalsOffset)->var)

/* Only declared, as a C definition has the asm label's own name and the build would have two of it. Android has
 * cameraTKList = {sizeof(RwCamera), sizeof(RwCamera), 0, 0, NULL, NULL}; the asm has {0x184, 0x184, 0, 0, NULL, NULL}. */
extern RwPluginRegistry cameraTKList;

static RwInt32 _rwCameraFreeListBlockSize = 4;
static RwInt32 _rwCameraFreeListPreallocBlocks = 1;
static RwFreeList _rwCameraFreeList;

static RwModuleInfo cameraModule;

/* RenderWare's (macros, not in the SDK headers) */
#define RwFrameGetLTMMacro(_f) (&(_f)->ltm)
/* Android tests normal < 0.0f; PC takes the sign bit (sar 31, inc), so -0.0f is 0 here. Read as an RwInt32, VC6 uses
 * the value just stored to the normal where an RwSplitBits read loads it again */
#define rwFrustumPlaneSetClosest(p) \
    { \
        (p)->closestX = (RwUInt8)(1 + (*(const RwInt32 *)&(p)->plane.normal.x >> 31)); \
        (p)->closestY = (RwUInt8)(1 + (*(const RwInt32 *)&(p)->plane.normal.y >> 31)); \
        (p)->closestZ = (RwUInt8)(1 + (*(const RwInt32 *)&(p)->plane.normal.z >> 31)); \
    }

static RwCamera *CameraUpdateZShiftScale(RwCamera *camera);
/* Static, as in Android and the SDK's object. The drafts among them (CameraBuildPerspClipPlanes,
 * CameraBuildParallelViewMatrix) are compiled in the matching build too, though not linked, so VC6 emits
 * CameraBuildParallelClipPlanes, which only CameraSync calls, and RwCameraCreate reaches the asm's CameraSync through an
 * alias (#458) */
static void CameraBuildPerspClipPlanes(RwCamera *camera);
static void CameraBuildParallelClipPlanes(RwCamera *camera);
static RwCamera *CameraBuildParallelViewMatrix(RwCamera *camera);
static RwObjectHasFrame *CameraSync(RwObjectHasFrame *type);

static RwCamera *CameraUpdateZShiftScale(RwCamera *camera)
{
    RwReal zOutInf, zOutSup;
    RwReal zInInf, zInSup;

    zOutInf = RwIm2DGetNearScreenZ();
    zOutSup = RwIm2DGetFarScreenZ();

    /* FAKEMATCH (#459): Android has if (projectionType == rwPARALLEL) with both planes loaded in each arm; only a
     * switch gives the original's sub/je, and only an already loaded plane its fld/fdivr. Same under VC6 (#1832): Android's
     * if/else is 96 bytes off, its divisions in this switch 87; a switch loading both planes in each arm then taking the
     * reciprocals in place (zInSup = 1.0f / zInSup) matches too */
    zInSup = camera->farPlane;

    switch (camera->projectionType)
    {
        case rwPARALLEL:
            zInInf = camera->nearPlane;
            break;
        default:
            zInSup = 1.0f / zInSup;
            zInInf = camera->nearPlane;
            zInInf = 1.0f / zInInf;
            break;
    }

    {
        RwReal zScale, zShift;
        RwSplitBits zInWid;
        RwReal zOutWid;
        /* keep the depth range a little inside the device's near and far screen Z */
        const RwReal zDelta = (zOutSup - zOutInf) * 0.0001f;

        zOutSup -= zDelta;
        zOutInf += zDelta;

        zOutWid = zOutSup - zOutInf;

        zInWid.nReal = zInSup - zInInf;

        zScale = zOutWid / zInWid.nReal;
        zShift = 0.5f * ((zOutSup + zOutInf) - (zScale * (zInSup + zInInf)));

        camera->zScale = zScale;
        camera->zShift = zShift;
    }

    return camera;
}

/* A draft, compiled in the matching build too (see the declarations above) */
/* (rwnum, 2026-11-13) 9 lines off rwcore.lib's bacamera.obj. The corners' address temporaries are numbered in the order
   y, x, z (tv1564, tv1571, tv1581), so their spacing comes from the loop. Reordering the loop's statements (the far
   corner first, its add ahead of the near increment, &frustumCorners[i + 4] without farCorner, a nearCorner local)
   makes this VC6 stop with no object and no message, with or without the log; RwV3dAdd's arguments swapped changes
   nothing */
/* (rwop) 25 -> 11 bytes with the SDK's RwCameraGetNearClipPlane for the near plane in the loop: its bracket makes one
   more of VC6's temporaries, which renumbers the corners' address temporaries by one (VC6's commute log). Plane 0's
   products are of [tv<n>+0] reads, ranked by n mod 4: at.x/y/z are tv1409/1415/1421, corner 4's x/y/z tv1570/1563/1580
   (1571/1564/1581 with the getter). With the getter z is right; x needs corner.x's number at 0 mod 4 (or a tie with
   at.x first) where y needs corner.y's at 3 mod 4, so no uniform shift of the corners gives both, and the sum's x and y
   terms still come the wrong way round, as do plane 3's first two terms. The far plane's getter too, or any other
   count of extra brackets at those two sites (0 to 6), is worse (25 to 52). Each plane's RwV3dDotProduct with its
   arguments swapped (up to three at once), plane 0's written out flat or through plane 0's normal: no better */
/* (rw6a) Planes 0 and 1's statements in every order (normal, distance, closest flags) and the closest flags ahead of
   the distance in planes 2-5: none better than this order */
/* (rw3b) A per-site search over every RwV3dDotProduct here (all six term orders, three bracket shapes, operands
   swapped) leaves the 23 bytes unchanged: VC6 orders these terms itself */
/* 23 bytes off under VC6: the operands of three products in the dot products (plane 0's x and z terms, and one in plane
 * 4) are loaded the other way round, which no order of RwV3dDotProduct's arguments changes. The corners and planes
 * through locals (as CameraBuildParallelClipPlanes) and the far corner through farCorner give the original's size
 * (0x6a0, from 0x825) and its loop */
static void CameraBuildPerspClipPlanes(RwCamera *camera)
{
    RwMatrix *cameraLTM = RwFrameGetLTMMacro(RwCameraGetFrame(camera));
    RwInt32 i;
    RwV3d vRight, vUp;
    RwV3d vTmp, vCOP, vTmp2;
    RwReal recip;
    RwV3d *frustumCorners = camera->frustumCorners;
    RwFrustumPlane *frustumPlanes = camera->frustumPlanes;

    RwV3dScale(&vCOP, &cameraLTM->right, -camera->viewOffset.x);
    RwV3dIncrementScaled(&vCOP, &cameraLTM->up, camera->viewOffset.y);

    RwV3dScale(&vRight, &cameraLTM->right, camera->viewWindow.x);
    RwV3dAdd(&vTmp, &cameraLTM->at, &vRight);
    RwV3dScale(&vUp, &cameraLTM->up, camera->viewWindow.y);
    RwV3dAdd(&vTmp, &vTmp, &vUp);

    RwV3dScale(&vRight, &vRight, 2.0f);
    RwV3dScale(&vUp, &vUp, 2.0f);

    frustumCorners[0] = vTmp;
    RwV3dSub(&vTmp, &vTmp, &vRight);
    frustumCorners[1] = vTmp;
    RwV3dSub(&vTmp, &vTmp, &vUp);
    frustumCorners[2] = vTmp;
    RwV3dAdd(&vTmp, &vTmp, &vRight);
    frustumCorners[3] = vTmp;

    for (i = 0; i < 4; i++)
    {
        RwV3d *farCorner = &frustumCorners[i + 4];

        RwV3dSub(&vTmp, &frustumCorners[i], &vCOP);
        RwV3dAdd(&frustumCorners[i], &vCOP, &cameraLTM->pos);
        RwV3dIncrementScaled(&frustumCorners[i], &vTmp, RwCameraGetNearClipPlane(camera));
        RwV3dAdd(farCorner, &vCOP, &cameraLTM->pos);
        RwV3dIncrementScaled(farCorner, &vTmp, camera->farPlane);
    }

    frustumPlanes[0].plane.normal = cameraLTM->at;
    frustumPlanes[0].plane.distance = RwV3dDotProduct(&frustumCorners[4], &cameraLTM->at);
    rwFrustumPlaneSetClosest(&frustumPlanes[0]);

    RwV3dNegate(&frustumPlanes[1].plane.normal, &frustumPlanes[0].plane.normal);
    frustumPlanes[1].plane.distance =
        RwV3dDotProduct(&frustumCorners[0], &frustumPlanes[1].plane.normal);
    rwFrustumPlaneSetClosest(&frustumPlanes[1]);

    RwV3dSub(&vTmp, &frustumCorners[1], &frustumCorners[5]);
    RwV3dSub(&vTmp2, &frustumCorners[6], &frustumCorners[5]);
    RwV3dCrossProduct(&frustumPlanes[2].plane.normal, &vTmp, &vTmp2);
    _rwV3dNormalizeMacro(recip, &frustumPlanes[2].plane.normal, &frustumPlanes[2].plane.normal);
    frustumPlanes[2].plane.distance =
        RwV3dDotProduct(&frustumPlanes[2].plane.normal, &frustumCorners[1]);
    rwFrustumPlaneSetClosest(&frustumPlanes[2]);

    RwV3dSub(&vTmp2, &frustumCorners[4], &frustumCorners[5]);
    RwV3dCrossProduct(&frustumPlanes[3].plane.normal, &vTmp2, &vTmp);
    _rwV3dNormalizeMacro(recip, &frustumPlanes[3].plane.normal, &frustumPlanes[3].plane.normal);
    frustumPlanes[3].plane.distance =
        RwV3dDotProduct(&frustumPlanes[3].plane.normal, &frustumCorners[1]);
    rwFrustumPlaneSetClosest(&frustumPlanes[3]);

    RwV3dSub(&vTmp, &frustumCorners[3], &frustumCorners[7]);
    RwV3dSub(&vTmp2, &frustumCorners[4], &frustumCorners[7]);
    RwV3dCrossProduct(&frustumPlanes[4].plane.normal, &vTmp, &vTmp2);
    _rwV3dNormalizeMacro(recip, &frustumPlanes[4].plane.normal, &frustumPlanes[4].plane.normal);
    frustumPlanes[4].plane.distance =
        RwV3dDotProduct(&frustumPlanes[4].plane.normal, &frustumCorners[3]);
    rwFrustumPlaneSetClosest(&frustumPlanes[4]);

    RwV3dSub(&vTmp2, &frustumCorners[6], &frustumCorners[7]);
    RwV3dCrossProduct(&frustumPlanes[5].plane.normal, &vTmp2, &vTmp);
    _rwV3dNormalizeMacro(recip, &frustumPlanes[5].plane.normal, &frustumPlanes[5].plane.normal);
    frustumPlanes[5].plane.distance =
        RwV3dDotProduct(&frustumPlanes[5].plane.normal, &frustumCorners[3]);
    rwFrustumPlaneSetClosest(&frustumPlanes[5]);
}

/* Not in the SDK's object, which has it inlined into CameraSync, as cl now does (early=101 at /d2inlS100).
 * FAKEMATCH (#2291): the two macros below, used here for RwV3dScale and RwV3dIncrementScaled, and pos.z's brackets.
 * With the SDK header's macros every x87 instruction of CameraSync but one product's operands is the original's, and
 * what's wrong is where the integer instructions go among them at the end (at's three copies, RwMatrixOptimize's
 * pushes, three fstp st(0)). That place is a count of scheduler nodes (regions of 81 from the block's start, a
 * temporary VC6 folds away counting as one: docs/symptoms/2026-11-13-1532-*), and the original has eight more than
 * the header's macros give; adding one to twelve with dummy statements, only eight gives its arrangement. A named
 * temporary for each product in both macros adds twelve, which is another arrangement, and the scale statements
 * without the outer brackets an SDK macro would give them take four off (measured together, not one by one). Other mixes reach eight too (a pointer temporary in RwV3dScale with the increment written
 * `(o)->x = (((o)->x) + ...)` and the positions' right-hand sides bracketed), so the form isn't shown, only the count.
 * pos.z's product of the x members loads pos.x first in the original: VC6 orders a product's operands by rank (its
 * commute log), and the bracket round pos.x and the one round at.y give that order with the count kept; written with
 * RwV3dDotProduct it loads at.x first.
 * VC6's scheduler log (rw7, docs/decompiling.md#vc6s-scheduler) shows the count: against the header's macros these
 * give the block 12 more nodes, all paren nodes, one per product between its fmul and its store or fadd (the header's
 * text gives a product one paren, the original two). One more bracket pair round each product in the header's text,
 * or ((RwReal)(...)), matches as well; in CameraBuildPerspClipPlanes the same texts are far off (#2291). */
#define RwV3dScale_7ee5a0(o, a, s) \
    MACRO_START \
    { \
        RwReal _x = (((a)->x) * ((s))); \
        RwReal _y = (((a)->y) * ((s))); \
        RwReal _z = (((a)->z) * ((s))); \
        (o)->x = _x; \
        (o)->y = _y; \
        (o)->z = _z; \
    } \
    MACRO_STOP
#define RwV3dIncrementScaled_7ee5a0(o, a, s) \
    MACRO_START \
    { \
        RwReal _x = (((a)->x) * ((s))); \
        RwReal _y = (((a)->y) * ((s))); \
        RwReal _z = (((a)->z) * ((s))); \
        (o)->x += _x; \
        (o)->y += _y; \
        (o)->z += _z; \
    } \
    MACRO_STOP

static RwCamera *CameraBuildPerspViewMatrix(RwCamera *camera)
{
    RwReal scale;
    RwV3d vVector;
    const RwMatrix *cameraLTM = RwFrameGetLTMMacro(RwCameraGetFrame(camera));
    RwMatrix *viewMatrix = &camera->viewMatrix;

    scale = (camera->recipViewWindow.x) * -0.5f;
    RwV3dScale_7ee5a0(&vVector, &cameraLTM->right, scale);
    scale = 0.5f - ((camera->viewOffset.x) * (scale));
    RwV3dIncrementScaled_7ee5a0(&vVector, &cameraLTM->at, scale);

    viewMatrix->right.x = vVector.x;
    viewMatrix->up.x = vVector.y;
    viewMatrix->at.x = vVector.z;
    viewMatrix->pos.x = 0.5f - (scale + RwV3dDotProduct(&vVector, &cameraLTM->pos));

    scale = (camera->recipViewWindow.y) * -0.5f;
    RwV3dScale_7ee5a0(&vVector, &cameraLTM->up, scale);
    scale = ((camera->viewOffset.y) * (scale)) + 0.5f;
    RwV3dIncrementScaled_7ee5a0(&vVector, &cameraLTM->at, scale);

    viewMatrix->right.y = vVector.x;
    viewMatrix->up.y = vVector.y;
    viewMatrix->at.y = vVector.z;
    viewMatrix->pos.y = 0.5f - (scale + RwV3dDotProduct(&vVector, &cameraLTM->pos));

    viewMatrix->right.z = cameraLTM->at.x;
    viewMatrix->up.z = cameraLTM->at.y;
    viewMatrix->at.z = cameraLTM->at.z;
    viewMatrix->pos.z = -((cameraLTM->pos.x) * cameraLTM->at.x + cameraLTM->pos.y * (cameraLTM->at.y) +
                          cameraLTM->pos.z * cameraLTM->at.z);

    RwMatrixOptimize(viewMatrix, NULL);

    return camera;
}


/* The corners after the transform and the planes are reached through locals, where Android writes camera->...: VC6
 * gives the original's code only with both (0x4eb and 0x47c bytes with one or the other) */
static void CameraBuildParallelClipPlanes(RwCamera *camera)
{
    RwReal farPlane, nearPlane;
    RwReal width, height;
    RwMatrix *cameraLTM;
    RwReal offsetx, offsety;
    RwReal offset;
    RwV3d vTmp, vTmp2;
    RwReal recip;
    RwV3d *frustumVerts = camera->frustumCorners;
    RwFrustumPlane *frustumPlanes = camera->frustumPlanes;

    cameraLTM = RwFrameGetLTMMacro(RwCameraGetFrame(camera));

    width = camera->viewWindow.x;
    height = camera->viewWindow.y;

    nearPlane = camera->nearPlane;
    farPlane = camera->farPlane;

    offsetx = -camera->viewOffset.x;
    offsety = camera->viewOffset.y;

    frustumVerts[0].z = frustumVerts[1].z = frustumVerts[2].z = frustumVerts[3].z = nearPlane;
    frustumVerts[4].z = frustumVerts[5].z = frustumVerts[6].z = frustumVerts[7].z = farPlane;

    /* the view offset shears the box: none at the camera's plane (z = 1), more the further a plane is from it */
    offset = offsetx * (1.0f - nearPlane);
    frustumVerts[0].x = frustumVerts[3].x = width + offset;
    frustumVerts[1].x = frustumVerts[2].x = offset - width;

    offset = offsetx * (1.0f - farPlane);
    frustumVerts[4].x = frustumVerts[7].x = width + offset;
    frustumVerts[5].x = frustumVerts[6].x = offset - width;

    offset = (1.0f - nearPlane) * offsety;
    frustumVerts[0].y = frustumVerts[1].y = height + offset;
    frustumVerts[2].y = frustumVerts[3].y = offset - height;

    offset = (1.0f - farPlane) * offsety;
    frustumVerts[4].y = frustumVerts[5].y = height + offset;
    frustumVerts[6].y = frustumVerts[7].y = offset - height;

    RwV3dTransformPoints(frustumVerts, frustumVerts, 8, cameraLTM);

    frustumPlanes[0].plane.normal = cameraLTM->at;
    frustumPlanes[0].plane.distance =
        RwV3dDotProduct(&frustumVerts[4], &frustumPlanes[0].plane.normal);
    rwFrustumPlaneSetClosest(&frustumPlanes[0]);

    RwV3dNegate(&frustumPlanes[1].plane.normal, &frustumPlanes[0].plane.normal);
    frustumPlanes[1].plane.distance =
        RwV3dDotProduct(&frustumVerts[0], &frustumPlanes[1].plane.normal);
    rwFrustumPlaneSetClosest(&frustumPlanes[1]);

    RwV3dSub(&vTmp, &frustumVerts[1], &frustumVerts[5]);
    RwV3dSub(&vTmp2, &frustumVerts[6], &frustumVerts[5]);
    RwV3dCrossProduct(&frustumPlanes[2].plane.normal, &vTmp, &vTmp2);
    _rwV3dNormalizeMacro(recip, &frustumPlanes[2].plane.normal, &frustumPlanes[2].plane.normal);
    frustumPlanes[2].plane.distance =
        RwV3dDotProduct(&frustumPlanes[2].plane.normal, &frustumVerts[1]);
    rwFrustumPlaneSetClosest(&frustumPlanes[2]);

    RwV3dSub(&vTmp2, &frustumVerts[4], &frustumVerts[5]);
    RwV3dCrossProduct(&frustumPlanes[3].plane.normal, &vTmp2, &vTmp);
    _rwV3dNormalizeMacro(recip, &frustumPlanes[3].plane.normal, &frustumPlanes[3].plane.normal);
    frustumPlanes[3].plane.distance =
        RwV3dDotProduct(&frustumPlanes[3].plane.normal, &frustumVerts[1]);
    rwFrustumPlaneSetClosest(&frustumPlanes[3]);

    RwV3dNegate(&frustumPlanes[4].plane.normal, &frustumPlanes[2].plane.normal);
    frustumPlanes[4].plane.distance =
        RwV3dDotProduct(&frustumPlanes[4].plane.normal, &frustumVerts[3]);
    rwFrustumPlaneSetClosest(&frustumPlanes[4]);

    RwV3dNegate(&frustumPlanes[5].plane.normal, &frustumPlanes[3].plane.normal);
    frustumPlanes[5].plane.distance =
        RwV3dDotProduct(&frustumPlanes[5].plane.normal, &frustumVerts[3]);
    rwFrustumPlaneSetClosest(&frustumPlanes[5]);
}

/* Drafts, compiled in the matching build too (see the declarations above) */
/* VC6 log (rwl2): x87 order, which VC6's log doesn't cover. The inliner agrees with the original (CameraSync calls it,
   size 595 against a budget of 400 there, as the original calls 7ef1f0) and it has no integer allocation to speak of.
   The 23 differing lines are the dot products' term and load order, the place of one fstp st(0) and the
   RwMatrixOptimize push 0, which the original issues before pos.z's dot product. With #2254's operand-order lines:
   in pos.z's sum the y product ranks 107.c0ca against the x product's 107.00ca (both bracketed products of VC6's own
   address temporaries, tv379/tv360 against tv386/tv353, whose hashes go by n mod 4), so VC6 adds y first where the
   original adds x first. */
/* (rw6a) The first scale as `scale = x; scale *= -0.5f;`, `-0.5f * x`, `x / -2.0f`, `-(x * 0.5f)` (adds an fchs)
   or passed straight to RwV3dScale (18): the -0.5f multiply stays ahead of the frame's loads */
/* (rw5a) Per-term operand order and brackets in the three dot products (1728 forms each, with RwV3dDotProductMacro):
 * the vVector dots don't react; only the at/pos dot's z term can be moved (19 -> 16 instructions with arbitrary
 * brackets, not kept). */
/* Draft, 33 bytes under VC6 (#1832) with redundant brackets round three members (from 222 without them; Android's
 * text): VC6 still multiplies the -0.5f a few instructions earlier, and works out the y term of both
 * RwV3dDotProduct(&vVector, &cameraLTM->pos) before the x term (and the at/pos dot's terms the other way round), where
 * the original takes x first. Swapping the dot product's operands, writing it out flat or bracketed, the sums' order,
 * the camera getters (RwCameraGetViewOffset) and other scale forms didn't move the dot products. */
/* (rwop) 33 -> 23 bytes, the first difference from +6c to +10c, with a second pair of brackets round viewOffset.x.
   VC6's commute log: the dot products' terms are products of [tv<n>+0] reads, ranked by n mod 4, and LTM->at's
   address temporaries (tv353/360/367 for x/y/z) are made at the first RwV3dIncrementScaled and pos's (tv386/379/396)
   at pos.x's dot. pos.x's dot needs pos.x's number above pos.y's (vVector.y's $8 beats vVector.x's $6 on a tie), and
   pos.z's dot then needs at's numbers moved by one as well: one more bracket pair ahead of the first
   RwV3dIncrementScaled does both. Pairs round recipViewWindow.x and viewOffset.x in every count from 0 to 3 each (and
   0 to 2 round viewOffset.y): only 1 + 2 or 2 + 1 there gives the original's operand order everywhere, and 0 + 3 moves
   the -0.5f multiply. Left: the original issues RwMatrixOptimize's push 0 and push ecx among pos.z's loads and one
   fstp st(0) a store earlier. pos.z computed ahead of right.z, up.z or at.z, &camera->viewMatrix, RwCameraGetViewMatrix
   or 0 for NULL in the call, pos.z's dot bracketed or its arguments swapped: no better */
static RwCamera *CameraBuildParallelViewMatrix(RwCamera *camera)
{
    RwReal scale;
    RwV3d vVector;
    const RwMatrix *cameraLTM = RwFrameGetLTMMacro(RwCameraGetFrame(camera));
    RwMatrix *viewMatrix = &camera->viewMatrix;

    scale = (camera->recipViewWindow.x) * -0.5f;
    RwV3dScale(&vVector, &cameraLTM->right, scale);
    scale = -(((camera->viewOffset.x)) * scale);
    RwV3dIncrementScaled(&vVector, &cameraLTM->at, scale);

    viewMatrix->right.x = vVector.x;
    viewMatrix->up.x = vVector.y;
    viewMatrix->at.x = vVector.z;
    viewMatrix->pos.x = 0.5f - (RwV3dDotProduct(&vVector, &cameraLTM->pos) + scale);

    scale = camera->recipViewWindow.y * -0.5f;
    RwV3dScale(&vVector, &cameraLTM->up, scale);
    scale = ((camera->viewOffset.y) * scale);
    RwV3dIncrementScaled(&vVector, &cameraLTM->at, scale);

    viewMatrix->right.y = vVector.x;
    viewMatrix->up.y = vVector.y;
    viewMatrix->at.y = vVector.z;
    viewMatrix->pos.y = 0.5f - (scale + RwV3dDotProduct(&vVector, &cameraLTM->pos));

    viewMatrix->right.z = cameraLTM->at.x;
    viewMatrix->up.z = cameraLTM->at.y;
    viewMatrix->at.z = cameraLTM->at.z;
    viewMatrix->pos.z = -RwV3dDotProduct(&cameraLTM->pos, &cameraLTM->at);

    RwMatrixOptimize(viewMatrix, NULL);

    return camera;
}

/* Matches with CameraBuildPerspViewMatrix as it is above (its comment has what that takes). */
static RwObjectHasFrame *CameraSync(RwObjectHasFrame *type)
{
    RwCamera *camera = (RwCamera *)type;

    if (camera->projectionType == rwPERSPECTIVE)
    {
        CameraBuildPerspViewMatrix(camera);
        CameraBuildPerspClipPlanes(camera);
    }
    else
    {
        CameraBuildParallelViewMatrix(camera);
        CameraBuildParallelClipPlanes(camera);
    }

    RwBBoxCalculate(&camera->frustumBoundBox, camera->frustumCorners, 8);

    return type;
}

static RwCamera *CameraEndUpdate(RwCamera *camera)
{
    RwStandardFunc CameraEndUpdateFunc;

    CameraEndUpdateFunc = RWSRCGLOBAL(stdFunc[rwSTANDARDCAMERAENDUPDATE]);

    if (CameraEndUpdateFunc(NULL, (void *)camera, 0))
    {
        RWSRCGLOBAL(curCamera) = NULL;

        return camera;
    }

    return NULL;
}

static RwCamera *CameraBeginUpdate(RwCamera *camera)
{
    RwStandardFunc CameraBeginUpdateFunc;

    RWSRCGLOBAL(curCamera) = camera;

    _rwFrameSyncDirty();

    CameraBeginUpdateFunc = RWSRCGLOBAL(stdFunc[rwSTANDARDCAMERABEGINUPDATE]);

    if (CameraBeginUpdateFunc(NULL, (void *)camera, 0))
    {
        _rwPipeInitForCamera(camera);

        return camera;
    }

    return NULL;
}

void *_rwCameraClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWCAMERAGLOBAL(cameraFreeList))
    {
        RwFreeListDestroy(RWCAMERAGLOBAL(cameraFreeList));
        RWCAMERAGLOBAL(cameraFreeList) = NULL;
    }

    cameraModule.numInstances--;

    return instance;
}

void RwCameraSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwCameraFreeListBlockSize = blockSize;
    _rwCameraFreeListPreallocBlocks = numBlocksToPrealloc;
}

void *_rwCameraOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    cameraModule.globalsOffset = offset;

    RWCAMERAGLOBAL(cameraFreeList) =
        RwFreeListCreateAndPreallocateSpace(cameraTKList.sizeOfStruct, _rwCameraFreeListBlockSize, sizeof(RwUInt32),
                                            _rwCameraFreeListPreallocBlocks, &_rwCameraFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_CAMERA);
    if (!RWCAMERAGLOBAL(cameraFreeList))
    {
        return NULL;
    }

    cameraModule.numInstances++;

    return instance;
}

RwCamera *RwCameraEndUpdate(RwCamera *camera)
{
    RwCamera *result;

    result = camera->endUpdate(camera);

    return result;
}

RwCamera *RwCameraBeginUpdate(RwCamera *camera)
{
    return camera->beginUpdate(camera);
}

RwCamera *RwCameraSetViewOffset(RwCamera *camera, const RwV2d *offset)
{
    RwFrame *frame;

    camera->viewOffset = *offset;

    frame = RwCameraGetFrame(camera);
    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return camera;
}

RwCamera *RwCameraSetNearClipPlane(RwCamera *camera, RwReal nearClip)
{
    RwFrame *frame;

    camera->nearPlane = nearClip;

    CameraUpdateZShiftScale(camera);

    frame = RwCameraGetFrame(camera);
    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return camera;
}

RwCamera *RwCameraSetFarClipPlane(RwCamera *camera, RwReal farClip)
{
    RwFrame *frame;

    camera->farPlane = farClip;

    CameraUpdateZShiftScale(camera);

    frame = RwCameraGetFrame(camera);
    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return camera;
}

RwFrustumTestResult RwCameraFrustumTestSphere(const RwCamera *camera, const RwSphere *sphere)
{
    const RwFrustumPlane *frustumPlane;
    RwInt32 numPlanes;
    RwFrustumTestResult result;

    result = rwSPHEREINSIDE;
    frustumPlane = camera->frustumPlanes;
    numPlanes = 6;

    while (numPlanes--)
    {
        RwReal nDot;

        nDot = RwV3dDotProduct(&sphere->center, &frustumPlane->plane.normal);
        nDot -= frustumPlane->plane.distance;

        if (nDot > sphere->radius)
        {
            return rwSPHEREOUTSIDE;
        }

        if (nDot > -sphere->radius)
        {
            result = rwSPHEREBOUNDARY;
        }

        frustumPlane++;
    }

    return result;
}

RwCamera *RwCameraClear(RwCamera *camera, RwRGBA *color, RwInt32 clearMode)
{
    RwStandardFunc CameraClearFunc;

    CameraClearFunc = RWSRCGLOBAL(stdFunc[rwSTANDARDCAMERACLEAR]);

    if (CameraClearFunc((void *)camera, (void *)color, clearMode))
    {
        return camera;
    }

    return NULL;
}

RwCamera *RwCameraShowRaster(RwCamera *camera, void *dev, RwUInt32 flags)
{
    if (RwRasterShowRaster(RwCameraGetRaster(camera), dev, flags))
    {
        return camera;
    }

    return NULL;
}

RwCamera *RwCameraSetProjection(RwCamera *camera, RwCameraProjection projection)
{
    /* the original tests the range (test, jle, cmp 2, jg), where Android has == rwPERSPECTIVE || == rwPARALLEL */
    if ((projection > rwNACAMERAPROJECTION) && (projection <= rwPARALLEL))
    {
        RwFrame *frame;

        camera->projectionType = projection;

        frame = RwCameraGetFrame(camera);
        if (frame)
        {
            RwFrameUpdateObjects(frame);
        }

        CameraUpdateZShiftScale(camera);

        return camera;
    }

    RWERRORCORE((E_RW_BADPARAM, "Invalid projection type specified"));
    return NULL;
}

RwCamera *RwCameraSetViewWindow(RwCamera *camera, const RwV2d *viewWindow)
{
    RwFrame *frame;

    /* PC has no Android's check for a zero view window here */
    camera->viewWindow = *viewWindow;
    camera->recipViewWindow.x = 1.0f / camera->viewWindow.x;
    camera->recipViewWindow.y = 1.0f / camera->viewWindow.y;

    frame = RwCameraGetFrame(camera);
    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return camera;
}

RwInt32 RwCameraRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                               RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlugin(&cameraTKList, size, pluginID, constructCB, destructCB, copyCB);

    return plug;
}

RwInt32 RwCameraGetPluginOffset(RwUInt32 pluginID)
{
    RwInt32 offset;

    offset = _rwPluginRegistryGetPluginOffset(&cameraTKList, pluginID);

    return offset;
}

RwBool RwCameraValidatePlugins(const RwCamera *camera)
{
    return TRUE;
}

RwBool RwCameraDestroy(RwCamera *camera)
{
    _rwPluginRegistryDeInitObject(&cameraTKList, camera);

    _rwObjectHasFrameReleaseFrame(camera);

    RwFreeListFree(RWCAMERAGLOBAL(cameraFreeList), camera);

    return TRUE;
}

RwCamera *RwCameraCreate(void)
{
    RwCamera *camera;

    camera = (RwCamera *)RwFreeListAlloc(RWCAMERAGLOBAL(cameraFreeList), rwMEMHINTDUR_EVENT | rwID_CAMERA);
    if (!camera)
    {
        return NULL;
    }

    rwObjectHasFrameInitialize(camera, rwCAMERA, 0, CameraSync);

    camera->beginUpdate = CameraBeginUpdate;
    camera->endUpdate = CameraEndUpdate;

    camera->viewWindow.x = camera->viewWindow.y = 1.0f;
    camera->recipViewWindow.x = camera->recipViewWindow.y = 1.0f;

    camera->viewOffset.x = camera->viewOffset.y = 0.0f;
    camera->nearPlane = 0.05f;
    camera->farPlane = 10.0f;
    camera->fogPlane = 5.0f;

    camera->frameBuffer = NULL;
    camera->zBuffer = NULL;

    camera->projectionType = rwPERSPECTIVE;
    CameraUpdateZShiftScale(camera);

    camera->viewMatrix.flags = 0;

    _rwPluginRegistryInitObject(&cameraTKList, camera);

    return camera;
}

RwCamera *RwCameraClone(RwCamera *camera)
{
    RwCamera *oldCamera = camera;
    RwCamera *newCamera;

    newCamera = RwCameraCreate();
    if (!newCamera)
    {
        return NULL;
    }

    RwCameraSetFrame(newCamera, RwCameraGetFrame(oldCamera));

    newCamera->beginUpdate = oldCamera->beginUpdate;
    newCamera->endUpdate = oldCamera->endUpdate;

    newCamera->viewWindow.x = oldCamera->viewWindow.x;
    newCamera->viewWindow.y = oldCamera->viewWindow.y;

    newCamera->recipViewWindow.x = oldCamera->recipViewWindow.x;
    newCamera->recipViewWindow.y = oldCamera->recipViewWindow.y;

    newCamera->viewOffset.x = oldCamera->viewOffset.x;
    newCamera->viewOffset.y = oldCamera->viewOffset.y;

    newCamera->nearPlane = oldCamera->nearPlane;
    newCamera->farPlane = oldCamera->farPlane;
    newCamera->fogPlane = oldCamera->fogPlane;

    newCamera->frameBuffer = oldCamera->frameBuffer;
    newCamera->zBuffer = oldCamera->zBuffer;

    newCamera->projectionType = oldCamera->projectionType;

    CameraUpdateZShiftScale(newCamera);

    _rwPluginRegistryCopyObject(&cameraTKList, newCamera, oldCamera);

    return newCamera;
}
