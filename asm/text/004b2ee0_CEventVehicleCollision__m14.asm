.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CheckTaskGoToPOINT:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK4CPed7IsAliveEv:near
extern dotProduct:near
extern dummy_404350:near
extern fZero:byte
extern sub_5f3660:near
extern sub_5f3ac0:near
extern sub_5f3bc0:near
extern sub_654290:near
extern unk_858f9c:byte
extern vector_constructor_403D60:near
public CEventVehicleCollision__m14
public _ZNK22CEventVehicleCollision10AffectsPedEv
public loc_4b2f07
public loc_4b2f44
public loc_4b2f4e
public loc_4b2fb8
public loc_4b2fc4
public loc_4b2fe3
public loc_4b2fe6
public loc_4b3010
public loc_4b3033
public loc_4b303f
public loc_4b3042
public loc_4b3061
public loc_4b3081
public loc_4b30bf
public loc_4b30cd
public loc_4b30ee
public loc_4b3108
.text segment byte public use32 'CODE'
CEventVehicleCollision__m14:
_ZNK22CEventVehicleCollision10AffectsPedEv:
sub esp, 048h
push ebx
mov ebx, dword ptr [esp + 050h]
push ebp
mov ebp, ecx
mov ecx, ebx
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_4b2f44
cmp word ptr [ebp + 0Eh], 0
je short loc_4b2f07
pop ebp
mov al, 1
pop ebx
add esp, 048h
ret 4
loc_4b2f07:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_4b2f44
mov ecx, dword ptr [ebx + 046Ch]
test ch, 1
jne short loc_4b2f44
cmp dword ptr [eax + 0590h], 5
je short loc_4b2f44
mov eax, dword ptr [ebx + 014h]
add eax, 010h
push eax
lea ecx, [ebp + 018h]
push ecx
call near ptr dotProduct
fchs
fcomp dword ptr ds:[unk_858f9c]
add esp, 8
fnstsw ax
test ah, 5
jp short loc_4b2f4e
loc_4b2f44:
pop ebp
xor al, al
pop ebx
add esp, 048h
ret 4
loc_4b2f4e:
mov eax, dword ptr [ebx + 047Ch]
push esi
push edi
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov esi, eax
test esi, esi
je near ptr loc_4b3081
push esi
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je near ptr loc_4b3081
mov edx, dword ptr [ebp + 014h]
push edx
lea edi, [esi + 0Ch]
push ebx
mov dword ptr [esp + 01Ch], edi
call near ptr sub_5f3bc0
mov esi, eax
mov eax, dword ptr [ebp + 014h]
push eax
push edi
call near ptr sub_5f3ac0
add esp, 010h
cmp esi, eax
jne near ptr loc_4b3081
mov eax, dword ptr [ebp + 014h]
mov ecx, dword ptr [eax + 04C4h]
xor edi, edi
cmp ecx, edi
jne short loc_4b2fc4
cmp dword ptr [eax + 04C8h], edi
jne short loc_4b2fc4
loc_4b2fb8:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 048h
ret 4
loc_4b2fc4:
push offset dummy_404350
push 4
push 0Ch
lea ecx, [esp + 034h]
push ecx
call near ptr vector_constructor_403D60
mov eax, dword ptr [ebx + 014h]
cmp eax, edi
je short loc_4b2fe3
add eax, 030h
jmp short loc_4b2fe6
loc_4b2fe3:
lea eax, [ebx + 4]
loc_4b2fe6:
mov eax, dword ptr [eax + 8]
lea edx, [esp + 018h]
push edx
mov edx, dword ptr [ebp + 014h]
lea ecx, [esp + 02Ch]
push ecx
push edx
push eax
call near ptr sub_5f3660
add esp, 010h
mov dword ptr [esp + 05Ch], edi
mov dword ptr [esp + 010h], edi
lea esi, [esp + 028h]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_4b3010:
mov ecx, dword ptr [esp + 014h]
push esi
push ecx
call near ptr dotProduct
fadd dword ptr [esp + edi*4 + 020h]
add esp, 8
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4b3033
inc dword ptr [esp + 05Ch]
loc_4b3033:
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_4b303f
add eax, 030h
jmp short loc_4b3042
loc_4b303f:
lea eax, [ebx + 4]
loc_4b3042:
push esi
push eax
call near ptr dotProduct
fadd dword ptr [esp + edi*4 + 020h]
add esp, 8
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4b3061
inc dword ptr [esp + 010h]
loc_4b3061:
inc edi
add esi, 0Ch
cmp edi, 4
jl short loc_4b3010
mov ecx, dword ptr [esp + 05Ch]
mov eax, 4
cmp ecx, eax
je short loc_4b3081
cmp dword ptr [esp + 010h], eax
jne near ptr loc_4b2fb8
loc_4b3081:
mov ebx, dword ptr [ebx + 047Ch]
lea ecx, [ebx + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov esi, eax
test esi, esi
je short loc_4b3108
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 010h]
cmp eax, 01FCh
jne short loc_4b30ee
mov ecx, dword ptr [esi + 01Ch]
mov eax, dword ptr [ebp + 014h]
cmp ecx, eax
je near ptr loc_4b2fb8
mov edx, dword ptr [eax + 04C8h]
test edx, edx
je short loc_4b30bf
cmp edx, ecx
je short loc_4b30cd
loc_4b30bf:
mov edx, dword ptr [eax + 04C4h]
test edx, edx
je short loc_4b3108
cmp edx, ecx
jne short loc_4b3108
loc_4b30cd:
mov cl, byte ptr [esi + 0Dh]
shl cl, 2
movsx edx, cl
sar edx, 4
push edx
push eax
mov ecx, esi
call near ptr sub_654290
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 048h
ret 4
loc_4b30ee:
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 010h]
cmp eax, 01F9h
jne short loc_4b3108
mov ecx, dword ptr [esi + 0Ch]
cmp ecx, dword ptr [ebp + 014h]
je near ptr loc_4b2fb8
loc_4b3108:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 048h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
