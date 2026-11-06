.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z15FindPlayerCoorsi:near
extern _ZN7CVector9NormaliseEv:near
extern _printf:near
extern aDone:byte
extern fMinusOne:byte
extern fZero:byte
extern unk_858b38:byte
extern unk_858b8c:byte
extern unk_858c58:byte
extern unk_858cc4:byte
extern unk_858f34:byte
extern unk_858f40:byte
extern unk_858fdc:byte
extern unk_c7f17c:byte
extern unk_c7f87c:byte
public _ZN12CCheckpoints6UpdateEv
public loc_7229e7
public loc_722a06
public loc_722a1f
public loc_722a24
public loc_722a2d
public loc_722a34
public loc_722a53
public loc_722a72
public loc_722a8b
public loc_722a90
public loc_722a9b
public loc_722aa4
public loc_722abd
public loc_722aee
public loc_722b01
public loc_722b2e
public loc_722b46
public loc_722b5f
public loc_722b64
public loc_722b6f
public loc_722b78
public loc_722b84
public loc_722bb5
public loc_722bc8
public loc_722bf7
public loc_722c16
public loc_722c23
.text segment byte public use32 'CODE'
_ZN12CCheckpoints6UpdateEv:
sub esp, 0Ch
push ebx
push ebp
push esi
push edi
lea eax, [esp + 010h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
mov esi, offset unk_c7f17c
xor bl, bl
mov edi, 7
mov ebp, 8
loc_7229e7:
cmp word ptr [esi - 024h], 5
jne short loc_722a53
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne short loc_722a06
cmp byte ptr [esi - 021h], bl
je short loc_722a06
mov byte ptr [esi - 021h], bl
loc_722a06:
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[unk_858f40]
fnstsw ax
test ah, 5
jp short loc_722a1f
cmp byte ptr [esi - 021h], bl
jne short loc_722a24
mov byte ptr [esi - 021h], 1
loc_722a1f:
cmp byte ptr [esi - 021h], bl
je short loc_722a2d
loc_722a24:
mov dword ptr [esi + 010h], 03DCCCCCDh
jmp short loc_722a34
loc_722a2d:
mov dword ptr [esi + 010h], 0BDCCCCCDh
loc_722a34:
fld dword ptr [esi + 010h]
lea ecx, [esi - 8]
fadd dword ptr [ecx]
fstp dword ptr [ecx]
fld dword ptr [esi - 4]
fadd dword ptr [esi + 010h]
fstp dword ptr [esi - 4]
fld dword ptr [esi + 010h]
fadd dword ptr [esi]
fstp dword ptr [esi]
call near ptr _ZN7CVector9NormaliseEv
loc_722a53:
cmp word ptr [esi - 024h], 6
jne short loc_722abd
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[unk_858f34]
fnstsw ax
test ah, 041h
jne short loc_722a72
cmp byte ptr [esi - 021h], bl
je short loc_722a72
mov byte ptr [esi - 021h], bl
loc_722a72:
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_722a8b
cmp byte ptr [esi - 021h], bl
jne short loc_722a90
mov byte ptr [esi - 021h], 1
loc_722a8b:
cmp byte ptr [esi - 021h], bl
je short loc_722a9b
loc_722a90:
fld dword ptr [esi + 010h]
fadd dword ptr ds:[unk_858c58]
jmp short loc_722aa4
loc_722a9b:
fld dword ptr [esi + 010h]
fsub dword ptr ds:[unk_858c58]
loc_722aa4:
fstp dword ptr [esi + 010h]
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_722abd
mov word ptr [esi - 024h], 0101h
loc_722abd:
cmp word ptr [esi - 024h], di
jne near ptr loc_722b84
fld dword ptr [esp + 010h]
fsub dword ptr [esi - 014h]
fld dword ptr [esp + 014h]
fsub dword ptr [esi - 010h]
fld st(1)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_722aee
fxch st(1)
fmul dword ptr ds:[fMinusOne]
fxch st(1)
loc_722aee:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_722b01
fmul dword ptr ds:[fMinusOne]
loc_722b01:
fld dword ptr [esi + 8]
fld st(1)
fmul st(0), st(2)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
fcompp
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 1
fstp st(0)
jne short loc_722b2e
mov word ptr [esi - 024h], bp
mov dword ptr [esi + 010h], 0BDCCCCCDh
jmp short loc_722b84
loc_722b2e:
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 041h
jne short loc_722b46
cmp byte ptr [esi - 021h], bl
je short loc_722b46
mov byte ptr [esi - 021h], bl
loc_722b46:
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[unk_858fdc]
fnstsw ax
test ah, 5
jp short loc_722b5f
cmp byte ptr [esi - 021h], bl
jne short loc_722b64
mov byte ptr [esi - 021h], 1
loc_722b5f:
cmp byte ptr [esi - 021h], bl
je short loc_722b6f
loc_722b64:
fld dword ptr [esi + 010h]
fadd dword ptr ds:[unk_858b38]
jmp short loc_722b78
loc_722b6f:
fld dword ptr [esi + 010h]
fsub dword ptr ds:[unk_858b38]
loc_722b78:
fstp dword ptr [esi + 010h]
fld dword ptr [esi + 010h]
fadd dword ptr [esi - 0Ch]
fstp dword ptr [esi - 0Ch]
loc_722b84:
cmp word ptr [esi - 024h], bp
jne near ptr loc_722c23
fld dword ptr [esp + 010h]
fsub dword ptr [esi - 014h]
fld dword ptr [esp + 014h]
fsub dword ptr [esi - 010h]
fld st(1)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_722bb5
fxch st(1)
fmul dword ptr ds:[fMinusOne]
fxch st(1)
loc_722bb5:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_722bc8
fmul dword ptr ds:[fMinusOne]
loc_722bc8:
fld dword ptr [esi + 8]
fld st(1)
fmul st(0), st(2)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
fcompp
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp short loc_722bf7
mov word ptr [esi - 024h], di
mov byte ptr [esi - 021h], 1
mov dword ptr [esi + 010h], 03CA3D70Ah
loc_722bf7:
fld dword ptr [esp + 018h]
fsub dword ptr ds:[unk_858f34]
fcomp dword ptr [esi - 0Ch]
fnstsw ax
test ah, 5
jp short loc_722c16
fld dword ptr [esi + 010h]
fadd dword ptr [esi - 0Ch]
fstp dword ptr [esi - 0Ch]
jmp short loc_722c23
loc_722c16:
push offset aDone
call near ptr _printf
add esp, 4
loc_722c23:
add esi, 038h
cmp esi, offset unk_c7f87c
jl near ptr loc_7229e7
pop edi
pop esi
pop ebp
pop ebx
add esp, 0Ch
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
