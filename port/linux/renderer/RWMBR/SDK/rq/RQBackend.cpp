// PC: the render queue's backend, chosen at start-up (RQBackend.h, #4685): the backends linked in, the selected one's
// table, and the dispatchers through which the common code calls it. Not Android's.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RQBackend.h"
#include "rq_backends.h"

// what the backends fill in their rqInit and the common code reads (were rq/es2/RQES2Misc.cpp's)
extern "C" bool RQCaps[RQC_MAXCAP];
bool RQCaps[RQC_MAXCAP];
int RQMaxBones;

RQBackend rqBackend;

// GTASA_RQ_BACKENDS: RQ_BACKEND(name, prefix) for each set linked in (port/linux/CMakeLists.txt)
#define RQ_BACKEND(name, prefix) extern "C" void prefix##RQBackendFill(RQBackend *table);
GTASA_RQ_BACKENDS
#undef RQ_BACKEND

namespace {

struct Linked
{
    const char *name;
    void (*fill)(RQBackend *table);
};

const Linked linked[] = {
#define RQ_BACKEND(name, prefix) {name, prefix##RQBackendFill},
    GTASA_RQ_BACKENDS
#undef RQ_BACKEND
};

const Linked *selected;

const Linked *Find(const char *name)
{
    for (unsigned i = 0; i < sizeof(linked) / sizeof(linked[0]); i++)
        if (strcmp(linked[i].name, name) == 0)
            return &linked[i];
    return NULL;
}

// the first linked if none was selected (a start that skipped the selection, the render check)
void Need()
{
    if (!selected)
        RQSelectBackend(linked[0].name);
}

}  // namespace

bool RQHasBackend(const char *name) { return Find(name) != NULL; }

bool RQSelectBackend(const char *name)
{
    const Linked *backend = Find(name);
    if (!backend)
        return false;
    if (backend == selected)
        return true;
    if (renderQueue)
        return false;  // the queue runs on the one it started with
    memset(&rqBackend, 0, sizeof(rqBackend));
    backend->fill(&rqBackend);
    selected = backend;
    if (getenv("GTASA_PORT_TRACE"))
        fprintf(stderr, "renderer: render queue backend %s (%s)\n", backend->name, rqBackend.description);
    return true;
}

bool RQBackendWantsVulkanWindow()
{
    Need();
    return rqBackend.vulkanWindow;
}

const char *RQSelectedBackend()
{
    Need();
    return selected->name;
}

#define RQBACKEND_ENTRY(field, ret, function, params, args) \
    ret function params \
    { \
        Need(); \
        return rqBackend.field args; \
    }
RQBACKEND_ENTRIES
#undef RQBACKEND_ENTRY
