.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern LightsCache:byte
extern MaxNumLights:byte
extern _D3D9DeviceReleaseVideoMemory:near
extern _D3D9DeviceReleaseVideoMemory_0:near
extern _D3D9RestoreDeviceCallback:byte
extern __RwD3DAdapterIndex:byte
extern __RwD3DDevice:byte
extern __RwDirect3DObject:byte
extern __rwD3D9DynamicVertexBufferRestore:near
extern __rwD3D9Im2DRenderOpen:near
extern __rwD3D9Im3DRenderOpen:near
extern __rwD3D9RenderStateReset:near
extern colorDepth:byte
extern pD3D_presentationParams:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c97c54:byte
extern unk_c9bef0:byte
extern unk_c9c048:byte
extern unk_c9c060:byte
public __rwD3D9BeginScene
public loc_7f8385
public loc_7f838c
public loc_7f8393
public loc_7f8395
public loc_7f83ac
public loc_7f8418
public loc_7f845d
public loc_7f846b
public loc_7f8477
public loc_7f84a5
public loc_7f84b1
public loc_7f84b6
public loc_7f84bc
public loc_7f84c8
.text segment byte public use32 'CODE'
__rwD3D9BeginScene:
mov eax, dword ptr ds:[__RwD3DDevice]
sub esp, 010h
mov ecx, dword ptr [eax]
push ebx
push eax
call dword ptr [ecx + 0Ch]
mov ebx, eax
cmp ebx, 088760869h
db 0Fh,085h,05Ah,01h,00h,00h ; jne 0x7f8477
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push offset pD3D_presentationParams
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
mov ebx, eax
cmp ebx, 08876086Ch
db 075h,070h ; jne 0x7f83ac
mov eax, dword ptr ds:[unk_c9c060]
test eax, eax
db 0Fh,084h,05Ch,01h,00h,00h ; je 0x7f84a5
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
db 077h,01Dh ; ja 0x7f8393
xor ecx, ecx
db 08Ah,088h ; mov cl, byte ptr [eax + 0x7f84c8]
dd offset loc_7f84c8
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x7f84bc]
dd offset loc_7f84bc
loc_7f8385:
mov eax, 020h
jmp short loc_7f8395
loc_7f838c:
mov eax, 010h
jmp short loc_7f8395
loc_7f8393:
xor eax, eax
loc_7f8395:
mov dword ptr ds:[colorDepth], eax
mov eax, dword ptr ds:[__RwD3DDevice]
push offset pD3D_presentationParams
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
mov ebx, eax
loc_7f83ac:
test ebx, ebx
jl near ptr loc_7f84a5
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
call near ptr _D3D9DeviceReleaseVideoMemory_0
test eax, eax
je short loc_7f846b
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f846b
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f845d
push edi
xor edi, edi
loc_7f8418:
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
jl short loc_7f8418
test eax, eax
pop edi
jl short loc_7f846b
loc_7f845d:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f846b
call near ptr __rwD3D9Im3DRenderOpen
loc_7f846b:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
pop esi
test eax, eax
je short loc_7f8477
call eax
loc_7f8477:
test ebx, ebx
jl short loc_7f84a5
mov eax, dword ptr ds:[unk_c97c54]
test eax, eax
jne short loc_7f84b6
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0A4h]
test eax, eax
jl short loc_7f84b1
mov eax, 1
pop ebx
mov dword ptr ds:[unk_c97c54], eax
add esp, 010h
ret
loc_7f84a5:
xor eax, eax
pop ebx
mov dword ptr ds:[unk_c97c54], eax
add esp, 010h
ret
loc_7f84b1:
mov eax, dword ptr ds:[unk_c97c54]
loc_7f84b6:
pop ebx
add esp, 010h
ret
nop
loc_7f84bc:
dd offset loc_7f8385
dd offset loc_7f838c
dd offset loc_7f8393
loc_7f84c8:
db 00h,00h,01h,01h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
