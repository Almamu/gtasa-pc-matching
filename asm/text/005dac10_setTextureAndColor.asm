.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z20RpMaterialSetTextureP10RpMaterialP9RwTexture:near
extern tmptexture_:byte
public _Z24setMatColourAndTextureCBP10RpMaterialPv
public loc_5dac31
.text segment byte public use32 'CODE'
_Z24setMatColourAndTextureCBP10RpMaterialPv:
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr [eax]
mov eax, dword ptr ds:[tmptexture_]
push esi
mov esi, dword ptr [esp + 8]
mov dword ptr [esi + 4], ecx
cmp dword ptr [esi], eax
je short loc_5dac31
push eax
push esi
call near ptr _Z20RpMaterialSetTextureP10RpMaterialP9RwTexture
add esp, 8
loc_5dac31:
mov eax, esi
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
