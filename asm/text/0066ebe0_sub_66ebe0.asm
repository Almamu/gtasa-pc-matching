.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern fZero:byte
extern sub_6698e0:near
extern sub_669980:near
extern unk_858b3c:byte
extern unk_858ce8:byte
extern unk_863c1c:byte
extern unk_8700a4:byte
public sub_66ebe0
public loc_66ec20
public loc_66ec31
public loc_66ed1e
public loc_66ed33
public loc_66ed55
public loc_66ed71
public loc_66ed79
public loc_66ed7c
public loc_66eda0
public loc_66edab
.text segment byte public use32 'CODE'
sub_66ebe0:
mov eax, dword ptr [esp + 8]
sub esp, 024h
cmp eax, 0384h
push esi
mov esi, ecx
jne near ptr loc_66edab
mov eax, dword ptr [esi + 058h]
mov ecx, dword ptr [esi + 04Ch]
mov dword ptr [esi + 05Ch], eax
mov eax, dword ptr [esi + 018h]
and ecx, 0FFFFFFEFh
cmp eax, 4
push ebx
mov dword ptr [esi + 04Ch], ecx
jle near ptr loc_66ed7c
mov ebx, dword ptr [esi + 030h]
mov eax, dword ptr [esi + 038h]
mov ecx, dword ptr [ebx]
cmp eax, ecx
jl short loc_66ec20
lea eax, [ecx - 1]
loc_66ec20:
test eax, eax
jge short loc_66ec31
pop ebx
mov eax, 0384h
pop esi
add esp, 024h
ret 8
loc_66ec31:
push ebp
mov ebp, dword ptr [esp + 034h]
push edi
push ebp
lea ecx, [esp + 02Ch]
lea edi, [eax + eax*2]
push ecx
mov ecx, esi
shl edi, 2
call near ptr sub_6698e0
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
mov edx, dword ptr [esi + 030h]
push ebp
lea eax, [esp + 02Ch]
push eax
mov ecx, esi
lea edi, [edx + edi*1 + 4]
call near ptr sub_669980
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
jp short loc_66ed71
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_8700a4]
fsubr dword ptr ds:[fOne]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_66ed1e
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_66ed33
loc_66ed1e:
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_66ed33
fstp st(0)
fld dword ptr ds:[fOne]
loc_66ed33:
cmp dword ptr [esi + 018h], 7
jne short loc_66ed55
fmul dword ptr ds:[unk_858b3c]
mov eax, 040A00000h
mov dword ptr [esi + 050h], eax
mov dword ptr [esi + 054h], eax
mov eax, dword ptr [esi + 04Ch]
fstp dword ptr [esi + 058h]
or eax, 010h
jmp short loc_66ed79
loc_66ed55:
fmul dword ptr ds:[unk_858ce8]
mov eax, 040800000h
mov dword ptr [esi + 050h], eax
mov dword ptr [esi + 054h], eax
mov eax, dword ptr [esi + 04Ch]
fstp dword ptr [esi + 058h]
or eax, 010h
jmp short loc_66ed79
loc_66ed71:
mov eax, dword ptr [esi + 04Ch]
fstp st(0)
and eax, 0FFFFFFEFh
loc_66ed79:
mov dword ptr [esi + 04Ch], eax
loc_66ed7c:
mov eax, dword ptr [esi + 04Ch]
test al, 020h
je short loc_66eda0
and eax, 0FFFFFFDFh
or eax, 040h
mov dword ptr [esp + 034h], 039Eh
mov dword ptr [esi + 04Ch], eax
mov eax, dword ptr [esp + 034h]
pop ebx
pop esi
add esp, 024h
ret 8
loc_66eda0:
and eax, 0FFFFFF9Fh
mov dword ptr [esi + 04Ch], eax
mov eax, dword ptr [esp + 034h]
pop ebx
loc_66edab:
pop esi
add esp, 024h
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
