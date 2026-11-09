.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __RwD3D9CurrentRasterTarget:byte
extern _rwD3D9RasterCopyQuad:near
extern _rwD3D9RasterRenderQuad:near
public _rwD3D9RasterRenderGeneric
public loc_4cadad
public loc_4cadbd
public loc_4cadcd
public loc_4caddb
public loc_4caddf
public loc_4cadf1
public loc_4cadf8
public loc_4cae10
public loc_4cae28
.text segment byte public use32 'CODE'
_rwD3D9RasterRenderGeneric:
test eax, eax
push ebx
mov ebx, ecx
db 074h,044h ; je 0x4caddb
mov ecx, dword ptr ds:[__RwD3D9CurrentRasterTarget]
movzx ecx, byte ptr [ecx + 020h]
cmp ecx, 5
db 077h,035h ; ja 0x4caddb
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x4cadf8]
dd offset loc_4cadf8
loc_4cadad:
movzx ecx, byte ptr [eax + 020h]
cmp ecx, 5
db 077h,03Bh ; ja 0x4cadf1
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x4cae10]
dd offset loc_4cae10
loc_4cadbd:
movzx ecx, byte ptr [eax + 020h]
cmp ecx, 5
db 077h,02Bh ; ja 0x4cadf1
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x4cae28]
dd offset loc_4cae28
loc_4cadcd:
push ebx
push edx
call near ptr _rwD3D9RasterCopyQuad
add esp, 8
test eax, eax
jne short loc_4cadf1
loc_4caddb:
xor eax, eax
pop ebx
ret
loc_4caddf:
mov ecx, dword ptr [esp + 8]
push esi
push ecx
push edx
mov esi, eax
call near ptr _rwD3D9RasterRenderQuad
add esp, 8
pop esi
loc_4cadf1:
mov eax, 1
pop ebx
ret
loc_4cadf8:
dd offset loc_4cadad
dd offset loc_4caddb
dd offset loc_4cadbd
dd offset loc_4caddb
dd offset loc_4cadad
dd offset loc_4cadbd
loc_4cae10:
dd offset loc_4cadcd
dd offset loc_4caddb
dd offset loc_4cadcd
dd offset loc_4cadf1
dd offset loc_4cadcd
dd offset loc_4cadcd
loc_4cae28:
dd offset loc_4caddf
dd offset loc_4caddb
dd offset loc_4cadcd
dd offset loc_4cadf1
dd offset loc_4caddf
dd offset loc_4caddf
.text ends
end
