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
extern _RwD3D9SetTransform:near
extern _Z13RwFrameGetLTMP7RwFrame:near
extern _Z14RwMatrixInvertP11RwMatrixTagPKS_:near
extern _Z14RwRasterCreateiiii:near
extern _Z15RwRasterDestroyP8RwRaster:near
extern __RwD3D9D3D9ProjTransform:byte
extern __RwD3D9RasterExtOffset:byte
extern __RwD3DAdapterIndex:byte
extern __RwD3DDevice:byte
extern __RwDirect3DObject:byte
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
extern __rwProcessorForceSinglePrecision:near
extern colorDepth:byte
extern fOne:byte
extern _Present:byte
extern unk_8e246c:byte
extern unk_8e2478:byte
extern unk_8e247c:byte
extern unk_8e2480:byte
extern unk_8e2484:byte
extern unk_8e2488:byte
extern unk_8e248c:byte
extern unk_8e2490:byte
extern unk_8e2494:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c97c34:byte
extern unk_c97c54:byte
extern unk_c97c64:byte
extern unk_c9808c:byte
extern unk_c98090:byte
extern unk_c9bc80:byte
extern unk_c9bc8c:byte
extern unk_c9bc90:byte
extern unk_c9bc9c:byte
extern unk_c9bca0:byte
extern unk_c9bcac:byte
extern unk_c9bcb0:byte
extern unk_c9bcbc:byte
extern unk_c9bcc0:byte
extern unk_c9bee4:byte
extern unk_c9bee8:byte
extern unk_c9bef0:byte
extern unk_c9c044:byte
extern unk_c9c048:byte
extern unk_c9c060:byte
extern _WindowHandle:byte
public __rwD3D9CameraBeginUpdate
public loc_7f902d
public loc_7f9047
public loc_7f90e1
public loc_7f910f
public loc_7f912c
public loc_7f912f
public loc_7f9153
public loc_7f918a
public loc_7f91b6
public loc_7f9213
public loc_7f9243
public loc_7f92bd
public loc_7f9301
public loc_7f931a
public loc_7f931c
public loc_7f9327
public loc_7f9334
public loc_7f93c5
public loc_7f9487
public loc_7f94cb
public loc_7f94d9
public loc_7f94e6
public loc_7f94f9
public loc_7f9529
public loc_7f9539
public loc_7f9577
public loc_7f95cc
public loc_7f95e1
public loc_7f9600
public loc_7f9630
public loc_7f9635
public loc_7f964c
public loc_7f9652
public loc_7f965e
public loc_7f9684
public loc_7f96a8
public loc_7f96ac
public loc_7f976e
public loc_7f9775
public loc_7f977c
public loc_7f977e
public loc_7f9795
public loc_7f97ff
public loc_7f9843
public loc_7f9851
public loc_7f985c
public loc_7f9892
public loc_7f989c
public loc_7f98a9
public loc_7f98b4
public loc_7f98c0
.text segment byte public use32 'CODE'
__rwD3D9CameraBeginUpdate:
sub esp, 050h
push ebx
push ebp
push esi
push edi
call near ptr __rwProcessorForceSinglePrecision
mov ebx, dword ptr [esp + 068h]
mov dword ptr ds:[unk_c9bcc0], ebx
mov eax, dword ptr [ebx + 4]
push eax
call near ptr _Z13RwFrameGetLTMP7RwFrame
push eax
push offset unk_c9bc80
call near ptr _Z14RwMatrixInvertP11RwMatrixTagPKS_
fld dword ptr ds:[unk_c9bc80]
fchs
fstp dword ptr ds:[unk_c9bc80]
fld dword ptr ds:[unk_c9bc90]
fchs
fstp dword ptr ds:[unk_c9bc90]
fld dword ptr ds:[unk_c9bca0]
fchs
fstp dword ptr ds:[unk_c9bca0]
fld dword ptr ds:[unk_c9bcb0]
fchs
fstp dword ptr ds:[unk_c9bcb0]
push offset unk_c9bc80
push 2
mov dword ptr ds:[unk_c9bc8c], 0
mov dword ptr ds:[unk_c9bc9c], 0
mov dword ptr ds:[unk_c9bcac], 0
mov dword ptr ds:[unk_c9bcbc], 03F800000h
call near ptr _RwD3D9SetTransform
mov ecx, dword ptr [ebx + 070h]
add esp, 014h
mov dword ptr ds:[__RwD3D9D3D9ProjTransform], ecx
mov edx, dword ptr [ebx + 074h]
mov dword ptr ds:[unk_8e246c], edx
fld dword ptr [ebx + 078h]
fmul dword ptr [ebx + 070h]
fstp dword ptr ds:[unk_8e2478]
fld dword ptr [ebx + 07Ch]
fmul dword ptr [ebx + 074h]
fstp dword ptr ds:[unk_8e247c]
fld dword ptr [ebx + 078h]
fmul dword ptr [ebx + 070h]
fchs
fstp dword ptr ds:[unk_8e2488]
fld dword ptr [ebx + 07Ch]
fmul dword ptr [ebx + 074h]
fchs
fstp dword ptr ds:[unk_8e248c]
fld dword ptr [ebx + 084h]
fsub dword ptr [ebx + 080h]
cmp dword ptr [ebx + 014h], 2
jne short loc_7f902d
fdivr dword ptr ds:[fOne]
mov dword ptr ds:[unk_8e2484], 0
mov dword ptr ds:[unk_8e2494], 03F800000h
jmp short loc_7f9047
loc_7f902d:
fdivr dword ptr [ebx + 084h]
mov dword ptr ds:[unk_8e2484], 03F800000h
mov dword ptr ds:[unk_8e2494], 0
loc_7f9047:
fstp dword ptr ds:[unk_8e2480]
fld dword ptr ds:[unk_8e2480]
fmul dword ptr [ebx + 080h]
push offset __RwD3D9D3D9ProjTransform
push 3
fchs
fstp dword ptr ds:[unk_8e2490]
call near ptr _RwD3D9SetTransform
mov eax, dword ptr ds:[__RwD3D9RasterExtOffset]
mov dword ptr ds:[unk_c97c64], 0
mov edi, dword ptr [ebx + 060h]
add esp, 8
mov dword ptr [esp + 010h], edi
mov esi, dword ptr [edi]
mov dword ptr [esp + 068h], esi
lea ebp, [eax + esi*1]
mov eax, dword ptr [eax + esi*1 + 01Ch]
test eax, eax
je near ptr loc_7f91b6
mov edx, dword ptr [ebp + 020h]
lea ecx, [esp + 018h]
push ecx
push edx
call dword ptr ds:[__imp__GetClientRect@8]
mov eax, dword ptr [esp + 020h]
test eax, eax
db 0Fh,084h,0F3h,07h,00h,00h ; je 0x7f98a9
mov ecx, dword ptr [esp + 024h]
test ecx, ecx
db 0Fh,084h,0E7h,07h,00h,00h ; je 0x7f98a9
cmp eax, dword ptr [esi + 028h]
jne short loc_7f910f
cmp ecx, dword ptr [esi + 02Ch]
jne short loc_7f910f
mov esi, dword ptr [ebx + 064h]
test esi, esi
je short loc_7f912f
cmp esi, dword ptr [esi]
jne short loc_7f912f
cmp eax, dword ptr [esi + 0Ch]
jne short loc_7f90e1
cmp ecx, dword ptr [esi + 010h]
je short loc_7f912f
loc_7f90e1:
push esi
mov dword ptr [ebx + 064h], 0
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
je short loc_7f912f
mov dword ptr [ebx + 064h], esi
jmp short loc_7f912f
loc_7f910f:
cmp edi, esi
jne short loc_7f912c
mov edx, dword ptr [ebp + 020h]
push edx
push ebx
call near ptr _RwD3D9CameraAttachWindow
mov edi, dword ptr [ebx + 060h]
mov eax, dword ptr ds:[__RwD3D9RasterExtOffset]
add esp, 8
mov ebp, dword ptr [edi]
add ebp, eax
loc_7f912c:
mov esi, dword ptr [ebx + 064h]
loc_7f912f:
mov eax, dword ptr [ebp]
mov ecx, dword ptr ds:[unk_c98090]
cmp ecx, eax
je short loc_7f9153
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c98090], eax
push eax
push 0
mov edx, dword ptr [ecx]
push ecx
call dword ptr [edx + 094h]
loc_7f9153:
test esi, esi
je short loc_7f918a
mov eax, dword ptr [esi]
mov ecx, dword ptr ds:[__RwD3D9RasterExtOffset]
mov eax, dword ptr [ecx + eax*1]
mov ecx, dword ptr ds:[unk_c9808c]
cmp ecx, eax
je near ptr loc_7f96ac
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], eax
push eax
push ecx
mov edx, dword ptr [ecx]
call dword ptr [edx + 09Ch]
jmp near ptr loc_7f96ac
loc_7f918a:
mov eax, dword ptr ds:[unk_c9808c]
test eax, eax
je near ptr loc_7f96ac
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], 0
push 0
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 09Ch]
jmp near ptr loc_7f96ac
loc_7f91b6:
mov eax, dword ptr ds:[_WindowHandle]
lea edx, [esp + 018h]
push edx
push eax
call dword ptr ds:[__imp__GetClientRect@8]
mov eax, dword ptr [esp + 020h]
test eax, eax
db 0Fh,084h,0D6h,06h,00h,00h ; je 0x7f98a9
mov eax, dword ptr [esp + 024h]
test eax, eax
db 0Fh,084h,0CAh,06h,00h,00h ; je 0x7f98a9
mov ecx, dword ptr ds:[_WindowHandle]
push ecx
call dword ptr ds:[__imp__IsIconic@4]
test eax, eax
db 0Fh,085h,0B5h,06h,00h,00h ; jne 0x7f98a9
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr ds:[unk_c9bee4]
cmp edx, eax
jne short loc_7f9213
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr ds:[unk_c9bee8]
cmp eax, ecx
je near ptr loc_7f94f9
loc_7f9213:
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0Ch]
test eax, eax
jl short loc_7f9243
mov eax, dword ptr ds:[unk_c9c060]
test eax, eax
je short loc_7f9243
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr [esp + 024h]
mov dword ptr ds:[_Present], edx
mov dword ptr ds:[unk_c9c044], eax
loc_7f9243:
mov eax, dword ptr ds:[__RwD3DDevice]
push offset _Present
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 040h]
test eax, eax
jl near ptr loc_7f9334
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
je short loc_7f931a
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f931a
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f9301
xor edi, edi
loc_7f92bd:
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
jl short loc_7f92bd
test eax, eax
jl short loc_7f931a
loc_7f9301:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f931a
call near ptr __rwD3D9Im3DRenderOpen
test eax, eax
je short loc_7f931a
mov esi, 1
jmp short loc_7f931c
loc_7f931a:
xor esi, esi
loc_7f931c:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f9327
call eax
loc_7f9327:
test esi, esi
jne near ptr loc_7f94e6
call near ptr _D3D9DeviceReleaseVideoMemory
loc_7f9334:
mov eax, dword ptr ds:[unk_c9c060]
test eax, eax
db 0Fh,084h,068h,05h,00h,00h ; je 0x7f98a9
mov eax, dword ptr ds:[unk_c9bee8]
mov edx, dword ptr ds:[unk_c9bee4]
mov dword ptr ds:[unk_c9c044], eax
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[_Present], edx
push offset _Present
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 040h]
test eax, eax
db 0Fh,08Ch,03Ah,05h,00h,00h ; jl 0x7f98a9
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr ds:[unk_c9bee4]
mov ecx, dword ptr [esp + 01Ch]
mov esi, dword ptr ds:[__imp__GetWindowLongA@8]
add eax, edx
mov edx, dword ptr ds:[unk_c9bee8]
mov dword ptr [esp + 020h], eax
mov eax, dword ptr ds:[_WindowHandle]
add edx, ecx
push -010h
push eax
mov dword ptr [esp + 02Ch], edx
call esi
test eax, 01000000h
je short loc_7f93c5
mov ecx, dword ptr ds:[_WindowHandle]
push -010h
push ecx
call esi
mov edx, dword ptr ds:[_WindowHandle]
and eax, 0FEFFFFFFh
push eax
push -010h
push edx
call dword ptr ds:[__imp__SetWindowLongA@12]
loc_7f93c5:
mov eax, dword ptr ds:[_WindowHandle]
push -014h
push eax
call esi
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
call esi
push eax
lea eax, [esp + 024h]
push eax
call dword ptr ds:[__imp__AdjustWindowRectEx@16]
mov eax, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 01Ch]
mov ecx, eax
push 6
sub ecx, edx
mov edx, dword ptr [esp + 024h]
push ecx
mov ecx, dword ptr [esp + 020h]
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
je short loc_7f94d9
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f94d9
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f94cb
xor edi, edi
loc_7f9487:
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
jl short loc_7f9487
test eax, eax
jl short loc_7f94d9
loc_7f94cb:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f94d9
call near ptr __rwD3D9Im3DRenderOpen
loc_7f94d9:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f94f9
call eax
jmp short loc_7f94f9
loc_7f94e6:
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr ds:[unk_c9bee4], eax
mov dword ptr ds:[unk_c9bee8], ecx
loc_7f94f9:
mov edx, dword ptr [esp + 068h]
cmp byte ptr [edx + 020h], 5
jne near ptr loc_7f965e
mov al, byte ptr [ebp + 9]
test al, 0Fh
je short loc_7f9529
mov ecx, dword ptr [ebp]
lea esi, [esp + 068h]
and eax, 0FFh
push esi
mov edx, dword ptr [ecx]
push 0
shr eax, 4
push eax
push ecx
call dword ptr [edx + 048h]
jmp short loc_7f9539
loc_7f9529:
mov eax, dword ptr [ebp]
lea edx, [esp + 068h]
push edx
push 0
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 048h]
loc_7f9539:
mov eax, dword ptr [esp + 068h]
lea edx, [esp + 028h]
push edx
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 030h]
test byte ptr [esp + 030h], 1
je near ptr loc_7f9600
mov ecx, dword ptr [esp + 068h]
mov eax, dword ptr ds:[unk_c98090]
cmp eax, ecx
je short loc_7f9577
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c98090], ecx
push ecx
push 0
mov edx, dword ptr [eax]
push eax
call dword ptr [edx + 094h]
loc_7f9577:
mov ebx, dword ptr [ebx + 064h]
test ebx, ebx
je short loc_7f95e1
mov eax, dword ptr [ebx]
mov ecx, dword ptr ds:[__RwD3D9RasterExtOffset]
mov dl, byte ptr [eax + 020h]
mov eax, dword ptr [ecx + eax*1]
and dl, 7
cmp dl, 1
je near ptr loc_7f9635
mov ecx, dword ptr [eax]
lea edx, [esp + 014h]
push edx
push 0
push eax
call dword ptr [ecx + 048h]
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr ds:[unk_c9808c]
cmp ecx, eax
je short loc_7f95cc
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], eax
push eax
push ecx
mov edx, dword ptr [ecx]
call dword ptr [edx + 09Ch]
mov eax, dword ptr [esp + 014h]
loc_7f95cc:
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 8]
mov eax, dword ptr [esp + 068h]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 8]
jmp near ptr loc_7f96a8
loc_7f95e1:
mov eax, dword ptr ds:[unk_c9808c]
test eax, eax
je short loc_7f9652
mov eax, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], 0
push 0
push eax
mov edx, dword ptr [eax]
jmp short loc_7f964c
loc_7f9600:
mov eax, dword ptr ds:[unk_c97c30]
mov ecx, dword ptr ds:[unk_c98090]
cmp ecx, eax
mov dword ptr ds:[unk_c97c34], 1
je short loc_7f9630
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c98090], eax
push eax
push 0
mov edx, dword ptr [ecx]
push ecx
call dword ptr [edx + 094h]
loc_7f9630:
mov eax, dword ptr ds:[unk_c97c2c]
loc_7f9635:
cmp dword ptr ds:[unk_c9808c], eax
je short loc_7f9652
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], eax
push eax
push ecx
mov edx, dword ptr [ecx]
loc_7f964c:
call dword ptr [edx + 09Ch]
loc_7f9652:
mov eax, dword ptr [esp + 068h]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 8]
jmp short loc_7f96a8
loc_7f965e:
mov eax, dword ptr ds:[unk_c97c30]
mov ecx, dword ptr ds:[unk_c98090]
cmp ecx, eax
je short loc_7f9684
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c98090], eax
push eax
push 0
mov edx, dword ptr [ecx]
push ecx
call dword ptr [edx + 094h]
loc_7f9684:
mov eax, dword ptr ds:[unk_c97c2c]
mov ecx, dword ptr ds:[unk_c9808c]
cmp ecx, eax
je short loc_7f96a8
mov ecx, dword ptr ds:[__RwD3DDevice]
mov dword ptr ds:[unk_c9808c], eax
push eax
push ecx
mov edx, dword ptr [ecx]
call dword ptr [edx + 09Ch]
loc_7f96a8:
mov edi, dword ptr [esp + 010h]
loc_7f96ac:
movsx eax, word ptr [edi + 01Ch]
mov dword ptr [esp + 048h], eax
movsx ecx, word ptr [edi + 01Eh]
mov dword ptr [esp + 04Ch], ecx
mov edx, dword ptr [edi + 0Ch]
mov dword ptr [esp + 050h], edx
mov eax, dword ptr [edi + 010h]
mov dword ptr [esp + 054h], eax
mov eax, dword ptr ds:[__RwD3DDevice]
lea edx, [esp + 048h]
mov dword ptr [esp + 058h], 0
mov dword ptr [esp + 05Ch], 03F800000h
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 0BCh]
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0Ch]
mov ebx, eax
cmp ebx, 088760869h
db 0Fh,085h,056h,01h,00h,00h ; jne 0x7f985c
call near ptr _D3D9DeviceReleaseVideoMemory
mov eax, dword ptr ds:[__RwD3DDevice]
push offset _Present
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
mov ebx, eax
cmp ebx, 08876086Ch
db 075h,070h ; jne 0x7f9795
mov eax, dword ptr ds:[unk_c9c060]
test eax, eax
db 0Fh,084h,060h,01h,00h,00h ; je 0x7f9892
mov eax, dword ptr ds:[__RwDirect3DObject]
lea edx, [esp + 028h]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 020h]
mov eax, dword ptr [esp + 034h]
mov dword ptr ds:[unk_c9bef0], eax
mov dword ptr ds:[unk_c9c048], eax
add eax, -015h
cmp eax, 0Eh
db 077h,01Dh ; ja 0x7f977c
xor ecx, ecx
db 08Ah,088h ; mov cl, byte ptr [eax + 0x7f98c0]
dd offset loc_7f98c0
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x7f98b4]
dd offset loc_7f98b4
loc_7f976e:
mov eax, 020h
jmp short loc_7f977e
loc_7f9775:
mov eax, 010h
jmp short loc_7f977e
loc_7f977c:
xor eax, eax
loc_7f977e:
mov dword ptr ds:[colorDepth], eax
mov eax, dword ptr ds:[__RwD3DDevice]
push offset _Present
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 040h]
mov ebx, eax
loc_7f9795:
test ebx, ebx
jl near ptr loc_7f9892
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
je short loc_7f9851
call near ptr __rwD3D9DynamicVertexBufferRestore
test eax, eax
je short loc_7f9851
call near ptr __rwD3D9RenderStateReset
mov eax, dword ptr ds:[MaxNumLights]
xor esi, esi
test eax, eax
jle short loc_7f9843
xor edi, edi
loc_7f97ff:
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
jl short loc_7f97ff
test eax, eax
jl short loc_7f9851
loc_7f9843:
call near ptr __rwD3D9Im2DRenderOpen
test eax, eax
je short loc_7f9851
call near ptr __rwD3D9Im3DRenderOpen
loc_7f9851:
mov eax, dword ptr ds:[_D3D9RestoreDeviceCallback]
test eax, eax
je short loc_7f985c
call eax
loc_7f985c:
test ebx, ebx
jl short loc_7f9892
mov eax, dword ptr ds:[unk_c97c54]
test eax, eax
jne short loc_7f989c
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 0A4h]
test eax, eax
jl short loc_7f989c
pop edi
pop esi
mov dword ptr ds:[unk_c97c54], 1
mov eax, dword ptr ds:[unk_c97c54]
pop ebp
pop ebx
add esp, 050h
ret
loc_7f9892:
mov dword ptr ds:[unk_c97c54], 0
loc_7f989c:
mov eax, dword ptr ds:[unk_c97c54]
pop edi
pop esi
pop ebp
pop ebx
add esp, 050h
ret
loc_7f98a9:
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 050h
ret
nop
loc_7f98b4:
dd offset loc_7f976e
dd offset loc_7f9775
dd offset loc_7f977c
loc_7f98c0:
db 00h,00h,01h,01h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
.text ends
end
