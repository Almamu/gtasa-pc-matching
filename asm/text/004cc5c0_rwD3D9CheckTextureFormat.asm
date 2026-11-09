.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __RwD3D9RasterExtOffset:byte
extern __rwD3D9CheckAutoMipmapGenCameraTextureFormat:near
extern __rwD3D9CheckAutoMipmapGenTextureFormat:near
extern __rwD3D9CheckValidCameraTextureFormat:near
extern __rwD3D9CheckValidTextureFormat:near
extern __rwD3D9CheckValidZBufferTextureFormat:near
extern __rwRasterConvTable:byte
extern colorDepth:byte
extern unk_85c674:byte
extern unk_b4e7e2:byte
extern unk_c9befc:byte
extern unk_c9bf3c:byte
extern unk_c9c048:byte
public sub_4cc5c0
public loc_4cc5ef
public loc_4cc632
public loc_4cc644
public loc_4cc672
public loc_4cc680
public loc_4cc69c
public loc_4cc6e3
public loc_4cc6ec
public loc_4cc724
public loc_4cc73f
public loc_4cc7a1
public loc_4cc7b7
public loc_4cc7bf
public loc_4cc7dc
public loc_4cc805
public loc_4cc808
public loc_4cc85e
public loc_4cc88c
public loc_4cc8bb
public loc_4cc8eb
public loc_4cc8f7
public loc_4cc921
public loc_4cc92d
public loc_4cc934
public loc_4cc945
public loc_4cc94c
.text segment byte public use32 'CODE'
sub_4cc5c0:
push ebx
mov ebx, eax
mov al, bl
and al, 7
push ebp
push esi
mov byte ptr [edi + 020h], al
movzx eax, al
mov esi, ebx
mov cl, bl
and cl, 0F8h
and esi, 0FF00h
cmp eax, 5
mov byte ptr [edi + 021h], cl
db 0Fh,087h,05Dh,03h,00h,00h ; ja 0x4cc945
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4cc94c]
dd offset loc_4cc94c
loc_4cc5ef:
mov ebp, esi
and ebp, 0F00h
jne near ptr loc_4cc69c
test esi, 02000h
je short loc_4cc644
push 029h
call near ptr __rwD3D9CheckValidTextureFormat
add esp, 4
test eax, eax
je near ptr loc_4cc945
mov al, byte ptr ds:[unk_c9bf3c]
test al, al
jns short loc_4cc632
or esi, 0500h
mov dword ptr [edi + 014h], 8
jmp near ptr loc_4cc73f
loc_4cc632:
or esi, 0600h
mov dword ptr [edi + 014h], 8
jmp near ptr loc_4cc73f
loc_4cc644:
mov eax, dword ptr ds:[colorDepth]
mov ebp, 010h
cmp eax, ebp
jle short loc_4cc680
push 015h
call near ptr __rwD3D9CheckValidTextureFormat
add esp, 4
test eax, eax
je short loc_4cc680
or esi, 0500h
mov dword ptr [edi + 014h], 020h
jmp near ptr loc_4cc73f
loc_4cc672:
or esi, 0100h
mov dword ptr [edi + 014h], ebp
jmp near ptr loc_4cc73f
loc_4cc680:
push 01Ah
call near ptr __rwD3D9CheckValidTextureFormat
add esp, 4
test eax, eax
je short loc_4cc672
or esi, 0300h
mov dword ptr [edi + 014h], ebp
jmp near ptr loc_4cc73f
loc_4cc69c:
test esi, 04000h
jne near ptr loc_4cc945
test esi, 02000h
je short loc_4cc6ec
push 029h
call near ptr __rwD3D9CheckValidTextureFormat
add esp, 4
test eax, eax
je near ptr loc_4cc945
cmp ebp, 0600h
je short loc_4cc6e3
cmp ebp, 0500h
jne near ptr loc_4cc945
mov al, byte ptr ds:[unk_c9bf3c]
test al, al
jns near ptr loc_4cc945
loc_4cc6e3:
mov dword ptr [edi + 014h], 8
jmp short loc_4cc73f
loc_4cc6ec:
mov ebp, esi
shr ebp, 8
and ebp, 0Fh
shl ebp, 3
mov eax, dword ptr [ebp + __rwRasterConvTable]
cmp eax, 046h
jl short loc_4cc724
cmp eax, 050h
jg short loc_4cc724
push eax
call near ptr __rwD3D9CheckValidZBufferTextureFormat
add esp, 4
test eax, eax
je near ptr loc_4cc945
movzx edx, byte ptr [ebp + unk_85c674]
mov dword ptr [edi + 014h], edx
jmp short loc_4cc73f
loc_4cc724:
push eax
call near ptr __rwD3D9CheckValidTextureFormat
add esp, 4
test eax, eax
je near ptr loc_4cc945
movzx eax, byte ptr [ebp + unk_85c674]
mov dword ptr [edi + 014h], eax
loc_4cc73f:
test esi, 02000h
jne near ptr loc_4cc934
and ebx, 09000h
cmp ebx, 09000h
jne near ptr loc_4cc934
mov ecx, esi
shr ecx, 8
and ecx, 0Fh
mov edx, dword ptr [ecx*8 + __rwRasterConvTable]
push edx
call near ptr __rwD3D9CheckAutoMipmapGenTextureFormat
add esp, 4
test eax, eax
je near ptr loc_4cc934
mov eax, dword ptr ds:[__RwD3D9RasterExtOffset]
mov cl, byte ptr [eax + edi*1 + 0Ah]
and cl, 0F1h
or cl, 1
mov byte ptr [eax + edi*1 + 0Ah], cl
mov ecx, esi
pop esi
shr ecx, 8
pop ebp
mov byte ptr [edi + 023h], cl
mov eax, 1
pop ebx
ret
loc_4cc7a1:
test esi, 0F00h
jne short loc_4cc7dc
mov eax, dword ptr ds:[colorDepth]
mov ebp, 010h
cmp eax, ebp
jne short loc_4cc7bf
loc_4cc7b7:
or esi, 0200h
jmp short loc_4cc805
loc_4cc7bf:
push 016h
call near ptr __rwD3D9CheckValidCameraTextureFormat
add esp, 4
test eax, eax
je short loc_4cc7b7
or esi, 0600h
mov dword ptr [edi + 014h], 020h
jmp short loc_4cc808
loc_4cc7dc:
mov eax, esi
shr eax, 8
and eax, 0Fh
shl eax, 3
mov edx, dword ptr [eax + __rwRasterConvTable]
movzx ebp, byte ptr [eax + unk_85c674]
push edx
call near ptr __rwD3D9CheckValidCameraTextureFormat
add esp, 4
test eax, eax
je near ptr loc_4cc945
loc_4cc805:
mov dword ptr [edi + 014h], ebp
loc_4cc808:
and ebx, 09000h
cmp ebx, 09000h
jne near ptr loc_4cc934
mov eax, esi
shr eax, 8
and eax, 0Fh
mov ecx, dword ptr [eax*8 + __rwRasterConvTable]
push ecx
call near ptr __rwD3D9CheckAutoMipmapGenCameraTextureFormat
add esp, 4
test eax, eax
je near ptr loc_4cc934
mov eax, dword ptr ds:[__RwD3D9RasterExtOffset]
mov dl, byte ptr [eax + edi*1 + 0Ah]
and dl, 0F1h
mov ecx, esi
pop esi
or dl, 1
mov byte ptr [eax + edi*1 + 0Ah], dl
shr ecx, 8
pop ebp
mov byte ptr [edi + 023h], cl
mov eax, 1
pop ebx
ret
loc_4cc85e:
test esi, 0F00h
jne short loc_4cc88c
mov eax, dword ptr ds:[unk_c9c048]
movzx esi, word ptr [eax*4 + unk_b4e7e2]
mov eax, dword ptr ds:[colorDepth]
mov ecx, esi
pop esi
shr ecx, 8
pop ebp
mov dword ptr [edi + 014h], eax
mov byte ptr [edi + 023h], cl
mov eax, 1
pop ebx
ret
loc_4cc88c:
mov ecx, dword ptr ds:[unk_c9c048]
movzx edx, word ptr [ecx*4 + unk_b4e7e2]
cmp edx, esi
jne near ptr loc_4cc945
mov eax, dword ptr ds:[colorDepth]
mov ecx, esi
pop esi
shr ecx, 8
pop ebp
mov dword ptr [edi + 014h], eax
mov byte ptr [edi + 023h], cl
mov eax, 1
pop ebx
ret
loc_4cc8bb:
mov eax, esi
and eax, 0F00h
jne short loc_4cc8f7
mov eax, dword ptr ds:[unk_c9befc]
mov ebp, 010h
cmp eax, ebp
jne short loc_4cc8eb
mov esi, 0700h
mov ecx, esi
pop esi
mov dword ptr [edi + 014h], ebp
shr ecx, 8
pop ebp
mov byte ptr [edi + 023h], cl
mov eax, 1
pop ebx
ret
loc_4cc8eb:
cmp eax, 020h
jne short loc_4cc934
mov esi, 0900h
jmp short loc_4cc92d
loc_4cc8f7:
cmp eax, 0700h
mov ecx, dword ptr ds:[unk_c9befc]
jne short loc_4cc921
mov ebp, 010h
cmp ecx, ebp
jne short loc_4cc921
mov ecx, esi
pop esi
mov dword ptr [edi + 014h], ebp
shr ecx, 8
pop ebp
mov byte ptr [edi + 023h], cl
mov eax, 1
pop ebx
ret
loc_4cc921:
cmp eax, 0900h
jne short loc_4cc945
cmp ecx, 020h
jne short loc_4cc945
loc_4cc92d:
mov dword ptr [edi + 014h], 020h
loc_4cc934:
mov ecx, esi
pop esi
shr ecx, 8
pop ebp
mov byte ptr [edi + 023h], cl
mov eax, 1
pop ebx
ret
loc_4cc945:
pop esi
pop ebp
xor eax, eax
pop ebx
ret
nop
loc_4cc94c:
dd offset loc_4cc5ef
dd offset loc_4cc8bb
dd offset loc_4cc85e
dd offset loc_4cc945
dd offset loc_4cc5ef
dd offset loc_4cc7a1
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
