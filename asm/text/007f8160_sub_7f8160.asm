.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern LightsCache:byte
extern MaxNumLights:byte
extern _D3D9DeviceReleaseVideoMemory:near
extern __rxD3D9VideoMemoryRasterListRestore:near
extern _D3D9RestoreDeviceCallback:byte
extern __RwD3DAdapterIndex:byte
extern __RwD3DDevice:byte
extern __RwDirect3DObject:byte
extern __rwD3D9DynamicVertexBufferRestore:near
extern __rwD3D9Im2DRenderOpen:near
extern __rwD3D9Im3DRenderOpen:near
extern __rwD3D9RenderStateReset:near
extern colorDepth:byte
extern _Present:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c9bef0:byte
extern unk_c9c048:byte
extern unk_c9c060:byte
public sub_7f8160
public loc_7f81e5
public loc_7f81ec
public loc_7f81f3
public loc_7f81f5
public loc_7f820c
public loc_7f8278
public loc_7f82bd
public loc_7f82cb
public loc_7f82d7
public loc_7f82e4
public loc_7f82f0
.text segment byte public use32 'CODE'
sub_7f8160:
mov eax, dword ptr ds:[__RwD3DDevice]
sub esp, 010h
mov ecx, dword ptr [eax]
push ebx
push eax
call dword ptr [ecx + 0Ch]
mov ebx, eax
cmp ebx, 088760869h
db 0Fh,085h,05Ah,01h,00h,00h ; jne 0x7f82d7
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push offset _Present
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
mov ebx, eax
cmp ebx, 08876086Ch
db 075h,070h ; jne 0x7f820c
mov eax, dword ptr ds:[unk_c9c060]
test eax, eax
db 0Fh,084h,02Eh,01h,00h,00h ; je 0x7f82d7
mov eax, dword ptr ds:[__RwDirect3DObject]
lea edx, [esp + 4]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 020h]
mov eax, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c9bef0], eax
mov dword ptr ds:[unk_c9c048], eax
add eax, -015h
cmp eax, 0Eh
db 077h,01Dh ; ja 0x7f81f3
xor ecx, ecx
db 08Ah,088h ; mov cl, byte ptr [eax + 0x7f82f0]
dd offset loc_7f82f0
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x7f82e4]
dd offset loc_7f82e4
loc_7f81e5:
mov eax, 020h
jmp short loc_7f81f5
loc_7f81ec:
mov eax, 010h
jmp short loc_7f81f5
loc_7f81f3:
xor eax, eax
loc_7f81f5:
mov dword ptr ds:[colorDepth], eax
mov eax, dword ptr ds:[__RwD3DDevice]
push offset _Present
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
mov ebx, eax
loc_7f820c:
test ebx, ebx
jl near ptr loc_7f82d7
mov eax, dword ptr ds:[__RwD3DDevice]
push esi
push offset unk_c97c30
push 0
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 098h]
mov eax, dword ptr ds:[unk_c97c30]
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 8]
mov eax, dword ptr ds:[__RwD3DDevice]
push offset unk_c97c2c
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0A0h]
mov eax, dword ptr ds:[unk_c97c2c]
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 8]
call near ptr __rxD3D9VideoMemoryRasterListRestore
test eax, eax
je short loc_7f82cb
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f82cb
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f82bd
push edi
xor edi, edi
loc_7f8278:
mov edx, dword ptr ds:[LightsCache]
mov eax, dword ptr ds:[__RwD3DDevice]
add edx, edi
mov ecx, dword ptr [eax]
push edx
push esi
push eax
call dword ptr [ecx + 0CCh]
mov edx, dword ptr ds:[LightsCache]
mov eax, dword ptr ds:[__RwD3DDevice]
mov edx, dword ptr [edi + edx*1 + 068h]
mov ecx, dword ptr [eax]
push edx
push esi
push eax
call dword ptr [ecx + 0D4h]
mov ecx, dword ptr ds:[MaxNumLights]
inc esi
add edi, 06Ch
cmp esi, ecx
jl short loc_7f8278
test eax, eax
pop edi
jl short loc_7f82cb
loc_7f82bd:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f82cb
call near ptr __rwD3D9Im3DRenderOpen
loc_7f82cb:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
pop esi
test eax, eax
je short loc_7f82d7
call eax
loc_7f82d7:
xor eax, eax
test ebx, ebx
setge al
pop ebx
add esp, 010h
ret
nop
loc_7f82e4:
dd offset loc_7f81e5
dd offset loc_7f81ec
dd offset loc_7f81f3
loc_7f82f0:
db 00h,00h,01h,01h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
.text ends
end
