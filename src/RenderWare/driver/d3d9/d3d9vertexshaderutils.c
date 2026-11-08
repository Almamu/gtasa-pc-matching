#include "d3d9device.h"
#include <rpworld.h>

#include <string.h>

/* D3DX's matrix functions, from the DirectX 9.0b SDK in deps, as d3d9device.h reaches d3d9.h */
#include "../../../../deps/dx90bsdk/sdk/Include/d3dx9math.h"

/* The matrices the D3D9 vertex shaders are given (the SDK's world/pipe/p2/d3d9/d3d9vertexshaderutils.c, rpworld.lib's
   d3d9vertexshaderutils.obj, which has the game's bytes). Android's driver is OpenGL, so only RenderWare's names carry
   over: function and global names are the SDK object's symbols, and the bodies come from the asm.

   Each matrix that RenderWare computes here is kept as a D3DXMATRIXA16, so 16-byte aligned: cl gives every function
   that writes one, or keeps its address, an ebp frame, as the original has */

/* the device's view and projection matrices, and their product once it's been worked out (d3d9device.c) */
extern D3DMATRIX _RwD3D9D3D9ViewTransform;
extern D3DMATRIX _RwD3D9D3D9ProjTransform;
extern const D3DMATRIX *_RwD3D9ActiveViewProjTransform;

/* The identity, with RenderWare's flags in _14 and 1.0f in _44 */
static const RwMatrix D3D9IdentityMatrix = {
    {1.0f, 0.0f, 0.0f}, rwMATRIXTYPEORTHONORMAL | rwMATRIXINTERNALIDENTITY,
    {0.0f, 1.0f, 0.0f}, 0,
    {0.0f, 0.0f, 1.0f}, 0,
    {0.0f, 0.0f, 0.0f}, 0x3f800000};

/* Declared, not defined, as a defined C global written at several offsets fails the build's data check, and a defined
   C global would be allocated a second time. All four start as the identity, in .data */
extern D3DXMATRIXA16 D3D9Transform; /* the active world matrix as a D3D one */
extern D3DXMATRIXA16 D3D9InverseTransform;
extern D3DXMATRIXA16 D3D9InverseNormalizedTransform;
extern D3DXMATRIXA16 D3D9NormalizedTransform;

/* zero at start, in .bss */
extern D3DXMATRIXA16 D3D9ViewProjTransform;

/* The active world matrix (NULL for the identity), and its inverse, normalized inverse and normalized forms, each NULL
   until it's needed */
static const RwMatrix *D3D9ActiveTransform = NULL;
static const void *D3D9ActiveInverseTransform = NULL;
static const void *D3D9ActiveInverseNormalizedTransform = NULL;
static const void *D3D9ActiveNormalizedTransform = NULL;

/* Gives a D3D matrix kept in an RwMatrix the last column D3D needs, over RenderWare's flags and padding */
#define D3D9MATRIXSETLASTCOLUMN(matrix)                                                                                \
    (matrix)._14 = 0.0f;                                                                                               \
    (matrix)._24 = 0.0f;                                                                                               \
    (matrix)._34 = 0.0f;                                                                                               \
    (matrix)._44 = 1.0f

/* The same for a transposed one */
#define D3D9MATRIXSETLASTROW(matrix)                                                                                   \
    (matrix)._41 = 0.0f;                                                                                               \
    (matrix)._42 = 0.0f;                                                                                               \
    (matrix)._43 = 0.0f;                                                                                               \
    (matrix)._44 = 1.0f

#define D3D9MATRIXISIDENTITY(matrix)                                                                                   \
    ((rwMatrixGetFlags(matrix) & rwMATRIXINTERNALIDENTITY) == rwMATRIXINTERNALIDENTITY)

#define D3D9MATRIXISORTHONORMAL(matrix) ((rwMatrixGetFlags(matrix) & rwMATRIXTYPEMASK) == rwMATRIXTYPEORTHONORMAL)

/* FAKEMATCH (#457): static in the SDK's object, which still passes its arguments on the stack; cl gives a static that's
   only called a register convention of its own */
void D3D9MatrixInvertOrthoNormalized(RwMatrix *dst, const RwMatrix *src);

