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
