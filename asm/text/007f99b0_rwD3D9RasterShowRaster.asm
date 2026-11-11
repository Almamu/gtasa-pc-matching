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
extern __RwD3D9RasterExtOffset:byte
extern __RwD3DDevice:byte
extern __rwD3D9DynamicVertexBufferManagerForceDiscard:near
extern __rwD3D9DynamicVertexBufferRestore:near
extern __rwD3D9Im2DRenderOpen:near
extern __rwD3D9Im3DRenderOpen:near
extern __rwD3D9RenderStateReset:near
extern _Present:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c97c54:byte
extern unk_c9c074:byte
public __rwD3D9RasterShowRaster
public loc_7f99d1
public loc_7f99fa
public loc_7f9a0c
public loc_7f9a83
public loc_7f9ac7
public loc_7f9ad5
public loc_7f9ae0
public loc_7f9b07
public loc_7f9b12
public loc_7f9bb0
public loc_7f9bf4
public loc_7f9c02
public loc_7f9c0d
.text segment byte public use32 'CODE'
__rwD3D9RasterShowRaster:
mov eax, dword ptr ds:[unk_c97c54]
test eax, eax
je short loc_7f99d1
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0A8h]
mov dword ptr ds:[unk_c97c54], 0
loc_7f99d1:
mov cl, byte ptr [esp + 0Ch]
mov eax, 1
push ebx
push esi
db 084h,0C8h ; test al, cl
mov ecx, dword ptr ds:[unk_c9c074]
push edi
je short loc_7f99fa
cmp ecx, 080000000h
jne near ptr loc_7f9ae0
mov dword ptr ds:[unk_c9c074], eax
jmp short loc_7f9a0c
loc_7f99fa:
cmp ecx, eax
jne near ptr loc_7f9ae0
mov dword ptr ds:[unk_c9c074], 080000000h
loc_7f9a0c:
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push offset _Present
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
mov eax, dword ptr ds:[__RwD3DDevice]
push offset unk_c97c30
push 0
push eax
mov ecx, dword ptr [eax]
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
je short loc_7f9ad5
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f9ad5
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f9ac7
xor edi, edi
loc_7f9a83:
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
jl short loc_7f9a83
test eax, eax
jl short loc_7f9ad5
loc_7f9ac7:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f9ad5
call near ptr __rwD3D9Im3DRenderOpen
loc_7f9ad5:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f9ae0
call eax
loc_7f9ae0:
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr ds:[__RwD3D9RasterExtOffset]
push 0
push 0
mov eax, dword ptr [eax]
push 0
add eax, edx
push 0
mov eax, dword ptr [eax + 01Ch]
test eax, eax
je short loc_7f9b07
mov ecx, dword ptr [eax]
push 0
push eax
call dword ptr [ecx + 0Ch]
jmp short loc_7f9b12
loc_7f9b07:
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 044h]
loc_7f9b12:
mov ebx, eax
cmp ebx, 088760868h
jne near ptr loc_7f9c0d
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0Ch]
mov ebx, eax
cmp ebx, 088760869h
jne near ptr loc_7f9c0d
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push offset _Present
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
mov eax, dword ptr ds:[__RwD3DDevice]
push offset unk_c97c30
push 0
push eax
mov ecx, dword ptr [eax]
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
je short loc_7f9c02
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f9c02
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f9bf4
xor edi, edi
loc_7f9bb0:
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
jl short loc_7f9bb0
test eax, eax
jl short loc_7f9c02
loc_7f9bf4:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f9c02
call near ptr __rwD3D9Im3DRenderOpen
loc_7f9c02:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f9c0d
call eax
loc_7f9c0d:
call near ptr __rwD3D9DynamicVertexBufferManagerForceDiscard
xor eax, eax
pop edi
test ebx, ebx
pop esi
pop ebx
setge al
ret
db 090h,090h,090h
.text ends
end
