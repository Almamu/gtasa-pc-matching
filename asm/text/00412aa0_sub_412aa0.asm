.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern fZero:byte
extern unk_9655d0:byte
public sub_412aa0
public loc_412b4a
public loc_412b52
.text segment byte public use32 'CODE'
sub_412aa0:
sub esp, 018h
mov ecx, dword ptr [esp + 01Ch]
fld dword ptr [ecx + 010h]
push esi
fsub dword ptr [ecx]
mov esi, dword ptr [esp + 024h]
fld dword ptr [ecx + 014h]
push edi
fsub dword ptr [ecx + 4]
fld dword ptr [ecx + 018h]
fsub dword ptr [ecx + 8]
fld st(0)
fmul st(0), st(1)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 024h]
fld dword ptr [esi]
fsub dword ptr [ecx]
fstp dword ptr [esp + 8]
fld dword ptr [esi + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esi + 8]
fsub dword ptr [ecx + 8]
fst dword ptr [esp + 010h]
fmul st(0), st(1)
fld dword ptr [esp + 0Ch]
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul st(0), st(4)
faddp st(1), st(0)
fchs
fstp st(3)
fstp st(0)
fstp st(0)
fld dword ptr [esi + 0Ch]
fld st(1)
fmul st(0), st(2)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [esp + 8]
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
fsubp st(1), st(0)
fmul dword ptr [esp + 024h]
fsubp st(1), st(0)
fstp st(1)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_412b52
fstp st(0)
fstp st(0)
loc_412b4a:
pop edi
xor al, al
pop esi
add esp, 018h
ret
loc_412b52:
fxch st(1)
fchs
fxch st(1)
fsqrt
fsubp st(1), st(0)
fdiv dword ptr [esp + 024h]
fst dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_412b4a
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
je short loc_412b4a
fld dword ptr [esp + 024h]
mov edi, dword ptr [esp + 030h]
fcomp dword ptr [edi]
fnstsw ax
test ah, 5
jp short loc_412b4a
fld dword ptr [ecx + 010h]
fsub dword ptr [ecx]
fld dword ptr [ecx + 014h]
fsub dword ptr [ecx + 4]
fld dword ptr [ecx + 018h]
fsub dword ptr [ecx + 8]
fstp dword ptr [esp + 01Ch]
fxch st(1)
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 8]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 8]
fadd dword ptr [ecx]
fstp dword ptr [esp + 8]
fxch st(1)
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 0Ch]
fadd dword ptr [ecx + 8]
lea ecx, [esp + 014h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 8]
fsub dword ptr [esi]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 8]
mov ecx, eax
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0Ch]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 014h]
lea ecx, [eax + 010h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 018h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 8], edx
lea ecx, [eax + 023h]
add esi, 010h
mov dx, word ptr [esi]
mov word ptr [ecx], dx
mov dl, byte ptr [esi + 2]
mov byte ptr [ecx + 2], dl
xor cl, cl
mov byte ptr [eax + 020h], cl
mov byte ptr [eax + 021h], cl
mov eax, dword ptr [esp + 024h]
mov dword ptr [edi], eax
mov eax, dword ptr ds:[unk_9655d0]
add eax, 2
pop edi
mov dword ptr ds:[unk_9655d0], eax
mov al, 1
pop esi
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
