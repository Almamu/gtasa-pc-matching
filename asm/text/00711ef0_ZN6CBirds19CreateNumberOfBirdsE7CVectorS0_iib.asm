.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?birdsInfo:byte
extern _ZN6CBirds13NumberOfBirdsE:byte
extern _ZN6CBirds6aBirdsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern unk_858b38:byte
extern unk_858b3c:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c7c:byte
extern unk_858c80:byte
extern unk_858c98:byte
extern unk_858ca0:byte
extern unk_858fb0:byte
extern unk_872820:byte
extern unk_872824:byte
extern unk_8d5250:byte
extern unk_8d5268:byte
extern unk_8d5280:byte
extern unk_c6aa87:byte
public _ZN6CBirds19CreateNumberOfBirdsE7CVectorS0_iib
public loc_711f09
public loc_711f13
public loc_711f1b
public loc_711f30
public loc_711f37
public loc_711f4c
public loc_712045
public loc_71217f
public loc_71222f
public loc_712245
public loc_7122df
public loc_7122e2
public loc_7122e8
public loc_7122fb
.text segment byte public use32 'CODE'
_ZN6CBirds19CreateNumberOfBirdsE7CVectorS0_iib:
mov eax, dword ptr [esp + 020h]
sub esp, 05Ch
sub eax, 0
je short loc_711f13
dec eax
je short loc_711f09
db 0C7h,044h,024h,00h,00h,00h,020h,042h ; mov dword ptr [esp], 0x42200000
jmp short loc_711f1b
loc_711f09:
db 0C7h,044h,024h,00h,00h,00h,0A0h,042h ; mov dword ptr [esp], 0x42a00000
jmp short loc_711f1b
loc_711f13:
db 0C7h,044h,024h,00h,00h,00h,034h,042h ; mov dword ptr [esp], 0x42340000
loc_711f1b:
mov eax, dword ptr [esp + 078h]
push ebx
xor ebx, ebx
test eax, eax
jle near ptr loc_7122fb
push ebp
push esi
push edi
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_711f30:
xor esi, esi
mov eax, offset _ZN6CBirds6aBirdsE
loc_711f37:
cmp byte ptr [eax], 0
je short loc_711f4c
add eax, 044h
inc esi
cmp eax, offset unk_c6aa87
jl short loc_711f37
jmp near ptr loc_7122e8
loc_711f4c:
cmp esi, 6
jge near ptr loc_7122e8
mov ecx, dword ptr [esp + 070h]
fld dword ptr [esp + 07Ch]
imul esi, esi, 044h
mov edx, dword ptr [esp + 074h]
add esi, offset ?birdsInfo
mov eax, esi
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 078h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
lea ecx, [esp + 018h]
fsub dword ptr [esi]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 080h]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 084h]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 05Ch]
fxch st(1)
fmul dword ptr ds:[unk_858fb0]
fstp dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858fb0]
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858fb0]
fld dword ptr [esp + 060h]
fadd dword ptr [esi]
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
fxch st(1)
mov dword ptr [esp + 07Ch], edx
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
fadd dword ptr [esi + 8]
mov dword ptr [esp + 080h], eax
mov al, byte ptr [esp + 090h]
test al, al
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 084h], ecx
je short loc_712045
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea edx, [esp + 098h]
push edx
push esi
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_7122e8
loc_712045:
call near ptr _rand
fld dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
cdq
fpatan
mov ecx, 01Fh
idiv ecx
mov eax, dword ptr [esp + 010h]
mov dword ptr [esi + 034h], eax
mov eax, dword ptr [esp + 08Ch]
mov ebp, 03E8h
mov byte ptr [esi + 03Fh], 1
mov byte ptr [esi + 038h], 1
mov dword ptr [esi + 028h], 0
mov byte ptr [esi + 040h], 0
mov edi, edx
lea edx, [edi + edi*2]
shl edx, 2
sub ebp, edx
sub eax, 0
mov dword ptr [esp + 014h], edi
mov dword ptr [esi + 02Ch], ebp
fstp dword ptr [esi + 024h]
fld dword ptr [ebx*4 + unk_8d5250]
fadd dword ptr [esi]
fstp dword ptr [esi]
fld dword ptr [ebx*4 + unk_8d5268]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [ebx*4 + unk_8d5280]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
je near ptr loc_712245
dec eax
je near ptr loc_71217f
dec eax
jne near ptr loc_7122e2
fild dword ptr [esp + 014h]
lea ecx, [esi + 018h]
mov ebp, ecx
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858c80]
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
fld dword ptr [esp + 01Ch]
mov dword ptr [ebp], eax
fmul st(0), st(1)
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 034h]
fmul st(0), st(1)
mov dword ptr [ebp + 4], ecx
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
mov dword ptr [ebp + 8], edx
fstp st(0)
lea ebp, [esi + 0Ch]
mov dword ptr [ebp], eax
mov dword ptr [ebp + 4], ecx
mov dword ptr [ebp + 8], edx
call near ptr _rand
and al, 07Fh
add al, 080h
mov byte ptr [esi + 03Bh], al
mov byte ptr [esi + 03Ah], al
mov byte ptr [esi + 039h], al
call near ptr _rand
and al, 07Fh
add al, 080h
mov byte ptr [esi + 03Eh], al
mov byte ptr [esi + 03Dh], al
mov byte ptr [esi + 03Ch], al
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
lea edx, [edi + edi*2]
shl edx, 1
mov eax, 01F4h
fmul dword ptr ds:[unk_858c7c]
sub eax, edx
mov dword ptr [esi + 02Ch], eax
fmul dword ptr ds:[unk_872824]
fadd dword ptr ds:[unk_858b8c]
jmp near ptr loc_7122df
loc_71217f:
fild dword ptr [esp + 014h]
lea ecx, [esi + 018h]
mov ebp, ecx
mov byte ptr [esi + 039h], 01Eh
fmul dword ptr ds:[unk_858b38]
mov byte ptr [esi + 03Ah], 0Fh
mov byte ptr [esi + 03Bh], 0Ah
mov byte ptr [esi + 03Ch], 050h
fadd dword ptr ds:[unk_858b3c]
mov byte ptr [esi + 03Dh], 0Fh
fld dword ptr [esp + 018h]
mov byte ptr [esi + 03Eh], 0Ah
fmul st(0), st(1)
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
fld dword ptr [esp + 01Ch]
mov dword ptr [ebp], eax
fmul st(0), st(1)
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 040h]
fmul st(0), st(1)
mov dword ptr [ebp + 4], ecx
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
mov dword ptr [ebp + 8], edx
fstp st(0)
lea ebp, [esi + 0Ch]
mov dword ptr [ebp], eax
mov dword ptr [ebp + 4], ecx
mov dword ptr [ebp + 8], edx
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
mov eax, 07Dh
sub eax, edi
lea edx, [eax + eax*2]
fmul dword ptr ds:[unk_858c7c]
shl edx, 2
mov dword ptr [esi + 02Ch], edx
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858ca0]
fstp dword ptr [esi + 030h]
call near ptr _rand
test al, 4
je short loc_71222f
mov dword ptr [esi + 02Ch], 0F4240h
loc_71222f:
call near ptr _rand
test al, 8
je near ptr loc_7122e2
mov byte ptr [esi + 040h], 1
jmp near ptr loc_7122e2
loc_712245:
fild dword ptr [esp + 014h]
lea eax, [esi + 018h]
mov edi, eax
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b90]
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
fld dword ptr [esp + 01Ch]
mov dword ptr [edi], eax
fmul st(0), st(1)
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 04Ch]
fmul st(0), st(1)
mov dword ptr [edi + 4], ecx
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
mov dword ptr [edi + 8], edx
fstp st(0)
lea edi, [esi + 0Ch]
mov dword ptr [edi], eax
mov dword ptr [edi + 4], ecx
mov dword ptr [edi + 8], edx
call near ptr _rand
and al, 03Fh
add al, 050h
mov byte ptr [esi + 03Bh], al
mov byte ptr [esi + 03Ah], al
mov byte ptr [esi + 039h], al
call near ptr _rand
and al, 03Fh
sub al, 04Ch
mov byte ptr [esi + 03Eh], al
mov byte ptr [esi + 03Dh], al
mov byte ptr [esi + 03Ch], al
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
mov dword ptr [esi + 02Ch], ebp
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_872820]
fadd dword ptr ds:[unk_858c98]
loc_7122df:
fstp dword ptr [esi + 030h]
loc_7122e2:
inc dword ptr ds:[_ZN6CBirds13NumberOfBirdsE]
loc_7122e8:
mov eax, dword ptr [esp + 088h]
inc ebx
cmp ebx, eax
jl near ptr loc_711f30
pop edi
pop esi
pop ebp
loc_7122fb:
pop ebx
add esp, 05Ch
ret
.text ends
end
