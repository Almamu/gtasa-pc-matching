.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern fZero:byte
extern unk_8631e4:byte
extern unk_8631e8:byte
extern unk_8cc8c8:byte
extern unk_8cc8cc:byte
extern unk_8cc8d4:byte
public sub_515d80
public loc_515da7
public loc_515daa
public loc_515ebe
public loc_515ec2
public loc_515edb
public loc_515ee4
public loc_515fbe
public loc_515fc2
public loc_516003
.text segment byte public use32 'CODE'
sub_515d80:
mov eax, dword ptr [esp + 4]
sub esp, 030h
test eax, eax
je near ptr loc_516003
mov ecx, dword ptr [esp + 038h]
test ecx, ecx
je near ptr loc_516003
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_515da7
add eax, 030h
jmp short loc_515daa
loc_515da7:
lea eax, [ecx + 4]
loc_515daa:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push esi
mov esi, dword ptr [esp + 040h]
fld dword ptr [esi]
mov dword ptr [esp + 010h], ecx
fsub dword ptr [esp + 010h]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
lea ecx, [esp + 028h]
fstp dword ptr [esp + 4]
push ecx
fld dword ptr [esi + 4]
lea edx, [esp + 8]
fsub dword ptr [esp + 018h]
push edx
lea eax, [esp + 024h]
push eax
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 8]
mov dword ptr [esp + 034h], 0
fsub dword ptr [esp + 024h]
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 03F800000h
fstp dword ptr [esp + 018h]
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_8cc8cc]
lea ecx, [esp + 4]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_8cc8cc]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_8cc8cc]
fstp dword ptr [esp + 030h]
fxch st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 0Ch]
fcomp dword ptr ds:[unk_8631e8]
fnstsw ax
test ah, 5
jp short loc_515ec2
fld dword ptr [esp + 8]
mov dword ptr [esp + 0Ch], 0BF350481h
fmul dword ptr [esp + 8]
fld dword ptr [esp + 4]
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fsqrt
fmul dword ptr ds:[unk_8631e4]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_515ebe
fdivr dword ptr ds:[fOne]
fld dword ptr [esp + 4]
fmul st(0), st(1)
fstp dword ptr [esp + 4]
fmul dword ptr [esp + 8]
fstp dword ptr [esp + 8]
jmp short loc_515edb
loc_515ebe:
fstp st(0)
jmp short loc_515edb
loc_515ec2:
fld dword ptr [esp + 0Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_515ee4
mov dword ptr [esp + 0Ch], 0
loc_515edb:
lea ecx, [esp + 4]
call near ptr _ZN7CVector9NormaliseEv
loc_515ee4:
fld dword ptr ds:[unk_8cc8c8]
fmul dword ptr [esp + 4]
fld dword ptr ds:[unk_8cc8c8]
fmul dword ptr [esp + 8]
fld dword ptr ds:[unk_8cc8c8]
fmul dword ptr [esp + 0Ch]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 010h]
fsub st(0), st(2)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 030h]
fld dword ptr [esi]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
fld dword ptr [esi + 4]
mov dword ptr [esp + 4], ecx
fsub st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 8]
mov edx, dword ptr [esp + 014h]
fsub st(0), st(1)
mov dword ptr [esp + 8], edx
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fstp st(0)
mov dword ptr [esp + 0Ch], eax
fstp st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 038h]
fcomp dword ptr ds:[unk_8cc8d4]
fnstsw ax
test ah, 5
jp short loc_515fbe
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_515fbe
fld dword ptr ds:[unk_8cc8d4]
fdiv dword ptr [esp + 038h]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 4]
fld dword ptr [esp + 8]
fmul st(0), st(1)
fstp dword ptr [esp + 8]
fmul dword ptr [esp + 0Ch]
jmp short loc_515fc2
loc_515fbe:
fld dword ptr [esp + 0Ch]
loc_515fc2:
fld dword ptr [esi]
mov ecx, dword ptr [esp + 044h]
fsub dword ptr [esp + 4]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 8]
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 8]
mov eax, dword ptr [esp + 014h]
fsub st(0), st(1)
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
mov al, 1
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fstp st(0)
mov dword ptr [ecx + 8], edx
pop esi
add esp, 030h
ret 010h
loc_516003:
xor al, al
add esp, 030h
ret 010h
db 090h,090h,090h,090h,090h
.text ends
end
