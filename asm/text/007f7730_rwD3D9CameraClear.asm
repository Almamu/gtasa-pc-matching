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
extern _RwD3D9CameraAttachWindow:near
extern _Z14RwRasterCreateiiii:near
extern _Z15RwRasterDestroyP8RwRaster:near
extern __RwD3D9RasterExtOffset:byte
extern __RwD3DDevice:byte
extern __imp__AdjustWindowRectEx@16:byte
extern __imp__GetClientRect@8:byte
extern __imp__GetMenu@4:byte
extern __imp__GetWindowLongA@8:byte
extern __imp__IsIconic@4:byte
extern __imp__SetWindowLongA@12:byte
extern __imp__SetWindowPos@28:byte
extern __rwD3D9DynamicVertexBufferRestore:near
extern __rwD3D9Im2DRenderOpen:near
extern __rwD3D9Im3DRenderOpen:near
extern __rwD3D9RenderStateReset:near
extern _Present:byte
extern unk_8847e0:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c97c3c:byte
extern unk_c97c44:byte
extern unk_c9808c:byte
extern unk_c98090:byte
extern unk_c9bee4:byte
extern unk_c9bee8:byte
extern unk_c9bff4:byte
extern unk_c9c044:byte
extern unk_c9c060:byte
extern _WindowHandle:byte
public __rwD3D9CameraClear
public loc_7f776b
public loc_7f77da
public loc_7f7808
public loc_7f7826
public loc_7f7829
public loc_7f784c
public loc_7f787c
public loc_7f789f
public loc_7f78fd
public loc_7f795b
public loc_7f798b
public loc_7f7a05
public loc_7f7a49
public loc_7f7a62
public loc_7f7a64
public loc_7f7a6f
public loc_7f7a7c
public loc_7f7b0d
public loc_7f7bcf
public loc_7f7c13
public loc_7f7c21
public loc_7f7c2e
public loc_7f7c41
public loc_7f7c76
public loc_7f7c88
public loc_7f7ccd
public loc_7f7d0f
public loc_7f7d43
public loc_7f7d4d
public loc_7f7d70
public loc_7f7d74
public loc_7f7d79
public loc_7f7dd9
public loc_7f7e3f
public loc_7f7e41
public loc_7f7e5d
public loc_7f7e77
public loc_7f7e9e
public loc_7f7ec2
public loc_7f7f10
public loc_7f7f20
public loc_7f7f24
public loc_7f7f30
public loc_7f7f46
public loc_7f7f61
.text segment byte public use32 'CODE'
__rwD3D9CameraClear:
sub esp, 068h
mov eax, dword ptr [esp + 074h]
db 0C7h,044h,024h,00h,00h,00h,00h,00h ; mov dword ptr [esp], 0
and eax, 1
mov dword ptr [esp + 4], eax
je short loc_7f776b
mov eax, dword ptr [esp + 070h]
xor ecx, ecx
xor edx, edx
mov ch, byte ptr [eax + 3]
mov dl, byte ptr [eax + 1]
mov cl, byte ptr [eax]
shl ecx, 8
or ecx, edx
xor edx, edx
mov dl, byte ptr [eax + 2]
shl ecx, 8
or ecx, edx
db 089h,04Ch,024h,00h ; mov dword ptr [esp], ecx
loc_7f776b:
push ebx
push ebp
push esi
mov eax, dword ptr ds:[__RwD3D9RasterExtOffset]
push edi
mov edi, dword ptr [esp + 07Ch]
mov ebp, dword ptr [edi + 060h]
mov esi, dword ptr [ebp]
mov dword ptr [esp + 080h], esi
lea ebx, [eax + esi*1]
mov eax, dword ptr [eax + esi*1 + 01Ch]
test eax, eax
je near ptr loc_7f78fd
mov edx, dword ptr [ebx + 020h]
lea ecx, [esp + 018h]
push ecx
push edx
call dword ptr ds:[__imp__GetClientRect@8]
mov eax, dword ptr [esp + 020h]
test eax, eax
je near ptr loc_7f7f61
mov ecx, dword ptr [esp + 024h]
test ecx, ecx
je near ptr loc_7f7f61
cmp eax, dword ptr [esi + 028h]
jne short loc_7f7808
cmp ecx, dword ptr [esi + 02Ch]
jne short loc_7f7808
mov esi, dword ptr [edi + 064h]
test esi, esi
je short loc_7f7829
cmp esi, dword ptr [esi]
jne short loc_7f7829
cmp eax, dword ptr [esi + 0Ch]
jne short loc_7f77da
cmp ecx, dword ptr [esi + 010h]
je short loc_7f7829
loc_7f77da:
push esi
mov dword ptr [edi + 064h], 0
call near ptr _Z15RwRasterDestroyP8RwRaster
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 024h]
push 1
push 0
push eax
push ecx
call near ptr _Z14RwRasterCreateiiii
mov esi, eax
add esp, 014h
test esi, esi
je short loc_7f7829
mov dword ptr [edi + 064h], esi
jmp short loc_7f7829
loc_7f7808:
cmp ebp, esi
jne short loc_7f7826
mov edx, dword ptr [ebx + 020h]
push edx
push edi
call near ptr _RwD3D9CameraAttachWindow
mov ebp, dword ptr [edi + 060h]
mov eax, dword ptr ds:[__RwD3D9RasterExtOffset]
add esp, 8
mov ebx, dword ptr [ebp]
add ebx, eax
loc_7f7826:
mov esi, dword ptr [edi + 064h]
loc_7f7829:
mov eax, dword ptr [ebx]
mov ecx, dword ptr ds:[unk_c98090]
cmp ecx, eax
je short loc_7f784c
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c98090], eax
push eax
push 0
mov edx, dword ptr [ecx]
push ecx
call dword ptr [edx + 094h]
loc_7f784c:
test esi, esi
je short loc_7f787c
mov eax, dword ptr [esi]
mov ecx, dword ptr ds:[__RwD3D9RasterExtOffset]
mov eax, dword ptr [ecx + eax*1]
mov ecx, dword ptr ds:[unk_c9808c]
cmp ecx, eax
je short loc_7f789f
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], eax
push eax
push ecx
mov edx, dword ptr [ecx]
call dword ptr [edx + 09Ch]
jmp short loc_7f789f
loc_7f787c:
mov eax, dword ptr ds:[unk_c9808c]
test eax, eax
je short loc_7f789f
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], 0
push 0
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 09Ch]
loc_7f789f:
xor esi, esi
mov dword ptr [esp + 028h], esi
mov dword ptr [esp + 02Ch], esi
mov edx, dword ptr [ebp + 0Ch]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [ebp + 010h]
mov dword ptr [esp + 034h], eax
mov eax, dword ptr ds:[__RwD3DDevice]
lea edx, [esp + 028h]
mov dword ptr [esp + 038h], esi
mov dword ptr [esp + 03Ch], 03F800000h
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 0BCh]
mov edx, dword ptr ds:[unk_c97c44]
push edx
mov edx, dword ptr [esp + 014h]
push 03F800000h
push edx
mov edx, dword ptr [esp + 090h]
mov edx, dword ptr [edx*4 + unk_8847e0]
push edx
push esi
push esi
jmp near ptr loc_7f7f46
loc_7f78fd:
mov ecx, dword ptr ds:[_WindowHandle]
lea eax, [esp + 018h]
push eax
push ecx
call dword ptr ds:[__imp__GetClientRect@8]
mov eax, dword ptr [esp + 020h]
test eax, eax
je near ptr loc_7f7f61
mov eax, dword ptr [esp + 024h]
test eax, eax
je near ptr loc_7f7f61
mov edx, dword ptr ds:[_WindowHandle]
push edx
call dword ptr ds:[__imp__IsIconic@4]
test eax, eax
jne near ptr loc_7f7f61
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr ds:[unk_c9bee4]
cmp eax, ecx
jne short loc_7f795b
mov ecx, dword ptr [esp + 024h]
mov eax, dword ptr ds:[unk_c9bee8]
cmp ecx, eax
je near ptr loc_7f7c41
loc_7f795b:
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 0Ch]
test eax, eax
jl short loc_7f798b
mov eax, dword ptr ds:[unk_c9c060]
test eax, eax
je short loc_7f798b
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr ds:[_Present], eax
mov dword ptr ds:[unk_c9c044], ecx
loc_7f798b:
mov eax, dword ptr ds:[__RwD3DDevice]
push offset _Present
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
test eax, eax
jl near ptr loc_7f7a7c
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
je short loc_7f7a62
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f7a62
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f7a49
xor edi, edi
loc_7f7a05:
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
jl short loc_7f7a05
test eax, eax
jl short loc_7f7a62
loc_7f7a49:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f7a62
call near ptr __rwD3D9Im3DRenderOpen
test eax, eax
je short loc_7f7a62
mov esi, 1
jmp short loc_7f7a64
loc_7f7a62:
xor esi, esi
loc_7f7a64:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f7a6f
call eax
loc_7f7a6f:
test esi, esi
jne near ptr loc_7f7c2e
call near ptr _D3D9DeviceReleaseVideoMemory
loc_7f7a7c:
mov eax, dword ptr ds:[unk_c9c060]
test eax, eax
je near ptr loc_7f7f61
mov eax, dword ptr ds:[unk_c9bee4]
mov ecx, dword ptr ds:[unk_c9bee8]
mov dword ptr ds:[_Present], eax
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9c044], ecx
push offset _Present
mov edx, dword ptr [eax]
push eax
call dword ptr [edx + 040h]
test eax, eax
jl near ptr loc_7f7f61
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr ds:[unk_c9bee4]
mov edx, dword ptr [esp + 01Ch]
mov esi, dword ptr ds:[__imp__GetWindowLongA@8]
add ecx, eax
mov eax, dword ptr ds:[unk_c9bee8]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr ds:[_WindowHandle]
add eax, edx
push -010h
push ecx
mov dword ptr [esp + 02Ch], eax
call esi
test eax, 01000000h
je short loc_7f7b0d
mov edx, dword ptr ds:[_WindowHandle]
push -010h
push edx
call esi
and eax, 0FEFFFFFFh
push eax
mov eax, dword ptr ds:[_WindowHandle]
push -010h
push eax
call dword ptr ds:[__imp__SetWindowLongA@12]
loc_7f7b0d:
mov ecx, dword ptr ds:[_WindowHandle]
push -014h
push ecx
call esi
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
call esi
lea ecx, [esp + 020h]
push eax
push ecx
call dword ptr ds:[__imp__AdjustWindowRectEx@16]
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 01Ch]
mov edx, eax
push 6
sub edx, ecx
mov ecx, dword ptr [esp + 01Ch]
push edx
mov edx, dword ptr [esp + 028h]
sub edx, ecx
push edx
push eax
mov eax, dword ptr ds:[_WindowHandle]
push ecx
push 0
push eax
call dword ptr ds:[__imp__SetWindowPos@28]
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
je short loc_7f7c21
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f7c21
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f7c13
xor edi, edi
loc_7f7bcf:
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
jl short loc_7f7bcf
test eax, eax
jl short loc_7f7c21
loc_7f7c13:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f7c21
call near ptr __rwD3D9Im3DRenderOpen
loc_7f7c21:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f7c41
call eax
jmp short loc_7f7c41
loc_7f7c2e:
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr ds:[unk_c9bee4], eax
mov dword ptr ds:[unk_c9bee8], ecx
loc_7f7c41:
mov edx, dword ptr [esp + 080h]
cmp byte ptr [edx + 020h], 5
jne near ptr loc_7f7e77
mov al, byte ptr [ebx + 9]
test al, 0Fh
je short loc_7f7c76
mov ecx, dword ptr [ebx]
lea esi, [esp + 080h]
and eax, 0FFh
push esi
mov edx, dword ptr [ecx]
push 0
shr eax, 4
push eax
push ecx
call dword ptr [edx + 048h]
jmp short loc_7f7c88
loc_7f7c76:
mov eax, dword ptr [ebx]
lea edx, [esp + 080h]
push edx
push 0
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 048h]
loc_7f7c88:
mov eax, dword ptr [esp + 080h]
lea edx, [esp + 058h]
push edx
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 030h]
test byte ptr [esp + 060h], 1
je near ptr loc_7f7d74
mov eax, dword ptr [esp + 080h]
mov ecx, dword ptr ds:[unk_c98090]
cmp ecx, eax
je short loc_7f7ccd
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c98090], eax
push eax
push 0
mov edx, dword ptr [ecx]
push ecx
call dword ptr [edx + 094h]
loc_7f7ccd:
mov eax, dword ptr [esp + 07Ch]
mov eax, dword ptr [eax + 064h]
test eax, eax
je short loc_7f7d4d
mov eax, dword ptr [eax]
mov ecx, dword ptr ds:[__RwD3D9RasterExtOffset]
mov dl, byte ptr [eax + 020h]
mov eax, dword ptr [ecx + eax*1]
and dl, 7
cmp dl, 1
jne short loc_7f7d0f
cmp dword ptr ds:[unk_c9808c], eax
je short loc_7f7d70
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], eax
push eax
push ecx
mov edx, dword ptr [ecx]
call dword ptr [edx + 09Ch]
xor esi, esi
jmp short loc_7f7d79
loc_7f7d0f:
mov ecx, dword ptr [eax]
lea edx, [esp + 014h]
push edx
push 0
push eax
call dword ptr [ecx + 048h]
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr ds:[unk_c9808c]
cmp ecx, eax
je short loc_7f7d43
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], eax
push eax
push ecx
mov edx, dword ptr [ecx]
call dword ptr [edx + 09Ch]
mov eax, dword ptr [esp + 014h]
loc_7f7d43:
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 8]
xor esi, esi
jmp short loc_7f7d79
loc_7f7d4d:
mov eax, dword ptr ds:[unk_c9808c]
test eax, eax
je short loc_7f7d70
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], 0
push 0
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 09Ch]
loc_7f7d70:
xor esi, esi
jmp short loc_7f7d79
loc_7f7d74:
mov esi, 080004005h
loc_7f7d79:
movsx eax, word ptr [ebp + 01Ch]
movsx ecx, word ptr [ebp + 01Eh]
mov edx, dword ptr [ebp + 0Ch]
mov dword ptr [esp + 040h], eax
mov eax, dword ptr [ebp + 010h]
mov dword ptr [esp + 048h], edx
mov dword ptr [esp + 04Ch], eax
mov eax, dword ptr ds:[__RwD3DDevice]
lea edx, [esp + 040h]
mov dword ptr [esp + 044h], ecx
mov dword ptr [esp + 050h], 0
mov dword ptr [esp + 054h], 03F800000h
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 0BCh]
mov eax, dword ptr [esp + 084h]
mov eax, dword ptr [eax*4 + unk_8847e0]
test al, 6
je short loc_7f7dd9
mov ecx, dword ptr [esp + 07Ch]
mov edx, dword ptr [ecx + 064h]
test edx, edx
jne short loc_7f7dd9
and al, 0F9h
loc_7f7dd9:
mov edi, dword ptr ds:[unk_c97c44]
mov ecx, dword ptr ds:[__RwD3DDevice]
push edi
mov edi, dword ptr [esp + 014h]
mov edx, dword ptr [ecx]
push 03F800000h
push edi
push eax
push 0
push 0
push ecx
call dword ptr [edx + 0ACh]
test esi, esi
jge short loc_7f7e5d
movsx eax, word ptr [ebp + 01Ch]
mov edx, dword ptr [ebp + 0Ch]
mov dword ptr [esp + 028h], eax
movsx ecx, word ptr [ebp + 01Eh]
add edx, eax
mov eax, dword ptr [ebp + 010h]
add eax, ecx
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 034h], eax
mov eax, dword ptr ds:[unk_c9bff4]
test eax, 01000100h
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr [esp + 030h], edx
lea edx, [esp + 028h]
mov ecx, dword ptr [eax]
je short loc_7f7e3f
push 1
jmp short loc_7f7e41
loc_7f7e3f:
push 0
loc_7f7e41:
push edx
mov edx, dword ptr [esp + 088h]
push edx
lea edx, [esp + 034h]
push edx
mov edx, dword ptr ds:[unk_c97c30]
push edx
push eax
call dword ptr [ecx + 088h]
loc_7f7e5d:
mov eax, dword ptr [esp + 080h]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 8]
pop edi
pop esi
pop ebp
mov eax, 1
pop ebx
add esp, 068h
ret
loc_7f7e77:
mov eax, dword ptr ds:[unk_c97c30]
mov ecx, dword ptr ds:[unk_c98090]
xor esi, esi
cmp ecx, eax
je short loc_7f7e9e
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c98090], eax
push eax
push esi
mov edx, dword ptr [ecx]
push ecx
call dword ptr [edx + 094h]
loc_7f7e9e:
mov eax, dword ptr ds:[unk_c97c2c]
mov ecx, dword ptr ds:[unk_c9808c]
cmp ecx, eax
je short loc_7f7ec2
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], eax
push eax
push ecx
mov edx, dword ptr [ecx]
call dword ptr [edx + 09Ch]
loc_7f7ec2:
movsx eax, word ptr [ebp + 01Ch]
movsx ecx, word ptr [ebp + 01Eh]
mov edx, dword ptr [ebp + 0Ch]
mov dword ptr [esp + 040h], eax
mov eax, dword ptr [ebp + 010h]
mov dword ptr [esp + 048h], edx
mov dword ptr [esp + 04Ch], eax
mov eax, dword ptr ds:[__RwD3DDevice]
lea edx, [esp + 040h]
mov dword ptr [esp + 044h], ecx
mov dword ptr [esp + 050h], 0
mov dword ptr [esp + 054h], 03F800000h
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 0BCh]
mov eax, dword ptr [esp + 014h]
test eax, eax
je short loc_7f7f10
mov esi, 1
loc_7f7f10:
mov al, byte ptr [esp + 084h]
test al, 2
je short loc_7f7f20
or esi, 2
jmp short loc_7f7f24
loc_7f7f20:
test al, 4
je short loc_7f7f30
loc_7f7f24:
mov eax, dword ptr ds:[unk_c97c3c]
test eax, eax
je short loc_7f7f30
or esi, 4
loc_7f7f30:
mov edx, dword ptr ds:[unk_c97c44]
push edx
mov edx, dword ptr [esp + 014h]
push 03F800000h
push edx
push esi
push 0
push 0
loc_7f7f46:
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0ACh]
pop edi
pop esi
pop ebp
mov eax, 1
pop ebx
add esp, 068h
ret
loc_7f7f61:
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 068h
ret
db 090h,090h,090h,090h,090h
.text ends
end
