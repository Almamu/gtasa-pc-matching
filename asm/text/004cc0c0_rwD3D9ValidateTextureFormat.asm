.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __RwD3DAdapterIndex:byte
extern __RwD3DAdapterType:byte
extern __RwDirect3DObject:byte
extern __rwD3D9CheckValidCameraCubeTextureFormat:near
extern __rwD3D9CheckValidCameraTextureFormat:near
extern unk_c9bef0:byte
public sub_4cc0c0
public loc_4cc0e3
public loc_4cc0ed
public loc_4cc120
public loc_4cc13f
.text segment byte public use32 'CODE'
sub_4cc0c0:
push esi
mov esi, eax
xor eax, eax
and ecx, 7
sub ecx, eax
je short loc_4cc0ed
sub ecx, 4
je short loc_4cc0ed
dec ecx
jne short loc_4cc13f
test esi, esi
push edx
je short loc_4cc0e3
call near ptr __rwD3D9CheckValidCameraCubeTextureFormat
add esp, 4
pop esi
ret
loc_4cc0e3:
call near ptr __rwD3D9CheckValidCameraTextureFormat
add esp, 4
pop esi
ret
loc_4cc0ed:
mov ecx, dword ptr ds:[__RwDirect3DObject]
mov eax, dword ptr ds:[unk_c9bef0]
test esi, esi
mov esi, dword ptr [ecx]
push edx
je short loc_4cc120
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push 5
push 0
push eax
mov eax, dword ptr ds:[__RwD3DAdapterType]
push eax
push edx
push ecx
call dword ptr [esi + 028h]
xor ecx, ecx
test eax, eax
setge cl
pop esi
mov eax, ecx
ret
loc_4cc120:
mov edx, dword ptr ds:[__RwD3DAdapterType]
push 3
push 0
push eax
mov eax, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
push ecx
call dword ptr [esi + 028h]
xor ecx, ecx
test eax, eax
setge cl
mov eax, ecx
loc_4cc13f:
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
