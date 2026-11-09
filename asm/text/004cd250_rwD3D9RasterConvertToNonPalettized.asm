.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13RwImageCreateiii:near
extern _Z14RwImageDestroyP7RwImage:near
extern _Z21RwImageAllocatePixelsP7RwImage:near
extern sub_4cc0c0:near
extern __RwD3D9RasterExtOffset:byte
extern __rwD3D9ImageGetFromRaster:near
extern __rwD3D9RasterCreate:near
extern __rwD3D9RasterDestroy:near
extern __rwD3D9RasterSetFromImage:near
extern colorDepth:byte
public __rwD3D9RasterConvertToNonPalettized
public loc_4cd2c2
public loc_4cd2c6
public loc_4cd2ec
public loc_4cd31b
public loc_4cd320
public loc_4cd356
.text segment byte public use32 'CODE'
__rwD3D9RasterConvertToNonPalettized:
push ebx
push edi
mov edi, dword ptr [esp + 0Ch]
mov eax, dword ptr [edi + 010h]
mov ecx, dword ptr [edi + 0Ch]
push 020h
push eax
push ecx
call near ptr _Z13RwImageCreateiii
mov ebx, eax
add esp, 0Ch
test ebx, ebx
je near ptr loc_4cd356
mov edx, dword ptr ds:[__RwD3D9RasterExtOffset]
push esi
push ebx
lea esi, [edx + edi*1]
call near ptr _Z21RwImageAllocatePixelsP7RwImage
mov eax, dword ptr [edi]
push 0
push eax
push ebx
call near ptr __rwD3D9ImageGetFromRaster
mov al, byte ptr [esi + 8]
add esp, 010h
test al, al
mov eax, dword ptr ds:[colorDepth]
je short loc_4cd2ec
cmp eax, 010h
movzx ecx, byte ptr [edi + 020h]
jle short loc_4cd2c6
xor eax, eax
mov al, byte ptr [esi + 9]
mov edx, 015h
and eax, 0Fh
call near ptr sub_4cc0c0
test eax, eax
je short loc_4cd2c2
mov esi, 0500h
jmp short loc_4cd320
loc_4cd2c2:
movzx ecx, byte ptr [edi + 020h]
loc_4cd2c6:
xor eax, eax
mov al, byte ptr [esi + 9]
mov edx, 01Ah
and eax, 0Fh
call near ptr sub_4cc0c0
mov esi, eax
neg esi
sbb esi, esi
and esi, 0200h
add esi, 0100h
jmp short loc_4cd320
loc_4cd2ec:
cmp eax, 010h
jle short loc_4cd31b
movzx ecx, byte ptr [edi + 020h]
xor eax, eax
mov al, byte ptr [esi + 9]
mov edx, 016h
and eax, 0Fh
call near ptr sub_4cc0c0
mov esi, eax
neg esi
sbb esi, esi
and esi, 0400h
add esi, 0200h
jmp short loc_4cd320
loc_4cd31b:
mov esi, 0200h
loc_4cd320:
push 0
push edi
push 0
call near ptr __rwD3D9RasterDestroy
xor ecx, ecx
mov cl, byte ptr [edi + 020h]
and ecx, 7
or ecx, esi
or ecx, 09000h
push ecx
push edi
push 0
call near ptr __rwD3D9RasterCreate
push 0
push ebx
push edi
call near ptr __rwD3D9RasterSetFromImage
push ebx
call near ptr _Z14RwImageDestroyP7RwImage
add esp, 028h
pop esi
loc_4cd356:
pop edi
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
