.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPopulation__CurrentWorldZone:byte
extern _ZN10CStreaming12RequestModelEii:near
extern __ftol2:near
extern _rand:near
extern sub_40baa0:near
extern unk_858b14:byte
extern unk_858b44:byte
extern unk_8d269c:byte
extern unk_8d26a8:byte
extern unk_8d26b4:byte
extern unk_8d26c0:byte
extern unk_8e4bb0:byte
extern unk_8e4c00:byte
extern unk_8e4c04:byte
extern unk_c0ecc0:byte
extern unk_c0f358:byte
public sub_40bbb0
public loc_40bc10
public loc_40bc67
public loc_40bcbe
public loc_40bd22
public loc_40bd8e
.text segment byte public use32 'CODE'
sub_40bbb0:
push ecx
mov eax, dword ptr [esp + 8]
sub eax, 0
push ebx
push esi
push edi
je near ptr loc_40bcbe
dec eax
je near ptr loc_40bc67
dec eax
jne near ptr loc_40bd8e
push 8
call near ptr sub_40baa0
mov eax, dword ptr ds:[unk_8d26a8]
movsx ecx, word ptr [eax*2 + unk_c0ecc0]
add esp, 4
mov dword ptr [esp + 0Ch], ecx
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b14]
fimul dword ptr [esp + 0Ch]
call near ptr __ftol2
mov ebx, eax
xor esi, esi
nop
loc_40bc10:
mov edx, dword ptr ds:[unk_8d26a8]
movsx ecx, word ptr [edx*2 + unk_c0ecc0]
lea eax, [esi + ebx*1]
cdq
idiv ecx
mov eax, dword ptr ds:[CPopulation__CurrentWorldZone]
mov ecx, dword ptr [eax*4 + unk_8d26a8]
imul ecx, ecx, 015h
push 8
add edx, ecx
movzx edi, word ptr [edx*2 + unk_c0f358]
push edi
call near ptr _ZN10CStreaming12RequestModelEii
mov edx, dword ptr ds:[unk_8e4bb0]
add esp, 8
inc edx
mov dword ptr [esi*4 + unk_8e4c00], edi
inc esi
cmp esi, 8
mov dword ptr ds:[unk_8e4bb0], edx
jl short loc_40bc10
pop edi
pop esi
pop ebx
pop ecx
ret
loc_40bc67:
mov edx, dword ptr ds:[unk_8d269c]
movsx esi, word ptr [edx*2 + unk_c0ecc0]
call near ptr _rand
cdq
idiv esi
mov eax, dword ptr ds:[CPopulation__CurrentWorldZone]
mov ecx, dword ptr [eax*4 + unk_8d269c]
imul ecx, ecx, 015h
push 1
add ecx, edx
movzx esi, word ptr [ecx*2 + unk_c0f358]
call near ptr sub_40baa0
push 8
push esi
call near ptr _ZN10CStreaming12RequestModelEii
mov eax, dword ptr ds:[unk_8e4bb0]
add esp, 0Ch
pop edi
mov dword ptr ds:[unk_8e4c00], esi
inc eax
pop esi
mov dword ptr ds:[unk_8e4bb0], eax
pop ebx
pop ecx
ret
loc_40bcbe:
mov edx, dword ptr ds:[unk_8d26b4]
movsx esi, word ptr [edx*2 + unk_c0ecc0]
call near ptr _rand
cdq
idiv esi
mov esi, edx
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858b44]
call near ptr __ftol2
mov ecx, eax
mov eax, esi
sub eax, ecx
mov ecx, dword ptr ds:[unk_8d26c0]
movsx ecx, word ptr [ecx*2 + unk_c0ecc0]
add eax, 3
mov edx, 0
sets dl
dec edx
and eax, edx
dec ecx
cmp ecx, eax
jge short loc_40bd22
mov eax, ecx
loc_40bd22:
mov ecx, dword ptr ds:[CPopulation__CurrentWorldZone]
mov edx, dword ptr [ecx*4 + unk_8d26b4]
mov ecx, dword ptr [ecx*4 + unk_8d26c0]
imul edx, edx, 015h
imul ecx, ecx, 015h
add edx, esi
movzx esi, word ptr [edx*2 + unk_c0f358]
add ecx, eax
movzx edi, word ptr [ecx*2 + unk_c0f358]
push 2
call near ptr sub_40baa0
push 8
push esi
call near ptr _ZN10CStreaming12RequestModelEii
mov ebx, dword ptr ds:[unk_8e4bb0]
push 8
inc ebx
push edi
mov dword ptr ds:[unk_8e4c00], esi
mov dword ptr ds:[unk_8e4bb0], ebx
call near ptr _ZN10CStreaming12RequestModelEii
mov eax, dword ptr ds:[unk_8e4bb0]
add esp, 014h
inc eax
mov dword ptr ds:[unk_8e4c04], edi
mov dword ptr ds:[unk_8e4bb0], eax
loc_40bd8e:
pop edi
pop esi
pop ebx
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
