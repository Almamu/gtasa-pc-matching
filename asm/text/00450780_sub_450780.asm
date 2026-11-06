.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPathNode__GetCoors:near
extern CVector__Add:near
extern CVector__Scale_0:near
extern _ZN7CVector9NormaliseEv:near
extern _radToDeg:byte
extern unk_858620:byte
extern unk_859aa8:byte
public sub_450780
public loc_4507d4
public loc_45086a
public loc_450927
public loc_45092f
public loc_450931
.text segment byte public use32 'CODE'
sub_450780:
mov eax, dword ptr [esp + 8]
sub esp, 030h
push ebx
push esi
xor ebx, ebx
db 066h,03Dh,0FFh,0FFh ; cmp ax, 0xffff
push edi
je near ptr loc_450927
mov esi, dword ptr [esp + 048h]
db 066h,081h,0FEh,0FFh,0FFh ; cmp si, 0xffff
je near ptr loc_450927
movzx eax, ax
lea edx, [ecx + eax*4 + 0804h]
cmp dword ptr [edx], ebx
je near ptr loc_450927
movzx eax, si
lea eax, [ecx + eax*4 + 0804h]
cmp dword ptr [eax], ebx
je near ptr loc_450927
mov ecx, dword ptr [esp + 050h]
cmp ecx, ebx
je short loc_4507d4
mov byte ptr [ecx], 1
loc_4507d4:
mov esi, dword ptr [esp + 044h]
mov edi, dword ptr [esp + 048h]
mov ecx, dword ptr [edx]
shr esi, 010h
shr edi, 010h
imul esi, esi, 01Ch
imul edi, edi, 01Ch
push ebp
mov ebp, dword ptr [eax]
add esi, ecx
lea ecx, [esp + 01Ch]
add edi, ebp
push ecx
mov ecx, edi
call near ptr CPathNode__GetCoors
lea edx, [esp + 010h]
push edx
mov ecx, esi
mov ebp, eax
call near ptr CPathNode__GetCoors
fld dword ptr [ebp + 4]
mov ecx, edi
fsub dword ptr [eax + 4]
lea eax, [esp + 028h]
push eax
fstp dword ptr [esp + 050h]
call near ptr CPathNode__GetCoors
mov ecx, dword ptr [eax]
lea edx, [esp + 034h]
mov dword ptr [esp + 048h], ecx
push edx
mov ecx, esi
call near ptr CPathNode__GetCoors
fld dword ptr [esp + 048h]
fsub dword ptr [eax]
mov eax, dword ptr [esp + 050h]
pop ebp
fchs
fld dword ptr [esp + 048h]
fpatan
fmul dword ptr ds:[_radToDeg]
fstp dword ptr [eax]
cmp byte ptr [esi + 016h], bl
jne short loc_45086a
mov edi, dword ptr [esp + 040h]
push edi
mov ecx, esi
call near ptr CPathNode__GetCoors
mov eax, edi
pop edi
pop esi
pop ebx
add esp, 030h
ret 014h
loc_45086a:
lea ecx, [esp + 030h]
push ecx
mov ecx, edi
call near ptr CPathNode__GetCoors
lea edx, [esp + 024h]
push edx
mov ecx, esi
mov ebx, eax
call near ptr CPathNode__GetCoors
fld dword ptr [ebx]
fsub dword ptr [eax]
lea eax, [esp + 030h]
push eax
mov ecx, edi
fstp dword ptr [esp + 010h]
call near ptr CPathNode__GetCoors
lea ecx, [esp + 024h]
push ecx
mov ecx, esi
mov edi, eax
call near ptr CPathNode__GetCoors
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
lea ecx, [esp + 0Ch]
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 0Ch]
movzx eax, byte ptr [esi + 016h]
mov edx, dword ptr [esp + 010h]
fchs
mov dword ptr [esp + 044h], eax
fstp dword ptr [esp + 01Ch]
push ecx
fild dword ptr [esp + 048h]
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 01Ch], edx
lea edx, [esp + 034h]
fmul dword ptr ds:[unk_858620]
mov dword ptr [esp + 024h], 0
fadd dword ptr ds:[unk_859aa8]
fstp dword ptr [esp]
push ecx
push edx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea eax, [esp + 028h]
push eax
mov ecx, esi
call near ptr CPathNode__GetCoors
mov esi, dword ptr [esp + 044h]
push eax
push esi
call near ptr CVector__Add
add esp, 0Ch
pop edi
mov eax, esi
pop esi
pop ebx
add esp, 030h
ret 014h
loc_450927:
mov eax, dword ptr [esp + 050h]
cmp eax, ebx
je short loc_450931
loc_45092f:
mov byte ptr [eax], bl
loc_450931:
mov eax, dword ptr [esp + 040h]
pop edi
pop esi
mov dword ptr [eax], ebx
mov dword ptr [eax + 4], ebx
mov dword ptr [eax + 8], ebx
pop ebx
add esp, 030h
ret 014h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
