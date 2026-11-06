.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Add:near
extern _ZN16CPedIntelligence16FlushImmediatelyEb:near
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZNK19CPedGroupMembership8IsLeaderEPK4CPed:near
extern _ZNK19CPedGroupMembership9GetMemberEi:near
extern sub_43ea90:near
extern unk_c098e0:byte
extern unk_c09928:byte
extern unk_c196e8:byte
extern unk_c196ec:byte
public _ZN10CEntryExit18WarpGangWithPlayerEP4CPed
public loc_43f240
public loc_43f282
public loc_43f2bc
public loc_43f2bf
public loc_43f2f4
public loc_43f32e
public loc_43f331
public loc_43f372
public loc_43f3a5
public loc_43f3a8
public loc_43f3be
public loc_43f3cb
public loc_43f3d7
public loc_43f3da
public loc_43f475
public loc_43f47c
public loc_43f492
public loc_43f4a4
.text segment byte public use32 'CODE'
_ZN10CEntryExit18WarpGangWithPlayerEP4CPed:
sub esp, 050h
push ebx
push ebp
mov ebp, dword ptr [esp + 05Ch]
mov eax, dword ptr [ebp + 0480h]
mov eax, dword ptr [eax + 038h]
mov cl, byte ptr [eax + unk_c098e0]
push esi
push edi
mov edi, eax
imul edi, edi, 02D4h
add edi, offset unk_c09928
test cl, cl
mov dword ptr [esp + 014h], edi
je near ptr loc_43f4a4
push ebp
mov ecx, edi
call near ptr _ZNK19CPedGroupMembership8IsLeaderEPK4CPed
test al, al
je near ptr loc_43f4a4
xor esi, esi
mov dword ptr [esp + 010h], esi
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_43f240:
mov eax, dword ptr [esp + 010h]
push eax
mov ecx, edi
call near ptr _ZNK19CPedGroupMembership9GetMemberEi
mov ebx, eax
test ebx, ebx
je near ptr loc_43f492
cmp ebx, ebp
je near ptr loc_43f492
cmp esi, 040h
jge near ptr loc_43f492
mov eax, dword ptr [ebp + 014h]
fld dword ptr [esi + unk_c196e8]
test eax, eax
mov edi, offset unk_c196ec
fld dword ptr [edi + esi*1]
lea ecx, [eax + 030h]
jne short loc_43f282
lea ecx, [ebp + 4]
loc_43f282:
fxch st(1)
add esi, 8
test eax, eax
fadd dword ptr [ecx]
fstp dword ptr [esp + 024h]
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 028h]
fld dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 028h]
fstp dword ptr [esp + 02Ch]
mov dword ptr [esp + 018h], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 020h], ecx
je short loc_43f2bc
add eax, 030h
jmp short loc_43f2bf
loc_43f2bc:
lea eax, [ebp + 4]
loc_43f2bf:
lea edx, [esp + 018h]
push edx
push eax
call near ptr sub_43ea90
add esp, 8
test al, al
jne near ptr loc_43f3be
cmp esi, 040h
jge near ptr loc_43f4a4
mov ecx, dword ptr [ebp + 014h]
fld dword ptr [esi + unk_c196e8]
test ecx, ecx
fld dword ptr [edi + esi*1]
lea eax, [ecx + 030h]
jne short loc_43f2f4
lea eax, [ebp + 4]
loc_43f2f4:
fxch st(1)
add esi, 8
test ecx, ecx
fadd dword ptr [eax]
fstp dword ptr [esp + 030h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 034h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 034h]
fstp dword ptr [esp + 038h]
mov dword ptr [esp + 018h], eax
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 020h], eax
je short loc_43f32e
add ecx, 030h
jmp short loc_43f331
loc_43f32e:
lea ecx, [ebp + 4]
loc_43f331:
lea edx, [esp + 018h]
push edx
push ecx
call near ptr sub_43ea90
add esp, 8
test al, al
jne short loc_43f3be
cmp esi, 040h
jge near ptr loc_43f4a4
fld dword ptr [edi + esi*1]
mov eax, dword ptr [esi + unk_c196e8]
mov edi, dword ptr [ebp + 014h]
test edi, edi
mov dword ptr [esp + 048h], eax
fstp dword ptr [esp + 04Ch]
mov dword ptr [esp + 050h], 0
lea eax, [edi + 030h]
jne short loc_43f372
lea eax, [ebp + 4]
loc_43f372:
lea ecx, [esp + 048h]
push ecx
push eax
lea edx, [esp + 05Ch]
push edx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
add esi, 8
test edi, edi
mov dword ptr [esp + 020h], eax
je short loc_43f3a5
add edi, 030h
jmp short loc_43f3a8
loc_43f3a5:
lea edi, [ebp + 4]
loc_43f3a8:
lea ecx, [esp + 018h]
push ecx
push edi
call near ptr sub_43ea90
add esp, 8
test al, al
je near ptr loc_43f4a4
loc_43f3be:
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_43f3cb
lea ecx, [ebx + 4]
loc_43f3cb:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_43f3d7
add eax, 030h
jmp short loc_43f3da
loc_43f3d7:
lea eax, [ebp + 4]
loc_43f3da:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 03Ch]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 044h], 0
fstp dword ptr [esp + 040h]
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esp + 040h]
mov eax, dword ptr [esp + 03Ch]
push 0
push 0
push edx
push eax
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 074h]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 078h]
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [ebx]
add esp, 014h
push 0
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 8], ecx
mov ecx, ebx
call dword ptr [edx + 038h]
mov ecx, dword ptr [ebx + 047Ch]
push 0
call near ptr _ZN16CPedIntelligence16FlushImmediatelyEb
mov edx, dword ptr [esp + 064h]
mov ecx, dword ptr [ebx + 014h]
test ecx, ecx
mov eax, edx
mov dword ptr [ebx + 0558h], edx
mov dword ptr [ebx + 055Ch], eax
je short loc_43f475
push edx
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
jmp short loc_43f47c
loc_43f475:
mov eax, dword ptr [esp + 064h]
mov dword ptr [ebx + 010h], eax
loc_43f47c:
mov cl, byte ptr [ebp + 02Fh]
mov edi, dword ptr [esp + 014h]
mov byte ptr [ebx + 02Fh], cl
mov edx, dword ptr [ebp + 078Ch]
mov dword ptr [ebx + 078Ch], edx
loc_43f492:
mov eax, dword ptr [esp + 010h]
inc eax
cmp eax, 7
mov dword ptr [esp + 010h], eax
jl near ptr loc_43f240
loc_43f4a4:
pop edi
pop esi
pop ebp
pop ebx
add esp, 050h
ret 4
db 090h,090h
.text ends
end
