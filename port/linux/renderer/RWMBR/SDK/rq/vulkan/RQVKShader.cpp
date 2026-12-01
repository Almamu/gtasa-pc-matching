// PC: the Vulkan backend's shaders (#4687), rq/es2/RQES2Shader.cpp's commands. The sources are the ES2 builder's
// (RQES2ShaderBuilder.cpp, the same feature flags, and the post effects' fixed ones), GLSL ES 1.00, turned into
// Vulkan GLSL 4.50 here and compiled to SPIR-V with shaderc (glslang): the uniforms of both stages become one std140
// block (binding 0, which the draw pushes from the frame's ring), the samplers the texture units' bindings (Diffuse
// unit 0, EnvMap unit 1, as ES2Shader::InitializeAfterCompile sets them), the attributes the VAT_ locations
// (ES2Shader::Build's glBindAttribLocation), the varyings matched by name, and gl_Position's depth GL's -w..w mapped to
// Vulkan's 0..w. Each source is compiled once: shaders of the same flags share their modules and their pipelines.
#include <stdlib.h>
#include <string.h>

#include <map>
#include <string>
#include <unordered_map>

#include "RQVK.h"

VKShader *VKShader::activeShader;
float VKShader::colorAttribute[4] = {1.0f, 1.0f, 1.0f, 1.0f};
bool VKShader::colorAttributeDirty = true;

