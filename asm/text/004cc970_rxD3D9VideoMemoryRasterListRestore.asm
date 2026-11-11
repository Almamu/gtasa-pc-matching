.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _VideoMemoryRasters:byte
extern __RwD3D9RasterExtOffset:byte
extern __RwD3DDevice:byte
extern __imp__GetClientRect@8:byte
extern __rwD3D9CheckValid??Format:near
extern __rwD3D9PixelFormatInfo:byte
extern _Present:byte
extern unk_b4e7e1:byte
extern unk_b4e7e3:byte
extern unk_c97c2c:byte
extern unk_c9bee4:byte
extern unk_c9bee8:byte
extern unk_c9befc:byte
extern unk_c9c044:byte
extern unk_c9c048:byte
extern unk_c9c050:byte
extern unk_c9c054:byte
extern unk_c9c068:byte
extern _WindowHandle:byte
public __rxD3D9VideoMemoryRasterListRestore
public loc_4cc990
public loc_4cc9be
public loc_4cca01
public loc_4cca29
public loc_4cca78
public loc_4cca93
public loc_4ccadf
public loc_4ccaf7
public loc_4ccb1e
public loc_4ccb48
public loc_4ccb64
public loc_4ccb7b
public loc_4ccb8f
public loc_4ccb92
public loc_4ccba1
public loc_4ccbb0
public loc_4ccbdb
public loc_4ccc11
public loc_4ccca8
public loc_4cccc9
public loc_4cccea
public loc_4ccd0a
public loc_4ccd23
public loc_4ccd2f
public loc_4ccd47
public loc_4ccd50
.text segment byte public use32 'CODE'
__rxD3D9VideoMemoryRasterListRestore:
sub esp, 060h
mov eax, dword ptr ds:[_VideoMemoryRasters]
push ebx
mov ecx, 1
xor ebx, ebx
test eax, eax
mov dword ptr [esp + 4], ecx
db 0Fh,084h,0BBh,03h,00h,00h ; je 0x4ccd47
push ebp
push esi
push edi
nop
loc_4cc990:
mov esi, dword ptr [eax]
mov edx, dword ptr [eax + 4]
cmp dword ptr [esi], esi
mov ecx, dword ptr ds:[__RwD3D9RasterExtOffset]
lea ebp, [ecx + esi*1]
mov dword ptr [esp + 014h], edx
db 0Fh,085h,079h,03h,00h,00h ; jne 0x4ccd23
movzx eax, byte ptr [esi + 020h]
cmp eax, 5
db 0Fh,087h,06Ch,03h,00h,00h ; ja 0x4ccd23
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4ccd50]
dd offset loc_4ccd50
loc_4cc9be:
xor eax, eax
mov ah, byte ptr [esi + 023h]
test ah, 060h
jne short loc_4cca01
mov ecx, dword ptr [ebp + 018h]
cmp ecx, 046h
jl near ptr loc_4ccd23
cmp ecx, 050h
jg near ptr loc_4ccd23
mov eax, dword ptr ds:[__RwD3DDevice]
mov edx, dword ptr [eax]
push 0
push ebp
push 0
push ecx
mov ecx, dword ptr [esi + 010h]
push 2
push 1
push ecx
mov ecx, dword ptr [esi + 0Ch]
push ecx
push eax
call dword ptr [edx + 05Ch]
mov ebx, eax
jmp near ptr loc_4ccd23
loc_4cca01:
mov ebp, dword ptr [ebp + 4]
test ebp, ebp
je near ptr loc_4ccd23
mov ecx, dword ptr [ebp + 0400h]
mov eax, dword ptr ds:[__RwD3DDevice]
mov edx, dword ptr [eax]
push ebp
push ecx
push eax
call dword ptr [edx + 011Ch]
mov ebx, eax
jmp near ptr loc_4ccd23
loc_4cca29:
cmp dword ptr [ebp], 0
jne near ptr loc_4ccd23
mov al, byte ptr [ebp + 9]
xor edx, edx
mov dh, byte ptr [esi + 023h]
push 0
push ebp
push 0
mov edi, edx
mov edx, dword ptr [ebp + 018h]
shr edi, 0Fh
push edx
mov dl, byte ptr [ebp + 0Ah]
not edi
and edi, 1
and dl, 0Fh
test al, 0Fh
mov eax, dword ptr ds:[__RwD3DDevice]
mov ecx, dword ptr [eax]
je short loc_4cca78
neg dl
sbb edx, edx
and edx, 0400h
or edx, 1
push edx
mov edx, dword ptr [esi + 0Ch]
push edi
push edx
push eax
call dword ptr [ecx + 064h]
jmp short loc_4cca93
loc_4cca78:
neg dl
sbb edx, edx
and edx, 0400h
or edx, 1
push edx
mov edx, dword ptr [esi + 010h]
push edi
push edx
mov edx, dword ptr [esi + 0Ch]
push edx
push eax
call dword ptr [ecx + 05Ch]
loc_4cca93:
mov ebx, eax
test ebx, ebx
jge near ptr loc_4ccd2f
cmp ebx, 08876017Ch
je near ptr loc_4ccd23
mov edx, dword ptr ds:[unk_c9c048]
mov al, byte ptr [ebp + 9]
push 0
push ebp
push 0
push edx
mov dl, byte ptr [ebp + 0Ah]
and dl, 0Fh
test al, 0Fh
mov eax, dword ptr ds:[__RwD3DDevice]
mov ecx, dword ptr [eax]
je short loc_4ccadf
neg dl
sbb edx, edx
and edx, 0400h
push edx
mov edx, dword ptr [esi + 0Ch]
push edi
push edx
push eax
call dword ptr [ecx + 064h]
jmp short loc_4ccaf7
loc_4ccadf:
neg dl
sbb edx, edx
and edx, 0400h
push edx
mov edx, dword ptr [esi + 010h]
push edi
push edx
mov edx, dword ptr [esi + 0Ch]
push edx
push eax
call dword ptr [ecx + 05Ch]
loc_4ccaf7:
mov ebx, eax
mov eax, dword ptr ds:[unk_c9c048]
mov cl, byte ptr [eax*4 + unk_b4e7e3]
mov byte ptr [esi + 023h], cl
mov edx, dword ptr ds:[unk_c9c048]
movzx eax, byte ptr [edx*4 + unk_b4e7e1]
mov dword ptr [esi + 014h], eax
jmp near ptr loc_4ccd0a
loc_4ccb1e:
cmp dword ptr [ebp], 0
jne near ptr loc_4ccbdb
mov eax, dword ptr ds:[unk_c9befc]
cmp eax, 010h
jne short loc_4ccb48
push 049h
call near ptr __rwD3D9CheckValid??Format
add esp, 4
neg eax
sbb eax, eax
and eax, 0FFFFFFF9h
add eax, 050h
jmp short loc_4ccb8f
loc_4ccb48:
cmp eax, 020h
jne short loc_4ccb92
push 04Bh
call near ptr __rwD3D9CheckValid??Format
add esp, 4
test eax, eax
je short loc_4ccb64
mov dword ptr [ebp + 018h], 04Bh
jmp short loc_4ccb92
loc_4ccb64:
push 04Fh
call near ptr __rwD3D9CheckValid??Format
add esp, 4
test eax, eax
je short loc_4ccb7b
mov dword ptr [ebp + 018h], 04Fh
jmp short loc_4ccb92
loc_4ccb7b:
push 047h
call near ptr __rwD3D9CheckValid??Format
add esp, 4
neg eax
sbb eax, eax
and eax, 0FFFFFFFAh
add eax, 04Dh
loc_4ccb8f:
mov dword ptr [ebp + 018h], eax
loc_4ccb92:
mov eax, dword ptr [esi + 010h]
cmp eax, 1
mov edx, 1
jl short loc_4ccba1
mov edx, eax
loc_4ccba1:
mov esi, dword ptr [esi + 0Ch]
cmp esi, 1
mov ecx, 1
jl short loc_4ccbb0
mov ecx, esi
loc_4ccbb0:
mov edi, dword ptr ds:[unk_c9c054]
mov eax, dword ptr ds:[__RwD3DDevice]
mov esi, dword ptr [eax]
push 0
push ebp
push 0
push edi
mov edi, dword ptr ds:[unk_c9c050]
push edi
mov edi, dword ptr [ebp + 018h]
push edi
push edx
push ecx
push eax
call dword ptr [esi + 074h]
mov ebx, eax
jmp near ptr loc_4ccd23
loc_4ccbdb:
mov edx, dword ptr ds:[_WindowHandle]
lea ecx, [esp + 018h]
push ecx
push edx
call dword ptr ds:[__imp__GetClientRect@8]
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esi + 0Ch], eax
mov dword ptr [esi + 010h], ecx
mov edx, dword ptr ds:[unk_c97c2c]
mov dword ptr [ebp], edx
mov eax, dword ptr ds:[unk_c9c068]
mov dword ptr [ebp + 018h], eax
jmp near ptr loc_4ccd23
loc_4ccc11:
mov eax, dword ptr [ebp + 01Ch]
test eax, eax
je near ptr loc_4ccca8
mov eax, dword ptr [ebp + 020h]
mov ecx, 0Eh
mov esi, offset _Present
lea edi, [esp + 038h]
rep movsd
lea ecx, [esp + 028h]
push ecx
push eax
mov dword ptr [esp + 05Ch], eax
call dword ptr ds:[__imp__GetClientRect@8]
mov edi, dword ptr [esp + 030h]
mov esi, dword ptr [esp + 034h]
xor edx, edx
test edi, edi
sete dl
xor eax, eax
test esi, esi
sete al
lea esi, [ebp + 01Ch]
push esi
mov dword ptr [esi], 0
mov dword ptr [esp + 03Ch], edx
lea edx, [esp + 03Ch]
push edx
mov dword ptr [esp + 044h], eax
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr [esp + 064h], 0
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 034h]
test eax, eax
jne near ptr loc_4ccd23
mov esi, dword ptr [esi]
mov eax, dword ptr [esi]
push ebp
push 0
push 0
push esi
call dword ptr [eax + 014h]
mov ebx, eax
mov eax, dword ptr [ebp]
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 8]
mov edx, dword ptr [esp + 040h]
mov dword ptr [ebp + 018h], edx
jmp short loc_4ccd23
loc_4ccca8:
mov edi, dword ptr ds:[unk_c9bee4]
test edi, edi
je short loc_4cccc9
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr ds:[_Present]
cmp eax, ecx
je short loc_4cccc9
imul eax, ecx
xor edx, edx
div edi
mov dword ptr [esi + 0Ch], eax
loc_4cccc9:
mov edi, dword ptr ds:[unk_c9bee8]
test edi, edi
je short loc_4cccea
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr ds:[unk_c9c044]
cmp eax, ecx
je short loc_4cccea
imul eax, ecx
xor edx, edx
div edi
mov dword ptr [esi + 010h], eax
loc_4cccea:
mov eax, dword ptr ds:[unk_c9c048]
movzx ecx, byte ptr [eax*4 + unk_b4e7e1]
mov dword ptr [esi + 014h], ecx
mov edx, dword ptr ds:[unk_c9c048]
mov al, byte ptr [edx*4 + unk_b4e7e3]
mov byte ptr [esi + 023h], al
loc_4ccd0a:
mov ecx, dword ptr ds:[unk_c9c048]
mov dword ptr [ebp + 018h], ecx
mov edx, dword ptr ds:[unk_c9c048]
mov al, byte ptr [edx*4 + __rwD3D9PixelFormatInfo]
mov byte ptr [ebp + 8], al
loc_4ccd23:
test ebx, ebx
jge short loc_4ccd2f
mov dword ptr [esp + 010h], 0
loc_4ccd2f:
mov eax, dword ptr [esp + 014h]
test eax, eax
db 0Fh,085h,055h,0FCh,0FFh,0FFh ; jne 0x4cc990
mov eax, dword ptr [esp + 010h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 060h
ret
loc_4ccd47:
mov eax, ecx
pop ebx
add esp, 060h
ret
mov edi, edi
loc_4ccd50:
dd offset loc_4cc9be
dd offset loc_4ccb1e
dd offset loc_4ccc11
dd offset loc_4ccd23
dd offset loc_4cc9be
dd offset loc_4cca29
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
