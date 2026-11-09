.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _VideoMemoryRasters:byte
extern _VideoMemoryRastersFreeList:byte
extern __RwD3D9RasterExtOffset:byte
extern __imp__GetClientRect@8:byte
extern __rwD3D9CheckTextureFormat:near
extern _rwD3D9CreateCameraTextureRaster:near
extern _rwD3D9CreateTextureRaster:near
extern _rwD3D9CreateZBufferRaster:near
extern _rxD3D9VideoMemoryRasterListAdd:near
extern unk_c9c048:byte
extern _WindowHandle:byte
public __rwD3D9RasterCreate
public loc_4cced9
public loc_4ccefe
public loc_4ccf21
public loc_4ccf39
public loc_4ccf42
public loc_4ccf6f
public loc_4ccf97
public loc_4ccfa0
public loc_4ccfa7
public loc_4ccfc4
public loc_4ccfd9
public loc_4ccfec
public loc_4cd01d
public loc_4cd02c
.text segment byte public use32 'CODE'
__rwD3D9RasterCreate:
mov eax, dword ptr ds:[__RwD3D9RasterExtOffset]
sub esp, 010h
push ebx
push esi
push edi
mov edi, dword ptr [esp + 024h]
lea esi, [eax + edi*1]
mov eax, dword ptr [esp + 028h]
xor ebx, ebx
mov dword ptr [edi + 4], ebx
mov dword ptr [edi + 8], ebx
mov cl, al
mov dl, al
and cl, 7
mov byte ptr [edi + 020h], cl
and dl, 0F8h
mov byte ptr [edi + 021h], dl
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov byte ptr [esi + 8], bl
mov byte ptr [esi + 0Ah], bl
mov byte ptr [esi + 9], bl
mov byte ptr [esi + 0Bh], 0FFh
mov dword ptr [esi + 0Ch], ebx
mov dword ptr [esi + 018h], ebx
call near ptr __rwD3D9CheckTextureFormat
test eax, eax
db 0Fh,084h,086h,00h,00h,00h ; je 0x4ccf39
cmp dword ptr [edi + 0Ch], ebx
db 0Fh,084h,01Dh,01h,00h,00h ; je 0x4ccfd9
cmp dword ptr [edi + 010h], ebx
db 0Fh,084h,014h,01h,00h,00h ; je 0x4ccfd9
movzx eax, byte ptr [edi + 020h]
cmp eax, 5
db 0Fh,087h,04Bh,01h,00h,00h ; ja 0x4cd01d
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4cd02c]
dd offset loc_4cd02c
loc_4cced9:
mov al, byte ptr [edi + 021h]
test al, al
js near ptr loc_4cd01d
push edi
mov edi, esi
call near ptr _rwD3D9CreateTextureRaster
add esp, 4
test eax, eax
jne near ptr loc_4cd01d
pop edi
pop esi
pop ebx
add esp, 010h
ret
loc_4ccefe:
mov al, byte ptr [edi + 021h]
test al, al
js near ptr loc_4cd01d
push edi
call near ptr _rwD3D9CreateCameraTextureRaster
add esp, 4
test eax, eax
jne near ptr loc_4ccfc4
pop edi
pop esi
pop ebx
add esp, 010h
ret
loc_4ccf21:
mov al, byte ptr [edi + 021h]
test al, al
js near ptr loc_4cd01d
call near ptr _rwD3D9CreateZBufferRaster
test eax, eax
jne near ptr loc_4ccfc4
loc_4ccf39:
pop edi
pop esi
xor eax, eax
pop ebx
add esp, 010h
ret
loc_4ccf42:
mov ecx, dword ptr ds:[_WindowHandle]
lea eax, [esp + 0Ch]
push eax
push ecx
call dword ptr ds:[__imp__GetClientRect@8]
mov al, byte ptr [edi + 021h]
mov cl, 080h
db 084h,0C1h ; test cl, al
jne short loc_4ccf6f
mov edx, dword ptr [esp + 014h]
cmp edx, dword ptr [edi + 0Ch]
jl short loc_4ccf39
mov eax, dword ptr [esp + 018h]
cmp eax, dword ptr [edi + 010h]
jl short loc_4ccf39
loc_4ccf6f:
mov eax, dword ptr ds:[unk_c9c048]
cmp eax, 015h
je short loc_4ccfa0
cmp eax, 016h
je short loc_4ccfa0
cmp eax, 023h
je short loc_4ccfa0
cmp eax, 017h
je short loc_4ccf97
cmp eax, 018h
je short loc_4ccf97
cmp eax, 019h
je short loc_4ccf97
mov dword ptr [edi + 014h], ebx
jmp short loc_4ccfa7
loc_4ccf97:
mov dword ptr [edi + 014h], 010h
jmp short loc_4ccfa7
loc_4ccfa0:
mov dword ptr [edi + 014h], 020h
loc_4ccfa7:
mov edx, dword ptr [edi + 010h]
mov byte ptr [edi + 021h], cl
mov ecx, dword ptr [edi + 0Ch]
mov dword ptr [edi + 018h], ebx
mov dword ptr [edi + 4], ebx
mov dword ptr [edi + 028h], ecx
mov dword ptr [edi + 02Ch], edx
mov eax, dword ptr ds:[unk_c9c048]
mov dword ptr [esi + 018h], eax
loc_4ccfc4:
push edi
call near ptr _rxD3D9VideoMemoryRasterListAdd
add esp, 4
pop edi
pop esi
mov eax, 1
pop ebx
add esp, 010h
ret
loc_4ccfd9:
cmp dword ptr [edi + 014h], ebx
mov byte ptr [edi + 021h], 080h
mov dword ptr [edi + 018h], ebx
jne short loc_4ccfec
mov dword ptr [edi + 014h], 010h
loc_4ccfec:
cmp byte ptr [edi + 020h], 2
jne short loc_4cd01d
mov ecx, dword ptr ds:[_VideoMemoryRastersFreeList]
mov edx, dword ptr ds:[_RwEngineInstance]
push 030411h
push ecx
call dword ptr [edx + 0144h]
mov ecx, dword ptr ds:[_VideoMemoryRasters]
add esp, 8
mov dword ptr [eax], edi
mov dword ptr [eax + 4], ecx
mov dword ptr ds:[_VideoMemoryRasters], eax
loc_4cd01d:
pop edi
pop esi
mov eax, 1
pop ebx
add esp, 010h
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_4cd02c:
dd offset loc_4cced9
dd offset loc_4ccf21
dd offset loc_4ccf42
dd offset loc_4cd01d
dd offset loc_4cced9
dd offset loc_4ccefe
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
