.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern fOne:byte
extern fZero:byte
extern unk_858c54:byte
extern unk_858c7c:byte
extern unk_858f50:byte
extern unk_8ccca8:byte
extern unk_8cccac:byte
extern unk_8cccb0:byte
extern unk_b6ec60:byte
extern unk_b6f980:byte
extern unk_b70004:byte
extern unk_b70008:byte
extern unk_b7000c:byte
extern unk_b70010:byte
extern unk_b70014:byte
extern unk_b70018:byte
extern unk_b7001c:byte
extern unk_b70020:byte
extern unk_b70024:byte
public sub_512ef0
public loc_512f23
public loc_512f57
public loc_512f84
public loc_512f9f
public loc_512fb0
public loc_512fc0
public loc_512fc7
public loc_512ff6
public loc_513020
public loc_51304a
public loc_51304d
public loc_5131ef
public loc_51320a
.text segment byte public use32 'CODE'
sub_512ef0:
mov al, byte ptr [esp + 8]
sub esp, 034h
test al, al
push ebx
push esi
mov ebx, ecx
je short loc_512f23
call near ptr _rand
mov dword ptr [esp + 8], eax
fild dword ptr [esp + 8]
fmul dword ptr ds:[unk_858c7c]
fcomp dword ptr ds:[unk_858f50]
fnstsw ax
test ah, 041h
je near ptr loc_51320a
loc_512f23:
mov ecx, dword ptr ds:[unk_b6f980]
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne near ptr loc_51320a
mov edx, dword ptr [esp + 040h]
test edx, edx
je near ptr loc_51320a
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
jge short loc_512f57
fadd dword ptr ds:[unk_858c54]
loc_512f57:
fsub dword ptr ds:[unk_b6ec60]
fsub dword ptr ds:[unk_b70024]
fdiv dword ptr ds:[unk_8cccb0]
fst dword ptr [esp + 040h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_512f84
mov dword ptr [esp + 040h], 03F800000h
jmp short loc_512fb0
loc_512f84:
fld dword ptr [esp + 040h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_512f9f
mov dword ptr [esp + 040h], 0
jmp short loc_512fc0
loc_512f9f:
fld dword ptr [esp + 040h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 1
jne short loc_512fc0
loc_512fb0:
mov al, byte ptr ds:[unk_b70020]
test al, al
mov byte ptr ds:[unk_b70020], 0
jne short loc_512fc7
loc_512fc0:
mov byte ptr ds:[unk_b70020], 1
loc_512fc7:
mov eax, dword ptr ds:[unk_b7001c]
test al, 1
jne short loc_512ff6
or eax, 1
mov dword ptr ds:[unk_b7001c], eax
mov dword ptr ds:[unk_b70010], 0
mov dword ptr ds:[unk_b70014], 0
mov dword ptr ds:[unk_b70018], 0
loc_512ff6:
test al, 2
jne short loc_513020
or eax, 2
mov dword ptr ds:[unk_b7001c], eax
mov dword ptr ds:[unk_b70004], 0
mov dword ptr ds:[unk_b70008], 0
mov dword ptr ds:[unk_b7000c], 0BF000000h
loc_513020:
lea esi, [ebx + 019Ch]
push ebp
push edi
mov eax, esi
mov edi, dword ptr [eax]
mov dword ptr [esp + 02Ch], edi
mov edi, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
mov eax, dword ptr [ecx + 014h]
test eax, eax
mov dword ptr [esp + 030h], edi
je short loc_51304a
add eax, 030h
jmp short loc_51304d
loc_51304a:
lea eax, [ecx + 4]
loc_51304d:
mov edi, dword ptr [eax]
mov ecx, esi
mov dword ptr [ecx], edi
mov edi, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edi
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov dword ptr [ebx + 0B4h], 042C80000h
mov ecx, dword ptr [edx + 018h]
push ecx
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
mov ebp, eax
push 5
push ebp
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov edi, eax
push ebp
shl edi, 6
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr ds:[unk_8cccac]
add edi, eax
add edi, 030h
mov edx, dword ptr [edi]
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [edi + 4]
mov dword ptr [esp + 028h], eax
mov ecx, dword ptr [edi + 8]
mov dword ptr [esp + 02Ch], ecx
fadd dword ptr [esp + 02Ch]
fld dword ptr ds:[unk_8ccca8]
lea ebp, [ebx + 0190h]
fmul dword ptr [esp + 058h]
mov edx, ebp
add esp, 010h
fsubp st(1), st(0)
fstp dword ptr [esp + 01Ch]
fld dword ptr ds:[unk_b70004]
fadd dword ptr [esi]
fstp dword ptr [esi]
fld dword ptr ds:[unk_b70008]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr ds:[unk_b7000c]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
fld dword ptr [esp + 014h]
fsub dword ptr [esi]
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 024h]
fsub dword ptr [esi + 8]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
mov ecx, ebp
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
lea edi, [ebx + 01B4h]
mov dword ptr [esp + 020h], 0
mov edx, dword ptr [esp + 020h]
mov ecx, edi
mov dword ptr [ecx], edx
mov dword ptr [esp + 024h], 0
mov eax, dword ptr [esp + 024h]
mov dword ptr [ecx + 4], eax
push edi
lea eax, [esp + 03Ch]
mov dword ptr [esp + 02Ch], 03F800000h
mov edx, dword ptr [esp + 02Ch]
push ebp
push eax
mov dword ptr [ecx + 8], edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 038h]
call near ptr _ZN7CVector9NormaliseEv
push ebp
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 028h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [edi], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [edi + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [edi + 8], eax
mov al, byte ptr [esp + 04Ch]
test al, al
pop edi
pop ebp
je short loc_5131ef
push 1
push 0
push 0
push 1
push 0
push 1
push 1
lea ecx, [esp + 028h]
push ecx
push esi
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_51320a
push 0
push 0
push 0
push 1
push 0
push 0
push 1
lea edx, [esp + 028h]
push edx
push esi
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne short loc_5131ef
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esi], eax
mov dword ptr [esi + 4], ecx
mov dword ptr [esi + 8], edx
loc_5131ef:
mov eax, dword ptr ds:[unk_b6f980]
mov ecx, dword ptr [eax + 01Ch]
and ecx, 0FFFFFF7Fh
pop esi
mov dword ptr [eax + 01Ch], ecx
mov al, 1
pop ebx
add esp, 034h
ret 8
loc_51320a:
pop esi
xor al, al
pop ebx
add esp, 034h
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
