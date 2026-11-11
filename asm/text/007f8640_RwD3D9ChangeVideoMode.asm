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
extern _D3D9SetPresentParameters:near
extern _DisplayModes:byte
extern _NumDisplayModes:byte
extern _SystemStarted:byte
extern __RwD3D9CurrentModeIndex:byte
extern __RwD3DDevice:byte
extern __imp__AdjustWindowRectEx@16:byte
extern __imp__GetClientRect@8:byte
extern __imp__GetMenu@4:byte
extern __imp__GetWindowLongA@8:byte
extern __imp__SetWindowLongA@12:byte
extern __imp__SetWindowPos@28:byte
extern __rwD3D9DynamicVertexBufferRestore:near
extern __rwD3D9Im2DRenderOpen:near
extern __rwD3D9Im3DRenderOpen:near
extern __rwD3D9RenderStateReset:near
extern colorDepth:byte
extern _Present:byte
extern unk_c97bd4:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c9bee4:byte
extern unk_c9bee8:byte
extern unk_c9beec:byte
extern unk_c9bef0:byte
extern unk_c9bef8:byte
extern unk_c9c044:byte
extern unk_c9c060:byte
extern _WindowHandle:byte
public _RwD3D9ChangeVideoMode
public loc_7f8736
public loc_7f877c
public loc_7f8795
public loc_7f8797
public loc_7f87a2
public loc_7f87af
public loc_7f87dd
public loc_7f883f
public loc_7f8883
public loc_7f8891
public loc_7f88ad
public loc_7f8902
public loc_7f8909
public loc_7f8910
public loc_7f8912
public loc_7f89a6
public loc_7f8a5f
public loc_7f8a6c
public loc_7f8a78
.text segment byte public use32 'CODE'
_RwD3D9ChangeVideoMode:
mov eax, dword ptr ds:[_SystemStarted]
sub esp, 048h
test eax, eax
push ebx
push ebp
push esi
push edi
db 0Fh,084h,0Bh,04h,00h,00h ; je 0x7f8a5f
mov ebp, dword ptr [esp + 05Ch]
test ebp, ebp
db 0Fh,08Ch,0FFh,03h,00h,00h ; jl 0x7f8a5f
cmp ebp, dword ptr ds:[_NumDisplayModes]
db 0Fh,08Dh,0F3h,03h,00h,00h ; jge 0x7f8a5f
cmp dword ptr ds:[__RwD3D9CurrentModeIndex], ebp
db 0Fh,084h,0E7h,03h,00h,00h ; je 0x7f8a5f
mov ecx, 0Eh
mov esi, offset _Present
lea edi, [esp + 020h]
rep movsd
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0Ch]
mov edx, dword ptr ds:[_DisplayModes]
mov ecx, dword ptr ds:[unk_c97bd4]
lea ebx, [ebp + ebp*4]
push ecx
shl ebx, 2
lea eax, [ebx + edx*1]
mov edx, dword ptr [ebx + edx*1 + 010h]
push edx
push eax
call near ptr _D3D9SetPresentParameters
mov eax, dword ptr ds:[__RwD3DDevice]
add esp, 0Ch
mov ecx, dword ptr [eax]
push offset _Present
push eax
call dword ptr [ecx + 040h]
xor edi, edi
cmp eax, edi
jl near ptr loc_7f87af
mov eax, dword ptr ds:[__RwD3DDevice]
push offset unk_c97c30
push edi
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 098h]
mov eax, dword ptr ds:[unk_c97c30]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 8]
mov eax, dword ptr ds:[__RwD3DDevice]
push offset unk_c97c2c
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 0A0h]
mov eax, dword ptr ds:[unk_c97c2c]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 8]
call near ptr __rxD3D9VideoMemoryRasterListRestore
test eax, eax
je short loc_7f8795
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f8795
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
cmp eax, edi
jle short loc_7f877c
loc_7f8736:
mov ecx, dword ptr ds:[LightsCache]
mov eax, dword ptr ds:[__RwD3DDevice]
add ecx, edi
mov edx, dword ptr [eax]
push ecx
push esi
push eax
call dword ptr [edx + 0CCh]
mov ecx, dword ptr ds:[LightsCache]
mov eax, dword ptr ds:[__RwD3DDevice]
mov ecx, dword ptr [edi + ecx*1 + 068h]
mov edx, dword ptr [eax]
push ecx
push esi
push eax
call dword ptr [edx + 0D4h]
mov ecx, dword ptr ds:[MaxNumLights]
inc esi
add edi, 06Ch
cmp esi, ecx
jl short loc_7f8736
xor edi, edi
test eax, eax
jl short loc_7f8795
loc_7f877c:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f8795
call near ptr __rwD3D9Im3DRenderOpen
test eax, eax
je short loc_7f8795
mov esi, 1
jmp short loc_7f8797
loc_7f8795:
xor esi, esi
loc_7f8797:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
cmp eax, edi
je short loc_7f87a2
call eax
loc_7f87a2:
cmp esi, edi
jne near ptr loc_7f88ad
call near ptr _D3D9DeviceReleaseVideoMemory
loc_7f87af:
mov eax, dword ptr ds:[__RwD3DDevice]
mov ecx, 0Eh
lea esi, [esp + 020h]
mov edi, offset _Present
rep movsd
mov edx, dword ptr [eax]
push offset _Present
push eax
call dword ptr [edx + 040h]
test eax, eax
jge short loc_7f87dd
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 048h
ret
loc_7f87dd:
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
je short loc_7f8891
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f8891
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f8883
xor edi, edi
loc_7f883f:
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
jl short loc_7f883f
test eax, eax
jl short loc_7f8891
loc_7f8883:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f8891
call near ptr __rwD3D9Im3DRenderOpen
loc_7f8891:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
db 0Fh,084h,0C1h,01h,00h,00h ; je 0x7f8a5f
call eax
pop edi
pop esi
pop ebp
mov eax, 1
pop ebx
add esp, 048h
ret
loc_7f88ad:
mov eax, dword ptr ds:[_DisplayModes]
mov dword ptr ds:[__RwD3D9CurrentModeIndex], ebp
add eax, ebx
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr ds:[unk_c9bee4], ecx
mov ebp, dword ptr [edx + 4]
mov dword ptr ds:[unk_c9bee8], ebp
mov esi, dword ptr [edx + 8]
mov dword ptr ds:[unk_c9beec], esi
mov edx, dword ptr [edx + 0Ch]
mov dword ptr ds:[unk_c9bef0], edx
mov edx, dword ptr [eax + 010h]
mov dword ptr ds:[unk_c9bef8], edx
mov eax, dword ptr [eax + 0Ch]
add eax, -015h
cmp eax, 0Eh
db 077h,01Dh ; ja 0x7f8910
xor edx, edx
db 08Ah,090h ; mov dl, byte ptr [eax + 0x7f8a78]
dd offset loc_7f8a78
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x7f8a6c]
dd offset loc_7f8a6c
loc_7f8902:
mov eax, 020h
jmp short loc_7f8912
loc_7f8909:
mov eax, 010h
jmp short loc_7f8912
loc_7f8910:
xor eax, eax
loc_7f8912:
mov dword ptr ds:[colorDepth], eax
mov eax, dword ptr ds:[unk_c9c060]
cmp eax, edi
jne near ptr loc_7f89a6
mov eax, dword ptr ds:[_WindowHandle]
mov ebx, dword ptr ds:[__imp__GetWindowLongA@8]
push -014h
push eax
mov dword ptr [esp + 018h], edi
mov dword ptr [esp + 01Ch], edi
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], ebp
call ebx
mov ecx, dword ptr ds:[_WindowHandle]
push eax
push ecx
call dword ptr ds:[__imp__GetMenu@4]
mov edx, dword ptr ds:[_WindowHandle]
neg eax
sbb eax, eax
neg eax
push eax
push -010h
push edx
call ebx
push eax
lea eax, [esp + 01Ch]
push eax
call dword ptr ds:[__imp__AdjustWindowRectEx@16]
mov eax, dword ptr [esp + 01Ch]
mov ebp, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
mov ecx, eax
sub ecx, ebp
push 6
push ecx
mov ecx, dword ptr [esp + 018h]
sub edx, ecx
push edx
push eax
mov eax, dword ptr ds:[_WindowHandle]
push ecx
push edi
push eax
call dword ptr ds:[__imp__SetWindowPos@28]
pop edi
pop esi
pop ebp
mov eax, 1
pop ebx
add esp, 048h
ret
loc_7f89a6:
mov ecx, dword ptr ds:[_WindowHandle]
push 010CF0000h
push -010h
push ecx
call dword ptr ds:[__imp__SetWindowLongA@12]
mov ecx, dword ptr ds:[_WindowHandle]
mov edx, dword ptr ds:[_Present]
mov eax, dword ptr ds:[unk_c9c044]
mov ebx, dword ptr ds:[__imp__GetWindowLongA@8]
push -014h
push ecx
mov dword ptr [esp + 018h], edi
mov dword ptr [esp + 01Ch], edi
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
call ebx
mov edx, dword ptr ds:[_WindowHandle]
push eax
push edx
call dword ptr ds:[__imp__GetMenu@4]
neg eax
sbb eax, eax
neg eax
push eax
mov eax, dword ptr ds:[_WindowHandle]
push -010h
push eax
call ebx
lea ecx, [esp + 018h]
push eax
push ecx
call dword ptr ds:[__imp__AdjustWindowRectEx@16]
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 014h]
mov edx, eax
push 026h
sub edx, ecx
mov ecx, dword ptr [esp + 014h]
push edx
mov edx, dword ptr [esp + 020h]
sub edx, ecx
push edx
push eax
mov eax, dword ptr ds:[_WindowHandle]
push ecx
push edi
push eax
call dword ptr ds:[__imp__SetWindowPos@28]
mov edx, dword ptr ds:[_WindowHandle]
lea ecx, [esp + 010h]
push ecx
push edx
call dword ptr ds:[__imp__GetClientRect@8]
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c9bee4], eax
mov dword ptr ds:[unk_c9bee8], ecx
loc_7f8a5f:
pop edi
pop esi
pop ebp
mov eax, 1
pop ebx
add esp, 048h
ret
loc_7f8a6c:
dd offset loc_7f8902
dd offset loc_7f8909
dd offset loc_7f8910
loc_7f8a78:
db 00h,00h,01h,01h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
