.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern sub_670a70:near
extern sub_670b00:near
extern unk_863a3c:byte
public CTaskComplexFollowPatrolRoute__m24
public loc_670e51
public loc_670e73
public loc_670e76
public loc_670e80
public loc_670fcd
public loc_670fcf
public loc_670fdf
public loc_671015
public loc_671058
public loc_67109e
public loc_6710e5
public loc_671129
public loc_67113d
public loc_671150
public loc_671193
public loc_67119b
public loc_67119f
public loc_6711cd
.text segment byte public use32 'CODE'
CTaskComplexFollowPatrolRoute__m24:
sub esp, 038h
push ebx
mov ebx, ecx
mov ecx, dword ptr [ebx + 020h]
mov eax, dword ptr [ebx + 01Ch]
and ecx, 0FFFFFFFEh
push ebp
mov dword ptr [ebx + 020h], ecx
mov ebp, dword ptr [eax]
test ebp, ebp
mov dword ptr [esp + 0Ch], ebx
jne short loc_670e51
push 0C8h
mov ecx, ebx
call near ptr sub_670b00
pop ebp
pop ebx
add esp, 038h
ret 4
loc_670e51:
push esi
push edi
mov edi, dword ptr [esp + 04Ch]
mov eax, dword ptr [edi + 014h]
test eax, eax
mov dword ptr [esp + 010h], 0FFFFFFFFh
mov dword ptr [esp + 018h], 07F7FFFFFh
je short loc_670e73
lea edi, [eax + 030h]
jmp short loc_670e76
loc_670e73:
add edi, 4
loc_670e76:
xor esi, esi
test ebp, ebp
jle near ptr loc_670fdf
loc_670e80:
lea eax, [esi + 1]
mov dword ptr [esp + 020h], eax
cdq
idiv ebp
mov eax, esi
mov ecx, dword ptr [esp + 014h]
mov ecx, dword ptr [ecx + 01Ch]
mov ebx, edx
cdq
idiv ebp
lea eax, [ebx + ebx*2 + 051h]
lea eax, [ecx + eax*4]
fld dword ptr [eax]
add edx, 01Bh
lea edx, [edx + edx*2]
fsub dword ptr [ecx + edx*4]
lea esi, [ecx + edx*4]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 028h]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 8]
fst dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fstp dword ptr [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [edi]
fsub dword ptr [esi]
fld dword ptr [edi + 4]
fsub dword ptr [esi + 4]
fld dword ptr [edi + 8]
fsub dword ptr [esi + 8]
fmul dword ptr [esp + 02Ch]
fxch st(2)
fmul dword ptr [esp + 024h]
faddp st(2), st(0)
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fst dword ptr [esp + 04Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_670fcf
fld dword ptr [esp + 01Ch]
fsqrt
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne near ptr loc_670fcf
mov edx, dword ptr [esp + 028h]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 034h], edx
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 04Ch]
mov dword ptr [esp + 038h], eax
fld dword ptr [esp + 038h]
mov dword ptr [esp + 030h], ecx
fmul dword ptr [esp + 04Ch]
fstp dword ptr [esp + 038h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esp + 030h]
fadd dword ptr [esi + 4]
fld dword ptr [esp + 038h]
fadd dword ptr [esi + 8]
fld dword ptr [edi]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [edi + 4]
fsub st(0), st(2)
fstp dword ptr [esp + 040h]
fld dword ptr [edi + 8]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld st(0)
fmulp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 040h]
faddp st(1), st(0)
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 03Ch]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_670fcd
fstp dword ptr [esp + 018h]
mov dword ptr [esp + 010h], ebx
jmp short loc_670fcf
loc_670fcd:
fstp st(0)
loc_670fcf:
mov esi, dword ptr [esp + 020h]
cmp esi, ebp
jl near ptr loc_670e80
mov ebx, dword ptr [esp + 014h]
loc_670fdf:
mov eax, dword ptr [esp + 010h]
fld dword ptr ds:[unk_863a3c]
cmp eax, -1
jne near ptr loc_67119f
xor ebx, ebx
cmp ebp, 4
jl near ptr loc_67113d
mov ecx, dword ptr [esp + 014h]
mov ecx, dword ptr [ecx + 01Ch]
lea edx, [ecx + 0150h]
mov esi, 3
add ecx, 014Ch
loc_671015:
fld dword ptr [edi]
fsub dword ptr [edx - 0Ch]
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
fst dword ptr [esp + 04Ch]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_671058
fstp st(0)
mov dword ptr [esp + 010h], ebx
fld dword ptr [esp + 04Ch]
loc_671058:
fld dword ptr [edi]
fsub dword ptr [edx]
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
fst dword ptr [esp + 04Ch]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_67109e
lea eax, [esi - 2]
fstp st(0)
fld dword ptr [esp + 04Ch]
mov dword ptr [esp + 010h], eax
loc_67109e:
fld dword ptr [edi]
fsub dword ptr [edx + 0Ch]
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
fst dword ptr [esp + 04Ch]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_6710e5
lea eax, [esi - 1]
fstp st(0)
fld dword ptr [esp + 04Ch]
mov dword ptr [esp + 010h], eax
loc_6710e5:
fld dword ptr [edi]
fsub dword ptr [edx + 018h]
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
fst dword ptr [esp + 04Ch]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_671129
fstp st(0)
mov dword ptr [esp + 010h], esi
fld dword ptr [esp + 04Ch]
loc_671129:
add esi, 4
add ebx, 4
add ecx, 030h
add edx, 030h
cmp esi, ebp
jl near ptr loc_671015
loc_67113d:
cmp ebx, ebp
jge short loc_67119b
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [edx + 01Ch]
lea ecx, [ebx + ebx*2 + 051h]
lea ecx, [eax + ecx*4]
nop
loc_671150:
fld dword ptr [edi]
fsub dword ptr [ecx]
fld dword ptr [edi + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [edi + 8]
fsub dword ptr [ecx + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fst dword ptr [esp + 04Ch]
fstp st(3)
fstp st(0)
fstp st(0)
fld st(1)
fmul st(0), st(2)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_671193
fstp st(0)
mov dword ptr [esp + 010h], ebx
fld dword ptr [esp + 04Ch]
loc_671193:
inc ebx
add ecx, 0Ch
cmp ebx, ebp
jl short loc_671150
loc_67119b:
mov ebx, dword ptr [esp + 014h]
loc_67119f:
mov cx, word ptr [esp + 010h]
fstp st(0)
mov eax, dword ptr [ebx + 020h]
test al, 2
pop edi
mov word ptr [ebx + 012h], cx
pop esi
mov ecx, ebx
je short loc_6711cd
and eax, 0FFFFFFFDh
push 038Ah
mov dword ptr [ebx + 020h], eax
call near ptr sub_670b00
pop ebp
pop ebx
add esp, 038h
ret 4
loc_6711cd:
and eax, 0FFFFFFFDh
mov dword ptr [ebx + 020h], eax
call near ptr sub_670a70
push eax
mov ecx, ebx
call near ptr sub_670b00
pop ebp
pop ebx
add esp, 038h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
