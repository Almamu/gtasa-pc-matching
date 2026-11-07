.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z16RwTextureDestroyP9RwTexture:near
extern gpHandManTex:byte
extern _texShadBike:byte
extern gpShadowExplosionTex:byte
extern _texShadHeli:byte
extern _texShadPed:byte
extern _texShadRCBaron:byte
extern gpCrackedGlassTex:byte
extern gpBloodPoolTex:byte
extern gpPostShadowTex:byte
extern gpShadowCarTex:byte
extern gpShadowHeadLightsTex:byte
extern gpShadowHeadLightsTex2:byte
public _ZN8CShadows8ShutdownEv
.text segment byte public use32 'CODE'
_ZN8CShadows8ShutdownEv:
mov eax, dword ptr ds:[gpShadowCarTex]
push eax
call near ptr _Z16RwTextureDestroyP9RwTexture
mov ecx, dword ptr ds:[_texShadPed]
push ecx
call near ptr _Z16RwTextureDestroyP9RwTexture
mov edx, dword ptr ds:[_texShadHeli]
push edx
call near ptr _Z16RwTextureDestroyP9RwTexture
mov eax, dword ptr ds:[_texShadBike]
push eax
call near ptr _Z16RwTextureDestroyP9RwTexture
mov ecx, dword ptr ds:[_texShadRCBaron]
push ecx
call near ptr _Z16RwTextureDestroyP9RwTexture
mov edx, dword ptr ds:[gpShadowExplosionTex]
push edx
call near ptr _Z16RwTextureDestroyP9RwTexture
mov eax, dword ptr ds:[gpShadowHeadLightsTex]
push eax
call near ptr _Z16RwTextureDestroyP9RwTexture
mov ecx, dword ptr ds:[gpShadowHeadLightsTex2]
push ecx
call near ptr _Z16RwTextureDestroyP9RwTexture
mov edx, dword ptr ds:[gpBloodPoolTex]
push edx
call near ptr _Z16RwTextureDestroyP9RwTexture
mov eax, dword ptr ds:[gpHandManTex]
push eax
call near ptr _Z16RwTextureDestroyP9RwTexture
mov ecx, dword ptr ds:[gpCrackedGlassTex]
push ecx
call near ptr _Z16RwTextureDestroyP9RwTexture
mov edx, dword ptr ds:[gpPostShadowTex]
push edx
call near ptr _Z16RwTextureDestroyP9RwTexture
add esp, 030h
ret
.text ends
end
