.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern unk_858c98:byte
extern unk_858c9c:byte
public sub_41cd00
public loc_41cd15
public loc_41cd26
public loc_41cd29
public loc_41cd7a
public loc_41cd8c
public loc_41cdde
public loc_41cdf0
public loc_41ce15
public loc_41ce1c
.text segment byte public use32 'CODE'
sub_41cd00:
sub esp, 018h
push edi
mov edi, dword ptr [esp + 024h]
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_41cd15
lea ecx, [edi + 4]
loc_41cd15:
push esi
mov esi, dword ptr [esp + 024h]
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_41cd26
add eax, 030h
jmp short loc_41cd29
loc_41cd26:
lea eax, [esi + 4]
loc_41cd29:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 8]
fstp dword ptr [esp + 8]
fstp dword ptr [esp + 0Ch]
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_41cd7a
add eax, 010h
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
fld dword ptr [esp + 014h]
mov dword ptr [esp + 018h], edx
fld dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], eax
fld dword ptr [esp + 01Ch]
jmp short loc_41cd8c
loc_41cd7a:
fld dword ptr [esi + 010h]
fsin
fchs
fld dword ptr [esi + 010h]
fcos
fld dword ptr ds:[fZero]
loc_41cd8c:
fld dword ptr [esp + 010h]
pop esi
fmul st(0), st(1)
fxch st(2)
fmul dword ptr [esp + 8]
faddp st(2), st(0)
fxch st(2)
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858c9c]
fnstsw ax
fstp st(0)
test ah, 041h
je short loc_41ce15
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_41cdde
add eax, 010h
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 010h]
mov dword ptr [esp + 014h], edx
fld dword ptr [esp + 014h]
mov dword ptr [esp + 018h], eax
fld dword ptr [esp + 018h]
jmp short loc_41cdf0
loc_41cdde:
fld dword ptr [edi + 010h]
fsin
fchs
fld dword ptr [edi + 010h]
fcos
fld dword ptr ds:[fZero]
loc_41cdf0:
fld dword ptr [esp + 0Ch]
fmul st(0), st(1)
fxch st(2)
fmul dword ptr [esp + 8]
faddp st(2), st(0)
fxch st(2)
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858c98]
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_41ce1c
loc_41ce15:
xor al, al
pop edi
add esp, 018h
ret
loc_41ce1c:
mov al, 1
pop edi
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
