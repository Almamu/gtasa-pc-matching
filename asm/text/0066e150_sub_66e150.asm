.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern fZero:byte
extern sub_669340:near
extern sub_669420:near
extern unk_858b3c:byte
extern unk_858ce8:byte
extern unk_863c1c:byte
extern unk_8700a4:byte
public sub_66e150
public loc_66e181
public loc_66e191
public loc_66e27e
public loc_66e293
public loc_66e2b5
public loc_66e2d1
public loc_66e2d9
public loc_66e2dc
public loc_66e2f6
public loc_66e30c
.text segment byte public use32 'CODE'
sub_66e150:
sub esp, 024h
push ebx
push esi
mov esi, ecx
mov eax, dword ptr [esi + 034h]
mov ecx, dword ptr [esi + 028h]
mov dword ptr [esi + 038h], eax
mov eax, dword ptr [esi + 014h]
and ecx, 0FFFFFFEFh
cmp eax, 4
mov dword ptr [esi + 028h], ecx
jle near ptr loc_66e2dc
mov ebx, dword ptr [esi + 020h]
mov eax, dword ptr [esi + 024h]
mov ecx, dword ptr [ebx]
cmp eax, ecx
jl short loc_66e181
lea eax, [ecx - 1]
loc_66e181:
test eax, eax
jge short loc_66e191
mov eax, dword ptr [esp + 034h]
pop esi
pop ebx
add esp, 024h
ret 8
loc_66e191:
push ebp
mov ebp, dword ptr [esp + 034h]
push edi
push ebp
lea ecx, [esp + 02Ch]
lea edi, [eax + eax*2]
push ecx
mov ecx, esi
shl edi, 2
call near ptr sub_669340
fld dword ptr [edi + ebx*1 + 4]
fsub dword ptr [eax]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
fld dword ptr [edi + ebx*1 + 8]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [edi + ebx*1 + 0Ch]
fsub dword ptr [eax + 8]
mov eax, dword ptr [esp + 020h]
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 014h], eax
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 018h], ecx
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], 0
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esi + 020h]
push ebp
lea eax, [esp + 02Ch]
push eax
mov ecx, esi
lea edi, [edi + edx*1 + 4]
call near ptr sub_669420
fld dword ptr [eax + 4]
fsub dword ptr [edi + 4]
lea ecx, [esp + 01Ch]
fld dword ptr [eax]
fsub dword ptr [edi]
mov dword ptr [esp + 024h], 0
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
pop edi
fmul dword ptr [esp + 01Ch]
pop ebp
fld dword ptr [esp + 8]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fcom dword ptr ds:[unk_863c1c]
fnstsw ax
test ah, 5
jp short loc_66e2d1
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_8700a4]
fsubr dword ptr ds:[fOne]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_66e27e
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_66e293
loc_66e27e:
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_66e293
fstp st(0)
fld dword ptr ds:[fOne]
loc_66e293:
cmp dword ptr [esi + 014h], 7
jne short loc_66e2b5
fmul dword ptr ds:[unk_858b3c]
mov eax, 040A00000h
mov dword ptr [esi + 02Ch], eax
mov dword ptr [esi + 030h], eax
mov eax, dword ptr [esi + 028h]
fstp dword ptr [esi + 034h]
or eax, 010h
jmp short loc_66e2d9
loc_66e2b5:
fmul dword ptr ds:[unk_858ce8]
mov eax, 040800000h
mov dword ptr [esi + 02Ch], eax
mov dword ptr [esi + 030h], eax
mov eax, dword ptr [esi + 028h]
fstp dword ptr [esi + 034h]
or eax, 010h
jmp short loc_66e2d9
loc_66e2d1:
mov eax, dword ptr [esi + 028h]
fstp st(0)
and eax, 0FFFFFFEFh
loc_66e2d9:
mov dword ptr [esi + 028h], eax
loc_66e2dc:
mov ecx, dword ptr [esi + 028h]
test cl, 020h
mov eax, dword ptr [esp + 034h]
je short loc_66e30c
cmp eax, 0384h
je short loc_66e2f6
cmp eax, 0387h
jne short loc_66e30c
loc_66e2f6:
and ecx, 0FFFFFFDFh
or ecx, 040h
mov dword ptr [esi + 028h], ecx
pop esi
mov eax, 039Eh
pop ebx
add esp, 024h
ret 8
loc_66e30c:
and ecx, 0FFFFFF9Fh
mov dword ptr [esi + 028h], ecx
pop esi
pop ebx
add esp, 024h
ret 8
db 090h,090h,090h,090h,090h,090h
.text ends
end
