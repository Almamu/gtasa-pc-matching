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
extern _MaxMultisamplingLevels:byte
extern _MaxMultisamplingLevelsNonMask:byte
extern _SelectedMultisamplingLevels:byte
extern _SelectedMultisamplingLevelsNonMask:byte
extern _SystemStarted:byte
extern __RwD3DAdapterIndex:byte
extern __RwD3DAdapterType:byte
extern __RwD3DDevice:byte
extern __RwDirect3DObject:byte
extern __rwD3D9DynamicVertexBufferRestore:near
extern __rwD3D9Im2DRenderOpen:near
extern __rwD3D9Im3DRenderOpen:near
extern __rwD3D9RenderStateReset:near
extern _Present:byte
extern unk_c97bd4:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c9bee4:byte
extern unk_c9bef0:byte
extern unk_c9bef8:byte
public _RwD3D9ChangeMultiSamplingLevels
public loc_7f8adc
public loc_7f8af4
public loc_7f8aff
public loc_7f8b35
public loc_7f8b45
public loc_7f8bee
public loc_7f8c32
public loc_7f8c4b
public loc_7f8c4d
public loc_7f8c58
public loc_7f8c65
public loc_7f8c9f
public loc_7f8d01
public loc_7f8d45
public loc_7f8d53
public loc_7f8d5e
.text segment byte public use32 'CODE'
_RwD3D9ChangeMultiSamplingLevels:
mov eax, dword ptr ds:[_SystemStarted]
sub esp, 038h
test eax, eax
push ebx
push ebp
push esi
push edi
je near ptr loc_7f8d5e
mov edx, dword ptr ds:[_SelectedMultisamplingLevels]
mov eax, dword ptr [esp + 04Ch]
cmp edx, eax
je near ptr loc_7f8d5e
mov ebp, dword ptr ds:[_SelectedMultisamplingLevelsNonMask]
mov ecx, 0Eh
mov esi, offset _Present
lea edi, [esp + 010h]
rep movsd
mov ecx, dword ptr ds:[_MaxMultisamplingLevels]
mov ebx, edx
cmp eax, ecx
mov edi, eax
jbe short loc_7f8adc
mov edi, ecx
loc_7f8adc:
mov eax, edi
cmp edi, 2
mov dword ptr ds:[_SelectedMultisamplingLevels], eax
jae short loc_7f8af4
mov eax, 1
mov dword ptr ds:[_SelectedMultisamplingLevels], eax
jmp short loc_7f8b45
loc_7f8af4:
mov esi, dword ptr ds:[unk_c9bef8]
not esi
and esi, 1
loc_7f8aff:
mov ecx, dword ptr ds:[__RwDirect3DObject]
push 0
push eax
mov eax, dword ptr ds:[unk_c9bef0]
mov edx, dword ptr [ecx]
push esi
push eax
mov eax, dword ptr ds:[__RwD3DAdapterType]
push eax
mov eax, dword ptr ds:[__RwD3DAdapterIndex]
push eax
push ecx
call dword ptr [edx + 02Ch]
test eax, eax
jge short loc_7f8b35
mov eax, dword ptr ds:[_SelectedMultisamplingLevels]
dec eax
cmp eax, 2
mov dword ptr ds:[_SelectedMultisamplingLevels], eax
jae short loc_7f8aff
loc_7f8b35:
mov eax, dword ptr ds:[_MaxMultisamplingLevelsNonMask]
xor edx, edx
imul eax, edi
div dword ptr ds:[_MaxMultisamplingLevels]
loc_7f8b45:
mov dword ptr ds:[_SelectedMultisamplingLevelsNonMask], eax
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0Ch]
mov edx, dword ptr ds:[unk_c97bd4]
mov eax, dword ptr ds:[unk_c9bef8]
push edx
push eax
push offset unk_c9bee4
call near ptr _D3D9SetPresentParameters
mov eax, dword ptr ds:[__RwD3DDevice]
add esp, 0Ch
mov ecx, dword ptr [eax]
push offset _Present
push eax
call dword ptr [ecx + 040h]
test eax, eax
jl near ptr loc_7f8c65
mov eax, dword ptr ds:[__RwD3DDevice]
push offset unk_c97c30
push 0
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
je short loc_7f8c4b
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f8c4b
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f8c32
xor edi, edi
loc_7f8bee:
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
jl short loc_7f8bee
test eax, eax
jl short loc_7f8c4b
loc_7f8c32:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f8c4b
call near ptr __rwD3D9Im3DRenderOpen
test eax, eax
je short loc_7f8c4b
mov esi, 1
jmp short loc_7f8c4d
loc_7f8c4b:
xor esi, esi
loc_7f8c4d:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f8c58
call eax
loc_7f8c58:
test esi, esi
jne near ptr loc_7f8d5e
call near ptr _D3D9DeviceReleaseVideoMemory
loc_7f8c65:
mov eax, dword ptr ds:[__RwD3DDevice]
mov ecx, 0Eh
lea esi, [esp + 010h]
mov edi, offset _Present
rep movsd
mov dword ptr ds:[_SelectedMultisamplingLevels], ebx
mov dword ptr ds:[_SelectedMultisamplingLevelsNonMask], ebp
mov edx, dword ptr [eax]
push offset _Present
push eax
call dword ptr [edx + 040h]
test eax, eax
jge short loc_7f8c9f
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 038h
ret
loc_7f8c9f:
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
je short loc_7f8d53
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f8d53
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f8d45
xor edi, edi
loc_7f8d01:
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
jl short loc_7f8d01
test eax, eax
jl short loc_7f8d53
loc_7f8d45:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f8d53
call near ptr __rwD3D9Im3DRenderOpen
loc_7f8d53:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f8d5e
call eax
loc_7f8d5e:
pop edi
pop esi
pop ebp
mov eax, 1
pop ebx
add esp, 038h
ret
db 090h,090h,090h,090h,090h
.text ends
end