void
_rwD3D9VSSetActiveWorldMatrix(const RwMatrix *worldMatrix)
{
    D3D9ActiveTransform = worldMatrix;

    if (worldMatrix != NULL)
    {
        D3D9Transform._11 = worldMatrix->right.x;
        D3D9Transform._12 = worldMatrix->right.y;
        D3D9Transform._13 = worldMatrix->right.z;

        D3D9Transform._21 = worldMatrix->up.x;
        D3D9Transform._22 = worldMatrix->up.y;
        D3D9Transform._23 = worldMatrix->up.z;

        D3D9Transform._31 = worldMatrix->at.x;
        D3D9Transform._32 = worldMatrix->at.y;
        D3D9Transform._33 = worldMatrix->at.z;

        D3D9Transform._41 = worldMatrix->pos.x;
        D3D9Transform._42 = worldMatrix->pos.y;
        D3D9Transform._43 = worldMatrix->pos.z;
    }

    D3D9ActiveInverseTransform = NULL;
    D3D9ActiveInverseNormalizedTransform = NULL;
    D3D9ActiveNormalizedTransform = NULL;
}

void
_rwD3D9VSGetComposedTransformMatrix(void *transformMatrix)
{
    if (_RwD3D9ActiveViewProjTransform == NULL)
    {
        D3DXMatrixMultiply(&D3D9ViewProjTransform, &_RwD3D9D3D9ViewTransform, &_RwD3D9D3D9ProjTransform);

        _RwD3D9ActiveViewProjTransform = &D3D9ViewProjTransform;
    }

    if (D3D9ActiveTransform != NULL)
    {
        D3DXMatrixMultiplyTranspose(transformMatrix, &D3D9Transform, _RwD3D9ActiveViewProjTransform);
    }
    else
    {
        D3DXMatrixTranspose(transformMatrix, _RwD3D9ActiveViewProjTransform);
    }
}

void
_rwD3D9VSGetWorldViewTransposedMatrix(void *worldViewMatrix)
{
    if (D3D9ActiveTransform != NULL)
    {
        D3DXMatrixMultiplyTranspose(worldViewMatrix, &D3D9Transform, &_RwD3D9D3D9ViewTransform);
    }
    else
    {
        D3DXMatrixTranspose(worldViewMatrix, &_RwD3D9D3D9ViewTransform);
    }
}

void
_rwD3D9VSGetWorldViewMatrix(void *worldViewMatrix)
{
    if (D3D9ActiveTransform != NULL)
    {
        RwMatrixMultiply(worldViewMatrix, D3D9ActiveTransform, (const RwMatrix *)&_RwD3D9D3D9ViewTransform);

        D3D9MATRIXSETLASTCOLUMN(*(D3DMATRIX *)worldViewMatrix);
    }
    else
    {
        memcpy(worldViewMatrix, &_RwD3D9D3D9ViewTransform, sizeof(D3DMATRIX));
    }
}

#ifdef NONMATCHING
/* The 9044 compiler: the original tests rwMATRIXINTERNALIDENTITY with and/cmp on a copy of the
   flags, where cl always folds a one-bit test into `test`; it also keeps the flags in esi for the orthonormal test and
   stores D3D9ActiveInverseTransform in each branch, so the registers and the blocks after the test differ */
void
_rwD3D9VSGetInverseWorldMatrix(void *inverseWorldMatrix)
{
    if (D3D9ActiveInverseTransform == NULL)
    {
        if (D3D9ActiveTransform != NULL && !D3D9MATRIXISIDENTITY(D3D9ActiveTransform))
        {
            if (D3D9MATRIXISORTHONORMAL(D3D9ActiveTransform))
            {
                D3D9MatrixInvertOrthoNormalized((RwMatrix *)&D3D9InverseTransform, D3D9ActiveTransform);

                D3D9ActiveInverseNormalizedTransform = &D3D9InverseTransform;
            }
            else
            {
                RwMatrixInvert((RwMatrix *)&D3D9InverseTransform, D3D9ActiveTransform);

                D3D9MATRIXSETLASTCOLUMN(D3D9InverseTransform);
            }

            D3D9ActiveInverseTransform = &D3D9InverseTransform;
        }
        else
        {
            D3D9ActiveInverseNormalizedTransform = &D3D9IdentityMatrix;
            D3D9ActiveInverseTransform = &D3D9IdentityMatrix;
        }
    }

    memcpy(inverseWorldMatrix, D3D9ActiveInverseTransform, sizeof(D3DMATRIX));
}
#endif

void
_rwD3D9VSGetWorldMultiplyMatrix(RwMatrix *worldMultiplyMatrix, const RwMatrix *matrix)
{
    if (D3D9ActiveTransform != NULL)
    {
        RwMatrixMultiply(worldMultiplyMatrix, D3D9ActiveTransform, matrix);
    }
    else
    {
        memcpy(worldMultiplyMatrix, matrix, sizeof(RwMatrix));
    }
}

