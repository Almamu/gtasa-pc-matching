.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPlaceable__GetMatrix:near
extern _Z11bIsLampPosti:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CHandShaker5ResetEv:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _max_0:near
extern b:byte
extern fOne:byte
extern fZero:byte
extern gHandShaker:byte
extern sub_50dd70:near
extern sub_517130:near
extern sub_517400:near
extern unk_85862c:byte
extern unk_858b8c:byte
extern unk_858c20:byte
extern unk_859070:byte
extern unk_8595ec:byte
extern unk_859ef8:byte
extern unk_85a994:byte
extern unk_85b328:byte
extern unk_863200:byte
extern unk_8cc488:byte
extern unk_8ccb9c:byte
extern unk_8ccba0:byte
extern unk_8ccba4:byte
extern unk_8ccbac:byte
extern unk_8ccd30:byte
extern unk_8ccd34:byte
extern unk_8ccd38:byte
extern unk_8ccd3c:byte
extern unk_8ccd40:byte
extern unk_8ccd44:byte
extern unk_8ccd48:byte
extern unk_8ccd4c:byte
extern unk_8ccd50:byte
extern unk_8ccd54:byte
extern unk_8ccd58:byte
extern unk_b6ec71:byte
extern unk_b6f059:byte
extern unk_b70068:byte
extern unk_b7006c:byte
extern unk_b70070:byte
extern unk_b70074:byte
extern unk_b70078:byte
public _ZN4CCam20Process_DW_CamManCamEb
public loc_51b1b6
public loc_51b1ce
public loc_51b1f2
public loc_51b2c0
public loc_51b2e3
public loc_51b2fd
public loc_51b337
public loc_51b33a
public loc_51b4cd
public loc_51b4e9
public loc_51b5a9
public loc_51b5f6
public loc_51b60b
public loc_51b675
public loc_51b68a
public loc_51b6c0
public loc_51b741
public loc_51b748
public loc_51b757
public loc_51b76d
public loc_51b7aa
public loc_51b7c1
public loc_51b7da
public loc_51b7f1
public loc_51b808
.text segment byte public use32 'CODE'
_ZN4CCam20Process_DW_CamManCamEb:
sub esp, 0FCh
push ebx
push ebp
push esi
mov esi, ecx
mov byte ptr ds:[unk_b6f059], 0
mov eax, dword ptr [esi + 021Ch]
test eax, eax
push edi
mov dword ptr [esp + 048h], esi
je near ptr loc_51b748
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 2
jne near ptr loc_51b748
lea ecx, [esp + 08Ch]
push ecx
lea edx, [esp + 060h]
push edx
lea eax, [esp + 074h]
push eax
lea ecx, [esp + 058h]
push ecx
lea edx, [esp + 070h]
push edx
lea eax, [esp + 064h]
push eax
lea ecx, [esp + 048h]
push ecx
lea edx, [esp + 058h]
push edx
lea eax, [esp + 044h]
push eax
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 0A4h]
push eax
mov ecx, esi
call near ptr sub_517130
mov eax, dword ptr ds:[unk_b70078]
test al, 1
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esp + 05Ch], edx
jne short loc_51b1b6
or eax, 1
mov dword ptr ds:[unk_b70078], eax
loc_51b1b6:
test al, 2
mov ecx, dword ptr ds:[unk_8ccd58]
jne short loc_51b1ce
or eax, 2
mov dword ptr ds:[unk_b70078], eax
mov dword ptr ds:[unk_b70074], ecx
loc_51b1ce:
mov edi, dword ptr ds:[unk_8cc488]
mov eax, 039h
cmp edi, eax
jne short loc_51b1f2
mov edi, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
mov ebx, dword ptr ds:[unk_8ccb9c]
dec edi
cmp ebx, edi
jae near ptr loc_51b4e9
loc_51b1f2:
mov dword ptr ds:[unk_8cc488], eax
mov eax, dword ptr ds:[unk_8ccbac]
add eax, edx
mov dword ptr ds:[unk_b70074], ecx
mov ecx, offset gHandShaker
mov byte ptr ds:[unk_b6ec71], 0
mov dword ptr ds:[unk_8ccba0], edx
mov dword ptr ds:[unk_8ccba4], eax
call near ptr _ZN11CHandShaker5ResetEv
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_8ccd54]
mov eax, dword ptr ds:[unk_8ccd54]
fld dword ptr [esp + 054h]
push 1
fmul dword ptr ds:[unk_8ccd54]
push 1
fld dword ptr [esp + 060h]
xor ebp, ebp
fmul dword ptr ds:[unk_8ccd54]
push ebp
push ebp
push ebp
fstp dword ptr [esp + 06Ch]
fxch st(1)
lea ecx, [esp + 0B4h]
fadd dword ptr [esp + 02Ch]
push ecx
push 0Fh
lea edx, [esp + 02Ch]
fstp dword ptr [esp + 088h]
push edx
fld dword ptr [esp + 03Ch]
push 1
fadd st(0), st(1)
push eax
lea ecx, [esp + 094h]
push ecx
fstp dword ptr [esp + 09Ch]
fstp st(0)
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 084h]
fstp dword ptr [esp + 0A0h]
call near ptr _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb
xor ebx, ebx
add esp, 02Ch
cmp word ptr [esp + 010h], bx
mov dword ptr [esp + 04Ch], 0461C4000h
jle near ptr loc_51b741
jmp short loc_51b2c0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
mov edi, edi
loc_51b2c0:
movsx esi, bx
mov edi, dword ptr [esp + esi*4 + 0A0h]
mov eax, dword ptr [edi + 01Ch]
test al, 4
lea esi, [esp + esi*4 + 0A0h]
jne short loc_51b2e3
test eax, 040000h
je near ptr loc_51b4cd
loc_51b2e3:
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_51b2fd
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [edi + 014h]
push edx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51b2fd:
mov eax, dword ptr [edi + 014h]
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne near ptr loc_51b4cd
mov edi, dword ptr [esi]
movsx ecx, word ptr [edi + 022h]
push ecx
call near ptr _Z11bIsLampPosti
add esp, 4
test al, al
je near ptr loc_51b4cd
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_51b337
add eax, 030h
jmp short loc_51b33a
loc_51b337:
lea eax, [edi + 4]
loc_51b33a:
fld dword ptr [eax]
fsub dword ptr [esp + 018h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 01Ch]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fst dword ptr [esp + 014h]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 5
jp near ptr loc_51b4cd
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccd50]
fnstsw ax
test ah, 041h
jne near ptr loc_51b4cd
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
add eax, 0Ch
mov edx, dword ptr [eax]
mov dword ptr [esp + 03Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 8]
mov ecx, dword ptr [esi]
lea eax, [esp + 03Ch]
push eax
mov dword ptr [esp + 048h], edx
call near ptr CPlaceable__GetMatrix
push eax
lea ecx, [esp + 088h]
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov dword ptr [esp + 048h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 04Ch], ecx
mov edx, dword ptr [eax + 8]
mov ecx, dword ptr [esi]
add esp, 0Ch
mov dword ptr [esp + 044h], edx
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [esp + 044h]
fsub dword ptr [eax + 014h]
mov ecx, dword ptr [esi]
fstp dword ptr [esp + 044h]
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
fld dword ptr [esp + 040h]
mov dword ptr [esp + 030h], eax
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 054h]
fsub dword ptr [esp + 020h]
mov dword ptr [esp + 034h], ecx
lea ecx, [esp + 030h]
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [esp + 038h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 038h]
fld qword ptr ds:[unk_859ef8]
fabs
fcomp dword ptr ds:[unk_8ccd4c]
fnstsw ax
test ah, 5
jp short loc_51b4cd
push 1
push 1
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 04Ch]
push eax
lea ecx, [esp + 05Ch]
push ecx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_51b4cd
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 040h]
mov ebp, dword ptr [esi]
mov dword ptr [esp + 04Ch], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
mov dword ptr ds:[unk_b70068], eax
mov dword ptr ds:[unk_b7006c], ecx
mov dword ptr ds:[unk_b70070], edx
loc_51b4cd:
inc ebx
cmp bx, word ptr [esp + 010h]
jl near ptr loc_51b2c0
test ebp, ebp
je near ptr loc_51b741
mov edx, dword ptr [esp + 05Ch]
mov esi, dword ptr [esp + 048h]
loc_51b4e9:
mov eax, dword ptr ds:[unk_8ccba0]
mov ecx, dword ptr ds:[unk_8ccba4]
sub edx, eax
mov dword ptr [esp + 048h], edx
fild dword ptr [esp + 048h]
sub ecx, eax
mov dword ptr [esp + 048h], ecx
mov al, byte ptr ds:[unk_b6ec71]
test al, al
fidiv dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
jne near ptr loc_51b5a9
fld dword ptr [esp + 018h]
mov ecx, dword ptr ds:[unk_b70070]
fsub dword ptr ds:[unk_b70068]
mov edx, dword ptr ds:[unk_b70068]
mov eax, dword ptr ds:[unk_b7006c]
mov dword ptr [esp + 02Ch], ecx
fstp dword ptr [esp + 030h]
lea ecx, [esp + 030h]
fld dword ptr [esp + 01Ch]
mov dword ptr [esp + 024h], edx
fsub dword ptr ds:[unk_b7006c]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 020h]
fsub dword ptr ds:[unk_b70070]
fstp dword ptr [esp + 038h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_8ccd48]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_8ccd48]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_8ccd48]
fstp dword ptr [esp + 074h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 074h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
loc_51b5a9:
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 02Ch]
fld st(2)
fmulp st(3), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fdiv dword ptr ds:[unk_8ccd44]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_51b5f6
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_51b60b
loc_51b5f6:
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_51b60b
fstp st(0)
fld dword ptr ds:[fOne]
loc_51b60b:
fmul dword ptr ds:[unk_85a994]
fsubr dword ptr ds:[unk_859070]
fmul dword ptr ds:[unk_8595ec]
fsin
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr ds:[unk_8ccd40]
fsub dword ptr ds:[unk_8ccd3c]
fmulp st(1), st(0)
fadd dword ptr ds:[unk_8ccd3c]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_8ccd38]
fnstsw ax
test ah, 5
jp short loc_51b6c0
fld dword ptr [esp + 010h]
fdiv dword ptr ds:[unk_8ccd38]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_51b675
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_51b68a
loc_51b675:
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_51b68a
fstp st(0)
fld dword ptr ds:[fOne]
loc_51b68a:
fmul dword ptr ds:[unk_85a994]
fsubr dword ptr ds:[unk_859070]
fmul dword ptr ds:[unk_8595ec]
fsin
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_8ccd34]
fmulp st(1), st(0)
fadd dword ptr ds:[unk_8ccd34]
fstp dword ptr [esp + 014h]
loc_51b6c0:
mov edx, dword ptr [esp + 010h]
push 0
push edx
lea eax, [esp + 020h]
push eax
lea ecx, [esp + 030h]
push ecx
push 015h
mov ecx, esi
call near ptr sub_517400
test al, al
jne short loc_51b741
mov edx, dword ptr [esp + 078h]
push 0
push 0
push 0
push 0
push 0
push 0
push 1
push 1
lea eax, [esp + 09Ch]
push eax
lea ecx, [esp + 0104h]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], edx
push ecx
lea edx, [esp + 04Ch]
push edx
lea eax, [esp + 044h]
push eax
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
neg al
sbb al, al
inc al
mov byte ptr [esp + 010h], al
mov eax, dword ptr ds:[unk_b70074]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], 0
jne short loc_51b757
mov ecx, eax
dec eax
test ecx, ecx
mov dword ptr ds:[unk_b70074], eax
jne short loc_51b76d
loc_51b741:
mov byte ptr ds:[unk_b6ec71], 1
loc_51b748:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0FCh
ret 4
loc_51b757:
mov edx, eax
inc eax
mov dword ptr ds:[unk_b70074], eax
mov eax, dword ptr ds:[unk_8ccd58]
cmp edx, eax
jle short loc_51b76d
mov dword ptr ds:[unk_b70074], eax
loc_51b76d:
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 068h]
faddp st(1), st(0)
fld dword ptr [esp + 064h]
fmul dword ptr [esp + 064h]
faddp st(1), st(0)
fsqrt
fmul dword ptr ds:[unk_8ccd30]
fcom dword ptr ds:[b]
fst dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
je short loc_51b7aa
fstp st(0)
fld dword ptr ds:[b]
loc_51b7aa:
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_51b7c1
mov dword ptr [esp + 010h], 0
jmp short loc_51b808
loc_51b7c1:
fld dword ptr [esp + 010h]
fcom dword ptr ds:[b]
fnstsw ax
test ah, 041h
je short loc_51b7da
fstp st(0)
fld dword ptr ds:[b]
loc_51b7da:
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_51b7f1
mov dword ptr [esp + 010h], 03F800000h
jmp short loc_51b808
loc_51b7f1:
mov eax, dword ptr ds:[b]
mov ecx, dword ptr [esp + 010h]
push eax
push ecx
call near ptr _max_0
fstp dword ptr [esp + 018h]
add esp, 8
loc_51b808:
fld dword ptr [esp + 014h]
mov edx, dword ptr [esp + 010h]
fmul dword ptr ds:[unk_85b328]
mov eax, dword ptr [esp + 014h]
push edx
push ecx
fmul dword ptr ds:[unk_863200]
lea ecx, [esp + 020h]
lea edx, [esp + 02Ch]
fsubr dword ptr ds:[unk_85862c]
fstp dword ptr [esp]
push eax
push 0
push ecx
push edx
mov ecx, esi
call near ptr sub_50dd70
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0FCh
ret 4
db 090h,090h
.text ends
end
