.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN24CCustomCarEnvMapPipeline37DuplicateCustomEnvMapPipeMaterialDataEPP28CustomEnvMapPipeMaterialData:near
extern _ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE:byte
extern unk_c9ab74:byte
public _ZN25CCustomBuildingDNPipeline15SetFxEnvTextureEP10RpMaterialP9RwTexture
public loc_5d6f01
public loc_5d6f12
.text segment byte public use32 'CODE'
_ZN25CCustomBuildingDNPipeline15SetFxEnvTextureEP10RpMaterialP9RwTexture:
mov eax, dword ptr ds:[_ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE]
push esi
mov esi, dword ptr [esp + 8]
add eax, esi
push eax
call near ptr _ZN24CCustomCarEnvMapPipeline37DuplicateCustomEnvMapPipeMaterialDataEPP28CustomEnvMapPipeMaterialData
add esp, 4
test eax, eax
je short loc_5d6f12
mov ecx, dword ptr [esp + 0Ch]
test ecx, ecx
jne short loc_5d6f01
test esi, esi
je short loc_5d6f01
mov ecx, dword ptr ds:[unk_c9ab74]
mov edx, dword ptr [ecx + esi*1]
mov ecx, dword ptr [edx + 4]
loc_5d6f01:
mov dword ptr [eax + 8], ecx
mov eax, ecx
test eax, eax
je short loc_5d6f12
mov byte ptr [eax + 051h], 011h
mov byte ptr [eax + 050h], 2
loc_5d6f12:
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
