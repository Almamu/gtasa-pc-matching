.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z10_rwInvSqrtf:near
extern fZero:byte
public _MatrixOrthoNormalize
public loc_7f1ae2
public loc_7f1b1b
public loc_7f1b48
public loc_7f1b64
public loc_7f1b72
public loc_7f1b8d
public loc_7f1b9d
public loc_7f1b9f
public loc_7f1bab
.text segment byte public use32 'CODE'
_MatrixOrthoNormalize:
sub esp, 03Ch
mov eax, dword ptr [esp + 044h]
push ebx
mov ecx, eax
push ebp
push esi
push edi
mov edx, dword ptr [ecx]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 014h], edx
lea edx, [eax + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 018h], ecx
mov ecx, dword ptr [edx]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
mov dword ptr [esp + 01Ch], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 020h], ecx
faddp st(1), st(0)
lea ecx, [eax + 020h]
mov dword ptr [esp + 024h], edx
add eax, 030h
mov edx, dword ptr [ecx]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
mov ebp, dword ptr [eax]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 02Ch], edx
mov edx, dword ptr [eax + 4]
push ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], ecx
faddp st(1), st(0)
mov dword ptr [esp + 048h], edx
mov dword ptr [esp + 04Ch], eax
fstp dword ptr [esp]
call near ptr _Z10_rwInvSqrtf
fst dword ptr [esp + 038h]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fstp dword ptr [esp]
call near ptr _Z10_rwInvSqrtf
fst dword ptr [esp + 03Ch]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fstp dword ptr [esp]
call near ptr _Z10_rwInvSqrtf
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
add esp, 4
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fmul st(0), st(1)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fcomp dword ptr ds:[fZero]
fnstsw ax
and eax, 04100h
jne near ptr loc_7f1b9d
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
and eax, 04100h
jne near ptr loc_7f1b8d
fcomp dword ptr ds:[fZero]
fnstsw ax
and eax, 04100h
jne near ptr loc_7f1b64
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fst dword ptr [esp + 034h]
fcomp dword ptr ds:[fZero]
fnstsw ax
and eax, 0100h
je short loc_7f1ae2
fld dword ptr [esp + 034h]
fchs
fstp dword ptr [esp + 034h]
loc_7f1ae2:
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fst dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
and eax, 0100h
je short loc_7f1b1b
fld dword ptr [esp + 038h]
fchs
fstp dword ptr [esp + 038h]
loc_7f1b1b:
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
and eax, 0100h
je short loc_7f1b48
fchs
loc_7f1b48:
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 5
jp short loc_7f1b72
fld dword ptr [esp + 034h]
fcompp
fnstsw ax
test ah, 5
jnp short loc_7f1b9f
loc_7f1b64:
lea ebx, [esp + 010h]
lea esi, [esp + 01Ch]
lea edi, [esp + 028h]
jmp short loc_7f1bab
loc_7f1b72:
fld dword ptr [esp + 038h]
fcompp
fnstsw ax
test ah, 5
jp short loc_7f1b64
lea ebx, [esp + 028h]
lea esi, [esp + 010h]
lea edi, [esp + 01Ch]
jmp short loc_7f1bab
loc_7f1b8d:
fstp st(0)
lea ebx, [esp + 028h]
lea esi, [esp + 010h]
lea edi, [esp + 01Ch]
jmp short loc_7f1bab
loc_7f1b9d:
fstp st(0)
loc_7f1b9f:
lea ebx, [esp + 01Ch]
lea esi, [esp + 028h]
lea edi, [esp + 010h]
loc_7f1bab:
fld dword ptr [esi + 8]
fmul dword ptr [ebx + 4]
push ecx
fld dword ptr [esi + 4]
fmul dword ptr [ebx + 8]
fsubp st(1), st(0)
fstp dword ptr [edi]
fld dword ptr [ebx + 8]
fmul dword ptr [esi]
fld dword ptr [esi + 8]
fmul dword ptr [ebx]
fsubp st(1), st(0)
fstp dword ptr [edi + 4]
fld dword ptr [esi + 4]
fmul dword ptr [ebx]
fld dword ptr [ebx + 4]
fmul dword ptr [esi]
fsubp st(1), st(0)
fst dword ptr [edi + 8]
fld dword ptr [edi + 4]
fld dword ptr [edi]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp dword ptr [esp]
fstp st(2)
fstp st(1)
fstp st(0)
call near ptr _Z10_rwInvSqrtf
fld st(0)
fmul dword ptr [edi]
fstp dword ptr [edi]
fld dword ptr [edi + 4]
fmul st(0), st(1)
fst dword ptr [edi + 4]
fld dword ptr [edi + 8]
fmul st(0), st(2)
fst dword ptr [edi + 8]
fld dword ptr [ebx + 8]
fmul st(0), st(2)
fld dword ptr [ebx + 4]
fmul st(0), st(2)
fsubp st(1), st(0)
fstp dword ptr [esi]
fstp st(0)
fstp st(0)
fstp st(0)
fld dword ptr [edi + 8]
fmul dword ptr [ebx]
fld dword ptr [ebx + 8]
fmul dword ptr [edi]
fsubp st(1), st(0)
fstp dword ptr [esi + 4]
fld dword ptr [ebx + 4]
fmul dword ptr [edi]
fld dword ptr [edi + 4]
fmul dword ptr [ebx]
fsubp st(1), st(0)
fst dword ptr [esi + 8]
fld dword ptr [esi + 4]
fld dword ptr [esi]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp dword ptr [esp]
fstp st(2)
fstp st(1)
fstp st(0)
call near ptr _Z10_rwInvSqrtf
fld st(0)
fmul dword ptr [esi]
add esp, 4
fstp dword ptr [esi]
fld dword ptr [esi + 4]
fmul st(0), st(1)
fstp dword ptr [esi + 4]
fld dword ptr [esi + 8]
mov eax, dword ptr [esp + 050h]
pop edi
fmul st(0), st(1)
mov ecx, eax
fstp dword ptr [esi + 8]
mov edx, dword ptr [esp + 0Ch]
pop esi
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0Ch]
fstp st(0)
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 014h]
lea ecx, [eax + 010h]
mov dword ptr [eax + 010h], edx
mov edx, dword ptr [esp + 018h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 020h]
lea ecx, [eax + 020h]
mov dword ptr [eax + 020h], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 03Ch]
lea ecx, [eax + 030h]
mov dword ptr [eax + 030h], ebp
pop ebp
pop ebx
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 038h]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [eax + 0Ch]
and ecx, 0FFFDFFFFh
or ecx, 3
mov dword ptr [eax + 0Ch], ecx
add esp, 03Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
