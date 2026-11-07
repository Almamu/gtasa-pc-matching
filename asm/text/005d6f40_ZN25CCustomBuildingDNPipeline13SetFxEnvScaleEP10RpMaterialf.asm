.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN24CCustomCarEnvMapPipeline37DuplicateCustomEnvMapPipeMaterialDataEPP28CustomEnvMapPipeMaterialData:near
extern _ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE:byte
extern __ftol2:near
extern unk_859000:byte
public _ZN25CCustomBuildingDNPipeline13SetFxEnvScaleEP10RpMaterialff
public loc_5d6f7f
.text segment byte public use32 'CODE'
_ZN25CCustomBuildingDNPipeline13SetFxEnvScaleEP10RpMaterialff:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[_ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE]
add ecx, eax
push esi
push ecx
call near ptr _ZN24CCustomCarEnvMapPipeline37DuplicateCustomEnvMapPipeMaterialDataEPP28CustomEnvMapPipeMaterialData
mov esi, eax
add esp, 4
test esi, esi
je short loc_5d6f7f
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_859000]
mov byte ptr [esi], al
call near ptr __ftol2
mov byte ptr [esi + 1], al
loc_5d6f7f:
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