#ifdef NONMATCHING
/* The 9044 compiler: the original tests rwMATRIXINTERNALIDENTITY with and/cmp on a copy of the
   flags, where cl always folds a one-bit test into `test`; the registers of the multiply's arguments differ after it */
void
_rwD3D9VSGetWorldMultiplyTransposeMatrix(void *worldMultiplyMatrix, const RwMatrix *matrix)
{
    if (D3D9ActiveTransform != NULL && !D3D9MATRIXISIDENTITY(D3D9ActiveTransform))
    {
        RwMatrix tmpMatrix;

        RwMatrixMultiply(&tmpMatrix, D3D9ActiveTransform, matrix);

        D3DXMatrixTranspose(worldMultiplyMatrix, (const D3DXMATRIX *)&tmpMatrix);
    }
    else
    {
        D3DXMatrixTranspose(worldMultiplyMatrix, (const D3DXMATRIX *)matrix);
    }

    D3D9MATRIXSETLASTROW(*(D3DMATRIX *)worldMultiplyMatrix);
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler: the original tests rwMATRIXINTERNALIDENTITY with and/cmp on a copy of the
   flags, where cl always folds a one-bit test into `test`; it also pushes the transpose's arguments in each branch and stores
   the last column from _44 down to _14 after them */
void
_rwD3D9VSGetWorldViewMultiplyTransposeMatrix(void *worldViewMultiplyMatrix, const RwMatrix *matrix)
{
    D3DXMATRIXA16 worldViewMatrix;
    D3DXMATRIXA16 tmpMatrix;

    if (D3D9ActiveTransform != NULL && !D3D9MATRIXISIDENTITY(D3D9ActiveTransform))
    {
        RwMatrixMultiply((RwMatrix *)&worldViewMatrix, D3D9ActiveTransform,
                         (const RwMatrix *)&_RwD3D9D3D9ViewTransform);

        RwMatrixMultiply((RwMatrix *)&tmpMatrix, matrix, (const RwMatrix *)&worldViewMatrix);
    }
    else
    {
        RwMatrixMultiply((RwMatrix *)&tmpMatrix, matrix, (const RwMatrix *)&_RwD3D9D3D9ViewTransform);
    }

    D3D9MATRIXSETLASTCOLUMN(tmpMatrix);

    D3DXMatrixTranspose(worldViewMultiplyMatrix, &tmpMatrix);
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler: the original tests rwMATRIXINTERNALIDENTITY with and/cmp on a copy of the
   flags, where cl always folds a one-bit test into `test`; the blocks and registers after it differ */
void
_rwD3D9VSGetWorldNormalizedMultiplyTransposeMatrix(void *worldMultiplyMatrix, const RwMatrix *matrix)
{
    if (D3D9ActiveTransform != NULL && !D3D9MATRIXISIDENTITY(D3D9ActiveTransform))
    {
        RwMatrix tmpMatrix;

        if (D3D9MATRIXISORTHONORMAL(D3D9ActiveTransform))
        {
            RwMatrixMultiply(&tmpMatrix, D3D9ActiveTransform, matrix);
        }
        else
        {
            if (D3D9ActiveNormalizedTransform == NULL)
            {
                RwMatrixOrthoNormalize((RwMatrix *)&D3D9NormalizedTransform, D3D9ActiveTransform);

                D3D9MATRIXSETLASTCOLUMN(D3D9NormalizedTransform);

                D3D9ActiveNormalizedTransform = &D3D9NormalizedTransform;
            }

            RwMatrixMultiply(&tmpMatrix, D3D9ActiveNormalizedTransform, matrix);
        }

        D3DXMatrixTranspose(worldMultiplyMatrix, (const D3DXMATRIX *)&tmpMatrix);
    }
    else
    {
        D3DXMatrixTranspose(worldMultiplyMatrix, (const D3DXMATRIX *)matrix);
    }

    D3D9MATRIXSETLASTROW(*(D3DMATRIX *)worldMultiplyMatrix);
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler: the original tests rwMATRIXINTERNALIDENTITY with and/cmp on a copy of the
   flags, where cl always folds a one-bit test into `test`; it also pushes the transpose's arguments in each branch and
   stores the last column from _44 down to _14 after them */
void
_rwD3D9VSGetWorldNormalizedViewMultiplyTransposeMatrix(void *worldViewMultiplyMatrix, const RwMatrix *matrix)
{
    D3DXMATRIXA16 worldViewMatrix;
    D3DXMATRIXA16 tmpMatrix;

    if (D3D9ActiveTransform != NULL && !D3D9MATRIXISIDENTITY(D3D9ActiveTransform))
    {
        if (D3D9MATRIXISORTHONORMAL(D3D9ActiveTransform))
        {
            RwMatrixMultiply((RwMatrix *)&worldViewMatrix, D3D9ActiveTransform,
                             (const RwMatrix *)&_RwD3D9D3D9ViewTransform);
        }
        else
        {
            if (D3D9ActiveNormalizedTransform == NULL)
            {
                RwMatrixOrthoNormalize((RwMatrix *)&D3D9NormalizedTransform, D3D9ActiveTransform);

                D3D9MATRIXSETLASTCOLUMN(D3D9NormalizedTransform);

                D3D9ActiveNormalizedTransform = &D3D9NormalizedTransform;
            }

            RwMatrixMultiply((RwMatrix *)&worldViewMatrix, D3D9ActiveNormalizedTransform,
                             (const RwMatrix *)&_RwD3D9D3D9ViewTransform);
        }

        RwMatrixMultiply((RwMatrix *)&tmpMatrix, matrix, (const RwMatrix *)&worldViewMatrix);
    }
    else
    {
        RwMatrixMultiply((RwMatrix *)&tmpMatrix, matrix, (const RwMatrix *)&_RwD3D9D3D9ViewTransform);
    }

    D3D9MATRIXSETLASTCOLUMN(tmpMatrix);

    D3DXMatrixTranspose(worldViewMultiplyMatrix, &tmpMatrix);
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler: the original tests rwMATRIXINTERNALIDENTITY with and/cmp on a copy of the
   flags, where cl always folds a one-bit test into `test`; it also keeps the flags in eax and 0 in edx, so the registers differ */
void
_rwD3D9VSGetWorldNormalizedTransposeMatrix(void *worldMatrix)
{
    if (D3D9ActiveTransform != NULL && !D3D9MATRIXISIDENTITY(D3D9ActiveTransform))
    {
        if (D3D9MATRIXISORTHONORMAL(D3D9ActiveTransform))
        {
            D3DXMatrixTranspose(worldMatrix, &D3D9Transform);
        }
        else
        {
            if (D3D9ActiveNormalizedTransform == NULL)
            {
                RwMatrixOrthoNormalize((RwMatrix *)&D3D9NormalizedTransform, D3D9ActiveTransform);

                D3D9MATRIXSETLASTCOLUMN(D3D9NormalizedTransform);

                D3D9ActiveNormalizedTransform = &D3D9NormalizedTransform;
            }

            D3DXMatrixTranspose(worldMatrix, D3D9ActiveNormalizedTransform);
        }
    }
    else
    {
        memcpy(worldMatrix, &D3D9IdentityMatrix, sizeof(D3DMATRIX));

        D3D9MATRIXSETLASTCOLUMN(*(D3DMATRIX *)worldMatrix);
    }
}
#endif

void
_rwD3D9VSGetProjectionTransposedMatrix(void *projectionMatrix)
{
    D3DXMatrixTranspose(projectionMatrix, &_RwD3D9D3D9ProjTransform);
}

#ifdef NONMATCHING
/* The 9044 compiler: the original tests rwMATRIXINTERNALIDENTITY with and/cmp on a copy of the
   flags, where cl always folds a one-bit test into `test`; it also gives each way through its own call to D3DXVec3TransformNormal
   and its own epilogue, where cl merges them */
void
_rwD3D9VSGetNormalInLocalSpace(const RwV3d *normalWorldSpace, RwV3d *normalLocalSpace)
{
    if (D3D9ActiveInverseNormalizedTransform == NULL)
    {
        if (D3D9ActiveTransform != NULL && !D3D9MATRIXISIDENTITY(D3D9ActiveTransform))
        {
            if (D3D9MATRIXISORTHONORMAL(D3D9ActiveTransform))
            {
                if (D3D9ActiveInverseTransform == NULL)
                {
                    D3D9MatrixInvertOrthoNormalized((RwMatrix *)&D3D9InverseTransform, D3D9ActiveTransform);

                    D3D9ActiveInverseTransform = &D3D9InverseTransform;
                }

                D3D9ActiveInverseNormalizedTransform = D3D9ActiveInverseTransform;
            }
            else
            {
                if (D3D9ActiveInverseTransform == NULL)
                {
                    RwMatrixInvert((RwMatrix *)&D3D9InverseTransform, D3D9ActiveTransform);

                    D3D9MATRIXSETLASTCOLUMN(D3D9InverseTransform);

                    D3D9ActiveInverseTransform = &D3D9InverseTransform;
                }

                RwMatrixOrthoNormalize((RwMatrix *)&D3D9InverseNormalizedTransform, D3D9ActiveInverseTransform);

                D3D9MATRIXSETLASTCOLUMN(D3D9InverseNormalizedTransform);

                D3D9ActiveInverseNormalizedTransform = &D3D9InverseNormalizedTransform;
            }
        }
        else
        {
            D3D9ActiveInverseTransform = &D3D9IdentityMatrix;
            D3D9ActiveInverseNormalizedTransform = &D3D9IdentityMatrix;
        }
    }

    if (D3D9ActiveInverseNormalizedTransform != &D3D9IdentityMatrix)
    {
        D3DXVec3TransformNormal((D3DXVECTOR3 *)normalLocalSpace, (const D3DXVECTOR3 *)normalWorldSpace,
                                D3D9ActiveInverseNormalizedTransform);
    }
    else
    {
        *normalLocalSpace = *normalWorldSpace;
    }
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler: the original tests rwMATRIXINTERNALIDENTITY with and/cmp on a copy of the
   flags, where cl always folds a one-bit test into `test`; it also keeps the flags in esi and gives each way through its own call
   to D3DXVec3TransformCoord and its own epilogue, where cl merges them */
void
_rwD3D9VSGetPointInLocalSpace(const RwV3d *pointWorldSpace, RwV3d *pointLocalSpace)
{
    if (D3D9ActiveInverseTransform == NULL)
    {
        if (D3D9ActiveTransform != NULL && !D3D9MATRIXISIDENTITY(D3D9ActiveTransform))
        {
            if (D3D9MATRIXISORTHONORMAL(D3D9ActiveTransform))
            {
                D3D9MatrixInvertOrthoNormalized((RwMatrix *)&D3D9InverseTransform, D3D9ActiveTransform);
            }
            else
            {
                RwMatrixInvert((RwMatrix *)&D3D9InverseTransform, D3D9ActiveTransform);

                D3D9MATRIXSETLASTCOLUMN(D3D9InverseTransform);
            }

            D3D9ActiveInverseTransform = &D3D9InverseTransform;
        }
        else
        {
            D3D9ActiveInverseTransform = &D3D9IdentityMatrix;
        }
    }

    if (D3D9ActiveInverseTransform != &D3D9IdentityMatrix)
    {
        D3DXVec3TransformCoord((D3DXVECTOR3 *)pointLocalSpace, (const D3DXVECTOR3 *)pointWorldSpace,
                               D3D9ActiveInverseTransform);
    }
    else
    {
        *pointLocalSpace = *pointWorldSpace;
    }
}
#endif

void
_rwD3D9VSGetRadiusInLocalSpace(RwReal radiusWorldSpace, RwReal *radiusLocalSpace)
{
    if (D3D9ActiveTransform != NULL && !D3D9MATRIXISORTHONORMAL(D3D9ActiveTransform))
    {
        RwV3d vector;
        RwReal length, recip;

        if (D3D9ActiveInverseTransform == NULL)
        {
            RwMatrixInvert((RwMatrix *)&D3D9InverseTransform, D3D9ActiveTransform);

            D3D9MATRIXSETLASTCOLUMN(D3D9InverseTransform);

            D3D9ActiveInverseTransform = &D3D9InverseTransform;
        }

        /* 1/sqrt(3) each, a unit vector */
        vector.x = 0.577350259f;
        vector.y = 0.577350259f;
        vector.z = 0.577350259f;

        D3DXVec3TransformNormal((D3DXVECTOR3 *)&vector, (const D3DXVECTOR3 *)&vector, D3D9ActiveInverseTransform);

        length = RwV3dDotProduct(&vector, &vector);

        rwInvSqrt(&recip, length);

        *radiusLocalSpace = radiusWorldSpace * recip;
    }
    else
    {
        *radiusLocalSpace = radiusWorldSpace;
    }
}

void
D3D9MatrixInvertOrthoNormalized(RwMatrix *dst, const RwMatrix *src)
{
    dst->pos.x = -RwV3dDotProduct(&src->pos, &src->right);
    dst->right.x = src->right.x;
    dst->up.x = src->right.y;
    dst->at.x = src->right.z;

    dst->pos.y = -RwV3dDotProduct(&src->pos, &src->up);
    dst->right.y = src->up.x;
    dst->up.y = src->up.y;
    dst->at.y = src->up.z;

    dst->pos.z = -RwV3dDotProduct(&src->pos, &src->at);
    dst->right.z = src->at.x;
    dst->up.z = src->at.y;
    dst->at.z = src->at.z;
}
