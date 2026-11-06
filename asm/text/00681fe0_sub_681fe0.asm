.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern unk_858b8c:byte
extern unk_858cb0:byte
extern unk_858f34:byte
public sub_681fe0
public loc_681ff7
public loc_681ffa
public loc_68201d
public loc_682020
public loc_6820c2
public loc_682126
public loc_682128
public loc_682183
public loc_68218b
public loc_6821a0
public loc_68225c
.text segment byte public use32 'CODE'
sub_681fe0:
sub esp, 050h
push ebx
push esi
mov esi, ecx
mov ecx, dword ptr [esp + 05Ch]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_681ff7
add eax, 030h
jmp short loc_681ffa
loc_681ff7:
lea eax, [ecx + 4]
loc_681ffa:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], eax
mov eax, dword ptr [esi + 038h]
mov dword ptr [esp + 028h], ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
mov dword ptr [esp + 02Ch], edx
je short loc_68201d
lea eax, [ecx + 030h]
jmp short loc_682020
loc_68201d:
add eax, 4
loc_682020:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], ecx
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 028h]
mov dword ptr [esp + 038h], edx
mov dword ptr [esp + 03Ch], eax
lea ecx, [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 018h]
fld dword ptr [esi + 03Ch]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fld dword ptr [esp + 014h]
fmul st(0), st(2)
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 018h]
fmul st(0), st(2)
fstp dword ptr [esp + 048h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 010h]
fld dword ptr [esp + 01Ch]
cmp eax, 04B4h
fld dword ptr [esp + 020h]
je near ptr loc_6821a0
fld dword ptr [esp + 024h]
xor bl, bl
xor edx, edx
loc_6820c2:
cmp edx, 0Ah
jg near ptr loc_68225c
fld st(2)
xor cl, cl
fsub dword ptr [esp + 028h]
fld st(2)
fsub dword ptr [esp + 02Ch]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcom dword ptr ds:[unk_858cb0]
fnstsw ax
test ah, 5
jp short loc_682126
fsubr dword ptr ds:[unk_858f34]
mov cl, 1
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fstp dword ptr [esp + 044h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 040h]
faddp st(4), st(0)
fld dword ptr [esp + 044h]
faddp st(3), st(0)
faddp st(1), st(0)
jmp short loc_682128
loc_682126:
fstp st(0)
loc_682128:
fld st(2)
fsub dword ptr [esp + 034h]
fld st(2)
fsub dword ptr [esp + 038h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcom dword ptr ds:[unk_858cb0]
fnstsw ax
test ah, 5
jp short loc_682183
fsubr dword ptr ds:[unk_858f34]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fstp dword ptr [esp + 050h]
fmul dword ptr [esp + 018h]
fxch st(3)
fsub dword ptr [esp + 04Ch]
fxch st(3)
fxch st(2)
fsub dword ptr [esp + 050h]
fxch st(2)
fsubp st(1), st(0)
jmp short loc_68218b
loc_682183:
test cl, cl
fstp st(0)
jne short loc_68218b
mov bl, 1
loc_68218b:
inc edx
test bl, bl
je near ptr loc_6820c2
fst dword ptr [esp + 024h]
fxch st(1)
fst dword ptr [esp + 020h]
fstp st(1)
loc_6821a0:
fld dword ptr [esp + 010h]
mov eax, dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858b8c]
pop esi
pop ebx
fst dword ptr [esp + 054h]
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858b8c]
db 0D9h,054h,024h,00h ; fst dword ptr [esp]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 4]
fstp dword ptr [esp + 04Ch]
fld st(2)
fsub st(0), st(1)
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax], ecx
fstp st(0)
fsub dword ptr [esp + 048h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 030h]
fsub dword ptr [esp + 04Ch]
mov dword ptr [eax + 4], edx
db 08Bh,054h,024h,00h ; mov edx, dword ptr [esp]
mov dword ptr [esp + 048h], edx
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 034h]
fadd st(0), st(1)
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr [esp + 05Ch]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 04Ch], eax
fstp st(0)
mov dword ptr [ecx], edx
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 030h]
fadd dword ptr [esp + 01Ch]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 034h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [ecx + 8], edx
add esp, 050h
ret 0Ch
loc_68225c:
fstp dword ptr [esp + 024h]
mov byte ptr [esi + 05Ch], 1
pop esi
fstp dword ptr [esp + 01Ch]
pop ebx
fstp st(0)
add esp, 050h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
