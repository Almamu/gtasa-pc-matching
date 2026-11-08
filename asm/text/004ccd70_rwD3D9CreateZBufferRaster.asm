.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __RwD3DDevice:byte
extern __imp__GetClientRect@8:byte
extern __rwD3D9CheckValid??Format:near
extern unk_c97c2c:byte
extern unk_c9befc:byte
extern unk_c9c050:byte
extern unk_c9c054:byte
extern _WindowHandle:byte
public _rwD3D9CreateZBufferRaster
public loc_4ccd93
public loc_4ccdaf
public loc_4ccdc6
public loc_4ccdda
public loc_4ccddd
public loc_4cce0d
public loc_4cce16
public loc_4cce56
.text segment byte public use32 'CODE'
_rwD3D9CreateZBufferRaster:
mov eax, dword ptr ds:[unk_c9befc]
sub esp, 010h
cmp eax, 010h
jne short loc_4ccd93
push 049h
call near ptr __rwD3D9CheckValid??Format
add esp, 4
neg eax
sbb eax, eax
and eax, 0FFFFFFF9h
add eax, 050h
jmp short loc_4ccdda
loc_4ccd93:
cmp eax, 020h
jne short loc_4ccddd
push 04Bh
call near ptr __rwD3D9CheckValid??Format
add esp, 4
test eax, eax
je short loc_4ccdaf
mov dword ptr [esi + 018h], 04Bh
jmp short loc_4ccddd
loc_4ccdaf:
push 04Fh
call near ptr __rwD3D9CheckValid??Format
add esp, 4
test eax, eax
je short loc_4ccdc6
mov dword ptr [esi + 018h], 04Fh
jmp short loc_4ccddd
loc_4ccdc6:
push 047h
call near ptr __rwD3D9CheckValid??Format
add esp, 4
neg eax
sbb eax, eax
and eax, 0FFFFFFFAh
add eax, 04Dh
loc_4ccdda:
mov dword ptr [esi + 018h], eax
loc_4ccddd:
db 08Dh,044h,024h,00h ; lea eax, [esp]
mov byte ptr [esi + 8], 0
mov ecx, dword ptr ds:[_WindowHandle]
push eax
push ecx
call dword ptr ds:[__imp__GetClientRect@8]
mov edx, dword ptr [esp + 8]
cmp edx, dword ptr [edi + 0Ch]
jne short loc_4cce16
mov eax, dword ptr [esp + 0Ch]
cmp eax, dword ptr [edi + 010h]
jne short loc_4cce16
mov ecx, dword ptr ds:[unk_c97c2c]
mov dword ptr [esi], ecx
loc_4cce0d:
mov eax, 1
add esp, 010h
ret
loc_4cce16:
mov eax, dword ptr ds:[__RwD3DDevice]
mov edx, dword ptr [eax]
push eax
call dword ptr [edx + 014h]
mov edx, dword ptr ds:[unk_c9c054]
mov eax, dword ptr ds:[__RwD3DDevice]
mov ecx, dword ptr [eax]
push 0
push esi
push 0
push edx
mov edx, dword ptr ds:[unk_c9c050]
push edx
mov edx, dword ptr [esi + 018h]
push edx
mov edx, dword ptr [edi + 010h]
push edx
mov edx, dword ptr [edi + 0Ch]
push edx
push eax
call dword ptr [ecx + 074h]
cmp eax, 08876017Ch
je short loc_4cce56
test eax, eax
jge short loc_4cce0d
loc_4cce56:
xor eax, eax
add esp, 010h
ret
db 090h,090h,090h,090h
.text ends
end
