.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13FindPlayerPedi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming16ms_aInfoForModelE:byte
extern _ZN10CStreaming20ms_rwObjectInstancesE:byte
extern _ZN5CGame8currAreaE:byte
extern _ZN7CEntity13GetIsOnScreenEv:near
extern _ZN9CRenderer18ms_lowLodDistScaleE:byte
extern unk_858b40:byte
extern unk_8e4cc6:byte
extern unk_9654bd:byte
extern unk_965500:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f118:byte
extern unk_b6f97c:byte
public _ZN10CStreaming29DeleteLeastUsedEntityRwObjectEbj
public loc_409794
public loc_4097d1
public loc_4097e4
public loc_4097e9
public loc_4097f5
public loc_4097f8
public loc_40981b
public loc_409820
public loc_409856
public loc_40985f
public loc_409879
public loc_40988d
public loc_4098c2
public loc_4098f5
public loc_40990a
public loc_409916
public loc_409920
.text segment byte public use32 'CODE'
_ZN10CStreaming29DeleteLeastUsedEntityRwObjectEbj:
sub esp, 018h
push ebx
push ebp
mov ebp, dword ptr ds:[unk_965500]
push esi
push edi
push -1
call near ptr _Z13FindPlayerPedi
mov ebx, eax
mov eax, dword ptr ds:[unk_b6f97c]
fld dword ptr [eax + 084h]
add esp, 4
cmp ebp, offset _ZN10CStreaming20ms_rwObjectInstancesE
fstp dword ptr [esp + 018h]
je near ptr loc_409916
loc_409794:
mov esi, dword ptr [ebp]
mov eax, dword ptr [esi + 01Ch]
test ah, 024h
mov ebp, dword ptr [ebp + 4]
jne near ptr loc_40990a
test ah, 1
fld dword ptr ds:[unk_b6f118]
movsx edi, word ptr [esi + 022h]
mov ecx, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
fmul dword ptr [ecx + 018h]
fstp dword ptr [esp + 010h]
je short loc_4097d1
fld dword ptr ds:[_ZN9CRenderer18ms_lowLodDistScaleE]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
loc_4097d1:
mov eax, dword ptr [esi + 030h]
test eax, eax
je short loc_4097e9
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4097e4
add ecx, 030h
jmp short loc_4097f8
loc_4097e4:
lea ecx, [eax + 4]
jmp short loc_4097f8
loc_4097e9:
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_4097f5
add ecx, 030h
jmp short loc_4097f8
loc_4097f5:
lea ecx, [esi + 4]
loc_4097f8:
mov edx, dword ptr [ecx]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
mov dword ptr [esp + 020h], edx
je short loc_40981b
add ecx, 030h
jmp short loc_409820
loc_40981b:
mov ecx, offset unk_b6f02c
loc_409820:
test eax, eax
fld dword ptr [esp + 01Ch]
fsub dword ptr [ecx]
fld dword ptr [esp + 020h]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 024h]
fsub dword ptr [ecx + 8]
mov ecx, esi
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fstp dword ptr [esp + 014h]
je short loc_40985f
loc_409856:
mov ecx, eax
mov eax, dword ptr [ecx + 030h]
test eax, eax
jne short loc_409856
loc_40985f:
mov al, byte ptr ds:[unk_9654bd]
test al, al
jne short loc_4098c2
mov al, byte ptr [esp + 02Ch]
test al, al
je short loc_409879
call near ptr _ZN7CEntity13GetIsOnScreenEv
test al, al
je short loc_4098c2
loc_409879:
mov al, byte ptr [esi + 02Fh]
mov ecx, dword ptr ds:[_ZN5CGame8currAreaE]
movzx edx, al
cmp edx, ecx
je short loc_40988d
cmp al, 0Dh
jne short loc_4098c2
loc_40988d:
fld dword ptr [esp + 010h]
fadd dword ptr ds:[unk_858b40]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jnp short loc_4098c2
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
fld dword ptr [edx + 024h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_40990a
loc_4098c2:
lea eax, [edi + edi*4]
shl eax, 2
cmp word ptr [eax + _ZN10CStreaming16ms_aInfoForModelE], -1
je short loc_40990a
mov cl, byte ptr [esp + 030h]
test byte ptr [eax + unk_8e4cc6], cl
jne short loc_40990a
test ebx, ebx
je short loc_4098f5
mov eax, dword ptr [ebx + 046Ch]
test ah, 1
jne short loc_4098f5
cmp dword ptr [ebx + 0584h], esi
je short loc_40990a
loc_4098f5:
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 020h]
mov eax, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
cmp word ptr [eax + 8], 0
je short loc_409920
loc_40990a:
cmp ebp, offset _ZN10CStreaming20ms_rwObjectInstancesE
jne near ptr loc_409794
loc_409916:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 018h
ret
loc_409920:
push edi
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
