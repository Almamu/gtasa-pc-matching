.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector12FromMultiplyERK7CMatrixRKS_:near
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern sub_5f2f70:near
extern unk_86c534:byte
public sub_5ea220
public loc_5ea24d
public loc_5ea250
public loc_5ea271
public loc_5ea2ef
public loc_5ea388
.text segment byte public use32 'CODE'
sub_5ea220:
sub esp, 030h
push esi
mov esi, dword ptr [esp + 038h]
cmp byte ptr [esi + 034h], 4
jne short loc_5ea271
mov eax, dword ptr [esp + 03Ch]
push esi
push eax
lea ecx, [esp + 018h]
call near ptr _ZN7CVector12FromMultiplyERK7CMatrixRKS_
mov ecx, dword ptr [esp + 044h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_5ea24d
add eax, 030h
jmp short loc_5ea250
loc_5ea24d:
lea eax, [ecx + 4]
loc_5ea250:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 02Ch]
push ecx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
pop esi
add esp, 030h
ret
loc_5ea271:
lea edx, [esi + 028h]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
push edi
mov edi, dword ptr [esp + 040h]
mov dword ptr [esp + 014h], eax
lea eax, [esp + 014h]
push eax
mov dword ptr [esp + 01Ch], ecx
lea ecx, [esp + 030h]
push edi
push ecx
mov dword ptr [esp + 028h], edx
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
add esp, 0Ch
mov dword ptr [esp + 8], edx
mov edx, dword ptr [eax + 8]
push esi
mov dword ptr [esp + 010h], ecx
push edi
lea ecx, [esp + 028h]
mov dword ptr [esp + 018h], edx
call near ptr _ZN7CVector12FromMultiplyERK7CMatrixRKS_
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 048h]
fld dword ptr [esp + 024h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
fmul dword ptr [esp + 0Ch]
pop edi
lea esi, [eax + 030h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fchs
jne short loc_5ea2ef
lea esi, [ecx + 4]
loc_5ea2ef:
fld dword ptr [esp + 0Ch]
fmul dword ptr [esi + 8]
fld dword ptr [esp + 4]
fmul dword ptr [esi]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [esi + 4]
faddp st(1), st(0)
fadd st(0), st(1)
fcomp dword ptr ds:[fZero]
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_5ea388
fld dword ptr [esi]
lea ecx, [esp + 010h]
fsub dword ptr [esp + 01Ch]
mov dword ptr [esp + 018h], 0
fstp dword ptr [esp + 010h]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 8]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_86c534]
fnstsw ax
test ah, 041h
jne short loc_5ea388
push 0
push 040000000h
lea eax, [esp + 024h]
push eax
push esi
call near ptr sub_5f2f70
add esp, 010h
cmp eax, 4
jne short loc_5ea388
mov al, 1
pop esi
add esp, 030h
ret
loc_5ea388:
xor al, al
pop esi
add esp, 030h
ret
db 090h
.text ends
end
