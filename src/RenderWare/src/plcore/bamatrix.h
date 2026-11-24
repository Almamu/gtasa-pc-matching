#pragma once

#include <rwcore.h>

typedef struct rwMatrixGlobals rwMatrixGlobals;

struct rwMatrixGlobals
{
    RwFreeList *matrixFreeList;
    RwInt32 matrixOptimizations;
    rwMatrixMultFn multMatrix;
    RwMatrixTolerance tolerance;
};

/* functions (defined in bamatrix.c) that other files use, not in the SDK's headers */
RwBool _rwMatrixSetMultFn(rwMatrixMultFn multMat);
