.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z15FindPlayerCoorsi:near
extern _Z15FindPlayerSpeedi:near
extern _Z16FindPlayerEntityi:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern unk_858b1c:byte
extern unk_858c58:byte
extern unk_858ef0:byte
extern unk_858ef4:byte
public sub_422b20
public loc_422b78
public loc_422c0a
public loc_422c76
public loc_422caa
public loc_422cb7
public loc_422d67
public loc_422d7e
public loc_422db6
public loc_422dd5
public loc_422df2
public loc_422e02
.text segment byte public use32 'CODE'
sub_422b20:
sub esp, 030h
mov eax, dword ptr [esp + 038h]
push ebx
mov ebx, dword ptr [esp + 048h]
push esi
push edi
mov dword ptr [eax], 0
push -1
mov byte ptr [ebx], 0
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
call near ptr _Z16FindPlayerEntityi
mov esi, eax
mov eax, dword ptr [esi + 014h]
add esp, 8
test eax, eax
jne short loc_422b78
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_422b78:
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 010h]
mov esi, dword ptr [esp + 040h]
fmul dword ptr ds:[unk_858b1c]
add eax, 010h
fld dword ptr [eax + 4]
mov eax, dword ptr [esi + 014h]
fmul dword ptr ds:[unk_858b1c]
mov edx, dword ptr [eax]
fxch st(1)
mov dword ptr [esp + 018h], edx
fadd dword ptr [esp + 024h]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 8]
fstp dword ptr [esp + 024h]
mov dword ptr [esp + 020h], edx
fld dword ptr [esp + 028h]
lea ecx, [esp + 018h]
fadd st(0), st(1)
mov dword ptr [esp + 020h], 0
fstp dword ptr [esp + 028h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 0Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], eax
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 014h], 0
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edi, [eax + 030h]
jne short loc_422c0a
lea edi, [esi + 4]
loc_422c0a:
lea ecx, [esp + 030h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax]
fsub dword ptr [edi]
add esp, 8
fld dword ptr [eax + 4]
fsub dword ptr [edi + 4]
fld dword ptr [eax + 8]
fsub dword ptr [edi + 8]
fld dword ptr [esp + 01Ch]
fmul st(0), st(2)
fxch st(3)
fmul dword ptr [esp + 018h]
faddp st(3), st(0)
fld st(0)
fmul dword ptr [esp + 020h]
faddp st(3), st(0)
fstp st(0)
fstp st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 028h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_422c76
fstp st(0)
fld dword ptr ds:[unk_858c58]
loc_422c76:
fxch st(1)
fdiv st(0), st(1)
fchs
fst dword ptr [esp + 044h]
fstp st(1)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_422caa
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
pop edi
pop esi
mov dword ptr [edx], 0
mov dword ptr [eax], 0
pop ebx
add esp, 030h
ret
loc_422caa:
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edi, [eax + 030h]
jne short loc_422cb7
lea edi, [esi + 4]
loc_422cb7:
lea ecx, [esp + 030h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax]
fsub dword ptr [edi]
add esp, 8
fld dword ptr [eax + 4]
fsub dword ptr [edi + 4]
fld dword ptr [eax + 8]
fsub dword ptr [edi + 8]
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 028h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fmul dword ptr [esp + 044h]
fld dword ptr [esp + 010h]
fmul st(0), st(3)
fxch st(4)
fmul dword ptr [esp + 0Ch]
faddp st(4), st(0)
fld st(1)
fmul dword ptr [esp + 014h]
faddp st(4), st(0)
fxch st(3)
faddp st(3), st(0)
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 044h]
fsubp st(3), st(0)
fstp st(0)
fstp st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_422d7e
fmul dword ptr ds:[unk_858b1c]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_422d67
fstp st(0)
fld dword ptr ds:[fOne]
loc_422d67:
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
fstp dword ptr [edx]
pop edi
pop esi
mov dword ptr [eax], 0
pop ebx
add esp, 030h
ret
loc_422d7e:
fld dword ptr [esp + 050h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_422dd5
fmul dword ptr ds:[unk_858ef4]
mov ecx, dword ptr [esp + 048h]
fld dword ptr ds:[fOne]
mov dword ptr [ecx], 0
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_422db6
fstp st(0)
fld dword ptr ds:[fOne]
loc_422db6:
mov edx, dword ptr [esp + 04Ch]
fld st(0)
fstp dword ptr [edx]
fcomp dword ptr ds:[unk_858ef0]
fnstsw ax
test ah, 041h
jne short loc_422e02
pop edi
pop esi
mov byte ptr [ebx], 1
pop ebx
add esp, 030h
ret
loc_422dd5:
fmul dword ptr ds:[unk_858b1c]
fld dword ptr ds:[fMinusOne]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_422df2
fstp st(0)
fld dword ptr ds:[fMinusOne]
loc_422df2:
mov eax, dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 04Ch]
fstp dword ptr [eax]
mov dword ptr [ecx], 0
loc_422e02:
pop edi
pop esi
pop ebx
add esp, 030h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
