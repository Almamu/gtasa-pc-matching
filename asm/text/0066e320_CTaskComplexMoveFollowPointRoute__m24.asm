.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern sub_668fe0:near
extern sub_669090:near
extern sub_66e150:near
extern unk_863a3c:byte
public _ZN28CTaskComplexFollowPointRoute18CreateFirstSubTaskEP4CPed
public loc_66e348
public loc_66e36a
public loc_66e390
public loc_66e3b6
public loc_66e3b9
public loc_66e3c3
public loc_66e511
public loc_66e513
public loc_66e525
public loc_66e54c
public loc_66e58f
public loc_66e5d6
public loc_66e61d
public loc_66e661
public loc_66e672
public loc_66e680
public loc_66e6c3
public loc_66e6cb
public loc_66e6d9
public loc_66e6ef
.text segment byte public use32 'CODE'
_ZN28CTaskComplexFollowPointRoute18CreateFirstSubTaskEP4CPed:
sub esp, 03Ch
push ebx
mov ebx, ecx
mov edx, dword ptr [ebx + 028h]
and edx, 0FFFFFFFDh
mov eax, edx
mov dword ptr [ebx + 028h], edx
xor edx, edx
test al, 8
push ebp
mov dword ptr [esp + 014h], ebx
je short loc_66e348
mov dword ptr [ebx + 02Ch], edx
mov dword ptr [ebx + 030h], edx
mov dword ptr [ebx + 034h], edx
mov dword ptr [ebx + 038h], edx
loc_66e348:
mov eax, dword ptr [ebx + 020h]
mov ebp, dword ptr [eax]
cmp ebp, edx
jne short loc_66e36a
mov ecx, dword ptr [esp + 048h]
push ecx
push 0C8h
mov ecx, ebx
call near ptr sub_669090
pop ebp
pop ebx
add esp, 03Ch
ret 4
loc_66e36a:
push esi
mov esi, dword ptr [esp + 04Ch]
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_66e390
push esi
push 02C0h
mov ecx, ebx
call near ptr sub_669090
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret 4
loc_66e390:
cmp dword ptr [ebx + 0Ch], edx
je near ptr loc_66e6d9
push edi
mov edi, dword ptr [esi + 014h]
cmp edi, edx
mov dword ptr [esp + 014h], 0FFFFFFFFh
mov dword ptr [esp + 018h], 07F7FFFFFh
je short loc_66e3b6
add edi, 030h
jmp short loc_66e3b9
loc_66e3b6:
lea edi, [esi + 4]
loc_66e3b9:
xor esi, esi
cmp ebp, edx
jle near ptr loc_66e525
loc_66e3c3:
lea eax, [esi + 1]
mov dword ptr [esp + 024h], eax
cdq
idiv ebp
mov eax, esi
mov ebx, edx
mov edx, dword ptr [esp + 01Ch]
mov ecx, dword ptr [edx + 020h]
cdq
idiv ebp
lea eax, [edx + edx*2]
lea esi, [ecx + eax*4 + 4]
lea edx, [ebx + ebx*2]
fld dword ptr [ecx + edx*4 + 4]
lea eax, [ecx + edx*4 + 4]
fsub dword ptr [esi]
lea ecx, [esp + 028h]
fstp dword ptr [esp + 028h]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 8]
fst dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [edi]
fsub dword ptr [esi]
fld dword ptr [edi + 4]
fsub dword ptr [esi + 4]
fld dword ptr [edi + 8]
fsub dword ptr [esi + 8]
fmul dword ptr [esp + 030h]
fxch st(1)
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_66e513
fld dword ptr [esp + 020h]
fsqrt
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne near ptr loc_66e513
mov ecx, dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 010h]
mov edx, dword ptr [esp + 030h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [esp + 038h], ecx
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 010h]
mov dword ptr [esp + 03Ch], edx
fld dword ptr [esp + 03Ch]
mov dword ptr [esp + 034h], eax
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esp + 034h]
fadd dword ptr [esi + 4]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esi + 8]
fld dword ptr [edi]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 040h]
fld dword ptr [edi + 4]
fsub st(0), st(2)
fstp dword ptr [esp + 044h]
fld dword ptr [edi + 8]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld st(0)
fmulp st(1), st(0)
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 044h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 040h]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_66e511
fstp dword ptr [esp + 018h]
mov dword ptr [esp + 014h], ebx
jmp short loc_66e513
loc_66e511:
fstp st(0)
loc_66e513:
mov esi, dword ptr [esp + 024h]
cmp esi, ebp
jl near ptr loc_66e3c3
mov ebx, dword ptr [esp + 01Ch]
xor edx, edx
loc_66e525:
mov eax, dword ptr [esp + 014h]
fld dword ptr ds:[unk_863a3c]
cmp eax, -1
jne near ptr loc_66e6cb
cmp ebp, 4
jl near ptr loc_66e672
mov ecx, dword ptr [ebx + 020h]
mov esi, 3
add ecx, 0Ch
loc_66e54c:
fld dword ptr [edi]
fsub dword ptr [ecx - 8]
fld dword ptr [edi + 4]
fsub dword ptr [ecx - 4]
fld dword ptr [edi + 8]
fsub dword ptr [ecx]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fst dword ptr [esp + 010h]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_66e58f
fstp st(0)
mov dword ptr [esp + 014h], edx
fld dword ptr [esp + 010h]
loc_66e58f:
fld dword ptr [edi]
fsub dword ptr [ecx + 4]
fld dword ptr [edi + 4]
fsub dword ptr [ecx + 8]
fld dword ptr [edi + 8]
fsub dword ptr [ecx + 0Ch]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fst dword ptr [esp + 010h]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_66e5d6
lea eax, [esi - 2]
fstp st(0)
fld dword ptr [esp + 010h]
mov dword ptr [esp + 014h], eax
loc_66e5d6:
fld dword ptr [edi]
fsub dword ptr [ecx + 010h]
fld dword ptr [edi + 4]
fsub dword ptr [ecx + 014h]
fld dword ptr [edi + 8]
fsub dword ptr [ecx + 018h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fst dword ptr [esp + 010h]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_66e61d
lea eax, [esi - 1]
fstp st(0)
fld dword ptr [esp + 010h]
mov dword ptr [esp + 014h], eax
loc_66e61d:
fld dword ptr [edi]
fsub dword ptr [ecx + 01Ch]
fld dword ptr [edi + 4]
fsub dword ptr [ecx + 020h]
fld dword ptr [edi + 8]
fsub dword ptr [ecx + 024h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fst dword ptr [esp + 010h]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_66e661
fstp st(0)
mov dword ptr [esp + 014h], esi
fld dword ptr [esp + 010h]
loc_66e661:
add esi, 4
add edx, 4
add ecx, 030h
cmp esi, ebp
jl near ptr loc_66e54c
loc_66e672:
cmp edx, ebp
jge short loc_66e6cb
mov eax, dword ptr [ebx + 020h]
lea ecx, [edx + edx*2 + 3]
lea ecx, [eax + ecx*4]
loc_66e680:
fld dword ptr [edi]
fsub dword ptr [ecx - 8]
fld dword ptr [edi + 4]
fsub dword ptr [ecx - 4]
fld dword ptr [edi + 8]
fsub dword ptr [ecx]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fst dword ptr [esp + 010h]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_66e6c3
fstp st(0)
mov dword ptr [esp + 014h], edx
fld dword ptr [esp + 010h]
loc_66e6c3:
inc edx
add ecx, 0Ch
cmp edx, ebp
jl short loc_66e680
loc_66e6cb:
mov ecx, dword ptr [esp + 014h]
fstp st(0)
mov esi, dword ptr [esp + 050h]
mov dword ptr [ebx + 024h], ecx
pop edi
loc_66e6d9:
mov ecx, ebx
call near ptr sub_668fe0
test byte ptr [ebx + 028h], 8
je short loc_66e6ef
push eax
push esi
mov ecx, ebx
call near ptr sub_66e150
loc_66e6ef:
push esi
push eax
mov ecx, ebx
call near ptr sub_669090
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
