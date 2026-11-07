.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern FindCullZoneForPoint:near
extern SetBigScreenCameraMatrix:near
extern TheCamera:byte
extern _Z15RwRasterDestroyP8RwRaster:near
extern _Z17FindPlayerVehicleib:near
extern _ZN7CMatrixD2Ev:near
extern _ZN8CMirrors11d3dRestoredE:byte
extern _ZN8CMirrors12CreateBufferEv:near
extern _ZN8CMirrors7pBufferE:byte
extern _ZN8CMirrors8pZBufferE:byte
extern _eh_handler_726df0:near
extern a6:byte
extern fZero:byte
extern setCullMatrix:near
extern unk_858c58:byte
extern unk_858c84:byte
extern unk_858cb0:byte
extern unk_8d5df8:byte
extern unk_8d5e58:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
extern unk_c7c618:byte
extern unk_c7c724:byte
extern unk_c7c72a:byte
extern unk_c803d8:byte
extern unk_c803dc:byte
extern unk_c803e0:byte
public _ZN8CMirrors25BeforeConstructRenderListEv
public loc_726e38
public loc_726e50
public loc_726e5c
public loc_726e83
public loc_726e91
public loc_726e96
public loc_726ed5
public loc_726f5e
public loc_726f63
public loc_726f7c
public loc_726ffc
public loc_72701d
public loc_727024
public loc_727042
public loc_72705a
public loc_727066
public loc_7270bf
.text segment byte public use32 'CODE'
_ZN8CMirrors25BeforeConstructRenderListEv:
push -1
push offset _eh_handler_726df0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 05Ch
mov al, byte ptr ds:[_ZN8CMirrors11d3dRestoredE]
push ebx
xor ebx, ebx
db 03Ah,0C3h ; cmp al, bl
push esi
push edi
mov byte ptr [esp + 0Ch], bl
je short loc_726e5c
mov eax, dword ptr ds:[_ZN8CMirrors7pBufferE]
cmp eax, ebx
mov byte ptr ds:[_ZN8CMirrors11d3dRestoredE], bl
je short loc_726e38
push eax
call near ptr _Z15RwRasterDestroyP8RwRaster
add esp, 4
mov dword ptr ds:[_ZN8CMirrors7pBufferE], ebx
loc_726e38:
mov eax, dword ptr ds:[_ZN8CMirrors8pZBufferE]
cmp eax, ebx
je short loc_726e50
push eax
call near ptr _Z15RwRasterDestroyP8RwRaster
add esp, 4
mov dword ptr ds:[_ZN8CMirrors8pZBufferE], ebx
loc_726e50:
mov dword ptr ds:[unk_c7c724], ebx
mov dword ptr ds:[unk_c7c618], ebx
loc_726e5c:
push ebx
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp eax, ebx
je short loc_726e83
mov eax, dword ptr [eax + 0594h]
cmp eax, 3
je near ptr loc_727024
cmp eax, 4
je near ptr loc_727024
loc_726e83:
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebx
je short loc_726e91
add eax, 030h
jmp short loc_726e96
loc_726e91:
mov eax, offset unk_b6f02c
loc_726e96:
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr FindCullZoneForPoint
mov edi, eax
add esp, 0Ch
cmp edi, ebx
je near ptr loc_727024
test byte ptr [edi + 017h], 2
mov byte ptr [esp + 0Ch], 1
je near ptr loc_726f7c
mov byte ptr [esp + 0Ch], bl
mov esi, offset unk_8d5df8
loc_726ed5:
fld dword ptr [esi - 018h]
push offset unk_b6fa74
fadd dword ptr [esi - 0Ch]
push 041000000h
lea ecx, [esp + 01Ch]
push ecx
fadd dword ptr [esi + 0Ch]
mov ecx, offset TheCamera
mov byte ptr ds:[unk_b6f998], bl
fadd dword ptr [esi]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esi - 01Ch]
fadd dword ptr [esi - 010h]
fadd dword ptr [esi + 8]
fadd dword ptr [esi - 4]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esi - 020h]
fadd dword ptr [esi - 014h]
fadd dword ptr [esi - 8]
fadd dword ptr [esi + 4]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne short loc_726f5e
cmp byte ptr ds:[unk_b6f998], bl
je short loc_726f63
push offset unk_b6fabc
push 041000000h
lea edx, [esp + 01Ch]
push edx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
db 03Ah,0C3h ; cmp al, bl
je short loc_726f63
loc_726f5e:
mov byte ptr [esp + 0Ch], 1
loc_726f63:
add esi, 030h
cmp esi, offset unk_8d5e58
jl near ptr loc_726ed5
cmp byte ptr [esp + 0Ch], bl
je near ptr loc_727024
loc_726f7c:
mov eax, dword ptr [edi + 010h]
mov dword ptr ds:[a6], eax
movsx ecx, byte ptr [edi + 016h]
movsx edx, byte ptr [edi + 015h]
movsx eax, byte ptr [edi + 014h]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], edx
fmul dword ptr ds:[unk_858c58]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
fmul dword ptr ds:[unk_858c58]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c58]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_c803d8], ecx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_c803dc], edx
fcom dword ptr ds:[fZero]
fst dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c803e0], eax
movsx ecx, byte ptr [edi + 017h]
fnstsw ax
test ah, 5
mov dword ptr ds:[unk_c7c618], ecx
jp short loc_726ffc
fchs
loc_726ffc:
fcomp dword ptr ds:[unk_858cb0]
mov dword ptr ds:[unk_c7c724], 2
fnstsw ax
test ah, 041h
je short loc_72701d
mov dword ptr ds:[unk_c7c724], 1
loc_72701d:
call near ptr _ZN8CMirrors12CreateBufferEv
jmp short loc_727066
loc_727024:
mov eax, dword ptr ds:[_ZN8CMirrors7pBufferE]
cmp eax, ebx
mov dword ptr ds:[unk_c7c724], ebx
je short loc_727042
push eax
call near ptr _Z15RwRasterDestroyP8RwRaster
add esp, 4
mov dword ptr ds:[_ZN8CMirrors7pBufferE], ebx
loc_727042:
mov eax, dword ptr ds:[_ZN8CMirrors8pZBufferE]
cmp eax, ebx
je short loc_72705a
push eax
call near ptr _Z15RwRasterDestroyP8RwRaster
add esp, 4
mov dword ptr ds:[_ZN8CMirrors8pZBufferE], ebx
loc_72705a:
mov dword ptr ds:[unk_c7c724], ebx
mov dword ptr ds:[unk_c7c618], ebx
loc_727066:
test byte ptr ds:[unk_c7c618], 2
jne short loc_7270bf
cmp byte ptr ds:[unk_c7c72a], bl
jne short loc_7270bf
mov edx, dword ptr ds:[a6]
mov ecx, dword ptr ds:[unk_c803d8]
push ebx
push edx
mov edx, dword ptr ds:[unk_c803dc]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr ds:[unk_c803e0]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + 8], ecx
push edx
mov ecx, offset TheCamera
call near ptr setCullMatrix
mov ecx, dword ptr [esp + 068h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 068h
ret
loc_7270bf:
mov dword ptr [esp + 060h], ebx
mov dword ptr [esp + 064h], ebx
lea eax, [esp + 020h]
push eax
mov dword ptr [esp + 074h], ebx
call near ptr SetBigScreenCameraMatrix
mov edx, dword ptr ds:[a6]
add esp, 4
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr ds:[unk_c803d8]
push edx
mov edx, dword ptr ds:[unk_c803dc]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr ds:[unk_c803e0]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + 8], ecx
push edx
mov ecx, offset TheCamera
call near ptr setCullMatrix
lea ecx, [esp + 020h]
mov dword ptr [esp + 070h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov ecx, dword ptr [esp + 068h]
pop edi
pop esi
mov dword ptr fs:[0], ecx
pop ebx
add esp, 068h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
