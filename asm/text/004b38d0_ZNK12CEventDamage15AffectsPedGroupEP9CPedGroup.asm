.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK19CPedGroupMembership9GetMemberEi:near
extern fZero:byte
extern sub_605550:near
extern unk_c0b034:byte
public _ZNK12CEventDamage15AffectsPedGroupEP9CPedGroup
public loc_4b38e5
public loc_4b3950
public loc_4b396f
public loc_4b397e
public loc_4b3981
public loc_4b39ef
public loc_4b3a07
public loc_4b3a13
.text segment byte public use32 'CODE'
_ZNK12CEventDamage15AffectsPedGroupEP9CPedGroup:
sub esp, 010h
push edi
mov edi, ecx
cmp dword ptr [edi + 01Ch], 017h
jne short loc_4b38e5
xor al, al
pop edi
add esp, 010h
ret 4
loc_4b38e5:
mov eax, dword ptr [edi + 014h]
test eax, eax
je near ptr loc_4b3a13
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_4b3a13
mov eax, dword ptr [eax + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
test eax, eax
je near ptr loc_4b3a13
mov edx, dword ptr [edi + 014h]
mov eax, dword ptr [edx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0403h
jne near ptr loc_4b3a13
push ebx
mov ebx, dword ptr [esp + 01Ch]
push ebp
xor ebp, ebp
push esi
mov byte ptr [esp + 013h], 0
add ebx, 8
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_4b3950:
push ebp
mov ecx, ebx
call near ptr _ZNK19CPedGroupMembership9GetMemberEi
mov esi, eax
test esi, esi
je near ptr loc_4b39ef
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4b396f
lea ecx, [esi + 4]
loc_4b396f:
mov eax, dword ptr [edi + 014h]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4b397e
lea eax, [edx + 030h]
jmp short loc_4b3981
loc_4b397e:
add eax, 4
loc_4b3981:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
lea ecx, [esp + 014h]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [edi + 014h]
mov ecx, dword ptr [esi + 047Ch]
push 0
push eax
call near ptr sub_605550
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4b39ef
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [eax + 018h]
add eax, 010h
fld dword ptr [esp + 018h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_c0b034]
fnstsw ax
test ah, 041h
je short loc_4b3a07
loc_4b39ef:
inc ebp
cmp ebp, 8
jl near ptr loc_4b3950
mov al, byte ptr [esp + 013h]
pop esi
pop ebp
pop ebx
pop edi
add esp, 010h
ret 4
loc_4b3a07:
pop esi
pop ebp
pop ebx
mov al, 1
pop edi
add esp, 010h
ret 4
loc_4b3a13:
mov al, 1
pop edi
add esp, 010h
ret 4
db 090h,090h,090h,090h
.text ends
end
