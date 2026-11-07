.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z25RpMatFXMaterialGetEffectsPK10RpMaterial:near
extern _ZN24CCustomCarEnvMapPipeline37DuplicateCustomEnvMapPipeMaterialDataEPP28CustomEnvMapPipeMaterialData:near
extern _ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE:byte
extern fZero:byte
extern unk_859a3c:byte
extern unk_c9ab74:byte
public _ZN25CCustomBuildingDNPipeline23CustomPipeMaterialSetupEP10RpMaterialPv
public loc_5d7169
public loc_5d71a6
.text segment byte public use32 'CODE'
_ZN25CCustomBuildingDNPipeline23CustomPipeMaterialSetupEP10RpMaterialPv:
push esi
mov esi, dword ptr [esp + 8]
push esi
mov dword ptr [esi + 010h], 0
call near ptr _Z25RpMatFXMaterialGetEffectsPK10RpMaterial
add esp, 4
cmp eax, 2
jne short loc_5d7169
mov eax, dword ptr ds:[_ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE]
add eax, esi
push eax
call near ptr _ZN24CCustomCarEnvMapPipeline37DuplicateCustomEnvMapPipeMaterialDataEPP28CustomEnvMapPipeMaterialData
add esp, 4
test eax, eax
je short loc_5d7169
mov ecx, dword ptr ds:[unk_c9ab74]
mov edx, dword ptr [ecx + esi*1]
mov ecx, dword ptr [edx + 4]
test ecx, ecx
mov dword ptr [eax + 8], ecx
je short loc_5d7169
mov byte ptr [ecx + 051h], 011h
mov byte ptr [ecx + 050h], 2
loc_5d7169:
mov eax, dword ptr ds:[_ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE]
mov ecx, dword ptr [eax + esi*1]
xor edx, edx
test ecx, ecx
je short loc_5d71a6
movzx eax, byte ptr [ecx + 4]
mov dword ptr [esp + 8], eax
fild dword ptr [esp + 8]
fmul dword ptr ds:[unk_859a3c]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_5d71a6
test ecx, ecx
je short loc_5d71a6
mov eax, dword ptr [ecx + 8]
test eax, eax
je short loc_5d71a6
mov edx, 1
loc_5d71a6:
mov ecx, dword ptr [esi + 010h]
and ecx, 0FFFFFFF8h
or ecx, edx
mov dword ptr [esi + 010h], ecx
mov eax, esi
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
