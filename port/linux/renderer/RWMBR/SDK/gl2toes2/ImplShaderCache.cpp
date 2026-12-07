#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <string>
#include <vector>

#include "../../../Code/Core/fileMgr.h"
#include "../../../../platform/platform.h"
#include "ImplShaderDefaults.h"

// rq/RQBackend.cpp's (rq/RQBackend.h's headers clash with the game's, whose flags this unit has)
bool RQBackendWantsMetalWindow();

void InternalRegisterShader(unsigned int flags);

#define MAX_REGISTERED_SHADERS 1200  // name ours, not the original's (unconfirmed)

unsigned int regShaders[MAX_REGISTERED_SHADERS];
bool dirtyCache;
int curNumShaders;

void InitShaderCache()
{
    u_native shaderFile = CFileMgr::OpenFile("scache.txt", "r");
    if (shaderFile)
    {
        char buffer[256];
        while (CFileMgr::ReadLine(shaderFile, buffer, 256))
        {
            unsigned int flag = 0;
            sscanf(buffer, "%x", &flag);
            InternalRegisterShader(flag);
        }
        CFileMgr::CloseFile(shaderFile);
        dirtyCache = false;
    }
}

void InternalRegisterShader(unsigned int flags)
{
    for (unsigned int i = 0; i < MAX_REGISTERED_SHADERS; i++)
    {
        if (regShaders[i] == flags)
            return;
        if (regShaders[i] == 0)
        {
            regShaders[i] = flags;
            dirtyCache = true;
            curNumShaders++;
            return;
        }
    }
}

// PC: the port's own list of the shader flag sets built (#4427, pipeA), which Android kept in scache.txt (its
// UpdateShaderCache wrote it, ProcessShaderCache built its sets at the start). A set is built the first time a draw
// asks for it, and on a cold start that's in play: GL's compile and link, Vulkan's SPIR-V and pipelines, frames of
// 23-100 ms on radeonsi and RADV where a kind of scene is first met. So every set built is kept in the port's cache
// folder (PortCacheDirectory()'s shader-flags.txt, never the data folder), and as the renderer opens
// (emu_ShaderListPrebuild, glue/rwmbr_os.cpp's PortRendererOpen) the sets of that list and the compiled-in ones
// (ImplShaderDefaults.h, those a play-through met) are built before the game asks for them. The sets are the builder's
// flags, so the list holds whatever the shaders' sources become; a set no longer built is only a shader made early.
namespace {

const char kListHeader[] = "gtasa-pc shader flags 1";
bool listLoaded;
std::vector<unsigned int> listFlags;  // sorted: the compiled-in sets and the file's
std::string listPath;

bool ListEnabled()
{
    // $GTASA_PORT_SHADER_PREBUILD=0: neither the list nor the build at the start (a set is built where it's met). The
    // Metal backend compiles every set in the background itself (rq/metal/RQMTLShader.mm, #5171): no list
    const char *setting = getenv("GTASA_PORT_SHADER_PREBUILD");
    return (!setting || atoi(setting) != 0) && !RQBackendWantsMetalWindow();
}

void LoadList()
{
    if (listLoaded)
        return;
    listLoaded = true;
    if (!ListEnabled())
        return;
    for (unsigned int i = 0; i < sizeof(kDefaultShaderFlags) / sizeof(kDefaultShaderFlags[0]); i++)
        listFlags.push_back(kDefaultShaderFlags[i]);
    listPath = std::string(PortCacheDirectory()) + "/shader-flags.txt";
    FILE *file = fopen(listPath.c_str(), "r");
    bool current = false;
    if (file)
    {
        char line[64];
        // a list of another format is written again from the start
        current = fgets(line, sizeof(line), file) && strncmp(line, kListHeader, strlen(kListHeader)) == 0;
        while (current && fgets(line, sizeof(line), file))
        {
            unsigned int flags;
            if (sscanf(line, "%x", &flags) == 1)
                listFlags.push_back(flags);
        }
        fclose(file);
    }
    std::sort(listFlags.begin(), listFlags.end());
    listFlags.erase(std::unique(listFlags.begin(), listFlags.end()), listFlags.end());
    if (!current)
    {
        file = fopen(listPath.c_str(), "w");
        if (file)
        {
            fprintf(file, "%s\n", kListHeader);
            fclose(file);
        }
    }
}

}  // namespace

// Android's was empty here; PC: a set not in the list yet is added to it, and to the file (a line appended)
void RegisterShader(unsigned int flags)
{
    LoadList();
    if (listPath.empty())
        return;
    std::vector<unsigned int>::iterator at = std::lower_bound(listFlags.begin(), listFlags.end(), flags);
    if (at != listFlags.end() && *at == flags)
        return;
    listFlags.insert(at, flags);
    FILE *file = fopen(listPath.c_str(), "a");
    if (file)
    {
        fprintf(file, "%08x\n", flags);
        fclose(file);
    }
}

// the sets to build at the start: the compiled-in ones and the file's (none with $GTASA_PORT_SHADER_PREBUILD=0)
const unsigned int *GetPrebuildShaders(unsigned int *count)
{
    LoadList();
    *count = (unsigned int)listFlags.size();
    return listFlags.empty() ? NULL : &listFlags[0];
}

unsigned int *GetRegisteredShaders()
{
    return regShaders;
}

int GetRegisteredShaderCount()
{
    return curNumShaders;
}

int ShaderSort(const void *A, const void *B)
{
    return *(const unsigned int *)A - *(const unsigned int *)B;
}

void UpdateShaderCache()
{
}
