.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern fOne:byte
extern fZero:byte
extern unk_858a10:byte
public _ZN4CPed22OurPedCanSeeThisEntityEP7CEntityb
public loc_5e1678
public loc_5e1685
public loc_5e1697
public loc_5e16a1
public loc_5e16f9
public loc_5e1703
public loc_5e172f
public loc_5e175c
public loc_5e1790
public loc_5e179c
public loc_5e17cc
.text segment byte public use32 'CODE'
_ZN4CPed22OurPedCanSeeThisEntityEP7CEntityb:
sub esp, 044h
push ebx
push ebp
mov ebp, dword ptr [esp + 050h]
push esi
mov esi, dword ptr [ebp + 014h]
test esi, esi
push edi
lea edi, [esi + 030h]
jne short loc_5e1678
lea edi, [ebp + 4]
loc_5e1678:
mov edx, dword ptr [ecx + 014h]
test edx, edx
lea eax, [edx + 030h]
jne short loc_5e1685
lea eax, [ecx + 4]
loc_5e1685:
test esi, esi
fld dword ptr [edi]
fsub dword ptr [eax]
lea edi, [esi + 030h]
fstp dword ptr [esp + 010h]
jne short loc_5e1697
lea edi, [ebp + 4]
loc_5e1697:
test edx, edx
lea eax, [edx + 030h]
jne short loc_5e16a1
lea eax, [ecx + 4]
loc_5e16a1:
fld dword ptr [edi + 4]
mov bl, byte ptr [esp + 05Ch]
test bl, bl
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 014h]
jne short loc_5e16f9
fld dword ptr [esp + 014h]
fmul dword ptr [edx + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [edx + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5e1790
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858a10]
fnstsw ax
test ah, 5
jp near ptr loc_5e1790
loc_5e16f9:
test edx, edx
lea eax, [edx + 030h]
jne short loc_5e1703
lea eax, [ecx + 4]
loc_5e1703:
test esi, esi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 024h], eax
fld dword ptr [esp + 024h]
fadd dword ptr ds:[fOne]
lea eax, [esi + 030h]
fstp dword ptr [esp + 024h]
jne short loc_5e172f
lea eax, [ebp + 4]
loc_5e172f:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
mov cl, byte ptr [ebp + 036h]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
and cl, 7
cmp cl, 3
mov dword ptr [esp + 018h], eax
jne short loc_5e175c
fld dword ptr [esp + 018h]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 018h]
loc_5e175c:
test bl, bl
je short loc_5e179c
push 1
push 0
push 0
push 0
push 1
push 0
push 0
push 1
lea edx, [esp + 07Ch]
push edx
lea eax, [esp + 04Ch]
push eax
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 048h]
push edx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_5e17cc
loc_5e1790:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 044h
ret 8
loc_5e179c:
push 0
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 07Ch]
push eax
lea ecx, [esp + 04Ch]
push ecx
lea edx, [esp + 038h]
push edx
lea eax, [esp + 048h]
push eax
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
jne short loc_5e1790
loc_5e17cc:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 044h
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