namespace {

// the uniform names of the constants (ES2Shader::InitializeAfterCompile's)
const char *const vectorNames[SCV_MAX] = {
    "AmbientLightColor", "DirLightDiffuseColor", "DirLightDirection", "DirBackLightDirection", "DirLight2DiffuseColor",
    "DirLight2Direction", "DirLight3DiffuseColor", "DirLight3Direction", "MaterialEmissive", "MaterialAmbient",
    "MaterialDiffuse", "EnvMapCoefficient", "CameraPosition", "FogDistances", "FogColor", "ContrastMult",
    "ContrastAdd", "DetailTiling", "AlphaModulate", "ColorInterp", "RedGrade", "GreenGrade", "BlueGrade",
    "WaterSpecs", "PCEnvU", "PCEnvV", "PCEnvW", "PCEnvCombine", "PCSpecDirection", "PCSpecColor", "PCSpecLight",
    "DirLight4DiffuseColor", "DirLight4Direction", "DirLight5DiffuseColor", "DirLight5Direction",
    "DirLight6DiffuseColor", "DirLight6Direction", "DirLight7DiffuseColor", "DirLight7Direction", "PCMaterialColor",
    "AlphaTestRef"};
const char *const matrixNames[SCM_MAX] = {"ProjMatrix", "ViewMatrix", "ObjMatrix", "NormalMatrix"};
// ES2Shader::Build's glBindAttribLocation
const char *const attributeNames[VAT_MAX] = {"Position",    "TexCoord0",   "Normal", "GlobalColor",
                                             "BoneWeight", "BoneIndices", "Color2", "TexCoord1"};

struct Declaration
{
    std::string qualifier, type, name;
    unsigned arraySize;
};

struct Parsed
{
    std::vector<Declaration> declarations;
    std::string other;  // the header's other statements
    std::string body;  // from main on
};

bool IsIdentifier(char c) { return c == '_' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'); }

// every whole-identifier `from` as `to`
std::string ReplaceWord(const std::string &s, const char *from, const char *to)
{
    std::string out;
    size_t length = strlen(from), at = 0;
    while (true)
    {
        size_t found = s.find(from, at);
        if (found == std::string::npos)
            break;
        bool whole = (found == 0 || !IsIdentifier(s[found - 1])) &&
                     (found + length >= s.size() || !IsIdentifier(s[found + length]));
        out.append(s, at, found - at);
        out.append(whole ? to : from);
        at = found + length;
    }
    out.append(s, at, std::string::npos);
    return out;
}

// GLSL ES's precision qualifiers, which mean nothing to a desktop GL (Mesa's llvmpipe computes everything at 32 bits,
// and so does this)
std::string StripPrecision(std::string s)
{
    s = ReplaceWord(s, "lowp", "");
    s = ReplaceWord(s, "mediump", "");
    return ReplaceWord(s, "highp", "");
}

std::string Trim(const std::string &s)
{
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

Parsed Parse(const char *source)
{
    Parsed parsed;
    std::string s = source;
    size_t version = s.find("#version");
    if (version != std::string::npos)
        s.erase(version, s.find('\n', version) - version + 1);
    size_t main = s.find("void main");
    std::string header = main == std::string::npos ? s : s.substr(0, main);
    parsed.body = main == std::string::npos ? std::string() : StripPrecision(s.substr(main));
    size_t at = 0;
    while (at < header.size())
    {
        size_t end = header.find(';', at);
        if (end == std::string::npos)
            end = header.size();
        std::string statement = Trim(StripPrecision(header.substr(at, end - at)));
        at = end + 1;
        if (statement.empty() || statement.compare(0, 9, "precision") == 0)
            continue;
        std::vector<std::string> tokens;
        size_t t = 0;
        while (t < statement.size())
        {
            size_t a = statement.find_first_not_of(" \t\r\n", t);
            if (a == std::string::npos)
                break;
            size_t b = statement.find_first_of(" \t\r\n", a);
            if (b == std::string::npos)
                b = statement.size();
            tokens.push_back(statement.substr(a, b - a));
            t = b;
        }
        if (tokens.size() >= 3 && (tokens[0] == "uniform" || tokens[0] == "attribute" || tokens[0] == "varying"))
        {
            Declaration declaration;
            declaration.qualifier = tokens[0];
            declaration.type = tokens[1];
            declaration.name = tokens[2];
            declaration.arraySize = 0;
            size_t bracket = declaration.name.find('[');
            if (bracket != std::string::npos)
            {
                declaration.arraySize = atoi(declaration.name.c_str() + bracket + 1);
                declaration.name.erase(bracket);
            }
            parsed.declarations.push_back(declaration);
        }
        else
            parsed.other += statement + ";\n";
    }
    return parsed;
}

// std140's alignment and size of a uniform
void Std140(const std::string &type, unsigned arraySize, unsigned &align, unsigned &size)
{
    unsigned base = 16, baseAlign = 16;
    if (type == "float" || type == "int" || type == "bool")
        base = baseAlign = 4;
    else if (type == "vec2" || type == "ivec2")
        base = baseAlign = 8;
    else if (type == "vec3" || type == "ivec3")
        base = 12;
    else if (type == "mat3")
        base = 48;
    else if (type == "mat4")
        base = 64;
    if (arraySize)
    {
        unsigned stride = (base + 15) & ~15u;
        align = 16;
        size = stride * arraySize;
    }
    else
    {
        align = baseAlign;
        size = base;
    }
}

int SamplerSlot(const std::string &name) { return name == "EnvMap" ? 1 : 0; }

struct ModulePair
{
    VkShaderModule vertex, pixel;
    unsigned id;
};

std::unordered_map<std::string, VkShaderModule> modules;
std::map<std::pair<VkShaderModule, VkShaderModule>, unsigned> pairIds;

VkShaderModule Module(const std::string &source, bool vertex)
{
    VkShaderModule &module = modules[source];
    if (!module)
        module = vk::CompileGLSL(source, vertex, vertex ? "rq.vert" : "rq.frag");
    return module;
}

}  // namespace

VKShader::VKShader()
{
    for (int i = 0; i < SCV_MAX; i++)
    {
        vectorOffsets[i] = -2;  // not known yet: sent (ES2's uniformID -2)
        vectorSizes[i] = 0;
    }
    for (int i = 0; i < SCM_MAX; i++)
    {
        matrixOffsets[i] = -2;
        matrixSizes[i] = 0;
    }
}

VKShader::~VKShader()
{
    if (activeShader == this)
        activeShader = NULL;
}

bool VKShader::Build(const char *pCode, const char *vCode)
{
    Parsed vertex = Parse(vCode), pixel = Parse(pCode);
    // the uniforms of both stages, in one block of the vertex stage's order then the pixel stage's
    std::string block, samplers;
    unsigned offset = 0;
    uniforms.clear();
    samplerMask = 0;
    attributeMask = 0;
    for (int stage = 0; stage < 2; stage++)
    {
        const Parsed &parsed = stage ? pixel : vertex;
        for (size_t i = 0; i < parsed.declarations.size(); i++)
        {
            const Declaration &d = parsed.declarations[i];
            if (d.qualifier != "uniform")
                continue;
            if (d.type == "sampler2D")
            {
                int slot = SamplerSlot(d.name);
                if (!(samplerMask & (1u << slot)) || samplers.find(" " + d.name + ";") == std::string::npos)
                {
                    char line[128];
                    snprintf(line, sizeof(line), "layout(set = 0, binding = %d) uniform sampler2D %s;\n", 1 + slot,
                             d.name.c_str());
                    samplers += line;
                }
                samplerMask |= 1u << slot;
                continue;
            }
            bool seen = false;
            for (size_t u = 0; u < uniforms.size() && !seen; u++)
                seen = uniforms[u].name == d.name;
            if (seen)
                continue;
            unsigned align, size;
            Std140(d.type, d.arraySize, align, size);
            offset = (offset + align - 1) & ~(align - 1);
            VKUniform uniform = {d.name, d.type, d.arraySize, offset};
            uniforms.push_back(uniform);
            offset += size;
            block += "    " + d.type + " " + d.name;
            if (d.arraySize)
                block += "[" + std::to_string(d.arraySize) + "]";
            block += ";\n";
        }
    }
    std::string common = "#version 450\n";
    if (!uniforms.empty())
        common += "layout(std140, set = 0, binding = 0) uniform RQUniforms\n{\n" + block + "};\n";
    common += samplers;

    // the varyings by name, at the vertex stage's locations
    std::map<std::string, int> varyings;
    std::string vertexSource = common, pixelSource = common;
    for (size_t i = 0; i < vertex.declarations.size(); i++)
    {
        const Declaration &d = vertex.declarations[i];
        char line[160];
        if (d.qualifier == "attribute")
        {
            int location = -1;
            for (int a = 0; a < VAT_MAX; a++)
                if (d.name == attributeNames[a])
                    location = a;
            if (location < 0)
            {
                fprintf(stderr, "renderer: Vulkan: attribute %s has no location\n", d.name.c_str());
                location = VAT_MAX;
            }
            else
                attributeMask |= 1u << location;
            snprintf(line, sizeof(line), "layout(location = %d) in %s %s;\n", location, d.type.c_str(), d.name.c_str());
            vertexSource += line;
        }
        else if (d.qualifier == "varying")
        {
            int location = (int)varyings.size();
            varyings[d.name] = location;
            snprintf(line, sizeof(line), "layout(location = %d) out %s %s;\n", location, d.type.c_str(),
                     d.name.c_str());
            vertexSource += line;
        }
    }
    for (size_t i = 0; i < pixel.declarations.size(); i++)
    {
        const Declaration &d = pixel.declarations[i];
        if (d.qualifier != "varying")
            continue;
        std::map<std::string, int>::iterator found = varyings.find(d.name);
        int location = found != varyings.end() ? found->second : (int)varyings.size() + 16;
        char line[160];
        snprintf(line, sizeof(line), "layout(location = %d) in %s %s;\n", location, d.type.c_str(), d.name.c_str());
        pixelSource += line;
    }
    pixelSource += "layout(location = 0) out vec4 out_FragColor;\n";
    vertexSource += vertex.other;
    pixelSource += pixel.other;

    // GL's clip space depth (-w..w) as Vulkan's (0..w), at the end of main
    std::string vertexBody = ReplaceWord(vertex.body, "texture2D", "texture");
    size_t last = vertexBody.rfind('}');
    if (last != std::string::npos)
        vertexBody.insert(last, "gl_Position.z = (gl_Position.z + gl_Position.w) * 0.5;\n");
    vertexSource += vertexBody;
    pixelSource += ReplaceWord(ReplaceWord(pixel.body, "texture2D", "texture"), "gl_FragColor", "out_FragColor");

    vertexModule = Module(vertexSource, true);
    pixelModule = Module(pixelSource, false);
    if (!vertexModule || !pixelModule)
        return false;
    std::pair<VkShaderModule, VkShaderModule> pair(vertexModule, pixelModule);
    std::map<std::pair<VkShaderModule, VkShaderModule>, unsigned>::iterator found = pairIds.find(pair);
    if (found == pairIds.end())
        found = pairIds.insert(std::make_pair(pair, (unsigned)pairIds.size() + 1)).first;
    id = found->second;

    // the constants' places in the block
    block.clear();
    this->block.assign(offset ? (offset + 15) & ~15u : 0, 0);
    blockDirty = true;
    for (int i = 0; i < SCV_MAX; i++)
    {
        vectorOffsets[i] = -1;
        for (size_t u = 0; u < uniforms.size(); u++)
        {
            if (uniforms[u].name != vectorNames[i] || uniforms[u].arraySize)
                continue;
            const std::string &type = uniforms[u].type;
            vectorSizes[i] = type == "float" ? 1 : type == "vec2" ? 2 : type == "vec3" ? 3 : type == "vec4" ? 4 : 0;
            if (vectorSizes[i])
                vectorOffsets[i] = uniforms[u].offset;
        }
    }
    for (int i = 0; i < SCM_MAX; i++)
    {
        matrixOffsets[i] = -1;
        for (size_t u = 0; u < uniforms.size(); u++)
        {
            if (uniforms[u].name != matrixNames[i] || uniforms[u].arraySize)
                continue;
            matrixSizes[i] = uniforms[u].type == "mat3" ? 9 : uniforms[u].type == "mat4" ? 16 : 0;
            if (matrixSizes[i])
                matrixOffsets[i] = uniforms[u].offset;
        }
    }
    bonesOffset = -1;
    for (size_t u = 0; u < uniforms.size(); u++)
    {
        if (uniforms[u].name == "Bones" && uniforms[u].type == "vec4" && uniforms[u].arraySize)
        {
            bonesOffset = uniforms[u].offset;
            bonesCapacity = uniforms[u].arraySize;
        }
    }
    return true;
}

// ---- the main thread's side: ES2Shader's (RQES2Shader.cpp), the constants sent when they've changed ----

void VKShader::SetVectorConstant(RQShaderVectorConstantID id, const float *val, int numVals)
{
    VKVectorBinding &binding = vBindings[id];
    if (binding.numVals != (unsigned)numVals || memcmp(binding.value, val, numVals * sizeof(float)) != 0)
    {
        memcpy(binding.value, val, numVals * sizeof(float));
        binding.isDirty = true;
    }
    binding.numVals = numVals;
}

void VKShader::SetMatrixConstant(RQShaderMatrixConstantID id, const float *val)
{
    VKMatrixBinding &binding = mBindings[id];
    if (memcmp(binding.value, val, sizeof(binding.value)) != 0)
    {
        memcpy(binding.value, val, sizeof(binding.value));
        binding.isDirty = true;
    }
}

void VKShader::SetColorAttribute(const float *val)
{
    memcpy(colorAttribute, val, sizeof(colorAttribute));
    colorAttributeDirty = true;
}

void VKShader::SetBonesConstant(int boneCount, const float *val)
{
    renderQueue->PrepareFor(boneCount * 4 * sizeof(float) + 64);
    renderQueue->QueueCommand(rqSelectShader);
    {
        const RQShader *send = this;
        renderQueue->QueueData(&send, sizeof(send));
    }
    {
        const unsigned int send = RQCT_Bones;
        renderQueue->QueueData(&send, sizeof(send));
    }
    renderQueue->QueueData(&boneCount, sizeof(boneCount));
    renderQueue->QueueDataAligned(val, boneCount * 4 * sizeof(float));
    {
        const unsigned int send = RQCT_MAX;
        renderQueue->QueueData(&send, sizeof(send));
    }
    renderQueue->ApplyQueued();
}

void VKShader::Select()
{
    renderQueue->PrepareFor(1024);
    renderQueue->QueueCommand(rqSelectShader);
    {
        const RQShader *send = this;
        renderQueue->QueueData(&send, sizeof(send));
    }
    // ES2VectorBinding::Apply: what's changed and the shader may have (its offset unknown yet, or known)
    for (unsigned int i = 0; i < SCV_MAX; i++)
    {
        VKVectorBinding &binding = vBindings[i];
        if (!binding.isDirty || vectorOffsets[i] == -1)
            continue;
        const unsigned int send = RQCT_Float + binding.numVals - 1;
        renderQueue->QueueData(&send, sizeof(send));
        renderQueue->QueueData(&i, sizeof(i));
        renderQueue->QueueDataAligned(binding.value, binding.numVals * sizeof(float));
        binding.isDirty = false;
    }
    for (unsigned int i = 0; i < SCM_MAX; i++)
    {
        VKMatrixBinding &binding = mBindings[i];
        if (!binding.isDirty || matrixOffsets[i] == -1)
            continue;
        const unsigned int send = i == SCM_NormalMatrix ? RQCT_Mat33 : RQCT_Mat44;
        renderQueue->QueueData(&send, sizeof(send));
        renderQueue->QueueData(&i, sizeof(i));
        renderQueue->QueueDataAligned(binding.value, sizeof(binding.value));
        binding.isDirty = false;
    }
    if (colorAttributeDirty)
    {
        const unsigned int send = RQCT_Attribute, index = 0;
        renderQueue->QueueData(&send, sizeof(send));
        renderQueue->QueueData(&index, sizeof(index));
        renderQueue->QueueDataAligned(colorAttribute, sizeof(colorAttribute));
        colorAttributeDirty = false;
    }
    {
        const unsigned int send = RQCT_MAX;
        renderQueue->QueueData(&send, sizeof(send));
    }
    renderQueue->ApplyQueued();
}

RQShader *RQCreateShader(const char *pSource, const char *vSource, unsigned int flags)
{
    RQShader *ret = new VKShader();
    renderQueue->QueueCommand(rqBuildShader);
    {
        const void *send = ret;
        renderQueue->QueueData(&send, sizeof(send));
    }
    {
        const char *send = pSource;
        renderQueue->QueueData(&send, sizeof(send));
    }
    {
        const char *send = vSource;
        renderQueue->QueueData(&send, sizeof(send));
    }
    {
        const unsigned int send = flags;
        renderQueue->QueueData(&send, sizeof(send));
    }
    renderQueue->ApplyQueued();
    return ret;
}

void RQDeleteShader(RQShader *toDelete)
{
    renderQueue->QueueCommand(rqDeleteShader);
    {
        const RQShader *send = toDelete;
        renderQueue->QueueData(&send, sizeof(send));
    }
    renderQueue->ApplyQueued();
}

// ---- the render queue's ----

void RQ_Command_rqBuildShader(char *&qData)
{
    VKShader *shad = RQ_PopFromQueue<VKShader *>(qData);
    const char *p = RQ_PopFromQueue<const char *>(qData);
    const char *v = RQ_PopFromQueue<const char *>(qData);
    unsigned int flags = RQ_PopFromQueue<unsigned int>(qData);
    if (!shad->Build(p, v))
        fprintf(stderr, "renderer: Vulkan: shader of flags 0x%x not built: its draws are skipped\n", flags);
    free((void *)p);
    free((void *)v);
    shad->flags = flags;
}

// the shader and its constants, each a type, an index (none for RQCT_Bones, which has its count) and its data, up to
// RQCT_MAX (VKShader::Select, SetBonesConstant), into the shader's block. As GL's glUniform*, a constant of another
// type than the uniform's is not set
void RQ_Command_rqSelectShader(char *&qData)
{
    VKShader *shad = RQ_PopFromQueue<VKShader *>(qData);
    VKShader::activeShader = shad;
    unsigned char *block = shad->block.data();
    RQConstantType ct = (RQConstantType)RQ_PopFromQueue<unsigned int>(qData);
    while (ct != RQCT_MAX)
    {
        switch (ct)
        {
        case RQCT_Float:
        case RQCT_Vec2:
        case RQCT_Vec3:
        case RQCT_Vec4:
        {
            unsigned int index = RQ_PopFromQueue<unsigned int>(qData);
            int count = ct - RQCT_Float + 1;
            const float *data = (const float *)RQ_GetDataQueue(qData, count * sizeof(float));
            if (index < SCV_MAX && shad->vectorOffsets[index] >= 0 && shad->vectorSizes[index] == count &&
                memcmp(block + shad->vectorOffsets[index], data, count * sizeof(float)) != 0)
            {
                memcpy(block + shad->vectorOffsets[index], data, count * sizeof(float));
                shad->blockDirty = true;
            }
            break;
        }
        case RQCT_Mat33:
        case RQCT_Mat44:
        {
            unsigned int index = RQ_PopFromQueue<unsigned int>(qData);
            const float *data = (const float *)RQ_GetDataQueue(qData, sizeof(float) * 16);
            int size = ct == RQCT_Mat33 ? 9 : 16;
            if (index < SCM_MAX && shad->matrixOffsets[index] >= 0 && shad->matrixSizes[index] == size)
            {
                float *to = (float *)(block + shad->matrixOffsets[index]);
                if (size == 16)
                    memcpy(to, data, sizeof(float) * 16);
                else
                {
                    // RQES2Shader.cpp's 3x3 of the 4x4, a column a vec4 in std140
                    for (int c = 0; c < 3; c++)
                        for (int r = 0; r < 3; r++)
                            to[c * 4 + r] = data[c * 4 + r];
                }
                shad->blockDirty = true;
            }
            break;
        }
        case RQCT_Bones:
        {
            int boneCount = RQ_PopFromQueue<int>(qData);
            const float *data = (const float *)RQ_GetDataQueue(qData, boneCount * 4 * sizeof(float));
            if (shad->bonesOffset >= 0)
            {
                unsigned count = (unsigned)boneCount < shad->bonesCapacity ? boneCount : shad->bonesCapacity;
                memcpy(block + shad->bonesOffset, data, count * 4 * sizeof(float));
                shad->blockDirty = true;
            }
            break;
        }
        case RQCT_Attribute:
        {
            RQ_PopFromQueue<unsigned int>(qData);
            memcpy(vkConstantColor, RQ_GetDataQueue(qData, sizeof(float) * 4), sizeof(vkConstantColor));
            break;
        }
        default:
            break;
        }
        ct = (RQConstantType)RQ_PopFromQueue<unsigned int>(qData);
    }
}

void RQ_Command_rqDeleteShader(char *&qData)
{
    VKShader *shader = RQ_PopFromQueue<VKShader *>(qData);
    delete shader;
}
