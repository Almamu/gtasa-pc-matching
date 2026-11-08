.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?rwD3D9DriverDevice@?1??_rwDeviceGetHandle@@9@9:byte
extern Direct3DCreate9:near
extern LightsCache:byte
extern MaxNumLights:byte
extern _BackBufferFormats:byte
extern _D3D9CalculateMaxMultisamplingLevels:near
extern _D3D9CreateDisplayModesList:near
extern _D3D9DeviceSystemStandards:near
extern _D3D9SetPresentParameters:near
extern _DisplayModes:byte
extern _MaxMultisamplingLevels:byte
extern _MaxMultisamplingLevelsNonMask:byte
extern _NumDisplayModes:byte
extern _RwEngineInstance:byte
extern _SelectedMultisamplingLevels:byte
extern _SelectedMultisamplingLevelsNonMask:byte
extern _SystemStarted:byte
extern __RwD3D9CurrentModeIndex:byte
extern __RwD3DAdapterIndex:byte
extern __RwD3DAdapterType:byte
extern __RwD3DDevice:byte
extern __RwDirect3DObject:byte
extern __imp__GetClientRect@8:byte
extern __imp__ShowWindow@8:byte
extern __rwCPUHave3DNow:near
extern __rwCPUHaveMMX:near
extern __rwCPUHaveSSE:near
extern __rwCPUHaveSSE2:near
extern __rwD3D9CPUSupports3DNow:byte
extern __rwD3D9CPUSupportsMMX:byte
extern __rwD3D9CPUSupportsSSE:byte
extern __rwD3D9CPUSupportsSSE2:byte
extern __rwD3D9Im2DRenderOpen:near
extern __rwD3D9RasterOpen:near
extern __rwD3D9RenderStateOpen:near
extern __rwD3D9VertexBufferManagerOpen:near
extern __rwIntelSSEP4V3dTransformPoint:near
extern __rwIntelSSEP4V3dTransformPoints:near
extern __rwIntelSSEP4V3dTransformVector:near
extern __rwIntelSSEP4V3dTransformVectors:near
extern __rwIntelSSEV3dTransformPoint:near
extern __rwIntelSSEV3dTransformPoints:near
extern __rwIntelSSEV3dTransformVector:near
extern __rwIntelSSEV3dTransformVectors:near
extern __rwIntelx86AsmMatrixMultiply:near
extern __rwIntelx86AsmV3dTransformPoint:near
extern __rwIntelx86AsmV3dTransformPoints:near
extern __rwIntelx86AsmV3dTransformVector:near
extern __rwIntelx86AsmV3dTransformVectors:near
extern __rwMatrixSetMultFn:near
extern __rwProcessorInitialize:near
extern __rwVectorSetMultFn:near
extern aD3d9:byte
extern colorDepth:byte
extern _Present:byte
extern sub_7f6b00:near
extern sub_7f6b40:near
extern sub_7f7100:near
extern unk_884794:byte
extern unk_c97bc8:byte
extern unk_c97bcc:byte
extern unk_c97bd0:byte
extern unk_c97bd4:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c97c4c:byte
extern unk_c97c50:byte
extern unk_c9808c:byte
extern unk_c98090:byte
extern unk_c98094:byte
extern unk_c98098:byte
extern unk_c9809c:byte
extern unk_c9bcc4:byte
extern unk_c9bce0:byte
extern unk_c9bee0:byte
extern unk_c9bee4:byte
extern unk_c9bee8:byte
extern unk_c9beec:byte
extern unk_c9bef0:byte
extern unk_c9bef8:byte
extern unk_c9bf00:byte
extern unk_c9bf1c:byte
extern unk_c9bf58:byte
extern unk_c9bf5c:byte
extern unk_c9bfec:byte
extern unk_c9c05c:byte
extern unk_c9c060:byte
extern unk_c9c06c:byte
extern _WindowHandle:byte
public _D3D9System
public loc_7f5f8d
public loc_7f6010
public loc_7f6017
public loc_7f601e
public loc_7f6020
public loc_7f6051
public loc_7f607f
public loc_7f60cd
public loc_7f60d9
public loc_7f60e7
public loc_7f6105
public loc_7f6115
public loc_7f6176
public loc_7f617d
public loc_7f6184
public loc_7f6186
public loc_7f61c8
public loc_7f61df
public loc_7f61f6
public loc_7f620d
public loc_7f6224
public loc_7f623b
public loc_7f624f
public loc_7f626d
public loc_7f62af
public loc_7f62cb
public loc_7f62fa
public loc_7f6328
public loc_7f6364
public loc_7f6392
public loc_7f6396
public loc_7f63b4
public loc_7f63bf
public loc_7f6421
public loc_7f6428
public loc_7f642f
public loc_7f6431
public loc_7f64a2
public loc_7f64c9
public loc_7f64de
public loc_7f64ed
public loc_7f6510
public loc_7f6558
public loc_7f6576
public loc_7f6590
public loc_7f660a
public loc_7f6638
public loc_7f669a
public loc_7f671b
public loc_7f6741
public loc_7f6755
public loc_7f6759
public loc_7f675b
public loc_7f6799
public loc_7f67c1
public loc_7f6849
public loc_7f6871
public loc_7f689b
public loc_7f68c5
public loc_7f68e8
public loc_7f690f
public loc_7f6960
public loc_7f698b
public loc_7f69b6
public loc_7f69dd
public loc_7f69f5
public loc_7f6a01
public loc_7f6a10
public loc_7f6a1c
public loc_7f6a78
public loc_7f6a84
public loc_7f6a94
public loc_7f6aa0
public loc_7f6ab0
public loc_7f6ac8
public loc_7f6ad8
public loc_7f6ae4
.text segment byte public use32 'CODE'
_D3D9System:
mov eax, dword ptr [esp + 4]
sub esp, 0470h
cmp eax, 016h
push ebp
push esi
push edi
db 0Fh,087h,08Ah,0Ah,00h,00h ; ja 0x7f6a10
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x7f6a1c]
dd offset loc_7f6a1c
loc_7f5f8d:
mov eax, dword ptr ds:[_SystemStarted]
xor ebp, ebp
cmp eax, ebp
db 0Fh,085h,074h,0Ah,00h,00h ; jne 0x7f6a10
mov eax, dword ptr [esp + 048Ch]
cmp eax, ebp
db 0Fh,08Ch,065h,0Ah,00h,00h ; jl 0x7f6a10
cmp eax, dword ptr ds:[_NumDisplayModes]
db 0Fh,08Dh,059h,0Ah,00h,00h ; jge 0x7f6a10
mov ecx, dword ptr ds:[_DisplayModes]
mov dword ptr ds:[__RwD3D9CurrentModeIndex], eax
lea eax, [eax + eax*4]
lea eax, [ecx + eax*4]
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr ds:[unk_c9bee4], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr ds:[unk_c9bee8], ecx
mov ecx, dword ptr [edx + 8]
mov dword ptr ds:[unk_c9beec], ecx
mov edx, dword ptr [edx + 0Ch]
mov dword ptr ds:[unk_c9bef0], edx
mov ecx, dword ptr [eax + 010h]
mov dword ptr ds:[unk_c9bef8], ecx
mov eax, dword ptr [eax + 0Ch]
add eax, -015h
cmp eax, 0Eh
db 077h,01Dh ; ja 0x7f601e
xor edx, edx
db 08Ah,090h ; mov dl, byte ptr [eax + 0x7f6a84]
dd offset loc_7f6a84
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x7f6a78]
dd offset loc_7f6a78
loc_7f6010:
mov eax, 020h
jmp short loc_7f6020
loc_7f6017:
mov eax, 010h
jmp short loc_7f6020
loc_7f601e:
xor eax, eax
loc_7f6020:
mov edi, 1
mov dword ptr ds:[colorDepth], eax
not ecx
and ecx, edi
mov eax, 2
mov dword ptr ds:[_MaxMultisamplingLevels], edi
mov dword ptr ds:[_SelectedMultisamplingLevels], edi
mov dword ptr ds:[_MaxMultisamplingLevelsNonMask], edi
mov dword ptr ds:[_SelectedMultisamplingLevelsNonMask], edi
mov esi, ecx
mov dword ptr [esp + 0Ch], eax
loc_7f6051:
mov ecx, dword ptr ds:[__RwDirect3DObject]
push ebp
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
mov eax, dword ptr [esp + 0Ch]
jl short loc_7f607f
mov dword ptr ds:[_MaxMultisamplingLevels], eax
loc_7f607f:
inc eax
cmp eax, 010h
mov dword ptr [esp + 0Ch], eax
jbe short loc_7f6051
mov eax, dword ptr ds:[__RwDirect3DObject]
lea edx, [esp + 0Ch]
push edx
mov edx, dword ptr ds:[unk_c9bef0]
mov ecx, dword ptr [eax]
push edi
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 02Ch]
test eax, eax
jl short loc_7f60cd
mov eax, dword ptr [esp + 0Ch]
mov ecx, dword ptr ds:[_MaxMultisamplingLevels]
inc eax
cmp eax, ecx
mov dword ptr ds:[_MaxMultisamplingLevelsNonMask], eax
jbe short loc_7f60cd
mov dword ptr ds:[_MaxMultisamplingLevels], eax
loc_7f60cd:
mov eax, edi
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f60d9:
mov eax, dword ptr ds:[_DisplayModes]
test eax, eax
jne short loc_7f60e7
call near ptr _D3D9CreateDisplayModesList
loc_7f60e7:
mov ecx, dword ptr [esp + 0484h]
mov edx, dword ptr ds:[_NumDisplayModes]
pop edi
pop esi
mov dword ptr [ecx], edx
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f6105:
mov eax, dword ptr ds:[_DisplayModes]
xor ebp, ebp
cmp eax, ebp
jne short loc_7f6115
call near ptr _D3D9CreateDisplayModesList
loc_7f6115:
mov eax, dword ptr [esp + 048Ch]
cmp eax, ebp
db 0Fh,08Ch,0ECh,08h,00h,00h ; jl 0x7f6a10
cmp eax, dword ptr ds:[_NumDisplayModes]
db 0Fh,08Dh,0E0h,08h,00h,00h ; jge 0x7f6a10
mov ecx, dword ptr ds:[_DisplayModes]
lea eax, [eax + eax*4]
shl eax, 2
mov edx, dword ptr [eax + ecx*1]
mov ecx, dword ptr [esp + 0484h]
mov dword ptr [ecx], edx
mov edx, dword ptr ds:[_DisplayModes]
mov edx, dword ptr [eax + edx*1 + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr ds:[_DisplayModes]
mov edx, dword ptr [eax + edx*1 + 0Ch]
lea esi, [edx - 015h]
cmp esi, 0Eh
db 077h,01Dh ; ja 0x7f6184
xor edx, edx
db 08Ah,096h ; mov dl, byte ptr [esi + 0x7f6aa0]
dd offset loc_7f6aa0
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x7f6a94]
dd offset loc_7f6a94
loc_7f6176:
mov edx, 020h
jmp short loc_7f6186
loc_7f617d:
mov edx, 010h
jmp short loc_7f6186
loc_7f6184:
xor edx, edx
loc_7f6186:
mov dword ptr [ecx + 8], edx
mov edx, dword ptr ds:[_DisplayModes]
mov edx, dword ptr [eax + edx*1 + 010h]
mov dword ptr [ecx + 0Ch], edx
mov edx, dword ptr ds:[_DisplayModes]
mov edx, dword ptr [eax + edx*1 + 8]
mov dword ptr [ecx + 010h], edx
mov edx, dword ptr ds:[_DisplayModes]
mov eax, dword ptr [eax + edx*1 + 0Ch]
add eax, -015h
cmp eax, 0Eh
db 0Fh,087h,082h,00h,00h,00h ; ja 0x7f623b
xor edx, edx
db 08Ah,090h ; mov dl, byte ptr [eax + 0x7f6ac8]
dd offset loc_7f6ac8
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x7f6ab0]
dd offset loc_7f6ab0
loc_7f61c8:
mov eax, 0500h
pop edi
mov dword ptr [ecx + 014h], eax
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f61df:
mov eax, 0600h
pop edi
mov dword ptr [ecx + 014h], eax
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f61f6:
mov eax, 0200h
pop edi
mov dword ptr [ecx + 014h], eax
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f620d:
mov eax, 0100h
pop edi
mov dword ptr [ecx + 014h], eax
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f6224:
mov eax, 0A00h
pop edi
mov dword ptr [ecx + 014h], eax
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f623b:
xor eax, eax
pop edi
mov dword ptr [ecx + 014h], eax
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f624f:
mov eax, dword ptr [esp + 0484h]
mov ecx, dword ptr ds:[__RwD3D9CurrentModeIndex]
pop edi
pop esi
mov dword ptr [eax], ecx
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f626d:
mov eax, dword ptr ds:[__RwD3DDevice]
xor ebp, ebp
cmp eax, ebp
db 0Fh,084h,094h,07h,00h,00h ; je 0x7f6a10
cmp dword ptr ds:[unk_c9c060], ebp
db 0Fh,085h,079h,07h,00h,00h ; jne 0x7f6a01
cmp dword ptr [esp + 048Ch], ebp
je short loc_7f62af
mov edx, dword ptr ds:[_WindowHandle]
push 9
push edx
call dword ptr ds:[__imp__ShowWindow@8]
pop edi
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f62af:
mov eax, dword ptr ds:[_WindowHandle]
push ebp
push eax
call dword ptr ds:[__imp__ShowWindow@8]
pop edi
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f62cb:
mov edi, dword ptr [esp + 0484h]
mov ecx, 0Eh
mov esi, offset ?rwD3D9DriverDevice@?1??_rwDeviceGetHandle@@9@9
mov eax, 1
rep movsd
mov ecx, dword ptr [esp + 0488h]
pop edi
pop esi
mov dword ptr ds:[unk_c9bcc4], ecx
pop ebp
add esp, 0470h
ret
loc_7f62fa:
mov edx, dword ptr [esp + 0488h]
push ebx
push 01Fh
mov eax, dword ptr [edx]
mov dword ptr ds:[_WindowHandle], eax
call near ptr Direct3DCreate9
xor ebp, ebp
mov dword ptr ds:[__RwDirect3DObject], eax
cmp eax, ebp
jne short loc_7f6328
pop ebx
pop edi
pop esi
xor eax, eax
pop ebp
add esp, 0470h
ret
loc_7f6328:
mov ecx, dword ptr ds:[_RwEngineInstance]
push offset aD3d9
push offset unk_c9bce0
call dword ptr [ecx + 0F8h]
mov eax, dword ptr ds:[__RwDirect3DObject]
add esp, 8
mov edx, dword ptr [eax]
push eax
call dword ptr [edx + 010h]
mov esi, eax
xor eax, eax
mov edi, 1
cmp esi, ebp
mov dword ptr ds:[__RwD3DAdapterIndex], eax
mov dword ptr ds:[__RwD3DAdapterType], edi
jbe short loc_7f6396
loc_7f6364:
mov ecx, dword ptr ds:[__RwDirect3DObject]
mov ebx, dword ptr ds:[__RwD3DAdapterType]
push offset unk_c9bf00
push ebx
mov edx, dword ptr [ecx]
push eax
push ecx
call dword ptr [edx + 038h]
test eax, eax
mov eax, dword ptr ds:[__RwD3DAdapterIndex]
jge short loc_7f6392
inc eax
cmp eax, esi
mov dword ptr ds:[__RwD3DAdapterIndex], eax
jb short loc_7f6364
jmp short loc_7f6396
loc_7f6392:
cmp eax, esi
jb short loc_7f63b4
loc_7f6396:
mov eax, dword ptr ds:[__RwDirect3DObject]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 8]
pop ebx
pop edi
mov dword ptr ds:[__RwDirect3DObject], ebp
pop esi
xor eax, eax
pop ebp
add esp, 0470h
ret
loc_7f63b4:
mov dword ptr ds:[unk_c9bee0], ebp
mov esi, offset _BackBufferFormats
loc_7f63bf:
mov ecx, dword ptr [esi]
mov eax, dword ptr ds:[__RwDirect3DObject]
push ecx
mov ecx, dword ptr ds:[__RwD3DAdapterIndex]
mov edx, dword ptr [eax]
push ecx
push eax
call dword ptr [edx + 018h]
mov edx, dword ptr ds:[unk_c9bee0]
add esi, 4
add edx, eax
cmp esi, offset unk_884794
mov dword ptr ds:[unk_c9bee0], edx
jl short loc_7f63bf
mov eax, dword ptr ds:[__RwDirect3DObject]
mov ecx, dword ptr ds:[__RwD3DAdapterIndex]
push offset unk_c9bee4
push ecx
mov edx, dword ptr [eax]
push eax
call dword ptr [edx + 020h]
mov ecx, dword ptr ds:[unk_c9bef0]
lea eax, [ecx - 015h]
cmp eax, 0Eh
db 077h,01Dh ; ja 0x7f642f
xor edx, edx
db 08Ah,090h ; mov dl, byte ptr [eax + 0x7f6ae4]
dd offset loc_7f6ae4
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x7f6ad8]
dd offset loc_7f6ad8
loc_7f6421:
mov eax, 020h
jmp short loc_7f6431
loc_7f6428:
mov eax, 010h
jmp short loc_7f6431
loc_7f642f:
xor eax, eax
loc_7f6431:
mov edx, dword ptr ds:[unk_c9bee8]
mov dword ptr ds:[colorDepth], eax
mov eax, dword ptr ds:[unk_c9bee4]
mov dword ptr ds:[unk_c9bef8], ebp
mov dword ptr ds:[unk_c97bc8], eax
mov eax, dword ptr ds:[unk_c9beec]
mov dword ptr ds:[unk_c97bcc], edx
mov dword ptr ds:[unk_c97bd0], eax
mov dword ptr ds:[unk_c97bd4], ecx
mov dword ptr ds:[__RwD3D9CurrentModeIndex], ebp
call near ptr _D3D9CalculateMaxMultisamplingLevels
call near ptr __rwCPUHaveMMX
mov dword ptr ds:[__rwD3D9CPUSupportsMMX], eax
call near ptr __rwCPUHaveSSE
mov dword ptr ds:[__rwD3D9CPUSupportsSSE], eax
call near ptr __rwCPUHaveSSE2
mov dword ptr ds:[__rwD3D9CPUSupportsSSE2], eax
call near ptr __rwCPUHave3DNow
mov dword ptr ds:[__rwD3D9CPUSupports3DNow], eax
mov eax, edi
pop ebx
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f64a2:
mov eax, dword ptr ds:[_DisplayModes]
xor ebp, ebp
cmp eax, ebp
je short loc_7f64c9
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
call dword ptr [ecx + 0138h]
add esp, 4
mov dword ptr ds:[_DisplayModes], ebp
mov dword ptr ds:[_NumDisplayModes], ebp
loc_7f64c9:
mov eax, dword ptr ds:[__RwDirect3DObject]
cmp eax, ebp
je short loc_7f64de
mov edx, dword ptr [eax]
push eax
call dword ptr [edx + 8]
mov dword ptr ds:[__RwDirect3DObject], ebp
loc_7f64de:
pop edi
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f64ed:
mov eax, dword ptr ds:[__RwDirect3DObject]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 010h]
mov edx, dword ptr [esp + 0484h]
pop edi
pop esi
pop ebp
mov dword ptr [edx], eax
mov eax, 1
add esp, 0470h
ret
loc_7f6510:
mov eax, dword ptr ds:[__RwDirect3DObject]
lea edx, [esp + 030h]
push edx
mov edx, dword ptr [esp + 0490h]
mov ecx, dword ptr [eax]
push 0
push edx
push eax
call dword ptr [ecx + 014h]
mov ecx, dword ptr [esp + 0484h]
mov edx, dword ptr ds:[_RwEngineInstance]
lea eax, [esp + 0230h]
push eax
push ecx
call dword ptr [edx + 0F8h]
add esp, 8
mov eax, 1
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f6558:
mov eax, dword ptr [esp + 0484h]
mov ecx, dword ptr ds:[__RwD3DAdapterIndex]
pop edi
pop esi
mov dword ptr [eax], ecx
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f6576:
mov edx, dword ptr [esp + 048Ch]
xor ebp, ebp
mov dword ptr ds:[__RwD3DAdapterIndex], edx
mov dword ptr ds:[unk_c9bee0], ebp
mov esi, offset _BackBufferFormats
loc_7f6590:
mov edx, dword ptr [esi]
mov eax, dword ptr ds:[__RwDirect3DObject]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 018h]
mov edx, dword ptr ds:[unk_c9bee0]
add esi, 4
add edx, eax
cmp esi, offset unk_884794
mov dword ptr ds:[unk_c9bee0], edx
jl short loc_7f6590
mov eax, dword ptr ds:[__RwDirect3DObject]
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push offset unk_c9bee4
push edx
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 020h]
call near ptr _D3D9CreateDisplayModesList
mov esi, dword ptr ds:[unk_c9bef8]
mov edi, 1
not esi
mov eax, 2
mov dword ptr ds:[_MaxMultisamplingLevels], edi
mov dword ptr ds:[_SelectedMultisamplingLevels], edi
mov dword ptr ds:[_MaxMultisamplingLevelsNonMask], edi
mov dword ptr ds:[_SelectedMultisamplingLevelsNonMask], edi
and esi, edi
mov dword ptr [esp + 0Ch], eax
loc_7f660a:
mov ecx, dword ptr ds:[__RwDirect3DObject]
push ebp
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
mov eax, dword ptr [esp + 0Ch]
jl short loc_7f6638
mov dword ptr ds:[_MaxMultisamplingLevels], eax
loc_7f6638:
inc eax
cmp eax, 010h
mov dword ptr [esp + 0Ch], eax
jbe short loc_7f660a
mov eax, dword ptr ds:[__RwDirect3DObject]
lea edx, [esp + 0Ch]
push edx
mov edx, dword ptr ds:[unk_c9bef0]
mov ecx, dword ptr [eax]
push edi
push esi
push edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
push edx
push eax
call dword ptr [ecx + 02Ch]
test eax, eax
db 0Fh,08Ch,05Ch,0FAh,0FFh,0FFh ; jl 0x7f60cd
mov eax, dword ptr [esp + 0Ch]
mov ecx, dword ptr ds:[_MaxMultisamplingLevels]
inc eax
cmp eax, ecx
mov dword ptr ds:[_MaxMultisamplingLevelsNonMask], eax
db 0Fh,086h,044h,0FAh,0FFh,0FFh ; jbe 0x7f60cd
mov dword ptr ds:[_MaxMultisamplingLevels], eax
mov eax, edi
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f669a:
mov eax, dword ptr ds:[__RwDirect3DObject]
lea edx, [esp + 020h]
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 020h]
mov ecx, 0Eh
xor eax, eax
mov edi, offset _Present
rep stosd
mov eax, dword ptr [esp + 02Ch]
mov ecx, dword ptr ds:[unk_c9bef8]
push eax
push ecx
push offset unk_c9bee4
call near ptr _D3D9SetPresentParameters
mov edx, dword ptr ds:[_WindowHandle]
mov eax, dword ptr ds:[__RwDirect3DObject]
add esp, 0Ch
mov dword ptr ds:[unk_c9c05c], edx
mov edx, dword ptr ds:[__RwD3DAdapterType]
xor ebp, ebp
push offset unk_c9bf00
push edx
mov edx, dword ptr ds:[__RwD3DAdapterIndex]
mov dword ptr ds:[unk_c9c06c], ebp
mov ecx, dword ptr [eax]
push edx
push eax
call dword ptr [ecx + 038h]
mov ecx, dword ptr ds:[unk_c97c4c]
xor eax, eax
cmp ecx, ebp
je short loc_7f671b
mov eax, 4
loc_7f671b:
mov ecx, dword ptr ds:[unk_c97c50]
cmp ecx, ebp
mov ecx, dword ptr ds:[unk_c9bf1c]
je short loc_7f6741
or al, 020h
and ecx, 0FFFEFFFFh
mov dword ptr ds:[unk_c9bf1c], ecx
mov dword ptr ds:[unk_c9bfec], ebp
jmp short loc_7f675b
loc_7f6741:
test ecx, 010000h
je short loc_7f6759
test ecx, 0100000h
je short loc_7f6755
or al, 050h
jmp short loc_7f675b
loc_7f6755:
or al, 040h
jmp short loc_7f675b
loc_7f6759:
or al, 020h
loc_7f675b:
mov ecx, dword ptr ds:[__RwDirect3DObject]
push offset __RwD3DDevice
push offset _Present
push eax
mov eax, dword ptr ds:[_WindowHandle]
mov edx, dword ptr [ecx]
push eax
mov eax, dword ptr ds:[__RwD3DAdapterType]
push eax
mov eax, dword ptr ds:[__RwD3DAdapterIndex]
push eax
push ecx
call dword ptr [edx + 040h]
test eax, eax
jge short loc_7f6799
xor eax, eax
pop edi
pop esi
mov dword ptr ds:[_SystemStarted], eax
pop ebp
add esp, 0470h
ret
loc_7f6799:
mov eax, dword ptr ds:[_WindowHandle]
cmp eax, ebp
je short loc_7f67c1
lea ecx, [esp + 010h]
push ecx
push eax
call dword ptr ds:[__imp__GetClientRect@8]
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c9bee4], edx
mov dword ptr ds:[unk_c9bee8], eax
loc_7f67c1:
mov eax, dword ptr ds:[__RwD3DDevice]
push offset unk_c97c30
push ebp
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
xor eax, eax
mov dword ptr ds:[unk_c9808c], ebp
mov dword ptr ds:[unk_c98090], eax
mov dword ptr ds:[unk_c98094], eax
mov dword ptr ds:[unk_c98098], eax
mov dword ptr ds:[unk_c9809c], eax
call near ptr sub_7f6b00
call near ptr sub_7f6b40
mov eax, dword ptr ds:[LightsCache]
mov dword ptr ds:[MaxNumLights], ebp
cmp eax, ebp
je short loc_7f6849
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
call dword ptr [ecx + 0138h]
add esp, 4
mov dword ptr ds:[LightsCache], ebp
loc_7f6849:
call near ptr __rwD3D9RasterOpen
call near ptr __rwD3D9Im2DRenderOpen
call near ptr __rwD3D9RenderStateOpen
call near ptr __rwD3D9VertexBufferManagerOpen
mov eax, 1
pop edi
pop esi
mov dword ptr ds:[_SystemStarted], eax
pop ebp
add esp, 0470h
ret
loc_7f6871:
mov edx, dword ptr [esp + 048Ch]
mov eax, dword ptr [esp + 0488h]
mov ecx, dword ptr [esp + 0484h]
push edx
push eax
push ecx
call near ptr sub_7f7100
add esp, 0Ch
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f689b:
mov edx, dword ptr [esp + 048Ch]
mov eax, dword ptr [esp + 0488h]
mov ecx, dword ptr [esp + 0484h]
push edx
push eax
push ecx
call near ptr _D3D9DeviceSystemStandards
add esp, 0Ch
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f68c5:
mov eax, dword ptr ds:[__RwD3DDevice]
push eax
mov edx, dword ptr [eax]
call dword ptr [edx + 010h]
mov ecx, dword ptr [esp + 0484h]
pop edi
pop esi
pop ebp
mov dword ptr [ecx], eax
mov eax, 1
add esp, 0470h
ret
loc_7f68e8:
call near ptr __rwProcessorInitialize
mov eax, dword ptr ds:[__rwD3D9CPUSupportsSSE]
xor ebp, ebp
cmp eax, ebp
je short loc_7f690f
stmxcsr dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 0Ch]
or eax, 08000h
mov dword ptr [esp + 0Ch], eax
ldmxcsr dword ptr [esp + 0Ch]
loc_7f690f:
push offset __rwIntelx86AsmMatrixMultiply
call near ptr __rwMatrixSetMultFn
mov eax, dword ptr ds:[__rwD3D9CPUSupportsSSE]
add esp, 4
cmp eax, ebp
je short loc_7f698b
cmp dword ptr ds:[__rwD3D9CPUSupportsSSE2], ebp
je short loc_7f6960
cmp dword ptr ds:[__rwD3D9CPUSupports3DNow], ebp
jne short loc_7f6960
push offset __rwIntelSSEP4V3dTransformVectors
push offset __rwIntelSSEP4V3dTransformVector
push offset __rwIntelSSEP4V3dTransformPoints
push offset __rwIntelSSEP4V3dTransformPoint
call near ptr __rwVectorSetMultFn
add esp, 010h
mov eax, 1
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f6960:
push offset __rwIntelSSEV3dTransformVectors
push offset __rwIntelSSEV3dTransformVector
push offset __rwIntelSSEV3dTransformPoints
push offset __rwIntelSSEV3dTransformPoint
call near ptr __rwVectorSetMultFn
add esp, 010h
mov eax, 1
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f698b:
push offset __rwIntelx86AsmV3dTransformVectors
push offset __rwIntelx86AsmV3dTransformVector
push offset __rwIntelx86AsmV3dTransformPoints
push offset __rwIntelx86AsmV3dTransformPoint
call near ptr __rwVectorSetMultFn
add esp, 010h
mov eax, 1
pop edi
pop esi
pop ebp
add esp, 0470h
ret
loc_7f69b6:
mov eax, dword ptr ds:[unk_c9bf58]
mov ecx, dword ptr ds:[unk_c9bf5c]
cmp eax, ecx
jb short loc_7f69dd
mov edx, dword ptr [esp + 0484h]
pop edi
pop esi
pop ebp
mov dword ptr [edx], eax
mov eax, 1
add esp, 0470h
ret
loc_7f69dd:
mov eax, dword ptr [esp + 0484h]
pop edi
pop esi
pop ebp
mov dword ptr [eax], ecx
mov eax, 1
add esp, 0470h
ret
loc_7f69f5:
mov ecx, dword ptr [esp + 0484h]
mov word ptr [ecx], 2
loc_7f6a01:
pop edi
pop esi
mov eax, 1
pop ebp
add esp, 0470h
ret
loc_7f6a10:
pop edi
pop esi
xor eax, eax
pop ebp
add esp, 0470h
ret
loc_7f6a1c:
dd offset loc_7f62fa
dd offset loc_7f64a2
dd offset loc_7f669a
dd offset loc_7f6871
dd offset loc_7f62cb
dd offset loc_7f60d9
dd offset loc_7f6105
dd offset loc_7f5f8d
dd offset loc_7f626d
dd offset loc_7f6a10
dd offset loc_7f624f
dd offset loc_7f689b
dd offset loc_7f68c5
dd offset loc_7f64ed
dd offset loc_7f6510
dd offset loc_7f6558
dd offset loc_7f6576
dd offset loc_7f68e8
dd offset loc_7f6a10
dd offset loc_7f69b6
dd offset loc_7f6a10
dd offset loc_7f6a10
dd offset loc_7f69f5
loc_7f6a78:
dd offset loc_7f6010
dd offset loc_7f6017
dd offset loc_7f601e
loc_7f6a84:
db 00h,00h,01h,01h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
loc_7f6a94:
dd offset loc_7f6176
dd offset loc_7f617d
dd offset loc_7f6184
loc_7f6aa0:
db 00h,00h,01h,01h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
loc_7f6ab0:
dd offset loc_7f61c8
dd offset loc_7f61df
dd offset loc_7f61f6
dd offset loc_7f6224
dd offset loc_7f620d
dd offset loc_7f623b
loc_7f6ac8:
db 00h,01h,02h,03h,04h,05h,05h,05h,05h,05h,05h,05h,05h,05h,00h,090h
loc_7f6ad8:
dd offset loc_7f6421
dd offset loc_7f6428
dd offset loc_7f642f
loc_7f6ae4:
db 00h,00h,01h,01h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
