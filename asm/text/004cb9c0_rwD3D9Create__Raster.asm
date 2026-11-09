.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __RwD3DDevice:byte
extern __rwD3D9CheckRasterSize:near
extern __rwRasterConvTable:byte
extern colorDepth:byte
extern unk_85c675:byte
extern unk_b4e7e3:byte
extern unk_c9c048:byte
public _rwD3D9CreateCameraTextureRaster
public loc_4cba55
public loc_4cba6f
public loc_4cbab0
public loc_4cbac7
public loc_4cbae7
public loc_4cbaf0
.text segment byte public use32 'CODE'
_rwD3D9CreateCameraTextureRaster:
mov ecx, dword ptr [esp + 4]
xor eax, eax
mov ah, byte ptr [ecx + 023h]
push ebx
push ebp
push edi
mov edi, eax
test edi, 06000h
jne near ptr loc_4cbaf0
shr eax, 8
and eax, 0Fh
shl eax, 3
mov edx, dword ptr [eax + __rwRasterConvTable]
mov dword ptr [esi + 018h], edx
mov al, byte ptr [eax + unk_85c675]
lea ebx, [ecx + 010h]
lea ebp, [ecx + 0Ch]
mov byte ptr [esi + 8], al
movzx ecx, byte ptr [ecx + 020h]
or ecx, edi
push ecx
push ebx
push ebp
call near ptr __rwD3D9CheckRasterSize
mov eax, dword ptr ds:[__RwD3DDevice]
mov edx, dword ptr [eax]
add esp, 0Ch
push eax
call dword ptr [edx + 014h]
mov edx, dword ptr [esi + 018h]
mov al, byte ptr [esi + 9]
push 0
push esi
shr edi, 0Fh
push 0
push edx
mov dl, byte ptr [esi + 0Ah]
not edi
and edi, 1
and dl, 0Fh
test al, 0Fh
mov eax, dword ptr ds:[__RwD3DDevice]
mov ecx, dword ptr [eax]
je short loc_4cba55
neg dl
sbb edx, edx
and edx, 0400h
or edx, 1
push edx
mov edx, dword ptr [ebp]
push edi
push edx
push eax
call dword ptr [ecx + 064h]
jmp short loc_4cba6f
loc_4cba55:
neg dl
sbb edx, edx
and edx, 0400h
or edx, 1
push edx
mov edx, dword ptr [ebx]
push edi
push edx
mov edx, dword ptr [ebp]
push edx
push eax
call dword ptr [ecx + 05Ch]
loc_4cba6f:
cmp eax, 08876017Ch
je short loc_4cbaf0
test eax, eax
jge short loc_4cbae7
mov edx, dword ptr ds:[unk_c9c048]
mov al, byte ptr [esi + 9]
push 0
push esi
push 0
push edx
mov dl, byte ptr [esi + 0Ah]
and dl, 0Fh
test al, 0Fh
mov eax, dword ptr ds:[__RwD3DDevice]
mov ecx, dword ptr [eax]
je short loc_4cbab0
neg dl
sbb edx, edx
and edx, 0400h
push edx
mov edx, dword ptr [ebp]
push edi
push edx
push eax
call dword ptr [ecx + 064h]
jmp short loc_4cbac7
loc_4cbab0:
neg dl
sbb edx, edx
and edx, 0400h
push edx
mov edx, dword ptr [ebx]
push edi
push edx
mov edx, dword ptr [ebp]
push edx
push eax
call dword ptr [ecx + 05Ch]
loc_4cbac7:
test eax, eax
jl short loc_4cbaf0
mov eax, dword ptr ds:[unk_c9c048]
mov cl, byte ptr [eax*4 + unk_b4e7e3]
mov eax, dword ptr [esp + 010h]
mov byte ptr [eax + 023h], cl
mov edx, dword ptr ds:[colorDepth]
mov dword ptr [eax + 014h], edx
loc_4cbae7:
pop edi
pop ebp
mov eax, 1
pop ebx
ret
loc_4cbaf0:
pop edi
pop ebp
xor eax, eax
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
