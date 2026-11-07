.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN24CCustomCarEnvMapPipeline37DuplicateCustomEnvMapPipeMaterialDataEPP28CustomEnvMapPipeMaterialData:near
extern _ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE:byte
extern __ftol2:near
extern sniperZoomValue:byte
public _ZN25CCustomBuildingDNPipeline17SetFxEnvShininessEP10RpMaterialf
public loc_5d70ce
.text segment byte public use32 'CODE'
_ZN25CCustomBuildingDNPipeline17SetFxEnvShininessEP10RpMaterialf:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[_ZN24CCustomCarEnvMapPipeline21ms_envMapPluginOffsetE]
add ecx, eax
push esi
push ecx
call near ptr _ZN24CCustomCarEnvMapPipeline37DuplicateCustomEnvMapPipeMaterialDataEPP28CustomEnvMapPipeMaterialData
mov esi, eax
add esp, 4
test esi, esi
je short loc_5d70ce
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
mov byte ptr [esi + 4], al
loc_5d70ce:
pop esi
ret
.text ends
end
