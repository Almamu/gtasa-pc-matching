.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _FullScreenRefreshRateInHz:byte
extern _SelectedMultisamplingLevels:byte
extern _SelectedMultisamplingLevelsNonMask:byte
extern __RwD3DAdapterIndex:byte
extern __RwD3DAdapterType:byte
extern __RwDirect3DObject:byte
extern __imp__GetWindowRect@8:byte
extern _Present:byte
extern unk_c97c3c:byte
extern unk_c9befc:byte
extern unk_c9c044:byte
extern unk_c9c048:byte
extern unk_c9c04c:byte
extern unk_c9c050:byte
extern unk_c9c054:byte
extern unk_c9c058:byte
extern unk_c9c060:byte
extern unk_c9c064:byte
extern unk_c9c068:byte
extern unk_c9c070:byte
extern unk_c9c074:byte
extern _WindowHandle:byte
public _D3D9SetPresentParameters
public loc_7f6cf1
public loc_7f6d18
public loc_7f6d7d
public loc_7f6db3
public loc_7f6db5
public loc_7f6dd7
public loc_7f6dde
public loc_7f6de5
public loc_7f6de7
public loc_7f6e4d
public loc_7f6e53
public loc_7f6e60
public loc_7f6ec7
public loc_7f6f20
public loc_7f6f7f
public loc_7f6fde
public loc_7f6fed
public loc_7f6ffd
public loc_7f701b
public loc_7f706a
public loc_7f7078
public loc_7f707f
public loc_7f70cb
public loc_7f70e4
public loc_7f70f0
.text segment byte public use32 'CODE'
_D3D9SetPresentParameters:
mov al, byte ptr [esp + 8]
sub esp, 010h
push ebx
push esi
push edi
mov ebx, 1
xor edi, edi
db 084h,0C3h ; test bl, al
je short loc_7f6d18
mov eax, dword ptr [esp + 020h]
mov edx, dword ptr ds:[_FullScreenRefreshRateInHz]
mov esi, dword ptr [eax + 0Ch]
mov dword ptr ds:[unk_c9c060], edi
mov dword ptr ds:[unk_c9c04c], ebx
mov ecx, dword ptr [eax + 8]
cmp ecx, edx
mov dword ptr ds:[unk_c9c070], ecx
jb short loc_7f6cf1
mov dword ptr ds:[unk_c9c070], edx
loc_7f6cf1:
mov dword ptr ds:[unk_c9c074], 080000000h
mov ecx, dword ptr [eax]
mov dword ptr ds:[_Present], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr ds:[unk_c9c044], edx
mov dword ptr ds:[unk_c9c058], 2
jmp short loc_7f6d7d
loc_7f6d18:
mov ecx, dword ptr ds:[_WindowHandle]
lea eax, [esp + 0Ch]
push eax
push ecx
mov dword ptr ds:[unk_c9c060], ebx
mov dword ptr ds:[unk_c9c04c], ebx
mov dword ptr ds:[unk_c9c070], edi
mov dword ptr ds:[unk_c9c074], 080000000h
call dword ptr ds:[__imp__GetWindowRect@8]
mov edx, dword ptr [esp + 014h]
mov esi, dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 018h]
sub edx, esi
mov esi, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c9c058], 3
neg edx
sbb edx, edx
sub eax, esi
mov esi, dword ptr [esp + 028h]
inc edx
neg eax
sbb eax, eax
mov dword ptr ds:[_Present], edx
inc eax
mov dword ptr ds:[unk_c9c044], eax
loc_7f6d7d:
cmp esi, 016h
jne short loc_7f6db3
mov edx, dword ptr ds:[unk_c9c060]
mov eax, dword ptr ds:[__RwDirect3DObject]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov ecx, dword ptr [eax]
push 015h
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 024h]
xor ecx, ecx
test eax, eax
setl cl
add ecx, 015h
mov eax, ecx
jmp short loc_7f6db5
loc_7f6db3:
mov eax, esi
loc_7f6db5:
mov dword ptr ds:[unk_c9c048], eax
add eax, -015h
cmp eax, 0Eh
mov dword ptr ds:[unk_c9c064], ebx
db 077h,01Dh ; ja 0x7f6de5
xor edx, edx
db 08Ah,090h ; mov dl, byte ptr [eax + 0x7f70f0]
dd offset loc_7f70f0
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x7f70e4]
dd offset loc_7f70e4
loc_7f6dd7:
mov eax, 020h
jmp short loc_7f6de7
loc_7f6dde:
mov eax, 010h
jmp short loc_7f6de7
loc_7f6de5:
xor eax, eax
loc_7f6de7:
cmp eax, 020h
mov dword ptr ds:[unk_c9befc], eax
jne short loc_7f6e53
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 04Bh
push ebx
mov ecx, dword ptr [eax]
push 2
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 028h]
test eax, eax
jne near ptr loc_7f6ec7
mov edx, dword ptr ds:[unk_c9c048]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 04Bh
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov ecx, dword ptr [eax]
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 030h]
test eax, eax
jne near ptr loc_7f6ec7
mov dword ptr ds:[unk_c9c068], 04Bh
loc_7f6e4d:
mov dword ptr ds:[unk_c97c3c], ebx
loc_7f6e53:
cmp dword ptr ds:[unk_c9befc], 010h
jne near ptr loc_7f6ffd
loc_7f6e60:
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 049h
push ebx
mov ecx, dword ptr [eax]
push 2
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 028h]
test eax, eax
jne near ptr loc_7f6fed
mov edx, dword ptr ds:[unk_c9c048]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 049h
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov ecx, dword ptr [eax]
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 030h]
test eax, eax
jne near ptr loc_7f6fed
mov dword ptr ds:[unk_c9c068], 049h
mov dword ptr ds:[unk_c97c3c], ebx
jmp near ptr loc_7f6ffd
loc_7f6ec7:
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 04Fh
push ebx
mov ecx, dword ptr [eax]
push 2
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 028h]
test eax, eax
jne short loc_7f6f20
mov edx, dword ptr ds:[unk_c9c048]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 04Fh
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov ecx, dword ptr [eax]
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 030h]
test eax, eax
jne short loc_7f6f20
mov dword ptr ds:[unk_c9c068], 04Fh
jmp near ptr loc_7f6e4d
loc_7f6f20:
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 047h
push ebx
mov ecx, dword ptr [eax]
push 2
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 028h]
test eax, eax
jne short loc_7f6f7f
mov edx, dword ptr ds:[unk_c9c048]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 047h
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov ecx, dword ptr [eax]
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 030h]
test eax, eax
jne short loc_7f6f7f
mov dword ptr ds:[unk_c9c068], 047h
mov dword ptr ds:[unk_c97c3c], edi
jmp near ptr loc_7f6e53
loc_7f6f7f:
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 04Dh
push ebx
mov ecx, dword ptr [eax]
push 2
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 028h]
test eax, eax
jne short loc_7f6fde
mov edx, dword ptr ds:[unk_c9c048]
mov eax, dword ptr ds:[__RwDirect3DObject]
push 04Dh
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
mov ecx, dword ptr [eax]
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 030h]
test eax, eax
jne short loc_7f6fde
mov dword ptr ds:[unk_c9c068], 04Dh
mov dword ptr ds:[unk_c97c3c], edi
jmp near ptr loc_7f6e53
loc_7f6fde:
mov dword ptr ds:[unk_c9befc], 010h
jmp near ptr loc_7f6e60
loc_7f6fed:
mov dword ptr ds:[unk_c9c068], 050h
mov dword ptr ds:[unk_c97c3c], edi
loc_7f6ffd:
mov ecx, dword ptr ds:[_SelectedMultisamplingLevels]
mov dword ptr ds:[unk_c9c050], edi
cmp ecx, ebx
mov dword ptr ds:[unk_c9c054], edi
ja short loc_7f701b
cmp dword ptr ds:[_SelectedMultisamplingLevelsNonMask], ebx
jbe short loc_7f7078
loc_7f701b:
lea esi, [esp + 024h]
mov eax, dword ptr ds:[__RwDirect3DObject]
push esi
push ecx
mov ecx, dword ptr ds:[unk_c9c060]
mov dword ptr [esp + 02Ch], edi
push ecx
mov ecx, dword ptr ds:[unk_c9c048]
mov edx, dword ptr [eax]
push ecx
mov ecx, dword ptr ds:[__RwD3DAdapterType]
push ecx
mov ecx, dword ptr ds:[__RwD3DAdapterIndex]
push ecx
push eax
call dword ptr [edx + 02Ch]
test eax, eax
jl short loc_7f707f
mov eax, dword ptr [esp + 024h]
cmp eax, edi
jbe short loc_7f707f
mov edx, dword ptr ds:[_SelectedMultisamplingLevels]
dec eax
mov dword ptr ds:[unk_c9c050], edx
mov dword ptr ds:[unk_c9c054], eax
loc_7f706a:
cmp dword ptr ds:[unk_c9c050], edi
je short loc_7f7078
mov dword ptr ds:[unk_c9c058], ebx
loc_7f7078:
pop edi
pop esi
pop ebx
add esp, 010h
ret
loc_7f707f:
lea edx, [esp + 024h]
mov eax, dword ptr ds:[__RwDirect3DObject]
push edx
mov edx, dword ptr ds:[unk_c9c060]
push ebx
push edx
mov edx, dword ptr ds:[unk_c9c048]
mov dword ptr [esp + 030h], edi
mov ecx, dword ptr [eax]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 02Ch]
test eax, eax
jl short loc_7f706a
mov ecx, dword ptr [esp + 024h]
cmp ecx, edi
jbe short loc_7f706a
mov eax, dword ptr ds:[_SelectedMultisamplingLevelsNonMask]
add eax, -2
dec ecx
cmp eax, ecx
jbe short loc_7f70cb
mov eax, ecx
loc_7f70cb:
pop edi
mov dword ptr ds:[unk_c9c050], ebx
mov dword ptr ds:[unk_c9c058], ebx
pop esi
mov dword ptr ds:[unk_c9c054], eax
pop ebx
add esp, 010h
ret
nop
loc_7f70e4:
dd offset loc_7f6dd7
dd offset loc_7f6dde
dd offset loc_7f6de5
loc_7f70f0:
db 00h,00h,01h,01h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
.text ends
end
