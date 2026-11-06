.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Pi:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN6CWorld17fWeaponSpreadRateE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon16ms_PelletTestColE:byte
extern _ZN9CColModel12AllocateDataEiiiiib:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _rand:near
extern _twoPi:byte
extern unk_858b18:byte
extern unk_858c20:byte
extern unk_858c7c:byte
extern unk_858cc4:byte
extern unk_858fa0:byte
extern unk_8d6128:byte
extern unk_c8a7e0:byte
extern unk_c8a7e4:byte
extern unk_c8a7e8:byte
extern unk_c8a7ec:byte
extern unk_c8a7f0:byte
extern unk_c8a7f4:byte
extern unk_c8a7f8:byte
extern unk_c8a7fc:byte
extern unk_c8a800:byte
extern unk_c8a804:byte
extern unk_c8a808:byte
public _ZN7CWeapon14SetUpPelletColEiP7CEntityS1_R7CVectorR9CColPointR7CMatrix
public loc_73c778
public loc_73c870
public loc_73c90e
public loc_73ca00
public loc_73ca15
public loc_73ca75
public loc_73ca88
public loc_73ca9a
public loc_73caaa
public loc_73cab9
public loc_73cac1
public loc_73cb89
.text segment byte public use32 'CODE'
_ZN7CWeapon14SetUpPelletColEiP7CEntityS1_R7CVectorR9CColPointR7CMatrix:
mov eax, dword ptr ds:[unk_c8a808]
sub esp, 03Ch
test eax, eax
jne short loc_73c778
push 0
push 0
push 0
push 0Fh
push 0
push 0
mov ecx, offset _ZN7CWeapon16ms_PelletTestColE
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov dword ptr [esp + 024h], 0
mov eax, dword ptr [esp + 024h]
mov dword ptr [esp + 028h], 0
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 02Ch], 0
mov edx, dword ptr [esp + 02Ch]
mov dword ptr ds:[unk_c8a800], 03F800000h
mov dword ptr ds:[unk_c8a7f4], eax
mov dword ptr ds:[unk_c8a7f8], ecx
mov dword ptr ds:[unk_c8a7fc], edx
mov byte ptr ds:[unk_c8a804], 0
loc_73c778:
mov eax, dword ptr [esp + 04Ch]
push ebx
push ebp
mov ebp, dword ptr [esp + 058h]
fld dword ptr [ebp]
mov ebx, dword ptr [esp + 048h]
fsub dword ptr [eax]
push esi
mov esi, dword ptr ds:[unk_c8a808]
mov dword ptr [esp + 030h], 0
fstp dword ptr [esp + 024h]
mov dword ptr [esp + 038h], 0
fld dword ptr [ebp + 4]
push edi
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [ebp + 8]
fsub dword ptr [eax + 8]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 02Ch]
mov edx, dword ptr [esi + 010h]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
faddp st(1), st(0)
fsqrt
fmul dword ptr ds:[_ZN6CWorld17fWeaponSpreadRateE]
fmul dword ptr ds:[unk_8d6128]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 060h]
fchs
fstp dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [esp + 038h], eax
mov eax, dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [edx + 8], ecx
mov edx, dword ptr [esp + 060h]
mov dword ptr [esp + 038h], edx
mov edx, dword ptr [esi + 010h]
add edx, 010h
cmp ebx, 1
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 038h]
mov dword ptr [edx + 4], eax
mov dword ptr [edx + 8], ecx
jle near ptr loc_73c90e
fld dword ptr [esp + 060h]
mov edi, 020h
fmul dword ptr ds:[unk_858cc4]
dec ebx
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 060h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858b18]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 060h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 024h]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_73c870:
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[_twoPi]
fsub dword ptr ds:[_Pi]
fstp dword ptr [esp + 014h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
mov edx, dword ptr [esi + 010h]
mov ecx, dword ptr [esp + 020h]
add edx, edi
fmul dword ptr ds:[unk_858c7c]
mov dword ptr [esp + 038h], ecx
fmul dword ptr [esp + 01Ch]
fadd dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fcos
fmul st(0), st(1)
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
fld dword ptr [esp + 014h]
mov dword ptr [edx], eax
fsin
mov dword ptr [edx + 4], ecx
fmul st(0), st(1)
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [edx + 8], ecx
mov edx, dword ptr [esp + 024h]
fstp st(0)
mov dword ptr [esp + 038h], edx
mov edx, dword ptr [esi + 010h]
lea edx, [edi + edx*1 + 010h]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 038h]
mov dword ptr [edx + 4], eax
add edi, 020h
dec ebx
mov dword ptr [edx + 8], ecx
jne near ptr loc_73c870
mov ebx, dword ptr [esp + 050h]
loc_73c90e:
fld dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858fa0]
mov byte ptr [esi + 6], bl
mov eax, ecx
mov edx, ecx
fstp dword ptr ds:[unk_c8a800]
mov dword ptr ds:[_ZN7CWeapon16ms_PelletTestColE], eax
fld dword ptr [esp + 060h]
mov eax, dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858b18]
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 03Ch], edx
mov dword ptr ds:[unk_c8a7e4], edx
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
fld dword ptr [esp + 060h]
mov edx, eax
db 0DCh,0C0h ; fadd st(0), st(0)
mov dword ptr ds:[unk_c8a7e0], ecx
mov ecx, eax
mov dword ptr [esp + 034h], eax
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
mov dword ptr ds:[unk_c8a7e8], edx
mov edx, dword ptr [esp + 058h]
mov dword ptr ds:[unk_c8a7ec], eax
mov dword ptr ds:[unk_c8a7f0], ecx
mov al, byte ptr [edx + 036h]
and al, 7
cmp al, 1
mov dword ptr [esp + 03Ch], ecx
jne near ptr loc_73ca15
fld dword ptr [ebp + 010h]
mov esi, dword ptr [esp + 064h]
fchs
lea ecx, [ebp + 010h]
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
fld dword ptr [ecx + 4]
lea edi, [esi + 010h]
fchs
mov edx, edi
fstp dword ptr [esp + 038h]
fld dword ptr [ecx + 8]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 038h]
fchs
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 8], eax
fld dword ptr [ecx]
fabs
lea edx, [esp + 034h]
fcomp dword ptr ds:[unk_858c20]
push edx
push ecx
mov dword ptr [esp + 044h], 0
fnstsw ax
test ah, 5
lea eax, [esp + 048h]
push eax
jp short loc_73ca00
mov dword ptr [esp + 040h], 03F800000h
jmp near ptr loc_73cab9
loc_73ca00:
mov dword ptr [esp + 040h], 0
mov dword ptr [esp + 044h], 03F800000h
jmp near ptr loc_73cac1
loc_73ca15:
lea ecx, [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
mov esi, dword ptr [esp + 064h]
fabs
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 02Ch]
lea edi, [esi + 010h]
fcomp dword ptr ds:[unk_858c20]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 4], eax
fnstsw ax
mov dword ptr [ecx + 8], edx
test ah, 041h
jne short loc_73ca9a
mov ebx, dword ptr [esp + 054h]
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 3
jne short loc_73ca88
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_73ca75
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_73ca75:
mov ebx, dword ptr [ebx + 014h]
lea edx, [esp + 028h]
push edx
add ebx, 010h
push ebx
lea eax, [esp + 048h]
push eax
jmp short loc_73cac1
loc_73ca88:
mov dword ptr [esp + 034h], 03F800000h
mov dword ptr [esp + 03Ch], 0
jmp short loc_73caaa
loc_73ca9a:
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 03Ch], 03F800000h
loc_73caaa:
lea ecx, [esp + 034h]
push ecx
lea edx, [esp + 02Ch]
lea eax, [esp + 044h]
push edx
push eax
loc_73cab9:
mov dword ptr [esp + 044h], 0
loc_73cac1:
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, esi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
push edi
lea ecx, [esp + 044h]
push esi
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
lea edx, [esi + 020h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
lea eax, [esi + 030h]
mov ecx, ebp
mov esi, dword ptr [ecx]
mov edx, eax
mov dword ptr [edx], esi
mov esi, dword ptr [ecx + 4]
mov dword ptr [edx + 4], esi
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 8], ecx
mov edx, dword ptr [esp + 064h]
mov cl, byte ptr [edx + 036h]
and cl, 7
add esp, 0Ch
cmp cl, 1
je short loc_73cb89
fld dword ptr [esp + 05Ch]
fld st(0)
fmul dword ptr [edi]
fld st(1)
fmul dword ptr [edi + 4]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr [edi + 8]
fstp dword ptr [esp + 03Ch]
fld dword ptr [ebp + 018h]
fmul dword ptr [edi + 8]
fld dword ptr [ebp + 014h]
fmul dword ptr [edi + 4]
faddp st(1), st(0)
fld dword ptr [ebp + 010h]
fmul dword ptr [edi]
faddp st(1), st(0)
fstp dword ptr [esp + 050h]
fmul dword ptr [esp + 050h]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 050h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 050h]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fadd dword ptr [eax]
fstp dword ptr [eax]
fadd dword ptr [eax + 4]
fstp dword ptr [eax + 4]
fld dword ptr [esp + 03Ch]
fadd dword ptr [eax + 8]
fstp dword ptr [eax + 8]
loc_73cb89:
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
